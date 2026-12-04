import {Vox,M4} from './engine.js';
const SK=[0xe0a97f,0xc98d63,0xf0c4a0,0xb87a55],HA=[0x33231a,0xe8e2d4,0x1d1f2c,0x7a4a24],SH=[0x1fb6e8,0x7a46e0,0xe8eefc,0xe0a52a],PA=[0x2c3f8f,0x2a2440,0x1e5f8c,0x4a3a66],AC=[0xffe27a,0x35c8ff,0xd8364a,0xffffff];
// Placeholder skins. Origin of each part is its joint; the figure faces -z.
export function character(E,i){const s=SK[i],h=HA[i],t=SH[i],p=PA[i],a=AC[i];
 const head=new Vox().box(-4,0,-4,3,7,3,s,.14).box(-4,5,-4,3,7,3,h,.2).box(-4,1,-1,3,7,3,h,.2).set(-3,3,-4,[1,1,1]).set(2,3,-4,[1,1,1]).box(-2,3,-4,-2,3,-4,0x2a2f55).box(1,3,-4,1,3,-4,0x2a2f55).box(-1,1,-4,0,1,-4,0x8d5a44);
 if(i===0){head.box(-5,7,-5,4,8,4,0xf2c14a,.15);for(let x=-5;x<=4;x+=3)for(const z of[-5,4])head.box(x,9,z,x,10,z,0xf2c14a)}
 if(i===2)head.box(-5,6,-5,4,7,4,0xffffff,.08).box(-4,8,-4,3,10,3,0xd8364a,.14).box(-3,11,-3,2,12,2,0xd8364a,.14).box(-1,13,-1,1,15,1,0xffffff);
 if(i===3)head.box(-5,4,-5,4,5,4,a,.08);
 const body=new Vox().box(-4,0,-2,3,11,1,t,.18).box(-4,0,-2,3,0,1,0x23263a).box(-1,0,-3,0,0,-3,a);
 if(i===0)body.box(-1,1,-2,0,11,-2,a);if(i===1)for(let k=0;k<8;k++)body.box(k-4,3+k,-2,k-4,3+k,-2,a);if(i===2)body.box(-4,5,-2,3,6,-2,a);if(i===3)body.box(-2,4,-2,1,7,-2,a);
 const arm=f=>{const v=new Vox().box(-2,-10,-2,1,1,1,t,.18).box(-2,-10,-2,1,-7,1,s,.14);if(f&&i===1){v.box(-1,-12,-12,0,-11,-3,0x9b5cff,.2).box(-1,-12,-12,-1,-12,-3,0xd9c2ff).box(-3,-12,-3,2,-11,-3,0x6a35c8).box(-1,-12,-2,0,-11,1,0x3a2818)}return v};
 const leg=()=>new Vox().box(-2,-12,-2,1,-1,1,p,.18).box(-2,-12,-2,1,-10,1,0x5a3826,.15);
 const P={head:E.model(head),body:E.model(body),al:E.model(arm(0)),ar:E.model(arm(1)),l:E.model(leg())};
 return(x,y,z,sc,time,o)=>{const b=M4.chain(M4.t(x,y,z),M4.ry(o.turn||0),M4.s(sc)),br=Math.sin(time*1.6+i)*.03,w=o.wave||0,j=(m,q)=>({m,w:M4.mul(b,q),y,amb:o.amb,key:o.key,hi:o.hi});
  return[j(P.head,M4.chain(M4.t(0,24,0),M4.ry(o.yaw||0),M4.rx(o.pitch||0))),j(P.body,M4.t(0,12,0)),j(P.al,M4.chain(M4.t(-6,22,0),M4.rz(-.04-br),M4.rx(br*2))),
   j(P.ar,M4.chain(M4.t(6,22,0),M4.rz(.04+br+w*(2.55+Math.sin(time*7)*.28)),M4.rx(-br*2))),j(P.l,M4.t(-2,12,0)),j(P.l,M4.t(2,12,0))]}}
