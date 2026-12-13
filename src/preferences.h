// Mac OS 9 Script Manager and File Manager, using the system Preferences folder.
extern int GetScriptVariable(short,short);
extern short FindFolder(short,UInt,Byte,short*,int*);
extern short HOpenDF(short,int,const char*,signed char,short*);
extern short HCreate(short,int,const char*,UInt,UInt);
extern short FSRead(short,int*,void*),FSWrite(short,int*,const void*),FSClose(short);

static int preference(int writing){
 const char *name="\020Sunset Run Prefs";
 short volume,file;
 int dir,count=writing?9:5;
 Byte record[9]={'S','n','R','9',(Byte)polish,(Byte)(savedW>>8),(Byte)savedW,(Byte)(savedH>>8),(Byte)savedH};
 if(FindFolder(-32768,0x70726566,writing,&volume,&dir))return 0;
 short err=HOpenDF(volume,dir,name,writing?2:1,&file);
 if(writing&&err==-43){
  if(HCreate(volume,dir,name,0x536e5239,0x70726566))return 0;
  err=HOpenDF(volume,dir,name,2,&file);
 }
 if(err)return 0;
 err=writing?FSWrite(file,&count,record):FSRead(file,&count,record);
 // Earlier releases stored only the five-byte language record.
 if(!writing&&!err&&count==5){
  int extra=4;
  if(!FSRead(file,&extra,record+5)&&extra==4){
   savedW=record[5]*256+record[6];savedH=record[7]*256+record[8];
  }
 }
 if(FSClose(file)||err||count!=(writing?9:5))return 0;
 if(record[0]!='S'||record[1]!='n'||record[2]!='R'||record[3]!='9'||record[4]>1)return 0;
 polish=record[4];
 return 1;
}
static void choose(int pl){
 settingRow=0;polish=pl;
 saveError=!preference(1);
}
