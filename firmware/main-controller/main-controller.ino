
#include <WiFi.h>
#include <WebServer.h>
#include <HX711.h>
// Revised pin map: see hardware/pin-configuration.md.
constexpr int LA=25, LB=26, RA=27, RB=13, CA=21, CB=19, TRIG=18, ECHO=35, DT=34, CLK=32;
constexpr int ENABLE=23; // wired to all used driver enable inputs; remove enable jumpers
constexpr float LIMIT_G=500; // provisional bench limit, not a rated payload
constexpr float COUNTS_PER_GRAM=0; // MUST calibrate, including sign, before arming
const char* SSID="4G-CPE-0B24", *PASS="12345678", *TOKEN="CHANGE_ME";
WebServer server(80); HX711 scale;
bool tared=false;
bool armed=false, automatic=false, collect=false, weightOK=false, rangeOK=false;
float grams=0, cm=0; int left=0,right=0; unsigned long lease=0, weightAt=0, rangeAt=0, visionAt=0;
int target=0; bool seen=false;
void pairMotor(int a,int b,int d){ digitalWrite(a,LOW);digitalWrite(b,LOW);if(d>0)digitalWrite(a,HIGH);if(d<0)digitalWrite(b,HIGH); }
void stopAll(){digitalWrite(ENABLE,LOW);pairMotor(LA,LB,0);pairMotor(RA,RB,0);pairMotor(CA,CB,0);}
void disarm(){armed=false;automatic=false;collect=false;left=right=0;stopAll();}
bool fresh(unsigned long t,unsigned long ms){return millis()-t<ms;}
bool auth(){if(String(TOKEN)=="CHANGE_ME" || server.header("X-Token")!=TOKEN){server.send(403,"text/plain","Configure token / unauthorized");return false;}return true;}
bool safe(){return WiFi.status()==WL_CONNECTED && tared && weightOK && rangeOK && fresh(weightAt,1000) && fresh(rangeAt,400) && grams<LIMIT_G && cm>=25;}
void setup(){
 Serial.begin(115200); pinMode(ENABLE,OUTPUT);digitalWrite(ENABLE,LOW);
 for(int p:{LA,LB,RA,RB,CA,CB,TRIG}){pinMode(p,OUTPUT);digitalWrite(p,LOW);} pinMode(ECHO,INPUT);
 scale.begin(DT,CLK); if(COUNTS_PER_GRAM!=0)scale.set_scale(COUNTS_PER_GRAM);
 WiFi.mode(WIFI_STA);WiFi.begin(SSID,PASS); const char* headers[]={"X-Token"};server.collectHeaders(headers,1);
 server.on("/",HTTP_GET,[]{server.send(200,"text/html",R"HTML(<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>AquaPure | Control</title><style>
*{box-sizing:border-box}body{margin:0;background:#081523;color:#e4f3fa;font:16px system-ui}main{max-width:1050px;margin:auto;padding:24px}header{border-bottom:1px solid #294658;padding-bottom:20px}h1{margin:0;color:#75e4ed}small{color:#a5bbc9}section{background:#102638;border:1px solid #294658;border-radius:12px;padding:18px;margin:14px 0} .grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(240px,1fr));gap:14px}.grid section{margin:0}button,input{font:inherit;padding:12px;border-radius:7px;border:1px solid #427084;background:#18394c;color:white;margin:4px}button{cursor:pointer;touch-action:none}button:disabled{opacity:.4}button.stop{background:#9d2638}strong{font-size:30px;display:block}img{width:100%;max-height:360px;object-fit:contain}progress{width:100%;accent-color:#40cbd4}#msg{overflow-wrap:anywhere}label{display:block}input{max-width:95%}</style><main><header><small>MARINE ROBOTICS / RECONSTRUCTED 2026</small><h1>AquaPure Pilot</h1><p>Surface cleaning · Control station</p><label><input type="checkbox" id="sim" checked> Simulation (no hardware commands)</label><label>Control token <input id="token" type="password" autocomplete="off"></label><p id="msg" role="status">Simulation ready</p></header><section><div class="grid"><div>Controller<strong id="state">DISARMED</strong></div><div>Waste load<strong id="weight">0 g</strong><progress id="capacity" max="500" value="0"></progress><small>500 g provisional limit</small></div><div>Obstacle range<strong id="range">—</strong></div></div></section><div class="grid"><section><h2>Navigation</h2><button data-op="tare">Tare</button><button data-op="arm">Arm</button><button class="stop" data-op="stop">STOP</button><p><button data-op="manual">Manual</button><button data-op="auto">Automatic</button></p><p>Hold to drive; release to idle.</p><button data-dir="forward">↑ Forward</button><br><button data-dir="left">← Left</button><button data-dir="reverse">↓ Reverse</button><button data-dir="right">Right →</button><p><button data-op="collect">Toggle conveyor</button></p><small>Automatic mode requires the laptop vision bridge. Conveyor and manual motion expire with the firmware lease.</small></section><section><h2>Camera</h2><input id="cam" placeholder="http://camera-ip/stream"><button id="view">View stream</button><img id="feed" alt="Camera stream not connected"><p>Raw camera view. YOLO overlays appear in the laptop application.</p></section></div></main><script>
const $=id=>document.getElementById(id);let timer=null,busy=false,epoch=0,model={armed:false,auto:false,grams:0,cm:100,weightValid:true,rangeValid:true},last=0;
function render(s){$('state').textContent=s.armed?(s.auto?'AUTO':'MANUAL'):'DISARMED';$('weight').textContent=s.weightValid?Number(s.grams).toFixed(0)+' g':'INVALID';$('capacity').value=s.weightValid?Math.max(0,s.grams):0;$('range').textContent=s.rangeValid?Number(s.cm).toFixed(0)+' cm':'INVALID'}
async function cmd(op){if($('sim').checked){if(op==='arm')model.armed=true;if(op==='stop')model.armed=model.auto=false;if(op==='auto'&&model.armed)model.auto=true;if(op==='manual')model.auto=false;last=Date.now();$('msg').textContent='SIMULATION: '+op;render(model);return}try{let r=await fetch('/command?op='+op,{method:'POST',headers:{'X-Token':$('token').value},signal:AbortSignal.timeout(600)});$('msg').textContent=r.status+' '+await r.text()}catch(e){$('msg').textContent='Command link failed; firmware timeout applies'}}
function release(){epoch++;if(timer!==null){clearInterval(timer);timer=null;cmd('idle')}}
for(const b of document.querySelectorAll('[data-op]'))b.onclick=()=>{release();cmd(b.dataset.op)};
for(const b of document.querySelectorAll('[data-dir]')){b.onpointerdown=e=>{release();b.setPointerCapture(e.pointerId);let n=++epoch;const tick=async()=>{if(busy||n!==epoch)return;busy=true;await cmd(b.dataset.dir);busy=false;if(n!==epoch)cmd('idle')};timer=setInterval(tick,200);tick()};b.onpointerup=b.onpointercancel=b.onlostpointercapture=release}
window.addEventListener('blur',release);document.addEventListener('visibilitychange',()=>{if(document.hidden)release()});$('sim').onchange=()=>{release();model.armed=model.auto=false;render(model);$('msg').textContent=$('sim').checked?'Simulation enabled':'Live mode: use ESP32-hosted page'};$('view').onclick=()=>{if(!$('sim').checked)$('feed').src=$('cam').value;else $('msg').textContent='Camera disabled in simulation'};
async function poll(){if($('sim').checked){if(Date.now()-last>750)model.armed=model.auto=false;render(model)}else{try{let r=await fetch('/status',{signal:AbortSignal.timeout(500)});if(!r.ok)throw Error();render(await r.json())}catch(e){$('state').textContent='OFFLINE';$('weight').textContent='—';$('range').textContent='—';$('capacity').value=0}}setTimeout(poll,500)}poll();
</script></html>
)HTML");});
 server.on("/status",HTTP_GET,[]{String s="{\"armed\":"+String(armed?"true":"false")+",\"auto\":"+String(automatic?"true":"false")+",\"grams\":"+String(grams)+",\"cm\":"+String(cm)+",\"weightValid\":"+String(weightOK?"true":"false")+",\"rangeValid\":"+String(rangeOK?"true":"false")+"}";server.send(200,"application/json",s);});
 server.on("/command",HTTP_POST,[]{if(!auth())return;String op=server.arg("op");
 if(op=="stop"){disarm();}else if(op=="tare" && !armed && COUNTS_PER_GRAM!=0 && scale.is_ready()){scale.set_offset(scale.read());tared=true;weightOK=false;}
 else if(op=="arm" && safe()){armed=true;automatic=false;lease=millis();}
 else if(!armed){server.send(409,"text/plain","Not armed / check sensors");return;}
 else if(op=="auto"){automatic=true;collect=false;left=right=0;seen=false;lease=millis();}
 else if(op=="manual"){automatic=false;collect=false;left=right=0;lease=millis();}
 else if(op=="idle"){left=right=0;collect=false;lease=millis();}
 else if(!automatic && op=="collect"){collect=!collect;lease=millis();}
 else if(!automatic && (op=="forward"||op=="reverse"||op=="left"||op=="right")){left=(op=="reverse"||op=="left")?-1:1;right=(op=="reverse"||op=="right")?-1:1;lease=millis();}
 else {server.send(400,"text/plain","Invalid command");return;}server.send(200,"text/plain","OK");});
 server.on("/vision",HTTP_POST,[]{if(!auth())return;if(!armed||!automatic||!server.hasArg("seen")||!server.hasArg("offset")){server.send(409,"text/plain","Auto not armed or missing fields");return;}String v=server.arg("offset");char* end;long n=strtol(v.c_str(),&end,10);if(v.length()==0||*end||n<-100||n>100||(server.arg("seen")!="0"&&server.arg("seen")!="1")){server.send(400,"text/plain","Invalid vision data");return;}target=n;seen=server.arg("seen")=="1";visionAt=lease=millis();server.send(200,"text/plain","OK");});
 server.begin();
}
void loop(){

 if(COUNTS_PER_GRAM!=0 && scale.is_ready()){long raw=scale.read();grams=(raw-scale.get_offset())/COUNTS_PER_GRAM;weightOK=isfinite(grams)&&grams>=-10&&grams<10000;weightAt=millis();}
 static unsigned long ping=0;if(millis()-ping>=100){ping=millis();digitalWrite(TRIG,LOW);delayMicroseconds(2);digitalWrite(TRIG,HIGH);delayMicroseconds(10);digitalWrite(TRIG,LOW);unsigned long us=pulseIn(ECHO,HIGH,25000);cm=us*0.0343f/2;rangeOK=us>0&&cm>=2&&cm<=400;rangeAt=millis();}
 server.handleClient();
 if(!armed||!safe()||!fresh(lease,750)){disarm();return;}
 if(automatic){if(!fresh(visionAt,750)||!seen){left=right=0;collect=false;}else{left=target<-20?0:1;right=target>20?0:1;collect=abs(target)<=20;}}
 static int pl=0,pr=0,pc=0;int c=collect?1:0;if(left!=pl||right!=pr||c!=pc){digitalWrite(ENABLE,LOW);delay(20);pairMotor(LA,LB,left);pairMotor(RA,RB,right);pairMotor(CA,CB,c);pl=left;pr=right;pc=c;}else if(digitalRead(ENABLE)==LOW){pairMotor(LA,LB,left);pairMotor(RA,RB,right);pairMotor(CA,CB,c);}digitalWrite(ENABLE,HIGH);
}
