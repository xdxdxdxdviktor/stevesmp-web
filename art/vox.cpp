// Voxel path tracer for Steve SMP placeholder art. usage: vox scene W H spp out.raw
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <cstdint>
#include <algorithm>
using namespace std;
struct V{float x,y,z;V(float a=0,float b=0,float c=0):x(a),y(b),z(c){} V operator+(V o)const{return{x+o.x,y+o.y,z+o.z};}V operator-(V o)const{return{x-o.x,y-o.y,z-o.z};}V operator*(V o)const{return{x*o.x,y*o.y,z*o.z};}V operator*(float s)const{return{x*s,y*s,z*s};}};
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} static V norm(V a){return a*(1/sqrtf(dot(a,a)));} static V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static V hex(int h){auto f=[](int c){return powf(c/255.f,2.2f);};return V(f(h>>16&255),f(h>>8&255),f(h&255));}
static V mix(V a,V b,float t){return a*(1-t)+b*t;}
struct R{uint64_t s;float f(){s^=s<<13;s^=s>>7;s^=s<<17;return (s>>40)*(1.f/16777216.f);}};
static uint32_t hs(int a,int b,int c,int d=0){uint32_t h=a*374761393u+b*668265263u+c*2147483647u+d*1274126177u;h=(h^(h>>13))*1274126177u;h^=h>>16;h*=2246822519u;return h^(h>>13);}
static float hf(int a,int b,int c,int d=0){return (hs(a,b,c,d)&0xffff)/65535.f;}
int GX,GY,GZ; vector<uint8_t> g;
static uint8_t at(int x,int y,int z){return (x<0||y<0||z<0||x>=GX||y>=GY||z>=GZ)?0:g[(size_t)(y*GZ+z)*GX+x];}
static void st(int x,int y,int z,int m){if(x<0||y<0||z<0||x>=GX||y>=GY||z>=GZ)return;g[(size_t)(y*GZ+z)*GX+x]=m;}
static void box(int x0,int y0,int z0,int x1,int y1,int z1,int m){for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++)st(x,y,z,m);}
enum{SNOW=1,GRASS,DIRT,STONE,LOG,PLANK,LEAF,SLEAF,ROOF,GLASS,LAMP,GOLD,CYAN,PURP,RED,ICE,BRICK,PATH,DEEP,AMY,AMYB,FLOOR,CHESTW,CHESTD,PLAIN=64};
struct M{V c;float e;float var;float gl;}; M mat[256];
static bool flatmode=false;
static void mats(){for(auto&m:mat)m={V(.5,.5,.5),0,.1f,0};
 mat[SNOW]={hex(0xf2f6ff),0,.04,0};mat[GRASS]={hex(0x6f9a52),0,.2,0};mat[DIRT]={hex(0x7a5840),0,.25,0};mat[STONE]={hex(0x8088a0),0,.16,0};
 mat[LOG]={hex(0x4b3526),0,.25,0};mat[PLANK]={hex(0x8d6440),0,.14,0};mat[LEAF]={hex(0x2c5a48),0,.4,0};mat[SLEAF]={hex(0xe3ecfb),0,.08,0};
 mat[ROOF]={hex(0x3c4a78),0,.2,0};mat[GLASS]={hex(0xffb04a),5.5,.15,0};mat[LAMP]={hex(0xffa640),16,.15,0};mat[GOLD]={hex(0xffd35a),14,.1,0};
 mat[CYAN]={hex(0x35c8ff),9,.1,0};mat[PURP]={hex(0xa44dff),9,.1,0};mat[RED]={hex(0xff4a5a),7,.1,0};mat[ICE]={hex(0x9cc4f2),0,.05,.55};
 mat[BRICK]={hex(0x6d7590),0,.16,0};mat[PATH]={hex(0xa99a8c),0,.15,0};mat[DEEP]={hex(0x3b3c4c),0,.25,0};mat[AMY]={hex(0x8a5fd6),0,.3,.12};mat[AMYB]={hex(0xb985ff),2.2,.3,.1};mat[FLOOR]={hex(0x2b2c39),0,.2,0};
 mat[CHESTW]={hex(0xa8702f),0,.15,0};mat[CHESTD]={hex(0x3a2818),0,.1,0};}
