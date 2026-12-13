// Replay the same wagon artwork at rotated angles without floating point.
enum { ROLL_FRAMES=32, CRASH_FRAMES=82, RETRY_X=115, RETRY_Y=155, RETRY_W=250, RETRY_H=35 };
static int crashFrame;
static Pixel sprite[76*108];

static void beginCrash(void){
 mode=CRASH;crashFrame=0;
 Pixel *screen=pixels;
 int stride=pitch;
 pixels=sprite;pitch=108;
 wagon(54,74,0);
 pixels=screen;pitch=stride;
}

static void advanceCrash(int ticks){
 crashFrame=min(CRASH_FRAMES,crashFrame+ticks);
 if(crashFrame==CRASH_FRAMES)mode=GAME_OVER;
}

static void smoke(int x,int y,int t){
 for(int i=0;i<9;i++){
  int age=t-i*5;
  if(age<0||age>=45)continue;
  int r=4+age/3;
  int cx=x+age/2+(i%3-1)*7,cy=y-age*2;
  for(int j=-r;j<=r;j++){
   int w=r-max(0,absval(j)-r/2);
   int color=age>34?0xb7a2ae:j< -r/2?0xa293a6:j<r/2?0x756780:0x51465f;
   box(cx-w,cy+j,2*w,1,color);
  }
 }
}

// Project both the tailgate and body slices in the same camera space.
// Q8 factors describe the horizontal foreshortening and rise of the roof edge.
typedef struct { int width,rise,dir; } Projection;
static Projection projection(int length,int dir){
 int yaw=min(255,length*256/140);
 int width=256;
 while(width*width+yaw*yaw>256*256)width--;
 return (Projection){width,yaw/4,dir};
}
static void bodyPixel(Projection p,int cx,int cy,int scale,int h,int v,int col){
 int depth=p.dir*h;
 int size=scale-depth/3;
 box(cx+(h*p.width*size>>16),cy+(((v*256-depth*p.rise)*size)>>16),2,2,col);
}

// Sweep the body from nose to tail, narrowing each slice with depth.
static void chassis(int x,int y,int dir,int length,int s,int c,Projection p){
 for(int z=length;z>0;z--){
  int depth=z*128/length;
  int cx=x-dir*z,cy=y-z/5,scale=256-z/3;
  int axle=min(absval(depth-20),absval(depth-105));
  int floor=depth>117?22:29;
  int roof=depth<78?-34:-34+min(35,(depth-78)*2);
  // Upper flank, window pillars and the bonnet.
  for(int v=roof;v<=floor;v++){
   int u=-dir*(44-max(0,-v-5)/4);
   int col=v==roof?0x91899a:v< -6?0x322d43:0x15141d;
   if(v< -7&&v>roof+3&&depth<88){
    col=depth%28<4?0x090916:v< -19?0x645674:0x433d56;
   }
   if(v== -5||v==21)col=0x625766;
   bodyPixel(p,cx,cy,scale,(c*u-s*v)>>8,(s*u+c*v)>>8,col);
  }
  // Sills, axle beams, exhaust and four treaded tyres.
  for(int u=-44;u<=44;u++){
   int a=absval(u),v=floor;
   int col=a>40?0x615965:a>37?0x171421:0x272533;
   if(a<36&&depth%17<2)col=0x373342;
   if(axle<4)col=axle==3?0x716979:0x131320;
   if(absval(u-10)<3)col=u==9?0xa9a3a0:0x756970;
   if(depth>82&&depth<113&&a<22)col=a%5?0x383342:0x514b59;
   if(a>=27&&a<=41&&axle<13){
    v=38-axle*axle/14;
    col=a==27||a==41?0x494353:a%5==0||depth%4==0?0x211e2c:0x080811;
   }
   bodyPixel(p,cx,cy,scale,(c*u-s*v)>>8,(s*u+c*v)>>8,col);
  }
 }
}

static void wreck(void){
 static const int sine[]={0,13,25,38,50,62,74,86,98,109,121,132,142,152,162,172,181,190,198,206,213,220,226,231,237,241,245,248,251,253,255,256,256,256,255,253};
 int t=min(crashFrame,ROLL_FRAMES),dir=xpos>0?-1:1;
 int after=crashFrame-t;
 // Rock past the balance point at impact and settle onto the side.
 static const int rock[]={0,2,3,2,1,0,-1,-1,0};
 int angle=t+rock[min(after,8)];
 int s=dir*sine[angle],c=angle<=32?sine[32-angle]:-sine[angle-32];
 int x=240+xpos+dir*(t*3+min(12,after));
 int length=t*t/10+min(10,after);
 int lift=t*(32-t)*3/8;
 if(after<10)lift+=after*(10-after)/2;
 Projection p=projection(length,dir);
 int y=243-lift-9*t/32-36*p.rise/256;
 int edge=30*p.width/256;
 // The ground contact line follows the projected width of the tailgate.
 int radius=(53-lift/4)*p.width/256;
 for(int i=-radius;i<=radius;i++){
  int height=3-3*i*i/(radius*radius);
  box(x+dir*i,279-height-(i+edge)*p.rise/256,1,2*height+1,INK);
 }
 for(int z=1;z<=length;z++)
  box(x-dir*(edge+z),277-z/4,2,6,INK);
 if(after>0)smoke(x-dir*length,y-30,after);
 chassis(x,y,dir,length,s,c,p);
 // Invert the projection once per column before sampling the rear artwork.
 for(int i=-66;i<=66;i++){
  int h=i*65536/(p.width+p.dir*i/3);
  if(absval(h)>66*256)continue;
  int scale=256+p.dir*h/768;
  int skew=p.dir*h*p.rise/256;
  for(int j=-66;j<=66;j++){
   int v=j*scale+skew;
   int u=54+((c*h+s*v+32768)>>16),row=37+((c*v-s*h+32768)>>16);
   if(t>=30&&v>46*256)continue;
   if((unsigned)u<108&&(unsigned)row<76&&sprite[row*108+u])
    pixels[(y+j)*pitch+x+i]=sprite[row*108+u];
  }
 }
 if(after>0&&after<14)for(int i=0;i<7;i++)
  box(x-dir*(30+after*(i+2)),279-after*(14-after)*(i%3+1)/6,5,2,i%2?GOLD:PINK);
}

static void results(void){
 box(72,49,336,163,INK);box(72,49,336,4,PINK);
 label(240,65,4,TR("GAME OVER","KONIEC GRY"),PINK,1);
 label(240,104,1,TR("DISTANCE","DYSTANS"),ICE,0);
 number(240,121,dist/10,3);
 box(RETRY_X,RETRY_Y,RETRY_W,RETRY_H,GOLD);
 label(240,165,2,TR("PLAY AGAIN","ZAGRAJ PONOWNIE"),INK,0);
 label(240,197,1,TR("SPACE OR RETURN","SPACJA LUB RETURN"),WHITE,0);
}
