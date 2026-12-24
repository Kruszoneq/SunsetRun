// Sound Manager ExtSoundHeader uses two-byte alignment, including numFrames.
typedef struct __attribute__((packed,aligned(2))) {
 short *data;
 UInt channels,rate,loopStart,loopEnd;
 Byte encoding,baseNote;
 UInt frames;
 Byte aiffRate[10];
 UInt markers,instruments,recording;
 unsigned short bits,reserved;
 UInt future[3];
} SoundHeader;
_Static_assert(sizeof(SoundHeader)==64,"Unexpected ExtSoundHeader layout");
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
 short samples[BLOCK];
 volatile Byte busy;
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
 if(!active){
  if(channel)stopSound();
  // The queued audio was discarded. Never replay its release on reactivation.
  musicGain=motorGain=roadGain=passGain=cueGain=0;
  effect.left=fade=0;
  return;
 }
 audioEvents();
 if(!needsAudio()){
  // Let the last queued fade or short effect finish before disposing the channel.
  if(channel&&!buffers[0].busy&&!buffers[1].busy&&!buffers[2].busy)stopSound();
  return;
 }
 // Mixed Mode UPP for a Pascal procedure with two pointer arguments on PowerPC.
 if(!callback)callback=NewRoutineDescriptor(soundVector,0x3c0,1);
 if(!callback){failed=1;return;}
 // sampledSynth, initMono
 if(!channel&&SndNewChannel(&channel,5,0x80,callback)){
  channel=0;failed=1;return;
 }
 for(int i=0;i<3&&needsAudio();i++){
  int n=nextBuffer;
  if(buffers[n].busy)break;
  mixBlock(buffers[n].samples);
  SoundHeader *h=&buffers[n].header;
  h->data=buffers[n].samples;h->channels=1;h->rate=RATE<<16;
  h->encoding=0xff;h->baseNote=60;h->frames=BLOCK;h->bits=16;
  // 22050 as an 80-bit extended float. All reserved bytes stay zero.
  h->aiffRate[0]=0x40;h->aiffRate[1]=0x0d;h->aiffRate[2]=0xac;h->aiffRate[3]=0x44;
  buffers[n].busy=1;
  SoundCommand play={81,0,&buffers[n].header},done={13,0,(void *)&buffers[n].busy};
  if(SndDoCommand(channel,&play,1)||SndDoCommand(channel,&done,1)){
   stopSound();failed=1;return;
  }
  nextBuffer=(n+1)%3;
 }
}
