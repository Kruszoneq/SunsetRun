// Centre stacks share the same mounting point relative to the wheel.
static void roundVent(int x,int y,int trim){
 disc(x,y,20,0x15151f);disc(x,y,18,trim);disc(x,y,15,0x10121b);
 for(int j=-10;j<=10;j+=5){
  int w=14-j*j/24;
  box(x-w,y+j,2*w,2,0x545562);
 }
 box(x-6,y-2,13,4,trim);
}
static void climateKnobs(int y,int spacing,int radius,int trim){
 for(int i=-1;i<=1;i++){
  int x=344+i*spacing;
  disc(x,y,radius,trim);disc(x,y,radius-2,0x12141d);
  for(int j=-10;j<=10;j+=2){
   int r=radius-4;
   box(x+r*sine(j)/100,y-r*sine(j+16)/100,2,2,i!=-1?WHITE:j<0?0x55aaff:0xff4433);
  }
  disc(x,y,radius-6,0x494958);
  for(int j=1;j<radius-5;j++)box(x+j*i/2,y-j,2,2,WHITE);
 }
}
static void radioStrip(int y,int ink){
 label(310,y,1,"FM 98.6",ink,0);
 label(354,y,1,"19:23",ink,0);
 label(382,y,1,temperatures[route],ink,0);disc(390,y,1,ink);
}
static void noctraConsole(int y){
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
static void mirloConsole(int y){
 const int silver=0xbec5ce;
 roundVent(32,y-43,silver);
 // Hooded amber display above the two central air outlets.
 for(int i=0;i<24;i++)box(288-i,y-101+i,113+2*i,1,i<3?0x707583:0x252836);
 box(286,y-95,117,15,0x42241b);radioStrip(y-91,0xffac37);
 for(int i=0;i<104;i++){
  int w=77-i/6;
  box(344-w,y-77+i,2*w+1,1,silver);
  box(348-w,y-77+i,2*w-7,1,0x525866);
 }
 vent(309,y-73,52);vent(379,y-73,52);
 box(338,y-70,13,15,0x272731);
 for(int i=0;i<5;i++)box(344-i,y-66+i,2*i+1,1,0xff382c);
 climateKnobs(y-26,41,17,silver);
 box(288,y-4,113,31,0x1c1f29);box(305,y,79,3,0x060609);
 for(int i=0;i<6;i++)box(307+i*13,y+9,10,5,0x828493);
 disc(299,y+11,7,silver);disc(390,y+11,7,silver);
}
static void solviaConsole(int y){
 const int ruby=0xe52a43;
 roundVent(32,y-45,ruby);
 // Gloss black surround, vertical vents and inset radio screen.
 for(int i=0;i<126;i++){
  int w=88-(i<12?(12-i)*(12-i)/6:i*i/520);
  box(344-w,y-100+i,2*w+1,1,ruby);
  box(347-w,y-100+i,2*w-5,1,i<4?0x878595:i<14?0x32313e:0x0b0b13);
 }
 for(int d=-1;d<=1;d+=2){
  int x=344+d*70;
  box(x-9,y-83,19,51,0xb6b8bf);box(x-7,y-81,15,47,0x11131b);
  for(int i=-4;i<=4;i+=4)box(x+i,y-79,2,43,0x535363);
  box(x-6,y-58,13,4,WHITE);
 }
 box(288,y-88,113,62,0x55515c);box(289,y-87,111,60,0x231e32);
 box(289,y-87,111,13,0x493450);
 label(305,y-84,1,"19:23",WHITE,0);
 label(383,y-84,1,temperatures[route],WHITE,0);disc(391,y-84,1,WHITE);
 for(int i=0;i<7;i++)box(296+i*4,y-49-(i*7%16),3,5+i*7%16,ruby);
 label(360,y-62,2,"98.6",WHITE,0);
 label(337,y-84,1,"FM",WHITE,0);
 box(289,y-40,111,2,ruby);
 label(307,y-35,1,"<<",WHITE,0);label(381,y-35,1,">>",WHITE,0);
 box(341,y-35,2,7,WHITE);box(346,y-35,2,7,WHITE);
 climateKnobs(y,40,16,0xd3cdd2);
}
static void aurenConsole(int y){
 const int brass=0xe6bf80;
 vent(32,y-49,42);
 // Inlaid clock between wide vents, with a turquoise tuner below.
 box(260,y-78,169,112,0x48282a);box(264,y-75,161,103,0x261d25);
 vent(297,y-69,50);vent(391,y-69,50);
 disc(344,y-59,20,brass);disc(344,y-59,18,0xffebc4);
 for(int i=0;i<12;i++)box(343+15*sine(i*64/12)/100,y-60-15*sine(16+i*64/12)/100,2,2,0x422420);
 for(int i=0;i<=12;i++)box(343+i,y-60+i,2,2,0x422420);
 for(int i=0;i<=8;i++)box(343-i,y-60+i,3,3,0x422420);
 disc(344,y-59,2,brass);
 box(270,y-35,149,32,brass);box(271,y-34,147,30,0x122931);
 radioStrip(y-29,ICE);
 for(int i=0;i<49;i++)box(296+i*2,y-17,1,i%4?4:8,0x7bcabc);
 box(355,y-19,2,12,0xff6034);
 for(int d=-1;d<=1;d+=2){
  disc(344+d*61,y-19,9,brass);disc(344+d*61,y-19,7,0x45323a);
 }
 for(int i=0;i<7;i++){
  int x=275+i*20;
  box(x,y+3,18,17,0x695155);box(x,y+3,18,2,brass);
  box(x+5,y+10,8,2,i==3?ICE:WHITE);
 }
}
static void dashboard(int y){
 int base=model==NOCTRA?0x17161c:model==AUREN?0xb48261:0x20212b;
 for(int x=0;x<W;x++){
  int a=absval(x-240),top=y-99+a*a/3200;
  box(x,top,1,140,base);
  if(model==NOCTRA){
   box(x,top,1,2,0x8e7080);
   box(x,top+3,1,6,0x0b0b11);box(x,top+9,1,21,0x4d4851);
   box(x,top+30,1,10,0x35323b);box(x,top+40,1,2,0xa69b95);
   box(x,top+43,1,27,0x252229);
   continue;
  }
  box(x,top,1,3,finishes[model]);box(x,top+3,1,6,0x101119);
  if(model==AUREN){
   box(x,top+9,1,24,0x523837);box(x,top+33,1,30,0xe6bf80);
   box(x,top+35,1,26,0x843d29);
   for(int j=0;j<4;j++)box(x,top+39+6*j+3*sine(x/3+j*5)/100,1,2,0xa85932);
   box(x,top+63,1,5,0x442729);
  }else if(model==MIRLO){
   box(x,top+9,1,29,0x444c5d);box(x,top+38,1,6,0xc0c7ce);
   box(x,top+44,1,48,0x737988);
  }else{
   int h=34+a*a/3300;
   box(x,top+9,1,h,0x363643);box(x,top+9+h,1,12,0x101119);
   box(x,top+18+h,1,3,0xe52a43);
  }
 }
 if(model==NOCTRA){vent(32,y-49,42);noctraConsole(y);}
 else if(model==MIRLO)mirloConsole(y);
 else if(model==SOLVIA)solviaConsole(y);
 else aurenConsole(y);
}
