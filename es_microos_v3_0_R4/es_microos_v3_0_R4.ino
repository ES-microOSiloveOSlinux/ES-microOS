#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"
#include "RTC.h"
#include <WiFiS3.h>
#include <ArduinoBLE.h>
#include <EEPROM.h>
#include <Servo.h>
#include <Keyboard.h>
#include <Mouse.h>
#include <OPAMP.h>
#include <Arduino_CAN.h>

// --- CONFIGURAZIONE DISPLAY E MATRICE ---
#define I2C_ADDR 0x27
LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);
ArduinoLEDMatrix matrix;

// --- CONFIGURAZIONE HARDWARE (Pulsanti + Joystick) ---
const int PIN_BTN_DOWN = 5;    // Pulsante scorrimento menu principale
const int PIN_BTN_SELECT = 7;  // Pulsante conferma principale del sistema
const int PIN_JOY_X = A0;      // Asse X del Joystick (Musica: Avanti/Indietro)
const int PIN_JOY_SW = 6;      // Pulsante centrale del Joystick (Play/Pausa / Azione)
const int PIN_BUZZER = 9;      // Uscita audio Buzzer

// --- ACCESS POINT WEB ---
const char SSID_AP[] = "ArduinoR4";
const char PASS_AP[] = "arduino123"; // Cambiala prima dell'uso (minimo 8 caratteri)
WiFiServer server(80);

// Voci del Menu Principale (13 Elementi)
const int TOTAL_ITEMS = 13;
const char* menuItems[TOTAL_ITEMS] = {
  "1. Info Sistema",
  "2. Specifiche",
  "3. Orologio",
  "4. Cronometro",
  "5. Meteo (Brolo)",
  "6. Stato Wireless",
  "7. Click LED",
  "8. Dino Jump",
  "9. Super Risparmio",
  "10. Easter Egg",
  "11. Musica",
  "12. Griglia LED",
  "13. App Web"
};

int currentSelection = 0;
int currentLedPattern = 0;
bool lastStateDown = HIGH;
bool lastStateSelect = HIGH;

// --- INSERISCI QUI I DATI DEL TUO WI-FI ---
char ssid[] = "TuaReteWiFi";
char pass[] = "TuaPassword";

// Variabili per il Meteo Reale
String realMeteoCache = "Non aggiornato";

// Variabili per Web App / Matrice / Servo / CAN / OpAmp
Servo servo;
uint8_t fb[8][12];
int anim = 0, passo = 0;
unsigned long tAnim = 0;
bool opaOn = false, canOn = false;
bool jiggle = false;
unsigned long tMouse = 0;
String primo = "";

// --- DISEGNI PER MATRICE LED 12x8 ---
uint8_t ledHeart[8][12] = {
  {0,0,1,1,0,0,0,0,1,1,0,0},
  {0,1,1,1,1,0,0,1,1,1,1,0},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {0,1,1,1,1,1,1,1,1,1,1,0},
  {0,0,1,1,1,1,1,1,1,1,0,0},
  {0,0,0,1,1,1,1,1,1,0,0,0},
  {0,0,0,0,0,1,1,0,0,0,0,0}
};

uint8_t ledSmile[8][12] = {
  {0,0,0,1,1,1,1,1,1,0,0,0},
  {0,0,1,0,0,0,0,0,0,1,0,0},
  {0,1,0,0,1,0,0,1,0,0,1,0},
  {0,1,0,0,0,0,0,0,0,0,1,0},
  {0,1,0,1,0,0,0,0,1,0,1,0},
  {0,1,0,0,1,1,1,1,0,0,1,0},
  {0,0,1,0,0,0,0,0,0,1,0,0},
  {0,0,0,1,1,1,1,1,1,0,0,0}
};

uint8_t ledDino[8][12] = {
  {0,0,0,0,0,0,1,1,1,1,1,0},
  {0,0,0,0,0,0,1,0,1,1,1,0},
  {0,0,0,0,0,0,1,1,1,0,0,0},
  {0,1,0,0,0,1,1,1,1,1,0,0},
  {0,1,1,1,1,1,1,1,0,0,0,0},
  {0,0,1,1,1,1,1,0,0,0,0,0},
  {0,0,0,1,0,1,0,0,0,0,0,0},
  {0,0,0,1,0,1,0,0,0,0,0,0}
};