static V albedo(int m,int x,int y,int z,float u,float v,int face){const M&k=mat[m];V c=k.c;if(flatmode||m>=PLAIN)return c;
 int a=min(15,max(0,(int)(u*16))),b=min(15,max(0,(int)(v*16)));
 float n=floorf(hf(x*16+a,y*16+b,z*16+face,m)*4)/3.f; float t=1+(n-.5f)*2*k.var;
 if(m==GRASS&&face==1)return hex(0xf2f6ff); if(m==GRASS){int edge=11-(int)(hf(x*16+a,z,y,face)*3); if(b>=edge)c=hex(0xf2f6ff);else c=mat[DIRT].c;}
 if(m==PLANK||m==CHESTW){if(b%4==0)t*=.68;} if(m==LOG&&face!=1){if((a+(int)(hf(x,y,z)*3))%4==0)t*=.7;}
 if(m==BRICK){int row=b/4;if(b%4==0||(a+(row&1)*4)%8==0)t*=.66;} if(m==ROOF){if(b%5==0)t*=.7;}
 if(m==LEAF&&hf(x*16+a,y*16+b,z*16+face,9)>.84)t*=.45; if(m==STONE&&hf((x*16+a)/3,(y*16+b)/2,z*16+face,5)>.8)t*=.8;
 if(m==GLASS||m==LAMP){if(a==0||a==15||b==0||b==15||((m==GLASS)&&(a==7||b==7)))t*=.25;}
 return c*t;}
struct H{float t;int x,y,z,m,face;V n;float u,v;};
static bool trace(V o,V d,H&h,float tmax){
 float t0=0,t1=tmax;float O[3]={o.x,o.y,o.z},D[3]={d.x,d.y,d.z};int G[3]={GX,GY,GZ};int ax=-1;
 for(int i=0;i<3;i++){float inv=1/(fabsf(D[i])<1e-9f?1e-9f:D[i]);float a=(0-O[i])*inv,b=(G[i]-O[i])*inv;if(a>b)swap(a,b);if(a>t0){t0=a;ax=i;}t1=min(t1,b);}
 if(t0>=t1)return false; int p[3],s[3];float tm[3],td[3];
 for(int i=0;i<3;i++){float q=O[i]+D[i]*(t0+1e-4f);p[i]=min(G[i]-1,max(0,(int)floorf(q)));s[i]=D[i]>0?1:-1;float inv=fabsf(D[i])<1e-9f?1e9f:1/fabsf(D[i]);td[i]=inv;tm[i]=fabsf(D[i])<1e-9f?1e30f:((p[i]+(s[i]>0))-O[i])/D[i];}
 float t=t0; while(t<t1){int m=g[(size_t)(p[1]*GZ+p[2])*GX+p[0]];
  if(m&&ax>=0){h.t=t;h.x=p[0];h.y=p[1];h.z=p[2];h.m=m;V q=o+d*t;float fx=q.x-p[0],fy=q.y-p[1],fz=q.z-p[2];
   h.n=V(ax==0?-s[0]:0,ax==1?-s[1]:0,ax==2?-s[2]:0);h.face=ax==0?0:ax==1?(s[1]<0?1:3):2;h.u=ax==0?fz:fx;h.v=ax==1?fz:fy;return true;}
  ax=tm[0]<tm[1]?(tm[0]<tm[2]?0:2):(tm[1]<tm[2]?1:2);t=tm[ax];tm[ax]+=td[ax];p[ax]+=s[ax];if(p[ax]<0||p[ax]>=G[ax])return false;}
 return false;}
struct L{int x,y,z,m;};vector<L> lights; V sunD,sunC; V skT,skM,skH; float skyK=1; bool alpha=false; float fogD=0; V fogC;
static V sky(V d,bool prim){if(d.y<0&&!prim)return skH*skyK*.5f;float y=max(0.f,d.y);V c=y<.22f?mix(skH,skM,powf(y/.22f,.8f)):mix(skM,skT,min(1.f,(y-.22f)/.45f));
 if(prim&&fogD>0){ // stars, square pixels
  float a=atan2f(d.x,d.z)*210,b=d.y*210;int ia=(int)floorf(a),ib=(int)floorf(b);if(d.y>.18&&hf(ia,ib,7)>.9972f)c=c+V(.8,.85,1)*min(1.f,(d.y-.18f)*3);}
 return c*(prim?1:skyK);}
