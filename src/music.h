// Track zero is the original score. Decode the other tracks directly from
// embedded 1024-byte mono IMA WAV blocks, even during a crossfade.
enum { TRACK_COUNT=1+FRAMES(recordings), TRACK_TIME=600*RATE, CROSSFADE=4*RATE };
typedef struct {int track,frame,value,index;} MusicStream;
static MusicStream currentMusic,outgoingMusic={.track=-1};
static int musicTime,unplayed;
static UInt musicSeed;

static int nextTrack(int previous){
 static int order[TRACK_COUNT];
 if(!unplayed){
  for(int i=0;i<TRACK_COUNT;i++)order[i]=i;
  unplayed=TRACK_COUNT;
 }
 // Shuffle independently of traffic. Avoid a repeat between two rounds.
 int i;
 do{
  musicSeed=musicSeed*1664525u+1013904223u;
  i=(musicSeed>>8)%unplayed;
 }while(order[i]==previous);
 int track=order[i];
 order[i]=order[--unplayed];
 return track;
}
static void advanceMusic(void){
 currentMusic=(MusicStream){.track=nextTrack(outgoingMusic.track)};
 musicTime=0;
 if(!currentMusic.track){
  beat=sample=0;
  bass=lead=pad=kick=0;
 }
}
static void startMusic(UInt ticks){
 musicSeed=ticks;
 unplayed=0;
 outgoingMusic=(MusicStream){.track=-1};
 advanceMusic();
}

static int readMusic(MusicStream *stream){
 if(!stream->track){
  noiseSeed=noiseSeed*1664525u+1013904223u;
  return score((int)(noiseSeed>>24)-128)*256;
 }
 static const short steps[]={
  7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,
  66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,
  371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,
  1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,
  6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,
  20350,22385,24623,27086,29794,32767
 };
 static const int adjust[]={-1,-1,-1,-1,2,4,6,8};
 int id=stream->track-1,frame=stream->frame;
 if(++stream->frame==recordings[id].frames)stream->frame=0;
 const Byte *block=musicData+recordings[id].offset+frame/2041*1024;
 int n=frame%2041;
 // Each block starts with a little-endian predictor and step index.
 if(!n){
  stream->index=block[2];
  return stream->value=(short)(block[0]|block[1]<<8);
 }
 int pair=block[4+(n-1)/2],code=n&1?pair&15:pair>>4;
 int step=steps[stream->index],delta=step>>3;
 if(code&1)delta+=step>>2;
 if(code&2)delta+=step>>1;
 if(code&4)delta+=step;
 stream->index=max(0,min(88,stream->index+adjust[code&7]));
 stream->value=max(-32768,min(32767,stream->value+(code&8?-delta:delta)));
 return stream->value;
}

static int musicSample(void){
 if(musicTime==TRACK_TIME){
  outgoingMusic=currentMusic;
  advanceMusic();
 }
 int value=readMusic(&currentMusic);
 if(outgoingMusic.track>=0&&musicTime<CROSSFADE){
  // Approximate equal power with symmetric integer curves.
  int x=musicTime*UNIT/CROSSFADE;
  int lift=7*x*(UNIT-x)/(8*UNIT);
  value=(value*(x+lift)+readMusic(&outgoingMusic)*(UNIT-x+lift))/UNIT;
 }
 musicTime++;
 return value;
}
