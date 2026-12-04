// Builds the whole Steve SMP world and bakes path-traced light into every visible block face.
#define main vox_main
#include "vox.cpp"
#undef main
#include <unordered_map>
enum{ODIA=30,OGOLD,ORED,LAVA,BEDR,CARP,BANC,PORT,OBSI,RAIL,TRIM};
const int B=180,ZC=44,YN=B-26,YT=B-74,YG=B-122,YL=B-163;
static void carve(int x0,int y0,int z0,int x1,int y1,int z1,float rough){for(int x=x0-3;x<=x1+3;x++)for(int y=y0;y<=y1+3;y++)for(int z=z0;z<=z1+3;z++){float n=(ns(x*.23f+y*.1f,z*.2f+y*.23f)-.5f)*2*rough;float ex=max(x0-x,x-x1),ez=z-z1,cy=y-y1+powf(fabsf(x-(x0+x1)/2.f)/((x1-x0)/2.f),4)*3;if(max(ex,max(ez,cy))<=n)st(x,y,z,0);}}
static void hang(int x,int yTop,int z,int len){int y=yTop;while(y<GY&&!at(x,y,z))y++;for(int i=y-1;i>yTop-len;i--)st(x,i,z,LOG);st(x,yTop-len,z,LAMP);}
struct F{int x,y,z;uint8_t d,m;V c[4];};
static const int DN[6][3]={{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
static V fp(const F&f,float u,float v){float e=f.d&1?1.002f:-.002f;if(f.d<2)return V(f.x+e,f.y+v,f.z+u);if(f.d<4)return V(f.x+u,f.y+e,f.z+v);return V(f.x+u,f.y+v,f.z+e);}
const int CS=12;int CX,CY,CZ;vector<vector<int>>cell;
static V missL(V p,V d){if(p.y>B+12)return sky(d,false);if(d.z>0)return V();float k=.46f*max(.4f,1-(B-p.y)/330.f);return V(.22,.27,.5)*k;}
static V irr(V p,V n,R&r){V L,T(1,1,1);for(int b=0;b<4;b++){H q;V sd=norm(sunD+V(r.f()-.5f,r.f()-.5f,r.f()-.5f)*.05f);float nd=dot(n,sd);if(p.y>B+5&&nd>0&&!trace(p,sd,q,1e5f))L=L+T*sunC*nd;
  auto&ls=cell[(min(CY-1,max(0,(int)p.y/CS))*CZ+min(CZ-1,max(0,(int)p.z/CS)))*CX+min(CX-1,max(0,(int)p.x/CS))];
  if(!ls.empty()){auto&l=lights[ls[min((size_t)(r.f()*ls.size()),ls.size()-1)]];V lp(l.x+r.f(),l.y+r.f(),l.z+r.f());V w=lp-p;float d2=dot(w,w),ds=sqrtf(d2);w=w*(1/ds);float c=dot(w,n);if(c>0&&ds<46){bool hit=trace(p,w,q,ds+1.5f);if(!hit||(q.x==l.x&&q.y==l.y&&q.z==l.z)||mat[q.m].e>0){V a=mat[l.m].c*(mat[l.m].e*c/(d2+.6f)*.32f*ls.size()*(p.y<B-4?2.7f:1.f));float m=max(a.x,max(a.y,a.z));if(m>14)a=a*(14/m);L=L+T*a;}}}
  V d=cosd(n,r);H h;if(!trace(p,d,h,1e5f)){L=L+T*missL(p,d);break;}if(mat[h.m].e>0)break;T=T*albedo(h.m,h.x,h.y,h.z,h.u,h.v,h.face);p=p+d*h.t+h.n*1e-3f;n=h.n;if(b>1){if(r.f()>.6f)break;T=T*(1/.6f);}}
 return L;}
int main(int ac,char**av){int spp=atoi(av[1]);mats();hero();
 auto P=[&](int i,int c,float e,float v){mat[i]={hex(c),e,v,0};};
 P(ODIA,0x59618a,0,.16);P(OGOLD,0x59618a,0,.16);P(ORED,0x59618a,0,.16);P(LAVA,0xff7a1e,5,.2);P(BEDR,0x34343f,0,.45);P(CARP,0x6a35c8,0,.12);P(BANC,0x1f9be0,0,.1);P(PORT,0x9a4dff,7,.3);P(OBSI,0x221c3a,0,.35);P(RAIL,0x9aa3bd,0,.1);P(TRIM,0xe0aa3c,0,.1);
 vector<uint8_t>o=g;int ox=GX,oy=GY,oz=GZ;alloc(ox,B+oy,oz);for(int y=0;y<oy;y++)for(int z=ZC;z<oz;z++)for(int x=0;x<ox;x++)g[(size_t)((y+B)*GZ+z)*GX+x]=o[(size_t)(y*oz+z)*ox+x];
 for(int y=0;y<B;y++)for(int z=ZC;z<104;z++)for(int x=0;x<GX;x++){float n=ns(x*.08f,y*.1f+z*.05f)*16;int m=y>B-52+n?STONE:y>6+n*.4f?DEEP:BEDR;float q=ns(x*.31f+40,y*.31f+z*.2f);if(q>.86f&&y>14){float k=hf(x/9,y/9,z/6,3);m=k<.4f?ODIA:k<.7f?OGOLD:ORED;}st(x,y,z,m);}
 for(int y=B;y<B+14;y++)for(int x=0;x<GX;x++)for(int z=ZC;z<60;z++)if(at(x,y,z)==STONE&&ns(x*.31f+9,y*.31f)>.87f)st(x,y,z,OGOLD);
 // mine
 {int f=YN-9;carve(126,f,ZC,180,YN+7,70,.9);for(int x=123;x<=183;x++)for(int z=ZC;z<=73;z++)if(!at(x,f,z))st(x,f-1,z,hf(x,z,1)>.5f?PATH:STONE);
  for(int x=130;x<=178;x+=12){for(int z:{48,64}){box(x,f,z,x+1,f+12,z+1,LOG);}box(x,f+12,46,x+1,f+13,67,LOG);hang(x+6,f+14,56,3);hang(x+6,f+14,66,4);}
  for(int x=120;x<=184;x++){if(x%2==0)box(x,f-1,51,x,f-1,56,PLANK);st(x,f,52,RAIL);st(x,f,55,RAIL);}
  box(158,f+1,51,166,f+4,56,BEDR);box(159,f+3,52,165,f+4,55,0);for(int x=159;x<=165;x++)for(int z=52;z<=55;z++){int h=f+3+(int)(hf(x,z,8)*3.4f);for(int y=f+3;y<=h;y++)st(x,y,z,hf(x,y,z)>.5f?73:hf(x,y,z)>.25f?70:71);}for(int x:{160,164})box(x,f,51,x,f+1,56,RAIL);
  box(143,f+4,69,157,f+11,69,PLANK);for(int i=0;i<5;i++){int x=144+i*3-(i>3),y=f+5+(i%2)*2;box(x,y,68,x+1,y+2+(i==2),68,SNOW);}}
 // team hall
 {int f=YT-11;carve(108,f,ZC,206,YT+14,76,.2);for(int x=105;x<=209;x++)for(int z=ZC;z<=79;z++){if(!at(x,f,z))st(x,f-1,z,(x/2+z/2)%2?BRICK:DEEP);}
  for(int x=106;x<=208;x++)for(int y=f;y<=YT+15;y++)for(int z=76;z<80;z++)if(z==77)st(x,y,z,BRICK);else if(z<77)st(x,y,z,0);
  for(int x=122;x<=192;x+=14){box(x-1,f,72,x+1,YT+16,76,STONE);box(x-2,f,71,x+2,f+2,76,TRIM);hang(x,YT+14,58,5);st(x,f+12,71,LAMP);}
  int bi=0;for(int x=129;x<=185;x+=14){int m=bi++%2?BANC:CARP;box(x-3,f+6,76,x+3,f+19,76,m);box(x-3,f+19,75,x+3,f+19,76,TRIM);st(x-3,f+6,76,0);st(x+3,f+6,76,0);for(int a=-2;a<=2;a++)for(int b=-2;b<=2;b++)if(abs(a)+abs(b)<=2&&(a||b))st(x+a,f+13+b,76,TRIM);
   box(x-4,f,52,x+4,f,60,TRIM);box(x-3,f+1,53,x+3,f+1,59,BRICK);}
  for(int x=106;x<=208;x++)for(int z=46;z<=49;z++)if(!at(x,f,z))st(x,f-1,z,CARP);}
 // geode
 {float cx=152,cz=64;for(int x=108;x<196;x++)for(int y=YG-24;y<YG+25;y++)for(int z=ZC;z<98;z++){float d=sqrtf(powf((x-cx)/31,2)+powf((y-YG)/17,2)+powf((z-cz)/24,2))+(ns(x*.17f+y*.13f,z*.16f-y*.12f)-.5f)*.16f;if(d<1)st(x,y,z,0);else if(d<1.08f)st(x,y,z,AMY);else if(d<1.16f)st(x,y,z,SLEAF);}
  for(int i=0;i<620;i++){int x=118+hs(i,1,5)%68,z=ZC+2+hs(i,2,5)%40;bool up=hs(i,3,5)&1;int y=YG;if(at(x,y,z))continue;while(at(x,y,z)==0&&abs(y-YG)<24)y+=up?1:-1;if(at(x,y,z)!=AMY)continue;if(!up&&hypotf(x-cx,z-60)<12)continue;int l=2+hs(i,4,5)%(up?7:6);for(int k=1;k<=l;k++){int yy=y+(up?-k:k);st(x,yy,z,k==l&&i%5==0?AMYB:AMY);if(l>4&&k<l-1){st(x+1,yy,z,AMY);st(x,yy,z+1,AMY);if(k<l-3)st(x-1,yy,z,AMY);}}}
  for(int x=139;x<=165;x++)for(int z=48;z<=72;z++){float r=hypotf(x-cx,z-60);if(r<11.5f){for(int y=YG-18;y<=YG-10;y++)st(x,y,z,r<10?OBSI:AMY);for(int y=YG-9;y<YG+9;y++)st(x,y,z,0);if(r>9.2f&&(x+z)%4==0&&z>60)st(x,YG-9,z,AMYB);}}
  for(int x:{136,168}){int y=YG;while(y>YG-22&&!at(x,y,54))y--;box(x,y+1,54,x,y+3,54,OBSI);st(x,y+4,54,LAMP);}}
 // lava bottom with the portal
 {int f=YL-9;carve(92,f,ZC,212,YL+14,92,1.2);for(int x=86;x<=218;x++)for(int z=ZC;z<=96;z++)if(!at(x,f,z)){bool isl=hypotf((x-152)/17.f,(z-64)/10.f)+ns(x*.2f,z*.2f)*.3f<1.05f;float r=ns(x*.13f+5,z*.17f);int h=isl?2:r>.74f?1+(int)((r-.74f)*16):-1;st(x,f-1,z,h<0?LAVA:BEDR);for(int y=0;y<h;y++)st(x,f+y,z,BEDR);}
  for(int c:{108,121,190,201}){for(int y=f;y<YL+18;y++)for(int k=0;k<3;k++)if(!at(c+k,y,84))st(c+k,y,84,LAVA);}
  int by=f+2;box(144,by,66,160,by+19,67,OBSI);box(147,by+3,66,157,by+16,67,PORT);box(142,by,62,162,by,70,OBSI);box(145,by+1,63,159,by+1,66,OBSI);for(int x:{141,163}){box(x,by,61,x,by+4,61,OBSI);st(x,by+5,61,LAMP);}}
 for(int y=0;y<GY;y++)for(int z=0;z<GZ;z++)for(int x=0;x<GX;x++){int m=at(x,y,z);if(m&&mat[m].e>0&&(!at(x+1,y,z)||!at(x-1,y,z)||!at(x,y+1,z)||!at(x,y-1,z)||!at(x,y,z+1)||(z>ZC&&!at(x,y,z-1)))&&(m!=LAVA||hs(x,y,z)%9==0))lights.push_back({x,y,z,m});}
 {float k=2.2f;(void)k;} 
 CX=GX/CS+1;CY=GY/CS+1;CZ=GZ/CS+1;cell.resize(CX*CY*CZ);for(int i=0;i<(int)lights.size();i++)for(int y=0;y<CY;y++)for(int z=0;z<CZ;z++)for(int x=0;x<CX;x++)if(hypotf(hypotf((x+.5f)*CS-lights[i].x,(y+.5f)*CS-lights[i].y),(z+.5f)*CS-lights[i].z)<36)cell[(y*CZ+z)*CX+x].push_back(i);
 vector<V>cs,cu;float ks[][3]={{160,32,-4},{160,28,26},{158,30,44},{154,34,8},{143,32,2},{146,29,22},{150,27,40},{152,28,52},{148,30,58},{146,24,14},{150,21,4}};for(auto&k:ks)for(int j=0;j<7;j++)cs.push_back(V(k[0]+(hf(j,1,1)-.5f)*14,B+k[1]+(hf(j,2,1)-.35f)*5,k[2]+(hf(j,3,1)-.5f)*4));
 for(int y=YL-4;y<B+24;y+=5)for(int x=128;x<=188;x+=12)for(int z:{-6,14,26})cu.push_back(V(x+.3f,y+.4f,z));
 vector<F>fs;for(int y=0;y<GY;y++)for(int z=ZC;z<GZ;z++)for(int x=0;x<GX;x++){int m=at(x,y,z);if(!m)continue;if(y<B&&(x<84||x>222))continue;for(int d=0;d<6;d++){if(d==5)continue;int a=x+DN[d][0],b=y+DN[d][1],c=z+DN[d][2];if(a<0||a>=GX||b<0||b>=GY||c>=GZ)continue;if(at(a,b,c))continue;F f;f.x=x;f.y=y;f.z=z;f.d=d;f.m=m;fs.push_back(f);}}
 fprintf(stderr,"lights %zu exposed %zu\n",lights.size(),fs.size());int NT=thread::hardware_concurrency();
 auto par=[&](size_t n,auto fn){atomic<size_t>k{0};vector<thread>t;for(int i=0;i<NT;i++)t.emplace_back([&]{for(size_t a;(a=k.fetch_add(256))<n;)for(size_t i=a;i<min(n,a+256);i++)fn(i);});for(auto&q:t)q.join();};
 vector<uint8_t>vis(fs.size(),0);par(fs.size(),[&](size_t i){auto&f=fs[i];V n(DN[f.d][0],DN[f.d][1],DN[f.d][2]);static const float uv[5][2]={{.5,.5},{.06,.06},{.94,.94},{.06,.94},{.94,.06}};auto tst=[&](vector<V>&C,bool u){for(auto&c:C){if(u&&fabsf(c.y-f.y)>44)continue;V w=V(f.x+.5f,f.y+.5f,f.z+.5f)-c;if(dot(w,n)>=0.5f)continue;for(auto&q:uv){V p=fp(f,q[0],q[1]);V e=p-c;float l=sqrtf(dot(e,e));H h;if(!trace(c,e*(1/l),h,l-.02f)){vis[i]=1;return;}}}};if(f.y>=B-12)tst(cs,false);if(!vis[i]&&f.y<B+30&&f.z<110)tst(cu,true);});
 // dilate to avoid pinholes
 {unordered_map<uint64_t,uint32_t>ix;ix.reserve(fs.size()*2);auto key=[](int x,int y,int z,int d){return ((uint64_t)x<<40)|((uint64_t)y<<24)|((uint64_t)z<<8)|d;};for(size_t i=0;i<fs.size();i++)ix[key(fs[i].x,fs[i].y,fs[i].z,fs[i].d)]=i;auto v2=vis;for(size_t i=0;i<fs.size();i++)if(vis[i]){auto&f=fs[i];for(int d=0;d<6;d++){auto it=ix.find(key(f.x+DN[d][0],f.y+DN[d][1],f.z+DN[d][2],f.d));if(it!=ix.end())v2[it->second]=1;if(d!=f.d&&d!=2){it=ix.find(key(f.x,f.y,f.z,d));if(it!=ix.end()&&f.z<130)v2[it->second]=1;}}}vis=v2;}
 vector<F>k;for(size_t i=0;i<fs.size();i++)if(vis[i])k.push_back(fs[i]);fs.swap(k);fprintf(stderr,"visible %zu\n",fs.size());
 par(fs.size(),[&](size_t i){auto&f=fs[i];if(mat[f.m].e>0){for(auto&c:f.c)c=V(1,1,1);return;}R r{(uint64_t)hs(i,f.x,f.y)*2654435761ull+88172645463325252ull};for(int q=0;q<6;q++)r.f();V n(DN[f.d][0],DN[f.d][1],DN[f.d][2]);int s=f.z>150?spp/3:spp;for(int c=0;c<4;c++){V L;for(int q=0;q<s;q++)L=L+irr(fp(f,(c&1)*.5f+r.f()*.48f+.01f,(c>>1)*.5f+r.f()*.48f+.01f),n,r);f.c[c]=L*(1.f/s);}});
 // share light between touching corners of coplanar faces
 {unordered_map<uint64_t,pair<V,int>>a;a.reserve(fs.size()*4);auto ck=[&](F&f,int c){int X=f.x,Y=f.y,Z=f.z,u=c&1,v=c>>1;if(f.d<2){Z+=u;Y+=v;}else if(f.d<4){X+=u;Z+=v;}else{X+=u;Y+=v;}return ((uint64_t)X<<40)|((uint64_t)Y<<24)|((uint64_t)Z<<8)|f.d;};for(auto&f:fs)if(mat[f.m].e<=0)for(int c=0;c<4;c++){auto&e=a[ck(f,c)];e.first=e.first+f.c[c];e.second++;}for(auto&f:fs)if(mat[f.m].e<=0)for(int c=0;c<4;c++){auto&e=a[ck(f,c)];f.c[c]=e.first*(1.f/e.second);}}
 stable_sort(fs.begin(),fs.end(),[](const F&a,const F&b){return a.y/8>b.y/8;});
 FILE*fp2=fopen("../web/world.bin","wb");for(auto&f:fs){uint16_t p[3]={(uint16_t)f.x,(uint16_t)f.y,(uint16_t)f.z};fwrite(p,2,3,fp2);uint8_t b[14]={f.d,f.m};for(int c=0;c<4;c++){float v[3]={f.c[c].x,f.c[c].y,f.c[c].z};for(int q=0;q<3;q++)b[2+c*3+q]=(uint8_t)min(255.f,powf(max(0.f,v[q])/5.f,1/2.4f)*255+.5f);}fwrite(b,1,14,fp2);}fclose(fp2);
 FILE*j=fopen("../web/world.js","w");fprintf(j,"export const COUNT=%zu,B=%d,YN=%d,YT=%d,YG=%d,YL=%d;\nexport const BANDS=[",fs.size(),B,YN,YT,YG,YL);int last=-1;for(size_t i=0;i<fs.size();i++)if(fs[i].y/8!=last){last=fs[i].y/8;fprintf(j,"[%d,%zu],",last*8,i);}fprintf(j,"];\nexport const MAT=[");for(int i=0;i<80;i++)fprintf(j,"%.4f,%.4f,%.4f,%.2f,%.2f,",mat[i].c.x,mat[i].c.y,mat[i].c.z,mat[i].e,i>=PLAIN?0:mat[i].var);
 fprintf(j,"];\nexport const GLOW=[");for(auto&l:lights){if(l.m==LAVA&&hs(l.x,l.z,l.y)%5)continue;if(l.m==PORT&&(l.x%4||l.y%4))continue;if(l.m==GLASS&&(l.x+l.y)%2)continue;fprintf(j,"%d,%d,%d,%d,",l.x,l.y,l.z,l.m);}fprintf(j,"];\n");fclose(j);}
