// level_page.h - trailer leveling page for the tablet command center.
// Generated from trailer_level.html. Include it in a WiFiS3 (UNO R4 WiFi) or ESP32 sketch
// and call sendLevelPage(client) when the browser asks for /level.
//
// Example inside your request handler:
//   if (requestLine.startsWith("GET /level")) { sendLevelPage(client); }
//
// Chrome on the tablet only gives tilt data to secure pages. Once, on the tablet:
//   chrome://flags/#unsafely-treat-insecure-origin-as-secure
//   add http://<this board's IP>  -> Enabled -> Relaunch

#pragma once
#include <Arduino.h>

static const char LEVEL_HTML[] = R"LVL(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Trailer level</title>
<meta name="claude:search" content="A trailer leveling screen that reads a tablet's tilt sensor and shows a top-down trailer with a bubble level. It tells you how many inches to raise the driver or curb side and how far to raise or lower the tongue jack. Settings cover mounting (flat or on a wall), wheel track and axle-to-jack distance, with a set-zero calibration.">
<style>
:root{color-scheme:light dark;--bg:light-dark(#ffffff,#11171a);--panel:light-dark(#eef1f2,#1b2327);--ink:light-dark(#13191c,#eef2f0);--dim:light-dark(#56636a,#9aa8ae);--body:light-dark(#d9dfe2,#2a353a);--line:light-dark(#9aa8ae,#4a5a61);--ok:light-dark(#4f8a12,#b7d33d);--act:light-dark(#c4520f,#ff8a3d);--vial:light-dark(#dbe9a6,#33401a)}
:root[data-theme=light]{color-scheme:light}:root[data-theme=dark]{color-scheme:dark}
*{box-sizing:border-box;min-width:0}
html,body{height:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;overflow-x:clip;font-variant-numeric:tabular-nums}
button,select,input{font:inherit;font-size:16px;color:var(--ink)}
button{min-height:48px;padding:0 18px;border-radius:10px;border:1px solid var(--line);background:var(--panel);cursor:pointer}
button.pri{background:var(--ink);color:var(--bg);border-color:var(--ink);font-weight:600}
button:focus-visible,select:focus-visible,input:focus-visible{outline:3px solid var(--act);outline-offset:2px}
@media (prefers-reduced-motion:reduce){*,*::before,*::after{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<style>
main{max-width:1240px;margin:0 auto;padding:12px 16px 24px;display:grid;grid-template-columns:minmax(0,1.25fr) minmax(0,1fr);gap:20px;align-items:start}
@media(max-width:760px){main{grid-template-columns:minmax(0,1fr)}}
h1{font-size:clamp(28px,4vw,40px);line-height:1.05;margin:4px 0 2px}
.sub{color:var(--dim);margin:0 0 10px}
#frame{--ar:.9;width:min(100%,calc(min(55vh,400px)*var(--ar)));margin:8px auto 4px;border:2px solid var(--line);border-radius:14px;background:var(--panel);padding:4px}
#frame.drag{border-style:dashed;border-color:var(--act)}
#pic{width:100%;height:auto;display:block;touch-action:pan-y pinch-zoom}
#frame.drag #pic{touch-action:none}
.seg{display:flex;gap:0;margin:4px 0 8px}.seg button{flex:1;border-radius:0}.seg button:first-child{border-radius:10px 0 0 10px}.seg button:last-child{border-radius:0 10px 10px 0}.seg button[aria-pressed=true]{background:var(--ink);color:var(--bg);border-color:var(--ink);font-weight:600}
.num.off{opacity:.45}
.hint{text-align:center;color:var(--dim);font-size:14px;margin:0 0 8px}
.status{font-size:clamp(22px,3vw,30px);font-weight:700;margin:6px 0 2px}
.status.ok{color:var(--ok)}.status.act{color:var(--act)}
.nums{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px;margin:10px 0}
.num{background:var(--panel);border-radius:12px;padding:12px 14px}
.num b{display:block;font-size:clamp(30px,4.5vw,44px);line-height:1.05}
.num span{color:var(--dim);font-size:14px}
.row{display:flex;flex-wrap:wrap;gap:10px;margin:10px 0}
.note{background:var(--panel);border-radius:12px;padding:12px 14px;margin:10px 0;font-size:15px}
.note.warn{border:2px solid var(--act)}
.note code{font-size:14px;overflow-wrap:anywhere}
details{background:var(--panel);border-radius:12px;padding:4px 14px;margin:10px 0}
summary{min-height:44px;display:flex;align-items:center;cursor:pointer;font-weight:600}
label{display:grid;gap:4px;margin:10px 0;font-size:15px;color:var(--dim)}
select,input{min-height:44px;border-radius:8px;border:1px solid var(--line);background:var(--bg);padding:0 10px;width:100%}
.two{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:0 12px}
ol{padding-left:20px;margin:6px 0}
</style>
<main>
<section>
<h1>Trailer level</h1>
<p class="sub" id="where">Top view, front of trailer at top</p>
<div id="frame">
<svg id="pic" viewBox="-90 0 580 470" role="img" aria-label="Top view of the trailer with a bubble level and lift amounts">
 <g stroke="var(--line)" stroke-width="3" fill="none">
  <path d="M200 18 L150 110 M200 18 L250 110"/>
 </g>
 <circle cx="200" cy="18" r="9" fill="var(--line)"/>
 <rect x="188" y="56" width="24" height="24" rx="4" fill="var(--panel)" stroke="var(--line)" stroke-width="3"/>
 <rect x="100" y="110" width="200" height="330" rx="18" fill="var(--body)" stroke="var(--line)" stroke-width="3"/>
 <g id="ax1" fill="var(--line)"><rect x="84" y="244" width="18" height="62" rx="5"/><rect x="298" y="244" width="18" height="62" rx="5"/></g>
 <g id="ax2" fill="var(--line)" style="display:none"><rect x="84" y="215" width="18" height="56" rx="5"/><rect x="298" y="215" width="18" height="56" rx="5"/><rect x="84" y="279" width="18" height="56" rx="5"/><rect x="298" y="279" width="18" height="56" rx="5"/></g>
 <circle cx="200" cy="275" r="84" fill="var(--vial)" stroke="var(--line)" stroke-width="3"/>
 <circle cx="200" cy="275" r="20" fill="none" stroke="var(--line)" stroke-width="2" stroke-dasharray="4 4"/>
 <line x1="116" y1="275" x2="284" y2="275" stroke="var(--line)" stroke-width="1" opacity=".6"/>
 <line x1="200" y1="191" x2="200" y2="359" stroke="var(--line)" stroke-width="1" opacity=".6"/>
 <circle id="bub" cx="200" cy="275" r="17" fill="#fff" fill-opacity=".85" stroke="var(--ok)" stroke-width="4"/>
 <text x="200" y="465" text-anchor="middle" font-size="15" fill="var(--dim)">rear</text>
 <text x="76" y="230" text-anchor="end" font-size="15" fill="var(--dim)">driver</text>
 <text x="324" y="230" font-size="15" fill="var(--dim)">curb</text>
 <text id="tJack" x="242" y="74" font-size="20" font-weight="700" fill="var(--ink)"></text>
 <text id="tL" x="76" y="306" text-anchor="end" font-size="20" font-weight="700" fill="var(--ink)"></text>
 <text id="tL2" x="76" y="328" text-anchor="end" font-size="15" fill="var(--dim)"></text>
 <text id="tR" x="324" y="306" font-size="20" font-weight="700" fill="var(--ink)"></text>
 <text id="tR2" x="324" y="328" font-size="15" fill="var(--dim)"></text>
 <text id="tJ2" x="242" y="96" font-size="15" fill="var(--dim)"></text>
</svg>
</div>
<p class="hint" id="hint">Scroll the page from outside the box.</p>
</section>

<section>
<div class="seg" role="group" aria-label="What to level">
 <button id="mBoth" aria-pressed="true">Level both ways</button>
 <button id="mFront" aria-pressed="false">Front to back only</button>
</div>
<p class="status" id="status">Waiting for tilt sensor&hellip;</p>
<div class="nums">
 <div class="num" id="nSide"><b id="vSide">&ndash;</b><span id="lSide">Side to side</span></div>
 <div class="num"><b id="vFront">&ndash;</b><span id="lFront">Front to back</span></div>
</div>
<div id="msgs"></div>
<div class="row">
 <button class="pri" id="bZero">Set zero (on level ground)</button>
 <button id="bClear">Clear zero</button>
 <button id="bWake">Keep screen on</button>
 <button id="bFull">Full screen</button>
</div>
<div class="row">
 <button class="pri" id="bVoice" aria-pressed="false">Start voice cues</button>
 <button id="bTest">Test earbuds</button>
</div>
<p class="sub" id="vinfo">Spoken directions play through whatever the tablet is using for sound, so pair your Bluetooth earbuds with the tablet first.</p>
<p class="sub" id="zinfo"></p>

<details>
<summary>Voice cues</summary>
<div class="two">
<label>Talk me through
 <select id="vfocus"><option value="auto">Side to side, then tongue</option><option value="side">Side to side only</option><option value="tongue">Tongue jack only</option></select></label>
<label>Sounds
 <select id="vsound"><option value="both">Voice and closing-in beeps</option><option value="voice">Voice only</option></select></label>
<label>Speaking speed
 <select id="vrate"><option value="0.85">Slower</option><option value="1">Normal</option><option value="1.2">Faster</option></select></label>
<label>Remind me every
 <select id="vrem"><option value="10">10 seconds</option><option value="20">20 seconds</option><option value="0">Only when it changes</option></select></label>
</div>
<p class="sub">You hear what to do and how far, then a countdown as you get close (beeps speed up). When you reach level you hear a chime and &ldquo;Stop&rdquo;. If you go past it you hear &ldquo;Too far&rdquo; and which way to go back. Keep the screen on: Android stops the sound when the screen turns off.</p>
</details>

<details id="setD">
<summary>Setup</summary>
<div class="two">
<label>Tablet mounting
 <select id="mount"><option value="flat">Lying flat, screen up</option><option value="wall">Upright on a wall</option></select></label>
<label id="dirL">Top of screen points toward
 <select id="dir"><option value="front">Front (hitch)</option><option value="rear">Rear</option><option value="left">Driver side</option><option value="right">Curb side</option><option value="learn">At an angle (V-nose wall): learn it</option></select></label>
<label>Axles
 <select id="axles"><option value="single">Single axle</option><option value="dual">Dual (tandem) axle</option></select></label>
<label>Units
 <select id="unit"><option value="in">Inches</option><option value="cm">Centimeters</option></select></label>
<label>Smoothing
 <select id="smooth"><option value="0.6">Light (quick to respond)</option><option value="1.5">Medium</option><option value="3">Heavy (steadiest)</option></select></label>
<label><span>Level when within (<span class="u">in</span>)</span>
 <input id="tol" type="number" inputmode="decimal" step="0.05" min="0"></label>
<label><span>Wheel track, tire center to tire center (<span class="u">in</span>)</span>
 <input id="track" type="number" inputmode="decimal" step="1" min="1"></label>
<label><span><span id="jackL">Axle center to tongue jack</span> (<span class="u">in</span>)</span>
 <input id="jack" type="number" inputmode="decimal" step="1" min="1"></label>
</div>
<p class="sub" id="measTxt"></p>
<p class="sub" id="learnTxt">For a tablet on an angled wall: on level ground tap <b>Set zero</b>. Then raise the tongue jack until the nose is a few inches high (about 1.5&deg; or more) and tap <b>Learn front</b>. Lower it again and you're done.</p>
<div class="row"><button id="bLearn">Learn front (nose raised)</button></div>
<p class="sub"><b>No level spot?</b> Measure how the trailer sits right now with a bubble level or a phone level app on the floor, enter the angles, and tap <b>Set zero from these angles</b>. Hold still while it reads. On an angled wall, do Learn front after this.</p>
<div class="two">
<label><span>Front to back (&deg;)</span>
 <input id="refP" type="number" inputmode="decimal" step="0.1" min="0" value="0"></label>
<label><span>&nbsp;</span>
 <select id="refPd"><option value="high">Nose high</option><option value="low">Nose low</option></select></label>
<label><span>Side to side (&deg;)</span>
 <input id="refR" type="number" inputmode="decimal" step="0.1" min="0" value="0"></label>
<label><span>&nbsp;</span>
 <select id="refRd"><option value="curb">Curb side high</option><option value="driver">Driver side high</option></select></label>
</div>
<div class="row"><button id="bRef">Set zero from these angles</button></div>
</details>

<details>
<summary>How to level</summary>
<ol>
<li>Mount the tablet where it can't move, then park once on ground you know is level and tap <b>Set zero</b>. On an angled wall, also do the Learn front step in Setup.</li>
<li>Working alone? Pair your earbuds with the tablet, tap <b>Start voice cues</b>, and it will tell you which way and how far, then say &ldquo;Stop&rdquo; when you reach level.</li>
<li>Still hitched, raise the low side with blocks or ramps under its wheels (on a dual axle, under both tires on that side) until side to side reads level.</li>
<li>Chock the wheels, unhitch, then run the tongue jack until front to back reads level.</li>
<li>Lower stabilizer jacks last. They steady the trailer; they aren't for lifting it.</li>
</ol>
</details>
</main>

<script>
{
const $=id=>document.getElementById(id);
const KEY='trailerLevel.v1';
const S={mount:'wall',dir:'learn',unit:'in',tol:0.25,track:80,jack:180,up:null,fwd:null,vfocus:'auto',mode:'both',vsound:'both',vrate:'1',vrem:'20',smooth:'1.5',axles:'single'};
try{Object.assign(S,JSON.parse(localStorage.getItem(KEY)||'{}'))}catch(e){}
const save=()=>{try{localStorage.setItem(KEY,JSON.stringify(S))}catch(e){}};

const dot=(a,b)=>a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
const cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]];
const len=a=>Math.hypot(a[0],a[1],a[2]);
const norm=a=>{const l=len(a)||1;return[a[0]/l,a[1]/l,a[2]/l]};
const asinD=x=>Math.asin(Math.max(-1,Math.min(1,x)))*180/Math.PI;
const DIRL={flat:'Top of screen points toward',wall:'Screen faces toward'};
// a known horizontal trailer axis in device coordinates (x right, y top, z out of screen)
const KNOWN={
 flat:{front:{f:[0,1,0]},rear:{f:[0,-1,0]},left:{r:[0,-1,0]},right:{r:[0,1,0]}},
 wall:{front:{f:[0,0,1]},rear:{f:[0,0,-1]},left:{r:[0,0,-1]},right:{r:[0,0,1]}}
};

let g=null,last=0,jolt=0,H=null,bubD=99,far=1,LV={s:false,f:false},demo=false,dP=0,dR=0,zeroing=null;

function snapUp(v){
 const a=v.map(Math.abs),i=a.indexOf(Math.max(...a)),u=[0,0,0];u[i]=Math.sign(v[i])||1;return u;
}
// the trailer's level front (F) and curb-side (R) directions, given which way is truly up
function axes(up){
 let k;
 if(S.dir==='learn'){if(!S.fwd)return{need:true};k={f:S.fwd}}else k=KNOWN[S.mount][S.dir];
 const v=k.f||k.r;
 const h=[v[0]-up[0]*dot(v,up),v[1]-up[1]*dot(v,up),v[2]-up[2]*dot(v,up)];
 if(len(h)<0.5)return{bad:true};
 if(k.f){const F=norm(h);return{F,R:cross(F,up)}}
 const R=norm(h);return{F:cross(up,R),R};
}
// zero without a level spot: find "up" so that the reading a gives the angles the user measured
function solveUp(a,P,Rr){
 a=norm(a);let U=a;
 const sp=Math.sin(P*Math.PI/180),sr=Math.sin(Rr*Math.PI/180);
 for(let i=0;i<8;i++){
  const X=axes(U);if(!X.F)return null;
  U=norm([0,1,2].map(j=>a[j]-sp*X.F[j]-sr*X.R[j]));
 }
 return U;
}
function angles(){
 if(demo)return{p:dP,r:dR,ok:true};
 if(!g)return null;
 const up=S.up?norm(S.up):(S.mount==='flat'?[0,0,1]:snapUp(g));
 const X=axes(up);if(!X.F)return X;
 const {F,R}=X,a=norm(g);
 // the accelerometer reads "up" (+9.8 on z lying flat); an axis that rises picks up a positive share of it
 return{p:asinD(dot(a,F)),r:asinD(dot(a,R)),ok:true};
}

const toU=inch=>S.unit==='cm'?inch*2.54:inch;
function fmt(inch){
 const v=Math.abs(inch);
 if(S.unit==='cm')return (v*2.54).toFixed(1)+' cm';
 let w=Math.floor(v),e=Math.round((v-w)*8);
 if(e===8){w++;e=0}
 let fr='';if(e){let n=e,d=8;while(n%2===0){n/=2;d/=2}fr=n+'/'+d}
 return (w&&fr?w+' '+fr:w?String(w):fr||'0')+' in';
}
const deg=x=>Math.abs(x).toFixed(1)+'\u00b0';

const MAXS=6,MAXT=30;// inches: side to side, tongue jack
function render(){
 const A=angles();
 const st=$('status');
 if(!A){return}
 if(A.need){if(!render.o){$('setD').open=true;render.o=1}st.textContent=(S.up||S.ref)?'Setup needed: raise the nose and tap Learn front':'Setup needed: on level ground, tap Set zero';st.className='status act';return}
 if(A.bad){st.textContent='Check setup: mounting and direction don\'t match how the tablet sits';st.className='status act';return}
 // hold the shown reading until it really moves, so the numbers don't flicker
 const DB=demo?0:0.04;
 if(!H)H={p:A.p,r:A.r};
 // a small offset that stays put for about a second is real, so let it through too
 for(const q of ['p','r']){const d=A[q]-H[q];if(Math.abs(d)>DB){H[q]=A[q];H['n'+q]=0}else if(Math.abs(d)>0.005&&Math.sign(d)===Math.sign(H['d'+q]||0)){if(++H['n'+q]>60){H[q]=A[q];H['n'+q]=0}}else H['n'+q]=0;H['d'+q]=d}
 const p=H.p,r=H.r;
 const trackIn=S.unit==='cm'?S.track/2.54:S.track, jackIn=S.unit==='cm'?S.jack/2.54:S.jack, tolIn=S.unit==='cm'?S.tol/2.54:S.tol;
 const side=trackIn*Math.tan(Math.abs(r)*Math.PI/180);
 const tong=jackIn*Math.tan(Math.abs(p)*Math.PI/180);
 // once level, stay level until it drifts clearly past the tolerance
 LV.s=side<=tolIn*(LV.s?1.5:1);LV.f=tong<=tolIn*(LV.f?1.5:1);
 const fo=S.mode==='front',sOk=fo||LV.s,fOk=LV.f;
 // bubble moves toward the high side
 const sc=x=>Math.sign(x)*Math.pow(Math.min(1,Math.abs(x)/4),0.7)*62;
 bubD=Math.hypot(fo?0:sc(r),sc(p));
 $('bub').setAttribute('cx',fo?200:200+sc(r));$('bub').setAttribute('cy',275-sc(p));
 $('bub').setAttribute('stroke',sOk&&fOk?'var(--ok)':'var(--act)');
 const lo=r>0?'driver':'curb';
 // largest adjustment shown: beyond this, the trailer needs moving, not more blocks or jack
 // 1 at or past the limits (6 in side, 30 in tongue), 0 below 4 in and 25 in
 const cl=x=>Math.max(0,Math.min(1,x));far=Math.max(fo?0:cl((side-4)/(MAXS-4)),cl((tong-25)/(MAXT-25)));
 const fS=side>MAXS?'over '+fmt(MAXS):fmt(side),fT=tong>MAXT?'over '+fmt(MAXT):fmt(tong);
 $('tL').textContent=fo?'':sOk?'Level':(lo==='driver'?fS:'');
 $('tR').textContent=fo?'':sOk?'Level':(lo==='curb'?fS:'');
 $('tL').setAttribute('fill',sOk?'var(--ok)':'var(--act)');$('tR').setAttribute('fill',sOk?'var(--ok)':'var(--act)');
 $('tL2').textContent=!sOk&&lo==='driver'?'raise here':'';$('tR2').textContent=!sOk&&lo==='curb'?'raise here':'';
 $('tJack').textContent=fOk?'Level':(p>0?'Lower ':'Raise ')+fT;
 $('tJack').setAttribute('fill',fOk?'var(--ok)':'var(--act)');
 $('tJ2').textContent='tongue jack';
 $('vSide').textContent=deg(r);
 $('lSide').textContent=fo?'Side to side (not leveling)':Math.abs(r)<0.05?'Side to side':'Side to side, '+(r>0?'curb':'driver')+' side high';
 $('vFront').textContent=deg(p);
 $('lFront').textContent=Math.abs(p)<0.05?'Front to back':'Front to back, nose '+(p>0?'high':'low');
 if(sOk&&fOk){st.textContent=fo?'Level front to back':'Level';st.className='status ok'}
 else if(!sOk){st.textContent='Raise the '+lo+' side '+fS;st.className='status act'}
 else{st.textContent=(p>0?'Lower':'Raise')+' the tongue '+fT;st.className='status act'}
 if(demo)st.textContent+=' (demo)';
 $('frame').classList.toggle('drag',demo);$('hint').textContent=demo?'Demo: drag inside the orange box to tilt. Scroll from outside it.':'Scroll the page from outside the box.';
 coach({side:Math.min(side,MAXS),tong:Math.min(tong,MAXT),lo,jdir:p>0?'lower':'raise',tolIn});
}

// ---------- voice cues (speech + beeps go to whatever audio output the tablet uses, e.g. Bluetooth earbuds) ----------
const V={on:false,ac:null,keep:null,busyTill:0,lastT:0,lastSay:0,task:null,dir:null,said:null,beepAt:0,
 lvl:{side:false,tongue:false},cand:{side:0,tongue:0},allSaid:false,lastDir:{}};
const synth=window.speechSynthesis||null;
function sayAmt(inch){
 if(S.unit==='cm'){const c=Math.round(Math.abs(inch)*2.54*2)/2;return (c%1?c.toFixed(1):String(c))+' centimeters'}
 const v=Math.abs(inch);
 let w=Math.floor(v),e=Math.round((v-w)*8);if(e===8){w++;e=0}
 const fr=['','an eighth','a quarter','3 eighths','a half','5 eighths','3 quarters','7 eighths'][e];
 if(!w)return fr?fr+' inch':'zero';
 return w+(fr?' and '+fr:'')+(w===1&&!fr?' inch':' inches');
}
// round the remaining amount to steps worth announcing: whole inches when far, eighths when close
const stepSize=inch=>inch>4?1:inch>1.5?0.25:0.125;
const step=inch=>Math.round(inch/stepSize(inch))*stepSize(inch);
function speak(text,urgent){
 if(!V.on||!synth)return;
 if(urgent)synth.cancel();
 text=text.charAt(0).toUpperCase()+text.slice(1);
 const u=new SpeechSynthesisUtterance(text);
 u.rate=parseFloat(S.vrate)||1;u.lang=document.documentElement.lang||'en';
 const words=text.split(/\s+/).length;
 V.busyTill=performance.now()+400+words*380/u.rate;
 u.onend=()=>{V.busyTill=performance.now()+150};
 // Chrome on Android can drop an utterance queued right after cancel()
 if(urgent)setTimeout(()=>synth.speak(u),60);else synth.speak(u);
 V.lastSay=performance.now();
}
const busy=()=>performance.now()<V.busyTill||(synth&&synth.speaking);
function tone(freq,dur,vol=0.25,at=0){
 const ac=V.ac;if(!ac||S.vsound==='voice'&&freq<1000)return;
 const t=ac.currentTime+at,o=ac.createOscillator(),gn=ac.createGain();
 o.frequency.value=freq;o.type='sine';
 gn.gain.setValueAtTime(0,t);gn.gain.linearRampToValueAtTime(vol,t+0.01);gn.gain.setValueAtTime(vol,t+dur-0.03);gn.gain.linearRampToValueAtTime(0,t+dur);
 o.connect(gn).connect(ac.destination);o.start(t);o.stop(t+dur+0.02);
}
const chime=()=>{tone(1320,0.16,0.3);tone(1760,0.3,0.3,0.17)};
function instr(task,c,prefix){
 const p=prefix?prefix+' ':'',cap=/\.\s$/.test(p);
 const t=task==='side'?'raise the '+c.lo+' side, '+(c.side>=MAXS?'more than ':'')+sayAmt(c.side)+'.':(c.jdir==='raise'?'raise':'lower')+' the tongue jack, '+(c.tong>=MAXT?'more than ':'')+sayAmt(c.tong)+'.';
 return p+(cap?t.charAt(0).toUpperCase()+t.slice(1):t);
}
function coach(c){
 if(!V.on)return;
 const now=performance.now();
 if(now-V.lastT<200)return;V.lastT=now;
 if(!c){V.task=null;return}
 const amt={side:c.side,tongue:c.tong},dirOf={side:c.lo,tongue:c.jdir};
 const exitTol=c.tolIn+Math.max(c.tolIn*0.5,0.125);
 const reached=[];
 // debounce each axis so sensor wobble while jacking doesn't flip level on and off
 for(const ax of ['side','tongue']){
  const want=V.lvl[ax]?amt[ax]<=exitTol:amt[ax]<=c.tolIn;
  if(want===V.lvl[ax]){V.cand[ax]=0;continue}
  if(!V.cand[ax])V.cand[ax]=now;
  if(now-V.cand[ax]>(want?600:900)){V.lvl[ax]=want;V.cand[ax]=0;if(want)reached.push(ax)}
 }
 const f=S.mode==='front'?'tongue':S.vfocus;
 let task=f==='side'?(V.lvl.side?null:'side'):f==='tongue'?(V.lvl.tongue?null:'tongue'):(!V.lvl.side?'side':!V.lvl.tongue?'tongue':null);
 const watched=f==='auto'?['side','tongue']:[f];
 const hit=reached.filter(a=>watched.includes(a));
 if(hit.length){
  chime();
  const name={side:'Side to side',tongue:'Tongue'};
  // right after Start, "Stop" would be odd: nobody is moving anything yet
  const stop=V.task==='init'?'':'Stop. ';
  let msg=task?stop+name[hit[0]]+' is level. ':stop+(f==='auto'?'Trailer':name[f])+' is level.';
  if(task)msg+=instr(task,c,task==='tongue'&&hit[0]==='side'?'Next,':'');
  setTimeout(()=>speak(msg,true),500);
  V.task=task;V.dir=task?dirOf[task]:null;if(task)V.lastDir[task]=V.dir;V.said=task?step(amt[task]):null;V.allSaid=!task;V.busyTill=now+3500;
  return;
 }
 if(!task){
  if(V.task&&!V.allSaid){speak(f==='auto'?'Trailer is level.':'Level.',true);V.allSaid=true}
  V.task=null;return;
 }
 V.allSaid=false;
 const a=amt[task],d=dirOf[task],q=step(a);
 if(task!==V.task){
  // coming back to an axis from the other side of level means it was pushed past
  const past=V.lastDir[task]&&V.lastDir[task]!==d;
  speak(instr(task,c,past?'Too far.':''),V.task!=='init');V.lastDir[task]=d;
  V.task=task;V.dir=d;V.said=q;return;
 }

 if(d!==V.dir){
  V.lastDir[task]=d;
  // went past level: the other side is now low, or the jack must go the other way
  speak(instr(task,c,'Too far.'),true);
  V.dir=d;V.said=q;return;
 }
 // closing-in beeps inside 1.5 inches, faster as it gets closer
 if(S.vsound==='both'&&a<1.5&&!busy()&&now>=V.beepAt){
  tone(880,0.07,0.22);
  const k=Math.max(0,Math.min(1,(a-c.tolIn)/(1.5-c.tolIn)));
  V.beepAt=now+150+k*850;
 }
 const rem=parseFloat(S.vrem)*1000;
 if(busy())return;
 // 0.75 of a step of real change, so wobble near a rounding edge doesn't make it chatter
 if(q!==V.said&&now-V.lastSay>1600&&Math.abs(a-V.said)>=0.75*stepSize(a)){
  speak(sayAmt(q)+'.');V.said=q;return;
 }
 if(rem&&now-V.lastSay>rem){speak(instr(task,c,''));V.said=q}
}
// a near-silent tone keeps Bluetooth audio awake so the first word isn't clipped
function keepAlive(on){
 if(!V.ac)return;
 if(on&&!V.keep){const o=V.ac.createOscillator(),gn=V.ac.createGain();o.frequency.value=40;gn.gain.value=0.0015;o.connect(gn).connect(V.ac.destination);o.start();V.keep=o}
 if(!on&&V.keep){V.keep.stop();V.keep=null}
}
function voiceUI(){
 $('bVoice').textContent=V.on?'Stop voice cues':'Start voice cues';
 $('bVoice').setAttribute('aria-pressed',String(V.on));
 if(!synth)$('vinfo').textContent='This browser has no speech voice, so only beeps will play.';
}
$('bVoice').addEventListener('click',()=>{
 V.on=!V.on;
 if(V.on){
  try{V.ac=V.ac||new (window.AudioContext||window.webkitAudioContext)();V.ac.resume()}catch(e){}
  keepAlive(true);
  V.task='init';V.dir=null;V.said=null;V.allSaid=false;V.lastDir={};V.lvl={side:false,tongue:false};V.cand={side:0,tongue:0};V.lastSay=0;
  if(synth)synth.cancel();
  speak('Voice cues on.');V.busyTill=performance.now()+1500;
  if(!lock)wake();
 }else{keepAlive(false);if(synth)synth.cancel()}
 voiceUI();
});
$('bTest').addEventListener('click',()=>{
 const was=V.on;V.on=true;
 try{V.ac=V.ac||new (window.AudioContext||window.webkitAudioContext)();V.ac.resume()}catch(e){}
 chime();setTimeout(()=>{speak('Testing. If you hear this in your earbuds, you are set.',true);V.on=was},450);
});

function onMotion(e){
 const a=e.accelerationIncludingGravity;
 if(!a||a.x==null)return;
 const v=[a.x,a.y,a.z];
 if(len(v)<3)return;
 const now=performance.now(),dt=Math.min(0.25,last?(now-last)/1000:0.02);
 // skip jolts (jack bumps, someone stepping in): a sample more than 4 deg off, or with gravity's size jumping, is a shake, not a tilt
 if(g&&jolt<15&&(Math.abs(len(v)-len(g))>1.5||dot(norm(v),norm(g))<0.9976)){jolt++;last=now;return}
 jolt=0;
 // time-based smoothing, about S.smooth seconds to settle most of the way
 // quicker (0.25 s) while the bubble is outside the bullseye, your Smoothing setting once it is inside
 const slow=parseFloat(S.smooth)||1.5,k=Math.max(0,Math.min(1,(bubD-14)/12)),tau0=slow+(0.25-slow)*k;
 // near the limits respond almost at once (0.08 s); back under 25 in / 4 in the normal speeds return
 const tau=tau0+(0.08-tau0)*far;
 g=g?g.map((x,i)=>x+(1-Math.exp(-dt/tau))*(v[i]-x)):v;
 last=performance.now();
 if(demo){demo=false;msgs()}
 if(zeroing){zeroing.sum=zeroing.sum.map((x,i)=>x+v[i]);zeroing.n++}
}
window.addEventListener('devicemotion',onMotion);

function loop(){render();requestAnimationFrame(loop)}

function msgs(){
 const m=[];
 if(!window.isSecureContext)m.push('<div class="note warn"><b>Tilt sensor is blocked on this address.</b> Chrome only shares motion data with secure pages. On the tablet, open <code>chrome://flags/#unsafely-treat-insecure-origin-as-secure</code>, add <code>'+location.origin.replace(/[<>&"]/g,'')+'</code>, set it to Enabled and relaunch Chrome.</div>');
 if(demo)m.push('<div class="note">No tilt sensor found here, so this is a demo: drag inside the orange dashed box to tilt it.</div>');
 $('msgs').innerHTML=m.join('');
}

function zinfo(){$('zinfo').textContent=(S.ref?'Zero is set from the angles you entered.':S.up?'Zero is set from your level-ground calibration.':'No zero set: reading assumes the tablet sits square to the trailer.')+(S.dir==='learn'?(S.fwd?' Front direction learned.':' Front direction not learned yet.'):'')}

function collect(btn,done){
 if(!g){$('zinfo').textContent='No sensor data yet.';return}
 zeroing={sum:[0,0,0],n:0};let t=3;btn.disabled=true;
 const tick=()=>{
  if(t>0){$('zinfo').textContent='Hold still\u2026 '+t;t--;setTimeout(tick,1000);return}
  const z=zeroing;zeroing=null;btn.disabled=false;
  if(z.n<5){$('zinfo').textContent='Not enough sensor data, try again.';return}
  done(norm(z.sum));
 };tick();
}
$('bZero').addEventListener('click',()=>{
 if(demo){dP=0;dR=0;return}
 collect($('bZero'),v=>{S.up=v;S.ref=null;save();zinfo()});
});
$('bLearn').addEventListener('click',()=>{
 if(demo)return;
 if(!S.up&&!S.ref){$('zinfo').textContent='Set zero first (on level ground, or from known angles).';return}
 collect($('bLearn'),v=>{
  // the change from the zero reading is the nose going up
  const up=S.ref?S.ref.g:S.up,d=dot(v,up),h=[v[0]-up[0]*d,v[1]-up[1]*d,v[2]-up[2]*d];
  if(len(h)<0.025){$('zinfo').textContent='Not enough tilt. Raise the nose more (about 1.5\u00b0) and try again.';return}
  S.fwd=norm(h);S.dir='learn';if(S.ref)S.up=solveUp(S.ref.g,S.ref.p,S.ref.r);save();setUI();zinfo();
 });
});
$('bClear').addEventListener('click',()=>{S.up=null;S.ref=null;save();zinfo()});
$('bRef').addEventListener('click',()=>{
 if(demo)return;
 const P=(parseFloat($('refP').value)||0)*($('refPd').value==='low'?-1:1),R=(parseFloat($('refR').value)||0)*($('refRd').value==='driver'?-1:1);
 if(Math.abs(P)>15||Math.abs(R)>15){$('zinfo').textContent='Angles over 15\u00b0 look wrong. Check them and try again.';return}
 collect($('bRef'),v=>{
  S.ref={g:v,p:P,r:R};
  S.up=solveUp(v,P,R);save();zinfo();
  if(!S.up&&S.dir==='learn')$('zinfo').textContent='Angles saved. Now raise the nose a few inches and tap Learn front.';
 });
});

let lock=null;
async function wake(){try{lock=await navigator.wakeLock.request('screen');$('bWake').textContent='Screen stays on';lock.addEventListener('release',()=>{$('bWake').textContent='Keep screen on'})}catch(e){$('bWake').textContent='Screen lock not available'}}
$('bWake').addEventListener('click',wake);
document.addEventListener('visibilitychange',()=>{if(lock&&document.visibilityState==='visible')wake()});
$('bFull').addEventListener('click',()=>{try{document.fullscreenElement?document.exitFullscreen():document.documentElement.requestFullscreen().catch(()=>{})}catch(e){}});

// settings
// narrow the picture to just fit the longest amount text that can appear
let VB=[-90,580];
function fit(){
 const pic=$('pic'),ids=['tL','tR','tL2','tR2','tJack','tJ2'],keep=ids.map(i=>$(i).textContent);
 const big='over '+fmt(MAXS),bigT='over '+fmt(MAXT),fo=S.mode==='front';
 $('tL').textContent=$('tR').textContent=fo?'':big;$('tL2').textContent=$('tR2').textContent=fo?'':'raise here';
 $('tJack').textContent='Lower '+bigT;$('tJ2').textContent='tongue jack';
 let bb;try{bb=pic.getBBox()}catch(e){}
 ids.forEach((i,n)=>$(i).textContent=keep[n]);
 if(!bb||!bb.width)return;
 const h=Math.ceil(Math.max(200-bb.x,bb.x+bb.width-200)+10);
 VB=[200-h,2*h];pic.setAttribute('viewBox',VB[0]+' 0 '+VB[1]+' 470');
 $('frame').style.setProperty('--ar',(VB[1]/470).toFixed(3));
}
if(document.fonts&&document.fonts.ready)document.fonts.ready.then(fit);
for(const [id,m] of [['mBoth','both'],['mFront','front']])$(id).addEventListener('click',()=>{if(S.mode===m)return;S.mode=m;save();setUI();if(V.on){V.task='init';V.allSaid=false;V.lvl={side:false,tongue:false}}});
const conv=f=>v=>Math.round(v*f*100)/100;
function setUI(){
 for(const k of ['mount','dir','unit','tol','track','jack','axles','vfocus','vsound','vrate','vrem','smooth'])$(k).value=S[k];
 $('dirL').firstChild.textContent=DIRL[S.mount]+' ';
 document.querySelectorAll('.u').forEach(e=>e.textContent=S.unit);
 $('mBoth').setAttribute('aria-pressed',String(S.mode!=='front'));$('mFront').setAttribute('aria-pressed',String(S.mode==='front'));
 $('nSide').classList.toggle('off',S.mode==='front');
 const two=S.axles==='dual';$('ax1').style.display=two?'none':'';$('ax2').style.display=two?'':'none';
 $('jackL').textContent=two?'Tongue jack to midway between the axles':'Axle center to tongue jack';
 $('measTxt').textContent=two?'Dual axle: measure the tongue jack distance from the jack to the point halfway between the two axles, since the trailer pivots there when you work the jack. Measure track width from the center of the left tire to the center of the right tire, the same as a single axle. When you raise the low side, put the blocks or ramp under both tires on that side.':'Measure track width from the center of the left tire to the center of the right tire, and the jack distance from the tongue jack to the center of the axle. Replace the starting values (80 in track, 180 in to the jack).';
 fit();
 $('where').textContent='Top view, front of trailer at top. '+($('mount').selectedOptions[0].text)+'.';
}
for(const k of ['mount','dir','tol','track','jack'])$(k).addEventListener('change',e=>{
 S[k]=['tol','track','jack'].includes(k)?Math.max(0,parseFloat(e.target.value)||0):e.target.value;
 if(k==='mount'){S.up=null;S.fwd=null;S.ref=null}
 if(k==='dir'&&S.dir!=='learn')S.fwd=null;
 if(k==='dir'&&S.ref)S.up=solveUp(S.ref.g,S.ref.p,S.ref.r);
 zinfo();
 save();setUI();
});
for(const k of ['vfocus','vsound','vrate','vrem','smooth','axles'])$(k).addEventListener('change',e=>{
 S[k]=e.target.value;save();
 if(k==='axles')setUI();
 if(k==='vfocus'){V.task='init';V.allSaid=false}
});
$('unit').addEventListener('change',e=>{
 const to=e.target.value;if(to===S.unit)return;
 const c=conv(to==='cm'?2.54:1/2.54);S.tol=c(S.tol);S.track=c(S.track);S.jack=c(S.jack);S.unit=to;save();setUI();
});

// demo drag when there is no sensor
const pic=$('pic');
pic.addEventListener('pointermove',e=>{
 if(!demo||!(e.buttons&1))return;
 const b=pic.getBoundingClientRect(),x=(e.clientX-b.left)/b.width*VB[1]+VB[0]-200,y=(e.clientY-b.top)/b.height*470-275;
 dR=Math.max(-4,Math.min(4,x/62*4));dP=Math.max(-4,Math.min(4,-y/62*4));
});
pic.addEventListener('pointerdown',e=>{if(demo){pic.setPointerCapture(e.pointerId)}});

// iOS needs a tap to allow motion; Android does not
if(/iPhone|iPad|iPod/.test(navigator.userAgent)&&typeof DeviceMotionEvent!=='undefined'&&typeof DeviceMotionEvent.requestPermission==='function'){
 const b=document.createElement('button');b.textContent='Allow tilt sensor';b.className='pri';
 b.addEventListener('click',()=>DeviceMotionEvent.requestPermission().then(()=>b.remove()).catch(()=>{}));
 $('msgs').before(b);
}

setTimeout(()=>{if(!last){demo=true;dP=1.2;dR=-0.8;msgs()}},2500);
setUI();zinfo();msgs();voiceUI();loop();
}
</script>
</body>
</html>
)LVL";

template <typename C>
void sendLevelPage(C &client) {
  client.print(F("HTTP/1.1 200 OK\r\n"
                 "Content-Type: text/html; charset=utf-8\r\n"
                 "Cache-Control: no-cache\r\n"
                 "Connection: close\r\n\r\n"));
  const size_t n = sizeof(LEVEL_HTML) - 1;
  for (size_t i = 0; i < n; i += 1024) {
    size_t len = (n - i < 1024) ? (n - i) : 1024;
    client.write((const uint8_t *)LEVEL_HTML + i, len);
  }
}