static V cosd(V n,R&r){float a=6.2831853f*r.f(),b=r.f(),q=sqrtf(b);V u=fabsf(n.x)>.5f?V(0,1,0):V(1,0,0);V t=norm(cross(u,n)),bt=cross(n,t);return norm(t*(q*cosf(a))+bt*(q*sinf(a))+n*sqrtf(max(0.f,1-b)));}
static V radiance(V o,V d,R&r,float&al){V L(0,0,0),T(1,1,1);al=1;bool spec=true;
 for(int b=0;b<4;b++){H h;if(!trace(o,d,h,1e5f)){if(b==0&&alpha){al=0;return V();}L=L+T*sky(d,spec);break;}
  V a=albedo(h.m,h.x,h.y,h.z,h.u,h.v,h.face);const M&k=mat[h.m];
  if(b==0&&fogD>0){float f=1-expf(-powf(h.t/fogD,2.2f));V fc=mix(skH,skM,.35f);L=L+T*fc*f;T=T*(1-f);}
  if(k.e>0){ if(spec)L=L+T*a*(b==0?min(k.e,2.6f):k.e*.5f); break;}
  V p=o+d*h.t+h.n*1e-3f;
  if(k.gl>0&&h.n.y>.5f&&r.f()<k.gl*(0.35f+.65f*powf(1-fabsf(dot(d,h.n)),2.f))){V rd=d-h.n*(2*dot(d,h.n));d=norm(rd+V(r.f()-.5f,0,r.f()-.5f)*.03f);o=p;T=T*V(.9,.95,1);spec=true;continue;}
  T=T*a; V sd=norm(sunD+V(r.f()-.5f,r.f()-.5f,r.f()-.5f)*.05f);float nd=dot(h.n,sd);H q;
  if(nd>0&&!trace(p,sd,q,1e5f))L=L+T*sunC*nd;
  if(!lights.empty()){int tries=2;for(int i=0;i<tries;i++){auto&l=lights[min((size_t)(r.f()*lights.size()),lights.size()-1)];V lp(l.x+r.f(),l.y+r.f(),l.z+r.f());V w=lp-p;float d2=dot(w,w);float ds=sqrtf(d2);w=w*(1/ds);float c=dot(w,h.n);if(c<=0||ds>70)continue;
    bool hit=trace(p,w,q,ds+1.5f);if(hit&&!(q.x==l.x&&q.y==l.y&&q.z==l.z))continue;L=L+T*mat[l.m].c*(mat[l.m].e*c/(d2+.6f)*.32f*lights.size()/tries);}}
  if(b>1){float pr=min(.95f,max(T.x,max(T.y,T.z))+.1f);if(r.f()>pr)break;T=T*(1/pr);}
  o=p;d=cosd(h.n,r);spec=false;}
 return L;}
static float ns(float x,float z){int a=floorf(x),b=floorf(z);float u=x-a,v=z-b;u=u*u*(3-2*u);v=v*v*(3-2*v);return (hf(a,b,1)*(1-u)+hf(a+1,b,1)*u)*(1-v)+(hf(a,b+1,1)*(1-u)+hf(a+1,b+1,1)*u)*v;}
static void alloc(int x,int y,int z){GX=x;GY=y;GZ=z;g.assign((size_t)x*y*z,0);}
static int top(int x,int z){for(int y=GY-1;y>=0;y--)if(at(x,y,z))return y;return 0;}
static void spruce(int x,int y,int z,int h){for(int i=0;i<h;i++)st(x,y+i,z,LOG);int R=h/4+1;for(int i=2;i<=h+1;i++){float f=(h+1-i)/(float)(h-1);int r=(int)roundf(f*R*(i%2?1.f:.62f));for(int a=-r;a<=r;a++)for(int b=-r;b<=r;b++)if(abs(a)+abs(b)<=r*1.45f&&!(a==0&&b==0&&i<h))st(x+a,y+i,z+b,LEAF);}
 for(int a=-R-1;a<=R+1;a++)for(int b=-R-1;b<=R+1;b++)for(int i=h+2;i>1;i--)if(at(x+a,y+i,z+b)==LEAF){if(!at(x+a,y+i+1,z+b))if(hf(x+a,i,z+b)>.25f)st(x+a,y+i,z+b,SLEAF);break;}}