uint8_t ledMusic[8][12] = {
  {0,0,0,0,1,1,1,1,1,0,0,0},
  {0,0,0,0,1,0,0,0,1,0,0,0},
  {0,0,0,0,1,0,0,0,1,0,0,0},
  {0,0,0,0,1,0,0,0,1,0,0,0},
  {0,0,1,1,1,0,1,1,1,0,0,0},
  {0,1,1,1,1,0,1,1,1,0,0,0},
  {0,0,1,1,0,0,0,1,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

uint8_t ledOff[8][12] = {
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

uint8_t ledOnAll[8][12] = {
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1},
  {1,1,1,1,1,1,1,1,1,1,1,1}
};

byte dinoChar[8] = { B01111, B01111, B01100, B11111, B11100, B11111, B01010, B01010 };
byte cactoChar[8] = { B00100, B00101, B10101, B10111, B11100, B00100, B00100, B00100 };

// --- PAGINE HTML ---
const char PAGINA[] = R"HTML(<!DOCTYPE html><html lang="it"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>UNO R4 Control</title><style>*{box-sizing:border-box}body{margin:0 auto;max-width:620px;padding:12px;font:16px system-ui,sans-serif;background:#0d4f55;color:#fff}h1{font-size:28px;margin:8px 0}details{border-top:2px solid #4fb3b9;padding:10px 0}summary{font-size:19px;font-weight:700;cursor:pointer}button,input,select{font:inherit;margin:4px 2px;padding:10px;border:0;border-radius:6px}button{background:#f2c14e;color:#102a2c;font-weight:600}input[type=text]{width:100%}input[type=number]{width:90px}input[type=range]{width:70%;vertical-align:middle}#m{display:grid;grid-template-columns:repeat(12,1fr);gap:4px;background:#061f22;padding:8px;border-radius:8px}#m b{aspect-ratio:1;border-radius:50%;background:#1d3a3d;cursor:pointer}#m b.on{background:#ff4136}meter{width:65%;height:18px}#out{position:sticky;bottom:0;background:#fff;color:#102a2c;padding:10px;border-radius:6px;min-height:42px}</style></head><body><h1>UNO R4 Control</h1><p><a href="/g" style="color:#f2c14e;font-size:20px">Giochi e strumenti</a></p><div id="m"></div><button onclick="draw()">Mostra disegno</button><button onclick="fill(0)">Cancella</button><button onclick="fill(1)">Riempi</button><button onclick="c('save',bits())">Salva in EEPROM</button><button onclick="load()">Carica</button><details open><summary>Matrice LED</summary><input type="text" id="txt" maxlength="20" value="CIAO!"><button onclick="c('text',v('txt'))">Scorri testo</button><button onclick="c('anim',1)">Pioggia</button><button onclick="c('anim',2)">Onda</button><button onclick="c('anim',3)">Orologio binario</button><button onclick="c('anim',0)">Stop</button></details><details><summary>Pin digitali e PWM</summary><div id="d"></div><button onclick="c('off')">Spegni tutto</button><div id="p"></div></details><details><summary>Ingressi analogici (14 bit)</summary><div id="a"></div></details><details><summary>Suono e servo</summary><p>Buzzer sul pin 9</p><input type="number" id="hz" value="440"><button onclick="c('tone',v('hz'))">Suona</button><button onclick="c('tone',0)">Silenzio</button><button onclick="c('song')">Melodia</button><p>Servo sul pin 10</p><input type="range" max="180" value="90" onchange="c('servo',this.value)"></details><details><summary>Orologio, I2C, amplificatore, CAN</summary><button onclick="sync()">Sincronizza ora dal telefono</button><button onclick="c('i2c',0)">Scansiona A4/A5</button><button onclick="c('i2c',1)">Scansiona Qwiic</button><button onclick="c('opa',1)">OpAmp acceso</button><button onclick="c('opa',0)">OpAmp spento</button><button onclick="c('can')">Invia messaggio CAN</button><button onclick="c('canr')">Leggi CAN</button><button onclick="c('canoff')">Spegni CAN</button></details><details><summary>Tastiera e mouse USB</summary><input type="text" id="k" placeholder="Testo da scrivere sul PC"><button onclick="c('type',v('k'))">Scrivi</button><button onclick="c('key','e')">Invio</button><button onclick="c('key','d')">Mostra desktop (Windows)</button><br><button onclick="c('mouse',-40,0)">◀</button><button onclick="c('mouse',0,-40)">▲</button><button onclick="c('mouse',0,40)">▼</button><button onclick="c('mouse',40,0)">▶</button><button onclick="c('click')">Clic</button></details><details><summary>Sistema</summary><div id="s"></div><button onclick="c('demo')">Demo</button><button onclick="if(confirm('Riavviare?'))c('reset')">Riavvia scheda</button></details><div id="out">Pronto</div><script>const $=i=>document.getElementById(i),v=i=>$(i).value,led=Array(96).fill(0),dig={};async function c(cmd,a='',b=''){try{const r=await fetch(`/api?c=${cmd}&a=${encodeURIComponent(a)}&b=${encodeURIComponent(b)}`);const t=await r.text();$('out').textContent=t;return t}catch(e){$('out').textContent='Scheda non raggiungibile: controlla il Wi-Fi'}}const bits=()=>led.join(''),paint=()=>[...$('m').children].forEach((e,i)=>e.className=led[i]?'on':'');const draw=()=>c('draw',bits()),fill=x=>{led.fill(x);paint();draw()};async function load(){const t=await c('load');if(t&&t.length==96){[...t].forEach((x,i)=>led[i]=+x);paint();$('out').textContent='Disegno caricato'}}for(let i=0;i<96;i++){const e=document.createElement('b');e.onclick=()=>{led[i]^=1;paint();draw()};$('m').append(e)}for(let p=2;p<=13;p++){if([5,6,7,9].includes(p))continue;const e=document.createElement('button');e.textContent='D'+p;e.onclick=async()=>{const n=dig[p]?0:1,t=await c('dig',p,n);if(t&&t[0]=='D'){dig[p]=n;e.style.background=n?'#ff4136':''}};$('d').append(e)}for(const p of[3,11])$('p').insertAdjacentHTML('beforeend',`<div>PWM D${p} <input type="range" max="255" value="0" onchange="c('pwm',${p},this.value)"></div>`);for(let i=0;i<6;i++)$('a').insertAdjacentHTML('beforeend',`<div>A${i} <meter max="16383"></meter> <span></span></div>`);function sync(){const n=new Date();c('time',Math.floor(n/1000)-n.getTimezoneOffset()*60)}async function stato(){try{const s=await(await fetch('/s')).json();[...$('a').children].forEach((r,i)=>{const x=s.a[i];r.querySelector('meter').value=Math.max(x,0);r.querySelector('span').textContent=x<0?'in uso':(x*5/16383).toFixed(2)+' V'});$('s').textContent=`Ora ${s.t}, accesa da ${s.up} s`}catch(e){}setTimeout(stato,2000)}stato();</script></body></html>)HTML";

const char EXTRA[] = R"HTML(<!DOCTYPE html><html lang="it"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Giochi e strumenti</title><style>*{box-sizing:border-box}body{margin:0 auto;max-width:620px;padding:12px;font:16px system-ui,sans-serif;background:#0d4f55;color:#fff}a{color:#f2c14e}button,input{font:inherit;margin:3px;padding:10px;border:0;border-radius:6px}button{background:#f2c14e;color:#102a2c;font-weight:600}h2{font-size:18px;border-top:2px solid #4fb3b9;padding-top:10px}#m{display:grid;grid-template-columns:repeat(12,1fr);gap:3px;background:#061f22;padding:6px;border-radius:8px}#m b{aspect-ratio:1;border-radius:50%;background:#1d3a3d}#m b.on{background:#ff4136}#top{position:sticky;top:0;background:#0d4f55;padding-bottom:4px}#pad{text-align:center}#pad button{min-width:58px}</style></head><body><a href="/">Torna ai controlli</a><div id="top"><div id="m"></div><div id="pad"><button onclick="k('L')">◀</button><button onclick="k('U')">▲</button><button onclick="k('D')">▼</button><button onclick="k('R')">▶</button><button onclick="k('O')">OK</button><button onclick="stop()">Stop</button></div><div id="out">Scegli qualcosa</div></div><h2>Giochi</h2><div id="g"></div><h2>Utili</h2><div id="u"></div><input id="t" placeholder="Testo, nome o data AAAA-MM-GG"><h2>Telecomando PC (cavo USB)</h2><div id="r"></div><script>const $=i=>document.getElementById(i),R=n=>Math.random()*n|0,say=s=>$('out').textContent=s,txt=()=>$('t').value;let f=Array(96).fill(0),timer,key=()=>{},busy=0;async function api(c,a='',b=''){try{return await(await fetch(`/api?c=${c}&a=${encodeURIComponent(a)}&b=${b}`)).text()}catch(e){return 'Scheda non raggiungibile'}}for(let i=0;i<96;i++){const e=document.createElement('b');e.onclick=()=>{f[i]^=1;show()};$('m').append(e)}async function show(){[...$('m').children].forEach((e,i)=>e.className=f[i]?'on':'');if(busy)return;busy=1;await api('draw',f.join(''));busy=0}const cls=()=>f.fill(0),px=(x,y)=>{if(x>=0&&x<12&&y>=0&&y<8)f[y*12+x]=1};const k=d=>key(d);function stop(){clearInterval(timer);clearTimeout(timer);key=()=>{}}const loop=(fn,ms)=>timer=setInterval(fn,ms);const N=['111101101101111','010110010010111','111001111100111','111001111001111','101101111001001','111100111001111','111100111101111','111001001001001','111101111101111','111101111001111'];function num(n){cls();const s=String(n).slice(-3);[...s].forEach((c,j)=>[...N[c]].forEach((b,i)=>{if(+b)px(j*4+i%3+(12-s.length*4+1>>1),1+(i/3|0))}));show()}function icon(h){cls();h.forEach((r,y)=>{for(let x=0;x<8;x++)if(r>>(7-x)&1)px(x+2,y)});show()}const SI=[0,0x66,0xff,0xff,0x7e,0x3c,0x18,0],NO=[0x3c,0x42,0x85,0x89,0x91,0xa1,0x42,0x3c],OK=[0,1,2,4,0x88,0x50,0x20,0],FELICE=[0,0x66,0x66,0,0x81,0x42,0x3c,0],TRISTE=[0,0x66,0x66,0,0x3c,0x42,0x81,0];function snake(){let s=[[3,4]],d=[1,0],food=[8,4];key=c=>{const n={L:[-1,0],R:[1,0],U:[0,-1],D:[0,1]}[c];if(n&&(n[0]+d[0]||n[1]+d[1]))d=n};loop(()=>{const h=[(s[0][0]+d[0]+12)%12,(s[0][1]+d[1]+8)%8];if(s.some(p=>p+''==h+'')){stop();say('Fine! Punti: '+(s.length-1));return}s.unshift(h);if(h+''==food+''){do food=[R(12),R(8)];while(s.some(p=>p+''==food+''))}else s.pop();cls();[...s,food].forEach(p=>px(...p));show()},450)}function pong(){let p=3,x=6,y=3,dx=-1,dy=1,n=0;key=c=>{if(c=='U')p=Math.max(0,p-1);if(c=='D')p=Math.min(5,p+1)};loop(()=>{if(y+dy<0||y+dy>7)dy=-dy;if(x+dx>11)dx=-1;if(x+dx==0&&y+dy>=p&&y+dy<p+3){dx=1;n++}x+=dx;y+=dy;if(x<0){stop();say('Perso! Rimbalzi: '+n);return}cls();px(x,y);for(let i=0;i<3;i++)px(0,p+i);show()},400)}function tetris(){const P=[[[0,0],[1,0],[0,1],[1,1]],[[-1,0],[0,0],[1,0],[2,0]],[[-1,0],[0,0],[1,0],[0,1]],[[-1,0],[0,0],[0,1],[1,1]],[[-1,0],[0,0],[1,0],[1,1]]];let b=[],n=0,p,x,y;const nuovo=()=>{p=P[R(5)];x=3;y=1};const libero=(q,a,c)=>q.every(([i,j])=>{const u=a+i,v=c+j;return u>=0&&u<8&&v>=0&&v<12&&!b.includes(u+v*8)});const disegna=()=>{cls();b.forEach(v=>px(v/8|0,7-v%8));p.forEach(([i,j])=>px(y+j,7-x-i));show()};nuovo();say('Gira la scheda in verticale. ▲ ruota');key=c=>{if(c=='L'&&libero(p,x-1,y))x--;if(c=='R'&&libero(p,x+1,y))x++;if(c=='U'){const q=p.map(([i,j])=>[-j,i]);if(libero(q,x,y))p=q}if(c=='D')while(libero(p,x,y+1))y++;disegna()};loop(()=>{if(libero(p,x,y+1))y++;else{p.forEach(([i,j])=>b.push(x+i+(y+j)*8));for(let r=0;r<12;r++)if(b.filter(v=>(v/8|0)==r).length==8){b=b.filter(v=>(v/8|0)!=r).map(v=>(v/8|0)<r?v+8:v);n++}nuovo();if(!libero(p,x,y)){stop();say('Fine! Righe: '+n);return}}disegna()},650)}function labirinto(){const W=23,H=15,g=Array(W*H).fill(1);const scava=(x,y)=>{g[y*W+x]=0;for(const[a,b]of[[2,0],[-2,0],[0,2],[0,-2]].sort(()=>Math.random()-.5)){const u=x+a,v=y+b;if(u>0&&u<W&&v>0&&v<H&&g[v*W+u]){g[(y+b/2)*W+x+a/2]=0;scava(u,v)}}};scava(1,1);let x=1,y=1,l=0;const dis=()=>{cls();const ox=Math.max(0,Math.min(W-12,x-5)),oy=Math.max(0,Math.min(H-8,y-3));for(let j=0;j<8;j++)for(let i=0;i<12;i++)if(g[(j+oy)*W+i+ox])px(i,j);if(l^=1)px(x-ox,y-oy);show()};key=c=>{const[a,b]={L:[-1,0],R:[1,0],U:[0,-1],D:[0,1]}[c]||[0,0];if(!g[(y+b)*W+x+a]){x+=a;y+=b}if(x==W-2&&y==H-2){stop();say('Uscita trovata!');icon(FELICE)}};loop(dis,350)}function vita(){if(!f.includes(1))f=f.map(()=>+(R(3)==0));loop(()=>{f=f.map((c,i)=>{const x=i%12,y=i/12|0;let n=0;for(let a=-1;a<2;a++)for(let b=-1;b<2;b++)if(a||b)n+=f[(y+b+8)%8*12+(x+a+12)%12];return+(n==3||c&&n==2)});show()},500)}function riflessi(){let t=0;cls();show();say('Premi OK appena vedi il quadrato');key=c=>{if(c!='O')return;say(t?'Tempo (rete compresa): '+(Date.now()-t)+' ms':'Troppo presto!');stop()};timer=setTimeout(()=>{t=Date.now();f.fill(1);show()},2000+R(4000))}function cucciolo(){let fame=3,gioia=5;say('◀ dai da mangiare, ▶ gioca');key=c=>{if(c=='L')fame=Math.max(0,fame-2);if(c=='R')gioia=Math.min(8,gioia+2)};let n=0;loop(()=>{if(++n%10==0){fame=Math.min(8,fame+1);gioia=Math.max(0,gioia-1)}icon(fame<5&&gioia>3?FELICE:TRISTE);say('Fame '+fame+'/8, gioia '+gioia+'/8')},1000)}function cassaforte(){const s=[0,0,0].map(()=>R(10)).join('');let n=0;say('Scrivi 3 cifre nel campo, poi OK');key=c=>{if(c!='O')return;const t=txt();if(t.length!=3)return;n++;const giuste=[...t].filter((d,i)=>d==s[i]).length;const comuni=[...'0123456789'].reduce((a,d)=>a+Math.min(t.split(d).length-1,s.split(d).length-1),0);say(giuste==3?'Aperta in '+n+' tentativi!':`Al posto giusto: ${giuste}, presenti ma spostate: ${comuni-giuste}`);icon(giuste==3?OK:NO)}}const dado=()=>num(1+R(6));const oracolo=()=>api('text',['SI','NO','FORSE','CHIEDI DOPO','SICURO','MEGLIO DI NO'][R(6)]);function quiz(){say('Scrivi il nome, poi OK per prenotarti');key=async c=>{if(c=='O')say(await api('buzz',txt()||'Anonimo'))}}function conto(s){loop(()=>{if(--s<=0){stop();icon(OK);api('song');say('Tempo!')}else{num(s>60?Math.ceil(s/60):s)}},1000)}function timerMin(){conto(60*(+txt()||5))}const pomodoro=()=>conto(1500);function giorni(){const g=Math.ceil((new Date(txt()||'2027-01-01')-Date.now())/864e5);isNaN(g)?say('Data non valida'):(num(Math.max(0,g)),say('Mancano '+g+' giorni'))}function metronomo(){const b=Math.min(240,+txt()||90);let n=0;loop(()=>{api('beat');cls();for(let y=0;y<8;y++)for(let x=0;x<6;x++)px(x+(n&1)*6,y);n++;show()},60000/b)}function respira(){let n=0;loop(()=>{const p=n++%8,s=p<4?p:7-p;cls();for(let x=5-s;x<=6+s;x++){px(x,3-s);px(x,4+s)}for(let y=3-s;y<=4+s;y++){px(5-s,y);px(6+s,y)}show();say(p<4?'Inspira':'Espira')},1200)}async function morse(){const M='.- -... -.-. -.. . ..-. --. .... .. .--- -.- .-.. -- -. --- .--. --.- .-. ... - ..- ...- .-- -..- -.-- --..'.split(' ');key=()=>{};const zz=ms=>new Promise(r=>setTimeout(r,ms));for(const ch of txt().toUpperCase()){const c=M[ch.charCodeAt(0)-65];for(const s of c||''){await api('dig',13,1);await zz(s=='.'?150:450);await api('dig',13,0);await zz(150)}await zz(c?400:900)}say('Morse inviato')}const cesare=()=>say(txt().replace(/[a-z]/gi,c=>{const b=c<'a'?65:97;return String.fromCharCode((c.charCodeAt(0)-b+3)%26+b)}));const decifra=()=>say(txt().replace(/[a-z]/gi,c=>{const b=c<'a'?65:97;return String.fromCharCode((c.charCodeAt(0)-b+23)%26+b)}));function antenna(){const h=Array(12).fill(0);say('Filo su A1, toccalo');loop(async()=>{const v=+await api('ad');h.shift();h.push(v);cls();h.forEach((v,x)=>px(x,7-(v>>11)));show()},300)}let anim=[];const foto=()=>{anim.push([...f]);say('Fotogrammi: '+anim.length)};function play(){let i=0;if(anim.length)loop(()=>{f=[...anim[i++%anim.length]];show()},400)}const pulisci=()=>{cls();show();anim=[]};const primi=async()=>{say('Calcolo...');say(await api('primi'))};const sveglio=async()=>say(await api('jiggle'));const azzera=async()=>say(await api('buzzr'));function voce(box,nome,fn){const b=document.createElement('button');b.textContent=nome;b.onclick=()=>{stop();fn()};$(box).append(b)}Object.entries({Snake:snake,Pong:pong,Tetris:tetris,Labirinto:labirinto,'Gioco della vita':vita,Riflessi:riflessi,Cucciolo:cucciolo,Cassaforte:cassaforte,Dado:dado,Oracolo:oracolo,'Pulsante quiz':quiz,'Azzera quiz':azzera}).forEach(([n,x])=>voce('g',n,x));Object.entries({'Timer (minuti)':timerMin,Pomodoro:pomodoro,'Giorni alla data':giorni,Metronomo:metronomo,Respirazione:respira,Occupato:()=>icon(NO),Libero:()=>icon(OK),Cuore:()=>icon(SI),Morse:morse,Cifra:cesare,Decifra:decifra,Antenna:antenna,'Aggiungi fotogramma':foto,'Riproduci':play,'Pulisci':pulisci,'Test velocità':primi}).forEach(([n,x])=>voce('u',n,x));for(const[n,a]of[['Slide indietro','L'],['Slide avanti','R'],['Play/Pausa','S']])voce('r',n,()=>api('key',a));voce('r','Scrivi il testo',()=>api('type',txt()));voce('r','Saluti',()=>api('type','Cordiali saluti'));voce('r','Anti-standby',sveglio);</script></body></html>)HTML";

// --- FUNZIONI DI SUPPORTO ---
int meseToInt(Month m) {
  switch (m) {
    case Month::JANUARY:   return 1;
    case Month::FEBRUARY:  return 2;
    case Month::MARCH:     return 3;
    case Month::APRIL:     return 4;
    case Month::MAY:       return 5;
    case Month::JUNE:      return 6;
    case Month::JULY:      return 7;
    case Month::AUGUST:    return 8;
    case Month::SEPTEMBER: return 9;
    case Month::OCTOBER:   return 10;
    case Month::NOVEMBER:  return 11;
    case Month::DECEMBER:  return 12;
    default:               return 1;
  }
}

void printLcdLine(uint8_t row, const char* text) {
  lcd.setCursor(0, row);
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", text ? text : "");
  lcd.print(buf);
}

void waitButtonRelease(int pin) {
  unsigned long start = millis();
  while (digitalRead(pin) == LOW && millis() - start < 1500) {
    BLE.poll();
    delay(10);
  }
}

void applyLedPattern(int patternIndex) {
  switch (patternIndex) {
    case 0: matrix.renderBitmap(ledHeart, 8, 12); break;
    case 1: matrix.renderBitmap(ledSmile, 8, 12); break;
    case 2: matrix.renderBitmap(ledDino, 8, 12); break;
    case 3: matrix.renderBitmap(ledMusic, 8, 12); break;
    case 4: matrix.renderBitmap(ledOff, 8, 12); break;
    default: matrix.renderBitmap(ledOff, 8, 12); break;
  }
}

void startBleAdvertising() {
  if (BLE.begin()) {
    BLE.setLocalName("ES-microOS");
    BLE.setDeviceName("ES-microOS");
    BLE.setAdvertisedServiceUuid("FFE0");
    BLE.advertise();
  }
}

void mostra() { matrix.renderBitmap(fb, 8, 12); }

void disegna(const String &s) {
  for (int i = 0; i < 96; i++) fb[i / 12][i % 12] = (i < (int)s.length() && s[i] == '1') ? 1 : 0;
  mostra();
}

void scorri(const String &s) {
  String clean = s.substring(0, 20);
  clean.replace("\r", " ");
  clean.replace("\n", " ");
  matrix.beginDraw();
  matrix.clear();
  matrix.stroke(0xFFFFFFFF);
  matrix.textScrollSpeed(70);
  matrix.textFont(Font_5x7);
  matrix.beginText(0, 1, 0xFFFFFF);
  matrix.print(" ");
  matrix.print(clean);
  matrix.println(" ");
  matrix.endText(SCROLL_LEFT);
  matrix.endDraw();
}

void animazione() {
  if (!anim || millis() - tAnim < 120) return;
  tAnim = millis();
  passo++;
  if (anim == 1) {
    for (int r = 7; r > 0; r--) memcpy(fb[r], fb[r - 1], 12);
    for (int c = 0; c < 12; c++) fb[0][c] = (random(8) == 0) ? 1 : 0;
  } else {
    memset(fb, 0, sizeof(fb));
    if (anim == 2) {
      for (int c = 0; c < 12; c++) {
        int row = (int)(3.5 + 3.4 * sin((c + passo) * 0.6));
        row = constrain(row, 0, 7);
        fb[row][c] = 1;
      }
    } else if (anim == 3) {
      RTCTime t;
      RTC.getTime(t);
      int n[3] = {t.getHour(), t.getMinutes(), t.getSeconds()};
      for (int i = 0; i < 6; i++) {
        int cifra = (i % 2) ? (n[i / 2] % 10) : (n[i / 2] / 10);
        for (int b = 0; b < 4; b++) fb[6 - b][i * 2] = (cifra >> b) & 1;
      }
    }
  }
  mostra();
}

String scanI2C(TwoWire &w) {
  String out = "Dispositivi I2C:";
  int trovati = 0;
  w.begin();
  for (int ind = 1; ind < 127; ind++) {
    w.beginTransmission(ind);
    int e = w.endTransmission();
    if (e == 0) { out += " 0x" + String(ind, HEX); trovati++; }
    else if (e == 4 || e == 5) return "Errore sul bus I2C: collega un modulo o controlla i fili";
  }
  return trovati ? out : "Nessun dispositivo I2C";
}

void melodia() {
  int note[] = {523, 659, 784, 1047};
  for (int n : note) { tone(PIN_BUZZER, n, 150); delay(180); }
  noTone(PIN_BUZZER);
}

bool pinValido(int p) {
  return p >= 2 && p <= 13 && p != 5 && p != 6 && p != 7 && p != PIN_BUZZER && !(canOn && (p == 10 || p == 13));
}

String comando(const String &c, const String &a, const String &b) {
  int x = a.toInt(), y = b.toInt();
  if (c == "draw") { anim = 0; disegna(a); return "Disegno mostrato"; }
  if (c == "save") {
    for (int b = 0; b < 12; b++) {
      uint8_t val = 0;
      for (int bit = 0; bit < 8; bit++) {
        int idx = b * 8 + bit;
        if (idx < (int)a.length() && a[idx] == '1') val |= (1 << bit);
      }
      EEPROM.update(b, val);
    }
    return "Salvato in EEPROM";
  }
  if (c == "load") {
    String s = "";
    s.reserve(96);
    for (int b = 0; b < 12; b++) {
      uint8_t val = EEPROM.read(b);
      for (int bit = 0; bit < 8; bit++) {
        s += ((val >> bit) & 1) ? '1' : '0';
      }
    }
    disegna(s);
    anim = 0;
    return s;
  }
  if (c == "anim") { anim = x; if (!x) disegna(""); return x ? "Animazione avviata" : "Animazione ferma"; }
  if (c == "dig") {
    if (!pinValido(x)) return "Pin occupato";
    if (x == 10) servo.detach();
    pinMode(x, OUTPUT);
    digitalWrite(x, y ? HIGH : LOW);
    return "D" + String(x) + (y ? " acceso" : " spento");
  }
  if (c == "pwm") {
    if (!pinValido(x)) return "Pin occupato";
    if (x == 10) servo.detach();
    int duty = constrain(y, 0, 255);
    analogWrite(x, duty);
    return "PWM D" + String(x) + " = " + String(duty);
  }
  if (c == "off") {
    servo.detach();
    noTone(PIN_BUZZER);
    for (int p = 2; p <= 13; p++) {
      if (pinValido(p)) {
        pinMode(p, OUTPUT);
        digitalWrite(p, LOW);
      }
    }
    return "Uscite spente";
  }
  if (c == "tone") {
    if (x > 30) {
      tone(PIN_BUZZER, x);
      return "Suono a " + String(x) + " Hz";
    } else {
      noTone(PIN_BUZZER);
      return "Silenzio";
    }
  }
  if (c == "song") { melodia(); return "Melodia suonata"; }
  if (c == "servo") {
    if (canOn) return "Pin 10 occupato dal CAN";
    if (!servo.attached()) servo.attach(10);
    int ang = constrain(x, 0, 180);
    servo.write(ang);
    return "Servo a " + String(ang) + " gradi";
  }
  if (c == "time") {
    unsigned long epoch = strtoul(a.c_str(), NULL, 10);
    if (epoch == 0) return "Timestamp non valido";
    RTCTime t((time_t)epoch);
    RTC.setTime(t);
    return "Ora sincronizzata";
  }
  if (c == "i2c") return scanI2C(x ? Wire1 : Wire);
  if (c == "opa") {
    if (x) {
      OPAMP.begin(OPAMP_SPEED_HIGHSPEED);
      opaOn = true;
      return "OpAmp attivo: A1(+) A2(-) A3(uscita)";
    } else {
      OPAMP.end();
      opaOn = false;
      return "OpAmp spento";
    }
  }
  if (c == "canoff") {
    if (canOn) {
      CAN.end();
      canOn = false;
    }
    return "CAN spento";
  }
  if (c == "can" || c == "canr") {
    if (!canOn) canOn = CAN.begin(CanBitRate::BR_500k);
    if (!canOn) return "CAN non avviato";
    servo.detach();
    if (c == "can") {
      uint8_t dati[] = {'C', 'I', 'A', 'O'};
      CanMsg m(CanStandardId(0x20), sizeof(dati), dati);
      return CAN.write(m) < 0 ? "Invio CAN fallito (serve un transceiver e un altro nodo)" : "Messaggio CAN inviato";
    }
    if (!CAN.available()) return "Nessun messaggio CAN";
    CanMsg m = CAN.read();
    String s = "ID 0x" + String(m.getStandardId(), HEX) + ":";
    for (int i = 0; i < m.data_length; i++) s += " " + String(m.data[i], HEX);
    return s;
  }
  if (c == "buzz") {
    if (primo == "") {
      primo = a.substring(0, 12);
      tone(PIN_BUZZER, 880, 200);
    }
    return "Primo: " + primo;
  }
  if (c == "buzzr") { primo = ""; return "Quiz azzerato"; }
  if (c == "beat") { tone(PIN_BUZZER, 1000, 30); return "ok"; }
  if (c == "ad") {
    analogReadResolution(14);
    int v = analogRead(A1);
    analogReadResolution(10);
    return String(v);
  }
  if (c == "jiggle") {
    jiggle = !jiggle;
    return jiggle ? "Anti-standby attivo" : "Anti-standby spento";
  }
  if (c == "primi") {
    unsigned long t = millis();
    int quanti = 0;
    for (long n = 2; n < 100000; n++) {
      bool ok = true;
      for (long d = 2; d * d <= n; d++) {
        if (n % d == 0) { ok = false; break; }
      }
      if (ok) quanti++;
    }
    return String(quanti) + " numeri primi sotto 100000 in " + String(millis() - t) + " ms";
  }
  if (c == "type") { Keyboard.print(a); return "Testo inviato al PC"; }
  if (c == "key") {
    if (a == "e") Keyboard.write(KEY_RETURN);
    else if (a == "L") Keyboard.write(KEY_LEFT_ARROW);
    else if (a == "R") Keyboard.write(KEY_RIGHT_ARROW);
    else if (a == "S") Keyboard.write(' ');
    else { Keyboard.press(KEY_LEFT_GUI); Keyboard.press('d'); delay(50); Keyboard.releaseAll(); }
    return "Tasto inviato";
  }
  if (c == "mouse") { Mouse.move(x, y, 0); return "Mouse spostato"; }
  if (c == "click") { Mouse.click(); return "Clic"; }
  return "Comando sconosciuto";
}

String decodifica(const String &s) {
  String o = "";
  o.reserve(s.length());
  for (unsigned i = 0; i < s.length(); i++) {
    if (s[i] == '%' && i + 2 < s.length()) {
      char h[3] = {s[i + 1], s[i + 2], 0};
      o += (char)strtol(h, NULL, 16);
      i += 2;
    } else if (s[i] == '+') {
      o += ' ';
    } else {
      o += s[i];
    }
  }
  return o;
}

String parametro(const String &url, const char *chiave) {
  String p1 = String("?") + chiave;
  String p2 = String("&") + chiave;
  int i = url.indexOf(p1);
  if (i < 0) i = url.indexOf(p2);
  if (i < 0) return "";
  i += strlen(chiave) + 1;
  int f = url.indexOf('&', i);
  return decodifica(f < 0 ? url.substring(i) : url.substring(i, f));
}

void invia(WiFiClient &cl, const char *tipo, const char *dati) {
  cl.print("HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: ");
  cl.print(tipo);
  cl.print("; charset=utf-8\r\n\r\n");
  size_t n = strlen(dati);
  for (size_t i = 0; i < n; i += 512) {
    cl.write((const uint8_t *)dati + i, min((size_t)512, n - i));
  }
}

String stato() {
  String j = "{\"a\":[";
  analogReadResolution(14);
  for (int i = 0; i < 6; i++) {
    bool occupato = (i == 0) || (i == 4) || (i == 5) || (i >= 1 && i <= 3 && opaOn);
    j += String(occupato ? -1 : analogRead(A0 + i));
    if (i < 5) j += ",";
  }
  analogReadResolution(10);
  RTCTime t;
  RTC.getTime(t);
  char ora[9];
  snprintf(ora, sizeof(ora), "%02d:%02d:%02d", t.getHour(), t.getMinutes(), t.getSeconds());
  return j + "],\"t\":\"" + ora + "\",\"up\":" + String(millis() / 1000) + "}";
}

void gestisci(WiFiClient &cl) {
  cl.setTimeout(200);
  String riga = cl.readStringUntil('\n');
  unsigned long t0 = millis();
  while (cl.connected() && millis() - t0 < 500) {
    String h = cl.readStringUntil('\n');
    if (h.length() <= 1) break;
  }
  int i = riga.indexOf(' '), f = riga.indexOf(' ', i + 1);
  if (i < 0 || f < 0) return;
  String url = riga.substring(i + 1, f);
  if (url == "/") invia(cl, "text/html", PAGINA);
  else if (url == "/g") invia(cl, "text/html", EXTRA);
  else if (url == "/s") invia(cl, "application/json", stato().c_str());
  else if (url.startsWith("/api?")) {
    String c = parametro(url, "c="), a = parametro(url, "a="), b = parametro(url, "b=");
    if (c == "text" || c == "demo" || c == "reset") {
      invia(cl, "text/plain", "Eseguo...");
      delay(20);
      cl.stop();
      anim = 0;
      if (c == "reset") NVIC_SystemReset();
      if (c == "demo") { melodia(); scorri("UNO R4 DEMO"); anim = 2; }
      else scorri(a.substring(0, 20));
    } else invia(cl, "text/plain", comando(c, a, b).c_str());
  }
}

void antiStandby() {
  if (jiggle && millis() - tMouse > 30000) {
    tMouse = millis();
    Mouse.move(1, 0, 0);
    Mouse.move(-1, 0, 0);
  }
}

// --- APP DEL SISTEMA ---
void showClockAndAlarm() {
  waitButtonRelease(PIN_BTN_SELECT);
  bool viewing = true;
  while (viewing) {
    RTCTime currentTime;
    RTC.getTime(currentTime);
    char line0[17];
    char line1[17];
    snprintf(line0, sizeof(line0), "Ora: %02d:%02d:%02d",
             currentTime.getHour(), currentTime.getMinutes(), currentTime.getSeconds());
    snprintf(line1, sizeof(line1), "%02d/%02d/%04d ESC",
             currentTime.getDayOfMonth(), meseToInt(currentTime.getMonth()), currentTime.getYear());
    printLcdLine(0, line0);
    printLcdLine(1, line1);
    for (int i = 0; i < 5 && viewing; i++) {
      BLE.poll();
      if (digitalRead(PIN_BTN_SELECT) == LOW) {
        viewing = false;
        waitButtonRelease(PIN_BTN_SELECT);
        break;
      }
      delay(100);
    }
  }
}

void showStopwatch() {
  waitButtonRelease(PIN_BTN_SELECT);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Cronometro (R4)");
  lcd.setCursor(0, 1);
  lcd.print("Joy=Reset SEL=Esc");
  unsigned long startMillis = millis();
  bool viewing = true;
  while (viewing) {
    BLE.poll();
    unsigned long elapsed = (millis() - startMillis) / 1000;
    unsigned long mins = elapsed / 60;
    unsigned long secs = elapsed % 60;
    char line1[17];
    snprintf(line1, sizeof(line1), "T:%02lu:%02lu SEL=Esci", mins, secs);
    lcd.setCursor(0, 1);
    lcd.print(line1);
    if (digitalRead(PIN_JOY_SW) == LOW) {
      startMillis = millis();
      tone(PIN_BUZZER, 1200, 50);
      waitButtonRelease(PIN_JOY_SW);
    }
    if (digitalRead(PIN_BTN_SELECT) == LOW) {
      viewing = false;
      waitButtonRelease(PIN_BTN_SELECT);
      break;
    }
    delay(100);
  }
}

void showRealMeteoBrolo() {
  waitButtonRelease(PIN_BTN_SELECT);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Meteo Brolo");
  lcd.setCursor(0, 1);
  lcd.print("Aggiornamento...");
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    if (client.connect("wttr.in", 80)) {
      client.print("GET /Brolo?format=%t HTTP/1.1\r\n");
      client.print("Host: wttr.in\r\n");
      client.print("User-Agent: curl\r\n");
      client.print("Connection: close\r\n\r\n");
      unsigned long timeout = millis();
      while (!client.available() && client.connected() && (unsigned long)(millis() - timeout) < 4000) {
        BLE.poll();
        delay(50);
      }
      String body = "";
      body.reserve(64);
      bool headerEnded = false;
      String lineBuf = "";
      while (client.available()) {
        char ch = (char)client.read();
        if (!headerEnded) {
          lineBuf += ch;
          if (lineBuf.endsWith("\r\n\r\n")) {
            headerEnded = true;
            lineBuf = "";
          } else if (lineBuf.length() > 1024) {
            lineBuf.remove(0, lineBuf.length() - 16);
          }
        } else if (body.length() < 32) {
          body += ch;
        }
      }
      client.stop();
      body.trim();
      if (body.length() > 0 && body.length() <= 12) {
        realMeteoCache = body;
      }
    } else {
      realMeteoCache = "Err Connessione";
    }
  } else {
    realMeteoCache = "WiFi Offline!";
  }

  char line1[17];
  String shortMeteo = realMeteoCache.substring(0, 12);
  snprintf(line1, sizeof(line1), "%-12s ESC", shortMeteo.c_str());

  lcd.clear();
  printLcdLine(0, "Meteo Brolo:");
  printLcdLine(1, line1);
  bool viewing = true;
  while (viewing) {
    BLE.poll();
    if (digitalRead(PIN_BTN_SELECT) == LOW) {
      viewing = false;
      waitButtonRelease(PIN_BTN_SELECT);
      break;
    }
    delay(150);
  }
}

void showWirelessStatus() {
  waitButtonRelease(PIN_BTN_SELECT);
  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    printLcdLine(0, "WiFi: Connesso");
  } else {
    printLcdLine(0, "WiFi: Offline");
  }
  printLcdLine(1, "BLE: Active (ES)");
  while (digitalRead(PIN_BTN_SELECT) == HIGH) {
    BLE.poll();
    delay(50);
  }
  waitButtonRelease(PIN_BTN_SELECT);
}

