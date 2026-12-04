// WebGL2 renderer: baked voxel world + animated voxel models + particles.
import {COUNT,B,YL,BANDS,MAT,GLOW} from './world.js';
const COMMON=`#version 300 es
precision highp float;precision highp int;
uniform vec3 uC,uR,uU,uF;uniform vec4 uP;uniform float uT;
vec4 proj(vec3 p){vec3 d=p-uC;float w=dot(d,uF);return vec4(dot(d,uR)/uP.x+uP.z*w,dot(d,uU)/uP.y+uP.w*w,w*1.00334-2.00334,w);}
`;
const TONE=`
vec3 tone(vec3 c){c*=1.15;c=c*(1.+c/9.)/(1.+c*.62);c=pow(clamp(c,0.,1.),vec3(1./2.2));float l=dot(c,vec3(.3333));return clamp(l+(c-l)*1.16,0.,1.);}
const vec3 skT=vec3(.0116,.0252,.2384),skM=vec3(.0685,.1274,.6038),skH=vec3(1.,.4851,.3515);
vec3 sky(vec3 d){float y=max(0.,d.y);return y<.22?mix(skH,skM,pow(y/.22,.8)):mix(skM,skT,min(1.,(y-.22)/.45));}
`;
const worldVS=COMMON+`
layout(location=0) in uvec3 aP;layout(location=1) in uvec2 aD;layout(location=2) in vec3 l0;layout(location=3) in vec3 l1;layout(location=4) in vec3 l2;layout(location=5) in vec3 l3;
uniform vec4 uM[80];uniform float uVar[80];uniform float uMir;
out vec2 vU;out vec3 vW;flat out ivec3 vB;flat out vec3 c0,c1,c2,c3;flat out vec4 vM;flat out float vV;flat out int vId,vDir;
vec3 dec(vec3 c){return pow(c,vec3(2.4))*5.;}
void main(){vec2 u=vec2(gl_VertexID&1,gl_VertexID>>1);int d=int(aD.x);float e=float(d&1);vec3 p=vec3(aP);
 p+=d<2?vec3(e,u.y,u.x):d<4?vec3(u.x,e,u.y):vec3(u.x,u.y,e);vW=p;vU=u;vB=ivec3(aP);vDir=d;vId=int(aD.y);vM=uM[vId];vV=uVar[vId];
 c0=dec(l0);c1=dec(l1);c2=dec(l2);c3=dec(l3);if(uMir>0.)p.y=2.*uMir-p.y;gl_Position=proj(p);}`;
