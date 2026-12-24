// Signed 16-bit mono PCM. One block is one driving step at 30 Hz.
#include "audio_samples.h"
enum { RATE=22050, BLOCK=RATE/SECOND, BUFFER_COUNT=5, EIGHTH=RATE/4, UNIT=4096 };
#define FRAMES(pcm) ((int)(sizeof(pcm)/sizeof((pcm)[0])))
static UInt chime,noiseSeed=1,bass,lead,pad,kick;
static int beat,sample;

static int triangle(UInt phase){
 int x=phase>>23;
 return x<256?x-128:383-x;
}
static int score(int noise){
 // Eight bars at 120 BPM. Frequencies are rounded to whole Hz.
 static const Byte roots[]={55,44,65,49,55,44,65,49};
 static const unsigned short notes[][8]={
  {330,0,440,494,523,0,494,440},{262,0,330,392,440,0,330,0},
  {392,0,330,294,262,0,294,330},{294,0,392,440,494,0,392,0},
  {440,0,523,659,587,0,523,494},{440,0,392,330,349,0,392,440},
  {523,0,494,392,330,0,392,330},{294,392,494,0,440,0,392,294}
 };
 int bar=beat/8,i=beat%8,root=roots[bar],note=notes[bar][i];
 int env=(EIGHTH-sample)*128/EIGHTH;
 int attack=min(128,sample);
 bass+=194783u*root*(1+(i==3||i==6));
 pad+=194783u*root*3;
 lead+=194783u*note;
 int mix=triangle(bass)*env/1024;
 if(note)mix+=triangle(lead)*min(attack,env)/1024;
 if(!(i&1)){
  kick+=194783u*(46+max(0,160-sample/6));
  mix+=triangle(kick)*env*env/65536;
 }
 int drum=i%4==2?32:8;
 mix+=noise*max(0,drum-sample/96)/128;
 // Ease the bass and percussion in after each reset. The pad is continuous.
 mix=mix*attack/128+triangle(pad)/24;
 if(++sample==EIGHTH+(beat&1)){
  sample=0;beat=(beat+1)%64;lead=kick=0;
 }
 return mix;
}

#include "music.h"

// A new cue can start immediately while the previous one fades over 6 ms.
typedef struct {const short *data;int left;} Clip;
static Clip effect,tail;
static int fade;
static void playEffect(const short *data,int length){
 if(effect.left&&!fade){
  tail=effect;
  fade=128;
 }
 effect=(Clip){data,length};
}
static int settingValue(void){
 if(settingTab==LANGUAGE)return polish;
 if(settingTab==GRAPHICS)return settingRow==1?snowOn:pendingSize;
 return settingRow==1?musicVolume:musicOn;
}

enum { PASS_END=FRAMES(passingPCM)*UNIT };
static int motorPhase,roadPhase,motorRate=2400;
static int musicGain,motorGain,roadGain,cueGain;
static int passPhase=PASS_END,passRate,passGain,passLevel,lastPass=-1;

static void approachTraffic(void){
 Row r=traffic[passed%5];
 // Start early enough for the queued blocks and the approach in the recording.
 int rate=3410+6*kmh+190*r.color;
 if(lastPass!=passed&&r.z<=speed*(10*UNIT/rate+BUFFER_COUNT-1)){
  lastPass=passed;passPhase=0;passRate=rate;
 }
 // Hold the final distance while this row is recycled behind the player.
 if(lastPass!=passed)return;
 int gap=256,cars=0;
 for(int i=0;i<3;i++)if(r.mask&(1<<i)){
  gap=min(gap,absval(xpos-(i-1)*128));cars++;
 }
 passLevel=3550+kmh*4-gap*9+400*(cars-1);
}

