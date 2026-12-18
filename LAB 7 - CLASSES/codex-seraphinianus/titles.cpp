#include "stock.h"
#include "leaves.h"
using namespace paperbook;
namespace volume {
Canvas screen(1080,1440);
void introduction(F t){
 field(harbor);
 F s=S(.04,.74,t);
 name("After",540,178,64,3,rufous,0,840,s);
 name("Luigi Serafini",540,296,121,0,bk,0,912,s);
 swash({540,355},1,S(.42,1.57,t));
 name("CODEX",540,473,88,1,tea,13,921,S(.66,1.34,t));
 name("SERAPHINIANUS",540,573,101,0,bk,4.4,947,S(.66,1.34,t));
 name("Written and illustrated by Serafini",540,653,50,3,tea,0,965,S(1.33,1.96,t));
 name("Franco Maria Ricci   ·   1981",540,719,35,2,rufous,0,964,S(1.67,2.35,t));
 // The first mark travels just above the mountains. The two sails answer in contrary motion.
 for(int i=0;i<4;i++){
   P q={435.+i*82+23*sin(t*.19+i), 958.+43*i+5*sin(2*t+i)};
   ripple(q,56.,.12,.85,i+6);at(q,.028*cos(t*4+i),.283+.086*i);if(i%2==1)sc(-1,1);
   boat(false,1+i%2);restore();
 }
 P p={908.-t*66,1251-18*sin(.83*t)+6*sin(2*t)};
 ripple(p,175,.1,1);at(p,.044*cos(3*t),1.43);sc(-1.,1);boat(false);restore();
 F drift=S(.22,7.9,t);
 P bill={1223-1352*drift,963-36*sin(pi*drift)+23*sin(4.6*t)};
 Courier wing=withBeak(bill,.54,1.,-.03+.14*sin(t*3.1),t*8.34,.03,.18+.19*sin(t*3.1),.092);
 P curl=bill+P{-1,16};
 aftersail(curl,618*S(.5,3.38,t),.46*t,.86);
 figure(curl,.64,true,.13*cos(4*t));courier(wing);
}
void arch(F t){
 field(cliffs);
 name("CHAPTER XI",540,202,45,2,rufous,5,542);
 name("Architecture",540,291,83,0,bk,0,593);
 swash({540,362},.69);
 name("The city on a rainbow",540,452,65,3,tea,0,652);
 F v=111.71+min(8.5,(t-6.86)*1.16);
 F k=S(7.2,10.1,t);
 if(t<8.8) v=113.85+S(6.9,8.8,t)*.41;
 else v=114.26+(t-8.8)*.91;
 // Correspondence between two forms of a street in the illuminated plate.
 town({539,790},1.03,v,t);
 F prev=T;T=v;
 for(int s:{-1,1})figure(P{539,790}+(pin(s)+P{0,-49}-P{533,711})*1.03,.95,s==1,.05*sin(5*t));
 T=prev;
 F h=B(7.,7.49,15.3,16.4,t);
 river({540,912},488,120,.68,t);
 P boat0={330+46*(t-7.),941+12*sin(3.6*t)};
 at(boat0,.085*cos(t*3),.66);boat(false,0);restore();
 name("p. 327",540,1069,61,0,bk,0,480,h);
 name("RCS Libri, 2007",540,1136,41,2,tea,0,495,h);
 for(int n=0;n<2;n++)lining({423.+17*n,1197.+n*20},2351+n,223,1.05,.8,1);
 // The dotted line is one that a reader might follow with a fingertip.
 for(int n:{-1,1}) {P q={540.+n*159,1050};bracket(q.x,q.y,.51,t);
  stroke(q+P{0,-19},q+P{n*81.,-90},q+P{n*63.,-124},q+P{n*78.,-207},1.29,bark,.76);
  dot(q+P{n*78.,-207},3.01,brn);}
}
void intoPort(F t){
 F k=S(21.02,24.,t);F z=lerp(1.,2.43,k);
 F prev=T;T=(t-24)*(1.-k)*.74;
 P eye=mix({543.,724.},{386.,1124.},k);
 at({540,720},0,z*1080./sx);tr(eye*-1.);
 field(harbor);
 compose();
 if(t<23.51){
    F still=1.-S(21.,22.9,t);
    opacity(still,[&](){
     name("AN ORIGINAL FABLE",543,228,31,2,rufous,5.6);
     name("Reply",543,449,257,3,bk,0,848);
     name("Estuary    ·    I",543,628,51,1,tea,0);
     swash({543,676},1.08);
     name("Watson Hartsoe   with   OpenAI Codex",550,745,44,0,tea,0,666);
    });
    F cut=S(15.26,22.17,t);
    P mid={1247.-1419*cut,569.+128*sin(2.18*cut*pi)+14*sin(t*5)};
    P left={142,502};
    // A pair of marks draw the underline and lift it off the page.
    F x=S(15.69,18.27,t);
    F rise=S(20.4,22,t);
    F v=sin(3*t);
    P a={191.-381*rise,497.+35*sin(pi*x)-109*rise};
    P d={888.-1074*rise,502.+16*v-130*rise};
    a=mix(P{-101,428},a,x);d=mix(P{1196,483},d,x);
    figure(a,1.66,false,-.24+.14*cos(t*4),1.-k);
    figure(d,1.72,true,.19+.14*sin(t*3),1.-k);
    stream(a+P{39,21},d-P{40,-18},77+16*sin(t*5),24*sin(4*t),cerulean,3.3,B(17.,18.3,20.4,21.37,t));
    P p={d.x+4,d.y-63};
    if(t<20.8){P centre={540.+35*sin(t*2.5),912+29*sin(t*4.1)};letter(centre,1.16,9.4*t,.22*cos(t*3),lapis);}
    else{F w=S(20.8,22.09,t);letter(mix({540.+35*sin(t*2.5),912+29*sin(t*4.1)},{-170,865},w),1.16,9.4*t,.22*cos(t*3),lapis);}
 }
 restore();T=prev;
}
void head(F t){
 flat(page);T=t;
 if(t<7.6)introduction(t);
 if(t>=6.94&&t<16.56)opacity(S(6.94,7.6,t),[&](){arch(t);});
 if(t>=15.89)opacity(S(15.89,16.56,t),[&](){intoPort(t);});
}
void credit(F t){
 flat(page);T=t;
 if(t<7.51){
  field(harbor);
  name("THE BOOK",540,199,34,2,rufous,5);
  name("Luigi Serafini",540,316,119,0);
  name("Codex Seraphinianus",540,439,99,3,bk,0,923);
  swash({540,500},.93);
  name("First published in two volumes",540,581,55,1);
  name("Franco Maria Ricci, 1981",540,656,57,0);
  name("The rainbow city    ·    Chapter XI",540,733,48,3,rufous);
  river({647,1091},462,263,.78,t);
  F d=S(.08,7.8,t);
  P b0={935-d*561,1244.+9*cos(3*t)};
  at(b0,.04*sin(4*t),1.36);sc(-1.,1);boat(false);restore();
  ripple(b0,166,.102,.97);
  F r=(t*1.51);
  P where={572+110*cos(r*.49),990+27*sin(r)};
  auto wing=withBeak(where,.716,1,-.07+.13*sin(r*1.6),t*9.,.26,.15,.22,true);
  stream(where,where+P{113,58},53,47,tide,2.8);courier(wing);
 }
 else if(t<15.82){
  name("Three images after Serafini",540,154,81,0);
  name("RCS Libri, 2007   ·   Page references after Noah Selsby",540,229,32,2,rufous,0,914);
  swash({540,308},.73);
  for(int n=0;n<3;n++){
   F y=487.+n*303.;
   label(n==0?"V    /    pp. 166–167":n==1?"VIII    /    p. 261":"XI    /    p. 327",{431,y-39},38,rufous,2,0,0);
   label(n==0?"Flying machine":n==1?"Writing under glass":"City on a rainbow",{431,y+43},58,bk,0,0,0,597);
   if(n==0){at({212,y+24},0,.37);F k=T;T=11.+.58*t;auto o=body();tr(-o.o.x,-o.o.y);pigback();pigfront();T=k;restore();aftersail({276,y+14},103,.61*t,1);}
   if(n==1){calligraphy({50,y+9},286,t,sea,.78,1.13);glass({214,y},96,t);}
   if(n==2)town({214,y+49},.558,115.26+.51*(t-7.51),t,false);
   if(n<2)ln({435,y+135},{990,y+135},oc,.87,.83);
  }
  name("Descriptions in English by the filmmakers",540,1326,47,3,tea,0,987);
 }else if(t<21.41){
  field(station);
  name("THE FILM",540,166,34,2,rufous,5);
  name("Reply",540,308,153,3);
  name("Concept and direction",540,429,50,1);
  name("Watson Hartsoe",540,523,85,0);
  P p={570+70*sin(t*2.34),675+22*sin(6.1*t)};
  letter(p,1.53,t*8.51,.24*sin(t*2),jade);
  name("Animation, editing, backgrounds and score",555,823,38,1,tea,0,540);
  name("OpenAI Codex",540,895,73,0,bk,0,598);
 }else{
   field(harbor);
   name("PAELEO Studio",540,228,79,0);
   name("Bolas   ·   Crash Lab",540,319,52,3,rufous);
   swash({540,399},.86);
   name("Independent AI reviews",540,497,46,1);
   name("SCION   007   ·   043   ·   074   ·   006",540,569,36,2);
   name("2026",540,709,54,0,tea,6);
   P p={1070.-234*(t-21.41),854.+46*sin(4.5*t)};
   auto h=withBeak(p,.87,1.,.06,9.*t,.052,-.09,.32,true);courier(h);figure(p+P{-2,40},1.1,true,.061*sin(7*t));
   calligraphy(p+P{142,27},428*S(21.72,23.48,t),t*3,tide,.95,1.25);
 }
}
}
extern "C" unsigned char *lead(int frame,int which){
 using namespace volume;
 if(!library){typein();loadSheets();}
 F t=frame/24.;T=t;
 H s=start(screen);if(!which)head(t);else credit(t);end(s);
 stock(screen,frame,which==0?S(-.01,.28,t):B(0,.54,25.04,25.92,t),which==0?1.-S(21.75,23.99,t):1.);
 return (unsigned char*)screen.arr.data();
}