static void house(int x,int y,int z,int w,int d,int h,int rf){box(x,y-4,z,x+w,y,z+d,BRICK);box(x,y+1,z,x+w,y+h,z+d,PLANK);for(int c=0;c<4;c++){int cx=c&1?x+w:x,cz=c&2?z+d:z;box(cx,y,cz,cx,y+h,cz,LOG);}
 for(int a=2;a<w-1;a+=3){box(x+a,y+2,z,x+a+(w>9),y+3,z,GLASS);if(h>6)box(x+a,y+6,z,x+a,y+7,z,GLASS);} for(int a=2;a<d-1;a+=3){box(x,y+2,z+a,x,y+3,z+a,GLASS);box(x+w,y+2,z+a,x+w,y+3,z+a,GLASS);}
 for(int i=0;i<=w/2+1;i++){int yy=y+h+1+i;int a=x-1+i,b=x+w+1-i;if(a>b)break;box(a,yy,z-1,b,yy,z+d+1,PLANK);box(a,yy,z-1,a,yy,z+d+1,rf);box(b,yy,z-1,b,yy,z+d+1,rf);for(int q=z-1;q<=z+d+1;q++){if(hf(a,q,3)>.12f)st(a,yy+1,q,SNOW);if(hf(b,q,3)>.12f)st(b,yy+1,q,SNOW);}}
 st(x+w/2,y+h+3,z,GLASS);st(x+w/2,y+h+3,z-1,0); box(x+w-2,y+h,z+d-2,x+w-2,y+h+w/2+4,z+d-2,BRICK);}
