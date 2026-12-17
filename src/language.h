enum { SUMMER,WINTER,DESERT,AUTUMN,CITY,HIGHWAY,FOREST,MAP_COUNT };
static int route,snowOn=1;
static int polish,saveError,musicOn=1,musicVolume=10;
#define TR(en,pl) (polish?(pl):(en))
enum { MAPS_X=150,MAPS_Y=178,MAPS_W=180,MAPS_H=22 };
enum { GARAGE_X=200,GARAGE_W=76 };
enum { SETTINGS_X=282, SETTINGS_Y=296, SETTINGS_W=104, SETTINGS_H=20 };
static void backButton(void){
 box(BACK_X,BACK_Y,BACK_W,BACK_H,ICE);
 label(427,12,2,TR("< BACK","< WRÓĆ"),INK,0);
}
typedef struct {int w,h;} Resolution;
static Resolution sizes[12];
static int sizeCount,currentSize,pendingSize,settingRow,savedW,savedH;
static void listSizes(int w,int h){
 static const short choices[][2]={{480,320},{640,400},{640,480},{800,600},{960,640},{1024,768},{1152,864},{1280,960},{1280,1024},{1600,1200}};
 sizeCount=currentSize=0;
 for(unsigned i=0;i<sizeof(choices)/sizeof(choices[0]);i++){
  int x=choices[i][0],y=choices[i][1];
  if(x<=w&&y<=h&&(x<w||y<h))sizes[sizeCount++]=(Resolution){x,y};
 }
 sizes[sizeCount++]=(Resolution){w,h};
 for(int i=0;i<sizeCount;i++)if(sizes[i].w==savedW&&sizes[i].h==savedH)currentSize=i;
 pendingSize=currentSize;
}
enum { LANGUAGE, GRAPHICS, SOUND, TAB_COUNT, TAB_ROW=-1 };
static int settingTab;
static void selectTab(int tab){
 settingTab=tab;settingRow=tab==LANGUAGE?polish:0;
}
static void openSettings(void){
 mode=SETTINGS;slide=closing=0;selectTab(LANGUAGE);pendingSize=currentSize;
}
static void changeSize(int delta){
 pendingSize=max(0,min(sizeCount-1,pendingSize+delta));
}
static int decimal(char *s,int value){
 int n=0;
 if(value>=10000)s[n++]='0'+value/10000;
 if(value>=1000)s[n++]='0'+value/1000%10;
 if(value>=100)s[n++]='0'+value/100%10;
 if(value>=10)s[n++]='0'+value/10%10;
 s[n++]='0'+value%10;
 return n;
}
enum { TAB_X=36,TAB_Y=59,TAB_STEP=140,TAB_W=128,TAB_H=30,
       ROW_X=64,ROW_Y=119,ROW_STEP=56,ROW_W=352,ROW_H=40,RES_Y=147,SNOW_Y=196,
       APPLY_X=153,APPLY_Y=245,APPLY_W=174,APPLY_H=32 };
