#include "game.c"
#include "audio.h"
#include "sound.h"
#include "preferences.h"
typedef struct {short top,left,bottom,right;} Rect;
typedef struct __attribute__((packed,aligned(2))) {short what;UInt message,when;short v,h,mod;} Event;
extern void GlobalToLocal(void*);
extern void MaxApplZone(void),InitGraf(void*),InitFonts(void),InitWindows(void),InitMenus(void),TEInit(void),InitDialogs(void*),InitCursor(void);
extern void *NewCWindow(void*,Rect*,const char*,int,int,void*,int,int);
extern void SetPort(void*),DisposeWindow(void*),DisposeGWorld(void*),UnlockPixels(void*);
extern short NewGWorld(void**,short,Rect*,void*,void*,UInt);
extern void **GetGWorldPixMap(void*);
extern Byte LockPixels(void*),WaitNextEvent(unsigned short,Event*,UInt,void*);
extern Pixel *GetPixBaseAddr(void*);
extern void BeginUpdate(void*),EndUpdate(void*),CopyBits(void*,void*,Rect*,Rect*,int,void*);
extern void ExitToShell(void),SysBeep(short);
extern void HideMenuBar(void),ShowMenuBar(void),MoveWindow(void*,short,short,Byte);
extern void SizeWindow(void*,short,short,Byte),PaintRect(Rect*);
static Rect target;
static int menuHidden,screenW,screenH,showRate,rate,blits;
static UInt sampleStart;
static void menuVisibility(int active){
 int hide=active&&sizes[currentSize].h+48>screenH;
 if(hide!=menuHidden){
  if(hide)HideMenuBar();else ShowMenuBar();
  menuHidden=hide;
 }
}
static void layout(void *win){
 int w=sizes[currentSize].w,h=sizes[currentSize].h;
 int width=min(w,h*W/H),height=min(h,w*H/W);
 int x=(w-width)/2,y=(h-height)/2;
 target=(Rect){y,x,y+height,x+width};
 menuVisibility(1);
 SizeWindow(win,w,h,1);
 MoveWindow(win,(screenW-w)/2,max(menuHidden?0:44,(screenH-h)/2),0);
}
static void applySettings(void *win){
 if(settingTab==LANGUAGE&&settingRow!=TAB_ROW)polish=settingRow;
 if(currentSize!=pendingSize){
  currentSize=pendingSize;
  layout(win);
 }
 savedW=sizes[currentSize].w;savedH=sizes[currentSize].h;
 saveError=!preference(1);
 if(!saveError)closePanel();
}
static void applyChoice(void){
 if(mode==MAPS)route=choice;else model=choice;
 saveError=!preference(1);closePanel();
}
static void selectorClick(int x,int y){
 if(inside(x,y,BACK_X,BACK_Y,BACK_W,BACK_H))closePanel();
 else if(inside(x,y,APPLY_X,GARAGE_SELECT_Y,APPLY_W,32))applyChoice();
 else if(inside(x,y,GARAGE_LEFT,GARAGE_ARROW_Y,40,40))browse(-1);
 else if(inside(x,y,GARAGE_RIGHT,GARAGE_ARROW_Y,40,40))browse(1);
}
static void selectorKey(int k){
 if(k==53||(mode==MAPS?k==46:k==5))closePanel();
 else if(k==36||k==49)applyChoice();
 else if(k==123||k==124)browse(k==123?-1:1);
}
static void activateSetting(void){
 if(settingTab==LANGUAGE)polish=settingRow;
 else if(settingTab==GRAPHICS)snowOn=!snowOn;
 else musicOn=!musicOn;
 saveError=!preference(1);
}
static void adjustSetting(int delta){
 if(settingTab==GRAPHICS){
  if(!settingRow){changeSize(delta);return;}
  snowOn=delta>0;
 }else if(settingRow==0)musicOn=delta>0;
 else musicVolume=max(0,min(10,musicVolume+delta));
 saveError=!preference(1);
}
static void settingsClick(void *win,int x,int y){
 if(inside(x,y,BACK_X,BACK_Y,BACK_W,BACK_H)){closePanel();return;}
 if(inside(x,y,APPLY_X,APPLY_Y,APPLY_W,APPLY_H)){applySettings(win);return;}
 for(int i=0;i<TAB_COUNT;i++){
  if(inside(x,y,TAB_X+i*TAB_STEP,TAB_Y,TAB_W,TAB_H)){selectTab(i);return;}
 }
 for(int i=0;i<2;i++){
  if(!inside(x,y,ROW_X,settingTab==GRAPHICS?(i?SNOW_Y:RES_Y):ROW_Y+i*ROW_STEP,ROW_W,ROW_H))continue;
  settingRow=i;
  if(settingTab==LANGUAGE||(!i&&settingTab==SOUND)||(i&&settingTab==GRAPHICS))activateSetting();
  else if(x<ROW_X+40||x>=ROW_X+ROW_W-40)adjustSetting(x<240?-1:1);
 }
}
static void settingsKey(void *win,int k){
 if(k==53||k==1)closePanel();
 else if(k==48)selectTab((settingTab+1)%TAB_COUNT);
 else if(k==126||k==125){
  settingRow=max(TAB_ROW,min(1,settingRow+(k==125?1:-1)));
 }else if(k==123||k==124){
  int delta=k==123?-1:1;
  if(settingRow==TAB_ROW)settingTab=(settingTab+TAB_COUNT+delta)%TAB_COUNT;
  else if(settingTab!=LANGUAGE)adjustSetting(delta);
 }else if(k==36||k==49){
  if(settingRow==TAB_ROW)selectTab(settingTab);
  else if(k==36||(settingTab==GRAPHICS&&!settingRow))applySettings(win);
  else if(settingTab!=SOUND||settingRow==0)activateSetting();
 }
}
static void bars(void){
 int w=sizes[currentSize].w,h=sizes[currentSize].h;
 Rect r;
 if(target.top){r=(Rect){0,0,target.top,w};PaintRect(&r);}
 if(target.bottom<h){r=(Rect){target.bottom,0,h,w};PaintRect(&r);}
 if(target.left){r=(Rect){0,0,h,target.left};PaintRect(&r);}
 if(target.right<w){r=(Rect){0,target.right,h,w};PaintRect(&r);}
}
static void counter(UInt now){
 UInt elapsed=now-sampleStart;
 if(elapsed>=60){
  rate=(blits*60+elapsed/2)/elapsed;
  blits=0;sampleStart=now;
 }
 int y=(mode==PLAY||mode==PAUSE||mode==CRASH)?54:4;
 char value[8];
 int n=decimal(value,min(999,rate));
 value[n++]=' ';value[n++]='F';value[n++]='P';value[n++]='S';value[n]=0;
 box(8,y,50,14,0x080810);label(33,y+3,1,value,ICE,0);
}
extern void *NewPtr(int);
extern void DisposePtr(void*);
static UInt qd[64];
void entry(void){
 MaxApplZone();InitGraf(qd+60);InitFonts();InitWindows();InitMenus();TEInit();InitDialogs(0);InitCursor();
 // smSystemScript, smScriptLang, langPolish
 if(!preference(0))polish=GetScriptVariable(-1,28)==25;
 Rect *screen=(Rect*)((Byte*)(qd+60)-116);
 screenW=screen->right;screenH=screen->bottom;listSizes(screenW,screenH);
 int x=max(4,(screen->right-W)/2),y=max(46,(screen->bottom-H)/2);
 Rect bounds={y,x,y+H,x+W},area={0,0,H,W};
 void *win=NewCWindow(0,&bounds,"\012Sunset Run",1,4,(void*)-1,0,0),*gw=0;
 if(!win||NewGWorld(&gw,16,&area,0,0,0)){SysBeep(10);ExitToShell();return;}
 void **pm=GetGWorldPixMap(gw);
 if(!LockPixels(pm)){SysBeep(10);ExitToShell();return;}
 depthBuffer=NewPtr(W*H*sizeof(short));
 if(!depthBuffer){SysBeep(10);ExitToShell();return;}
 pixels=GetPixBaseAddr(pm);pitch=(*(unsigned short*)((Byte*)*pm+4)&16383)/2;
 SetPort(win);layout(win);
 UInt last=TickCount();seed=last;startMusic(last);reset(INTRO);
 int dirty=1,active=1,move=0;
 for(;;){
 pumpSound(active);
 Event e;
 if(WaitNextEvent(0xffff,&e,dirty?0:channel?1:(((mode==MENU||mode==GARAGE||mode==MAPS||showRate)&&active)||mode==COUNTDOWN||mode==PLAY||mode==CRASH||mode==INTRO||sliding())?1:6,0)){
 if(e.what==6){BeginUpdate(win);EndUpdate(win);dirty=1;}
 if(e.what==8){active=e.mod&1;menuVisibility(active);blits=0;sampleStart=TickCount();if(!active&&mode==PLAY)mode=PAUSE;dirty=1;}
 if(e.what==1&&active&&!sliding()){
  SetPort(win);
  GlobalToLocal((Byte*)&e+10);
  if(e.h<target.left||e.v<target.top||e.h>=target.right||e.v>=target.bottom)continue;
  e.h=(e.h-target.left)*W/(target.right-target.left);
  e.v=(e.v-target.top)*H/(target.bottom-target.top);
  if(prompting()){
   int confirm=inside(e.h,e.v,QUIT_X,CHOICE_Y,CHOICE_W,CHOICE_H);
   if(confirm||inside(e.h,e.v,CANCEL_X,CHOICE_Y,CHOICE_W,CHOICE_H)){
    if(answer(confirm))break;
    dirty=1;last=TickCount();
   }
  }else if(mode==GAME_OVER&&inside(e.h,e.v,RETRY_X,RETRY_Y,RETRY_W,RETRY_H)){
   beginRun();move=0;last=TickCount();dirty=1;
  }else if(mode==GARAGE||mode==MAPS){
   selectorClick(e.h,e.v);dirty=1;
  }else if(mode==MENU&&inside(e.h,e.v,GARAGE_X,BUTTON_Y,GARAGE_W,BUTTON_H)){
   openGarage();move=0;dirty=1;last=TickCount();
  }else if(mode==SETTINGS){
   settingsClick(win,e.h,e.v);
   dirty=1;last=TickCount();
  }else if(mode==MENU&&inside(e.h,e.v,MAPS_X,MAPS_Y,MAPS_W,MAPS_H)){
   openMaps();move=0;last=TickCount();dirty=1;
  }else if(mode==MENU&&inside(e.h,e.v,SETTINGS_X,SETTINGS_Y,SETTINGS_W,SETTINGS_H)){
   openSettings();last=TickCount();dirty=1;
  }else if(mode==MENU&&inside(e.h,e.v,BUTTON_X,BUTTON_Y,BUTTON_W,BUTTON_H)){
   openLicense();last=TickCount();dirty=1;
  }else if(mode==LICENSE_PAGE&&slide==PANEL_TICKS&&inside(e.h,e.v,BACK_X,BACK_Y,BACK_W,BACK_H)){
   closePanel();last=TickCount();dirty=1;
  }
 }
 if(e.what==3&&active){
 int k=(e.message>>8)&255;
 if(prompting()){
  if(k==36||k==53){
   if(answer(k==36))break;
   dirty=1;last=TickCount();
  }
  continue;
 }
 if(k==12||(k==53&&mode==MENU)){
  ask(QUIT_PROMPT);move=0;dirty=1;
 }else if(k==99){
  showRate=!showRate;sampleStart=TickCount();rate=blits=0;dirty=1;
 }else if(sliding()){
  k=-1;
 }else if(mode==GARAGE||mode==MAPS){
  selectorKey(k);dirty=1;k=-1;
 }else if(mode==SETTINGS){
  settingsKey(win,k);
  last=TickCount();dirty=1;continue;
 }
 if(k>=0&&k!=99&&!prompting()){
 if(k==5&&mode==MENU){openGarage();move=0;last=TickCount();dirty=1;continue;}
 if(k==46&&mode==MENU){openMaps();move=0;last=TickCount();dirty=1;continue;}
 if(k==1&&mode==MENU){openSettings();last=TickCount();dirty=1;continue;}
 if(mode==LICENSE_PAGE){closePanel();last=TickCount();dirty=1;continue;}
 if(k==37&&(mode==MENU||mode==INTRO)){openLicense();last=TickCount();dirty=1;continue;}
 if(mode==INTRO){frames=max(frames,INTRO_EXIT);last=TickCount();dirty=1;continue;}
 if(mode==COUNTDOWN&&k!=53&&k!=8)k=-1;
 if(mode==CRASH&&k!=53)continue;
 if(mode==GAME_OVER&&k!=53&&k!=49&&k!=36)continue;
 if(k==8){driver=!driver;dirty=1;}
 if(k==123||k==0)move=-1;
 if(k==124||k==2)move=1;
 if(k==49||k==36||k==35||k==53){
 input(0,0,k==49||k==36,k==35,k==53);move=0;last=TickCount();dirty=1;
 }
 }}}
 UInt now=TickCount();
 if(sliding()&&now-last>=2){
  advancePanel(now-last>=PANEL_TICKS?PANEL_TICKS:(int)(now-last));
  last=now;
  dirty=1;
 }
 if(mode==INTRO&&now-last>=2){
 frames+=(now-last)/2;last+=(now-last)/2*2;dirty=1;
 if(frames>=INTRO_END)reset(MENU);
 }
 if((mode==MENU||((mode==GARAGE||mode==MAPS)&&!sliding()))&&active&&now-last>=2){
  int ticks=min(6,(int)((now-last)/2));
  if(mode==GARAGE)advanceGarage(ticks);else rollMenu(ticks);
  last=now-((now-last)&1);dirty=1;
 }
 if(mode==CRASH&&now-last>=2){
  advanceCrash(min(3,(now-last)/2));last=now-((now-last)&1);dirty=1;
 }
 if(mode==COUNTDOWN){
  if(!active)last=now;
  else if(now-last>=2){
   advanceStart(min(START_FRAME,(now-last)/2));
   last=now-((now-last)&1);dirty=1;
  }
 }
 if(mode==PLAY&&now-last>=2){
 if(now-last>6)last=now-6;
 while(now-last>=2&&mode==PLAY){step(move);move=0;last+=2;}
 dirty=1;
 }
 if(showRate&&active&&now-last>=2&&(mode==SETTINGS||mode==PAUSE||mode==GAME_OVER||(mode==LICENSE_PAGE&&slide==PANEL_TICKS)))dirty=1;
 if(dirty&&active){
 pumpSound(active);
 render();if(showRate&&!prompting())counter(now);
 SetPort(win);bars();CopyBits(*pm,(Byte*)win+2,&area,&target,0,0);
 if(showRate)blits++;
 dirty=0;
 }else if(!active)dirty=0;
 }
 stopSound();if(callback)DisposeRoutineDescriptor(callback);
 DisposePtr(depthBuffer);menuVisibility(0);UnlockPixels(pm);DisposeGWorld(gw);DisposeWindow(win);ExitToShell();
}
