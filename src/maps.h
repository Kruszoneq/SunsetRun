typedef struct {
 char en[12],pl[16];
 int sky,horizon,sun,far,near,field[2],road[2],curb,line,stripe;
} Map;
static const Map maps[MAP_COUNT]={
 [SUMMER]={"SUMMER","LATO",0x342055,0xffc97a,0xffef9c,0x903963,0x472453,
  {0x68264e,0x762c50},{0x393550,0x34304b},PINK,0xffba86,0xcac1d3},
 [WINTER]={"WINTER","ZIMA",0x12204c,0xe5faff,0xfffcf4,0x617daa,0x253859,
  {0xb7d2ef,0xd4eafa},{0x425573,0x394e69},0x448ec6,0xffd469,0xf0fcff},
 [DESERT]={"DESERT","PUSTYNIA",0x357db6,0xffe6a3,0xfff9cd,0xe69b60,0xb95638,
  {0xe49d51,0xf1b968},{0x895746,0x945f49},0xc47a41,0xffda83,0xfff0cc},
 [AUTUMN]={"AUTUMN","JESIEŃ",0x794769,0xffd986,0xffefa4,0xcf7043,0x85353a,
  {0xb74e23,0xcc6423},{0x493436,0x503b3c},0x743232,0xffce52,0xffe7b5},
 [CITY]={"CITY","MIASTO",0x0b1037,0x993baa,0xfda6fe,0x522677,0x211844,
  {0x40385a,0x373452},{0x201e3c,0x252343},0xea42be,0x59efff,0xe4caff},
 [HIGHWAY]={"HIGHWAY","AUTOSTRADA",0x15579f,0xbbefff,0xfffbe0,0x719fbb,0x456888,
  {0x659443,0x82aa4a},{0x404552,0x454b59},0x707785,0xffdb52,WHITE},
 [FOREST]={"FOREST","LAS",0x195257,0xe2ffd4,0xfffcd3,0x50957b,0x194f47,
  {0x28583b,0x346744},{0x384343,0x414d49},0x75654b,0xcbd6a3,0xf3ce71}
};
static void pine(int x,int y,int h,int shade,int light){
 box(x-h/32,y-h/3,1+h/16,h/3,0x402835);
 for(int j=2;j>=0;j--){
  int top=y-h+j*h/5;
  for(int i=0;i<2*h/5;i++){
   int w=i*(4+j)/10;
   box(x-w,top+i,2*w+1,1,shade);
   box(x-w,top+i,w+1,1,light);
  }
 }
}
static void skyline(int id){
 const Map *m=maps+id;
 static const int sunset[]={0x342055,0x522461,0x762966,0x962f68,0xb43768,0xdb4767,0xf75d68,0xff796a,0xff9167,0xffac69,0xffc97a};
 static const int frost[]={0x12204c,0x192f63,0x21417d,0x295696,0x376eae,0x4789bf,0x60a8d1,0x80c7e4,0xa5ddef,0xc3eafa,0xe5faff};
 for(int i=0;i<11;i++)box(0,i*10,W,10,id==SUMMER?sunset[i]:id==WINTER?frost[i]:blend(m->sky,m->horizon,i*256/10));
 int sun=mode==MENU?240:300+bend/3;
 if(id==SUMMER||id==WINTER){
  for(int j=-39,w=0;j<=32;j++){
   while(w*w+j*j<1521)w++;
   while(w*w+j*j>1521)w--;
   if(j<0||j%7<5)box(sun-w,(mode==MENU?107:72)+j,2*w+1,1,id==SUMMER&&j>=0?GOLD:m->sun);
  }
 }else disc(sun,mode==MAPS?74:60,id==DESERT?31:17,m->sun);
 if(id==DESERT){
  for(int i=0;i<8;i++){
   int x=i*76-36+bend/8,h=21+i*19%30;
   for(int j=0;j<h;j++){
    int w=7+i%3*3+j/9+max(0,j-h/2);
    box(x-w,110-h+j,w*2,1,m->near);
    box(x,110-h+j,w,1,j%12<3?0xffba68:m->far);
   }
  }
  return;
 }
 if(id==AUTUMN||id==FOREST||id==HIGHWAY){
  for(int i=-4;i<128;i++){
   int x=4*i+bend/8;
   int h=25+sine(i+9)/12+sine(i*3)/18;
   box(x,110-h,4,h,m->far);
   int t=14+sine(i*2)/15;
   box(x,110-t,4,t,m->near);
   if(id==FOREST&&i%2==0)pine(x,110,h,m->near,m->near);
   if(id==AUTUMN)disc(x,110-t,5,m->near);
  }
  return;
 }
 for(int i=-2;i<64;i++){
  int k=i+10,h=10+(k*37%23)+absval((k*3)%31-15),x=i*8+bend/8;
  box(x,110-h,8,h,m->far);
  int t=4+k*k*7%25;
  if(id==CITY)t+=k*23%42;
  box(x,110-t,7,t,m->near);
  if(id==WINTER)box(x,110-t,7,2,0xf4ffff);
  if(k%3==0)box(x+3,105-t,1,6,INK);
  for(int j=3;j<t;j+=5)box(x+2,110-j,2,1,id==CITY?ICE:0xff9865);
 }
}
static void roadside(int id,int x,int y,int d,int a,int n){
 int h=a/3,u=1+a/24;
 if(id==SUMMER||id==WINTER){
  if(n%3==0){
   box(x-h/12,y-h,h/6+1,h,INK);
   box(x-h/12,y-h+1,h/6+1,h/5+1,GOLD);
  }else if(id==WINTER)fir(x,y,a);
  else palm(x,y,d,a);
 }else if(id==DESERT){
  if(n%3==1){
   disc(x,y-u,2*u,0x984335);disc(x-u,y-2*u,u,0xd77942);
   return;
  }
  h=a*3/4;
  for(int j=-1;j<=1;j++){
   int v=x+j*4*u,top=y-h+(j+1)*u*2;
   if(j)box(min(x,v),y-h/3,5*u,2*u,0x24574a);
   box(v-u,top,2*u,y-top-(j?h/3:0),0x24574a);
   disc(v,top,u,0x24574a);box(v-u,top,u,h/3,0x71a44a);
  }
 }else if(id==AUTUMN){
  if(n%3==1){
   for(int j=0;j<3;j++){
    int v=x+(j-1)*3*u;
    box(v,y-4*u,3*u,4*u,0x8a4428);
    disc(v+u,y-3*u,2*u,0xffb837);
   }
   return;
  }
  box(x-u,y-a/2,2*u,a/2,0x542534);
  int leaf=n%2?0xef4820:0xff9324;
  disc(x,y-a/2,a/3,0x9e3023);
  disc(x-a/10,y-a*3/5,a/4,leaf);
  disc(x+a/8,y-a*3/5,a/5,leaf);
  disc(x-a/12,y-a*3/4,a/6,n%2?0xff8a26:0xffcf48);
 }else if(id==CITY){
  if(n%3==0){
   disc(x,y-3*u,3*u,0x15867a);disc(x-u,y-4*u,2*u,0x51d395);
   box(x-3*u,y-2*u,6*u,2*u,0x845394);
  }else{
   box(x-u/2,y-a,u,a,0x7879b2);
   box(x-(d>0?a/4:0),y-a,a/4+u,u,0x7879b2);
   box(x-d*a/5-2*u,y-a+u,4*u,u,ICE);
   box(x-u,y-a/2,2*u,6*u,PINK);
   box(x-u,y-a/2+u,2*u,u,WHITE);
  }
 }else if(id==HIGHWAY){
  if(n%3){
   disc(x,y-u,3*u,0x37634a);disc(x-u,y-2*u,2*u,0x569040);
   return;
  }
  disc(x,y-u,2*u,0x69705a);
  disc(x-u,y-u,u,0xa7ab83);
  disc(x+2*u,y-u/2,u,0x858975);
 }else{
  if(n%4==0)pine(x,y,a*5/4,0x103538,0x225948);
  else if(n%3)pine(x,y,a,0x0b3933,0x248250);
  else{
   for(int i=0;i<3;i++){
    int v=x+(i==2?0:i?2:-2)*u,b=y-(i==2?5:2)*u;
    disc(v,b,2*u,0x492f25);disc(v,b,u,0xe39c57);
   }
  }
 }
}
// The distance counter uses ten world units per metre.
enum { SIGN_INTERVAL=2000, SCENERY_STEP=125, VIEW_DEPTH=2100 };
static UInt sceneryHash(int position,int side,int id){
 // Use world coordinates so drawing another frame never advances the traffic RNG.
 UInt v=scenerySeed ^ ((UInt)(position%PREVIEW_LENGTH)*2654435761u);
 v^=(UInt)(id*2+(side>0)+1)*2246822519u;
 v=(v^(v>>16))*0x7feb352du;
 v=(v^(v>>15))*0x846ca68bu;
 return v^(v>>16);
}
static void highwaySign(int x,int y,int a){
 int u=1+a/24,h=a/3;
 box(x-u/2,y-a,u,a,0x424862);
 box(x-a/4,y-a,a/2,h,WHITE);
 box(x-a/4+1,y-a+1,a/2-2,h-2,0x1468ad);
 box(x-u/2,y-a+2*u,u,4*u,WHITE);
 for(int i=0;i<3*u;i++)box(x-i,y-a+u+i,2*i+1,1,WHITE);
}
static void verge(int road){
 // Small tufts in a separate layer behind the larger roadside objects.
 for(int base=(road+1100)/40*40;base>=0&&base>=road-100;base-=40){
  for(int d=-1;d<=1;d+=2){
   UInt r=sceneryHash(base,d,MAP_COUNT);
   int z=base+(int)(r%32)-road;
   if(z< -60)continue;
   int a=proj(z),y=roadY(a);
   int x=center(a)+d*a*(155+(int)((r>>8)%220))/100;
   if(x< -a/4||x>W+a/4)continue;
   int h=1+a*(5+(int)((r>>16)%6))/100,w=1+a/60;
   int c=r&1?0xabca55:0x9abb50;
   box(x-h,y-1,2*h,1,0x557c38);
   for(int j=0;j<h;j++){
    box(x-j/2,y-j,w,1,0x547d36);
    box(x+j/3,y-j,w,1,c);
    if(j<h*2/3)box(x+h/2+j/2,y-j,w,1,0xc3d765);
   }
   if((r>>24)%7==0)disc(x+h/3,y-h,w,0xffe98a);
  }
 }
}
static void scenery(int id,int road){
 if(id==HIGHWAY)verge(road);
 // Each side has its own jitter inside each interval, leaving at least 45 units
 // between consecutive objects. Draw the farthest intervals first.
 for(int base=(road+VIEW_DEPTH)/SCENERY_STEP*SCENERY_STEP;base>=road-60-SCENERY_STEP;base-=SCENERY_STEP){
  if(base<0)break;
  for(int d=-1;d<=1;d+=2){
   UInt r=sceneryHash(base,d,id);
   int sign=id==HIGHWAY&&d>0&&base>0&&base%SIGN_INTERVAL==0;
   int z=base-road+(sign?0:(int)(r%81));
   if(z< -60||z>VIEW_DEPTH)continue;
   int a=proj(z),y=roadY(a);
   if(sign){
    highwaySign(center(a)+a*151/100,y,a);
    continue;
   }
   int variant=(r>>8)&255;
   int post=id<=WINTER&&variant%3==0;
   int offset=post?137+(int)((r>>16)%14):165+(int)((r>>16)%144);
   int x=center(a)+d*a*offset/100;
   if(x< -a||x>W+a)continue;
   int size=a*(78+(int)((r>>24)%40))/100;
   roadside(id,x,y,d,size,variant);
  }
 }
}
static void scene(int id,int road){
 const Map *m=maps+id;
 skyline(id);
 box(0,110,W,1,m->field[0]);
 for(int h=1;h<(cockpitView()?135:210);h++){
  int a=cockpitView()?h*164/50:h;
  int y=110+h,x=center(a),w=a*192/164,z=39360/a-(cockpitView()?135:240)+road;
  int light=(z&128)!=0,edge=1+a/11;
  box(0,y,W,1,m->field[light]);
  int shoulder=id==HIGHWAY?2*edge:edge;
  box(x-w-shoulder,y,2*(w+shoulder)+1,1,light&&id<=WINTER?WHITE:m->curb);
  box(x-w,y,2*w+1,1,m->road[light]);
  if(cockpitView()&&z%672<14&&h>15)box(x-w,y,2*w,1,id<=WINTER?0x635771:m->curb);
  if(id==CITY&&(z&1023)<48){
   for(int i=-5;i<=5;i++)box(x+(i*2-1)*w/12,y,1+w/9,1,0x827bab);
  }
  for(int d=-1;d<=1;d+=2){
   box(x+d*(w-a/25),y,1+a/70,1,m->line);
   if((z&127)<66)box(x+d*w/3-a/65,y,1+a/32,1,m->stripe);
   if(id==DESERT&&(z&63)<12)box(x+d*(w+edge*3),y,edge,1,0xc17b41);
   if(id==AUTUMN&&(z&31)<6)box(x+d*(w+edge),y,edge/2+1,1,0xffac20);
   if(id==HIGHWAY){
    int rail=x+d*(w+2*edge)-edge;
    box(rail,y-a/8,2*edge,1+edge/3,0x44495c);
    box(rail,y-a/8,2*edge,1+edge/6,light?0xbbccdc:0xf5ffff);
   }
   if(id==CITY&&light)box(x+d*(w+edge),y,edge/2,1,PINK);
  }
 }
 scenery(id,road);
}
