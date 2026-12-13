typedef unsigned short Pixel;
typedef unsigned char Byte;
typedef unsigned int UInt;
enum { W=480,H=320, LICENSE_PAGE,INTRO,MENU,SETTINGS,COUNTDOWN,PLAY,PAUSE,CRASH,GAME_OVER,END_PROMPT,QUIT_PROMPT };
static Pixel *pixels;
static int pitch,mode,dist,best,lane,xpos,speed,bend,frames,passed;
static UInt seed;
static int driver,steer,bounce,offsetY,kmh;
typedef struct {int z,mask,color;} Row;
static Row traffic[5];
static UInt rnd(void){seed=1664525*seed+1013904223;return seed>>8;}
static int absval(int a){return a<0?-a:a;}
static int min(int a,int b){return a<b?a:b;}
static int max(int a,int b){return a>b?a:b;}
#define RGB(c) ((((c)>>9)&0x7c00)|(((c)>>6)&992)|(((c)>>3)&31))
#define INK 0x130f29
#define ICE 0x63fff3
#define PINK 0xff427b
#define GOLD 0xffcf61
#define WHITE 0xfff8e9
static void box(int x,int y,int w,int h,int c){
 y+=offsetY;
 int r=min(W,x+w),b=min(H,y+h);
 x=max(0,x);y=max(0,y);
 if(x>=r)return;
 Pixel col=RGB(c);
 for(;y<b;y++){Pixel *p=pixels+y*pitch;for(int i=x;i<r;i++)p[i]=col;}
}
static const Byte font[][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},
 {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{30,1,1,14,16,16,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14},{0,0,0,0,0,0,0},{2,4,8,16,8,4,2},{8,4,2,1,2,4,8},
 {0,0,22,25,16,16,16},{0,0,17,17,17,19,13},{0,0,15,16,14,1,30},
 {0,0,31,2,4,8,31},{0,0,14,17,17,17,14},{0,0,22,25,17,17,17},
 {0,0,14,17,31,16,14},{0,0,15,17,15,1,1},{1,2,2,4,8,8,16},
 {0,0,0,0,0,4,8},{0,0,0,0,0,0,4},{0,4,0,0,0,4,0},{10,10,0,0,0,0,0},
 {2,4,8,8,8,4,2},{8,4,2,2,2,4,8},
 {0,0,30,17,30,16,16},{0,0,17,17,15,1,14},{4,0,12,4,4,4,14},
 {0,0,15,17,15,1,14},{16,16,30,17,17,17,17},{8,8,30,8,8,9,6},
 {0,0,15,16,16,16,15},{16,16,16,16,16,16,14},{0,0,0,31,0,0,0},
 // Ą Ć Ę Ł Ń Ó Ś Ź Ż
 {14,17,31,17,17,18,1},{2,4,15,16,16,16,15},{31,16,30,16,31,2,1},
 {16,16,20,24,16,16,31},{2,4,17,25,21,19,17},{2,4,14,17,17,17,14},
 {2,4,15,16,14,1,30},{2,4,31,2,4,8,31},{4,0,31,2,4,8,31},
 {0,0,14,1,15,17,15}, // a
 {62,65,93,81,93,65,62}, // ©
 {14,17,1,2,4,0,4}}; // ?
static void label(int cx,int y,int s,const char *t,int c,int slant){
 int n=0;for(const char *p=t;*p;p++)if((*p&192)!=128)n++;
 int x=cx-(6*n-1)*s/2;
 for(;*t;t++,x+=6*s){
 int k;
 if(*t=='a')k=72;
 else if((Byte)t[0]==0xc2&&(Byte)t[1]==0xa9){k=73;t++;}
 else if((Byte)*t>=192&&t[1]){
  const char *letters="ĄĆĘŁŃÓŚŹŻ";int i=0;
  while(i<9&&(letters[2*i]!=*t||letters[2*i+1]!=t[1]))i++;
  k=i<9?63+i:36;t++;
 }else if(*t>='a'){int i=0;while(i<8&&"ruszoneq"[i]!=*t)i++;k=39+i;
 if(i==8){i=0;while(i<8&&"pyightcl"[i]!=*t)i++;k=i==8?36:54+i;}}
 else if(*t=='?')k=74;
 else if(*t=='-')k=62;
 else if(*t==',')k=48;
 else if(*t=='.')k=49;
 else if(*t==':')k=50;
 else if(*t=='"')k=51;
 else if(*t=='(')k=52;
 else if(*t==')')k=53;
 else k=*t=='/'?47:*t>='A'?*t-'A':*t==' '?36:*t=='<'?37:*t=='>'?38:*t-'0'+26;
 for(int j=0;j<7;j++)for(int i=k==73?-1:0;i<(k==73?6:5);i++)if(font[k][j]&((k==73?64:32)>>(i+1)))
 box(x+i*s+(slant?(3-j)*s/3:0),y+j*s,s+slant,s,c);
 }}
