"""Classic Finder icon suite. Each row describes the left half, from the centre out."""
from macresources import Resource
from struct import pack

large = """
kkkkk
yyyyykk
yyyyyyyk
yyyyyyyykk
yyyyyyyyykk
yyyyyyyyyyk
oooooooooook
oooooooooook
oooooooooook
ppppppppppppk
kkkkkkkkppppk
sssssssskpppk
rrrkkkkkkkppk
bbbbbbbbbkkpk
bbbbbbbbbbkk
nnnnnnbbnnkk
nnnnnbbnnnkrk
nnnnbbnnnnkrkkss
bbbbbbbbbbkrrkkk
kkkkkkkkkkkrrk
sssssssssskrwk
wkkkkkkkkkkwwk
skkkkkkkkkkrrk
kkkkkkkkkkkrrk
sssssssssssssk
wwwbkkkkkkkkkk
wwwbkkkkkkkkkk
kkkkkkkkkrrrkk
nnnnnnnnnnnnkk
kkkkkkkkkkkkkk
.........kkkk
.........kkkk
"""
small = """
kkk
yyykk
yyyyyk
ooooook
ppppppk
sssskkk
rrkkkpk
bbbbbk
nnnnnkkk
kkkkkrk
wssskrkk
kkkkkwk
wwkkkrrk
sssssssk
kkkkkkk
....kkk
"""
# 8-bit system colour cube, 4-bit Macintosh palette and 1-bit ink.
palette={
 '.':(0,0,0),'k':(255,15,1),'w':(0,0,0),'y':(11,1,0),
 'o':(17,2,0),'p':(28,4,1),'r':(35,3,1),'s':(86,12,0),
 'n':(207,14,1),'b':(128,13,0)
}

def suite(art,types):
 rows=art.strip().splitlines()
 n=len(rows)
 assert n in (16,32) and max(map(len,rows))<=n//2
 pixels=''.join(row[::-1]+row for row in (r.ljust(n//2,'.') for r in rows))
 def plane(bits,values):
  data=bytearray(n*n*bits//8)
  for i,v in enumerate(values):
   start=i*bits
   data[start//8]|=v<<(8-bits-start%8)
  return bytes(data)
 mask=plane(1,(p!='.' for p in pixels))
 for i,depth in enumerate((8,4,1)):
  data=plane(depth,(palette[p][i] for p in pixels))
  if depth==1:data+=mask
  yield Resource(types[i],128,data=data)

def finder_resources(creator):
 mapping=lambda kind:pack('>4sHHH',kind,0,0,128)
 bundle=pack('>4sHH',creator,0,1)+mapping(b'ICN#')+mapping(b'FREF')
 return [Resource(creator,0,data=b'\x0aSunset Run'),
         Resource(b'BNDL',128,data=bundle),
         Resource(b'FREF',128,data=b'APPL\0\0\0'),
         *suite(large,(b'icl8',b'icl4',b'ICN#')),
         *suite(small,(b'ics8',b'ics4',b'ics#'))]