void playClickLightGame() {
  waitButtonRelease(PIN_BTN_SELECT);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Click Luce (Joy)");
  lcd.setCursor(0, 1);
  lcd.print("Punti: 0        ");
  int score = 0;
  bool lightState = false;
  while (digitalRead(PIN_BTN_SELECT) == HIGH) {
    BLE.poll();
    if (digitalRead(PIN_JOY_SW) == LOW) {
      lightState = !lightState;
      if (lightState) {
        matrix.renderBitmap(ledOnAll, 8, 12);
        score++;
      } else {
        matrix.renderBitmap(ledOff, 8, 12);
      }
      char pt[10];
      snprintf(pt, sizeof(pt), "%-8d", score);
      lcd.setCursor(7, 1);
      lcd.print(pt);
      tone(PIN_BUZZER, 1000, 50);
      waitButtonRelease(PIN_JOY_SW);
    }
    delay(50);
  }
  waitButtonRelease(PIN_BTN_SELECT);
  applyLedPattern(currentLedPattern);
}

void runSuperPowerSaving() {
  waitButtonRelease(PIN_BTN_SELECT);
  matrix.renderBitmap(ledOff, 8, 12);
  bool superMode = true;
  while (superMode) {
    RTCTime currentTime;
    RTC.getTime(currentTime);
    char line0[17];
    char line1[17];
    snprintf(line0, sizeof(line0), "ECO %02d:%02d:%02d",
             currentTime.getHour(), currentTime.getMinutes(), currentTime.getSeconds());
    snprintf(line1, sizeof(line1), "%02d/%02d/%04d ",
             currentTime.getDayOfMonth(), meseToInt(currentTime.getMonth()), currentTime.getYear());
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line0);
    lcd.setCursor(0, 1);
    lcd.print(line1);
    lcd.write(byte(0));

    unsigned long tickStart = millis();
    while ((unsigned long)(millis() - tickStart) < 1000 && superMode) {
      BLE.poll();
      if (digitalRead(PIN_BTN_SELECT) == LOW) {
        waitButtonRelease(PIN_BTN_SELECT);
        unsigned long waitStart = millis();
        while ((unsigned long)(millis() - waitStart) < 600) {
          BLE.poll();
          if (digitalRead(PIN_BTN_SELECT) == LOW) {
            superMode = false;
            waitButtonRelease(PIN_BTN_SELECT);
            applyLedPattern(currentLedPattern);
            lcd.clear();
            lcd.print("Risveglio OS...");
            delay(800);
            break;
          }
          delay(10);
        }
        tickStart = millis();
      }
      delay(20);
    }
  }
}

