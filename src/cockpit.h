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
 int light=model==MIRLO;
 disc(x,y,20,model==AUREN?0xd3ad75:0xbfbcb5);disc(x,y,19,0x535058);
 disc(x,y,18,light?0xe3e1d8:0x0f1014);
 for(int i=-22;i<=22;i+=2){
  int u=sine(i),v=sine(i+16);
  for(int j=i%4?16:14;j<=17;j++)
   box(x+j*u/100,y-j*v/100,1,2,i>14&&limit==7000?PINK:light?INK:WHITE);
 }
 // Small coolant and fuel arcs in the lower parts of the dials.
 for(int i=-8;i<=8;i+=2)
  box(x+sine(i)*7/100,y+13-sine(i+16)*6/100,1,2,light?INK:0xd1c9be);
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
static void instruments(int y){
 for(int i=-78;i<=78;i++){
  int h=74-i*i/210;
  box(158+i,y-89+i*i/210,1,h,0x131318);
  box(158+i,y-89+i*i/210,1,3,0x69616a);
 }
 gauge(119,y-43,kmh*30,7000);
 if(model==SOLVIA){
  disc(197,y-43,20,0xced1d9);disc(197,y-43,19,0x10121b);
 }else gauge(197,y-43,kmh,250);
 if(model==MIRLO){
  box(140,y-61,37,35,0x262832);
  box(141,y-59,35,31,0xfc952b);
 }else if(model==SOLVIA){
  for(int j=-18;j<=18;j++){
   int w=28-j*j/34;
   box(158-w,y-44+j,2*w+1,1,0xced1d9);
   box(161-w,y-44+j,2*w-5,1,0x141627);
  }
  // Slim fuel gauge inside the right pod.
  for(int j=0;j<8;j++)box(191,y-33-j*3,12,2,j==0?PINK:j<6?WHITE:0x414153);
 }else if(model==AUREN){
  box(138,y-63,41,39,0xd3ad75);
  box(139,y-62,39,37,0x122931);
 }else{
  box(140,y-61,37,35,0x050608);
  box(141,y-59,35,31,0x492b18);
 }
 int ink=model==NOCTRA?0xffb451:model==MIRLO?0x301e1a:model==SOLVIA?WHITE:ICE;
 char t[4];
 t[0]=kmh>=100?'0'+kmh/100:' ';
 t[1]=kmh>=10?'0'+kmh/10%10:' ';
 t[2]='0'+kmh%10;t[3]=0;
 label(158,y-55,2,t+(kmh<100)+(kmh<10),ink,0);
 label(158,y-37,1,"KM/H",ink,0);
}
#include "dashboards.h"
static void cockpit(void){
 int y=294-bounce/2;
 for(int i=0;i<38;i++){
  box(i,0,1,195-i*5,INK);box(479-i,0,1,195-i*5,INK);
  box(i,0,1,155-i*5,0x39343e);box(479-i,0,1,155-i*5,0x39343e);
 }
 dashboard(y);
 instruments(y);
 int leather=model==AUREN?0x442729:model==MIRLO?0x202633:0x090a19;
 int accent=model==AUREN?0xd3ad75:model==SOLVIA?0xff2943:model==MIRLO?0x91accc:0x68636a;
 // Draw the rim, then rotate the stripe, spokes and grips together.
 for(int i=0,outer=91,inner=78;i<=91;i++){
  while(outer*outer+i*i>91*91)outer--;
  while(inner>0&&inner*inner+i*i>74*74)inner--;
  for(int d=-1;d<=1;d+=2){
   int x=158+d*inner;
   box(d<0?158-outer:x,y-i,outer-inner+1,1,leather);
   box(158+d*(outer-4),y-i,3,1,model==AUREN?0xa05e38:0x48415b);
   if(i<30)box(d<0?158-outer:x,y+i,outer-inner+1,1,leather);
  }
 }
 int turn=max(-4,min(4,steer/10+bend/20));
 for(int i=78;i<=91;i++)box(155+sine(turn)*i/100,y-i*sine(turn+16)/100,6,2,accent);
 for(int d=-1;d<=1;d+=2){
  int ang=d*13+turn,dx=sine(ang),dy=sine(ang+16);
  int x=158+82*dx/100,v=y-82*dy/100;
  for(int i=20;i<80;i++){
   int u=158+i*dx/100,t=y-i*dy/100;
   box(u-4,t-5,10,11,0x39363a);box(u-3,t-5,7,2,0x858183);
  }
  if(model!=NOCTRA){
   for(int i=23;i<55;i++){
    int u=158+i*dx/100,t=y-i*dy/100;
    box(u-2,t-6,5,14,accent);box(u-2,t-4,5,10,leather);
   }
   for(int i=34;i<=46;i+=12)disc(158+i*dx/100,y-i*dy/100,2,WHITE);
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
 if(model==AUREN){
  for(int j=-10;j<=30;j++){
   int w=34-j*j/52;
   box(158-w,y+j,2*w+1,1,leather);
   if(j>=-7)box(162-w,y+j,2*w-7,1,j<-5?accent:0x63403a);
  }
  label(158,y+4,2,"GT",accent,1);
  return;
 }
 disc(158,y+9,25,leather);
 if(model!=NOCTRA)disc(158,y+9,21,accent);
 disc(158,y+9,19,0x28262c);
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