static void tile(int x,int y,int w,int h,int fill,int focused){
 if(focused){
  box(x-5,y-5,w+10,h+10,GOLD);
  box(x-2,y-2,w+4,h+4,INK);
 }
 box(x,y,w,h,fill);
}
static void settingTile(int row,int y){
 tile(ROW_X,y,ROW_W,ROW_H,0x302744,settingRow==row);
 if(settingRow==row)label(44,y+13,2,">",GOLD,0);
}
static void languageList(void){
 for(int i=0;i<2;i++){
  int y=ROW_Y+i*ROW_STEP;
  settingTile(i,y);
  int c=i==polish?ICE:WHITE;
  box(84,y+12,16,16,c);box(86,y+14,12,12,INK);
  if(i==polish)box(88,y+16,8,8,ICE);
  label(240,y+13,2,i?"POLSKI":"ENGLISH",c,0);
 }
}
static void arrowButtons(int y,int left,int right){
 for(int d=-1;d<=1;d+=2){
  int x=240+156*d;
  box(x-20,y,40,ROW_H,0x413654);
  label(x,y+13,2,d<0?"<":">",(d<0?left:right)?ICE:0x958da8,0);
 }
}
static void graphicsSettings(void){
 label(240,104,2,TR("RESOLUTION","ROZDZIELCZOŚĆ"),WHITE,0);
 label(240,126,1,pendingSize==sizeCount-1?TR("FULL SCREEN","PEŁNY EKRAN"):TR("WINDOW","OKNO"),ICE,0);
 settingTile(0,RES_Y);
 arrowButtons(RES_Y,pendingSize>0,pendingSize+1<sizeCount);
 char dimensions[14];
 int n=decimal(dimensions,sizes[pendingSize].w);
 dimensions[n++]=' ';dimensions[n++]='X';dimensions[n++]=' ';
 n+=decimal(dimensions+n,sizes[pendingSize].h);dimensions[n]=0;
 label(240,RES_Y+13,2,dimensions,WHITE,0);
 settingTile(1,SNOW_Y);
 label(161,SNOW_Y+13,2,TR("SNOWFALL","OPADY ŚNIEGU"),WHITE,0);
 box(260,SNOW_Y+5,144,30,snowOn?ICE:0x514761);
 label(332,SNOW_Y+13,2,snowOn?TR("ON","WŁĄCZONE"):TR("OFF","WYŁĄCZONE"),snowOn?INK:WHITE,0);
}
static void soundSettings(void){
 settingTile(0,ROW_Y);
 label(161,ROW_Y+13,2,TR("MUSIC","MUZYKA"),WHITE,0);
 int c=musicOn?ICE:0x514761;
 box(260,ROW_Y+5,144,30,c);
 label(332,ROW_Y+13,2,musicOn?TR("ON","WŁĄCZONA"):TR("OFF","WYŁĄCZONA"),musicOn?INK:WHITE,0);
 int y=ROW_Y+ROW_STEP;
 settingTile(1,y);
 arrowButtons(y,musicVolume>0,musicVolume<10);
 label(240,y+5,2,TR("VOLUME","GŁOŚNOŚĆ"),WHITE,0);
 for(int i=0;i<10;i++)box(161+16*i,y+25,14,9,i<musicVolume?ICE:0x79718b);
}
static void settingsPage(void){
 box(0,0,W,H,INK);box(0,0,W,3,ICE);
 backButton();
 label(240,19,3,TR("SETTINGS","USTAWIENIA"),GOLD,1);
 for(int i=0;i<TAB_COUNT;i++){
  int x=TAB_X+i*TAB_STEP,active=i==settingTab;
  tile(x,TAB_Y,TAB_W,TAB_H,active?ICE:0x413654,active&&settingRow==TAB_ROW);
  const char *name=i==LANGUAGE?TR("LANGUAGE","JĘZYK"):i==GRAPHICS?TR("GRAPHICS","GRAFIKA"):TR("SOUND","DŹWIĘK");
  label(x+TAB_W/2,TAB_Y+8,2,name,active?INK:WHITE,0);
 }
 if(settingTab==LANGUAGE)languageList();
 else if(settingTab==GRAPHICS)graphicsSettings();
 else soundSettings();
 box(APPLY_X,APPLY_Y,APPLY_W,APPLY_H,ICE);
 label(240,APPLY_Y+9,2,TR("APPLY","ZASTOSUJ"),INK,0);
 if(saveError)label(240,278,1,TR("COULD NOT SAVE SETTINGS","NIE UDAŁO SIĘ ZAPISAĆ USTAWIEŃ"),PINK,0);
 const char *hint=settingRow==TAB_ROW?TR("< > SWITCH TAB","< > ZMIEŃ ZAKŁADKĘ"):
  settingTab==LANGUAGE?TR("SPACE SELECT","SPACJA WYBIERZ"):TR("< > CHANGE","< > ZMIEŃ");
 label(240,291,1,hint,ICE,0);
 label(240,305,1,TR("TAB SWITCH TAB   ARROWS MOVE   ENTER APPLY   ESC BACK","TAB ZAKŁADKA   STRZAŁKI RUCH   ENTER ZASTOSUJ   ESC WRÓĆ"),WHITE,0);
}
static void menuButtons(void){
 box(MAPS_X,MAPS_Y,MAPS_W,MAPS_H,INK);
 label(240,182,2,TR("M  MAPS","M  MAPY"),GOLD,0);
 if(saveError)label(240,6,1,TR("COULD NOT SAVE SETTINGS","NIE UDAŁO SIĘ ZAPISAĆ USTAWIEŃ"),PINK,0);
 label(100,303,1,TR("<> MOVE C CAM P PAUSE Q QUIT","<> RUCH C WIDOK P PAUZA Q WYJDŹ"),WHITE,0);
 box(GARAGE_X,BUTTON_Y,GARAGE_W,BUTTON_H,GOLD);
 label(238,303,1,TR("G  GARAGE","G  GARAŻ"),INK,0);
 box(SETTINGS_X,SETTINGS_Y,SETTINGS_W,SETTINGS_H,0x383052);
 label(334,303,1,TR("S  SETTINGS","S  USTAWIENIA"),ICE,0);
 box(BUTTON_X,BUTTON_Y,BUTTON_W,BUTTON_H,0x2b243f);
 label(433,303,1,TR("L  LICENSE","L  LICENCJA"),0xd0c8db,0);
}