void playEasterEggESMicroOS() {
  waitButtonRelease(PIN_BTN_SELECT);
  matrix.renderBitmap(ledOnAll, 8, 12);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ES-microOS LED");
  lcd.setCursor(0, 1);
  lcd.print("Edition EasterEgg");
  tone(PIN_BUZZER, 800, 200);
  delay(400);
  tone(PIN_BUZZER, 1200, 300);
  noTone(PIN_BUZZER);
  while (digitalRead(PIN_BTN_SELECT) == HIGH) {
    BLE.poll();
    delay(50);
  }
  waitButtonRelease(PIN_BTN_SELECT);
  applyLedPattern(currentLedPattern);
}

void playSuperMario() {
  int notes[] = {660, 660, 660, 510, 660, 770, 380, 510, 380, 320, 440, 480, 450, 430, 380, 660, 760, 880, 690, 770, 660, 510, 580, 480};
  int durations[] = {120, 120, 240, 120, 240, 480, 480, 240, 240, 240, 240, 240, 240, 120, 240, 120, 120, 240, 120, 240, 120, 120, 120, 120};
  for (int i = 0; i < 24; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay((unsigned long)(durations[i] * 1.3f));
  }
  noTone(PIN_BUZZER);
}

void playPacMan() {
  int notes[] = {988, 988, 988, 659, 784, 659, 523, 784, 659, 523, 784, 659};
  int durations[] = {100, 100, 100, 100, 150, 100, 100, 150, 300, 100, 150, 300};
  for (int i = 0; i < 12; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay((unsigned long)(durations[i] * 1.3f));
  }
  noTone(PIN_BUZZER);
}

