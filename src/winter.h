// Interpolate palette entries once per frame, outside the road scanline loop.
enum { FADE_FRAMES=10 };
static int season;
static int blend(int warm,int cold,int weight){
 int r=(warm>>16)*(256-weight)+(cold>>16)*weight;
 int g=((warm>>8)&255)*(256-weight)+((cold>>8)&255)*weight;
 int b=(warm&255)*(256-weight)+(cold&255)*weight;
 return (r>>8)<<16|(g>>8)<<8|(b>>8);
}
static int winterWeight(void){
 int t=season,n=FADE_FRAMES;
 return 256*t*t*(3*n-2*t)/(n*n*n);
}
static void fir(int x,int y,int h){
 int trunk=1+h/28;
 box(x-trunk,y-h/3,2*trunk+1,h/3,0x222444);
 for(int tier=2;tier>=0;tier--){
  int top=y-h+tier*h/5;
  for(int i=0;i<h*4/10;i++){
   int w=i*(4+tier)/10;
   box(x-w,top+i,2*w+1,1,0x172b50);
   if(i<h*3/10){
    box(x-w,top+i,2*w+1,1,0xa6cbea);
    box(x-w,top+i,w+1,1,0xf0fbff);
   }
  }
 }
}
static void snowfall(int time){
 // Separate deterministic layers keep the traffic generator untouched.
 for(int i=0;i<season*14;i++){
  UInt hash=(i+1)*2654435761u;
  hash=(hash^(hash>>16))*2246822519u;
  int layer=i%3,phase=(hash>>10)&63;
  int x=((int)(hash>>23)+time*(1+layer)/2+sine(time/2+phase)/12+W)%W;
  int y=((int)(hash%H)+time*(2+layer*2))%H;
  box(x,y,1+(layer==2),1+layer,layer?0xffffff:0xc2dcff);
 }
}
