import re,struct,subprocess,binascii,time,tempfile,wave
from finder_icon import finder_resources
from macresources import Resource,make_file
from pathlib import Path
def pack(fmt,*v):return struct.pack('>'+fmt,*v)
def pad(s,n=4):return s+b'\0'*(-len(s)%n)
def run(*a):return subprocess.check_output(a,text=True)
import json
if not __debug__:
 raise RuntimeError("Enable Python assertions for the PowerPC build")
Path('build').mkdir(exist_ok=True)
Path('dist').mkdir(exist_ok=True)
major,minor=map(int,Path('VERSION').read_text().strip().split('.'))
version=f"{major}.{minor}"
license_text=Path("LICENSE").read_text()
Path("build/license.h").write_text("static const char terms[][80]={\n"+",\n".join(json.dumps(line.upper()) for line in license_text.splitlines()[4:])+"};\n")
with Path('build/license.h').open('a') as f:
 f.write('#define GAME_VERSION "'+version+'"\n')
 f.write('static const char copyrightLine[]='+json.dumps(license_text.splitlines()[2].replace("(c)", "©"), ensure_ascii=False)+';\n')
# Let Clang store the same signed samples in native byte order on both test and target CPUs.
with Path('build/audio_samples.h').open('w') as header:
 for path in sorted(Path('assets/audio').glob('*.wav')):
  with wave.open(str(path)) as clip:
   assert (clip.getnchannels(),clip.getsampwidth(),clip.getframerate())==(1,2,22050),path
   header.write(f'static const short {path.stem}PCM[]={{\n')
   while data:=clip.readframes(24):
    header.write(','.join(str(s) for s, in struct.iter_unpack('<h',data))+',\n')
   header.write('};\n')
 # The music is mono IMA ADPCM. Keep only the compressed blocks and the exact
 # frame count from each fact chunk, excluding the padding on the last block.
 tracks=sorted(Path('assets/music').glob('*.wav'))
 assert len(tracks)==5
 header.write('static const struct {int offset,frames;} recordings[]={\n')
 with Path('build/music.ima').open('wb') as music:
  for path in tracks:
   wav=path.read_bytes()
   assert wav[:4]==b'RIFF' and wav[8:16]==b'WAVEfmt ' and wav[40:44]==b'fact' and wav[52:56]==b'data',path
   assert struct.unpack_from('<IHHI4xHHHH',wav,16)==(20,17,1,22050,1024,4,2,2041),path
   frames,size=struct.unpack_from('<I4xI',wav,48)
   assert frames>0 and len(wav)-60==size==((frames+2040)//2041)*1024,path
   assert max(wav[62::1024])<=88,path
   header.write(f' {{{music.tell()},{frames}}},\n')
   music.write(wav[60:])
 header.write('};\nstatic const unsigned char musicData[]={\n#embed "music.ima"\n};\n')
target='-target' ,'powerpc-unknown-linux-gnu','-mcpu=750'
asm=run('clang',*target,'-std=c23','-Os','-ffreestanding','-fPIC','-fno-jump-tables','-S','-Ibuild','src/mac.c','-o','-')
menu_api=["HideMenuBar","ShowMenuBar"]
imports=sorted(set(re.findall(r'(\w+)@PLT',asm))-set(menu_api))+menu_api
# Convert SysV PIC base calculations to use the CFM transition vector's TOC.
asm=asm.replace('@PLT','')
asm,n=re.subn(r'lwz (\d+), (\.L\d+)\$poff-\2\$pb\(30\)\s+add 30, \1, 30','mr 30, 2',asm)
assert n==asm.count('$poff:') and n>0
ngot=asm.split('.section\t.got2')[-1].count('.long')
asm+='\n.text\n'
for i,f in enumerate(imports):
 # PPC CFM parameter save area, linkage area and private TOC save slot
 asm+=f'''
{f}:
 mflr 0
 stwu 1,-80(1)
 stw 0,68(1)
 stw 2,64(1)
 lwz 12,{-32768+4*(ngot+i)}(2)
 lwz 0,0(12)
 lwz 2,4(12)
 mtctr 0
 bctrl
 lwz 2,64(1)
 lwz 0,68(1)
 mtlr 0
 addi 1,1,80
 blr
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)
 (p/'game.s').write_text(asm)
 (p/'link').write_text('''ENTRY(entry)
SECTIONS {
 .data 0 : { LONG(entry - ADDR(.text)) LONG(32776) *(.got2) . += %d; soundVector = .; LONG(soundDone - ADDR(.text)) LONG(32776) *(.rodata*) *(.data*) *(.bss*) . = ALIGN(16); }
 .text : { *(.text*) . = ALIGN(16); }
 /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}'''%(len(imports)*4))
 run('clang',*target,'-c',p/'game.s','-o',p/'game.o')
 run('ld.lld','-T',p/'link',p/'game.o','-o',p/'game')
 def section(name):
  run('llvm-objcopy','-O','binary','-j','.'+name,p/'game',p/name)
  return (p/name).read_bytes()
 data=section('data');code=section('text')
assert all(v<len(data) for v in struct.unpack_from('>'+str(ngot)+'I',data,8))
strings=b'InterfaceLib\0MenusLib\0'
syms=b''
for f in imports:
 syms+=pack('I',0x02000000+len(strings));strings+=f.encode()+b'\0'
strings=pad(strings)
n=len(imports)
rels=pack('5H',0x4000,0x4200+ngot,0x4a00+n-1,0x4000,0x4200)
# Use five relocation instructions, pad the string table instead.
strings+=bytes(-(len(strings)+len(rels))%4)
off=56+48+4*n+12
loader=pack('14i',1,0,-1,0,-1,0,2,n,1,off,off+len(rels),off+len(rels)+len(strings),0,0)
loader+=pack('6I',0,0,0,n-2,0,0)+pack('6I',13,0,0,2,n-2,0)+syms+pack('HHII',1,0,5,0)+rels+strings+bytes(4)
pef=b'Joy!peffpwpc'+pack('5IHHI',1,0,0,0,0,3,2,0)
off=128
for s,k,share in [(code,0,4),(data,1,1),(loader,4,4)]:
 size=0 if k==4 else len(s)
 pef+=pack('i5I4B',-1,0,size,size,len(s),off,k,share,4,0)
 off+=len(s)
pef=pad(pef,16)+code+data+loader
name=b'Sunset Run'
ps=bytes([len(name)])+name
member=b'pwpc'+bytes(12)+pack('IhBBIIIIHH',65536,0,1,1,0,0,0,0,0,44+len(pad(ps)))+pad(ps)
assert len(member)==56
cfrg=pack('8I',0,0,1,0,0,0,0,1)+member
creator=b"SnR9"
def pascal(text):
 raw=text.encode("mac_roman")
 return bytes([len(raw)])+raw
vers=pack('4BH',major,minor<<4,0x80,0,0)+pascal(version)+pascal(f"Sunset Run {version}, © 2026 Krystian Pierz")
# Reserve the embedded music in addition to the original buffers, effects and stack.
musicBytes=Path('build/music.ima').stat().st_size
memory=pack('HII',0x5880,2097152+musicBytes,1572864+musicBytes)
rs=make_file(finder_resources(creator)+[Resource(b'vers',1,data=vers),Resource(b'TEXT',128,data=license_text.replace('\n','\r').encode()),Resource(b'cfrg',0,data=cfrg),Resource(b'SIZE',-1,data=memory)])
header=bytearray(128);header[1:1+len(ps)]=ps;header[65:73]=b'APPL'+creator
header[73]=0x20  # kHasBundle
stamp=int(time.time())+2082844800
header[83:99]=pack('4I',len(pef),len(rs),stamp,stamp)
header[122:124]=bytes([129,129])
header[124:126]=pack('H',binascii.crc_hqx(header[:124],0))
Path(f'dist/Sunset-Run-v{version}.bin').write_bytes(header+pad(pef,128)+pad(rs,128))
print(len(code),len(data),len(loader),len(rs),ngot,imports)