static int audioState(void){
 return prompting()?previousMode:mode;
}
// Observe input even when all Sound Manager buffers are busy or the channel is idle.
static void audioEvents(void){
 static int previous,tab,row,value;
 int state=audioState();
 if(state==SETTINGS){
  int current=settingValue();
  if(previous==SETTINGS){
   if(tab!=settingTab)playEffect(tabPCM,FRAMES(tabPCM));
   else if(row!=settingRow)playEffect(cursorPCM,FRAMES(cursorPCM));
   else if(value!=current)playEffect(adjustPCM,FRAMES(adjustPCM));
  }
  tab=settingTab;row=settingRow;value=current;
 }
 if(state!=previous){
  if(state==CRASH)playEffect(collisionPCM,FRAMES(collisionPCM));
  else if(state==GAME_OVER)playEffect(resultsPCM,FRAMES(resultsPCM));
  else if(previous==CRASH||previous==GAME_OVER)playEffect(0,0);
  if(state==COUNTDOWN||state==MENU){
   lastPass=-1;passPhase=PASS_END;
  }
 }
 if(mode==PLAY)approachTraffic();
 previous=state;
}

static int approach(int value,int target,int step){
 return value+max(-step,min(step,target-value));
}
// Keep the fractional position through changes of speed and at the loop seam.
static int readPCM(const short *data,int frames,int *phase,int rate,int loop){
 int i=*phase/UNIT,f=*phase%UNIT;
 int next=i+1<frames?i+1:0;
 int v=data[i]+(data[next]-data[i])*f/UNIT;
 *phase+=rate;
 if(loop&&*phase>=frames*UNIT)*phase-=frames*UNIT;
 return v;
}
static int needsAudio(void){
 return musicOn||musicGain||effect.left||fade||
        mode==COUNTDOWN||mode==PLAY||motorGain||roadGain||passGain||cueGain;
}
static void mixBlock(short *out,int active){
 int driving=active&&mode==PLAY,starting=active&&mode==COUNTDOWN;
 int state=audioState();
 int volume=state==PLAY||state==PAUSE?235:320;
 // Bring the score back gradually under the last second of the results cue.
 if(state==CRASH)volume=55;
 if(state==GAME_OVER)volume=320-265*min(RATE,effect.left)/RATE;
 int musicTarget=musicOn?musicVolume*volume:0;
 int motorTarget=starting?720:driving?1900+kmh*4:0;
 static const int idle[MODEL_COUNT]={2400,2700,2540,2220};
 int targetRate=idle[model]+kmh*29;
 int roadTarget=driving?650+kmh*4+absval(steer)*12:0;
 if(driver)roadTarget=roadTarget*2/3;
 int cue=cueSamples&&(starting||driving);
 for(int i=0;i<BLOCK;i++){
  int value=0;
  musicGain=approach(musicGain,musicTarget,2);
  if(musicGain||musicOn)value=musicSample()*musicGain/UNIT;
  if(cueGain||(cue&&cueSamples)){
   cueGain=approach(cueGain,cue?min(62,cueSamples/24):0,1);
   chime+=194783u*(startFrame>=START_FRAME?1320:660);
   value+=triangle(chime)*cueGain;
   if(cue&&cueSamples)cueSamples--;
  }
  motorGain=approach(motorGain,motorTarget,2);
  roadGain=approach(roadGain,roadTarget,2);
  if(motorGain){
   motorRate=approach(motorRate,targetRate,1);
   value+=readPCM(motorPCM,FRAMES(motorPCM),&motorPhase,motorRate,1)*motorGain/UNIT;
  }
  if(roadGain)
   value+=readPCM(roadPCM,FRAMES(roadPCM),&roadPhase,3000+kmh*10,1)*roadGain/UNIT;
  if(passPhase<PASS_END){
   passGain=approach(passGain,driving?passLevel:0,4);
   if(passGain)value+=readPCM(passingPCM,FRAMES(passingPCM),&passPhase,passRate,0)*passGain/UNIT;
  }else passGain=0;
  if(effect.left){value+=*effect.data++;effect.left--;}
  if(fade){
   if(tail.left){value+=*tail.data++*fade/128;tail.left--;}
   fade--;
  }
  // Soften only loud peaks where several sounds coincide.
  int excess=absval(value)-24576;
  if(excess>0)value=(value<0?-1:1)*(24576+excess*8192/(8192+excess));
  out[i]=value;
 }
}
