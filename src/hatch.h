// Each station describes a transverse section from the sill to the roof.
// The profiles share a renderer, but have independent glazing and wheelbases.
typedef struct {int z,width,belt,top,halfRoof;} Section;
static const Section mirlo[]={
 {-98,28,30,31,24},{-95,36,32,34,29},{-88,42,35,38,33},
 {-76,45,38,41,36},{-57,45,42,44,37},{-43,45,43,55,35},
 {-22,44,43,68,31},{-11,44,43,73,30},{3,44,44,75,30},
 {26,44,44,76,30},{52,45,45,75,31},{67,45,46,73,31},
 {77,45,46,69,32},{86,43,45,59,34},{92,40,43,46,35},
 {96,35,39,41,31},{98,28,36,37,25}
};
static const Section solvia[]={
 {-102,27,28,30,24},{-99,36,31,33,29},{-93,42,34,36,34},
 {-78,46,37,39,37},{-59,45,40,42,38},{-42,44,41,53,35},
 {-19,44,42,65,31},{-5,44,42,70,30},{12,44,43,72,30},
 {33,45,45,72,30},{52,46,48,70,31},{65,46,50,67,31},
 {76,46,50,61,32},{88,44,47,51,35},{94,42,44,46,36},
 {100,36,41,42,32},{102,27,39,40,25}
};
// European saloon proportions at 20 mm per unit. The front and rear
// overhangs are 47 and 48 units, with 135 units between the axles.
enum { SEDAN_HALF=115, SEDAN_FRONT_AXLE=-68, SEDAN_REAR_AXLE=67 };
static const Section auren[]={
 {-SEDAN_HALF,36,35,36,33},{-110,40,36,37,35},{-101,43,37,38,36},
 {-79,43,39,41,37},{-58,43,41,43,37},{-41,43,42,55,35},
 {-21,43,42,66,32},{-10,43,42,69,31},{5,43,42,70,31},
 {22,43,43,70,31},{34,43,43,69,31},{40,43,44,67,32},
 {48,43,44,63,33},{62,43,44,54,35},{76,43,44,45,38},
 {106,42,42,43,37},{SEDAN_HALF,36,39,40,34}
};
static void profileBody(int id,int paint,int detail){
 int five=id==SOLVIA,sedan=id==AUREN;
 const Section *profile=sedan?auren:five?solvia:mirlo;
 int mid=blend(paint,INK,43),shade=blend(paint,INK,92);
 int light=blend(paint,0xffedde,70),rim=blend(paint,WHITE,119);
 int glass=0x14162d,sky=0x394467;
 // At a distance keep the windscreen, roof and hatch breaks.
 for(int i=0,next;i<16;i=next){
  next=i+(detail?1:i==6||i==9?3:2);
  Section a=profile[i],b=profile[next];
  int windshield=i==4||i==5,rear=i==12||i==13;
  int color=windshield||rear?(i==5||i==12?sky:glass):
   i<4?(i<2?paint:light):i>11?(sedan&&i==14?light:paint):i==6?rim:i>9?paint:light;
  face(color,V(-a.halfRoof,a.top,a.z),V(a.halfRoof,a.top,a.z),
             V(b.halfRoof,b.top,b.z),V(-b.halfRoof,b.top,b.z));
  if(detail&&(windshield||rear)){
   int k=rear?1:-1,x=-17+(i%2)*4;
   face(0x5b6180,V(x,a.top+1,a.z+k),V(x+6,a.top+1,a.z+k),
                  V(x+10,b.top+1,b.z+k),V(x+4,b.top+1,b.z+k));
  }
  for(int d=-1;d<=1;d+=2){
   if(!sedan&&!view.roll&&d*view.s<0&&i>=5&&i<=10)continue;
   int x=d*a.width,u=d*b.width;
   Vertex l=V(x,a.belt-6,a.z),r=V(u,b.belt-6,b.z);
   Vertex p=V(x-2*d,a.belt,a.z),q=V(u-2*d,b.belt,b.z);
   Vertex t=V(d*a.halfRoof,a.top,a.z),v=V(d*b.halfRoof,b.top,b.z);
   face(shade,V(x-3*d,10,a.z),V(u-3*d,10,b.z),V(u,16,b.z),V(x,16,a.z));
   face(i<2||i>13?paint:mid,V(x,16,a.z),V(u,16,b.z),r,l);
   face(i<3||i>12?mid:paint,l,r,q,p);
   if(i>=5&&i<(five?11:12)){
    Vertex g=V(t.x+3*d,t.y-4,t.z),h=V(v.x+3*d,v.y-4,v.z);
    Vertex m=V((g.x+p.x)/2,(g.y+p.y)/2,a.z);
    Vertex n=V((h.x+q.x)/2,(h.y+q.y)/2,b.z);
    face(glass,p,q,n,m);
    face(i==10&&five?glass:sky,m,n,h,g);
    face(i==6||i==7?light:paint,g,h,v,t);
   }else face(i==4||i==11||i==12?paint:mid,p,q,v,t);
   if(view.roll)face(0x242131,V(0,10,a.z),V(0,10,b.z),V(u-3*d,10,b.z),V(x-3*d,10,a.z));
  }
 }
 for(int d=-1;d<=1;d+=2){
  Section a=profile[d>0?16:0];
  endPanel(a.z,-a.width,10,2*a.width,a.top-10,mid);
 }
}
static void sedanDoors(int d,int paint){
 int x=44*d,seam=blend(paint,INK,122),chrome=0xffe6ba;
 face(0x171526,V(d*43,42,3),V(d*43,42,8),V(d*35,67,11),V(d*35,67,6));
 face(0x14162d,V(d*42,44,47),V(d*42,44,56),V(d*37,59,48),V(d*37,59,47));
 face(0x212034,V(d*43,43,40),V(d*43,43,42),V(d*36,64,35),V(d*36,64,33));
 flank(x,-47,15,1,26,seam);
 flank(x,5,15,1,27,seam);
 face(seam,V(x,15,46),V(x,15,47),V(x,31,56),V(x,31,55));
 flank(x,55,31,1,12,seam);
 flank(x,-6,36,9,2,chrome);
 flank(x,42,37,9,2,chrome);
 flank(x,-49,17,96,2,chrome);
 face(chrome,V(d*42,41,-43),V(d*42,43,48),V(d*42,44,48),V(d*42,42,-43));
}
static void hatchDoors(int d,int five,int paint){
 int x=d*46,trim=0x0d0e1e,seam=blend(paint,INK,138);
 int pillar=five?5:24;
 face(trim,V(d*44,43,pillar),V(d*44,43,pillar+5),
           V(d*35,five?68:72,pillar+8),V(d*35,five?68:72,pillar+3));
 // The leading seam meets the mirror. The longer three-door window ends farther aft.
 flank(x,-43,16,1,25,seam);
 flank(x,pillar,15,1,29,seam);
 flank(x,pillar-11,37,8,2,0xe3dae0);
 if(five){
  // Rear door follows the wheel arch and has a recessed handle in the pillar.
  face(seam,V(x,15,44),V(x,15,45),V(x,32,54),V(x,32,53));
  face(seam,V(x,32,53),V(x,32,54),V(x,50,64),V(x,50,63));
  face(trim,V(d*45,50,50),V(d*45,50,64),V(d*37,62,61),V(d*36,66,51));
  flank(d*44,54,53,7,2,0x646177);
  face(trim,V(x,12,-46),V(x,13,46),V(x,22,47),V(x,15,-46));
  face(0xbab5bf,V(x+d,14,-41),V(x+d,15,37),V(x+d,16,39),V(x+d,15,-41));
  face(seam,V(x,28,-39),V(x,26,10),V(x,31,36),V(x,29,3));
  face(blend(paint,WHITE,79),V(x,34,2),V(x,36,8),V(x+d,44,72),V(x+d,42,65));
 }else{
  flank(x,-42,21,86,4,trim);
  flank(x+d,-41,24,84,1,0x524e5e);
  flank(x,-46,35,4,2,WHITE);
  flank(x,-41,40,92,1,blend(paint,WHITE,87));
 }
}
static void hatchMirror(int d,int five,int paint){
 int trim=0x0d0e1e;
 endPanel(-40,d<0?-53:39,42,14,5,trim);
 endPanel(-39,d<0?-52:44,43,8,3,0x697090);
 endPanel(-41,d<0?-53:42,44,11,4,five?0x292739:paint);
 flank(d*53,-44,43,6,4,five?trim:paint);
}
static void hatchFront(int five){
 int z=five?-103:-99,trim=0x0e0d1d;
 endPanel(z,-26,10,52,3,trim);
 for(int d=-1;d<=1;d+=2){
  int w=five?30:24;
  face(trim,V(0,12,z-1),V(d*w,13,z),V(d*(w-5),five?21:23,z),V(0,five?21:23,z));
  if(five){
   face(trim,V(0,21,z-1),V(d*29,26,z-1),V(d*28,31,z-1),V(0,31,z-1));
   face(ICE,V(d*10,24,z-3),V(d*24,26,z-3),V(d*24,27,z-3),V(d*10,25,z-3));
   face(0x9fcee7,V(d*19,28,z-1),V(d*31,24,z),V(d*42,29,z+7),V(d*39,34,z+4));
   face(WHITE,V(d*21,28,z-2),V(d*31,26,z-1),V(d*39,29,z+3),V(d*32,30,z-1));
   face(0xdffaff,V(d*39,34,z+4),V(d*42,29,z+7),V(d*46,34,z+18),V(d*44,37,z+14));
  }else{
   face(trim,V(d*5,26,z-1),V(d*19,27,z-1),V(d*21,30,z-1),V(d*6,30,z-1));
   face(0xb6daee,V(d*21,27,z-1),V(d*35,24,z+1),V(d*42,32,z+7),V(d*34,35,z+3));
   face(WHITE,V(d*22,28,z-2),V(d*34,26,z),V(d*38,31,z+2),V(d*31,33,z));
   face(0xc9f0ff,V(d*34,35,z+3),V(d*42,32,z+7),V(d*44,37,z+20),V(d*38,41,z+19));
  }
  face(trim,V(d*28,13,z),V(d*37,15,z+3),V(d*37,21,z+3),V(d*29,19,z));
  endPanel(z-1,d<0?-35:31,15,4,4,WHITE);
 }
 endPanel(z-2,-12,14,24,6,WHITE);
 badge(z-3,28,five?5:3);
}
static void hatchRear(int five,int paint){
 int z=five?103:99;
 int trim=0x100e21,shade=blend(paint,INK,104);
 endPanel(z,-27,10,54,five?6:3,trim);
 endPanel(z,-26,16,52,2,shade);
 endPanel(z+1,-13,17,26,8,WHITE);
 endPanel(z+2,-13,17,3,8,0x344ca6);
 endPanel(z+2,-7,20,16,2,INK);
 badge(z+2,five?34:32,five?5:3);
 endPanel(five?92:94,-21,five?49:47,23,2,trim);
 if(five){
  face(trim,V(-32,67,65),V(32,67,65),V(32,65,78),V(-32,65,78));
  endPanel(78,-31,65,62,2,paint);
  endPanel(79,-10,65,20,2,0xff3349);
 }else endPanel(80,-10,69,20,2,0xff3349);
 for(int d=-1;d<=1;d+=2){
  if(five){
   face(0x890d32,V(d*14,38,z),V(d*25,32,z),V(d*39,33,z-3),V(d*38,43,z-3));
   face(0xff5053,V(d*15,38,z+1),V(d*26,36,z+1),V(d*39,39,z-2),V(d*37,42,z-2));
   face(0xb50930,V(d*38,43,z-3),V(d*39,33,z-3),V(d*45,37,z-12),V(d*47,43,z-24));
   face(0xff635e,V(d*38,43,z-2),V(d*40,40,z-3),V(d*47,41,z-20),V(d*47,43,z-24));
   endPanel(z,d<0?-35:28,34,7,2,WHITE);
  }else{
   face(0xa5072d,V(d*27,28,z),V(d*39,28,z-3),V(d*39,45,z-6),V(d*32,54,z-10));
   face(0xff3447,V(d*29,35,z+1),V(d*39,35,z-2),V(d*38,44,z-4),V(d*33,51,z-8));
   face(0xe31635,V(d*39,28,z-3),V(d*44,31,z-10),V(d*44,43,z-15),V(d*39,45,z-6));
   endPanel(z,d<0?-39:30,31,9,3,WHITE);
   endPanel(z,d<0?-29:14,19,15,4,trim);
  }
  endPanel(z,d<0?-32:26,14,6,2,0xff4146);
 }
}
