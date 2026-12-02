#pragma once
#include <pgmspace.h>

// ANSV Embodied AI Robotic Lamp control page served at "/".
static const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="zh-CN"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="icon" type="image/png" href="/logo.png">
<title>ANSV 具身智能机器人台灯 · 微型执行器与精密传动工程仿真平台</title>
<style>
:root{--bg:#0f1318;--panel:#161b22;--panel2:#1f2630;--fg:#eef2f6;--muted:#8b949e;--line:#2a323d;--accent:#38bdf8;--warm:#f59e0b;--ink:#0b1117;--ok:#3fb950;--warn:#d29922;--bad:#f85149;--track:#262e38;color-scheme:dark}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);font:13px/1.4 "Microsoft YaHei",system-ui,sans-serif;padding:8px 14px}
header{display:flex;align-items:center;gap:10px;flex-wrap:wrap;margin-bottom:6px}
.logo{width:36px;height:36px;border-radius:50%;border:1px solid rgba(56,189,248,.45);box-shadow:0 0 12px rgba(56,189,248,.18);flex-shrink:0;display:block}
.htitle{display:flex;flex-direction:column;gap:1px}
h1{margin:0;font-size:18px;letter-spacing:.02em;display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.brand{color:var(--accent);font-weight:800}
.sub{font-size:11px;font-weight:600;padding:2px 8px;border-radius:6px;background:rgba(56,189,248,.12);color:var(--accent);border:1px solid rgba(56,189,248,.28)}
.tagline{font-size:12px;color:var(--muted);display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.slink{color:var(--accent);text-decoration:none;font-weight:600}.slink:hover{text-decoration:underline}
.pill{font-family:monospace;font-size:12px;padding:3px 10px;border-radius:999px;border:1px solid var(--line);color:var(--muted)}
.pill.on{border-color:var(--ok);color:var(--ok)}.pill.bad{border-color:var(--bad);color:var(--bad)}
#langBtn{font-family:monospace;font-size:12px;padding:3px 10px;border-radius:999px;border:1px solid rgba(56,189,248,.4);background:rgba(56,189,248,.1);color:var(--accent)}
#langBtn:hover{background:var(--accent);color:var(--ink);border-color:var(--accent)}
#net{margin-left:auto;font-family:monospace;font-size:12px;color:var(--muted)}
.scenes{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:8px;padding:6px 10px;background:var(--panel);border:1px solid var(--line);border-radius:10px;align-items:center}
.scenes b{font-size:12px;color:var(--muted);margin-right:4px}
.scenes button{background:var(--panel2);border-color:rgba(56,189,248,.3)}
.scenes button:hover{border-color:var(--accent);color:var(--accent)}
main{display:grid;grid-template-columns:1fr;gap:8px;align-items:start}
.col{display:flex;flex-direction:column;gap:8px;min-width:0}
@media(min-width:760px){main{grid-template-columns:1fr 1fr}}
@media(min-width:1120px){main{grid-template-columns:1.1fr 1.15fr 1fr}}
.card{background:var(--panel);border:1px solid var(--line);border-radius:10px;padding:10px 12px;min-width:0;display:flex;flex-direction:column;gap:7px}
h2{font-size:12px;letter-spacing:.05em;color:var(--accent);margin:0;font-weight:700}
.modes{display:flex;flex-wrap:wrap;gap:5px}
button{font:inherit;font-weight:600;font-size:12px;padding:5px 10px;border-radius:7px;border:1px solid var(--line);background:var(--panel2);color:var(--fg);cursor:pointer;transition:.15s}
button:hover{border-color:var(--muted)}
button.on{background:var(--accent);color:var(--ink);border-color:var(--accent)}
button.danger{border-color:var(--bad);color:var(--bad)}
.row{display:grid;grid-template-columns:76px 1fr 64px;gap:8px;align-items:center}
.row label{font-weight:600;font-size:13px}.row .v{font-family:monospace;font-size:12px;text-align:right;color:var(--muted)}
input[type=range]{width:100%;margin:0;accent-color:var(--accent)}
input[type=color]{width:44px;height:30px;border:1px solid var(--line);border-radius:6px;background:var(--panel2);padding:2px;cursor:pointer}
.strip{display:flex;gap:1px;height:12px;border-radius:4px;overflow:hidden;background:var(--track)}.strip i{flex:1}
.joint{display:grid;grid-template-columns:1fr auto;gap:2px 10px;align-items:baseline}.joint label{font-weight:700;font-size:13px}
.joint .val{font-family:monospace;font-size:12px}.joint .val small{color:var(--muted);margin-left:4px}
.joint input{grid-column:1/-1}.joint .lim{grid-column:1/-1;display:flex;justify-content:space-between;font-family:monospace;font-size:11px;color:var(--muted)}
table{width:100%;border-collapse:collapse;font-family:monospace;font-size:12px}
th,td{padding:4px 5px;text-align:right;border-bottom:1px solid var(--line);white-space:nowrap}th{color:var(--muted);font-weight:500}
th:first-child,td:first-child{text-align:left}.tw{overflow-x:auto}
.ok{color:var(--ok)}.warn{color:var(--warn)}.bad{color:var(--bad)}
.note{color:var(--muted);font-size:12px;margin:0;line-height:1.5}
.confirm{display:flex;gap:6px;align-items:center;flex-wrap:wrap;background:var(--panel2);border-radius:8px;padding:8px;border:1px solid var(--bad)}
[hidden]{display:none!important}
textarea{width:100%;min-height:105px;height:112px;font:12px/1.45 monospace;background:var(--panel2);color:var(--fg);border:1px solid var(--line);border-radius:8px;padding:6px 8px;resize:vertical}
.prog{display:flex;gap:8px;align-items:center;flex-wrap:wrap}.prog label{display:flex;gap:4px;align-items:center;color:var(--muted);font-size:12px}
#line{font-family:monospace;font-size:12px;color:var(--warm)}
footer{margin-top:8px;padding:8px 12px;background:var(--panel);border:1px solid var(--line);border-radius:10px;display:flex;align-items:center;justify-content:space-between;gap:10px;flex-wrap:wrap;font-size:12px;color:var(--muted)}
.fbrand{display:flex;align-items:center;gap:8px;flex-wrap:wrap}.fbrand img{width:22px;height:22px;border-radius:50%;border:1px solid rgba(56,189,248,.35)}
</style></head><body>
<header>
  <img src="/logo.png" alt="ANSV" class="logo">
  <div class="htitle">
    <h1><span class="brand">ANSV</span> <span data-i="titleMain">具身智能机器人台灯</span><span class="sub" data-i="subBadge">5-DOF 具身交互平台</span></h1>
    <div class="tagline"><span data-i="platformDesc">ANSV 微型执行器与精密传动工程仿真平台</span><span>·</span><a class="slink" href="https://ansv.net" target="_blank" rel="noopener">ansv.net ↗</a></div>
  </div>
  <span class="pill" id="conn">连接中</span>
  <span class="pill" id="act">空闲</span>
  <button id="langBtn" title="Switch Language / 切换中英文">EN / 中文</button>
  <span id="net"></span>
</header>
<div class="scenes">
  <b data-i="scenesLbl">快捷场景：</b>
  <button id="scWork" data-i="scWork">工作照明</button>
  <button id="scNight" data-i="scNight">护眼夜灯</button>
  <button id="scWake" data-i="scWake">迎宾互动</button>
  <button id="scUp" data-i="scUp">直立待机</button>
</div>
<main>
<div class="col">
<section class="card"><h2 data-i="hLed">环形光效（WS2812B）</h2>
  <div class="strip" id="strip"></div>
  <div class="modes" id="modes"></div>
  <div class="row"><label data-i="lColor">颜色</label><div style="display:flex;gap:8px"><input type="color" id="col" value="#ffb15c"><input type="color" id="col2" value="#000000"></div><span class="v" id="colv"></span></div>
  <div class="row"><label for="bri" data-i="lBri">亮度</label><input type="range" id="bri" min="5" max="255" value="150"><span class="v" id="briv">150</span></div>
  <div class="row"><label for="ct" data-i="lCt">色温</label><input type="range" id="ct" min="2000" max="10000" step="100" value="6500"><span class="v" id="ctv">6500 K</span></div>
  <div class="row"><label for="spd" data-i="lSpd">速度</label><input type="range" id="spd" min="1" max="100" value="40"><span class="v" id="spdv">40</span></div>
  <div class="row"><label for="wid" data-i="lWid">光宽</label><input type="range" id="wid" min="1" max="24" value="6"><span class="v" id="widv">6</span></div>
  <div class="row"><label for="aim" data-i="lAim">朝向</label><input type="range" id="aim" min="0" max="359" value="90"><span class="v" id="aimv">90</span></div>
  <p class="note" data-i="ledNote">色温 6500 K 为原始白光，数值越低越暖黄；配置断电自动保存。灯带朝向按正视时钟定义：0=正上，90=右侧，180=正下。“空间跟随”可在灯头转动时保持光斑方向不变。</p>
</section>
<section class="card"><h2 data-i="hTele">总线实时遥测</h2>
  <div class="tw"><table><thead><tr><th data-i="thJ">关节</th><th>ID</th><th data-i="thDeg">角度°</th><th data-i="thTick">刻度</th><th data-i="thLoad">负载</th><th>°C</th><th>V</th><th>mA</th></tr></thead><tbody id="stat"></tbody></table></div>
  <p class="note" id="sys"></p>
</section>
</div>
<div class="col">
<section class="card"><h2 data-i="hJoints">五轴关节控制（角度，肩关节 90°=垂直向上）</h2>
  <div id="joints"></div>
  <div class="row"><label for="speed" data-i="lSpeed">速度</label><input type="range" id="speed" min="100" max="3000" step="50" value="900"><span class="v" id="speedv">900</span></div>
  <div class="row"><label for="acc" data-i="lAcc">加速度</label><input type="range" id="acc" min="5" max="200" value="40"><span class="v" id="accv">40</span></div>
  <h2 data-i="hAct">预设动作</h2><div class="modes" id="actions"></div>
  <div class="modes"><button id="torque">力矩关闭</button><button id="stop" data-i="bStop">停止动作</button><button id="calib" data-i="bCalib">设为零位…</button></div>
  <div class="confirm" id="calibBox" hidden><span data-i="calibMsg">将当前姿态写入五轴 EEPROM 作为 2048 零位。请先关闭力矩、手扶机械臂摆至笔直朝天后再确认写入。</span><button id="calibYes" class="danger" data-i="bCalibYes">写入零位</button><button id="calibNo" data-i="bCancel">取消</button></div>
  <p class="note" data-i="jointNote">开机默认关闭力矩且不自动移动。重新拆装舵盘后，请先卸力摆直再点击“设为零位”。</p>
  <p class="note" id="msg"></p>
</section>
</div>
<div class="col">
<section class="card"><h2 data-i="hCam">视觉图传（OV2640）</h2>
  <div class="modes"><button id="camOn">开启实时流</button><button id="camSnap" data-i="camSnap">抓拍一帧</button><label style="display:flex;gap:4px;align-items:center;font-size:12px;color:var(--muted)"><input type="checkbox" id="camVf"><span data-i="camVf">垂直翻转</span></label><label style="display:flex;gap:4px;align-items:center;font-size:12px;color:var(--muted)"><input type="checkbox" id="camHm"><span data-i="camHm">水平镜像</span></label></div>
  <div style="background:var(--panel2);border:1px solid var(--line);border-radius:8px;overflow:hidden;min-height:116px;display:flex;align-items:center;justify-content:center"><img id="camImg" alt="OV2640" style="width:100%;max-height:180px;object-fit:contain;display:none"><span id="camTip" class="note" data-i="camTip">点击「开启实时流」或「抓拍一帧」查看灯头视角</span></div>
  <p class="note" data-i="camNote">流地址：<code>http://&lt;IP&gt;:81/stream</code>（QVGA 320×240，供 OpenCV 拉流）</p>
</section>
<section class="card"><h2 data-i="hProg">动作脚本编排</h2>
  <div class="modes" style="align-items:center"><button id="recBtn">● 录制示教</button><button id="recPlay">▶ 回放轨迹</button><select id="recMode" style="font:inherit;font-size:12px;padding:5px 8px;border-radius:8px;border:1px solid var(--line);background:var(--panel2);color:var(--fg)"><option value="1" selected data-i="mSteady">匀速平滑</option><option value="0" data-i="mRaw">1:1 原速</option></select><select id="recRate" style="font:inherit;font-size:12px;padding:5px 8px;border-radius:8px;border:1px solid var(--line);background:var(--panel2);color:var(--fg)"><option value="0.5">0.5×</option><option value="1" selected>1.0×</option><option value="1.5">1.5×</option><option value="2">2.0×</option></select><button id="recExport" data-i="recExp">↓ 导出脚本</button></div>
  <p class="note" id="recStat"></p>
  <textarea id="prog" spellcheck="false"></textarea>
  <div class="prog"><button id="play" class="on">&#9654; 运行</button><button id="pstop" data-i="bPstop">停止</button><label><input type="checkbox" id="loop"><span data-i="lLoop">循环</span></label><span id="line"></span></div>
  <p class="note" data-i="progNote">每行一条指令：<b>action</b>（up/wake 等）· <b>wait 800</b>（毫秒）· <b>led rainbow bri=7</b> 或 <b>led solid #ff8800</b> · <b>pose yaw=30 wrist=20 speed=600</b> · <b>#</b> 注释。</p>
  <p class="note">API: GET /api/status · POST /api/pose /api/action /api/led /api/torque /api/calib · WS /ws</p>
</section>
</div>
</main>
<footer>
  <div class="fbrand">
    <img src="/logo.png" alt="ANSV">
    <strong style="color:var(--fg)" data-i="platformDesc">ANSV 微型执行器与精密传动工程仿真平台</strong>
    <span>·</span><a class="slink" href="https://ansv.net" target="_blank" rel="noopener" data-i="fSite">官网 ansv.net</a>
    <span>·</span><a class="slink" href="https://ansv.net/knowledge-base/5dof-robotic-lamp/" target="_blank" rel="noopener" data-i="fCol">5-DOF 机器人台灯专栏 ↗</a>
  </div>
  <div>© 2026 Chen Yaming (Tony Chen) · ANSV.net. All Rights Reserved.</div>
</footer>
<script>
(function(){
const $=s=>document.querySelector(s);let ws,st=null,joints=[],built=false,sending=false,pend={};
let lang=localStorage.getItem('ansv_lang')==='en'?'en':'zh';
const T={
  zh:{docTitle:'ANSV 具身智能机器人台灯 · 微型执行器与精密传动工程仿真平台',titleMain:'具身智能机器人台灯',subBadge:'5-DOF 具身交互平台',platformDesc:'ANSV 微型执行器与精密传动工程仿真平台',
    scenesLbl:'快捷场景：',scWork:'工作照明',scNight:'护眼夜灯',scWake:'迎宾互动',scUp:'直立待机',
    hLed:'环形光效（WS2812B）',lColor:'颜色',lBri:'亮度',lCt:'色温',lSpd:'速度',lWid:'光宽',lAim:'朝向',
    ledNote:'色温 6500 K 为原始白光，数值越低越暖黄；配置断电自动保存。灯带朝向按正视时钟定义：0=正上，90=右侧，180=正下。“空间跟随”可在灯头转动时保持光斑方向不变。',
    hJoints:'五轴关节控制（角度，肩关节 90°=垂直向上）',lSpeed:'速度',lAcc:'加速度',hAct:'预设动作',bStop:'停止动作',bCalib:'设为零位…',
    calibMsg:'将当前姿态写入五轴 EEPROM 作为 2048 零位。请先关闭力矩、手扶机械臂摆至笔直朝天后再确认写入。',bCalibYes:'写入零位',bCancel:'取消',
    jointNote:'开机默认关闭力矩且不自动移动。重新拆装舵盘后，请先卸力摆直再点击“设为零位”。',
    hTele:'总线实时遥测',thJ:'关节',thDeg:'角度°',thTick:'刻度',thLoad:'负载',
    hCam:'视觉图传（OV2640）',camSnap:'抓拍一帧',camVf:'垂直翻转',camHm:'水平镜像',camTip:'点击「开启实时流」或「抓拍一帧」查看灯头视角',
    camNote:'流地址：<code>http://&lt;IP&gt;:81/stream</code>（QVGA 320×240，供 OpenCV 拉流）',
    hProg:'动作脚本编排',bPstop:'停止',lLoop:'循环',
    progNote:'每行一条指令：<b>action</b>（up/wake 等）· <b>wait 800</b>（毫秒）· <b>led rainbow bri=7</b> 或 <b>led solid #ff8800</b> · <b>pose yaw=30 wrist=20 speed=600</b> · <b>#</b> 注释。',
    fSite:'官网 ansv.net',fCol:'5-DOF 机器人台灯专栏 ↗',
    recStart:'● 录制示教',recStop:'■ 停止录制',recPlay:'▶ 回放轨迹',recPlaying:'■ 停止回放',recExp:'↓ 导出脚本',mSteady:'匀速平滑',mRaw:'1:1 原速',
    recEmpty:'尚未录制（点“录制示教”后自动卸力，直接用手摆动台灯）',recLive:'录制中 · ',recReady:'已就绪 · ',recPts:' 帧 (',
    connWait:'连接中',connOk:'已连接',connRe:'重连中…',idle:'空闲',actPfx:'动作: ',tqOn:'力矩已开启',tqOff:'力矩已关闭',
    camOn:'开启实时流',camOff:'停止实时流',play:'\u25B6 运行',playing:'运行中…',done:'完成',stopped:'已停止',
    tgt:'目标',cur:'当前',ap:'热点 ',leds:' 颗灯珠',up:'运行 ',free:' · 可用内存 ',rssi:' kB · 信号 ',floor:' · 安全拦截：灯头过低',linePfx:'第 ',lineSfx:' 行: '},
  en:{docTitle:'ANSV Embodied AI Robotic Lamp · ANSV.net',titleMain:'Embodied AI Robotic Lamp',subBadge:'5-DOF Embodied Platform',platformDesc:'ANSV Micro-Actuator & Precision Drive Simulation Platform',
    scenesLbl:'Quick Scenes:',scWork:'Work Light',scNight:'Night Care',scWake:'Greet & Wake',scUp:'Standby Up',
    hLed:'Ring Lighting (WS2812B)',lColor:'Color',lBri:'Bright',lCt:'Temp',lSpd:'Speed',lWid:'Width',lAim:'Aim',
    ledNote:'6500 K is raw white; lower values are warmer. Saved across reboots. Aim follows clock view: 0=top, 90=right, 180=bottom. "World-Lock" keeps beam direction steady.',
    hJoints:'5-DOF Joint Control (deg, shoulder 90° = straight up)',lSpeed:'Speed',lAcc:'Accel',hAct:'Preset Actions',bStop:'Stop',bCalib:'Set Zero…',
    calibMsg:'Write current pose to 5-axis EEPROM as 2048 zero. Disable torque and hold the arm straight up before confirming.',bCalibYes:'Write Zero',bCancel:'Cancel',
    jointNote:'Torque is OFF by default on boot. After re-seating horns, disable torque, hold straight up, then click Set Zero.',
    hTele:'Bus Telemetry',thJ:'Joint',thDeg:'Deg',thTick:'Ticks',thLoad:'Load',
    hCam:'Vision Stream (OV2640)',camSnap:'Capture',camVf:'V-Flip',camHm:'H-Mirror',camTip:'Click "Start Stream" or "Capture" to preview camera',
    camNote:'Stream URL: <code>http://&lt;IP&gt;:81/stream</code> (QVGA 320×240 for OpenCV)',
    hProg:'Motion Sequencer',bPstop:'Stop',lLoop:'Loop',
    progNote:'One command per line: <b>action</b> (up/wake…) · <b>wait 800</b> (ms) · <b>led rainbow bri=7</b> or <b>led solid #ff8800</b> · <b>pose yaw=30 wrist=20 speed=600</b> · <b>#</b> comment.',
    fSite:'ansv.net',fCol:'5-DOF Robotic Lamp Series ↗',
    recStart:'● Record',recStop:'■ Stop Rec',recPlay:'▶ Replay',recPlaying:'■ Stop',recExp:'↓ To Script',mSteady:'Steady Speed',mRaw:'1:1 Raw',
    recEmpty:'Empty (Record disables torque for hand-guiding)',recLive:'Recording · ',recReady:'Ready · ',recPts:' pts (',
    connWait:'Connecting',connOk:'Connected',connRe:'Reconnecting…',idle:'Idle',actPfx:'Action: ',tqOn:'Torque ON',tqOff:'Torque OFF',
    camOn:'Start Stream',camOff:'Stop Stream',play:'\u25B6 Run',playing:'Running…',done:'Done',stopped:'Stopped',
    tgt:'target',cur:'actual',ap:'AP ',leds:' LEDs',up:'up ',free:' · free ',rssi:' kB · RSSI ',floor:' · floor guard',linePfx:'Line ',lineSfx:': '}
};
const JNAMES={
  zh:{yaw:'底座偏航 (yaw)',shoulder:'肩关节 (shoulder)',elbow:'肘关节 (elbow)',wrist:'腕关节 (wrist)',roll:'灯头滚转 (roll)'},
  en:{yaw:'Base Yaw',shoulder:'Shoulder',elbow:'Elbow',wrist:'Wrist',roll:'Head Roll'}
};
const MODES=[['off','关闭','Off'],['solid','常亮','Solid'],['breathe','呼吸','Breathe'],['rainbow','彩虹','Rainbow'],['comet','流星','Comet'],['chase','追逐','Chase'],['scanner','扫描','Scanner'],['sparkle','星闪','Sparkle'],['fire','火焰','Fire'],['follow','空间跟随','World-Lock'],['reactive','运动响应','Reactive']];
const ACTIONS=[['up','直立复位','Stand Up'],['lookdown','俯视桌面','Look Down'],['reach','前伸照明','Reach'],['wake','唤醒','Wake'],['scan','桌面扫描','Scan'],['spin','转圈','Spin'],['bounce','弹跳','Bounce'],['no','摇头','Shake No'],['yes','点头','Nod Yes'],['peek','探头张望','Peek']];
function t(k){return T[lang][k]||k;}
function send(o){if(ws&&ws.readyState===1)ws.send(JSON.stringify(o));}
function sendPose(){if(sending)return;sending=true;setTimeout(()=>{sending=false;send({pose:pend});pend={};},60);}
const mb=$('#modes');for(const[m,zh,en]of MODES){const b=document.createElement('button');b.textContent=lang==='en'?en:zh;b.dataset.m=m;b.dataset.zh=zh;b.dataset.en=en;b.onclick=()=>send({led:{mode:m}});mb.appendChild(b);}
const ab=$('#actions');for(const[n,zh,en]of ACTIONS){const b=document.createElement('button');b.textContent=lang==='en'?en:zh;b.dataset.zh=zh;b.dataset.en=en;b.onclick=()=>send({action:n});ab.appendChild(b);}
let camLive=false,running=false,run=0,recording=false,replaying=false,recN=0,recMs=0;
function updRecUI(){
  $('#recBtn').textContent=recording?t('recStop'):t('recStart');
  $('#recBtn').classList.toggle('danger',recording);
  $('#recPlay').textContent=replaying?t('recPlaying'):t('recPlay');
  $('#recPlay').classList.toggle('on',replaying);
  const dur=(recMs/1000).toFixed(1)+'s)';
  $('#recStat').textContent=recording?(t('recLive')+recN+t('recPts')+dur):(recN?(t('recReady')+recN+t('recPts')+dur):t('recEmpty'));
}
function applyLang(){
  document.documentElement.lang=lang==='en'?'en':'zh-CN';
  document.title=t('docTitle');
  document.querySelectorAll('[data-i]').forEach(el=>{const k=el.dataset.i;if(k==='ledNote'||k==='camNote'||k==='progNote')el.innerHTML=t(k);else el.textContent=t(k);});
  mb.querySelectorAll('button').forEach(b=>b.textContent=lang==='en'?b.dataset.en:b.dataset.zh);
  ab.querySelectorAll('button').forEach(b=>b.textContent=lang==='en'?b.dataset.en:b.dataset.zh);
  $('#langBtn').textContent=lang==='en'?'中文':'EN';
  $('#camOn').textContent=camLive?t('camOff'):t('camOn');
  $('#play').textContent=running?t('playing'):t('play');
  updRecUI();
  if(!ws||ws.readyState!==1)$('#conn').textContent=ws?t('connRe'):t('connWait');else $('#conn').textContent=t('connOk');
  if(built){joints.forEach(j=>{const el=$('#jl_'+j.name);if(el)el.textContent=JNAMES[lang][j.name]||j.name;const tl=$('#tl_'+j.name);if(tl)tl.textContent=t('tgt');const pl=$('#pl_'+j.name);if(pl)pl.textContent=t('cur');});}
  if(st)show(st);
}
$('#langBtn').onclick=()=>{lang=lang==='zh'?'en':'zh';localStorage.setItem('ansv_lang',lang);applyLang();};
$('#scWork').onclick=()=>{send({torque:true});send({action:'reach'});send({led:{mode:'solid',color:'#fff3e0',bri:200,ct:4500}});};
$('#scNight').onclick=()=>{send({torque:true});send({action:'lookdown'});send({led:{mode:'solid',color:'#ffb15c',bri:45,ct:2700}});};
$('#scWake').onclick=()=>{send({torque:true});send({action:'wake'});send({led:{mode:'reactive',color:'#38bdf8',bri:150}});};
$('#scUp').onclick=()=>{send({torque:true});send({action:'up'});send({led:{mode:'off'}});};
$('#col').oninput=e=>{send({led:{color:e.target.value}});$('#colv').textContent=e.target.value;};
$('#col2').oninput=e=>send({led:{color2:e.target.value}});
for(const[id,k]of[['bri','bri'],['spd','spd'],['wid','w'],['aim','aim']])$('#'+id).oninput=e=>{$('#'+id+'v').textContent=e.target.value;const o={};o[k]=+e.target.value;send({led:o});};
$('#ct').oninput=e=>{$('#ctv').textContent=e.target.value+' K';send({led:{ct:+e.target.value}});};
$('#speed').oninput=e=>{$('#speedv').textContent=e.target.value;send({speed:+e.target.value});};
$('#acc').oninput=e=>{$('#accv').textContent=e.target.value;send({acc:+e.target.value});};
$('#torque').onclick=()=>send({torque:!(st&&st.torque)});
$('#stop').onclick=()=>send({action:''});
$('#calib').onclick=()=>{$('#calibBox').hidden=false;};
$('#calibNo').onclick=()=>{$('#calibBox').hidden=true;};
$('#calibYes').onclick=()=>{$('#calibBox').hidden=true;send({calib:[]});};
const camImg=$('#camImg'),camTip=$('#camTip');
camImg.onerror=()=>{camImg.style.display='none';camTip.style.display='block';};
function camUrl(p){return 'http://'+location.hostname+':81'+p;}
function setCamOri(){fetch('/api/cam?vflip='+($('#camVf').checked?1:0)+'&hmirror='+($('#camHm').checked?1:0));}
$('#camVf').onchange=setCamOri;$('#camHm').onchange=setCamOri;
$('#camOn').onclick=()=>{camLive=!camLive;$('#camOn').textContent=camLive?t('camOff'):t('camOn');$('#camOn').classList.toggle('on',camLive);if(camLive){camImg.src=camUrl('/stream?_='+Date.now());camImg.style.display='block';camTip.style.display='none';}else{fetch('/api/cam?stop=1');camImg.src='';camImg.style.display='none';camTip.style.display='block';}};
$('#camSnap').onclick=()=>{camLive=false;$('#camOn').textContent=t('camOn');$('#camOn').classList.remove('on');fetch('/api/cam?stop=1').finally(()=>{camImg.src='/api/snap?_='+Date.now();camImg.style.display='block';camTip.style.display='none';});};
const prog=$('#prog');prog.value=['# One step per line / 每行一步','led reactive','wait 1000','up','lookdown','reach','wake','scan','spin','led rainbow bri=7','bounce','no','yes','peek','wait 1500','pose yaw=30 wrist=20 speed=600','wait 500','up','led sparkle bri=100',''].join('\n');
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
async function waitFor(pred,ms){const t0=Date.now();while(Date.now()-t0<ms){if(!running)return false;if(pred())return true;await sleep(60);}return false;}
function mark(i,txt){$('#line').textContent=txt;const lines=prog.value.split('\n');let p=0;for(let k=0;k<i;k++)p+=lines[k].length+1;if(i>=0&&document.activeElement!==prog)prog.setSelectionRange(p,p+lines[i].length);}
async function step(l){const w=l.trim().split(/\s+/);const c=w[0].toLowerCase();
 if(c==='wait'){await sleep(+w[1]||500);return;}
 if(c==='led'){const o={mode:w[1]||'off'};let nc=0;for(const x of w.slice(2)){const m=x.match(/^(\w+)=(.+)$/);if(m)o[m[1]]=isNaN(+m[2])?m[2]:+m[2];else o[nc++?'color2':'color']=x;}send({led:o});return;}
 if(c==='pose'){const o={};for(const x of w.slice(1)){const m=x.match(/^(\w+)=(-?[\d.]+)$/);if(m)o[m[1]]=+m[2];}send({pose:o});await sleep(150);
  await waitFor(()=>st&&st.joints.every(j=>!j.ok||!(j.name in o)||Math.abs(j.deg-j.target)<2.5),6000);return;}
 if(c==='replay'){const o={rep:true,steady:$('#recMode').value==='1',rate:+$('#recRate').value||1};for(const x of w.slice(1)){const m=x.match(/^(\w+)=(.+)$/);if(m){if(m[1]==='rate')o.rate=+m[2];else if(m[1]==='steady')o.steady=m[2]!=='0';}}send(o);await waitFor(()=>st&&st.rep,800);await waitFor(()=>st&&!st.rep,60000);return;}
 if(!ACTIONS.some(a=>a[0]===c)){$('#line').textContent='unknown step: '+l;await sleep(800);return;}
 send({action:c});await waitFor(()=>st&&st.action===c,600);await waitFor(()=>st&&st.action!==c,20000);}
async function play(){if(running)return;running=true;const my=++run;$('#play').textContent=t('playing');
 do{const lines=prog.value.split('\n');for(let i=0;i<lines.length&&running&&my===run;i++){const l=lines[i].trim();if(!l||l[0]==='#')continue;mark(i,t('linePfx')+(i+1)+t('lineSfx')+l);await step(l);}}while(running&&my===run&&$('#loop').checked);
 if(my===run){running=false;$('#play').textContent=t('play');$('#line').textContent=t('done');}}
$('#play').onclick=play;$('#pstop').onclick=()=>{running=false;run++;send({action:'',rep:false});$('#play').textContent=t('play');$('#line').textContent=t('stopped');};
$('#recBtn').onclick=()=>{running=false;run++;send({rec:!recording});};
$('#recPlay').onclick=()=>{running=false;run++;send({rep:!replaying,loop:$('#loop').checked,rate:+$('#recRate').value||1,steady:$('#recMode').value==='1'});};
$('#recExport').onclick=async()=>{
  const arr=await fetch('/api/rec').then(r=>r.json()).catch(()=>[]);
  if(!arr.length)return;
  const jn=['yaw','shoulder','elbow','wrist','roll'];
  const out=['# Onboard Kinesthetic Demo ('+arr.length+' pts)'];
  for(const f of arr){
    out.push('pose '+jn.map((k,i)=>k+'='+f.p[i]).join(' ')+' speed=1200');
    out.push('wait '+Math.min(2000,Math.max(50,f.dt)));
  }
  prog.value=out.join('\n')+'\n';
};
const strip=$('#strip');
function build(s){joints=s.joints;const jb=$('#joints');jb.innerHTML='';
for(const j of joints){const d=document.createElement('div');d.className='joint';
d.innerHTML='<label id="jl_'+j.name+'">'+(JNAMES[lang][j.name]||j.name)+'</label><span class="val"><span id="t_'+j.name+'"></span><small id="tl_'+j.name+'">'+t('tgt')+'</small><span id="p_'+j.name+'" style="margin-left:10px"></span><small id="pl_'+j.name+'">'+t('cur')+'</small></span><input type="range" id="j_'+j.name+'" min="'+j.min+'" max="'+j.max+'" step="0.5" value="'+j.target+'"><div class="lim"><span>'+j.min+'</span><span>ID '+j.id+'</span><span>'+j.max+'</span></div>';
jb.appendChild(d);d.querySelector('input').oninput=e=>{pend[j.name]=+e.target.value;sendPose();};}
strip.innerHTML='';for(let i=0;i<s.led.n;i++)strip.appendChild(document.createElement('i'));built=true;}
function show(s){st=s;if(!built)build(s);
if('rec'in s){recording=!!s.rec;replaying=!!s.rep;recN=s.recN||0;recMs=s.recMs||0;updRecUI();}
$('#act').textContent=s.action?t('actPfx')+s.action:t('idle');$('#torque').textContent=s.torque?t('tqOn'):t('tqOff');$('#torque').classList.toggle('on',s.torque);
$('#net').textContent=(s.wifi.ap?t('ap'):'')+s.wifi.ssid+' · '+s.wifi.ip+' · '+s.led.n+t('leds');
mb.querySelectorAll('button').forEach(b=>b.classList.toggle('on',b.dataset.m===s.led.mode));
if(document.activeElement.tagName!=='INPUT'){for(const j of s.joints)$('#j_'+j.name).value=j.target;$('#speed').value=s.speed;$('#speedv').textContent=s.speed;$('#acc').value=s.acc;$('#accv').textContent=s.acc;$('#bri').value=s.led.bri;$('#briv').textContent=s.led.bri;$('#spd').value=s.led.spd;$('#spdv').textContent=s.led.spd;$('#wid').value=s.led.w;$('#widv').textContent=s.led.w;$('#aim').value=s.led.aim;$('#aimv').textContent=s.led.aim;$('#ct').value=s.led.ct;$('#ctv').textContent=s.led.ct+' K';$('#col').value=s.led.color;$('#col2').value=s.led.color2;}
let rows='';for(const j of s.joints){$('#t_'+j.name).textContent=j.target.toFixed(1);$('#p_'+j.name).textContent=j.ok?j.deg.toFixed(1):'--';
const tc=j.temp>55?'bad':j.temp>45?'warn':'ok';rows+='<tr><td>'+j.name+'</td><td class="'+(j.ok?'ok':'bad')+'">'+j.id+(j.ok?'':' !')+'</td><td>'+(j.ok?j.deg.toFixed(1):'--')+'</td><td>'+j.ticks+'</td><td>'+j.load+'</td><td class="'+tc+'">'+j.temp+'</td><td>'+j.v.toFixed(1)+'</td><td>'+j.mA+'</td></tr>';}
$('#stat').innerHTML=rows;$('#sys').textContent=t('up')+s.up+' s'+t('free')+Math.round(s.heap/1024)+t('rssi')+s.wifi.rssi+' dBm'+(s.floorBlocked?t('floor'):'');
if(s.msg)$('#msg').textContent=s.msg;
if(s.leds){const c=strip.children;for(let i=0;i<c.length;i++){const r=parseInt(s.leds.substr(i*6,2),16),g=parseInt(s.leds.substr(i*6+2,2),16),b=parseInt(s.leds.substr(i*6+4,2),16);c[i].style.background='rgb('+Math.max(28,r)+','+Math.max(28,g)+','+Math.max(28,b)+')';}}}
function connect(){ws=new WebSocket('ws://'+location.host+'/ws');
ws.onopen=()=>{$('#conn').textContent=t('connOk');$('#conn').className='pill on';};
ws.onclose=()=>{$('#conn').textContent=t('connRe');$('#conn').className='pill bad';setTimeout(connect,1500);};
ws.onmessage=e=>{try{show(JSON.parse(e.data));}catch(err){}};}
applyLang();connect();
})();
</script></body></html>)HTML";
