// AquaPure Pilot: reconstructed 2026, NOT original firmware. Bench validation required.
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
 server.on("/",HTTP_GET,[]{server.send(200,"text/html",R"HTML(<!doctype html><meta name=viewport content='width=device-width'><h1>AquaPure Pilot | Bench console</h1><input id=t type=password placeholder='Control token'><button onclick="cmd('tare')">Tare empty bin</button><button onclick="cmd('arm')">Arm</button><button onclick="cmd('stop')">STOP</button><button onclick="cmd('auto')">Auto</button><button onclick="cmd('manual')">Manual</button><p>Hold a direction; release to stop.</p><div id=b></div><button onclick="cmd('collect')">Toggle conveyor</button><pre id=s></pre><script>let timer;function cmd(c){return fetch('/command?op='+c,{method:'POST',headers:{'X-Token':t.value}}).then(r=>r.text()).then(x=>console.log(x)).catch(()=>{});}function release(){clearInterval(timer);cmd('idle')}for(let c of ['forward','left','right','reverse']){let e=document.createElement('button');e.textContent=c;e.onpointerdown=()=>{clearInterval(timer);cmd(c);timer=setInterval(()=>cmd(c),200)};e.onpointerup=e.onpointercancel=e.onpointerleave=release;b.append(e)}window.onblur=release;setInterval(()=>fetch('/status').then(r=>r.json()).then(x=>s.textContent=JSON.stringify(x,null,2)).catch(()=>{}),500)</script>)HTML");});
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
