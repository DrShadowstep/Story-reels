#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include <omp.h>
#define X 176
#define Y 80
#define Z 620
#define W 1080
#define H 1920
static uint8_t G[Y][Z][X];
static uint8_t T[32][3][16][16][3]; static float A[32][3][3];
static unsigned sd=2024; static float R(){sd=sd*1103515245u+12345u;return ((sd>>16)&32767)/32768.f;}
static int RI(int a,int b){return a+(int)(R()*(b-a+1));}
static float h2(int x,int z){unsigned n=x*374761393u+z*668265263u;n=(n^(n>>13))*1274126177u;return ((n^(n>>16))&65535)/65535.f;}
static float sm(float t){return t*t*(3-2*t);}
static float vn(float x,float z){int i=floorf(x),j=floorf(z);float u=sm(x-i),v=sm(z-j);return (h2(i,j)*(1-u)+h2(i+1,j)*u)*(1-v)+(h2(i,j+1)*(1-u)+h2(i+1,j+1)*u)*v;}
static uint8_t DF[Y][Z][X];
static inline int g(int x,int y,int z){return (x<0||z<0||y<0||x>=X||z>=Z||y>=Y)?0:G[y][z][x];}
static void s(int x,int y,int z,int b){if(x>=0&&z>=0&&y>=0&&x<X&&z<Z&&y<Y)G[y][z][x]=b;}
enum{GR=1,DI,ST,WA,LO,LE,PL,BR,SL,C1,C2,C3,C4,LA,SA,QZ};
static void px(int b,int f,int u,int v,float r,float gg,float bl){float c[3]={r,gg,bl};for(int i=0;i<3;i++){float q=c[i];T[b][f][v][u][i]=q<0?0:q>255?255:q;}}
static void tex(){ // f:0 side,1 top,2 bottom
 for(int f=0;f<3;f++)for(int v=0;v<16;v++)for(int u=0;u<16;u++){
  float n=R(),m=(vn(u*.45+f*9,v*.45)-.5f);
  float d=.82f+.3f*n; 
  px(DI,f,u,v,132*d,94*d,64*d);
  if(f==1)px(GR,f,u,v,104*(.84+.26*n+.2*m),172*(.84+.26*n+.2*m),62*(.84+.26*n));
  else if(f==0&&v<3+(h2(u,5)>.5)+(h2(u,9)>.7))px(GR,f,u,v,98*d,162*d,58*d); else px(GR,f,u,v,132*d,94*d,64*d);
  float q=.88f+.12f*n+.28f*m; px(ST,f,u,v,136*q,139*q,146*q);
  px(WA,f,u,v,52+12*m,118+22*m,196+22*m);
  if(f==0){float k=(u%4==0)?.68:.9+.18*n;px(LO,f,u,v,112*k,82*k,52*k);}else{float r=fmaxf(fabsf(u-7.5),fabsf(v-7.5));float k=r>6.6?.62:((int)r%2?.88:1.05);px(LO,f,u,v,170*k,134*k,86*k);}
  {float k=n<.2?.55:.8+.35*n;px(LE,f,u,v,62*k,132*k,48*k);}
  {int row=v/4;float k=(v%4==3)?.62:(((u+row*7)%16)==0?.7:.93+.12*n+.1*m);px(PL,f,u,v,196*k,152*k,92*k);}
  {int row=v/4;int mo=(v%4==3)||((u+(row&1)*4)%8==7);float k=.86+.24*n;if(mo)px(BR,f,u,v,188*k,180*k,170*k);else px(BR,f,u,v,176*k,82*k,66*k);}
  {int e=(u<2||v<2||u>13||v>13);float k=e?.72:(u>4&&u<11&&v>4&&v<11?1.18:.98);px(SL,f,u,v,120*k,222*k,96*k);}
  float c[4][3]={{232,88,74},{70,150,226},{246,190,58},{160,98,214}};
  for(int i=0;i<4;i++){int e=(u==0||v==0||u==15||v==15);float k=e?.8:.95+.09*n;px(C1+i,f,u,v,c[i][0]*k,c[i][1]*k,c[i][2]*k);}
  {int e=(u<2||v<2||u>13||v>13||u==7||v==7);float k=e?.6:1.1+.1*n;px(LA,f,u,v,250*k,214*k,130*k);}
  px(SA,f,u,v,224*(.9+.13*n),208*(.9+.13*n),156*(.9+.13*n));
  {int e=(u==0||v==0||u==15||v==15);float k=e?.88:.97+.04*n;px(QZ,f,u,v,236*k,232*k,224*k);}
 }
 for(int b=0;b<32;b++)for(int f=0;f<3;f++)for(int i=0;i<3;i++){float a=0;for(int v=0;v<16;v++)for(int u=0;u<16;u++)a+=T[b][f][v][u][i];A[b][f][i]=a/256;}
}
static void tree(int x,int y,int z){int h=RI(4,6);for(int dy=h-2;dy<=h+1;dy++){int r=dy<h?2:1;for(int a=-r;a<=r;a++)for(int b=-r;b<=r;b++)if(!(abs(a)==r&&abs(b)==r&&(r==1?dy>h:R()<.6))&&!g(x+a,y+dy,z+b))s(x+a,y+dy,z+b,LE);}for(int i=0;i<h;i++)s(x,y+i,z,LO);}
#define SR 240
#define MS (SR*120)
static float PX[MS],PY[MS],PZ[MS],GH[MS],PHS[MS];static uint8_t AIR[MS];static int NS;
static float pathx[Z];
static void course(float dur){
 int cx=X/2,x0=cx,y0=38,z0=8,L=4,w=2;int n=0;float ph=0,lx=cx+1,lz=8.6;int pb=0;
 FILE*ev=fopen("events.txt","w");
 while(n<(dur+2)*SR){
  int kind=RI(0,9);int up=y0<33?1:y0>45?-1:0;int dh;float r=R();
  int bounce=(!pb&&n>SR*2&&y0<42&&R()<.13);
  if(bounce){L=2;w=2;}
  int blk=bounce?SL:(int[]){QZ,C1,C2,C3,C4,PL,BR,ST,LA,GR}[kind];
  for(int a=0;a<w;a++)for(int b=0;b<L;b++){s(x0+a,y0-1,z0+b,blk);if(blk==GR)s(x0+a,y0-2,z0+b,DI);}
  for(int b=-1;b<L+5;b++)if(z0+b>=0&&z0+b<Z)pathx[z0+b]=x0+w*.5;
  if(bounce)dh=3;else{dh=r<.36?0:r<.7?1:r<.9?-1:-2;if(up>0&&dh<0)dh=1;if(up<0&&dh>=0)dh=-1;}
  float v0=bounce?15:8.4,gv=28;
  float t=(v0+sqrtf(v0*v0-2*gv*dh))/gv; int gap=bounce?4:dh==1?2:dh==0?3:4;
  int nL=R()<.35?1:R()<.6?2:R()<.7?3:5,nw=R()<.55?1:2;
  int dx=RI(-2,2);if(x0>cx+7)dx=-abs(dx);if(x0<cx-7)dx=abs(dx);
  int nx=x0+dx,nz=z0+L+gap;
  float tx=x0+w*.5+(dx>0?.15:dx<0?-.15:0),tz=z0+L-.12;if(bounce){tz=z0+.75;t*=1;}
  float nlx=nx+nw*.5,nlz=nz+.45;
  float d=hypotf(tx-lx,tz-lz);int m=fmaxf(1,d/6.1f*SR);
  for(int i=0;i<m&&n<MS;i++,n++){float u=i/(float)m;PX[n]=lx+(tx-lx)*u;PZ[n]=lz+(tz-lz)*u;PY[n]=y0;GH[n]=y0;ph+=6.1/SR;PHS[n]=ph;AIR[n]=0;}
  fprintf(ev,"%d %.3f\n",bounce?2:1,n/(float)SR);
  m=t*SR;for(int i=0;i<m&&n<MS;i++,n++){float q=i/(float)SR,u=q/t;PX[n]=tx+(nlx-tx)*u;PZ[n]=tz+(nlz-tz)*u;PY[n]=y0+v0*q-.5*gv*q*q;GH[n]=y0+dh*sm(u);PHS[n]=ph;AIR[n]=1;}
  fprintf(ev,"0 %.3f\n",n/(float)SR);
  lx=nlx;lz=nlz;x0=nx;z0=nz;y0+=dh;L=nL;w=nw;pb=bounce;
  if(z0>Z-20)break;
 }NS=n;fclose(ev);fprintf(stderr,"course %.1fs z=%d\n",n/(float)SR,z0);
 for(int z=1;z<Z;z++)if(pathx[z]==0)pathx[z]=pathx[z-1];
}
static void world(){
 for(int z=0;z<Z;z++)for(int x=0;x<X;x++){
  float e=vn(x*.03,z*.03)*17+vn(x*.09+50,z*.09)*6-2; float side=fabsf(x-pathx[z]);e+=fmaxf(0,side-26)*.28*vn(x*.05+9,z*.04+3)*1.7;
  int h=(int)e+2;if(h<1)h=1;if(h>40)h=40;
  for(int y=0;y<=h;y++)if(!g(x,y,z))s(x,y,z,y==h?(h<=8?SA:h>29?ST:GR):y>h-3?(h<=8?SA:DI):ST);
  for(int y=h+1;y<=7;y++)s(x,y,z,WA);
  if(h>8&&h<=28&&R()<.013)tree(x,h+1,z);
 }
 for(int z=18;z<Z-10;z+=RI(9,15)){int sg=R()<.5?-1:1;int r=RI(2,5);int x=pathx[z]+sg*(r+RI(6,13));int y=RI(27,44);
  for(int k=0;k<=r+1;k++){float rr=r+.4-k*.95;for(int a=-r;a<=r;a++)for(int b=-r;b<=r;b++)if(a*a+b*b<=rr*rr+h2(a+x,b+z)*2-.5&&rr>0)s(x+a,y-k,z+b,k==0?GR:k<2?DI:ST);}
  if(r>2)tree(x,y+1,z);}
}
static void dist(){for(int y=0;y<Y;y++)for(int z=0;z<Z;z++)for(int x=0;x<X;x++)DF[y][z][x]=G[y][z][x]?0:30;
 for(int p=0;p<2;p++)for(int i=0;i<Y*Z*X;i++){int k=p?Y*Z*X-1-i:i;int y=k/(Z*X),z=k/X%Z,x=k%X;int m=DF[y][z][x];if(!m)continue;
  for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++){int o=a*9+b*3+c;if(p?o<=0:o>=0)continue;int Y1=y+a,Z1=z+b,X1=x+c;if(Y1<0||Y1>=Y||Z1<0||Z1>=Z||X1<0||X1>=X)continue;if(DF[Y1][Z1][X1]+1<m)m=DF[Y1][Z1][X1]+1;}DF[y][z][x]=m;}}
