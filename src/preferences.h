// Mac OS 9 Script Manager and File Manager, using the system Preferences folder.
extern int GetScriptVariable(short,short);
extern short FindFolder(short,UInt,Byte,short*,int*);
extern short HOpenDF(short,int,const char*,signed char,short*);
extern short HCreate(short,int,const char*,UInt,UInt);
extern short FSRead(short,int*,void*),FSWrite(short,int*,const void*),FSClose(short);

static int preference(int writing){
 const char *name="\020Sunset Run Prefs";
 short volume,file;
 int dir,count=writing?12:5;
 Byte record[12]={'S','n','R','9',(Byte)polish,(Byte)(savedW>>8),(Byte)savedW,(Byte)(savedH>>8),(Byte)savedH,(Byte)musicOn,(Byte)musicVolume,(Byte)((route&1)|snowOn<<1|model<<2|(route>>1)<<4)};
 if(FindFolder(-32768,0x70726566,writing,&volume,&dir))return 0;
 short err=HOpenDF(volume,dir,name,writing?2:1,&file);
 if(writing&&err==-43){
  if(HCreate(volume,dir,name,0x536e5239,0x70726566))return 0;
  err=HOpenDF(volume,dir,name,2,&file);
 }
 if(err)return 0;
 err=writing?FSWrite(file,&count,record):FSRead(file,&count,record);
 // Older files end after the language (5 bytes), resolution (9 bytes) or music (11 bytes).
 if(!err&&count==(writing?12:5)&&record[0]=='S'&&record[1]=='n'&&record[2]=='R'&&record[3]=='9'&&record[4]<=1){
  if(writing)return !FSClose(file);
  polish=record[4];
  int extra=4;
  if(!FSRead(file,&extra,record+5)&&extra==4){
   savedW=record[5]*256+record[6];savedH=record[7]*256+record[8];
   extra=2;
   if(!FSRead(file,&extra,record+9)&&extra==2&&record[9]<=1&&record[10]<=10){
    musicOn=record[9];musicVolume=record[10];
    extra=1;
    if(!FSRead(file,&extra,record+11)&&extra==1){
     // Bit zero preserves old summer/winter saves. Bits 4 and 5 extend the map index.
     int id=(record[11]&1)|((record[11]>>4)<<1);
     if(id<MAP_COUNT)route=id;
     snowOn=(record[11]>>1)&1;model=(record[11]>>2)&3;
    }
   }
  }
  return !FSClose(file);
 }
 FSClose(file);
 return 0;
}