const worldFS=COMMON+TONE+`
in vec2 vU;in vec3 vW;flat in ivec3 vB;flat in vec3 c0,c1,c2,c3;flat in vec4 vM;flat in float vV;flat in int vId,vDir;
uniform float uMir;uniform sampler2D uRef;uniform vec2 uRes;out vec4 o;
float hf(int a,int b,int c,int d){uint h=uint(a)*374761393u+uint(b)*668265263u+uint(c)*2147483647u+uint(d)*1274126177u;h=(h^(h>>13))*1274126177u;h^=h>>16;h*=2246822519u;h^=h>>13;return float(h&65535u)/65535.;}
void main(){if(uMir>0.&&vW.y<uMir+.02)discard;
 ivec2 q=clamp(ivec2(vU*16.),0,15);int a=q.x,b=q.y;vec2 fw=fwidth(vU*16.);float det=clamp(1.6-max(fw.x,fw.y)*.8,0.,1.);
 int face=vDir<2?0:vDir==3?1:vDir==2?3:2;ivec3 t3=ivec3(vB.x*16+a,vB.y*16+b,vB.z*16+face);
 vec3 c=vM.rgb;float n=floor(hf(t3.x,t3.y,t3.z,vId)*4.)/3.;float t=1.+(n-.5)*2.*vV*det;vec3 em=vec3(0);
 vec3 snow=vec3(.887,.923,1.);
 if(vId==2){if(face==1)c=snow;else{float ed=11.-floor(hf(t3.x,vB.z,vB.y,face)*3.);c=float(b)>=ed?snow:vec3(.199,.0976,.0513);}}
 if((vId==6||vId==23)&&b%4==0)t*=mix(1.,.68,det);
 if(vId==5&&face!=1&&(a+int(hf(vB.x,vB.y,vB.z,0)*3.))%4==0)t*=mix(1.,.7,det);
 if(vId==17){int r=b/4;if(b%4==0||(a+(r&1)*4)%8==0)t*=mix(1.,.66,det);}
 if(vId==9&&b%5==0)t*=mix(1.,.7,det);
 if(vId==7&&hf(t3.x,t3.y,t3.z,9)>.84)t*=mix(1.,.45,det);
 if((vId==4||vId==19||vId==34||(vId>29&&vId<33))&&hf(t3.x/3,t3.y/2,t3.z,5)>.8)t*=mix(1.,.8,det);
 if(vId==10||vId==11){if(a==0||a==15||b==0||b==15||(vId==10&&(a==7||b==7)))t*=mix(1.,.25,det);}
 if(vId>29&&vId<33){ivec2 k=q/2;float h=hf(vB.x*8+k.x,vB.y*8+k.y,vB.z*8+face,77);if(h>.7&&k.x>0&&k.x<7&&k.y>0&&k.y<7){vec3 oc=vId==30?vec3(.12,.75,1.):vId==31?vec3(1.,.62,.12):vec3(1.,.08,.12);float tw=.5+.5*sin(uT*1.7+float(vB.x*7+vB.y*3));c=oc;em=oc*(.16+.3*tw*tw);}}
 vec3 L=mix(mix(c0,c1,vU.x),mix(c2,c3,vU.x),vU.y);vec3 col;
 if(vM.w>0.){float e=min(vM.w,2.6);
  if(vId==33){vec2 g=vDir==3?vW.xz:vec2(vW.x+vW.z,vW.y+uT*2.2);g=floor(g*8.)/8.;float w=sin(g.x*.9+uT*.5+sin(g.y*.7+uT*.35)*2.)+sin(g.y*1.1-uT*.4+sin(g.x*.5)*2.);col=mix(vec3(.62,.035,.004),vec3(2.3,.85,.12),smoothstep(-1.2,1.9,w))*(.9+n*.2);}
  else if(vId==37){vec2 g=floor((vW.xy-vec2(152.5,${YL-4}.))*8.)/8.;float r=length(vec2(g.x,mod(g.y,14.)-7.));float w=sin(r*1.5-uT*2.+atan(g.x,mod(g.y,14.)-7.)*2.);col=mix(vec3(.10,.01,.42),vec3(1.1,.35,2.1),smoothstep(-.9,1.2,w)*.95+n*.05);}
  else{float tw=vId>11&&vId<16?.72+.42*sin(uT*2.1+float(vB.x*5+vB.y*11+vB.z*3)):1.;col=c*t*e*tw;}}
 else col=c*t*L+em;
 if(vId==16&&vDir==3&&uMir==0.){vec3 d=normalize(vW-uC);float f=.28+.62*pow(1.-abs(d.y),3.);vec2 s=gl_FragCoord.xy/uRes;s.x+=sin(vW.z*2.1+uT*.6)*.0018;col=mix(col,texture(uRef,s).rgb,f);}
 float dist=length(vW-uC);vec3 fc=mix(skH,skM,.35);float f=vW.y>${B}.-4.?1.-exp(-pow(dist/400.,2.2)):0.;col=mix(col,fc,f);
 o=vec4(uMir>0.?col:tone(col),1.);}`;
