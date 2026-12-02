#include <Arduino.h>
#include "esp_camera.h"
#include "esp_http_server.h"
#include "cam.h"

namespace cam {

// AI-Thinker ESP32-CAM pinout (no conflict with IO13 LED, IO14/15 servo UART)
static constexpr int PWDN_PIN  = 32;
static constexpr int RESET_PIN = -1;
static constexpr int XCLK_PIN  = 0;
static constexpr int SIOD_PIN  = 26;
static constexpr int SIOC_PIN  = 27;
static constexpr int Y9_PIN    = 35;
static constexpr int Y8_PIN    = 34;
static constexpr int Y7_PIN    = 39;
static constexpr int Y6_PIN    = 36;
static constexpr int Y5_PIN    = 21;
static constexpr int Y4_PIN    = 19;
static constexpr int Y3_PIN    = 18;
static constexpr int Y2_PIN    = 5;
static constexpr int VSYNC_PIN = 25;
static constexpr int HREF_PIN  = 23;
static constexpr int PCLK_PIN  = 22;

bool ok = false;
bool httpdOk = false;
bool psram = false;
int initErr = 0;
uint32_t fbOkCount = 0;
uint32_t fbFailCount = 0;
size_t lastLen = 0;
static httpd_handle_t streamHttpd = nullptr;
static volatile bool streaming = false;

static const char* STREAM_CT = "multipart/x-mixed-replace;boundary=frame";
static const char* STREAM_BOUNDARY = "\r\n--frame\r\n";
static const char* STREAM_PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\nX-Timestamp: %lu\r\n\r\n";

static esp_err_t captureHandler(httpd_req_t* req) {
  if (!ok) return httpd_resp_send_500(req);
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) { fbFailCount++; return httpd_resp_send_500(req); }
  fbOkCount++;
  lastLen = fb->len;
  httpd_resp_set_type(req, "image/jpeg");
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  httpd_resp_set_hdr(req, "Content-Disposition", "inline; filename=capture.jpg");
  esp_err_t res = httpd_resp_send(req, (const char*)fb->buf, fb->len);
  esp_camera_fb_return(fb);
  return res;
}

static esp_err_t streamHandler(httpd_req_t* req) {
  if (!ok) return httpd_resp_send_500(req);
  httpd_resp_set_type(req, STREAM_CT);
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  streaming = true;
  char partBuf[96];
  esp_err_t res = ESP_OK;
  while (streaming) {
    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) { fbFailCount++; res = ESP_FAIL; break; }
    fbOkCount++;
    lastLen = fb->len;
    int hlen = snprintf(partBuf, sizeof(partBuf), STREAM_PART, (unsigned)fb->len, (unsigned long)millis());
    res = httpd_resp_send_chunk(req, STREAM_BOUNDARY, strlen(STREAM_BOUNDARY));
    if (res == ESP_OK) res = httpd_resp_send_chunk(req, partBuf, hlen);
    if (res == ESP_OK) res = httpd_resp_send_chunk(req, (const char*)fb->buf, fb->len);
    esp_camera_fb_return(fb);
    if (res != ESP_OK) break;
    vTaskDelay(pdMS_TO_TICKS(15));
  }
  streaming = false;
  return res;
}

bool captureCopy(uint8_t** outBuf, size_t* outLen, bool colorbar) {
  if (!ok) return false;
  sensor_t* s = esp_camera_sensor_get();
  if (colorbar && s) {
    s->set_colorbar(s, 1);
    for (int i = 0; i < 2; i++) {
      camera_fb_t* f = esp_camera_fb_get();
      if (f) esp_camera_fb_return(f);
    }
  }
  camera_fb_t* fb = esp_camera_fb_get();
  if (colorbar && s) s->set_colorbar(s, 0);
  if (!fb) { fbFailCount++; return false; }
  fbOkCount++;
  lastLen = fb->len;
  uint8_t* copy = (uint8_t*)malloc(fb->len);
  if (!copy) { esp_camera_fb_return(fb); return false; }
  memcpy(copy, fb->buf, fb->len);
  *outBuf = copy;
  *outLen = fb->len;
  esp_camera_fb_return(fb);
  return true;
}

void stopStream() { streaming = false; }

bool setOrientation(bool vflip, bool hmirror) {
  if (!ok) return false;
  sensor_t* s = esp_camera_sensor_get();
  if (!s) return false;
  s->set_vflip(s, vflip ? 1 : 0);
  s->set_hmirror(s, hmirror ? 1 : 0);
  return true;
}

bool begin() {
  camera_config_t cfg = {};
  cfg.ledc_channel = LEDC_CHANNEL_0;
  cfg.ledc_timer   = LEDC_TIMER_0;
  cfg.pin_d0       = Y2_PIN;
  cfg.pin_d1       = Y3_PIN;
  cfg.pin_d2       = Y4_PIN;
  cfg.pin_d3       = Y5_PIN;
  cfg.pin_d4       = Y6_PIN;
  cfg.pin_d5       = Y7_PIN;
  cfg.pin_d6       = Y8_PIN;
  cfg.pin_d7       = Y9_PIN;
  cfg.pin_xclk     = XCLK_PIN;
  cfg.pin_pclk     = PCLK_PIN;
  cfg.pin_vsync    = VSYNC_PIN;
  cfg.pin_href     = HREF_PIN;
  cfg.pin_sccb_sda = SIOD_PIN;
  cfg.pin_sccb_scl = SIOC_PIN;
  cfg.pin_pwdn     = PWDN_PIN;
  cfg.pin_reset    = RESET_PIN;
  psram = psramFound();
  cfg.xclk_freq_hz = 20000000;
  cfg.pixel_format = PIXFORMAT_JPEG;
  cfg.grab_mode    = psram ? CAMERA_GRAB_LATEST : CAMERA_GRAB_WHEN_EMPTY;
  cfg.fb_location  = psram ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  cfg.frame_size   = FRAMESIZE_QVGA;
  cfg.jpeg_quality = 12;
  cfg.fb_count     = psram ? 2 : 1;

  esp_err_t err = esp_camera_init(&cfg);
  initErr = (int)err;
  if (err != ESP_OK) {
    Serial.printf("cam: init failed 0x%x\n", err);
    ok = false;
    return false;
  }
  ok = true;
  for (int i = 0; i < 2; i++) {
    camera_fb_t* f = esp_camera_fb_get();
    if (f) esp_camera_fb_return(f);
  }

  httpd_config_t hcfg = HTTPD_DEFAULT_CONFIG();
  hcfg.server_port = 81;
  hcfg.ctrl_port   = 32769;
  if (httpd_start(&streamHttpd, &hcfg) == ESP_OK) {
    httpdOk = true;
    httpd_uri_t u_stream  = { "/stream",  HTTP_GET, streamHandler,  nullptr };
    httpd_uri_t u_capture = { "/capture", HTTP_GET, captureHandler, nullptr };
    httpd_register_uri_handler(streamHttpd, &u_stream);
    httpd_register_uri_handler(streamHttpd, &u_capture);
    Serial.println("cam: ready on port 81 (/stream, /capture)");
  } else {
    httpdOk = false;
    Serial.println("cam: httpd port 81 start failed");
  }
  return true;
}

}  // namespace cam
