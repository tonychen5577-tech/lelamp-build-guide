"""ANSV 5-DOF Robotic Lamp - Hand Gesture Control & Finger Tracking.

Pulls OV2640 MJPEG stream from http://<ip>:81/stream, runs MediaPipe HandLandmarker,
and controls the lamp in real time over WebSocket ws://<ip>/ws.

Gestures:
  - Open Palm (5 fingers) : Warm work light ON
  - Fist      (0 fingers) : Light OFF
  - Peace     (2 fingers) : Cycle LED effects (rainbow / sparkle / comet / fire / breathe)
  - Thumbs Up (thumb)     : Trigger "yes" nod action
  - Point     (index)     : Finger-tracking spotlight ("point where to illuminate")
"""

import argparse
import json
import math
import os
import threading
import time
import urllib.request
from collections import Counter, deque

import cv2
import mediapipe as mp
import websocket

MODEL_URL = (
    "https://storage.googleapis.com/mediapipe-models/hand_landmarker/"
    "hand_landmarker/float16/1/hand_landmarker.task"
)
MODEL_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "hand_landmarker.task")

LED_CYCLE = ["rainbow", "sparkle", "comet", "fire", "breathe"]

HAND_CONNECTIONS = [
    (0, 1), (1, 2), (2, 3), (3, 4),
    (0, 5), (5, 6), (6, 7), (7, 8),
    (5, 9), (9, 10), (10, 11), (11, 12),
    (9, 13), (13, 14), (14, 15), (15, 16),
    (13, 17), (17, 18), (18, 19), (19, 20), (0, 17),
]


def ensure_model():
    if os.path.exists(MODEL_PATH) and os.path.getsize(MODEL_PATH) > 1_000_000:
        return
    print(f"Downloading hand_landmarker.task to {MODEL_PATH} ...")
    urllib.request.urlretrieve(MODEL_URL, MODEL_PATH)
    print("Model download complete.")


class LatestFrameReader:
    """Background capture thread keeping only the newest frame to avoid lag."""

    def __init__(self, source):
        self.source = source
        self.cap = None
        self.frame = None
        self.ok = False
        self.stop_flag = False
        self.lock = threading.Lock()
        self.thread = threading.Thread(target=self._run, daemon=True)
        self.thread.start()

    def _open(self):
        cap = cv2.VideoCapture(self.source)
        if hasattr(cv2, "CAP_PROP_BUFFERSIZE"):
            cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)
        return cap

    def _run(self):
        while not self.stop_flag:
            if self.cap is None or not self.cap.isOpened():
                self.cap = self._open()
                if not self.cap.isOpened():
                    time.sleep(1.0)
                    continue
            ok, img = self.cap.read()
            if not ok or img is None:
                self.cap.release()
                self.cap = None
                time.sleep(0.3)
                continue
            with self.lock:
                self.frame = img
                self.ok = True

    def read(self):
        with self.lock:
            if not self.ok or self.frame is None:
                return False, None
            return True, self.frame.copy()

    def close(self):
        self.stop_flag = True
        if self.cap is not None:
            self.cap.release()


class LampClient:
    """Non-blocking WebSocket client for ws://<ip>/ws."""

    def __init__(self, ip: str):
        self.url = f"ws://{ip}/ws"
        self.ws = None
        self.connected = False
        self.torque = False
        self.joints = {"yaw": 0.0, "wrist": 0.0}
        self.stop_flag = False
        self.lock = threading.Lock()
        self.thread = threading.Thread(target=self._run, daemon=True)
        self.thread.start()

    def _run(self):
        while not self.stop_flag:
            try:
                ws = websocket.create_connection(self.url, timeout=4)
                with self.lock:
                    self.ws = ws
                    self.connected = True
                while not self.stop_flag:
                    raw = ws.recv()
                    if not raw:
                        break
                    data = json.loads(raw)
                    self.torque = bool(data.get("torque", self.torque))
                    for j in data.get("joints", []):
                        name = j.get("name")
                        if name in self.joints:
                            self.joints[name] = float(j["deg"] if j.get("ok") else j.get("target", 0.0))
            except Exception:
                pass
            with self.lock:
                self.connected = False
                if self.ws is not None:
                    try:
                        self.ws.close()
                    except Exception:
                        pass
                    self.ws = None
            time.sleep(1.5)

    def send(self, payload: dict):
        with self.lock:
            if self.ws is None or not self.connected:
                return False
            try:
                self.ws.send(json.dumps(payload))
                return True
            except Exception:
                self.connected = False
                return False

    def close(self):
        self.stop_flag = True
        with self.lock:
            if self.ws is not None:
                try:
                    self.ws.close()
                except Exception:
                    pass


