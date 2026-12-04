import {createEngine,M4} from './engine.js';
import {character,gnome,items,chest} from './models.js';
import {B,YN,YT,YG,YL} from './world.js';
const $=s=>document.querySelector(s),$$=s=>[...document.querySelectorAll(s)];
const calm=matchMedia('(prefers-reduced-motion:reduce)').matches;let mob=innerWidth<=800;
const store={get(k){try{return localStorage.getItem(k)}catch{return null}},set(k,v){try{localStorage.setItem(k,v)}catch{}}};
// ---- team: edit names and roles here
const TEAM=[['Steve_idk','Role k doplnění'],['Zejik','Role k doplnění'],['Nikolas','Role k doplnění'],['krtecek','Trial Helper'],['Tady můžeš být ty','Hledáme buildery. Napiš nám ticket na Discordu.']];
let sel=0,selX=0,good='ranky',waveT=-9,now=0;
let tt;const toast=m=>{const t=$('#toast');t.textContent=m;t.classList.add('on');clearTimeout(tt);tt=setTimeout(()=>t.classList.remove('on'),2600)};
$$('[data-copy]').forEach(b=>b.onclick=async()=>{const v=b.dataset.copy;try{await navigator.clipboard.writeText(v);toast('Adresa zkopírovaná. Vlož ji do Minecraftu.')}catch{toast('Adresa serveru: '+v)}});
$$('[data-soon]').forEach(b=>b.onclick=()=>toast(b.dataset.soon));
const tabs=$$('[role=tab]'),tab=t=>tabs.forEach(x=>{const on=x===t;x.setAttribute('aria-selected',on);x.tabIndex=on?0:-1;$('#'+x.getAttribute('aria-controls')).hidden=!on});
tabs.forEach((t,i)=>{t.onclick=()=>tab(t);t.onkeydown=e=>{if(e.key==='ArrowRight'||e.key==='ArrowLeft'){const n=tabs[1-i];tab(n);n.focus()}}});if(/Android|iPhone|iPad/.test(navigator.userAgent))tab(tabs[1]);
TEAM.forEach(([n],i)=>{const b=document.createElement('button');b.textContent=i===4?'?':n;if(i===4)b.setAttribute('aria-label',n);b.setAttribute('aria-pressed',i===0);b.onclick=()=>{sel=i;waveT=now;$('#tn').textContent=TEAM[i][0];$('#tr').textContent=TEAM[i][1];$$('#pick button').forEach((x,k)=>x.setAttribute('aria-pressed',k===i))};$('#pick').append(b)});
$$('#goods button').forEach(b=>b.onclick=b.onmouseenter=b.onfocus=()=>{good=b.dataset.i;$$('#goods button').forEach(x=>x.setAttribute('aria-pressed',x===b))});
// ---- advent calendar
{const d=new Date(),dec=d.getMonth()===11,today=dec?Math.min(24,d.getDate()):0;const TIPS=['Příkazem /settings si nastavíš, kdo ti může psát.','Kamaráda přidáš přes /friend add a jeho jméno.','Za každé hlasování dostaneš 30 shardů a Common klíč.','První tři, kdo najdou trpaslíka, dostanou klíč k Vánoční bedně.','Když najdeš všechny dárky u spawnu, dostaneš VIP crate zdarma.','V /settings povolíš teleport třeba jen přátelům.'];const C=['var(--sky)','var(--ame)','var(--red)'];let open=new Set(JSON.parse(store.get('okenka')||'[]'));
 for(let n=1;n<=24;n++){const b=document.createElement('button');b.innerHTML=`<i>${n}</i>`;b.style.setProperty('--c',C[(n*2+(n>>2))%3]);b.setAttribute('aria-label',`Okénko ${n}`);if(n===today)b.className='today';if(open.has(n)&&n<=today)b.classList.add('open');
  b.onclick=()=>{if(n>today){b.classList.remove('no');void b.offsetWidth;b.classList.add('no');$('#tip').textContent=`Okénko ${n} se otevře ${n}. prosince.`;return}b.classList.add('open');open.add(n);store.set('okenka',JSON.stringify([...open]));$('#tip').textContent=TIPS[(n-1)%TIPS.length]+(n===today?' Dnešní odměnu si vyzvedni ve hře.':'')};$('#cal').append(b)}}