static void post(int x,int z){int y=top(x,z);st(x,y+1,z,LOG);st(x,y+2,z,LOG);st(x,y+3,z,LAMP);st(x,y+4,z,SNOW);}
static void hero(){alloc(300,110,300);for(int x=0;x<GX;x++)for(int z=0;z<GZ;z++){float d=hypotf((x-150)*.8f,z-95);float hill=max(0.f,(d-52)/75);hill=min(1.f,hill);float h=17+ns(x*.07f,z*.07f)*2.2f+hill*hill*(ns(x*.026f+9,z*.026f)*58+ns(x*.09f,z*.09f)*7); if(z<70)h=min(h,17+ns(x*.1f,z*.1f)*3+max(0.f,(fabsf(x-150.f)-50)*.15f));
   // lake
   float lk=hypotf((x-138)/30.f,(z-60)/13.f)+ns(x*.15f,z*.15f)*.25f;int H=(int)h;if(lk<1){H=16;for(int y=0;y<H;y++)st(x,y,z,STONE);st(x,16,z,ICE);continue;}
   for(int y=0;y<=H;y++)st(x,y,z,y==H?GRASS:y>H-3?DIRT:STONE); if(H>52&&ns(x*.2f,z*.2f)>.75f)st(x,H,z,STONE);}
 // plaza
 for(int x=118;x<205;x++)for(int z=78;z<122;z++)if(hypotf((x-166)/36.f,(z-99)/20.f)<1){for(int y=17;y<30;y++)st(x,y,z,0);st(x,17,z,hypotf((x-166)/15.f,(z-97)/9.f)<1?PATH:SNOW);}
 house(184,17,100,11,9,7,ROOF);house(199,18,88,8,9,5,ROOF);house(133,17,104,9,9,5,ROOF);house(146,18,118,13,8,8,ROOF);house(172,18,120,8,8,8,ROOF);house(213,19,104,9,9,6,ROOF);house(112,18,96,8,8,4,ROOF);
 // clock tower
 box(196,17,122,204,50,130,BRICK);for(int i=0;i<4;i++){box(196,20+i*8,121,204,20+i*8,131,STONE);box(199,23+i*8,122,201,25+i*8,122,GLASS);}for(int i=0;i<7;i++)box(195+i,51+i*2,121+i,205-i,52+i*2,131-i,i%1?SNOW:ROOF);for(int i=0;i<6;i++){for(int a=195+i;a<=205-i;a++)if(hf(a,i,2)>.3f)st(a,53+i*2,121+i,SNOW);}st(200,65,126,GOLD);
 // big tree
 {int X=164,Z=97,Y=18;int h=34;box(X-1,Y,Z-1,X+1,Y+5,Z+1,LOG);for(int i=3;i<h;i++){float f=1-(i-3)/(float)(h-3);float r=f*11.5f*(0.72f+.28f*((h-i)%5)/4.f)+.6f;for(int a=-13;a<=13;a++)for(int b=-13;b<=13;b++){float dd=hypotf(a,b);if(dd<=r){bool ed=dd>r-1.1f;int m=LEAF;if(ed){float q=hf(a,i,b,4);float sp=fmodf(atan2f(b,a)/6.2832f*3+i*.11f+9,1.f);if(sp<.07f&&i%1==0)m=GOLD;else if(q>.972f)m=CYAN;else if(q>.945f)m=PURP;else if(q>.93f)m=RED;else if(q>.80f)m=SLEAF;}st(X+a,Y+i,Z+b,m);}}}
  box(X,Y+h,Z,X,Y+h+4,Z,GOLD);box(X-2,Y+h+2,Z,X+2,Y+h+2,Z,GOLD);box(X-1,Y+h+1,Z,X+1,Y+h+3,Z,GOLD);}
 // gifts
 int gc[4]={CYAN+0,PURP,RED,GOLD};(void)gc;mat[70]={hex(0x2a8be8),0,0,0};mat[71]={hex(0x7c3be0),0,0,0};mat[72]={hex(0xd8364a),0,0,0};mat[73]={hex(0xf0c34a),0,0,0};
 int gp[8][3]={{150,84,70},{153,82,72},{174,83,71},{178,86,70},{157,81,71},{170,80,72},{147,88,72},{182,90,71}};for(auto&q:gp){int y=top(q[0],q[1])+1;box(q[0],y,q[1],q[0]+1,y+1,q[1]+1,q[2]);st(q[0],y+2,q[1],73);}
 int ps[][2]={{148,76},{160,74},{176,75},{190,82},{126,80},{118,72},{196,74},{208,82},{138,90},{108,66},{182,66},{172,52},{100,84}};for(auto&p:ps)post(p[0],p[1]);
 for(int i=0;i<2600;i++){int x=hs(i,1,1)%GX,z=hs(i,2,2)%GZ;if(hypotf((x-166)/58.f,(z-100)/34.f)<1)continue;if(hypotf((x-138)/35.f,(z-60)/17.f)<1)continue;if(z<50&&abs(x-150)<52)continue;if(ns(x*.05f+3,z*.05f)<.42f)continue;int y=top(x,z);if(at(x,y,z)!=GRASS||y>62)continue;spruce(x,y+1,z,7+hs(i,3,3)%8);}
 skT=hex(0x1c2c86);skM=hex(0x4a64cc);skH=hex(0xffb9a0);skyK=.62;sunD=norm(V(-.85,.30,.25));sunC=V(1.5,.72,.50)*1.15f;fogD=400;}
static void geode(){alloc(90,60,90);for(int x=0;x<90;x++)for(int y=0;y<60;y++)for(int z=0;z<90;z++){float d=sqrtf(powf((x-45)/34.f,2)+powf((y-24)/21.f,2)+powf((z-48)/34.f,2))+ (ns(x*.16f+y*.13f,z*.16f-y*.1f)-.5f)*.18f;if(z<26&&d>1&&hypotf(x-45,(y-24)*1.2f)<30)continue;if(d<1)continue;st(x,y,z,d<1.07f?AMY:d<1.14f?SNOW:DEEP);if(d>=1.07f&&d<1.14f)st(x,y,z,STONE);}
 for(int i=0;i<900;i++){int x=10+hs(i,1,5)%70,z=14+hs(i,2,5)%68;bool up=hs(i,3,5)&1;int y=24;while(y>1&&y<58&&!at(x,y,z))y+=up?1:-1;if(at(x,y,z)!=AMY)continue;if(hypotf(x-45,z-40)<11&&!up)continue;int l=1+hs(i,4,5)%(up?6:7);for(int k=1;k<=l;k++){st(x,y+(up?-k:k),z,k==l||hf(i,k,2)>.7f?AMYB:AMY);if(l>4&&k<l-2){st(x+1,y+(up?-k:k),z,AMY);st(x,y+(up?-k:k),z+1,AMY);}}}
 for(int x=32;x<59;x++)for(int z=28;z<54;z++)if(hypotf(x-45,z-40)<11){for(int y=5;y<12;y++)st(x,y,z,0);box(x,0,z,x,6,z,DEEP);st(x,7,z,hypotf(x-45,z-40)<8?AMY:BRICK);}
 // chest
 box(39,8,37,51,13,45,CHESTW);box(39,14,37,51,16,45,CHESTW);for(int y:{8,13,16}){box(39,y,37,51,y,37,CHESTD);}for(int x:{39,51})box(x,8,37,x,16,37,CHESTD);box(44,12,36,46,14,36,GOLD);
 post(30,32);post(60,33);skT=skM=skH=hex(0x3a2a78);skyK=.9;sunD=norm(V(.1,.4,-1));sunC=V(.55,.5,.85)*1.f;fogD=0;}