void playTetris() {
  int notes[] = {659, 494, 523, 587, 523, 494, 440, 440, 523, 659, 587, 523, 494, 523, 587, 659, 523, 440, 440};
  int durations[] = {250, 125, 125, 250, 125, 125, 250, 125, 125, 250, 125, 125, 250, 125, 125, 250, 250, 250, 250};
  for (int i = 0; i < 19; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay((unsigned long)(durations[i] * 1.3f));
  }
  noTone(PIN_BUZZER);
}

void playNokia() {
  int notes[] = {659, 587, 370, 415, 554, 493, 277, 330, 493, 440, 330};
  int durations[] = {150, 150, 300, 300, 150, 150, 300, 300, 150, 150, 400};
  for (int i = 0; i < 11; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay((unsigned long)(durations[i] * 1.3f));
  }
  noTone(PIN_BUZZER);
}

void playDualMusicApp() {
  waitButtonRelease(PIN_JOY_SW);
  waitButtonRelease(PIN_BTN_SELECT);
  int musicMode = 0;
  const char* modeNames[2] = {"1. Jukebox 8-Bit", "2. BT Smartphone"};
  bool choosing = true;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scegli Modalita:");
  lcd.setCursor(0, 1);
  lcd.print(modeNames[musicMode]);
  while (choosing) {
    BLE.poll();
    int joyVal = analogRead(PIN_JOY_X);
    if (joyVal < 200 || joyVal > 800) {
      musicMode = 1 - musicMode;
      printLcdLine(1, modeNames[musicMode]);
      delay(300);
    }
    if (digitalRead(PIN_JOY_SW) == LOW) {
      choosing = false;
      waitButtonRelease(PIN_JOY_SW);
    }
    if (digitalRead(PIN_BTN_SELECT) == LOW) {
      waitButtonRelease(PIN_BTN_SELECT);
      applyLedPattern(currentLedPattern);
      return;
    }
    delay(50);
  }
  if (musicMode == 0) {
    int currentSong = 0;
    const int totalSongs = 4;
    const char* songNames[totalSongs] = {
      "1. Super Mario", "2. Pac-Man Intro", "3. Tetris Theme", "4. Nokia Tune"
    };
    bool selecting = true;
    matrix.renderBitmap(ledMusic, 8, 12);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("[> 8-BIT MUSIC] ");
    lcd.setCursor(0, 1);
    lcd.print(songNames[currentSong]);
    while (selecting) {
      BLE.poll();
      int joyVal = analogRead(PIN_JOY_X);
      if (joyVal < 200) {
        currentSong = (currentSong - 1 + totalSongs) % totalSongs;
        printLcdLine(1, songNames[currentSong]);
        delay(300);
      } else if (joyVal > 800) {
        currentSong = (currentSong + 1) % totalSongs;
        printLcdLine(1, songNames[currentSong]);
        delay(300);
      }
      if (digitalRead(PIN_JOY_SW) == LOW) {
        waitButtonRelease(PIN_JOY_SW);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Riproduco 8-Bit:");
        lcd.setCursor(0, 1);
        lcd.print(songNames[currentSong]);
        if (currentSong == 0) playSuperMario();
        else if (currentSong == 1) playPacMan();
        else if (currentSong == 2) playTetris();
        else if (currentSong == 3) playNokia();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("[> 8-BIT MUSIC] ");
        lcd.setCursor(0, 1);
        lcd.print(songNames[currentSong]);
        delay(200);
      }
      if (digitalRead(PIN_BTN_SELECT) == LOW) {
        selecting = false;
        waitButtonRelease(PIN_BTN_SELECT);
      }
      delay(50);
    }
  } else {
    bool btActive = true;
    matrix.renderBitmap(ledMusic, 8, 12);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("[BT] Media Remote");
    lcd.setCursor(0, 1);
    lcd.print("In attesa BT... ");
    unsigned long lastCmdMs = 0;
    while (btActive) {
      BLE.poll();
      int joyVal = analogRead(PIN_JOY_X);
      if (joyVal < 200) {
        printLcdLine(1, "Comando: PREV");
        tone(PIN_BUZZER, 1500, 30);
        lastCmdMs = millis();
        delay(250);
      } else if (joyVal > 800) {
        printLcdLine(1, "Comando: NEXT");
        tone(PIN_BUZZER, 1500, 30);
        lastCmdMs = millis();
        delay(250);
      }
      if (digitalRead(PIN_JOY_SW) == LOW) {
        printLcdLine(1, "Comando: PLAY/PAZ");
        tone(PIN_BUZZER, 1800, 50);
        lastCmdMs = millis();
        waitButtonRelease(PIN_JOY_SW);
      }
      if ((unsigned long)(millis() - lastCmdMs) > 1200) {
        BLEDevice central = BLE.central();
        if (central && central.connected()) {
          printLcdLine(1, "Dispositivo Att.");
        } else {
          printLcdLine(1, "In attesa BT...");
        }
      }
      if (digitalRead(PIN_BTN_SELECT) == LOW) {
        btActive = false;
        waitButtonRelease(PIN_BTN_SELECT);
      }
      delay(50);
    }
  }
  applyLedPattern(currentLedPattern);
}