// ---- camera stops, one per section. dim = darkness behind text
const K=()=>{const x=129.5+14*selX;return mob?[
 {pos:[160,B+32,-4],tgt:[165,B+62,100],fov:62,dim:0},{pos:[160,B+28,26],tgt:[164,B+40,100],fov:58,sy:-.2,dim:.85},{pos:[158,B+30,44],tgt:[164,B+36,97],fov:62,sy:-.3,dim:.85,via:[150,B+36,-18]},
 {pos:[158,YN+1,4],tgt:[160,YN-2,60],fov:46,sy:-.42,dim:.9},{pos:[x,YT-1,18],tgt:[x,YT-2,60],fov:52,sy:-.36,dim:.6},{pos:[152,YG,8],tgt:[152,YG-3,60],fov:52,sy:-.42,dim:.8},{pos:[152,YL+3,0],tgt:[152,YL+2,66],fov:52,sy:-.4,dim:.5}]:[
 {pos:[143,B+32,2],tgt:[143,B+45,100],fov:43,dim:0},{pos:[147,B+28,24],tgt:[152,B+36,100],fov:42,sx:.12,dim:.72},{pos:[150,B+30,46],tgt:[164,B+36,97],fov:50,sx:.42,dim:.8,via:[150,B+36,-18]},
 {pos:[154,YN+2,10],tgt:[157,YN-1,60],fov:44,sx:.36,dim:.85},{pos:[x-3,YT-1,17],tgt:[x,YT-2,60],fov:42,sx:.34,dim:.55},{pos:[152,YG+1,10],tgt:[152,YG-2,60],fov:44,sx:.36,dim:.6},{pos:[152,YL+4,4],tgt:[152,YL+3,66],fov:46,sx:.34,dim:.5}]};
const TINT=[[.9,.95,1],[.9,.95,1],[.9,.95,1],[1,.72,.3],[.45,.8,1],[.8,.5,1],[1,.4,.1]];
const lerp=(a,b,t)=>a+(b-a)*t,sm=t=>t*t*t*(t*(t*6-15)+10),cl=(v,a=0,b=1)=>Math.min(b,Math.max(a,v));
const secs=$$('section');let anchors=[];const measure=()=>{anchors=secs.map((s,i)=>i?Math.min(s.offsetTop+(mob?innerHeight*.5+10:s.offsetHeight/2),document.documentElement.scrollHeight-innerHeight/2-4):innerHeight/2)};
const stopAt=()=>{const s=scrollY+innerHeight/2;let i=0;while(i<anchors.length-2&&s>anchors[i+1])i++;return i+cl((s-anchors[i])/(anchors[i+1]-anchors[i]))};
const camAt=p=>{const k=K(),i=Math.min(k.length-2,Math.floor(p)),a=k[i],b=k[i+1],t=sm(cl((p-i-.14)/.72)),v=a.via,m=(x,y,q)=>v?(1-t)**2*x+2*t*(1-t)*q+t*t*y:lerp(x,y,t);
 return{pos:a.pos.map((x,j)=>m(x,b.pos[j],v&&v[j])),tgt:a.tgt.map((x,j)=>m(x,b.tgt[j],v&&[152,B+12,60][j])),fov:lerp(a.fov,b.fov,t),sx:lerp(a.sx||0,b.sx||0,t),sy:lerp(a.sy||0,b.sy||0,t),dim:lerp(a.dim,b.dim,t),tint:TINT[i].map((x,j)=>lerp(x,TINT[i+1][j],t))}};