const fullVS=COMMON+`out vec2 v;void main(){v=vec2((gl_VertexID<<1)&2,gl_VertexID&2)*2.-1.;gl_Position=vec4(v,.99999,1.);}`;
const skyFS=COMMON+TONE+`in vec2 v;out vec4 o;uniform float uMir;uniform vec4 uStar;float h(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5);}
void main(){vec3 d=normalize(uF+uR*(v.x-uP.z)*uP.x+uU*(v.y-uP.w)*uP.y);if(uMir>0.)d.y=-d.y;vec3 c=sky(d);if(uC.y<${B}.-8.)c=vec3(.01,.012,.035);
 vec2 g=vec2(atan(d.x,d.z),d.y)*190.,i=floor(g);float s=h(i);if(s>.9972&&d.y>.16){vec2 q=abs(fract(g)-.5);float m=smoothstep(uStar.x,uStar.y,v.x)+smoothstep(uStar.z,uStar.w,-v.y);c+=vec3(.8,.85,1.)*step(max(q.x,q.y),.36)*min(1.,m)*(.55+.45*sin(uT*1.5+s*9e3));}
 o=vec4(uMir>0.?c:tone(c),1.);}`;
const modelVS=COMMON+`layout(location=0) in vec3 p;layout(location=1) in vec3 n;layout(location=2) in vec4 c;uniform mat4 uW;out vec3 vN;out vec4 vC;void main(){vN=normalize(mat3(uW)*n);vC=c;gl_Position=proj((uW*vec4(p,1.)).xyz);}`;
const modelFS=COMMON+TONE+`in vec3 vN;in vec4 vC;uniform vec3 uAmb,uKey;uniform float uHi;out vec4 o;void main(){vec3 n=normalize(vN);float k=max(0.,dot(n,normalize(vec3(-.55,.65,-.75))));float r=max(0.,dot(n,normalize(vec3(.9,.25,.2))));vec3 l=uAmb*(.72+.38*n.y)+uKey*k+uAmb*r*.7;o=vec4(tone(vC.rgb*l*mix(.45,1.,vC.a)*(1.+uHi)),1.);}`;
const ptVS=COMMON+`layout(location=0) in vec4 a;uniform int uKind;uniform float uH,uAm;uniform vec3 uTint;uniform vec4 uM[80];out vec4 vC;flat out int vK;
float h(float n){return fract(sin(n*91.17)*43758.5453);}
void main(){vK=uKind;vec3 p;float s;if(uKind==0){p=a.xyz+.5;vec3 c=uM[int(a.w)].rgb;float w=dot(p-uC,uF);p-=normalize(p-uC)*1.6;s=(int(a.w)==11?15.:int(a.w)==12?11.:7.)*(1.+.06*sin(uT*7.+a.x*3.+a.z));vC=vec4(c*(int(a.w)==11?.34:.2),1.)*smoothstep(2.,14.,w);}
 else{float i=float(gl_VertexID);vec3 b=vec3(46,34,46);vec3 v=uKind==1?vec3(.7+sin(uT*.5+i)*.2,-2.6-h(i+.3)*2.,-.4):vec3(sin(uT*.3+i)*.5,.5+h(i+.3)*.8,.1);vec3 q=vec3(h(i),h(i+7.7),h(i+3.1))*b+v*uT;vec3 cc=uC+uF*23.;p=cc+mod(q-cc,b)-b*.5;s=uKind==1?.08+h(i+9.)*.09:.07+h(i+9.)*.08;float w=dot(p-uC,uF);vC=vec4(uTint,1.)*smoothstep(5.,12.,w)*smoothstep(44.,30.,w)*(uKind==1?.95:.5+.5*sin(uT*1.3+i));if(uKind==2&&p.z>60.)vC*=0.;}
 vC*=uAm;gl_Position=proj(p);gl_PointSize=min(400.,s*uH/(2.*uP.y*max(.1,gl_Position.w)));}`;
const ptFS=COMMON+`in vec4 vC;flat in int vK;out vec4 o;void main(){float a=1.;if(vK==0){float r=length(gl_PointCoord-.5)*2.;a=max(0.,1.-r);a=a*a*a+.0;}o=vec4(vC.rgb*a,vK==1?vC.a*a:0.);}`;

