import re,struct,subprocess,binascii,time,tempfile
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
import textwrap
lines=[line for paragraph in Path('LICENSE.pl').read_text().upper().splitlines()
       for line in (textwrap.wrap(paragraph,77) or [''])]
assert len(lines)<=20
with Path('build/license.h').open('a') as f:
 f.write('#define GAME_VERSION "'+version+'"\n')
 f.write('static const char copyrightLine[]='+json.dumps(license_text.splitlines()[2].replace("(c)", "©"), ensure_ascii=False)+';\n')
 f.write('static const char termsPL[][128]={\n'+',\n'.join(json.dumps(line,ensure_ascii=False) for line in lines)+'};\n')
target='-target' ,'powerpc-unknown-linux-gnu','-mcpu=750'
asm=run('clang',*target,'-Os','-ffreestanding','-fPIC','-fno-jump-tables','-S','-Ibuild','src/mac.c','-o','-')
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
 .data 0 : { LONG(entry - 0x10000) LONG(32776) *(.got2) . += %d; *(.rodata*) *(.data*) *(.bss*) . = ALIGN(16); }
 .text 0x10000 : { *(.text*) . = ALIGN(16); }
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
rels=pack('3H',0x4000,0x4200+ngot,0x4a00+n-1)
# Use exactly three relocation instructions, pad the string table instead.
strings+=bytes(-(len(strings)+len(rels))%4)
off=56+48+4*n+12
loader=pack('14i',1,0,-1,0,-1,0,2,n,1,off,off+len(rels),off+len(rels)+len(strings),0,0)
loader+=pack('6I',0,0,0,n-2,0,0)+pack('6I',13,0,0,2,n-2,0)+syms+pack('HHII',1,0,3,0)+rels+strings+bytes(4)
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
rs=make_file(finder_resources(creator)+[Resource(b'vers',1,data=vers),Resource(b'TEXT',128,data=license_text.replace('\n','\r').encode()),Resource(b'cfrg',0,data=cfrg),Resource(b'SIZE',-1,data=pack('HII',0x5880,2097152,1048576))])
header=bytearray(128);header[1:1+len(ps)]=ps;header[65:73]=b'APPL'+creator
header[73]=0x20  # kHasBundle
stamp=int(time.time())+2082844800
header[83:99]=pack('4I',len(pef),len(rs),stamp,stamp)
header[122:124]=bytes([129,129])
header[124:126]=pack('H',binascii.crc_hqx(header[:124],0))
Path('dist/Sunset Run.bin').write_bytes(header+pad(pef,128)+pad(rs,128))
print(len(code),len(data),len(loader),len(rs),ngot,imports)
