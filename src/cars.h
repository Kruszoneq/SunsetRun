// Orthographic car meshes. Local Y points up, Z towards the tailgate.
// The road supplies distance scaling. Depth is local to each vehicle.
enum { NOCTRA, MIRLO, SOLVIA, AUREN, MODEL_COUNT };
static int model;
static const int finishes[]={0x353345,0x269cec,0xef2147,0xffad29};
static short *depthBuffer;
typedef struct {int x,y,z;} Vertex;
typedef struct {int x,y,scale,s,c,roll,level,tilt;} Camera;
static Camera view;
static Vertex projectCar(Vertex v){
 int h=v.y-36;
 int x=v.x*view.level-h*view.roll,y=h*view.level+v.x*view.roll;
 int horizontal=(x*view.c-100*v.z*view.s)/100;
 int depth=(x*view.s+100*v.z*view.c)/100;
 // Four fractional screen bits keep narrow highlights aligned as the car turns.
 return (Vertex){view.x*16+horizontal*view.scale/100,
  view.y*16+(depth*view.tilt/100-y)*view.scale/100,depth+y*view.tilt/100};
}
typedef struct {int x,z;} Edge;
static Edge edges[2][H];
static void face(int color,Vertex a,Vertex b,Vertex c,Vertex d){
 Vertex p[]={projectCar(a),projectCar(b),projectCar(c),projectCar(d)};
 int top=H,bottom=0;
 for(int i=0;i<4;i++){
  Vertex u=p[i],v=p[(i+1)%4];
  int side=u.y>v.y;
  if(side){Vertex tmp=u;u=v;v=tmp;}
  int first=max(0,(u.y+7)>>4),last=min(H,(v.y+7)>>4);
  if(first>=last)continue;
  top=min(top,first);bottom=max(bottom,last);
  int dy=v.y-u.y,skip=first*16+8-u.y;
  int dx=(v.x-u.x)*256/dy,dz=(v.z-u.z)*256/dy;
  int x=u.x*256+skip*dx,z=u.z*256+skip*dz;
  for(int j=first;j<last;j++,x+=16*dx,z+=16*dz)
   edges[side][j]=(Edge){x>>8,z>>8};
 }
 Pixel ink=RGB(color);
 for(int j=top;j<bottom;j++){
  Edge l=edges[0][j],r=edges[1][j];
  if(l.x>r.x){Edge tmp=l;l=r;r=tmp;}
  int first=max(0,(l.x+7)>>4),last=min(W,(r.x+7)>>4);
  if(first>=last)continue;
  int dz=(r.z-l.z)*256/(r.x-l.x);
  int z=l.z*256+(first*16+8-l.x)*dz;
  short *row=depthBuffer+j*W;
  Pixel *out=pixels+j*pitch;
  for(int i=first;i<last;i++,z+=16*dz){
   if((z>>8)>=row[i]){row[i]=z>>8;out[i]=ink;}
  }
 }
}
#define V(x,y,z) ((Vertex){(x),(y),(z)})
static void endPanel(int z,int x,int y,int w,int h,int color){
 face(color,V(x,y,z),V(x+w,y,z),V(x+w,y+h,z),V(x,y+h,z));
}
static void flank(int x,int z,int y,int w,int h,int color){
 face(color,V(x,y,z),V(x,y,z+w),V(x,y+h,z+w),V(x,y+h,z));
}
static void wheel(int side,int axle,int id){
 int x=side*(id==AUREN?44:47),inside=side*33;
 int radius=id==SOLVIA?12:id==MIRLO?9:10;
 Vertex hub=V(x,16,axle);
 for(int i=0;i<64;i+=4){
  int u=sine(i),v=sine(i+16),a=sine(i+4),b=sine(i+20);
  Vertex p=V(x,16+u*16/100,axle+v*16/100),q=V(x,16+a*16/100,axle+b*16/100);
  if(view.roll||v*view.c> -4500)
   face(i<32?0x252336:0x101020,p,q,V(inside,q.y,q.z),V(inside,p.y,p.z));
  if(side*view.s<=0&&!view.roll)continue;
  if(u>=0&&a>=0){
   Vertex f=V(id==AUREN?x:x-side,16+u*19/100,axle+v*19/100);
   Vertex g=V(id==AUREN?x:x-side,16+a*19/100,axle+b*19/100);
   face(0x282136,f,g,q,p);
  }
  Vertex r=V(x,16+u*radius/100,axle+v*radius/100),t=V(x,16+a*radius/100,axle+b*radius/100);
  face(0x0b0917,p,q,t,r);
  int spoke=id==AUREN?(i%8?0xffe6ba:0x665669):id==SOLVIA?(i%8?0xe9e5ee:0x242135):
            id==MIRLO?(i%16?0xbfc4d5:0x69697e):(i%8?0xb5b6cd:0x464359);
  face(spoke,r,t,hub,hub);
 }
 if(side*view.s>0)flank(x+side,axle-2,14,4,4,INK);
}
static void badge(int z,int y,int w){
 face(WHITE,V(-w,y,z),V(0,y+w+2,z),V(w,y,z),V(0,y-w-2,z));
 z+=z<0?-1:1;
 face(INK,V(2-w,y,z),V(0,y+w-1,z),V(w-2,y,z),V(0,y-w+1,z));
}
#include "hatch.h"
static void drawVehicle(int id,int paint,int cx,int cy,int scale,int s,int c,int roll,int level,int tilt){
 // Scale is in sixteenths of a pixel per model unit.
 int rx=(absval(s)*(id==AUREN?SEDAN_HALF+4:110)+absval(c)*(roll?72:56))*scale/1600+4;
 int ry=(roll?100:43+tilt*13/10)*scale/16+5;
 if(cx+rx<0||cx-rx>=W||cy+ry<0||cy-ry>=H)return;
 view=(Camera){cx,cy+offsetY,scale,s,c,roll,level,tilt};
 for(int j=max(0,view.y-ry);j<min(H,view.y+ry+1);j++)
  for(int i=max(0,cx-rx);i<min(W,cx+rx+1);i++)depthBuffer[j*W+i]=-30000;
 int five=id==SOLVIA,sedan=id==AUREN;
 int length=sedan?SEDAN_HALF:id==NOCTRA?106:five?102:98,tail=length-8,nose=8-length;
 int roof=70,rear=tail-6,front=-31,base=43;
 int frontAxle=sedan?SEDAN_FRONT_AXLE:34-length;
 int rearAxle=sedan?SEDAN_REAR_AXLE:length-34;
 int dark=blend(paint,0x120b24,105),mid=blend(paint,INK,53);
 int light=blend(paint,0xffdfce,90),glint=blend(paint,WHITE,155);
 int glass=0x171831,sky=0x414669,trim=0x0c0a19;
 int detail=scale>=10;
 // Floor, bonnet, tailgate and the two bevelled shoulders.
 if(!sedan)face(0x252231,V(-45,9,nose),V(45,9,nose),V(45,9,tail),V(-45,9,tail));
 if(roll){
  for(int z=nose+9;z<tail-4;z+=17)
   face(0x353142,V(-35,8,z),V(35,8,z),V(35,8,z+3),V(-35,8,z+3));
  for(int d=-1;d<=1;d+=2){
   int a=d<0?frontAxle:rearAxle;
   face(trim,V(-40,7,a-5),V(40,7,a-5),V(40,7,a+5),V(-40,7,a+5));
  }
  face(0x817889,V(9,6,nose),V(13,6,nose),V(13,6,tail),V(9,6,tail));
 }
 if(id!=NOCTRA)profileBody(id,paint,detail);
 if(id==MIRLO||id==SOLVIA){
  for(int d=-1;d<=1;d+=2){
   if(detail){
    if(d*s>0||roll)hatchDoors(d,five,paint);
    hatchMirror(d,five,paint);
   }
   if(detail||roll){
    wheel(d,five?-65:-62,id);
    wheel(d,five?67:65,id);
   }else endPanel(tail-20,d<0?-43:30,0,13,16,trim);
  }
  if(c>=0||roll)hatchRear(five,paint);
  if(c<=0||roll)hatchFront(five);
  return;
 }
 if(sedan){
  for(int d=-1;d<=1;d+=2){
   if(detail){
    if(d*s>0||roll)sedanDoors(d,paint);
    endPanel(-39,d<0?-50:39,42,11,5,trim);
    endPanel(-40,d<0?-50:40,44,10,4,paint);
    flank(d*50,-43,43,5,4,mid);
   }
   if(detail||roll){
    wheel(d,frontAxle,id);wheel(d,rearAxle,id);
   }else endPanel(rearAxle,d<0?-43:31,0,12,16,trim);
  }
 }else{
  face(light,V(-41,base,nose),V(41,base,nose),V(41,base,tail),V(-41,base,tail));
  face(paint,V(-41,base,nose),V(41,base,nose),V(38,36,-length),V(-38,36,-length));
  face(light,V(-41,base,tail),V(41,base,tail),V(38,base-3,length),V(-38,base-3,length));
  endPanel(length,-38,9,76,base-12,mid);
  endPanel(-length,-38,9,76,27,mid);
  face(light,V(-33,roof,front),V(33,roof,front),V(33,roof,rear),V(-33,roof,rear));
  face(glint,V(-33,roof,front),V(33,roof,front),V(33,roof,front+3),V(-33,roof,front+3));
  for(int d=-1;d<=1;d+=2){
   int x=d*45;
   flank(x,nose,9,2*tail,base-14,mid);
   face(paint,V(x,base-5,nose),V(x,base-5,tail),V(d*41,base,tail),V(d*41,base,nose));
   face(dark,V(x,9,nose),V(x,9,tail),V(x,15,tail),V(x,15,nose));
   for(int e=-1;e<=1;e+=2){
    int z=e*length,h=e>0?base-3:36;
    face(dark,V(x,9,e*tail),V(d*38,9,z),V(d*38,h,z),V(x,base-5,e*tail));
    face(paint,V(x,base-5,e*tail),V(d*38,h,z),V(d*41,base,e*tail),V(d*41,base,e*tail));
    face(trim,V(-45,9,e*tail),V(45,9,e*tail),V(38,9,z),V(-38,9,z));
   }
   // The glass and pillars follow the taper from belt line to roof.
   face(paint,V(d*41,base,-59),V(d*41,base,tail),V(d*33,roof,rear),V(d*33,roof,front));
   if(d*s>0||roll){
    int sill=base+1;
    face(glass,V(d*42,base+1,-53),V(d*42,sill,tail-14),V(d*35,roof-3,rear-7),V(d*35,roof-3,front+2));
    face(sky,V(d*40,base+12,-35),V(d*40,sill+9,tail-27),V(d*36,roof-4,rear-8),V(d*36,roof-4,front+3));
    face(trim,V(d*43,base+1,8),V(d*43,base+1,14),V(d*37,roof-2,19),V(d*37,roof-2,13));
    if(detail){
     flank(x+d,-45,21,90,3,trim);
     flank(x+d,9,15,1,base-15,dark);
     flank(x+d,0,base-9,8,2,glint);
     flank(x+d,41,base-9,8,2,glint);
     flank(x+d,nose+8,base-6,2*tail-16,1,light);
    }
   }
   flank(d*29,front,roof,rear-front,3,trim);
   endPanel(-43,d<0?-54:39,base,15,6,trim);
   endPanel(-42,d<0?-53:42,base+2,11,4,paint);
   flank(d*54,-47,base,6,6,mid);
   if(detail||roll){
    wheel(d,frontAxle,id);wheel(d,rearAxle,id);
   }else endPanel(tail-20,d<0?-43:30,0,13,16,trim);
  }
  for(int d=-1;d<=1;d+=2){
   int z=d>0?tail:-59,r=d>0?rear:front;
   face(paint,V(-41,base,z),V(41,base,z),V(33,roof,r),V(-33,roof,r));
   // Offset each glass layer along the slope so it clears the paint.
   int lower=z+(r-z)/(roof-base)+d,upper=r+3*(z-r)/(roof-base)+d;
   face(glass,V(-36,base+1,lower),V(36,base+1,lower),V(30,roof-3,upper),V(-30,roof-3,upper));
   int h=(roof+base)/2,k=(r+z)/2+3*d;
   upper+=3*d;
   face(sky,V(-33,h,k),V(33,h,k),V(30,roof-4,upper),V(-30,roof-4,upper));
   if(detail)face(0x696789,V(-21,h,k+d),V(-13,h,k+d),V(-5,roof-4,upper+d),V(-13,roof-4,upper+d));
  }
 }
 if(c>=0||roll){
  endPanel(length+1,-37,9,74,6,trim);
  endPanel(length+1,-36,15,72,4,dark);
  endPanel(length+2,-13,17,26,8,WHITE);
  if(detail){
   endPanel(length+3,-13,17,3,8,0x344ca6);
   endPanel(length+3,-7,20,16,2,INK);
   badge(length+2,33,3);
   if(sedan){
    endPanel(76,-9,46,18,2,0xff3549);
    endPanel(length+1,-37,38,74,2,glint);
    endPanel(length+1,-36,25,72,2,trim);
   }else{
    endPanel(rear+7,-10,roof-3,20,2,0xff3549);
    endPanel(tail+2,-22,base+3,24,2,trim);
   }
  }
  for(int d=-1;d<=1;d+=2){
   int z=length+2;
   if(sedan){
    endPanel(z,d<0?-38:12,27,26,9,0x810e32);
    endPanel(z+1,d<0?-37:13,31,24,4,0xff374c);
    endPanel(z+1,d<0?-21:13,28,8,2,WHITE);
    face(0xe3223b,V(d*38,27,z),V(d*38,36,z),V(d*43,34,tail),V(d*43,28,tail));
    flank(d*43,tail-10,28,10,6,0xc41c34);
    endPanel(z,d<0?-32:23,10,9,3,0xb0a7b0);
   }else{
    face(0xbb092c,V(d*29,27,z),V(d*40,27,z),V(d*39,44,z),V(d*34,56,z-10));
    endPanel(z+1,d<0?-39:32,34,7,9,0xff3146);
    endPanel(z+2,d<0?-39:32,31,7,3,WHITE);
   }
   endPanel(z,d<0?-34:27,14,7,2,0xff3549);
  }
 }
 if(c<=0||roll){
  int z=-length-1;
  endPanel(z,-38,9,76,4,trim);
  endPanel(z,-27,13,54,10,trim);
  endPanel(z-1,-12,16,24,6,WHITE);
  if(sedan){
   endPanel(z,-38,24,76,11,trim);
   for(int y=25;y<35;y+=3)endPanel(z-1,-17,y,34,1,0x9f99a9);
   for(int d=-1;d<=1;d+=2){
    endPanel(z-2,d<0?-36:18,26,18,7,WHITE);
    endPanel(z-3,d<0?-28:26,26,2,7,0x797485);
    endPanel(z-1,d<0?-35:28,16,7,3,GOLD);
    face(0xff782e,V(d*38,25,z),V(d*38,34,z),V(d*43,34,nose),V(d*43,27,nose));
   }
  }else for(int d=-1;d<=1;d+=2){
   face(trim,V(d*6,28,z),V(d*7,33,z),V(d*23,33,z),V(d*20,29,z));
   face(WHITE,V(d*21,30,z-1),V(d*38,37,z-1),V(d*38,27,z-1),V(d*28,27,z-1));
   face(0xa7dffd,V(d*21,30,z-1),V(d*38,37,z-1),V(d*42,base+1,nose),V(d*34,base+1,nose+8));
   flank(d*46,nose,31,9,base-36,0xb7e6ff);
   face(WHITE,V(d*38,37,z),V(d*42,base+1,nose),V(d*46,base-5,nose+10),V(d*46,31,nose));
   face(0xd4faff,V(d*38,27,z),V(d*38,37,z),V(d*46,base-5,nose+10),V(d*46,31,nose));
   endPanel(z-1,d<0?-36:31,15,5,4,WHITE);
  }
  badge(z-2,31,3);
 }
}
#undef V
static void vehicle(int id,int paint,int cx,int cy,int scale,int yaw,int roll,int level,int tilt){
 drawVehicle(id,paint,cx,cy,scale,sine(yaw),sine(yaw+16),roll,level,tilt);
}