static void number(int x,int y,int value,int s){
 char t[9]="000000 M";
 for(int i=5;i>=0;i--){t[i]='0'+value%10;value/=10;}
 label(x,y,s,t,WHITE,0);
}
enum { PANEL_TICKS=24, BUTTON_X=393, BUTTON_Y=296, BUTTON_W=80, BUTTON_H=20,
       BACK_X=383, BACK_Y=7, BACK_W=88, BACK_H=24 };
static int slide,closing;
static int panel(void){return mode==LICENSE_PAGE||mode==SETTINGS;}
static int sliding(void){return panel()&&(closing||slide<PANEL_TICKS);}
static void closePanel(void){closing=1;}
static void advancePanel(int ticks){
 if(closing){
  slide=max(0,slide-ticks);
  if(!slide){mode=MENU;closing=0;}
 }else slide=min(PANEL_TICKS,slide+ticks);
}
static void openLicense(void){
 mode=LICENSE_PAGE;slide=closing=0;
}
static int inside(int x,int y,int left,int top,int w,int h){
 return x>=left&&x<left+w&&y>=top&&y<top+h;
}
#include "language.h"
#include "cockpit.h"
#include "winter.h"
// The collision camera overrides the view without changing the player's choice.
static int cockpitView(void){
 return driver&&mode!=CRASH&&mode!=GAME_OVER;
}
static int center(int a){
 int b=cockpitView()?max(0,164-a):164-a;
 return (cockpitView()?174:240)+bend*b*b/26896-(cockpitView()?(xpos-20)*a/164:0);
}
static int roadY(int a){return 110+(cockpitView()?a*50/164:a);}
static int proj(int z){return 39360/((cockpitView()?135:240)+z);}
static int preview;
static void rollMenu(int ticks){
 season=max(0,min(FADE_FRAMES,season+(winter?ticks:-ticks)));
 // Wrap after a whole number of stripe, palm and pavement cycles.
 preview=(preview+ticks*4)%16128;
 int phase=preview%336;
 bounce=phase<16?-1:phase<32?1:0;
}
static void palm(int x,int y,int d,int a){
 for(int i=0;i<a;i++)box(x+d*i/10-i/36,y-i,2+i/24,1,INK);
 for(int j=-1;j<=1;j+=2)for(int i=0;i<a/2;i++){
 int u=x+d*a/10+j*i;
 box(u,y-a-a/6+i*i*2/a,2,2+(a/2-i)/4,INK);
 if(i<a/3)box(u,y-a-a/4+i*i*5/a,2,2+(a/3-i)/4,INK);
 box(u,y-a+i*i*3/a,2,2+(a/2-i)/5,INK);
 if(i<a/5)box(u,y-a+i*2,2,2+(a/5-i)/3,INK);
 }
}
static void scene(void){
 int road=mode==MENU?preview:dist;
 static const int sky[]={0x342055,0x522461,0x762966,0x962f68,0xb43768,0xdb4767,0xf75d68,0xff796a,0xff9167,0xffac69,0xffc97a};
 static const int frost[]={0x12204c,0x192f63,0x21417d,0x295696,0x376eae,0x4789bf,0x60a8d1,0x80c7e4,0xa5ddef,0xc3eafa,0xe5faff};
 int weight=winterWeight();
 for(int i=0;i<11;i++)box(0,i*10,W,10,blend(sky[i],frost[i],weight));
 int sun=mode==MENU?240:300+bend/3;
 for(int j=-39,w=0;j<=32;j++){
 while(w*w+j*j<1521)w++;
 while(w*w+j*j>1521)w--;
 if(j<0||j%7<5)box(sun-w,(mode==MENU?107:72)+j,2*w+1,1,blend(j<0?0xffef9c:GOLD,0xfffcf4,weight));
 }
 int distant=blend(0x903963,0x617daa,weight),nearby=blend(0x472453,0x253859,weight);
 for(int i=-2;i<64;i++){
 int k=i+10, h=10+(k*37%23)+absval((k*3)%31-15);
 int x=i*8+bend/8;
 box(x,110-h,8,h,distant);
 int t=4+k*k*7%25;
 box(x,110-t,7,t,nearby);
 if(season)box(x,110-t,7,1+season/6,blend(nearby,0xf4ffff,weight));
 if(k%3==0)box(x+3,105-t,1,6,INK);
 for(int j=3;j<t;j+=5)box(x+2,110-j,2,1,0xff9865);
 }
 int field[]={blend(0x68264e,0xb7d2ef,weight),blend(0x762c50,0xd4eafa,weight)};
 int asphalt[]={blend(0x393550,0x425573,weight),blend(0x34304b,0x394e69,weight)};
 int curb=blend(PINK,0x448ec6,weight),line=blend(0xffba86,0xffd469,weight);
 int stripe=blend(0xcac1d3,0xf0fcff,weight);
 box(0,110,W,1,field[0]);
 for(int h=1;h<(cockpitView()?135:210);h++){
 int a=cockpitView()?h*164/50:h;
 int y=110+h,x=center(a),w=a*192/164,z=39360/a-(cockpitView()?135:240)+road;
 int light=(z&128)!=0,edge=1+a/11;
 box(0,y,W,1,field[light]);
 box(x-w-edge,y,2*(w+edge)+1,1,light?WHITE:curb);
 box(x-w,y,2*w+1,1,asphalt[light]);
 if(cockpitView()&&z%672<14&&h>15)box(x-w,y,2*w,1,0x635771);
 for(int d=-1;d<=1;d+=2){
 box(x+d*(w-a/25),y,1+a/70,1,line);
 if((z&127)<66)box(x+d*w/3-a/65,y,1+a/32,1,stripe);
 }}
 for(int z=1920-road%192;z>=-60;z-=192){
 int a=proj(z),y=roadY(a),h=a/3;
 for(int d=-1;d<=1;d+=2){
 int x=center(a)+d*a*137/100;
 box(x-h/12,y-h,h/6+1,h,INK);
 box(x-h/12,y-h+1,h/6+1,h/5+1,GOLD);
 if(cockpitView()&&(x< -a||x>W+a))continue;
 if(((z+road)/192)%3==0){
 if(season>=FADE_FRAMES/2){fir(x,y,a*(2*season-FADE_FRAMES)/FADE_FRAMES);continue;}
 palm(x,y,d,a*(FADE_FRAMES-2*season)/FADE_FRAMES);
 } }}
}
static void car(int x,int y,int w,int c){
#define B(l,t,r,b,col) box(x+(l)*w/100,y+(t)*w/100,((r)*w/100)+1,((b)*w/100)+1,col)
 B(-55,-5,110,7,INK);
 B(-46,-16,16,16,0x09091a);B(30,-16,16,16,0x09091a);
 for(int j=0;j<18;j++){
 int k=29+j*2/3;
 B(-k,-61+j,k*2,2,j<3?WHITE:j<6?c:INK);
 if(j>6){B(5-j,-61+j,13,2,0x594164);B(21-j,-61+j,3,2,0x594164);}
 }
 B(-50,-45,100,9,INK);B(-46,-43,92,32,c);B(-49,-35,98,19,c);
 B(-45,-42,90,2,WHITE);B(-47,-32,94,14,INK);
 for(int d=-1;d<=1;d+=2){
 int u=d<0?-44:17;
 B(u,-30,27,8,0xf32958);B(u+2,-29,22,3,0xffb280);
 B(u,-13,27,2,WHITE);B(u+7,-7,9,3,0xa69ab4);
 }
 B(-44,-10,88,7,INK);B(-10,-24,20,7,WHITE);
#undef B
}
// Only the ground projection stays on the road during a jump.
static void groundShadow(int x,int lift){
 int radius=53-lift/4;
 for(int i=-3;i<=3;i++){
  int w=radius-i*i*2;
  box(x-w,279+i,w*2,1,INK);
 }
}
// Estate rear silhouette, roof rails, smoked rear glass and tall corner lamps.
static void wagon(int x,int y,int turn){
 int black=0x0b0b10,shine=0x524b58;
 // Pivot around the car centre and reveal the side facing the camera.
 x-=turn/2;
 if(turn){
  int d=turn<0?-1:1,depth=absval(turn);
  int edge=x+d*(44+depth);
  for(int j=0;j<62;j++){
   int u=x+d*(34+min(10,j/3));
   int left=u+min(0,turn);
   box(left-1,y-69+j,depth+3,1,black);
   if(j<2||j==32||j==43)box(left,y-69+j,depth,1,j<2?0x948594:shine);
   if(j>=5&&j<29&&depth>4){
    box(left+2,y-69+j,depth-4,1,j<17?0x393449:0x211e2c);
    box(left+depth/2,y-69+j,2,1,black);
   }
  }
  box(edge-3,y-20,7,14,0x07070d);
  box(edge-1,y-17,3,8,shine);
 }

 for(int d=-1;d<=1;d+=2){
  box(x+d*34-7,y-14,15,15,0x07070d);
  box(x+d*30-3,y-74,6,7,black);box(x+d*30-3,y-74,6,2,0xa9a4aa);
  int mirror=x+d*47+turn;
  box(mirror-5,y-45,11,7,black);box(mirror-4,y-45,9,2,shine);
 }
 for(int j=0;j<63;j++){
  int w=min(46,34+j/3)-(j>59?2:0);
  box(x-w,y-69+j,2*w,1,black);
  box(x-w,y-69+j,2,1,shine);box(x+w-2,y-69+j,2,1,shine);
  if(j>=6&&j<31){
   int v=29+j/5;
   box(x-v,y-69+j,2*v,1,j<17?0x393449:0x211e2c);
   box(x+12-j,y-69+j,8,1,0x494052);
   if(j%5==0)box(x-v,y-69+j,2*v,1,0x28212e);
  }
 }
 box(x-34,y-69,68,2,0x948594);box(x-10,y-66,20,2,0xef3245);
 box(x-25,y-42,27,2,black);box(x-1,y-42,4,4,black);
 box(x-34,y-37,68,2,shine);
 for(int d=-1;d<=1;d+=2){
  for(int i=0;i<28;i++){
   int u=x+d*(36+min(i/4,5)),w=min(5,1+i/3);
   box(u-w,y-52+i,w*2,1,i<15?0xeb1939:i<20?WHITE:0xa40d25);
   box(u-w+1,y-52+i,2,1,0xff9581);
  }
  box(x+27*d-3,y-13,7,2,0xd81835);
 }
 for(int j=-4;j<=4;j++){
  int w=3-absval(j)*3/4;
  box(x-w,y-32+j,2*w+1,1,WHITE);
  if(w>1)box(x-w+1,y-32+j,2*w-1,1,black);
 }
 for(int j=-3;j<=3;j++)box(x+4*j-1,y-26,3,2,0xb9b7b2);
 box(x-44,y-22,88,5,0x37353c);box(x-14,y-22,28,8,WHITE);
 box(x-14,y-22,3,8,0x374fa1);box(x-8,y-19,18,2,INK);
 box(x-40,y-9,80,2,0x25252c);
}
#include "crash.h"
static void spawn(Row *r,int z){
 r->z=z;r->mask=1<<(rnd()%3);r->color=rnd()%4;
 if(dist>1600&&rnd()%4)r->mask=7^r->mask;
}
enum { SECOND=30, START_FRAME=3*SECOND };
static int startFrame,cueSamples;
static void reset(int state){
 startFrame=-1;cueSamples=0;
 season=winter?FADE_FRAMES:0;
 steer=bounce=kmh=0;mode=state;dist=lane=xpos=bend=frames=passed=0;speed=7;
 for(int i=0;i<5;i++)spawn(traffic+i,540+i*420);
}
static void beginRun(void){
 reset(COUNTDOWN);
 startFrame=0;cueSamples=4410;
}
static void advanceStart(int ticks){
 int before=startFrame/SECOND;
 startFrame=min(START_FRAME,startFrame+ticks);
 if(startFrame==START_FRAME)mode=PLAY;
 if(startFrame/SECOND!=before)cueSamples=mode==PLAY?8820:4410;
}
static void startSignal(void){
 static const char digits[][3]={"3","2","1","GO"};
 int beat=startFrame/SECOND,t=startFrame%SECOND;
 int scale=8+max(0,8-t),y=108-7*scale/2-max(0,t-18)*3;
 int color=beat==3?ICE:GOLD;
 label(237,y-3,scale,digits[beat],INK,3);
 label(243,y-3,scale,digits[beat],INK,3);
 label(240,y+4,scale,digits[beat],INK,3);
 label(240,y,scale,digits[beat],color,2);
}
static void step(int move){
 lane=max(-1,min(1,lane+move));
 int delta=max(-20,min(20,lane*128-xpos));
 xpos+=delta;
 steer+=max(-16,min(16,delta*2-steer));
 if(mode!=PLAY)return;
 if(startFrame>=START_FRAME&&++startFrame==4*SECOND)startFrame=-1;
 frames++;speed=min(16,7+dist/1800);dist+=speed;
 int target=speed*108/10;
 kmh+=min(3,target-kmh);
 static const signed char shock[]={0,-2,-4,-1,2,3,1,-1,-1,0};
 int phase=dist%672;
 bounce=dist>=672&&phase<100?shock[phase/10]:0;
 int v=dist%6400,tri=1600-absval(v%3200-1600);
 int b=min(100,max(0,(tri-320)/10));
 bend=(v<3200?1:-1)*b*b*(300-2*b)/20000;
 for(int i=0;i<5;i++){
 Row *r=traffic+i;r->z-=speed;
 if(r->z<55&&r->z> -51)for(int j=0;j<3;j++)
 if((r->mask&(1<<j))&&absval(xpos-(j-1)*128)<74)beginCrash();
 if(r->z< -75){spawn(r,r->z+2100);passed++;}
 }
 if(mode==CRASH)best=max(best,dist/10);
}
enum { CANCEL_X=86, QUIT_X=250, CHOICE_Y=171, CHOICE_W=144, CHOICE_H=37 };
static int previousMode;
static int prompting(void){return mode==QUIT_PROMPT||mode==END_PROMPT;}
static void ask(int prompt){
 previousMode=mode;
 mode=prompt;
}
static int answer(int confirm){
 if(!confirm)mode=previousMode;
 else if(mode==QUIT_PROMPT)return 1;
 else reset(MENU);
 return 0;
}
static void drawPrompt(void){
 int end=mode==END_PROMPT;
 box(61,106,364,124,0x080810);
 box(58,100,364,124,INK);box(58,100,364,4,PINK);
 if(end){
  label(240,114,3,TR("END THIS RUN?","ZAKOŃCZYĆ PRÓBĘ?"),WHITE,1);
  label(240,146,2,TR("SCORE WILL NOT BE SAVED","WYNIK NIE ZOSTANIE ZAPISANY"),GOLD,0);
 }else label(240,121,3,TR("QUIT SUNSET RUN?","ZAKOŃCZYĆ GRĘ?"),WHITE,1);
 box(CANCEL_X,CHOICE_Y,CHOICE_W,CHOICE_H,ICE);
 box(QUIT_X,CHOICE_Y,CHOICE_W,CHOICE_H,PINK);
 label(CANCEL_X+72,178,2,TR("CANCEL","ANULUJ"),INK,0);
 label(QUIT_X+72,178,2,end?TR("END RUN","ZAKOŃCZ"):TR("QUIT","WYJDŹ"),INK,0);
 label(CANCEL_X+72,197,1,"ESC",INK,0);
 label(QUIT_X+72,197,1,"RETURN",INK,0);
}
enum { INTRO_END=78, INTRO_EXIT=INTRO_END-PANEL_TICKS/2 };
static int slideDistance(int t){
 int n=PANEL_TICKS;
 return H*t*t*(3*n-2*t)/(n*n*n);
}
static void renderWorld(void);
static void menuBackground(void){
 int saved=mode;
 mode=MENU;renderWorld();mode=saved;
}
static void render(void){
 if(prompting()){drawPrompt();return;}
 if(panel()){
  if(slide<PANEL_TICKS)menuBackground();
  offsetY=H-slideDistance(slide);
  if(mode==SETTINGS)settingsPage();else licensePage();
  offsetY=0;return;
 }
 if(mode==INTRO){
  if(frames>INTRO_EXIT){
   menuBackground();
   offsetY=-slideDistance(2*(frames-INTRO_EXIT));
  }
  intro();offsetY=0;return;
 }
 renderWorld();
}
static void renderWorld(void){
 static const int paint[]={0xff4356,0xffae2e,0x9572ff,0xeee1ca};
 if(cockpitView()){offsetY=bounce; if(bounce>0)box(0,-bounce,W,bounce,blend(0x342055,0x12204c,winterWeight()));}
 scene();
 for(int i=4;i>=0;i--){
 Row r=traffic[(passed+i)%5];int a=proj(r.z);
 for(int j=0;j<3;j++)if(r.mask&(1<<j))
 car(center(a)+(j-1)*128*a/164,roadY(a),82*a/164,paint[(r.color+j)%4]);
 }
 offsetY=0;
 if(season&&snowOn)snowfall(mode==MENU?preview/4:frames+((mode==CRASH||mode==GAME_OVER)?crashFrame:0));
 if(mode==CRASH||mode==GAME_OVER){
  wreck();
  if(mode==GAME_OVER)results();
  return;
 }
 if(cockpitView())cockpit();
 else{
  groundShadow(240+xpos,0);
  wagon(240+xpos,280+(mode==MENU?bounce:bounce/2),mode==MENU?0:steer/3);
 }
 if(mode==MENU){
 box(0,0,W,5,INK);
 label(240,26,6,"SUNSET RUN",INK,2);label(240,21,6,"SUNSET RUN",blend(GOLD,0xe6ffff,winterWeight()),2);
 box(104,132,272,42,INK);box(104,171,272,3,PINK);
 label(240,143,3,TR("SPACE TO GO","SPACJA - START"),ICE,0);
 }else{
 box(8,8,120,43,INK);label(68,14,1,TR("DISTANCE","DYSTANS"),ICE,0);number(68,28,dist/10,2);
 box(352,8,120,43,INK);label(412,14,1,TR("BEST","REKORD"),GOLD,0);number(412,28,max(best,dist/10),2);
 if(mode==PAUSE){
 box(89,95,302,91,INK);box(89,95,302,4,ICE);
 label(240,111,4,TR("PAUSED","PAUZA"),ICE,1);
 label(240,155,2,TR("SPACE TO RESUME","SPACJA - WZNÓW"),WHITE,0);
 }}
 if(startFrame>=0&&(mode==COUNTDOWN||mode==PLAY)){startSignal();return;}
 if(mode==PLAY||(cockpitView()&&mode==PAUSE))return;
 box(0,292,W,28,INK);
 if(mode==MENU){
  menuButtons();
  return;
 }
 label(240,300,2,TR("< > MOVE  C CAM  P PAUSE  Q QUIT","<> RUCH C KAMERA P PAUZA Q WYJDŹ"),WHITE,0);
}
static void input(int left,int right,int start,int pause,int esc){
 if(esc){
  if(mode==PLAY||mode==PAUSE||mode==COUNTDOWN)ask(END_PROMPT);
  else reset(MENU);
  return;
 }
 if(mode==CRASH||mode==COUNTDOWN)return;
 if(start){
 if(mode==MENU||mode==GAME_OVER){beginRun();return;}
 mode=mode==PLAY?PAUSE:PLAY;return;
 }
 if(pause&&(mode==PLAY||mode==PAUSE)){mode=mode==PLAY?PAUSE:PLAY;return;}
 if(mode==PLAY)step(right-left);
}
