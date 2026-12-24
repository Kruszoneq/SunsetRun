import subprocess
from pathlib import Path
if not __debug__:
 raise RuntimeError("Enable Python assertions for verification")
captures=Path('build/screens')
captures.mkdir(parents=True,exist_ok=True)
proc=subprocess.Popen('qemu-system-ppc -M mac99 -cpu 750 -display none -S -gdb stdio -nodefaults'.split(),stdin=subprocess.PIPE,stdout=subprocess.PIPE)
def g(msg):
 def take():
  b=proc.stdout.read(1);assert b;return b
 proc.stdin.write(b'$'+msg.encode()+b'#%02x'%(sum(msg.encode())%256));proc.stdin.flush()
 assert take()==b'+'
 assert take()==b'$'
 r=b''
 while (b:=take())!=b'#':r+=b
 proc.stdout.read(2);proc.stdin.write(b'+');proc.stdin.flush()
 return r.decode()
import atexit
atexit.register(proc.kill)
g('qSupported')
g('qXfer:features:read:target.xml:0,fff')
class CPU:
 def mem_write(self,p,b):
  # Keep large code sections within the GDB packet size.
  for i in range(0,len(b),8192):
   chunk=b[i:i+8192]
   assert g(f'M{p+i:x},{len(chunk):x}:'+chunk.hex())=='OK'
 def mem_read(self,p,n):return b''.join(bytes.fromhex(g(f'm{p+i:x},{min(8192,n-i):x}')) for i in range(0,n,8192))
 def reg_write(self,r,v):assert g(f'P{r:x}={v:08x}')=='OK'
 def reg_read(self,r):return int(g(f'p{r:x}'),16)
