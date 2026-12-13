static int polish,saveError,musicOn=1,musicVolume=10;
#define TR(en,pl) (polish?(pl):(en))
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
static void openSettings(void){
 mode=SETTINGS;settingRow=0;pendingSize=currentSize;
}
static void changeSize(int delta){
 settingRow=1;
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
enum { EN_X=64, PL_X=244, LANG_Y=78, LANG_W=172, LANG_H=36,
       RES_Y=150, MUSIC_Y=210, MUSIC_H=28, APPLY_X=153, APPLY_Y=246, APPLY_W=174, APPLY_H=32 };
static void settingsPage(void){
 box(0,0,W,H,INK);box(0,0,W,3,ICE);
 backButton();
 label(240,19,3,TR("SETTINGS","USTAWIENIA"),GOLD,1);
 label(240,56,2,TR("LANGUAGE","JĘZYK"),settingRow==0?ICE:WHITE,0);
 for(int i=0;i<2;i++){
  int x=i?PL_X:EN_X;
  box(x,LANG_Y,LANG_W,LANG_H,i==polish?ICE:0x413654);
  label(x+86,LANG_Y+11,2,i?"POLSKI":"ENGLISH",i==polish?INK:WHITE,0);
 }
 label(240,128,2,TR("RESOLUTION","ROZDZIELCZOŚĆ"),settingRow==1?ICE:WHITE,0);
 box(64,RES_Y,352,36,0x302744);
 for(int d=-1;d<=1;d+=2){
  int x=240+156*d,valid=pendingSize+d>=0&&pendingSize+d<sizeCount;
  box(x-20,RES_Y,40,36,0x413654);
  label(x,RES_Y+11,2,d<0?"<":">",valid?ICE:0x79718b,0);
 }
 char dimensions[14];
 int n=decimal(dimensions,sizes[pendingSize].w);
 dimensions[n++]=' ';dimensions[n++]='X';dimensions[n++]=' ';
 n+=decimal(dimensions+n,sizes[pendingSize].h);dimensions[n]=0;
 label(240,RES_Y+11,2,dimensions,WHITE,0);
 label(240,192,1,pendingSize==sizeCount-1?TR("FULL SCREEN","PEŁNY EKRAN"):TR("WINDOW","OKNO"),ICE,0);
 box(64,MUSIC_Y,172,MUSIC_H,settingRow==2?ICE:0x413654);
 label(150,MUSIC_Y+7,2,musicOn?TR("MUSIC ON","MUZYKA TAK"):TR("MUSIC OFF","MUZYKA NIE"),settingRow==2?INK:WHITE,0);
 box(244,MUSIC_Y,172,MUSIC_H,settingRow==3?ICE:0x413654);
 int ink=settingRow==3?INK:WHITE;
 label(260,MUSIC_Y+7,2,"<",ink,0);
 label(400,MUSIC_Y+7,2,">",ink,0);
 label(330,MUSIC_Y+4,1,TR("VOLUME","GŁOŚNOŚĆ"),ink,0);
 for(int i=0;i<10;i++)box(281+10*i,MUSIC_Y+15,8,8,i<musicVolume?ink:0x79718b);
 box(APPLY_X,APPLY_Y,APPLY_W,APPLY_H,GOLD);
 label(240,APPLY_Y+9,2,TR("APPLY","ZASTOSUJ"),INK,0);
 if(saveError)label(240,283,1,TR("COULD NOT SAVE SETTINGS","NIE UDAŁO SIĘ ZAPISAĆ USTAWIEŃ"),PINK,0);
 label(240,302,1,TR("ARROWS TO SELECT   ENTER TO APPLY   ESC BACK","STRZAŁKI - WYBÓR   ENTER - ZASTOSUJ   ESC - WRÓĆ"),WHITE,0);
}
static void menuButtons(void){
 label(139,303,1,TR("< > MOVE    C CAMERA    P PAUSE    Q QUIT","< > RUCH    C KAMERA    P PAUZA    Q WYJDŹ"),WHITE,0);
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
