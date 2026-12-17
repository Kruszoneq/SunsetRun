enum { GARAGE_ARROW_Y=123, GARAGE_LEFT=10,GARAGE_RIGHT=430,GARAGE_SELECT_Y=259 };
enum { SWAP_FRAMES=14, TRACK_FRAMES=MODEL_COUNT*SWAP_FRAMES, TURN_FRAMES=256 };
static int choice,rotation,position,remaining;
static void openGarage(void){
 mode=GARAGE;slide=closing=0;choice=model;
 rotation=36;position=model*SWAP_FRAMES;remaining=0;
}
static void openMaps(void){
 mode=MAPS;slide=closing=0;choice=route;
}
static void browse(int delta){
 if(mode==MAPS){choice=(choice+MAP_COUNT+delta)%MAP_COUNT;return;}
 // Keep the current position when reversing or queuing a second click.
 choice=(choice+MODEL_COUNT+delta)%MODEL_COUNT;
 remaining+=delta*SWAP_FRAMES;
}
static void advanceGarage(int frames){
 rotation=(rotation+frames)%TURN_FRAMES;
 int step=max(-frames,min(frames,remaining));
 position=(position+step+TRACK_FRAMES)%TRACK_FRAMES;
 remaining-=step;
}
static int garageSine(int phase){
 int i=phase/4,t=phase%4;
 return (sine(i)*(4-t)+sine(i+1)*t)/4;
}
static int garageOffset(void){
 int n=SWAP_FRAMES,t=position%n;
 return W*t*t*(3*n-2*t)/(n*n*n);
}
static void garageCar(int id,int x){
 static const char names[][12]={"NOCTRA LX","MIRLO 3","SOLVIA 5","AUREN GT"};
 drawVehicle(id,finishes[id],x,142,id==AUREN?24:26,garageSine(rotation),garageSine(rotation+TURN_FRAMES/4),0,100,18);
 label(x,228,3,names[id],WHITE,1);
}
static void selectorButtons(void);
static void garagePage(void){
 static const int sky[]={0x1d163a,0x2d1d53,0x41225d,0x592560,0x792866,0xa12f65,0xcb3b68,0xf55c66,0xff8367};
 for(int i=0;i<9;i++)box(0,i*17,W,17,sky[i]);
 disc(240,130,68,GOLD);
 for(int i=0;i<7;i++)box(168,97+9*i,144,i/2+1,sky[(97+9*i)/17]);
 for(int i=0;i<48;i++){
  int h=9+i*37%31;
  box(i*10,154-h,10,h,0x44234f);
  for(int j=6;j<h;j+=7)box(i*10+3,151-h+j,3,2,0xf88375);
 }
 box(0,153,W,167,INK);box(0,153,W,2,PINK);
 for(int i=0;i<9;i++)box(0,157+i*i,W,1,0x442859);
 for(int j=0;j<68;j++)for(int i=-8;i<=8;i++)box(240+i*(32+j)/2,155+j,1,1,0x442859);
 for(int j=-23;j<=23;j++){
  int w=184-j*j/4;
  box(240-w,194+j,2*w,1,absval(j)==23?ICE:0x39314e);
  box(258-w,194+j,2*w-36,1,0x100c20);
 }
 int first=position/SWAP_FRAMES,offset=garageOffset();
 garageCar(first,W/2-offset);
 if(offset)garageCar((first+1)%MODEL_COUNT,W/2-offset+W);
 selectorButtons();
}
static void mapPage(void){
 scene(choice,preview);
 if(choice==WINTER&&snowOn)snowfall(preview/4);
 box(0,0,W,55,INK);
 box(0,218,W,102,INK);
 box(0,218,W,2,maps[choice].line);
 label(240,228,3,polish?maps[choice].pl:maps[choice].en,WHITE,1);
 selectorButtons();
}
static void selectorButtons(void){
 int count=mode==MAPS?MAP_COUNT:MODEL_COUNT;
 label(240,15,3,mode==MAPS?TR("MAPS","MAPY"):TR("GARAGE","GARAŻ"),GOLD,1);
 backButton();
 for(int i=0;i<count;i++)box((W-23*count+4)/2+i*23,47,19,3,i==choice?ICE:0x795277);
 for(int i=0;i<2;i++){
  int x=i?GARAGE_RIGHT:GARAGE_LEFT;
  box(x,GARAGE_ARROW_Y,40,40,INK);
  label(x+20,GARAGE_ARROW_Y+10,3,i?">":"<",ICE,0);
 }
 box(APPLY_X,GARAGE_SELECT_Y,APPLY_W,32,ICE);
 label(240,GARAGE_SELECT_Y+9,2,TR("SELECT","WYBIERZ"),INK,0);
 label(240,302,1,mode==MAPS?TR("< > MAP   RETURN SELECT   ESC BACK","< > MAPA   RETURN WYBIERZ   ESC WRÓĆ"):TR("< > CAR   RETURN SELECT   ESC BACK","< > AUTO   RETURN WYBIERZ   ESC WRÓĆ"),WHITE,0);
}