def dist2d(a, b):
    return math.hypot(a.x - b.x, a.y - b.y)


def classify_gesture(lm) -> str:
    """Classify 21 MediaPipe landmarks into discrete gesture names."""
    wrist = lm[0]
    # Fingers: index(8,6), middle(12,10), ring(16,14), pinky(20,18)
    fingers = [dist2d(wrist, lm[tip]) > dist2d(wrist, lm[pip]) * 1.12 for tip, pip in [(8, 6), (12, 10), (16, 14), (20, 18)]]
    # Thumb: tip(4) further from pinky_mcp(17) than ip(3)
    thumb_open = dist2d(lm[17], lm[4]) > dist2d(lm[17], lm[3]) * 1.15
    thumb_up = thumb_open and (lm[4].y < lm[3].y < lm[2].y) and not any(fingers)

    cnt = sum(fingers)
    if thumb_up:
        return "THUMB_UP"
    if cnt == 4 and thumb_open:
        return "PALM"
    if cnt == 0 and not thumb_open:
        return "FIST"
    if fingers == [True, False, False, False]:
        return "POINT"
    if fingers == [True, True, False, False]:
        return "PEACE"
    return "OTHER"


def draw_hand(img, lm, color=(56, 189, 248)):
    h, w = img.shape[:2]
    pts = [(int(p.x * w), int(p.y * h)) for p in lm]
    for a, b in HAND_CONNECTIONS:
        cv2.line(img, pts[a], pts[b], color, 2, cv2.LINE_AA)
    for idx, pt in enumerate(pts):
        r = 5 if idx in (4, 8, 12, 16, 20) else 3
        c = (0, 230, 118) if idx == 8 else (255, 255, 255)
        cv2.circle(img, pt, r, c, -1, cv2.LINE_AA)