// characters: 1 voxel = 1 skin pixel
static void charac(int id){alloc(44,40,30);flatmode=true;int X=14,Z=12;int sk[]={0xe0a97f,0xc98d63,0xf0c4a0,0xb87a55},ha[]={0x33231a,0xe8e2d4,0x1d1f2c,0x7a4a24},sh[]={0x1fb6e8,0x7a46e0,0xe8eefc,0xe0a52a},pa[]={0x2c3f8f,0x2a2440,0x1e5f8c,0x4a3a66},ac[]={0xffe27a,0x35c8ff,0xd8364a,0xffffff};
 auto P=[&](int i,int c,float e=0){mat[i]={hex(c),e,0,0};};P(80,sk[id]);P(81,ha[id]);P(82,sh[id]);P(83,pa[id]);P(84,ac[id]);P(85,0xffffff);P(86,0x2a2f55);P(87,0x23263a);int d=0;
 auto dk=[&](int i,int src,float f){mat[i]=mat[src];mat[i].c=mat[src].c*f;};dk(90,80,.86);dk(91,81,.75);dk(92,82,.8);dk(93,83,.8);(void)d;
 auto B=[&](int x0,int y0,int z0,int x1,int y1,int z1,int m){for(int x=x0;x<=x1;x++)for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)st(x,y,z,hf(x+id*50,y,z)>.72f&&m>=80&&m<=83?m+10:m);};
 B(X+4,0,Z+2,X+7,11,Z+5,83);B(X+8,0,Z+2,X+11,11,Z+5,83);for(int y=0;y<11;y++)st(X+7,y,Z+2,93);B(X+4,0,Z+2,X+11,2,Z+5,87);
 B(X+4,12,Z+2,X+11,23,Z+5,82);box(X+4,12,Z+2,X+11,12,Z+5,87);box(X+7,12,Z+1,X+8,12,Z+1,84);
 if(id==0)box(X+7,13,Z+2,X+8,23,Z+2,84);if(id==1){for(int i=0;i<8;i++)st(X+4+i,15+i,Z+2,84);}if(id==2)box(X+4,17,Z+2,X+11,18,Z+5,84);if(id==3){box(X+6,16,Z+2,X+9,19,Z+2,84);}
 int lift=id==1?1:0; B(X,12,Z+2,X+3,23,Z+5,82);B(X,12,Z+2,X+3,15,Z+5,80); if(lift){B(X+12,20,Z+2,X+15,31,Z+5,82);B(X+12,28,Z+2,X+15,31,Z+5,80);}else{B(X+12,12,Z+2,X+15,23,Z+5,82);B(X+12,12,Z+2,X+15,15,Z+5,80);}
 B(X+4,24,Z,X+11,31,Z+7,80);B(X+4,29,Z,X+11,31,Z+7,81);B(X+4,25,Z+3,X+11,31,Z+7,81);box(X+5,27,Z,X+5,27,Z,85);box(X+6,27,Z,X+6,27,Z,86);box(X+9,27,Z,X+9,27,Z,86);box(X+10,27,Z,X+10,27,Z,85);box(X+7,25,Z,X+8,25,Z,90);
 if(id==2){box(X+3,30,Z-1,X+12,31,Z+8,72);P(72,0xd8364a);box(X+4,32,Z,X+11,34,Z+7,72);box(X+5,35,Z+1,X+10,36,Z+6,72);box(X+3,30,Z-1,X+12,31,Z+8,85);box(X+7,37,Z+3,X+9,39,Z+5,85);}
 if(id==0){P(73,0xf2c14a);box(X+3,31,Z-1,X+12,32,Z+8,73);box(X+4,32,Z,X+11,32,Z+7,73);for(int a=X+3;a<=X+12;a+=3){st(a,33,Z-1,73);st(a,34,Z-1,73);st(a,33,Z+8,73);}}
 if(id==3){box(X+3,28,Z-1,X+12,29,Z+8,84);}
 if(id==1){P(74,0x9b5cff);P(75,0x6a35c8);P(76,0xd9c2ff);for(int i=0;i<8;i++){st(X+13,32+i,Z-0+3,i<2?87:74);st(X+14,32+i,Z+3,i<2?87:76);}box(X+11,33,Z+3,X+16,33,Z+3,75);}
 skT=hex(0xcfdcff);skM=hex(0xbfcdfa);skH=hex(0x8e9be0);skyK=.75;sunD=norm(V(-.6,.8,-.75));sunC=V(1.35,1.22,1.08)*1.2f;alpha=true;}