typedef struct{float x,y,z;}V;
static V SUN;
static inline int trace(V o,V d,float mx,float*th,int*ax,int c[3]){
 int x=floorf(o.x),y=floorf(o.y),z=floorf(o.z);
 int sx=d.x>0?1:-1,sy=d.y>0?1:-1,sz=d.z>0?1:-1;
 float ix=fabsf(1/(fabsf(d.x)<1e-7f?1e-7f:d.x)),iy=fabsf(1/(fabsf(d.y)<1e-7f?1e-7f:d.y)),iz=fabsf(1/(fabsf(d.z)<1e-7f?1e-7f:d.z));
 float tx=(d.x>0?x+1-o.x:o.x-x)*ix,ty=(d.y>0?y+1-o.y:o.y-y)*iy,tz=(d.z>0?z+1-o.z:o.z-z)*iz,t=0;
 for(;;){
  if((unsigned)y<Y){int d0=DF[y][z][x];if(d0>3){int n=d0-1;float ex=tx+(n)*ix,ey=ty+(n)*iy,ez=tz+(n)*iz;float te=ex<ey?ex:ey;if(ez<te)te=ez;te-=1e-3f;if(te>t){t=te;if(t>mx)return 0;
   x=floorf(o.x+d.x*t);y=floorf(o.y+d.y*t);z=floorf(o.z+d.z*t);if((unsigned)x>=X||(unsigned)z>=Z||y<0||y>=Y)return 0;
   tx=(d.x>0?x+1-o.x:o.x-x)*ix;ty=(d.y>0?y+1-o.y:o.y-y)*iy;tz=(d.z>0?z+1-o.z:o.z-z)*iz;}}}
  int a; if(tx<ty&&tx<tz){t=tx;tx+=ix;x+=sx;a=0;}else if(ty<tz){t=ty;ty+=iy;y+=sy;a=1;}else{t=tz;tz+=iz;z+=sz;a=2;}
  if(t>mx||y<0||(y>=Y&&sy>0)||(unsigned)x>=X||(unsigned)z>=Z)return 0;
  if(y<Y&&G[y][z][x]){*th=t;*ax=a;c[0]=x;c[1]=y;c[2]=z;return G[y][z][x];}}
}
static void sky(V d,V o,float tm,float*c){float u=fmaxf(0,d.y);float k=powf(1-u,2.6f);c[0]=92+(196-92)*k;c[1]=158+(222-158)*k;c[2]=236+(246-236)*k;
 float sd=d.x*SUN.x+d.y*SUN.y+d.z*SUN.z;if(sd>.6f){float q=powf(sd,40)*50;c[0]+=q;c[1]+=q*.85f;c[2]+=q*.5f;}
 if(d.y>.02f){float t=(96-o.y)/d.y;float x=o.x+d.x*t+tm*1.2f,z=o.z+d.z*t;int i=floorf(x/9),j=floorf(z/9);if(vn(i*.32f+7,j*.32f)>.6f){float a=fminf(1,(d.y-.02f)*7)*.8f;for(int q=0;q<3;q++)c[q]+=(250-c[q])*a;}}
}
static void render(float tm,uint8_t*im){
 float fi=tm*SR;int n=fi;static float cyaw[MS],cpit[MS],cy2[MS];static int init=0;
 if(!init){init=1;static float ry[MS],rp[MS];for(int i=0;i<NS;i++){int j=i+SR*.62;if(j>=NS)j=NS-1;float dx=PX[j]-PX[i],dz=PZ[j]-PZ[i]+.01;ry[i]=atan2f(dx,dz);rp[i]=-.47f+.10f*fmaxf(-2,fminf(2,GH[j]-GH[i]));}
  int S=SR*.16,K=3*S;for(int i=0;i<NS;i++){float a=0,b=0,c=0,w=0;for(int k=-K;k<=K;k+=4){int j=i+k;if(j<0)j=0;if(j>=NS)j=NS-1;float q=expf(-.5f*k*k/(float)(S*S));a+=ry[j]*q;b+=rp[j]*q;w+=q;}cyaw[i]=a/w;cpit[i]=b/w;}}
 if(n>NS-2)n=NS-2;float fr=fi-n;
 #define LP(a) (a[n]+(a[n+1]-a[n])*fr)
 static float land[1];float dip=0;for(int k=0;k<SR*.25&&n-k>0;k++)if(AIR[n-k-1<0?0:n-k-1]&&!AIR[n-k]){float q=k/(SR*.25f);dip=.16f*sinf(q*3.14159f)*(1-q);break;}
 float ph=LP(PHS)*2.1f,bob=AIR[n]?0:1;
 V o={LP(PX)+sinf(ph*.5f)*.03f,LP(PY)+1.62f-dip+fabsf(sinf(ph*.5f))*.05f*bob,LP(PZ)};
 float ya=LP(cyaw)+.035f*sinf(tm*1.3f)+.02f*sinf(tm*2.9f+1),pi=LP(cpit)+.025f*sinf(tm*.9f+2)-dip*.12f;
 float sy=sinf(ya),cyy=cosf(ya),sp=sinf(pi),cp=cosf(pi);
 V F={sy*cp,sp,cyy*cp},Rr={cyy,0,-sy},U={-sy*sp,cp,-cyy*sp};
 float f=1/tanf(.5f*88*3.14159f/180);
 float ab=sinf(ph*.5f)*.05f,ac=fabsf(cosf(ph*.5f))*.04f, lift=AIR[n]?.05f:0;
 #pragma omp parallel for schedule(dynamic,16)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float a=(i+.5f-W/2)/(H/2)/f,b=(H/2-j-.5f)/(H/2)/f;
  float col[3];
  // arm: box in camera space
  if(j>H*.6f&&i>W*.45f){ V ro={-(.40f+ab*.5f),-(-.70f-ac+lift),-(.78f)}; V rd={a,b,1};
   float c1=cosf(.42f),s1=sinf(.42f),c2=cosf(-.62f),s2=sinf(-.62f);
   #define RO(v) {float q=v.x*c1+v.z*s1;v.z=-v.x*s1+v.z*c1;v.x=q;q=v.y*c2-v.z*s2;v.z=v.y*s2+v.z*c2;v.y=q;}
   RO(ro)RO(rd)
   float he[3]={.085f,.085f,.42f},O[3]={ro.x,ro.y,ro.z},D[3]={rd.x,rd.y,rd.z},t0=-1e9,t1=1e9;int ax=0;
   for(int k=0;k<3;k++){float iv=1/(fabsf(D[k])<1e-6f?1e-6f:D[k]);float p=(-he[k]-O[k])*iv,q=(he[k]-O[k])*iv;if(p>q){float w=p;p=q;q=w;}if(p>t0){t0=p;ax=k;}if(q<t1)t1=q;}
   if(t0<t1&&t0>.05f){float P[3];for(int k=0;k<3;k++)P[k]=O[k]+D[k]*t0;int zc=floorf((P[2]+.42f)*24),uc=floorf(((ax==0?P[1]:P[0])+.085f)*24);
    float sh=ax==1?1.0f:ax==2?.86f:.7f;float nn=.94f+.1f*h2(zc*7+uc,ax+3);
    int glove=P[2]>.12f; float c0[3]={glove?240:46,glove?178:150,glove?66:158};if(zc==12||zc==13){c0[0]=34;c0[1]=104;c0[2]=112;}
    uint8_t*p=im+(j*W+i)*3;for(int k=0;k<3;k++)p[k]=fminf(255,c0[k]*sh*nn);continue;}}
  V d={F.x+Rr.x*a+U.x*b,F.y+Rr.y*a+U.y*b,F.z+Rr.z*a+U.z*b};float l=1/sqrtf(d.x*d.x+d.y*d.y+d.z*d.z);d.x*=l;d.y*=l;d.z*=l;
  float t;int ax,c[3];int B=trace(o,d,150,&t,&ax,c);
  if(!B)sky(d,o,tm,col);
  else{
   V p={o.x+d.x*t,o.y+d.y*t,o.z+d.z*t};float u,v;int face;int nx=0,ny=0,nz=0;
   if(ax==0){nx=d.x>0?-1:1;u=p.z;v=-p.y;face=0;}else if(ax==1){ny=d.y>0?-1:1;u=p.x;v=p.z;face=ny>0?1:2;}else{nz=d.z>0?-1:1;u=p.x;v=-p.y;face=0;}
   float fu=u-floorf(u),fv=v-floorf(v);int tu=(int)(fu*16)&15,tv=(int)(fv*16)&15;
   float cosn=fabsf(ax==0?d.x:ax==1?d.y:d.z);float lod=t/(cosn+.15f);float mix=fminf(1,fmaxf(0,(lod-28)/60));
   if(B==WA){float w=sinf(p.x*1.3f+tm*1.6f)+sinf(p.z*1.1f-tm*1.3f+p.x*.4f);col[0]=48+w*5;col[1]=116+w*8;col[2]=190+w*9;float fr=.25f+.6f*powf(1-cosn,3);V rf={d.x,-d.y,d.z};float sc[3];sky(rf,o,tm,sc);for(int k=0;k<3;k++)col[k]+=(sc[k]-col[k])*fr*.7f;}
   else for(int k=0;k<3;k++)col[k]=T[B][face][tv][tu][k]*(1-mix)+A[B][face][k]*mix;
   float ndl=nx*SUN.x+ny*SUN.y+nz*SUN.z,su=0;
   if(ndl>0){V q={p.x+nx*.002f,p.y+ny*.002f,p.z+nz*.002f};float t2;int a2,c2[3];su=trace(q,SUN,45,&t2,&a2,c2)?0:ndl;}
   float ao=1;if(t<60&&B!=WA){int bx=c[0]+nx,by=c[1]+ny,bz=c[2]+nz;int e1[3]={0},e2[3]={0};float p1,p2;
    if(ax==0){e1[2]=1;e2[1]=1;p1=p.z-floorf(p.z);p2=p.y-floorf(p.y);}else if(ax==1){e1[0]=1;e2[2]=1;p1=p.x-floorf(p.x);p2=p.z-floorf(p.z);}else{e1[0]=1;e2[1]=1;p1=p.x-floorf(p.x);p2=p.y-floorf(p.y);}
    float cr[4];for(int q=0;q<4;q++){int s1=q&1?1:-1,s2=q&2?1:-1;int A1=!!g(bx+s1*e1[0],by+s1*e1[1],bz+s1*e1[2]),B1=!!g(bx+s2*e2[0],by+s2*e2[1],bz+s2*e2[2]),C1_=!!g(bx+s1*e1[0]+s2*e2[0],by+s1*e1[1]+s2*e2[1],bz+s1*e1[2]+s2*e2[2]);cr[q]=1-.2f*((A1&&B1)?3:A1+B1+C1_);}
    ao=(cr[0]*(1-p1)+cr[1]*p1)*(1-p2)+(cr[2]*(1-p1)+cr[3]*p1)*p2;}
   float am=(ny>0?.56f:ny<0?.36f:ax==0?.44f:.5f)*ao;
   if(B==LA){am=1.05f;su=0;}
   float L[3]={am*.95f+su*.72f,am*1.f+su*.66f,am*1.1f+su*.54f};
   float fg=fminf(1,fmaxf(0,(t-45)/100));fg=fg*fg*(3-2*fg)*.97f;float fc[3]={190,218,244};
   for(int k=0;k<3;k++){col[k]*=L[k];col[k]+=(fc[k]-col[k])*fg;}
  }
  uint8_t*p=im+(j*W+i)*3;for(int k=0;k<3;k++)p[k]=col[k]<0?0:col[k]>255?255:col[k];
 }
}
int main(int c,char**v){if(getenv("SEED"))sd=atoi(getenv("SEED"));float dur=atof(v[1]);float l=sqrtf(.45*.45+.85*.85+.5*.5);SUN=(V){.45/l,.85/l,-.5/l};
 tex();course(dur);world();dist();uint8_t*im=malloc(W*H*3);
 if(c>2){for(int i=2;i<c;i++){render(atof(v[i]),im);char fn[64];sprintf(fn,"t%d.ppm",i-2);FILE*f=fopen(fn,"wb");fprintf(f,"P6 %d %d 255\n",W,H);fwrite(im,1,W*H*3,f);fclose(f);}return 0;}
 int N=ceilf(dur*30);for(int i=0;i<N;i++){render(i/30.f,im);fwrite(im,1,W*H*3,stdout);}
}
