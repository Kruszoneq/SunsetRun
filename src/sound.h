// Classic Sound Manager standard sampled sound header and command.
typedef struct {
 Byte *data;
 UInt length,rate,loopStart,loopEnd;
 Byte encoding,baseNote;
} SoundHeader;
typedef struct {short cmd,param1;void *param2;} SoundCommand;
extern short SndNewChannel(void **,short,int,void *);
extern short SndDoCommand(void *,SoundCommand *,Byte);
extern short SndDisposeChannel(void *,Byte);
extern UInt soundVector[];
extern void *NewRoutineDescriptor(void *,UInt,Byte);
extern void DisposeRoutineDescriptor(void *);
static void *callback;
static void *channel;
static struct {
 SoundHeader header;
 volatile Byte busy;
 Byte samples[BLOCK];
} buffers[3];
static int nextBuffer;

// Called at interrupt time via the CFM transition vector in tools/build.py.
void soundDone(void *unused,SoundCommand *command){
 *(volatile Byte *)command->param2=0;
}
static void stopSound(void){
 if(channel)SndDisposeChannel(channel,1);
 channel=0;
 for(int i=0;i<3;i++)buffers[i].busy=0;
}
static void pumpSound(int active){
 static int failed;
 if(failed)return;
 int paused=mode==PAUSE||(prompting()&&previousMode==PAUSE);
 if(!active||paused||(!musicOn&&mode!=COUNTDOWN&&mode!=PLAY&&mode!=CRASH)){
  if(channel)stopSound();
  return;
 }
 // Mixed Mode UPP for a Pascal procedure with two pointer arguments on PowerPC.
 if(!callback)callback=NewRoutineDescriptor(soundVector,0x3c0,1);
 if(!callback){failed=1;return;}
 // sampledSynth, initMono
 if(!channel&&SndNewChannel(&channel,5,0x80,callback)){
  channel=0;failed=1;return;
 }
 for(int i=0;i<3;i++){
  int n=nextBuffer;
  if(buffers[n].busy)break;
  mixBlock(buffers[n].samples);
  buffers[n].header=(SoundHeader){buffers[n].samples,BLOCK,RATE<<16,0,0,0,60};
  buffers[n].busy=1;
  SoundCommand play={81,0,&buffers[n].header},done={13,0,(void *)&buffers[n].busy};
  if(SndDoCommand(channel,&play,1)||SndDoCommand(channel,&done,1)){
   stopSound();failed=1;return;
  }
  nextBuffer=(n+1)%3;
 }
}