export function gnome(E){const v=new Vox(),r=0xd8364a,w=0xffffff;v.box(-4,0,-3,-1,3,2,0x23263a).box(1,0,-3,4,3,2,0x23263a).box(-4,4,-3,4,12,2,r,.16).box(-4,5,-3,4,6,2,0x23263a).box(-1,5,-4,1,6,-4,0xf2c14a).box(-7,5,-2,-5,12,1,r,.16).box(5,5,-2,7,12,1,r,.16).box(-7,5,-2,-5,6,1,w).box(5,5,-2,7,6,1,w).box(-4,13,-4,4,20,3,0xf0c4a0,.06).box(-4,9,-5,4,15,-5,w,.08).box(-3,7,-5,3,8,-5,w,.08).box(-1,16,-6,1,17,-5,0xe89a86).box(-2,18,-4,-2,18,-4,0x2a2f55).box(2,18,-4,2,18,-4,0x2a2f55).box(-5,20,-5,5,21,4,w,.08);for(let i=0;i<12;i++){const q=Math.min(4,i>>1);v.box(-4+q,22+i,-4+q,4-q,22+i,3-q,r,.16)}v.box(-1,33,-1,1,35,1,w);return E.model(v)}
const sprite=(E,rows,pal)=>{const v=new Vox();rows.forEach((r,y)=>[...r].forEach((c,x)=>{if(pal[c])v.box(x-8,7-y,-1,x-8,7-y,0,pal[c])}));return E.model(v)};
export const items=E=>({
 ranky:sprite(E,['................','................','.......a........','..a...aba...a...','.aba..aba..aba..','..a..abcba..a...','..aa.abcba.aa...','..abaabcbaaba...','..abbabcbabba...','..abbbbbbbbba...','..abdbbebbdba...','..abbbbbbbbba...','..accccccccca...','..aaaaaaaaaaa...'],{a:0xa86f14,b:0xffcb45,c:0xfff0a8,d:0x35c8ff,e:0xe0415a}),
 shardy:sprite(E,['................','..........aa....','.........acba...','........accba...','.......accbba...','......accbba....','.....acccbba....','.....accbbda....','....acccbda.....','....accbbda.....','...acccbda......','...accbbda......','...acbbda.......','...abdda........','....aaa.........'],{a:0x5a2bb5,b:0x9a5cff,c:0xdcc4ff,d:0x7a40dd}),
 klice:sprite(E,['................','.....aaaaa......','....abbbbba.....','....ab...ba.....','....ab...ba.....','....abbbbba.....','.....aabaa......','......aba.......','......aba.......','......aba.......','......abaaa.....','......abbba.....','......abaa......','......abbba.....','......aaaaa.....'],{a:0xb07a1c,b:0xffd45e}),
 otaznik:sprite(E,['................','....aaaaaaa.....','...abbbbbbba....','...abbaaabba....','...abba.abba....','...aaaa.abba....','......aabbba....','.....abbbaa.....','.....abbaa......','.....abba.......','.....aaaa.......','.....abba.......','.....abba.......','.....aaaa.......'],{a:0xb07a1c,b:0xffd45e})});
export function chest(E){const c=0xa8702f,d=0x3a2818,g=0xffd45e;const b=new Vox().box(-7,0,-7,6,9,6,c,.12).box(-5,2,-5,4,9,4,0x120c08);for(let x=-5;x<=4;x++)for(let z=-5;z<=4;z++)for(let y=3;y<=9;y++)b.m.delete(b.k(x,y,z));for(const x of[-7,6])for(const z of[-7,6])b.box(x,0,z,x,9,z,d);b.box(-7,0,-7,6,0,-7,d).box(-7,9,-7,6,9,-7,d).box(-1,7,-8,0,9,-8,g);
 const l=new Vox().box(-7,0,-14,6,4,-1,c,.12);for(let x=-6;x<=5;x++)for(let z=-13;z<=-2;z++)for(let y=0;y<=3;y++)l.m.delete(l.k(x,y,z));l.box(-7,0,-14,6,0,-14,d).box(-7,4,-14,6,4,-14,d);for(const x of[-7,6])l.box(x,0,-14,x,4,-14,d);l.box(-1,-1,-15,0,1,-15,g);return{b:E.model(b),l:E.model(l)}}