u=CPU()
from macresources import parse_file
import struct,binascii,wave
def read(b,p,fmt='I'):return struct.unpack_from('>'+fmt,b,p)
def word(v):return struct.pack('>I',v)
release=Path('VERSION').read_text().strip()
b=Path(f'dist/Sunset-Run-v{release}.bin').read_bytes()
assert read(b,124,'H')[0]==binascii.crc_hqx(b[:124],0)
s,r=read(b,83,'II')
rs=128+((s+127)//128)*128
icons={}
for res in parse_file(b[rs:rs+r]):
 icons[res.type,res.id]=res.data
 print(res.type,res.id,len(res.data))
 if res.type==b'TEXT':assert res.data.replace(b'\r',b'\n')==Path('LICENSE').read_bytes()
vers=icons[b'vers',1]
major,minor=map(int,release.split('.'))
end=7+len(release)
assert vers[:end]==bytes([major,minor<<4,0x80,0,0,0,len(release)])+release.encode()
assert vers[end]==len(vers)-end-1 and vers[end+1:].decode('mac_roman')==f'Sunset Run {release}, © 2026 Krystian Pierz'
assert b[73]&0x20 and b[65:69]==b'APPL'
creator,version,count=read(icons[b'BNDL',128],0,'4sHH')
assert creator==b[69:73] and (creator,version) in icons and count==1
for offset,kind in [(8,b'ICN#'),(18,b'FREF')]:
 assert read(icons[b'BNDL',128],offset,'4sHHH')==(kind,0,0,128)
assert icons[b'FREF',128]==b'APPL\0\0\0'
for prefix,size in [(b'icl',32),(b'ics',16)]:
 mono=icons[b'ICN#' if size==32 else b'ics#',128]
 assert len(mono)==size*size//4
 mask=mono[len(mono)//2:]
 assert any(mask) and not all(x==255 for x in mask)
 for depth in (4,8):
  data=icons[prefix+str(depth).encode(),128]
  assert len(data)==size*size*depth//8
p=b[128:128+s];assert p[:12]==b'Joy!peffpwpc'
def sec(i):
 n,off=read(p,40+i*28+16,'II');return p[off:off+n]
c=sec(0);d=bytearray(sec(1));l=sec(2)
preferred,minimum=read(icons[b'SIZE',-1],2,'II')
assert preferred>=minimum>=len(d)+2*480*320*2+65536
_,_,_,_,_,_,_,n,_,rel,st,_,_,_=read(l,0,'14I')
syms=[l[st+(read(l,104+4*i)[0]&0xffffff):].split(b'\0')[0].decode() for i in range(n)]
assert l[st:st+22]==b'InterfaceLib\0MenusLib\0'
assert syms[-2:]==['HideMenuBar','ShowMenuBar']
# The data section now includes the PCM clips. Keep it clear of the mock Toolbox.
C,D,T,F=0x10000,0x200000,0x50000,0x60000
u.mem_write(C,c)
pos=idx=0
for ins in read(l,rel,'5H'):
 for _ in range((ins&511)+1):
  base={32:C,33:D,37:T+idx*8}[ins>>9]
  if ins>>9==37:
   u.mem_write(base,word(F+8*idx)+word(1234));idx+=1
  d[pos:pos+4]=word(base+read(d,pos)[0]);pos+=4
assert idx==len(syms)
u.mem_write(D,bytes(d))
u.reg_write(1,0x1f0000)
u.reg_write(2,read(d,4)[0])
pm=0x70000;buf=0x80000
u.mem_write(pm,word(pm+16));u.mem_write(pm+16,word(buf)+bytes.fromhex('83c0'))
u.mem_write(F,b''.join(word(0x39600000+i)+word(0x48000000+0x400-8*i-4) for i in range(n)))
u.mem_write(F+1024,word(0x4e800020))
assert g(f'Z0,{F+1024:x},4')=='OK'
# Allow panels to settle between scripted inputs without changing capture IDs.
waits={'':(94,97,101,121,122,125),'scale':(79,84,85,86),
       'music':(79,),'volume':(79,80),'winter':(79,81,101,109),'summer':(79,82,83,85)}
starts={'':(130,301),'scale':(129,),'retry':(81,235),'quit':(79,)}
tick=frame=0
events={4:49,5:8,8:124,14:35,17:49,22:123,40:8,50:8,175:49,186:53,187:36,190:12,191:36}
events={k+126:v for k,v in events.items()}
events.update({211:8,106:37,121:53,122:1,123:126,124:125,125:36})
clicks={79:(240,210),80:(415,306),94:(428,19),97:(320,305),99:(240,195),101:(429,17)}
screens={}
stored=None
systemLanguage=0
hidden=False
size=(480,320)
origin=(160,140)
bounds=(0,0,320,480)
queued=[]
tabAudio=bytearray()
def hook(u,pc,instruction_size,user):
 global tick,frame,elapsed,delay,stored,hidden,size,origin,bounds
 f=syms[(pc-F)//4]
 a,b=[u.reg_read(i) for i in (3,4)]
 v=0
 if f=='NewRoutineDescriptor':
  assert b==0x3c0 and u.reg_read(5)==1
  callback,toc=read(u.mem_read(a,8),0,'II')
  assert C<=callback<C+len(c) and toc==D+32776
  v=0x77000
 if f=='DisposeRoutineDescriptor':assert a==0x77000 and not queued
 if f=='SndNewChannel':
  assert b==5 and u.reg_read(5)==128 and u.reg_read(6)==0x77000
  # Temporarily deny the first channel, then allow playback after one second.
  if prefix=='system' and tick==0:v=0xffffffff
  else:
   if prefix=='system':assert tick==30
   u.mem_write(a,word(0x76000))
 if f=='SndDoCommand':
  cmd,_,ptr=read(u.mem_read(b,8),0,'HHI')
  assert a==0x76000 and cmd in (81,13)
  if cmd==81:
   header=u.mem_read(ptr,64)
   data,channels,rate=read(header,0,'III')
   assert channels==1 and rate==22050<<16
   assert read(header,20,'BBI')==(255,60,735)
   assert header[26:36]==bytes.fromhex('400dac44')+bytes(6)
   assert read(header,48,'H')[0]==16 and not any(header[50:])
   if tick==0 or (prefix=='quit' and tick in (82,83,86)) or (prefix=='saved' and 60<=tick<70):
    assert len(set(read(u.mem_read(data,1470),0,'735h')))>10
   if prefix=='volume' and tick==80:tabAudio.extend(u.mem_read(data,1470))
  else:
   assert ptr not in queued and len(queued)<5
   queued.append(ptr)
 if f=='SndDisposeChannel':
  if prefix=='quit':assert tick==92
  if prefix=='volume' and tick==80:assert not queued
  assert a==0x76000 and b==1
  queued.clear()
 if f=='GetScriptVariable':
  assert a&65535==65535 and b==28
  v=systemLanguage
 if f=='FindFolder':
  assert b==0x70726566
  u.mem_write(u.reg_read(6),b'\x00\x03');u.mem_write(u.reg_read(7),word(200))
 if f in ('HOpenDF','HCreate'):
  assert u.mem_read(u.reg_read(5),17)==b'\x10Sunset Run Prefs'
  if f=='HCreate':stored=b''
  elif stored is None:v=0xffffffff-42
  else:u.mem_write(u.reg_read(7),b'\x00\x09')
 if f in ('FSRead','FSWrite'):
  count=read(u.mem_read(b,4),0)[0]
  assert a==9
  if f=='FSWrite':
   assert count==12
   stored=u.mem_read(u.reg_read(5),count)
  else:
   start={5:0,4:5,2:9,1:11}[count]
   data=stored[start:start+count]
   if len(data)!=count:v=2**32-39
   else:u.mem_write(u.reg_read(5),data)
 if f=='HideMenuBar':assert not hidden;hidden=True
 if f=='ShowMenuBar':assert hidden;hidden=False
 if f=='SizeWindow':
  size=(b,u.reg_read(5))
  assert size[0]<=800 and size[1]<=600
 if f=='MoveWindow':origin=(b,u.reg_read(5))
 if f=='InitGraf':u.mem_write(a-116,struct.pack('>4H',0,0,600,800))
 if f=='NewCWindow':
  assert read(u.mem_read(b,8),0,'4H')==(140,160,460,640)
  v=0x72000
 if f=='GlobalToLocal':
  y,x=read(u.mem_read(a,4),0,'hh')
  u.mem_write(a,struct.pack('>hh',y-origin[1],x-origin[0]))
 if f=='NewPtr':
  assert a==480*320*2
  v=0x100000
 if f=='DisposePtr':assert a==0x100000
 if f=='NewGWorld':u.mem_write(a,word(0x74000))
 if f=='GetGWorldPixMap':v=pm
 if f=='LockPixels':v=1
 if f=='GetPixBaseAddr':v=buf
 if f=='TickCount':v=elapsed*2
 if f=='WaitNextEvent':
  if prefix=='system' and tick==31:assert len(queued)==5
  if prefix=='saved' and 60<=tick<=70:assert len(queued)==5
  # Simulate a slow frame in the menu. A fifth buffer must still be playing.
  if prefix=='quit' and tick==78:
   assert len(queued)==5
   for _ in range(3):u.mem_write(queued.pop(0),bytes(1))
  if queued:u.mem_write(queued.pop(0),bytes(1))
  elapsed+=1
  if delay:
   delay-=1
   u.reg_write(3,0)
   return
  tick+=1
  # Deactivate and reactivate the window without interrupting playback.
  if prefix=='saved' and tick in (60,70):
   u.mem_write(b,struct.pack('>HIIhhH',8,0,0,0,0,tick==70));v=1
  if tick in starts.get(prefix,()):delay=90
  if tick in waits.get(prefix,()):delay=12
  if tick in clicks:
   x,y=clicks[tick]
   u.mem_write(b,struct.pack('>HIIhhH',1,0,0,origin[1]+bounds[0]+(y*(bounds[2]-bounds[0])+160)//320,origin[0]+bounds[1]+(x*(bounds[3]-bounds[1])+240)//480,0));v=1
  if tick in events:
   u.mem_write(b,struct.pack('>HI',3,events[tick]<<8));v=1
 if f=='CopyBits':
  assert a==pm+16 and b==0x72002
  bounds=read(u.mem_read(u.reg_read(6),8),0,'4H')
  assert bounds[2]<=size[1] and bounds[3]<=size[0]
  frame+=1
  if prefix=='' and tick==130 and delay in (78,48,18):
   # Sample the fifth row of each settled digit. Only 3, 2, 1 light right, left, centre.
   row=u.mem_read(buf+2*(116*480+222),66)
   assert [x for x in (0,16,32) if read(row,2*x,'H')[0]==0x7f2c]==[{78:32,48:0,18:16}[delay]]
  if not delay and ((prefix=="retry" and tick in [120,165,216,233,236]) or tick in [185,270,82,83,84,85,87,88,89,90,120,128,130,162,165,78,79,80,86,92,94,97,99,101,118,126,141,186] or frame==1):
   raw=u.mem_read(buf,480*320*2)
   screens[tick]=raw
   (captures/f'{prefix}{tick}.ppm').write_bytes(b'P6\n480 320\n255\n'+bytes((v>>k&31)*8 for v, in struct.iter_unpack('>H',raw) for k in (10,5,0)))
 if f=='SysBeep':print('beep',tick)
 if f=='ExitToShell':return True
 u.reg_write(3,v)
def play(prefixName):
 global tick,frame,elapsed,delay,prefix,screens
 prefix=prefixName
 tick=frame=elapsed=delay=0
 screens={}
 u.mem_write(D,bytes(d))
 u.reg_write(1,0x1f0000)
 u.reg_write(2,read(d,4)[0])
 u.reg_write(64,read(d,0)[0])
 for i in range(14000):
  result=g('c')
  assert u.reg_read(64)==F+1024,result
  if hook(u,F+4*u.reg_read(11),0,None):break
  u.reg_write(64,u.reg_read(67))
 else:raise AssertionError("Game did not exit")
 assert not queued
 assert tick==max(max(events),max(clicks,default=0))
 print('events',tick,'frames',frame)
play('')
# Both letters of GO appear in turquoise at the start of play.
for x in (208,312):
 assert read(screens[130],2*(108*480+x),'H')[0]==0x33fe
assert screens[78]!=screens[79]==screens[80]==screens[94]
# Both the licence body and the translation notice must change with language.
assert screens[92][74*960:280*960]!=screens[118][74*960:280*960]
assert screens[92][300*960:]!=screens[118][300*960:]
assert screens[86][:480*320]==screens[79][:480*320]
assert screens[86][480*320:]==screens[92][:480*320]
assert tick==317 and frame>40 and stored==b'SnR9\1'+struct.pack('>HHBBB',480,320,1,10,2)
english=screens[78]
clicks={}
events={81:12,82:36}
play('saved')
polish=screens[78]
assert english!=polish
stored=None
systemLanguage=25
play('system')
assert screens[78]==polish
stored=b'SnR9\0'
play('override')
assert screens[78]==english

events={87:99,122:99,129:49,130:99,165:99,170:12,171:36}
clicks={79:(330,305),80:(240,74),81:(396,182),82:(396,182),83:(396,182),84:(233,249),85:(330,305),86:(425,16)}
play('scale')
assert not hidden and size==(800,600) and stored[5:]==struct.pack('>HHBBB',800,600,1,10,2)
assert bounds==(33,0,566,800)
assert screens[82]!=screens[83] and screens[79]==screens[85]
def corner(t):
 return b''.join(screens[t][960*y+16:960*y+116] for y in range(4,18))
assert corner(87)!=corner(120)!=corner(128)==corner(84)
def race_corner(t):
 return b''.join(screens[t][960*y+16:960*y+116] for y in range(54,68))
assert race_corner(162)==corner(120) and race_corner(165)!=corner(120)
events={81:12,82:36}
clicks={}
stored=stored[:9]
play('restart')
assert size==(800,600) and not hidden

# Steer into the first car, then retry from the cockpit using the scaled button.
events={81:49,82:123,83:8,240:12,241:36}
clicks={235:(240,172)}
play('retry')
assert screens[165]!=screens[216]!=screens[233]
assert screens[233]!=screens[236]
def dashboard(frame):
 return screens[frame][310*960:312*960]
assert dashboard(120)==dashboard(236)!=dashboard(165)

# Cancel a quit request during a run, then confirm from the main menu.
events={79:49,82:12,83:8,84:53,86:12,89:53,90:36,91:53}
clicks={87:(158,188),92:(322,188)}
play('quit')
assert screens[82]!=screens[85]
for y in range(110,220):
 assert screens[82][y*960+120:y*960+840]==screens[86][y*960+120:y*960+840]
assert screens[86]!=screens[87]
assert screens[89]!=screens[86]


# Upgrade a nine-byte preference file and adjust music with both input methods.
clicks={}
events={79:1,81:125,83:49,85:48,87:48,89:123,91:125,93:123,95:12,96:36}
play('music')
assert stored[4]==1
assert screens[79]!=screens[82] and screens[90]!=screens[92]
# Moving focus must leave the music switch unchanged.
def switch(frame):
 return b''.join(screens[frame][960*y+520:960*y+808] for y in range(124,154))
assert switch(88)!=switch(90)==switch(92)
assert stored[5:]==struct.pack('>HHBBB',800,600,0,9,2)
events={83:12,84:36}
clicks={79:(330,305),80:(380,74),81:(150,139),82:(400,195)}
play('volume')
assert stored[5:]==struct.pack('>HHBBB',800,600,1,10,2)
# With music disabled, a mouse click must play exactly one complete tab chime.
with wave.open('assets/audio/tab.wav') as clip:
 samples=clip.readframes(clip.getnframes())
 expected=b''.join(struct.pack('>h',x) for x, in struct.iter_unpack('<h',samples))
 assert tabAudio==expected+bytes(-len(expected)%1470)

# Upgrade music preferences, switch by mouse and disable snow by keyboard.
stored=stored[:11]
clicks={79:(240,189),80:(450,140),81:(240,275)}
events={101:1,103:48,105:125,107:49,109:36,111:12,112:36}
play('winter')
assert stored[5:]==struct.pack('>HHBBB',800,600,1,10,1)
winter=screens[99]
# Reload winter, enable snow by mouse, then switch back with the map selector.
clicks={79:(330,305),80:(240,74),81:(160,215),82:(240,250)}
events={83:46,84:123,85:36,106:12,107:36}
play('summer')
assert stored[11]==2
# The top sky band is uniform only when snow is off.
def sky(frame):
 return frame[5*960:10*960]
clear=sky(screens[78])
assert clear==clear[:2]*(480*5)
assert clear!=sky(winter)
assert clear!=sky(screens[82])
assert sky(screens[87])==sky(screens[101])!=clear
assert sky(screens[101])==sky(screens[101])[:2]*(480*5)

# Idle rotation changes the car alone. Browse with both input methods.
waits['garage']=(79,120,126,141)
clicks={79:(238,305),85:(450,140),120:(240,275)}
events={101:124,104:124,126:5,128:124,141:53,162:12,165:36}
play('garage')
assert screens[79]!=screens[84]
assert screens[79][224*960:]==screens[84][224*960:]
def car_name(t):
 return screens[t][228*960:249*960]
assert car_name(84)!=car_name(90)!=car_name(99)
assert car_name(99)!=car_name(118)
assert stored[11]==14
selected=screens[126]
waits['reload']=(79,99)
clicks={80:(30,140)}
events={79:5,99:36,101:12,118:36}
play('reload')
assert screens[79]==selected and stored[11]==10

# Wrap to Forest and preserve the selected car, then cancel a new map on reload.
waits['maps']=(79,84)
events={79:46,80:123,84:36,90:12,91:36}
clicks={}
play('maps')
assert stored[11]==58
def map_name(t):
 return screens[t][228*960:249*960]
forest=map_name(82)
assert forest!=map_name(79)
waits['mapreload']=(79,84)
clicks={79:(240,189),80:(450,140),84:(427,19)}
events={90:12,91:36}
play('mapreload')
assert map_name(79)==forest!=map_name(82)
assert stored[11]==58