// In-game translation only. The original English terms come from LICENSE.
static const char polishTerms[][112]={
 "KAŻDEMU, KTO UZYSKA KOPIĘ NINIEJSZEGO OPROGRAMOWANIA I DOŁĄCZONYCH PLIKÓW",
 "DOKUMENTACJI (\"OPROGRAMOWANIE\"), UDZIELA SIĘ BEZPŁATNIE ZEZWOLENIA NA",
 "KORZYSTANIE Z OPROGRAMOWANIA BEZ OGRANICZEŃ, W TYM MIĘDZY INNYMI NA JEGO",
 "UŻYWANIE, KOPIOWANIE, MODYFIKOWANIE, ŁĄCZENIE, PUBLIKOWANIE,",
 "ROZPOWSZECHNIANIE, UDZIELANIE SUBLICENCJI LUB SPRZEDAŻ KOPII OPROGRAMOWANIA",
 "ORAZ NA ZEZWALANIE OSOBOM, KTÓRYM UDOSTĘPNIONO OPROGRAMOWANIE, NA",
 "WYKONYWANIE TYCH SAMYCH CZYNNOŚCI POD NASTĘPUJĄCYMI WARUNKAMI:",
 "",
 "POWYŻSZĄ INFORMACJĘ O PRAWACH AUTORSKICH ORAZ TREŚĆ NINIEJSZEGO ZEZWOLENIA",
 "NALEŻY DOŁĄCZYĆ DO WSZYSTKICH KOPII LUB ISTOTNYCH CZĘŚCI OPROGRAMOWANIA.",
 "",
 "OPROGRAMOWANIE JEST DOSTARCZANE W STANIE, W JAKIM SIĘ ZNAJDUJE, BEZ",
 "JAKICHKOLWIEK GWARANCJI, WYRAŹNYCH LUB DOROZUMIANYCH, W TYM MIĘDZY INNYMI",
 "GWARANCJI PRZYDATNOŚCI HANDLOWEJ, PRZYDATNOŚCI DO OKREŚLONEGO CELU ORAZ",
 "NIENARUSZANIA PRAW OSÓB TRZECICH. AUTORZY ANI WŁAŚCICIELE PRAW AUTORSKICH W",
 "ŻADNYM WYPADKU NIE PONOSZĄ ODPOWIEDZIALNOŚCI ZA JAKIEKOLWIEK ROSZCZENIA,",
 "SZKODY ANI INNE ZOBOWIĄZANIA, NIEZALEŻNIE OD TEGO, CZY WYNIKAJĄ ONE Z UMOWY,",
 "CZYNU NIEDOZWOLONEGO CZY INNEJ PODSTAWY, JEŚLI POWSTAŁY W ZWIĄZKU Z",
 "OPROGRAMOWANIEM, JEGO UŻYWANIEM LUB INNYMI DZIAŁANIAMI DOTYCZĄCYMI",
 "OPROGRAMOWANIA."
};