const hx=h=>[16,8,0].map(s=>Math.pow((h>>s&255)/255,2.2));
const hash=(a,b,c)=>{const s=Math.sin(a*127.1+b*311.7+c*74.7)*43758.5453;return s-Math.floor(s)};
// --- voxel models
export class Vox{constructor(){this.m=new Map()}k(x,y,z){return(x+64)+(y+64)*256+(z+64)*65536}
 set(x,y,z,c){this.m.set(this.k(x,y,z),[x,y,z,c]);return this}
 box(x0,y0,z0,x1,y1,z1,c,j=0){for(let x=x0;x<=x1;x++)for(let y=y0;y<=y1;y++)for(let z=z0;z<=z1;z++){const q=hx(c),f=j&&hash(x,y,z)>.72?1-j:1;this.set(x,y,z,q.map(v=>v*f))}return this}
 has(x,y,z){return this.m.has(this.k(x,y,z))}
 mesh(){const D=[[-1,0,0],[1,0,0],[0,-1,0],[0,1,0],[0,0,-1],[0,0,1]],v=[],ix=[];let n=0;for(const[x,y,z,c]of this.m.values())for(const d of D){if(this.has(x+d[0],y+d[1],z+d[2]))continue;const a=d[0]?0:d[1]?1:2,u=a===0?2:0,w=a===1?2:1;
  for(const[s,t]of[[0,0],[1,0],[0,1],[1,1]]){const p=[x,y,z];p[a]+=d[a]>0?1:0;p[u]+=s;p[w]+=t;const o=[x+d[0],y+d[1],z+d[2]],A=[...o],C=[...o],E=[...o];A[u]+=s*2-1;C[w]+=t*2-1;E[u]+=s*2-1;E[w]+=t*2-1;const i=this.has(...A),j=this.has(...C),k=this.has(...E);v.push(...p,...d,...c,(i&&j?0:3-i-j-k)/3)}
  ix.push(n,n+1,n+2,n+2,n+1,n+3);n+=4}return{v:new Float32Array(v),i:new Uint16Array(ix)}}}
export const M4={id:()=>[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1],mul(a,b){const r=Array(16).fill(0);for(let c=0;c<4;c++)for(let i=0;i<4;i++)for(let k=0;k<4;k++)r[c*4+i]+=a[k*4+i]*b[c*4+k];return r},
 t:(x,y,z)=>[1,0,0,0,0,1,0,0,0,0,1,0,x,y,z,1],s:(x,y=x,z=x)=>[x,0,0,0,0,y,0,0,0,0,z,0,0,0,0,1],
 rx(a){const c=Math.cos(a),s=Math.sin(a);return[1,0,0,0,0,c,s,0,0,-s,c,0,0,0,0,1]},ry(a){const c=Math.cos(a),s=Math.sin(a);return[c,0,-s,0,0,1,0,0,s,0,c,0,0,0,0,1]},rz(a){const c=Math.cos(a),s=Math.sin(a);return[c,s,0,0,-s,c,0,0,0,0,1,0,0,0,0,1]},
 chain:(...m)=>m.reduce((a,b)=>M4.mul(a,b))};
