static const char temperatures[][3]={"21","-5","38","12","18","24","16"};
// Fixed-point dial and wheel. One quarter turn is 16 steps.
static int sine(int n){
 static const int q[]={0,10,20,29,38,47,56,63,71,77,83,88,92,96,98,100,100};
 n=(n+128)%64;
 int a=n%32;
 return (n>=32?-1:1)*q[a>16?32-a:a];
}
static void disc(int x,int y,int r,int color){
 for(int i=0,w=r;i<=r;i++){
  while(w*w+i*i>r*r)w--;
  box(x-w,y+i,2*w+1,1,color);
  if(i)box(x-w,y-i,2*w+1,1,color);
 }
}
static void gauge(int x,int y,int value,int limit){
 disc(x,y,20,0xbfbcb5);disc(x,y,19,0x535058);disc(x,y,18,0x0f1014);
 for(int i=-22;i<=22;i+=2){
  int u=sine(i),v=sine(i+16);
  for(int j=i%4?16:14;j<=17;j++)
   box(x+j*u/100,y-j*v/100,1,2,i>14&&limit==7000?PINK:WHITE);
 }
 // Small coolant and fuel arcs in the lower parts of the dials.
 for(int i=-8;i<=8;i+=2)
  box(x+sine(i)*7/100,y+13-sine(i+16)*6/100,1,2,0xd1c9be);
 box(x,y+9,1,5,0xf34a32);
 int a=value*44/limit-22;
 for(int j=0;j<=15;j++)box(x+j*sine(a)/100,y-j*sine(a+16)/100,2,2,0xff4829);
 disc(x,y,2,0xe5ddd7);
}
static void vent(int x,int y,int w){
 box(x-w/2-2,y-2,w+4,24,0x767579);
 box(x-w/2,y,w,20,0x101015);
 for(int i=1;i<5;i++)box(x-w/2+2,y+i*4,w-4,2,0x4c494d);
 box(x-6,y+9,12,4,0xbdb9b2);
}
static void console(int y){
 const int amber=0xffa646,trim=0xb3ada3;
 // Recessed radio, time and outside temperature display.
 for(int i=0;i<20;i++)box(282-i,y-102+i,114+2*i,2,0x26242a);
 box(283,y-97,112,15,0x0b0b11);
 label(307,y-93,1,"FM 98.6",amber,0);
 label(352,y-93,1,"19:23",amber,0);
 label(380,y-93,1,temperatures[route],amber,0);disc(388,y-93,1,amber);
 for(int i=0;i<110;i++){
  int x=262+i/9,w=155-2*(i/9);
  box(x,y-80+i,w,1,trim);
  box(x+3,y-80+i,w-6,1,0x656369);
  if(i%3==0)for(int j=5+i%2;j<w-4;j+=4)box(x+j,y-80+i,2,1,0x49474b);
 }
 vent(304,y-76,62);vent(374,y-76,62);
 // Automatic climate control with central temperature LCD.
 int cy=y-28;
 for(int d=-1;d<=1;d+=2){
  int x=339+d*47;
  disc(x,cy,19,trim);disc(x,cy,18,0x202126);
  box(x-17,cy,35,1,0x767579);box(x,cy-17,1,35,0x767579);
  if(d<0){
   label(x-7,cy-10,1,"AC",WHITE,0);
   box(x+4,cy-10,9,6,0xcac8c0);box(x+5,cy-9,7,4,0x202126);
   for(int i=0;i<3;i++)box(x+6+2*i,cy-8,1,6,WHITE);
   box(x-11,cy+4,8,6,0xcac8c0);box(x-10,cy+5,6,4,0x202126);
   box(x+4,cy+5,8,1,WHITE);box(x+5,cy+7,6,1,WHITE);box(x+6,cy+9,4,1,WHITE);
  }else{
   box(x-11,cy-7,7,1,WHITE);box(x-8,cy-10,1,7,WHITE);
   box(x-11,cy+7,7,1,WHITE);
   for(int j=-1;j<=1;j+=2){
    disc(x+6,cy+j*7-3,1,WHITE);box(x+5,cy+j*7,3,4,WHITE);
    box(x+9,cy+j*7,4,1,WHITE);
   }
  }
 }
 disc(339,cy,24,trim);disc(339,cy,22,0x16171b);
 label(339,cy-16,1,"AUTO",WHITE,0);
 box(319,cy-7,41,15,0x57381b);
 label(336,cy-3,1,"21.0",amber,0);disc(350,cy-3,1,amber);
 box(326,cy+12,10,2,0x59adff);box(342,cy+12,10,2,0xff4937);
 box(346,cy+10,2,6,0xff4937);
 // Factory radio below climate unit.
 box(278,y-1,123,30,0x18181e);box(296,y+2,87,3,0x060609);
 for(int i=0;i<6;i++)box(298+14*i,y+9,12,5,0x575559);
 for(int d=-1;d<=1;d+=2){
  disc(339+d*52,y+12,7,trim);disc(339+d*52,y+12,6,0x27272c);
 }
 box(300,y+18,79,2,0x818082);
}
static void instruments(int y){
 for(int i=-78;i<=78;i++){
  int h=74-i*i/210;
  box(158+i,y-89+i*i/210,1,h,0x131318);
  box(158+i,y-89+i*i/210,1,3,0x69616a);
 }
 gauge(119,y-43,kmh*30,7000);gauge(197,y-43,kmh,250);
 char t[4];
 t[0]=kmh>=100?'0'+kmh/100:' ';
 t[1]=kmh>=10?'0'+kmh/10%10:' ';
 t[2]='0'+kmh%10;t[3]=0;
 box(140,y-61,37,35,0x050608);
 box(141,y-59,35,31,0x492b18);
 label(158,y-55,2,t+(kmh<100)+(kmh<10),0xffb451,0);
 label(158,y-37,1,"KM/H",0xffb451,0);
}
static void cockpit(void){
 int y=294-bounce/2;
 for(int i=0;i<38;i++){
  box(i,0,1,195-i*5,INK);box(479-i,0,1,195-i*5,INK);
  box(i,0,1,155-i*5,0x39343e);box(479-i,0,1,155-i*5,0x39343e);
 }
 // Black bonnet, curved dash pad and passenger trim.
 for(int x=0;x<W;x++){
  int a=absval(x-240),top=y-99+a*a/3200;
  box(x,top,1,140,0x17161c);box(x,top,1,2,0x8e7080);
  box(x,top+3,1,6,0x0b0b11);box(x,top+9,1,21,0x4d4851);
  box(x,top+30,1,10,0x35323b);box(x,top+40,1,2,0xa69b95);
  box(x,top+43,1,27,0x252229);
 }
 vent(32,y-49,42);
 console(y);
 instruments(y);
 // Draw the rim, then rotate the stripe, spokes and grips together.
 for(int i=0,outer=91,inner=78;i<=91;i++){
  while(outer*outer+i*i>91*91)outer--;
  while(inner>0&&inner*inner+i*i>74*74)inner--;
  for(int d=-1;d<=1;d+=2){
   int x=158+d*inner;
   box(d<0?158-outer:x,y-i,outer-inner+1,1,0x090a19);
   box(158+d*(outer-4),y-i,3,1,0x48415b);
   if(i<30)box(d<0?158-outer:x,y+i,outer-inner+1,1,0x090a19);
  }
 }
 int turn=max(-4,min(4,steer/10+bend/20));
 for(int i=78;i<=91;i++)box(155+sine(turn)*i/100,y-i*sine(turn+16)/100,6,2,0x68636a);
 for(int d=-1;d<=1;d+=2){
  int ang=d*13+turn,dx=sine(ang),dy=sine(ang+16);
  int x=158+82*dx/100,v=y-82*dy/100;
  for(int i=20;i<80;i++){
   int u=158+i*dx/100,t=y-i*dy/100;
   box(u-4,t-5,10,11,0x39363a);box(u-3,t-5,7,2,0x858183);
  }
  for(int i=0;i<=H-v;i++){
   int u=x+d*i/2;
   box(u-14,v+i,29,1,0x090a19);
   box(u-11,v+i,23,1,i<18?0xb95749:i<22?ICE:0x364355);
   box(u-d*9-2,v+i,5,1,i<18?0xf28b5b:0x17728e);
  }
  disc(x,v,15,0x321732);disc(x,v,13,0xe77850);
  for(int j=0;j<4;j++){
   int u=x+d*(j-2),t=v-12+j*5;
   box(u-9,t,19,4,0xffac71);box(u-8,t,15,1,0xffda97);
  }
  disc(x-10*d,v+1,6,0xb95749);disc(x-10*d,v-1,5,0xffbd80);
 }
 disc(158,y+9,25,0x090a19);disc(158,y+9,19,0x28262c);
 for(int j=-9;j<=9;j++){
  int w=6-absval(j)*2/3;
  box(158-w,y+8+j,w*2+1,1,0xddd8d2);
  if(w>2)box(160-w,y+8+j,w*2-3,1,0x16151a);
 }
}
#include "license.h"
static void intro(void){
 box(0,0,W,H,INK);
 int t=min(24,frames),fall=(24-t)*(24-t);
 for(int j=-64,w=0;j<64;j++){
  while(w*w+j*j<4096)w++;
  while(w*w+j*j>4096)w--;
  if(j<0||j%9<6)box(240-w,119+j+fall/5,2*w+1,1,j< -24?GOLD:j<0?0xff944f:PINK);
 }
 box(0,180,W,110,INK);
 for(int i=-6;i<=6;i++)for(int j=0;j<83;j++)
  box(240+i*(14+j),181+j,2,1,0x492550);
 for(int i=0;i<6;i++)box(0,181+(i*i*3+frames%9),W,1,0x492550);
 int x=240-fall;
 box(x-202,121,404,58,INK);
 label(x,135,6,"SUNSET RUN",PINK,2);label(x,130,6,"SUNSET RUN",WHITE,2);
 int w=min(191,max(0,(frames-20)*12));
 box(240-w,181,2*w,3,ICE);
 label(240,276,2,"Copyright © 2026 Kruszoneq",GOLD,0);
 label(240,301,1,TR("VERSION " GAME_VERSION "  -  MIT LICENSE","WERSJA " GAME_VERSION "  -  LICENCJA MIT"),ICE,0);
}

static void licensePage(void){
 box(0,0,W,H,INK);
 box(0,0,W,3,ICE);
 label(52,16,1,TR("VERSION " GAME_VERSION,"WERSJA " GAME_VERSION),GOLD,0);
 label(240,13,2,TR("MIT LICENSE","LICENCJA MIT"),ICE,0);
 backButton();
 label(240,35,1,TR("AUTHOR AND COPYRIGHT HOLDER","AUTOR I WŁAŚCICIEL PRAW AUTORSKICH"),WHITE,0);
 label(240,48,2,copyrightLine,GOLD,0);
 if(polish){
  for(unsigned i=0;i<sizeof(polishTerms)/sizeof(polishTerms[0]);i++)
   label(240,74+i*11,1,polishTerms[i],WHITE,0);
  label(240,304,1,"NIEOFICJALNE TŁUMACZENIE LICENCJI MIT Z JĘZYKA ANGIELSKIEGO",ICE,0);
  return;
 }
 for(unsigned i=0;i<sizeof(terms)/sizeof(terms[0]);i++)
  label(240,74+i*12,1,terms[i],WHITE,0);
}
