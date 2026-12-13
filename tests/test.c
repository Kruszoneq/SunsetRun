#include "game.c"
#include "audio.h"
#include <assert.h>
#include <stdio.h>
static Pixel surface[W*H];
int main(void){
 Byte pcm[BLOCK];
 mode=MENU;
 for(int i=0;i<480;i++)mixBlock(pcm);
 assert(!beat&&!sample);
 musicOn=0;mixBlock(pcm);
 for(int i=0;i<BLOCK;i++)assert(pcm[i]==128);
 reset(PLAY);
 for(int i=0;i<3;i++){
  if(i==1)traffic[0].z=0;
  if(i==2)mode=CRASH;
  mixBlock(pcm);
  int peak=0;
  for(int j=0;j<BLOCK;j++)peak=max(peak,absval(pcm[j]-128));
  assert(peak>10+i*20);
 }
 for(int i=0;i<CRASH_FRAMES;i++)mixBlock(pcm);
 musicOn=1;
 pixels=surface;pitch=W;seed=1;
 for(int w=480;w<=1600;w+=16){
  int h=w*3/4;
  listSizes(w,h);
  assert(sizeCount>0&&sizes[sizeCount-1].w==w&&sizes[sizeCount-1].h==h);
  for(int j=0;j<sizeCount;j++)assert(sizes[j].w<=w&&sizes[j].h<=h);
  changeSize(99);assert(pendingSize==sizeCount-1);
  changeSize(-99);assert(!pendingSize);
 }
 listSizes(800,600);
 // The entire LCD must stay clear of both gloves, spokes and rim.
 for(int v=0;v<=180;v+=5){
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
 for(polish=0;polish<2;polish++){
  openSettings();
  for(int t=0;t<PANEL_TICKS;t++){render();advancePanel(1);}
  render();assert(!sliding());
  closePanel();
  for(int t=0;t<PANEL_TICKS;t++){render();advancePanel(1);}
  assert(mode==MENU&&!offsetY);
  reset(MENU);
  int up=0,down=0;
  for(int i=0;i<4032;i++){
   rollMenu(1);
   if(bounce<0)up++;
   if(bounce>0)down++;
   if(i<100)render();
   assert(mode==MENU&&dist==0&&best==0&&passed==0&&kmh==0);
  }
  assert(up&&down&&preview==0);
  input(0,0,1,0,0);
  musicOn=0;
  for(int i=0;i<START_FRAME;i++){
   assert(mode==COUNTDOWN&&!dist&&!frames);
   render();mixBlock(pcm);
   if(i%SECOND==0)assert(pcm[0]!=128||pcm[1]!=128);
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
 winter=1;
 for(int i=1;i<=FADE_FRAMES;i++){
  int before=winterWeight();
  rollMenu(1);render();
  assert(winterWeight()>before);
 }
 assert(winterWeight()==256);
 winter=0;rollMenu(3);assert(season==FADE_FRAMES-3);
 winter=1;rollMenu(3);assert(season==FADE_FRAMES);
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
 // The rear plate swings opposite the turn and recentres in the new lane.
 for(int dir=-1;dir<=1;dir+=2){
  reset(PLAY);
  for(int i=0;i<10;i++){
   step(i?0:dir);render();
   int x=240+xpos;
   if(i==3){
    assert(surface[259*W+x-dir*16]==RGB(WHITE));
    assert(surface[259*W+x+dir*12]!=RGB(WHITE));
   }
  }
  assert(xpos==128*dir&&!steer);
  assert(surface[259*W+240+xpos+12]==RGB(WHITE));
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
 for(int camera=0;camera<2;camera++){
  driver=camera;
  reset(PLAY);
  lane=camera?1:-1;
  traffic[0].mask=1<<(lane+1);
  while(mode==PLAY&&frames<120)step(0);
  // Only the two tyres reach the bottom of the rotating sprite.
  assert(sprite[74*108+20]&&sprite[74*108+88]);
  assert(!sprite[74*108+54]&&!sprite[74*108+1]);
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
