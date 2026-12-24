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
extern UInt TickCount(void);
extern UInt soundVector[];
extern void *NewRoutineDescriptor(void *,UInt,Byte);
extern void DisposeRoutineDescriptor(void *);
static void *callback;
static void *channel;
static struct {
 SoundHeader header;
 short samples[BLOCK];
 volatile Byte busy;
} buffers[BUFFER_COUNT];
static int nextBuffer;

// Called at interrupt time via the CFM transition vector in tools/build.py.
void soundDone(void *unused,SoundCommand *command){
 (void)unused;
 *(volatile Byte *)command->param2=0;
}
static void stopSound(void){
 if(channel)SndDisposeChannel(channel,1);
 channel=0;
 for(int i=0;i<BUFFER_COUNT;i++)buffers[i].busy=0;
}
static void pumpSound(int active){
 static int failed;
 static UInt failedAt;
 // A temporary Sound Manager error should not silence the whole session.
 if(failed){
  if(TickCount()-failedAt<60)return;
  failed=0;
 }
 if(!active){
  // Keep the music queue intact when switching applications.
  motorGain=roadGain=passGain=cueGain=0;
  effect.left=fade=0;
  if(!musicOn){
   if(channel)stopSound();
   musicGain=0;
   return;
  }
 }else audioEvents();
 if(!needsAudio()){
  // Let the last queued fade or short effect finish before disposing the channel.
  for(int i=0;i<BUFFER_COUNT;i++)if(buffers[i].busy)return;
  if(channel)stopSound();
  return;
 }
 // Mixed Mode UPP for a Pascal procedure with two pointer arguments on PowerPC.
 if(!callback)callback=NewRoutineDescriptor(soundVector,0x3c0,1);
 if(!callback)goto unavailable;
 // sampledSynth, initMono
 if(!channel&&SndNewChannel(&channel,5,0x80,callback)){
  channel=0;goto unavailable;
 }
 for(int i=0;i<BUFFER_COUNT&&needsAudio();i++){
  int n=nextBuffer;
  if(buffers[n].busy)break;
  mixBlock(buffers[n].samples,active);
  SoundHeader *h=&buffers[n].header;
  h->data=buffers[n].samples;h->channels=1;h->rate=RATE<<16;
  h->encoding=0xff;h->baseNote=60;h->frames=BLOCK;h->bits=16;
  // 22050 as an 80-bit extended float. All reserved bytes stay zero.
  h->aiffRate[0]=0x40;h->aiffRate[1]=0x0d;h->aiffRate[2]=0xac;h->aiffRate[3]=0x44;
  buffers[n].busy=1;
  SoundCommand play={81,0,&buffers[n].header},done={13,0,(void *)&buffers[n].busy};
  if(SndDoCommand(channel,&play,1)||SndDoCommand(channel,&done,1)){
   stopSound();goto unavailable;
  }
  nextBuffer=(n+1)%BUFFER_COUNT;
 }
 return;
unavailable:
 musicGain=motorGain=roadGain=passGain=cueGain=0;
 effect.left=fade=0;
 failed=1;failedAt=TickCount();
}