void showPaginatedText(const char* title, const char* pages[], int totalPages) {
  waitButtonRelease(PIN_BTN_SELECT);
  waitButtonRelease(PIN_BTN_DOWN);
  int page = 0;
  bool viewing = true;
  bool lastStateDownPage = HIGH;
  bool lastStateSelectPage = HIGH;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(title);
  lcd.setCursor(0, 1);
  lcd.print(pages[page]);
  while (viewing) {
    BLE.poll();
    int readingDown = digitalRead(PIN_BTN_DOWN);
    if (readingDown == LOW && lastStateDownPage == HIGH) {
      page = (page + 1) % totalPages;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(title);
      lcd.setCursor(0, 1);
      lcd.print(pages[page]);
      delay(200);
    }
    lastStateDownPage = readingDown;
    int readingSelect = digitalRead(PIN_BTN_SELECT);
    if (readingSelect == LOW && lastStateSelectPage == HIGH) {
      viewing = false;
      waitButtonRelease(PIN_BTN_SELECT);
      break;
    }
    lastStateSelectPage = readingSelect;
    delay(50);
  }
}

void playDinoJump() {
  waitButtonRelease(PIN_BTN_SELECT);
  int dinoPos = 1;
  int jumpTicks = 0;
  int obstaclePos = 15;
  int score = 0;
  bool gameOver = false;
  lcd.clear();
  while (!gameOver) {
    BLE.poll();
    if (digitalRead(PIN_BTN_SELECT) == LOW && dinoPos == 1) {
      dinoPos = 0;
      jumpTicks = 2;
      waitButtonRelease(PIN_BTN_SELECT);
    }
    if (obstaclePos == 1 && dinoPos == 1) {
      gameOver = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("GAME OVER!");
      lcd.setCursor(0, 1);
      lcd.print("Score: ");
      lcd.print(score);
      delay(2000);
      break;
    }
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(1, 0);
    lcd.print(" ");
    if (obstaclePos >= 0 && obstaclePos < 16) {
      lcd.setCursor(obstaclePos, 1);
      lcd.write(byte(1));
    }
    lcd.setCursor(1, dinoPos);
    lcd.write(byte(0));
    obstaclePos--;
    if (obstaclePos < 0) {
      obstaclePos = 15;
      score++;
    }
    if (dinoPos == 0) {
      if (jumpTicks > 0) jumpTicks--;
      else dinoPos = 1;
    }
    delay(260);
  }
  applyLedPattern(currentLedPattern);
}