static void item(const char**rows,int n,int d,int scaleCols){(void)scaleCols;int w=strlen(rows[0]);alloc(w,n,d);for(int r=0;r<n;r++)for(int c=0;c<w;c++){char k=rows[r][c];if(k=='.')continue;for(int z=0;z<d;z++)st(c,n-1-r,z,100+k-'a');}}
static void items(int id){flatmode=true;auto P=[&](char k,int c,float e=0){mat[100+k-'a']={hex(c),e,0,0};};
 static const char*key[]={"................",".....aaaaa......","....abbbbba.....","....ab...ba.....","....ab...ba.....","....abbbbba.....",".....aabaa......","......aba.......","......aba.......","......aba.......","......abaaa.....","......abbba.....","......abaa......","......abbba.....","......aaaaa.....","................"};
 static const char*shard[]={"................","..........aa....",".........acba...","........accba...",".......accbba...","......accbba....",".....acccbba....",".....accbbda....","....acccbda.....","....accbbda.....","...acccbda......","...accbbda......","...acbbda.......","...abdda........","....aaa.........","................"};
 static const char*crown[]={"................","................",".......a........","..a...aba...a...",".aba..aba..aba..","..a..abcba..a...","..aa.abcba.aa...","..abaabcbaaba...","..abbabcbabba...","..abbbbbbbbba...","..abdbbebbdba...","..abbbbbbbbba...","..acccccccccа..","..aaaaaaaaaaa...","................","................"};
 static string cr[16];static const char*cp[16];for(int i=0;i<16;i++){cr[i]=crown[i];if(i==12)cr[i]="..accccccccca...";cr[i].resize(16,'.');cp[i]=cr[i].c_str();}
 if(id==0){P('a',0xb07a1c);P('b',0xffd45e);item(key,16,2,0);}if(id==1){P('a',0x5a2bb5);P('b',0x9a5cff);P('c',0xdcc4ff);P('d',0x7a40dd);item(shard,16,2,0);}if(id==2){P('a',0xa86f14);P('b',0xffcb45);P('c',0xfff0a8);P('d',0x35c8ff);P('e',0xe0415a);item(cp,16,2,0);}
 skT=hex(0xffffff);skM=hex(0xe6eaff);skH=hex(0xa8a6f0);skyK=.85;sunD=norm(V(-.5,.8,-.9));sunC=V(1.2,1.15,1.1)*1.1f;alpha=true;}