// ---- gnomes
const G=[[177,B+18,79,.17],[171,YN-9,54,.17],[160.5,YG-9,53,.15]];const got=new Set();let hop=-9,hopI=0;
$('#gnome').onclick=()=>{const i=+$('#gnome').dataset.i;if(got.has(i))return;got.add(i);hop=now;hopI=i;$('#g').textContent=`Trpaslíci ${got.size}/3`;toast(got.size===3?'Máš všechny tři! Další potkáš na spawnu ve hře.':`Máš ho! Ještě ${got.size===1?'dva':'jeden'}.`)};
const mouse=[0,0],ms=[0,0];addEventListener('pointermove',e=>{if(e.pointerType==='mouse'){mouse[0]=e.clientX/innerWidth*2-1;mouse[1]=e.clientY/innerHeight*2-1}});
(async()=>{let E;try{E=await createEngine($('#c'),{snow:calm?0:mob?500:1000})}catch(e){console.error(e)}
 measure();if(!E){document.body.classList.add('nogl');return}
 const people=[0,1,2,3].map(i=>character(E,i)),gn=gnome(E),it=items(E),ch=chest(E);let dpr=Math.min(devicePixelRatio||1,mob?1.6:1.75),W=0,H=0;
 const size=()=>{mob=innerWidth<=800;const r=$('.stage').getBoundingClientRect();W=r.width;H=r.height;E.resize(Math.round(W*dpr),Math.round(H*dpr));measure()};size();addEventListener('resize',size);document.fonts?.ready.then(measure);new ResizeObserver(measure).observe($('main'));
 let p=stopAt(),last=performance.now(),slow=0,dimO=-1,yO='',lid=0;const gs={ranky:0,shardy:0,klice:0};const links=$$('.top nav a'),ins=$$('main .in');
 const hall={amb:[.62,.66,.95],key:[1.5,1.2,.85]},cave={amb:[.75,.6,1.25],key:[1.25,1.05,1.1]};
 function frame(t){requestAnimationFrame(frame);const dt=Math.min(.3,(t-last)/1000);const raw=t-last;last=t;now=t/1000;const T=calm?0:now;
  if(raw>26&&raw<200){if(++slow>50&&dpr>.8){dpr*=.82;slow=0;size()}}else slow=Math.max(0,slow-1);
  p=calm?stopAt():lerp(p,stopAt(),1-Math.exp(-dt*7));selX=lerp(selX,sel,1-Math.exp(-dt*6));for(let i=0;i<2;i++)ms[i]=lerp(ms[i],mouse[i],1-Math.exp(-dt*4));
  const c=camAt(p);if(!calm){c.pos[0]+=ms[0]*1.5;c.pos[1]-=ms[1]*.8}c.star=mob?[2,3,.12,.3]:[.18,.4,2,3];
  const D=Math.round(c.dim*50)/50;if(D!==dimO)document.documentElement.style.setProperty('--dim',dimO=D);
  const Y='Y '+Math.round(c.pos[1]>B+17?64+(c.pos[1]-B-17)*.5:64-(B+17-c.pos[1])/(B+17-YL-4)*123).toString().replace('-','−');if(Y!==yO)$('#y').textContent=yO=Y;
  const near=['','pripojeni','pripojeni','novinky','tym','shop',''][Math.round(p)];links.forEach(a=>a.classList.toggle('on',!!near&&a.hash==='#'+near));
  for(const n of ins){const r=n.getBoundingClientRect(),cut=78-r.top,on=cut>0&&r.bottom>0;if(on)n.style.setProperty('--cut',Math.round(cut)+'px');n.classList.toggle('cut',on)}
  const M=[];
  if(Math.abs(p-4)<1.3){people.forEach((f,i)=>{const me=i===sel,x=129.5+14*i;const w=me?cl(1-Math.abs(now-waveT-1)/1+.35):0;M.push(...f(x,YT-9,56.5,.42,T,{...hall,hi:me?.22:-.12,wave:calm?0:cl(w),yaw:me?-ms[0]*.75-.12:(sel-i)*-.16,pitch:me?ms[1]*.3:0,turn:me?Math.sin(T*.6)*.12:0}))});
   M.push({m:it.otaznik,w:M4.chain(M4.t(185.5,YT-2+Math.sin(T*1.5)*.4,56.5),M4.ry(T*.9),M4.s(.5)),y:YT,...hall,hi:sel===4?.4:0})}
  if(Math.abs(p-5)<1.3){lid=lerp(lid,cl(1.6-Math.abs(p-5)*3),1-Math.exp(-dt*4));const bx=152.5,by=YG-9;M.push({m:ch.b,w:M4.chain(M4.t(bx,by,59),M4.s(.62)),y:by,...cave},{m:ch.l,w:M4.chain(M4.t(bx,by+6.2,59+7*.62),M4.rx(lid*1.9),M4.s(.62)),y:by,...cave});
   Object.keys(gs).forEach((k,i)=>{gs[k]=lerp(gs[k],good===k?1:0,1-Math.exp(-dt*7));const a=gs[k],side=(i-1)*8.2*lid;M.push({m:it[k],w:M4.chain(M4.t(bx+side*(1-a*.0),by+2+lid*(9.5+a*2.2+(i===1?4.5:0))+Math.sin(T*1.4+i*2)*.35,57-a*5),M4.ry(a*T*1.1*(a>.5?1:0)+Math.sin(T*.8+i)*.35),M4.s((.24+a*.2)*lid+.001)),y:by,...cave,hi:a*.35})})}
  let vis=null;G.forEach((g,i)=>{const h=now-hop;if(got.has(i)&&!(hopI===i&&h<1))return;const up=got.has(i)?Math.sin(h*Math.PI)*6:Math.abs(Math.sin(T*2.4))*.5,s=got.has(i)?g[3]*(1-h*.6):g[3];M.push({m:gn,w:M4.chain(M4.t(g[0]+.5,g[1]+up,g[2]+.5),M4.ry(got.has(i)?h*9:Math.sin(T*.8)*.4),M4.s(s)),y:g[1],...(i?hall:{amb:[.6,.6,.95],key:[1.5,.95,.7]})});if(!got.has(i)&&Math.abs(c.pos[1]-g[1])<26)vis=i});
  E.draw(c,T,M,{snow:cl((c.pos[1]-B-2)/14),dust:cl((B-4-c.pos[1])/14),tint:c.tint});
  const gb=$('#gnome');let pr=vis!==null&&E.project([G[vis][0]+.5,G[vis][1]+3,G[vis][2]+.5]);if(pr&&pr[0]>0&&pr[0]<1&&pr[1]>0&&pr[1]<1){const hh=Math.max(48,G[vis][3]*40*pr[2]*H);gb.hidden=false;gb.dataset.i=vis;gb.style.height=hh+'px';gb.style.width=Math.max(44,hh*.6)+'px';gb.style.transform=`translate(${pr[0]*W}px,${pr[1]*H}px) translate(-50%,-50%)`}else gb.hidden=true;
  if(!document.body.classList.contains('ready'))document.body.classList.add('ready')}
 requestAnimationFrame(frame)})();
