// Replay the same wagon artwork at rotated angles without floating point.
enum { ROLL_FRAMES=32, CRASH_FRAMES=82, RETRY_X=115, RETRY_Y=155, RETRY_W=250, RETRY_H=35 };
static int crashFrame;
static Pixel sprite[76*108];

static void beginCrash(void){
 mode=CRASH;crashFrame=0;driver=0;
 Pixel *screen=pixels;
 int stride=pitch;
 pixels=sprite;pitch=108;
 wagon(54,74);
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

static void wreck(void){
 static const int sine[]={0,25,50,74,98,121,142,162,181,198,213,226,237,245,251,255,256};
 int t=min(crashFrame,ROLL_FRAMES),dir=xpos>0?-1:1;
 int s=dir*sine[min(t,32-t)],c=t<=16?sine[16-t]:-sine[t-16];
 int x=240+xpos+dir*(t*3+min(12,crashFrame-t));
 int lift=t*(32-t)*3/8;
 int after=crashFrame-t;
 if(after<10)lift+=after*(10-after)/2;
 int y=242-lift;
 box(x-53+lift/4,275,106-lift/2,7,INK);
 if(after>0)smoke(x-dir*28,y-8,after);
 for(int j=-66;j<=66;j++){
  for(int i=-66;i<=66;i++){
   int u=54+((c*i+s*j)>>8),v=37+((c*j-s*i)>>8);
   if((unsigned)u<108&&(unsigned)v<76&&sprite[v*108+u])
    pixels[(y+j)*pitch+x+i]=sprite[v*108+u];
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
