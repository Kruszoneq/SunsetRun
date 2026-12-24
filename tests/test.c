#include "game.c"
#include "audio.h"
#include <assert.h>
#include <stdio.h>
static short depths[W*H];
static Pixel surface[W*H];
static short pcm[BLOCK];
static int audioBlock(void){
 audioEvents();
 mixBlock(pcm,1);
 int peak=0;
 for(int i=0;i<BLOCK;i++)peak=max(peak,absval(pcm[i]));
 assert(peak<32767);
 return peak;
}
static void testMusic(void){
 UInt trafficSeed=seed;
 int all=(1<<TRACK_COUNT)-1,first=0;
 for(UInt ticks=0;ticks<128;ticks++){
  startMusic(ticks);
  first|=1<<currentMusic.track;
 }
 assert(TRACK_COUNT==6&&first==all);

 // The last partial ADPCM block must wrap straight to the first predictor.
 for(int i=0;i<FRAMES(recordings);i++){
  MusicStream s={.track=i+1};
  int head=readMusic(&s),last=0;
  for(int j=1;j<recordings[i].frames;j++)last=readMusic(&s);
  assert(s.frame==0&&readMusic(&s)==head&&absval(last-head)<512);
 }

 // Render a full hour and cross into the next shuffle. Count actual samples,
 // including the overlap, so the four-second fades never shift the schedule.
 startMusic(0);
 mode=MENU;
 int seen=0,previous=-1;
 for(int i=0;i<=TRACK_COUNT;i++){
  assert(audioBlock()>0);
  int id=currentMusic.track;
  assert(id!=previous&&musicTime==BLOCK&&outgoingMusic.track==previous);
  if(i==TRACK_COUNT)break;
  seen|=1<<id;
  for(int j=1;j<600*SECOND;j++){
   assert(audioBlock()>0&&currentMusic.track==id);
   if(previous>0&&j==4*SECOND)
    assert(outgoingMusic.frame==604*RATE%recordings[previous-1].frames);
  }
  assert(musicTime==600*RATE);
  previous=id;
 }
 assert(seen==all&&seed==trafficSeed);
 int track=currentMusic.track,elapsed=musicTime;
 mode=PAUSE;
 for(int i=0;i<SECOND;i++)assert(needsAudio()&&audioBlock()>0);
 ask(QUIT_PROMPT);
 assert(audioBlock()>0);
 answer(0);
 assert(currentMusic.track==track&&musicTime==elapsed+RATE+BLOCK);
 reset(MENU);
}
static void testAudio(void){
 mode=MENU;
 // The original score used to jump at the beginning of each eighth note.
 int last=0;
 for(int i=0;i<480;i++){
  audioBlock();
  for(int j=0;j<BLOCK;j++){
   int pos=(i*BLOCK+j)%(RATE/2);
   if(!pos||pos==EIGHTH)assert(absval(pcm[j]-last)<512);
   last=pcm[j];
  }
 }
 assert(!beat&&!sample);
 musicOn=0;
 assert(audioBlock()>0);
 for(int i=0;i<3;i++)audioBlock();
 assert(!needsAudio()&&!audioBlock());

 // Changes produce one cue, including with music off. Repeated idle frames do not.
 openSettings();
 assert(!audioBlock());
 settingRow=1;
 assert(audioBlock()>0&&effect.left==FRAMES(cursorPCM)-BLOCK);
 selectTab(SOUND);
 assert(audioBlock()>0&&effect.left==FRAMES(tabPCM)-BLOCK);
 settingRow=1;
 assert(audioBlock()>0);
 musicVolume--;
 assert(audioBlock()>0&&effect.left==FRAMES(adjustPCM)-BLOCK);
 for(int i=0;i<6;i++)audioBlock();
 assert(!needsAudio()&&!audioBlock());
 musicVolume=10;
 reset(MENU);audioBlock();

 reset(PLAY);
 assert(audioBlock()>0);
 int idleRate=motorRate;
 kmh=75;
 for(int i=0;i<10;i++)audioBlock();
 assert(motorRate>idleRate);
 traffic[0]=(Row){48,1,0};
 assert(audioBlock()>0&&passPhase>0&&passPhase<PASS_END);
 int close=passLevel;
 xpos=128;audioBlock();
 assert(passLevel<close);
 passed++;
 for(int i=0;i<10;i++)audioBlock();
 assert(passPhase<PASS_END&&passGain>0);
 for(int i=0;i<30;i++)audioBlock();
 assert(passPhase>=PASS_END&&!passGain);
 mode=PAUSE;
 for(int i=0;i<3;i++)audioBlock();
 assert(!needsAudio()&&!audioBlock());
 mode=PLAY;
 assert(audioBlock()>0);
 beginCrash();
 for(int i=0;i<CRASH_FRAMES;i++){
  int peak=audioBlock();
  if(i==0||i==ROLL_FRAMES)assert(peak>4000);
  advanceCrash(1);
 }
 assert(mode==GAME_OVER&&audioBlock()>0);
 assert(effect.left==FRAMES(resultsPCM)-BLOCK);
 ask(QUIT_PROMPT);audioBlock();answer(0);
 assert(audioBlock()>0&&effect.left==FRAMES(resultsPCM)-3*BLOCK);
 for(int i=0;i<2*SECOND;i++)audioBlock();
 assert(!audioBlock()&&!needsAudio());
 // Retry during the results chime. Only its short release may overlap the countdown.
 beginCrash();audioBlock();advanceCrash(CRASH_FRAMES);
 for(int i=0;i<10;i++)audioBlock();
 beginRun();audioEvents();
 assert(fade&&!effect.left);
 assert(audioBlock()>0&&!fade&&cueSamples==4410-BLOCK);
 reset(MENU);
 for(int i=0;i<3;i++)audioBlock();
 assert(!needsAudio());
 musicOn=1;
}
int main(void){
 testAudio();
 testMusic();
 depthBuffer=depths;pixels=surface;pitch=W;seed=1;
 for(int w=480;w<=1600;w+=16){
  int h=w*3/4;
  listSizes(w,h);
  assert(sizeCount>0&&sizes[sizeCount-1].w==w&&sizes[sizeCount-1].h==h);
  for(int j=0;j<sizeCount;j++)assert(sizes[j].w<=w&&sizes[j].h<=h);
  changeSize(99);assert(pendingSize==sizeCount-1);
  changeSize(-99);assert(!pendingSize);
 }
 listSizes(800,600);
 // Each speed display must stay clear of both gloves, spokes and rim.
 for(model=0;model<MODEL_COUNT;model++)for(int v=0;v<=180;v+=5){
  kmh=v;
  for(bounce=-4;bounce<=3;bounce++){
   int y=294-bounce/2;
   Pixel lcd[31][35];
   instruments(y);
   for(int j=0;j<31;j++)for(int i=0;i<35;i++)
    lcd[j][i]=surface[(y-59+j)*W+141+i];
   for(steer=-40;steer<=40;steer+=10){
    cockpit();
    for(int j=0;j<31;j++)for(int i=0;i<35;i++)
     assert(lcd[j][i]==surface[(y-59+j)*W+141+i]);
   }
  }
 }
 model=NOCTRA;
 for(polish=0;polish<2;polish++){
  openGarage();
  advancePanel(PANEL_TICKS);
  browse(-1);assert(choice==AUREN);
  advanceGarage(SWAP_FRAMES/2);render();
  assert(position==TRACK_FRAMES-SWAP_FRAMES/2&&garageOffset()==W/2);
  browse(1);advanceGarage(SWAP_FRAMES/2);
  assert(!position&&!remaining&&choice==NOCTRA);
  browse(1);browse(1);
  int previous=0;
  for(int j=1;j<=SWAP_FRAMES;j++){
   advanceGarage(1);render();
   int x=j==SWAP_FRAMES?W:garageOffset();
   assert(x>previous);previous=x;
  }
  advanceGarage(SWAP_FRAMES);
  assert(position==SOLVIA*SWAP_FRAMES&&!remaining);
  for(int i=1;i<=MODEL_COUNT;i++){
   int m=(SOLVIA+i)%MODEL_COUNT;
   browse(1);assert(choice==m);
   advanceGarage(SWAP_FRAMES);
   assert(position==m*SWAP_FRAMES&&!remaining);
   int initial=rotation;
   for(int f=0;f<TURN_FRAMES;f++){
    advanceGarage(1);
    render();
    int visible=0;
    for(int y=110;y<170;y++)if(depths[y*W+240]>-30000)visible++;
    assert(visible>50);
   }
   assert(rotation==initial);
  }
  closePanel();advancePanel(PANEL_TICKS);
  assert(mode==MENU&&model==NOCTRA);
  openSettings();
  for(int t=0;t<PANEL_TICKS;t++){render();advancePanel(1);}
  render();assert(!sliding());
  closePanel();
  for(int t=0;t<PANEL_TICKS;t++){render();advancePanel(1);}
  assert(mode==MENU&&!offsetY);
  reset(MENU);
  int up=0,down=0;
  for(int i=0;i<100;i++){
   rollMenu(1);
   if(bounce<0)up++;
   if(bounce>0)down++;
   render();
   assert(mode==MENU&&dist==0&&best==0&&passed==0&&kmh==0);
  }
  rollMenu(PREVIEW_LENGTH/4-100);
  assert(up&&down&&preview==0);
  input(0,0,1,0,0);
  musicOn=0;
  for(int i=0;i<START_FRAME;i++){
   assert(mode==COUNTDOWN&&!dist&&!frames);
   render();
   int peak=audioBlock();
   if(i%SECOND==0)assert(peak>5000);
   advanceStart(1);
  }
  assert(mode==PLAY&&cueSamples>0&&dist==0&&bounce==0);
  musicOn=1;
  render();
  assert(surface[(H-1)*W+W/2]!=RGB(INK));
  mode=PAUSE;render();mode=CRASH;render();
  openLicense();slide=PANEL_TICKS;render();
 }
 polish=0;
 reset(MENU);
 UInt trafficSeed=seed;
 openMaps();slide=PANEL_TICKS;
 browse(-1);assert(choice==FOREST);
 for(int i=0;i<MAP_COUNT;i++){
  browse(1);assert(choice==i&&route==SUMMER);
  for(polish=0;polish<2;polish++){rollMenu(1);render();}
 }
 polish=0;closePanel();advancePanel(PANEL_TICKS);
 assert(mode==MENU&&route==SUMMER);
 for(route=0;route<MAP_COUNT;route++){
  for(driver=0;driver<2;driver++){
   for(preview=0;preview<1152;preview+=17)render();
  }
 }
 // At a fixed viewing distance, only the 200 m markers have a blue sign.
 driver=0;
 for(int marker=1000;marker<=10000;marker+=1000){
  int a=proj(200),x=center(a)+a*151/100,y=roadY(a)-a;
  scene(HIGHWAY,marker-200);
  assert((surface[(y+2)*W+x+3]==RGB(0x1468ad))==(marker%2000==0));
 }
 assert(sceneryHash(125,1,FOREST)!=sceneryHash(125,-1,FOREST));
 assert(sceneryHash(125,1,FOREST)==sceneryHash(PREVIEW_LENGTH+125,1,FOREST));
 route=WINTER;
 for(driver=0;driver<2;driver++){
  snowOn=0;render();
  Pixel clear[W*H];
  for(int i=0;i<W*H;i++)clear[i]=surface[i];
  snowOn=1;render();
  int flakes=0;
  for(int i=0;i<W*H;i++)if(surface[i]!=clear[i]){
   assert(!driver||i/W<215);
   flakes++;
  }
  assert(flakes>50&&flakes<1000);
  snowOn=0;render();
  for(int i=0;i<W*H;i++)assert(clear[i]==surface[i]);
 }
 assert(seed==trafficSeed);
 driver=0;snowOn=1;
 reset(INTRO);
 for(frames=0;frames<INTRO_END;frames++){
  render();
  assert(!offsetY);
  if(frames==INTRO_EXIT+6)assert(surface[H/2*W]!=RGB(INK));
 }
 openLicense();for(slide=0;slide<=PANEL_TICKS;slide++){render();assert(offsetY==0);}
 reset(PLAY);
 for(polish=0;polish<2;polish++){
  reset(PLAY);step(0);step(0);
  assert(dist>10&&!best);
  input(0,0,0,0,1);render();
  assert(mode==END_PROMPT&&!answer(0)&&mode==PLAY&&dist==14);
  mode=PAUSE;input(0,0,0,0,1);
  assert(mode==END_PROMPT&&!answer(1)&&mode==MENU&&!dist&&!best);
 }
 // Side elevation at one pixel per unit. Check axle centres, roof and overhangs.
 vehicle(AUREN,finishes[AUREN],240,142,16,16,0,100,0);
 assert(surface[162*W+308]==RGB(INK)&&surface[162*W+173]==RGB(INK));
 assert(depths[108*W+230]>-30000&&depths[107*W+230]==-30000);
 assert(depths[146*W+125]>-30000&&depths[146*W+354]>-30000);
 assert(depths[146*W+120]==-30000&&depths[146*W+360]==-30000);
 // Only the five-door hatch has a recessed handle on each rear pillar.
 for(int side=-1;side<=1;side+=2){
  for(int id=MIRLO;id<=SOLVIA;id++){
   vehicle(id,finishes[id],240,142,16,side*16,0,100,0);
   assert((surface[123*W+240-side*57]==RGB(0x646177))==(id==SOLVIA));
  }
 }
 // The rear plate swings opposite the turn and recentres in the new lane.
 for(int dir=-1;dir<=1;dir+=2){
  reset(PLAY);
  for(int i=0;i<10;i++){
   step(i?0:dir);render();
   int x=240+xpos;
   if(i==3){
    assert(surface[261*W+x-dir*27]==RGB(WHITE));
    assert(surface[261*W+x+dir*12]!=RGB(WHITE));
   }
  }
  assert(xpos==128*dir&&!steer);
  assert(surface[261*W+240+xpos+10]==RGB(WHITE));
 }
 polish=0;reset(PLAY);
 int seen=0;
 int low=0,high=0;
 for(int i=0;i<20000;i++){
  Row row=traffic[passed%5];
  assert(row.mask>0&&row.mask<7);
  int target=lane;
  if(row.mask&(1<<(lane+1))){
   target=-1;while(row.mask&(1<<(target+1)))target++;
  }
  step(target>lane?1:target<lane?-1:0);
  assert(mode==PLAY);
  assert(audioBlock()>0);
  high=max(bend,high);low=min(bend,low);
  if(bounce<0)seen|=1;
  if(bounce>0)seen|=2;
  if(steer<0)seen|=4;
  if(steer>0)seen|=8;
  if(i%13==0){
   int before=dist;
   driver=i%2;render();
   assert(offsetY==0&&before==dist&&mode==PLAY);
  }
 }
 printf("%d %d %d %d %d\n",low,high,speed,dist,passed);
 assert(seen==15&&kmh==172);
 assert(low==-50&&high==50&&speed==16&&passed>700);
 for(model=0;model<MODEL_COUNT;model++)for(int camera=0;camera<2;camera++){
  driver=camera;
  reset(PLAY);
  lane=camera?1:-1;
  traffic[0].mask=1<<(lane+1);
  while(mode==PLAY&&frames<120)step(0);
  // The rear tyres extend below the floor.
  vehicle(model,finishes[model],240,238,16,0,0,100,6);
  assert(depths[276*W+200]>-30000&&depths[276*W+280]>-30000);
  assert(depths[276*W+240]==-30000);
  assert(best>=dist/10);
  int score=dist;
  for(int i=0;i<CRASH_FRAMES;i++){
   input(0,0,1,0,0);
   assert(mode==CRASH&&dist==score&&crashFrame==i);
   assert(!cockpitView()&&driver==camera);
   render();advanceCrash(1);
  }
  assert(mode==GAME_OVER&&score==dist);render();
  input(0,0,1,0,0);
  assert(mode==COUNTDOWN&&!dist&&cockpitView()==camera);
 }
}