export async function createEngine(canvas,{snow=900}={}){
 const gl=canvas.getContext('webgl2',{antialias:true,alpha:false,powerPreference:'high-performance'});if(!gl)return null;
 const prog=(v,f)=>{const p=gl.createProgram();for(const[t,s]of[[gl.VERTEX_SHADER,v],[gl.FRAGMENT_SHADER,f]]){const h=gl.createShader(t);gl.shaderSource(h,s);gl.compileShader(h);if(!gl.getShaderParameter(h,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(h));gl.attachShader(p,h)}gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p));const u={};for(let i=0,n=gl.getProgramParameter(p,gl.ACTIVE_UNIFORMS);i<n;i++){const a=gl.getActiveUniform(p,i).name.replace('[0]','');u[a]=gl.getUniformLocation(p,a)}return{p,u}};
 const W=prog(worldVS,worldFS),S=prog(fullVS,skyFS),O=prog(modelVS,modelFS),Q=prog(ptVS,ptFS);
 const res=await fetch('world.bin');if(!res.ok)throw Error('world.bin '+res.status);const data=await res.arrayBuffer();
 const vb=gl.createBuffer(),va=gl.createVertexArray();gl.bindVertexArray(va);gl.bindBuffer(gl.ARRAY_BUFFER,vb);gl.bufferData(gl.ARRAY_BUFFER,data,gl.STATIC_DRAW);for(let i=0;i<6;i++){gl.enableVertexAttribArray(i);gl.vertexAttribDivisor(i,1)}
 const point=f=>{const o=f*20;gl.vertexAttribIPointer(0,3,gl.UNSIGNED_SHORT,20,o);gl.vertexAttribIPointer(1,2,gl.UNSIGNED_BYTE,20,o+6);for(let i=0;i<4;i++)gl.vertexAttribPointer(2+i,3,gl.UNSIGNED_BYTE,true,20,o+8+i*3)};
 const m4=new Float32Array(320),mv=new Float32Array(80);for(let i=0;i<80;i++){for(let k=0;k<4;k++)m4[i*4+k]=MAT[i*5+k];mv[i]=MAT[i*5+4]}
 gl.useProgram(W.p);gl.uniform4fv(W.u.uM,m4);gl.uniform1fv(W.u.uVar,mv);gl.useProgram(Q.p);gl.uniform4fv(Q.u.uM,m4);
 const ga=gl.createVertexArray();gl.bindVertexArray(ga);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(GLOW),gl.STATIC_DRAW);gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,4,gl.FLOAT,false,0,0);const ea=gl.createVertexArray();
 const rt=gl.createTexture(),rb=gl.createFramebuffer(),rd=gl.createRenderbuffer();let rw=0,rh=0;
 const resize=(w,h)=>{canvas.width=w;canvas.height=h;rw=Math.max(2,w>>1);rh=Math.max(2,h>>1);gl.bindTexture(gl.TEXTURE_2D,rt);gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA8,rw,rh,0,gl.RGBA,gl.UNSIGNED_BYTE,null);for(const[k,v]of[[gl.TEXTURE_MIN_FILTER,gl.LINEAR],[gl.TEXTURE_MAG_FILTER,gl.LINEAR],[gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE],[gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE]])gl.texParameteri(gl.TEXTURE_2D,k,v);gl.bindRenderbuffer(gl.RENDERBUFFER,rd);gl.renderbufferStorage(gl.RENDERBUFFER,gl.DEPTH_COMPONENT16,rw,rh);gl.bindFramebuffer(gl.FRAMEBUFFER,rb);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,rt,0);gl.framebufferRenderbuffer(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.RENDERBUFFER,rd);gl.bindFramebuffer(gl.FRAMEBUFFER,null)};
 const model=vox=>{const m=vox.mesh(),a=gl.createVertexArray();gl.bindVertexArray(a);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,m.v,gl.STATIC_DRAW);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,m.i,gl.STATIC_DRAW);[[3,0],[3,12],[4,24]].forEach(([n,o],i)=>{gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,n,gl.FLOAT,false,40,o)});gl.bindVertexArray(null);return{a,n:m.i.length}};
 const range=(lo,hi)=>{let s=COUNT,e=COUNT;for(const[y,i]of BANDS){if(y<=hi&&s===COUNT)s=i;if(y+8<lo){e=i;break}}return[s,Math.max(0,e-s)]};
 const norm=a=>{const l=Math.hypot(...a);return a.map(v=>v/l)},cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]];let cam;
 function draw(c,time,models,fx){const asp=canvas.width/canvas.height,ty=Math.tan(c.fov*Math.PI/360);const f=norm(c.tgt.map((v,i)=>v-c.pos[i])),r=norm(cross([0,1,0],f)),u=cross(f,r);cam={c:c.pos,f,r,u,tx:ty*asp,ty,sx:c.sx,sy:c.sy};
  const set=(P,mir=false)=>{gl.useProgram(P.p);gl.uniform3fv(P.u.uC,c.pos);gl.uniform3fv(P.u.uR,r);gl.uniform3fv(P.u.uU,u);gl.uniform3fv(P.u.uF,f);gl.uniform4f(P.u.uP,ty*asp,ty,c.sx,c.sy);gl.uniform1f(P.u.uT,time);};
  const up=c.pos[1]>B+6,[s,n]=up?range(c.pos[1]-64,1e4):range(c.pos[1]-46,c.pos[1]+46);gl.disable(gl.BLEND);gl.enable(gl.DEPTH_TEST);gl.depthMask(true);
  const scene=mir=>{gl.clear(gl.DEPTH_BUFFER_BIT);set(S);gl.uniform1f(S.u.uMir,mir);gl.uniform4fv(S.u.uStar,c.star||[-2,-1,2,3]);gl.depthMask(false);gl.bindVertexArray(ea);gl.drawArrays(gl.TRIANGLES,0,3);gl.depthMask(true);set(W);gl.uniform1f(W.u.uMir,mir);gl.uniform2f(W.u.uRes,canvas.width,canvas.height);gl.uniform1i(W.u.uRef,0);gl.bindVertexArray(va);gl.bindBuffer(gl.ARRAY_BUFFER,vb);let[a,b]=mir?range(B+14,1e4):[s,n];point(a);gl.drawArraysInstanced(gl.TRIANGLE_STRIP,0,4,b)};
  gl.activeTexture(gl.TEXTURE0);
  if(c.pos[1]>B+18&&c.pos[2]<62){gl.bindTexture(gl.TEXTURE_2D,null);gl.bindFramebuffer(gl.FRAMEBUFFER,rb);gl.viewport(0,0,rw,rh);scene(B+17);gl.bindFramebuffer(gl.FRAMEBUFFER,null)}
  gl.bindTexture(gl.TEXTURE_2D,rt);gl.viewport(0,0,canvas.width,canvas.height);scene(0);
  set(O);for(const m of models){if(Math.abs(m.y-c.pos[1])>60)continue;gl.uniform3fv(O.u.uAmb,m.amb);gl.uniform3fv(O.u.uKey,m.key);gl.uniform1f(O.u.uHi,m.hi||0);gl.uniformMatrix4fv(O.u.uW,false,m.w);gl.bindVertexArray(m.m.a);gl.drawElements(gl.TRIANGLES,m.m.n,gl.UNSIGNED_SHORT,0)}
  gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE_MINUS_SRC_ALPHA);gl.depthMask(false);set(Q);gl.uniform1f(Q.u.uH,canvas.height);gl.uniform1i(Q.u.uKind,0);gl.uniform1f(Q.u.uAm,1);gl.bindVertexArray(ga);gl.drawArrays(gl.POINTS,0,GLOW.length/4);gl.bindVertexArray(ea);
  if(snow&&fx.snow>.01){gl.uniform1i(Q.u.uKind,1);gl.uniform1f(Q.u.uAm,fx.snow);gl.uniform3f(Q.u.uTint,.93,.95,1);gl.drawArrays(gl.POINTS,0,snow)}
  if(snow&&fx.dust>.01){gl.uniform1i(Q.u.uKind,2);gl.uniform1f(Q.u.uAm,fx.dust);gl.uniform3fv(Q.u.uTint,fx.tint);gl.drawArrays(gl.POINTS,0,260)}
  gl.depthMask(true);}
 const project=p=>{const d=p.map((v,i)=>v-cam.c[i]),q=a=>d[0]*a[0]+d[1]*a[1]+d[2]*a[2],w=q(cam.f);if(w<1)return null;return[(q(cam.r)/cam.tx/w+cam.sx)*.5+.5,.5-(q(cam.u)/cam.ty/w+cam.sy)*.5,1/(cam.ty*w*2)]};
 return{gl,draw,resize,model,project};}