static void gnome(){alloc(44,40,30);flatmode=true;int X=14,Z=12;auto P=[&](int i,int c){mat[i]={hex(c),0,0,0};};P(80,0xd8364a);P(90,0xb52a3e);P(81,0xf0c4a0);P(82,0xffffff);P(92,0xdfe6f5);P(83,0x2c3f8f);P(84,0xf2c14a);P(86,0x2a2f55);P(87,0x23263a);P(88,0xe89a86);P(89,0x35c8ff);
 auto B=[&](int x0,int y0,int z0,int x1,int y1,int z1,int m){for(int x=x0;x<=x1;x++)for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)st(x,y,z,(m==80||m==82)&&hf(x,y,z)>.72f?m+10:m);};
 B(X+4,0,Z+1,X+7,3,Z+6,87);B(X+9,0,Z+1,X+12,3,Z+6,87);B(X+4,4,Z+1,X+12,12,Z+6,80);B(X+4,5,Z+1,X+12,6,Z+6,87);B(X+7,5,Z,X+9,6,Z,84);B(X+1,6,Z+2,X+3,12,Z+5,80);B(X+13,6,Z+2,X+15,12,Z+5,80);B(X+1,5,Z+2,X+3,6,Z+5,82);B(X+13,5,Z+2,X+15,6,Z+5,82);
 B(X+4,13,Z,X+12,20,Z+7,81);B(X+4,9,Z-1,X+12,15,Z-1,82);B(X+5,7,Z-1,X+11,8,Z-1,82);B(X+7,16,Z-2,X+9,17,Z-1,88);B(X+6,18,Z-0,X+6,18,Z,86);B(X+10,18,Z,X+10,18,Z,86);B(X+3,20,Z-1,X+13,21,Z+8,82);
 for(int i=0;i<12;i++){int q=i/2;if(q>4)q=4;B(X+4+q+(i>8),22+i,Z+q*8/10,X+12-q+(i>8),22+i,Z+7-q*8/10,80);}B(X+9,34,Z+2,X+11,36,Z+4,82);
 P(73,0x35c8ff);P(74,0xffffff);box(X+13,2,Z-2,X+19,8,Z+3,73);box(X+16,2,Z-2,X+16,8,Z+3,74);box(X+13,8,Z,X+19,8,Z+1,74);box(X+15,9,Z,X+17,9,Z+1,74);
 skT=hex(0xcfdcff);skM=hex(0xbfcdfa);skH=hex(0x8e9be0);skyK=.75;sunD=norm(V(-.6,.8,-.75));sunC=V(1.35,1.22,1.08)*1.2f;alpha=true;}
int main(int c,char**v){string s=v[1];int W=atoi(v[2]),Ht=atoi(v[3]),spp=atoi(v[4]);mats();V cam,tgt;float fov=40;float sx=0,sy=0;
 if(s=="hero"){hero();cam=V(143,32,2);tgt=V(143,45,100);fov=43;}
 else if(s=="herom"){hero();cam=V(160,32,-4);tgt=V(165,62,100);fov=62;}
 else if(s=="geode"){geode();cam=V(45,26,2);tgt=V(45,19,45);fov=52;}
 else if(s[0]=='c'){if(s[1]=='4')gnome();else charac(s[1]-'0');cam=V(22-34,30,-78);tgt=V(22,19,16);fov=27;}
 else {items(s[1]-'0');cam=V(-6,15,-30);tgt=V(7.5,7.8,1);fov=34;}
 for(int y=0;y<GY;y++)for(int z=0;z<GZ;z++)for(int x=0;x<GX;x++){int m=at(x,y,z);if(m&&mat[m].e>0){bool ex=!at(x+1,y,z)||!at(x-1,y,z)||!at(x,y+1,z)||!at(x,y-1,z)||!at(x,y,z+1)||!at(x,y,z-1);if(ex)lights.push_back({x,y,z,m});}}
 fprintf(stderr,"%s lights %zu\n",s.c_str(),lights.size());
 V f=norm(tgt-cam),r=norm(cross(V(0,1,0),f)),u=cross(f,r);float k=tanf(fov*.5f*3.14159f/180);float asp=W/(float)Ht;
 vector<float>out(W*Ht*4);atomic<int>row{0};vector<thread>th;for(int t=0;t<(int)thread::hardware_concurrency();t++)th.emplace_back([&]{for(int y;(y=row++)<Ht;)for(int x=0;x<W;x++){R q{(uint64_t)hs(x,y,17)*2654435761ull+88172645463325252ull};for(int i=0;i<6;i++)q.f();V C;float A=0;for(int i=0;i<spp;i++){float px=((x+q.f())/W*2-1)*k*asp+sx,py=(1-(y+q.f())/Ht*2)*k+sy;float al;V l=radiance(cam,norm(f+r*px+u*py),q,al);float m=max(l.x,max(l.y,l.z));if(m>3.2f)l=l*(3.2f/m);C=C+l;A+=al;}float*o=&out[(y*W+x)*4];o[0]=C.x/spp;o[1]=C.y/spp;o[2]=C.z/spp;o[3]=A/spp;}});
 for(auto&t:th)t.join();FILE*fp=fopen(v[5],"wb");fwrite(out.data(),4,out.size(),fp);fclose(fp);}
