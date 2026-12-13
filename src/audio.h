// Original score and procedural effects for Sunset Run, under the repository MIT licence.
// Unsigned 8-bit mono PCM. One block is one driving step at 30 Hz.
enum { RATE=22050, BLOCK=735, EIGHTH=RATE/4 };
static UInt chime;
static UInt noiseSeed=1,motor,passing,bass,lead,pad,kick,impact;
static int hiss,rumble,beat,sample,crashSample,wasCrashing;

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
 int mix=triangle(bass)*env/1024+triangle(pad)/24;
 if(note)mix+=triangle(lead)*min(attack,env)/1024;
 if(!(i&1)){
  kick+=194783u*(46+max(0,160-sample/6));
  mix+=triangle(kick)*env*env/65536;
 }
 int drum=i%4==2?32:8;
 mix+=noise*max(0,drum-sample/96)/128;
 if(++sample==EIGHTH+(beat&1)){
  sample=0;beat=(beat+1)%64;lead=kick=0;
 }
 return mix;
}
static void mixBlock(Byte *out){
 int driving=mode==PLAY,crashing=mode==CRASH;
 if(crashing&&!wasCrashing)crashSample=0;
 wasCrashing=crashing;
 int z=traffic[passed%5].z;
 int proximity=max(0,96-absval(z+2));
 for(int i=0;i<BLOCK;i++){
  noiseSeed=noiseSeed*1664525u+1013904223u;
  int noise=(int)(noiseSeed>>24)-128;
  hiss+=(noise-hiss)/4;
  rumble+=(noise-rumble)/16;
  int value=musicOn?score(noise)*musicVolume/10:0;
  if(cueSamples&&(mode==COUNTDOWN||driving)){
   chime+=194783u*(driving?1320:660);
   value+=triangle(chime)*min(128,cueSamples/16)/320;
   cueSamples--;
  }
  if(driving){
   motor+=194783u*(44+kmh/2+rumble/8);
   value+=triangle(motor)/10+triangle(motor*2)/14+triangle(motor*4)/28+rumble/3;
   passing+=194783u*(205+max(-80,min(80,z)));
   value+=(triangle(passing)/4+hiss)*proximity/128;
  }
  if(crashing){
   // A sharp impact followed by two softer bounces and a gravel scrape.
   int t=crashSample++;
   int age=t>=16000?t-16000:t>=8200?t-8200:t;
   int env=max(0,128-age/53)/(t>=16000?3:t>=8200?2:1);
   impact+=194783u*(48+env);
   value+=(triangle(impact)/2+noise/2+rumble)*env/128+hiss*max(0,32000-t)/64000;
  }
  out[i]=max(0,min(255,128+value));
 }
}