void selectLedMatrixApp() {
  waitButtonRelease(PIN_BTN_SELECT);
  waitButtonRelease(PIN_BTN_DOWN);
  const int totalPatterns = 5;
  const char* patternNames[totalPatterns] = {
    "1. Cuore", "2. Sorriso", "3. Dinosauro", "4. Nota Musica", "5. Spento"
  };
  bool selecting = true;
  bool lastDownL = HIGH;
  bool lastSelectL = HIGH;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scegli Icona LED");
  lcd.setCursor(0, 1);
  lcd.print(patternNames[currentLedPattern]);
  applyLedPattern(currentLedPattern);
  while (selecting) {
    BLE.poll();
    int rDown = digitalRead(PIN_BTN_DOWN);
    if (rDown == LOW && lastDownL == HIGH) {
      currentLedPattern = (currentLedPattern + 1) % totalPatterns;
      applyLedPattern(currentLedPattern);
      printLcdLine(1, patternNames[currentLedPattern]);
      delay(200);
    }
    lastDownL = rDown;
    int rSel = digitalRead(PIN_BTN_SELECT);
    if (rSel == LOW && lastSelectL == HIGH) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Icona Impostata!");
      delay(700);
      selecting = false;
      waitButtonRelease(PIN_BTN_SELECT);
      break;
    }
    lastSelectL = rSel;
    delay(50);
  }
}

