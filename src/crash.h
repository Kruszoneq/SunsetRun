enum { ROLL_FRAMES=32, CRASH_FRAMES=82, RETRY_X=115, RETRY_Y=155, RETRY_W=250, RETRY_H=35 };
static int crashFrame;

static void beginCrash(void){
 mode=CRASH;crashFrame=0;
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
 static const int rollSin[]={0,13,25,38,50,62,74,86,98,109,121,132,142,152,162,172,181,190,198,206,213,220,226,231,237,241,245,248,251,253,255,256,256,256,255,253};
 int t=min(crashFrame,ROLL_FRAMES),dir=xpos>0?-1:1;
 int after=crashFrame-t;
 // Rock past the balance point at impact and settle onto the side.
 static const int rock[]={0,2,3,2,1,0,-1,-1,0};
 int angle=t+rock[min(after,8)];
 int s=dir*rollSin[angle],c=angle<=32?rollSin[32-angle]:-rollSin[angle-32];
 int x=240+xpos+dir*(t*3+min(12,after));
 int lift=t*(32-t)*3/8;
 if(after<10)lift+=after*(10-after)/2;
 int y=238-lift-19*t/32;
 int yaw=dir*(t*t/120+min(8,after)/4);
 int reach=absval(sine(yaw));
 groundShadow(x,lift);
 for(int i=-reach;i<=reach;i++)box(x+dir*i,276-(reach+i)/5,2,5,INK);
 if(after>0)smoke(x+dir*reach,y-30,after);
 vehicle(model,finishes[model],x,y,16,-yaw,-s*100/256,c*100/256,6+t/2);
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
