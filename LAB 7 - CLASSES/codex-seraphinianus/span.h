// A bridge is a reply held between two villages.
F chance(){return S(62.61,65.04);}
F redGrowth(){return 1.-chance()+S(65.85,68.8);}
F blueGrowth(){return 1.-chance()+S(109.36,113.42);}
F tension(){return B(67.43,70.,109.94,113.45);}
F joined(){return 1.-S(62.35,62.66)+S(113.25,113.79);}
F awake(){return 1.-S(61.72,63.46)+S(113.36,117.78);}
F clap0(){return pulse(113.52,.24);}
P pin(int side){return {533.+259*side,685.};}
P deckAt(int side,F u,F shift=0){
 F sag=tension(),bow=100+7*cos(T*1.65)*sag;
 F h=u*.5,m=sin(pi*h),h2=sin(pi*u);
 F ripple=9*clap0()*cos(2*pi*u)+4.5*gauss((T-114.23-u*.66)/.4);
 F lift=-bow*m+u*u*(sag*(179+18*cos(T*2.1))*((side<0)?1:.44));
 return {533+side*(259.-259*u+23*u*sag),711+lift+m*ripple+shift+3*sin(T*1.63-3*pi*u)*sag*u};
}
P onSpan(F x,F shift=0){
 if(x<=274||x>=792)return {x,711.+shift};
 F u=1-abs(x-533)/259;return deckAt(x<533?-1:1,u,shift);
}
F incline(F x){return radian(onSpan(x+1)-onSpan(x-1));}
P spire(int side,F u,F add=0){
 F k=awake();F h=12+121*pow(sin(pi*u*.5),1.4);
 P q=deckAt(side,u);
 return q+P{0,-22-h*k+add};
}
#include "prism.h"
void patina(P o,F z,F spin,C co){
 at(o,spin,z);
 for(int i=0;i<6;i++){
   at({0,0},i*tau/6.);
   m(-4,1);b(-6,-16,7,-19,10,-23);b(13,-17,12,-8,3,-2);closep();
   fs(soft(co,i%2?.33:0),bark,.78);pen({0,0},{1,-5},{4,-13},{8,-20},1.51,bone);restore();
 }
 knot({0,0},1.,gilt);restore();
}
void village(P o,F scale0,F yscale,int id,bool far=false){
 if(yscale<.008)return;
 R r(931+id);
 at(o,0,scale0);sc(1,yscale);
 F h=27+r(0,44);F w=r(11,20);
 C co=blend(id%3==2?moss:id%3==1?vermilion:lapis,prism[(id*3+1)%7],fireUp()*.81);
 F flare0=fireLight()*S(0.,1.,yscale);
 m(-w,0);l(-w,-h);b(-.7*w,-h-11,.74*w,-h-11,w,-h);l(w,1);closep();
 grad({-w,0},{w,0},{{0,0xa96d42},{.31,straw2},{.59,bone},{1,0xe6b474}},true);st(bark,1.19);
 for(int j=0;j<4;j++)ln({-w*.89,-h+j*10.},{w*.89,-h+10.*j},brn,.63);
 for(int j=-1;j<=1;j++){
  F x=j*w*.57; m(x-2.4,-h+15);l(x-2.4,-h+5);b(x-2.4,-h+2.5,x+2.4,-h+2.5,x+2.4,-h+5);l(x+2.4,-h+15);closep();fs(ink,brn,.97);
  oval({x,-h+7},1.48,3.31,cr,.94);
  if(flare0>.01){ellipse({x,-h+8},9,14);rad({x,-h+8},13,{{0,0xfffdec,flare0},{.47,0xffce56,.54*flare0},{1,0xffde55,0}});oval({x,-h+8},2,5,bone,flare0);}
 }
 m(-5,0);l(-6,-12);b(-6,-21,6,-21,6,-12);l(6,0);closep();fs(brn,ink,1.1);
 pen({-4,0},{-5,-7},{-3,-12},{0,-16},2.,cr);
 ln({-w-3,-h+1},{w+3,-h+1},bark,3);
 m(-w-4,-h);b(-w,-h-26,-5,-h-16,1,-h-42);b(5,-h-13,w,-h-21,w+4,-h);closep();fs(soft(co,.19),ink,1.12);
 for(int j=-3;j<=3;j++)pen({j*(w+4)*.27,-h},{j*w*.31,-h-12},{j*2.,-h-15},{1,-h-36},1.9,j%2?bone:oc);
 knot({1,-h-39},.86,gilt);
 if(id%3==1||id==20){
  ln({1,-h-39},{1,-h-79},brn,1.6);
  P tip={27.+2*sin(T*7.+id),-h-69+5*sin(T*4+id)};
  m(1,-h-78);b(9,-h-68,16,-h-83,tip.x,tip.y);l(1,-h-63);closep();fs(co,bark,.9);
 }
 restore();
}
void section(int side,bool front){
 F k=side==-1?redGrowth():blueGrowth();if(k<.01)return;
 C co=side==-1?vermilion:lapis;
 if(!front) underside(side,k);
 auto point=[&](F u,F dy=0){return deckAt(side,u,dy+(front?6:-9));};
 auto ribbon=[&](F height,F w,C color,F opacity=1){
  Path a;for(int i=0;i<=52;i++)a.push_back(point(k*i/52.,height));
  draw(a,color,w,opacity);
 };
 if(!front){
   // Lacy undercarriage. The two halves share an abutment when a full reply arrives.
   for(int i=0;i<7;i++){
    F u=i/7.,v=(i+1)/7.;
    F alpha=S(u-.01,v,k);
    if(alpha<.02)continue;
    P a=point(u,13),d=point(v,13);
    F f=alpha*(31+24*sin(pi*u));
    P b0=mix(a,d,.38)+P{0,f},e=mix(a,d,.62)+P{0,f};
    braid(a,b0,e,d,6.3,straw,alpha);
    pen(a,a+P{0,33},d+P{0,33},d,1.8,co,alpha);
    for(int h=1;h<=4;h++)ln(mix(a,d,h/5.),bez(a,b0,e,d,h/5.),brn,1.34,alpha);
    knot(bez(a,b0,e,d,.5),.75,co,alpha);
    if(i%2==1){
      P q=bez(a,b0,e,d,.5);F spin=.11*cos(2*T+i);
      P base=q+P{0,42}.rot(spin);ln(q,base,ink,1.53,alpha);
      knot(base,.89,sand,alpha);knot(base+P{0,7},.37,vermilion,alpha);
    }
   }
   ribbon(4,34,ink);ribbon(4,31,straw);ribbon(3,25,cr);ribbon(10,7,co);ribbon(7,2.45,straw);
   for(int i=0;i<52;i++){F v=i/52.;if(v>k)break;line(point(v,-10),point(v,15),1.65,brn,sand);}
   // Roofs telescope from the far side only after the deck is load bearing.
   for(int j=0;j<8;j++){
    F u=j*.119+.06;P o=point(u,-8);F z=awake()*1.43-.45*(1-u)-.07*(j%2);
    village(o,.92+.16*sin(j*3.7),sat(z),j+(side+1)*5);
   }
   if(awake()>.005){
     F f=awake();
     P prev=spire(side,.0);
     for(int i=0;i<20;i++){
       F u=i*.05,v=(i+1)*.05;P q=spire(side,v);
       line(prev,q,4.,bark,co,.66,f);
       ln(q,point(v,-11),brn,1.11,.86*f);
       knot(q,.41+(i%4==0?.46:0),i%2?gilt:straw,f);
       prev=q;
     }
   }
 }else{
   ribbon(7,7.,ink);ribbon(6,5,straw);ribbon(9,2.2,co);
   for(int i=0;i<=32;i++){F u=i/32.;if(u>k)break;
    P a=point(u,6),d=point(u,-9.-5*(i%4==0));line(a,d,1.85,ink,sand);
    if(i%4==0)knot(d,.64,co);
   }
   ribbon(-9,1.4,brn);
   if(k<.999||joined()<.7){P e=point(k);wheel(e,17,(T*3.58)*side,14,co);}
 }
}
void linePeople(F progress,bool right,F size0,int idx){
 for(int j=0;j<8;j++){
   F k=(progress-.04*j)*1.18;F start=247.-j*13.;
   F end=1042+17*j;
   F x=lerp(start,end,sm(k));
   if(right)x=1066-x;
   P p=onSpan(x,right?-1.3:3);
   F sig=right?-1:1;
   F w=sin(pi*sat(k));F u=sat((sin(k*32)+1)*.5);
   F jostle=.27*sin(11*T+j)*w;
   F alpha=sat((x-89)/48.)*sat((976-x)/52.);
   if(alpha<.02)continue;
   auto draw0=[&](){
    F n=sat(.82-.38*u);
    P ref=bez({79,1147},{159,1244},{202,1288},{372,1319},n);
    at(p,0,size0);tr(-ref.x,-ref.y+jostle+2);
    traveller(n,(j+idx)%6,sig);restore();
   };
   if(alpha>.999)draw0();else opacity(alpha,draw0);
 }
}
F stampTime=108.76;
P bluePost(){return {792,636};}
#include "home.h"
void terminal(int s,bool active){
 P a=pin(s);
 F k=s>0?blueGrowth():redGrowth();
 at(a,0,1);C c=s<0?vermilion:lapis;
 line({0,21},{0,-22},8.3,bark,gilt);
 ellipse({0,24},17,6);fs(straw,bark,1.11);
 ellipse({0,-23},27,11);fs(bark,ink,1.45);ring({0,-23},26,10,straw,3.74);
 for(int j=-3;j<=3;j++){F x=j*5.7;pen({x,-15},{x,-3},{x*.3,1},{0.,7},2.,j%2?straw:c);}
 wheel({0,5},13.,13.42*s*k,17,c);restore();
}
P rubyPos(){
 F u=S(60.3,65.68);
 return bez({-124,278},{619,15},{685,471},{274,636},u)+P{0,19*sin(T*4.)*sin(pi*u)};
}
void gorge(){
 // A quiet crosswind above the ravine.
 R r(5220);for(int j=0;j<11;j++){
  F v=fract(T*r(.03,.122)+r());
  P q={r(246,744)+137*v,954.+j*26.+8*sin(v*8.+j)};
  pen(q,q+P{22,-12},q+P{41,7},q+P{72,2},1.57,blu,.29*sin(pi*v));
 }
 passageBack();
 if(T>=102){
   F u=S(101.98,108.81);
   Courier bird=returner();P p=bird.point()+P{0,34};

   if(T<110.47){
     P e=mix(p,bluePost(),S(108.57,109.02));
     stream(e,mix(e+P{148,51+41*sin(T*5)},deckAt(1,blueGrowth()),S(108.65,109.82)),95*(1-u),26*sin(T*3.77),lapis,4.21,1.-S(109.59,110.47));

   }
   courier(bird);
 }
 // First crossing underway. The same parasoled travelers have to wait for the next one.
 if(T>59.4&&T<67.31){
   P a=rubyPos();

   stream(a+P{-17,11},mix(a-P{73+60*sin(T*.8),21},deckAt(-1,redGrowth()),S(65.67,66.57)),54+23*cos(T*4.1),-36,vermilion,4.6,1.-S(66.31,67.29));
 }
 if(T<64.91&&T>59.43){
   for(int j=0;j<2;j++){
    P a={737.+184*(T-59.49)-148*j,325.+118.*j-44*(T-59.49)};
    letter(a,.64,T*11.86,-.18,j?lapis:vermilion);
   }
 }
 for(int s:{-1,1})section(s,false);
 if(T<62.48){
  for(int j=0;j<6;j++){
    F a=S(57.3+.16*j,61.63+.14*j);
    F x=266+698*a;P p=onSpan(x,+1.);P q=bez({79,1147},{159,1244},{202,1288},{372,1319},.47);
    opacity(1-S(911,961,x),[&](){at(p,0,1.21);tr(-q.x,-q.y);traveller(.47,j,1);restore();});
  }
 }
 if(T>=63.03){
    F alpha=S(63.03,65.07);
    auto draw0=[](){linePeople(S(115.11,126.67),true,1.08,3);linePeople(S(114.57,125.32),false,1.28,0);};
    if(alpha<.999)opacity(alpha,draw0);else draw0();
 }
 for(int s:{-1,1})section(s,true);
 arcFront(fireUp()*joined());
 for(int s:{-1,1}){
   terminal(s,true);
   P p=pin(s)+P{0,-49};
   if(T<62.9)figure(p,.9,s>0,.12*sin(T*4+s),1.-S(62.,62.9));
   // Exactly one path per mark from free flight to the socket.
   if(s<0&&T>=60.3){
     F seat=S(65.44,66.13);
     F z=lerp(1.12+.59*sin(pi*S(60.6,65.8)),.91,seat);
     figure(rubyPos(),z,false,lerp(.21*cos(4*T),.12*sin(T*4-1),seat));
   }
   if(s>0&&T>=102.) {
     F seat=S(108.57,109.02);
     P e=mix(returner().point()+P{0,34},bluePost(),seat);
     figure(e,lerp(1.11,.91,seat),true,lerp(.23*sin(T*4.3),.12*sin(T*4+1),seat));
   }
 }
 for(F start:{68.74,70.86,102.5,105.68,108.23,119.3,123.6}){
  F q=T-start;if(q>=0&&q<=2.1){
    P p=deckAt(-1,redGrowth())+P{-16.,-57};
    F k=S(0.,1.74,q);P d=p+P{146*k,-35*sin(pi*k)};
    figure(d,.42+.24*k,false,-.18*sin(q*4),B(0,.14,.79,1.92,q));
    if(T<109.36)for(int j=0;j<3;j++){
     F x=35.+27*j+22*q;pen(p+P{x,-3},p+P{x+11,-6},p+P{x+16,0},p+P{x+13,15},2.5,maroon,.86*B(.1,.45,1.,1.91,q));
    }
  }
  if(q>.33&&q<2.3&&start>109){
    P p=deckAt(1,1)+P{13,-169};
    F v=S(.33,1.78,q);figure(p+P{171*v,-79*sin(pi*v)},.72,true,.17*sin(4*T),B(.33,.49,1.,2.19,q));
  }
 }
 F close=joined();
 if(close>.01){
   P p={533,613};F k=awake();
   village({533,603},1.45,k,20);
   wheel(p,26*close,T*1.13,22,gilt);
   patina(p,.82*close,-T*2.,jade);
   for(int j=0;j<7;j++)knot({533.,636.+j*4.3},.53,j%2?maroon:gilt,close);
 }
 // The far town itself takes up the line as the street opens.
 if(T>114.)for(int s:{-1,1}){
   F k=S(114.18,119.45);
   P from={533,441};
   P end=s<0?P{107,151}:P{999,142};
   P c0={533.+s*227,539},c1={end.x,539};
   Path a;for(int j=0;j<=96;j++)a.push_back(bez(from,c0,c1,end,k*j/96.));
   draw(a,brn,1.7);
   for(int j=0;j<23;j++){
     F u=(j+1.)/24.;if(u>k)continue;P q=bez(from,c0,c1,end,u);F v=(j%2?1:.62)*(.9+.11*sin(T*4.-j*.72));
     C col=j%3==1?vermilion:j%3==2?lapis:moss;
     at(q,.3*sin(T*3.12-j*.56),v);
     m(-9,0);l(8,0);l(3,27);l(-1,17);l(-7,25);closep();fs(col,bark,1.12);ln({-4,1},{-4,15},cr,1.65);restore();
   }
 }
}