void runWebApp() {
  lcd.clear();
  lcd.print("Avvio App Web...");
  waitButtonRelease(PIN_BTN_SELECT);
  BLE.end();
  WiFi.end();
  if (WiFi.beginAP(SSID_AP, PASS_AP) == WL_AP_LISTENING) {
    delay(1500);
    server.begin();
    lcd.clear();
    lcd.print("Rete: ");
    lcd.print(SSID_AP);
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP());
    while (digitalRead(PIN_BTN_SELECT) == HIGH) {
      WiFiClient cl = server.available();
      if (cl) { gestisci(cl); cl.stop(); }
      animazione();
      antiStandby();
    }
    waitButtonRelease(PIN_BTN_SELECT);
  } else {
    lcd.clear();
    lcd.print("Errore Wi-Fi AP");
    delay(1500);
  }
  anim = 0;
  jiggle = false;
  noTone(PIN_BUZZER);
  servo.detach();
  if (canOn) {
    CAN.end();
    canOn = false;
  }
  if (opaOn) {
    OPAMP.end();
    opaOn = false;
  }
  server.end();
  lcd.clear();
  lcd.print("Chiusura Web...");
  WiFi.end();
  if (String(ssid) != "TuaReteWiFi" && strlen(ssid) > 0) {
    WiFi.begin(ssid, pass);
  }
  startBleAdvertising();
  applyLedPattern(currentLedPattern);
}

void updateMenuDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(">");
  lcd.print(menuItems[currentSelection]);
  int nextItem = (currentSelection + 1) % TOTAL_ITEMS;
  lcd.setCursor(1, 1);
  lcd.print(menuItems[nextItem]);
}

void executeAction(int option) {
  lcd.clear();
  delay(150);
  if (option == 0) {
    const char* infoPages[] = {
      "OS: ES-microOS v3",
      "Brolo Real Edition",
      "Sync Ora & Meteo",
      "Smartwatch UI",
      "Premi Select esci"
    };
    showPaginatedText("--- INFO OS ---", infoPages, 5);
  } else if (option == 1) {
    const char* specPages[] = {
      "CPU: Renesas RA4M1",
      "ESP32-S3 (WiFi/BLE)",
      "Joy X: A0 | SW: Pin6",
      "RTC & Matrix 12x8",
      "Display I2C 16x2"
    };
    showPaginatedText("--- SPECIFICHE ---", specPages, 5);
  } else if (option == 2) {
    showClockAndAlarm();
  } else if (option == 3) {
    showStopwatch();
  } else if (option == 4) {
    showRealMeteoBrolo();
  } else if (option == 5) {
    showWirelessStatus();
  } else if (option == 6) {
    playClickLightGame();
  } else if (option == 7) {
    playDinoJump();
  } else if (option == 8) {
    runSuperPowerSaving();
  } else if (option == 9) {
    playEasterEggESMicroOS();
  } else if (option == 10) {
    playDualMusicApp();
  } else if (option == 11) {
    selectLedMatrixApp();
  } else if (option == 12) {
    runWebApp();
  }
}

void setup() {
  Keyboard.begin(KeyboardLayout_it_IT);
  Mouse.begin();
  pinMode(PIN_BTN_DOWN, INPUT_PULLUP);
  pinMode(PIN_BTN_SELECT, INPUT_PULLUP);
  pinMode(PIN_JOY_SW, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  lcd.init();
  lcd.backlight();
  matrix.begin();
  RTC.begin();
  startBleAdvertising();

  if (String(ssid) != "TuaReteWiFi" && strlen(ssid) > 0) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Connessione WiFi");
    lcd.setCursor(0, 1);
    lcd.print("In corso...");
    WiFi.begin(ssid, pass);
    unsigned long wifiStart = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 10000) {
      delay(500);
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    unsigned long epoch = WiFi.getTime();
    if (epoch != 0) {
      RTCTime timeToSet(epoch + 3600);
      RTC.setTime(timeToSet);
    }
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connesso!");
    lcd.setCursor(0, 1);
    lcd.print("Ora Sync OK");
    delay(1500);
  } else {
    RTCTime startTime(24, Month::DECEMBER, 2026, 00, 11, 00, DayOfWeek::THURSDAY, SaveLight::SAVING_TIME_INACTIVE);
    RTC.setTime(startTime);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Offline");
    lcd.setCursor(0, 1);
    lcd.print("Usando RTC Base");
    delay(1500);
  }

  lcd.createChar(0, dinoChar);
  lcd.createChar(1, cactoChar);
  applyLedPattern(currentLedPattern);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  ES-microOS    ");
  lcd.setCursor(0, 1);
  lcd.print(" v3.0 Ultimate  ");
  delay(2000);
  updateMenuDisplay();
}

void loop() {
  BLE.poll();
  int readingDown = digitalRead(PIN_BTN_DOWN);
  if (readingDown == LOW && lastStateDown == HIGH) {
    currentSelection = (currentSelection + 1) % TOTAL_ITEMS;
    updateMenuDisplay();
    delay(180);
  }
  lastStateDown = readingDown;

  int readingSelect = digitalRead(PIN_BTN_SELECT);
  if (readingSelect == LOW && lastStateSelect == HIGH) {
    executeAction(currentSelection);
    if (currentSelection != 8) {
      updateMenuDisplay();
    }
    delay(250);
  }
  lastStateSelect = readingSelect;
}