def main():
    ap = argparse.ArgumentParser(description="ANSV LeLamp Gesture Control")
    ap.add_argument("--ip", default="192.168.0.2", help="Lamp IP address")
    ap.add_argument("--cam", type=int, default=-1, help="Use local webcam index instead of :81/stream")
    ap.add_argument("--vflip", action="store_true", default=True, help="Vertical flip stream (default True)")
    ap.add_argument("--no-vflip", dest="vflip", action="store_false", help="Disable vertical flip")
    ap.add_argument("--hmirror", action="store_true", default=False, help="Horizontal mirror")
    args = ap.parse_args()

    ensure_model()
    BaseOptions = mp.tasks.BaseOptions
    HandLandmarker = mp.tasks.vision.HandLandmarker
    HandLandmarkerOptions = mp.tasks.vision.HandLandmarkerOptions
    VisionRunningMode = mp.tasks.vision.RunningMode

    options = HandLandmarkerOptions(
        base_options=BaseOptions(model_asset_path=MODEL_PATH),
        running_mode=VisionRunningMode.VIDEO,
        num_hands=1,
        min_hand_detection_confidence=0.55,
        min_hand_presence_confidence=0.55,
        min_tracking_confidence=0.55,
    )

    source = args.cam if args.cam >= 0 else f"http://{args.ip}:81/stream"
    reader = LatestFrameReader(source)
    lamp = LampClient(args.ip)

    hist = deque(maxlen=5)
    led_idx = 0
    last_trigger = {}
    last_pose_t = 0.0
    follow_enabled = True
    vflip = args.vflip
    hmirror = args.hmirror
    status_banner = "Waiting for hand..."
    t_prev = time.time()
    fps = 0.0

    with HandLandmarker.create_from_options(options) as landmarker:
        ts_ms = 0
        while True:
            ok, frame = reader.read()
            if not ok:
                blank = cv2.UMat(480, 640, cv2.CV_8UC3).get()
                blank[:] = (15, 19, 24)
                cv2.putText(blank, f"Connecting {source} ...", (30, 210),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.65, (248, 189, 56), 1, cv2.LINE_AA)
                cv2.putText(blank, "Tip: Stop 'Live Stream' in browser Web UI first (port 81 is 1-client)", (30, 248),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.45, (160, 170, 180), 1, cv2.LINE_AA)
                cv2.imshow("ANSV LeLamp Gesture Control", blank)
                if cv2.waitKey(30) & 0xFF in (27, ord("q")):
                    break
                continue

            if vflip:
                frame = cv2.flip(frame, 0)
            if hmirror:
                frame = cv2.flip(frame, 1)

            disp = cv2.resize(frame, (640, 480), interpolation=cv2.INTER_LINEAR)
            rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
            mp_img = mp.Image(image_format=mp.ImageFormat.SRGB, data=rgb)
            ts_ms = max(ts_ms + 1, int(time.monotonic() * 1000))
            res = landmarker.detect_for_video(mp_img, ts_ms)

            gesture = "NONE"
            now = time.time()
            if res.hand_landmarks:
                lm = res.hand_landmarks[0]
                draw_hand(disp, lm)
                raw_g = classify_gesture(lm)
                hist.append(raw_g)
                top_g, top_n = Counter(hist).most_common(1)[0]
                if top_n >= 3:
                    gesture = top_g

                if gesture == "PALM" and now - last_trigger.get("PALM", 0) > 1.2:
                    last_trigger["PALM"] = now
                    lamp.send({"led": {"mode": "solid", "color": "#ffcf8c", "bri": 153}})
                    status_banner = "PALM -> Warm Work Light ON"
                elif gesture == "FIST" and now - last_trigger.get("FIST", 0) > 1.2:
                    last_trigger["FIST"] = now
                    lamp.send({"led": {"mode": "off"}})
                    status_banner = "FIST -> Light OFF"
                elif gesture == "PEACE" and now - last_trigger.get("PEACE", 0) > 1.3:
                    last_trigger["PEACE"] = now
                    mode = LED_CYCLE[led_idx % len(LED_CYCLE)]
                    led_idx += 1
                    lamp.send({"led": {"mode": mode, "bri": 153}})
                    status_banner = f"PEACE -> LED Mode: {mode}"
                elif gesture == "THUMB_UP" and now - last_trigger.get("THUMB_UP", 0) > 2.2:
                    last_trigger["THUMB_UP"] = now
                    if not lamp.torque:
                        lamp.send({"torque": True})
                    lamp.send({"action": "yes"})
                    status_banner = "THUMB_UP -> Action: Nod Yes"
                elif gesture == "POINT" and follow_enabled:
                    tip = lm[8]
                    cx, cy = int(tip.x * 640), int(tip.y * 480)
                    cv2.circle(disp, (cx, cy), 14, (0, 230, 118), 2, cv2.LINE_AA)
                    dx = tip.x - 0.5
                    dy = tip.y - 0.5
                    if (abs(dx) > 0.08 or abs(dy) > 0.08) and now - last_pose_t > 0.08:
                        last_pose_t = now
                        if not lamp.torque:
                            lamp.send({"torque": True})
                        yaw = max(-90.0, min(90.0, lamp.joints["yaw"] - dx * 22.0))
                        wrist = max(-30.0, min(120.0, lamp.joints["wrist"] + dy * 18.0))
                        lamp.send({"pose": {"yaw": round(yaw, 1), "wrist": round(wrist, 1), "speed": 700, "acc": 40}})
                        status_banner = f"POINT Follow -> yaw:{yaw:.1f} wrist:{wrist:.1f}"
            else:
                hist.clear()

            dt = now - t_prev
            if dt > 0:
                fps = 0.85 * fps + 0.15 * (1.0 / dt)
            t_prev = now

            # Top HUD bar
            cv2.rectangle(disp, (0, 0), (640, 52), (15, 19, 24), -1)
            conn_txt = "ONLINE" if lamp.connected else "OFFLINE"
            conn_col = (80, 185, 63) if lamp.connected else (73, 81, 248)
            cv2.putText(disp, f"ANSV Gesture | {args.ip} [{conn_txt}] | {fps:.1f} FPS", (10, 20),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.52, conn_col, 1, cv2.LINE_AA)
            cv2.putText(disp, f"Gesture: {gesture} | {status_banner}", (10, 42),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.50, (248, 189, 56), 1, cv2.LINE_AA)

            # Bottom legend
            cv2.rectangle(disp, (0, 452), (640, 480), (15, 19, 24), -1)
            cv2.putText(disp, "[Palm] ON  [Fist] OFF  [Peace] LED  [Thumb] Nod  [Point] Follow  | T:Track F:Flip Q:Quit",
                        (10, 470), cv2.FONT_HERSHEY_SIMPLEX, 0.40, (160, 170, 180), 1, cv2.LINE_AA)

            cv2.imshow("ANSV LeLamp Gesture Control", disp)
            key = cv2.waitKey(1) & 0xFF
            if key in (27, ord("q")):
                break
            elif key == ord("t"):
                follow_enabled = not follow_enabled
                status_banner = f"Finger Tracking: {'ON' if follow_enabled else 'OFF'}"
            elif key == ord("f"):
                vflip = not vflip
            elif key == ord("m"):
                hmirror = not hmirror

    reader.close()
    lamp.close()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
