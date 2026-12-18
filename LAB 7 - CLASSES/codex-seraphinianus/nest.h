// The tree is the other end of the post. Here every strand holds something up.
const P hollow={489,491};
F bobble(){return .146*pulse(83.51,.19)-.21*pulse(83.92,.23)+.23*pulse(85.06,.2)-.14*pulse(85.41,.26)+B(86.61,87.29,88.75,89.33)*.134*sin(T*18.4);}
F opening(){return S(88.45,90.24);}
P motherBeak(){
 F a=S(72.83,77.67),b=S(77.42,80.05),c=S(79.86,82.69),d=S(82.53,86.48),e=S(88.,91.);
 P p=bez({1150,904},{761,1059},{-205,797},{199,359},a);
 p=bez(p,p+P{35,-260},{339,252},{442,406},b);
 p=mix(p,P{387,268},c);
 p=p+P{-47*d,86*d-68*e};
 p.y+=9*sin(T*3.1)+36*(pulse(85.12,.37)+pulse(87.04,.44)+pulse(92.1,.55));
 p.x+=39*pulse(92.1,.55);
 return p;
}
F hatchMove(){return S(89.24,91.54);}
constexpr F release=96.50;
P youngPos(){
 F h=hatchMove();F fall=S(release,98.84);F fly=S(98.9,102.42);
 P o={507+14*h,564-151*h+7*sin(T*6.5)};
 o=mix(o,P{254,426},S(95.31,97.43));
 o.y-=103*sin(pi*S(95.31,97.43));o=mix(o,P{220,1046},S(97.45,99.28));
 o=bez(o,o+P{31,205},{-51,829},{-420,524},fly);
 return o;
}
Courier nestling(){
 F fly=S(95.12,97.42);
 P p=youngPos();F c=S(92.1,93.66);
 return {p,.2+.294*hatchMove()+.154*fly,1.,.04*sin(8*T)-.99*pulse(98.43,.65)+.33*pulse(100.4,.61),13.15*T,.93*(1-fly),.12+.28*cos(6.1*T)-.5*c+.41*fly,.6+.39*cos(17*T),true};
}
P cradle(P o){return o+P{0,46};}
void bed(bool front){
 R r(front?687:778);
 at(hollow,.053);
 F k=front?1:-1;
 if(!front){ellipse({0,26},162,51);fs(0x9e6341,ink,1.33);ellipse({0,23},148,36);fs(0x553b29,bark,1.3);}
 if(front){
  m(-161,10);b(-137,44,134,50,161,11);b(104,142,-121,143,-161,10);closep();fs(0xb5783a,bark,1.);
 }
 for(int j=0;j<(front?113:68);j++){
  F f0=r(0,1),w=r(.84,1.12)*(175-77*f0);
  F y=r(-11,18)+65*f0;
  P a={-w*r(.44,1.15),y+r(-23,11)},d={w*r(.5,1.1),y+r(-23,19)};
  P c={r(-156,-45),y+k*r(42,67)},e={r(41,129),y+k*r(26,56)};
  C colors[]={sand,straw,maroon,cr,pine,brn,oc,0xac8b47,0x9b5424};
  braid(a,c,e,d,r(1.1,4.9),colors[r.i(9)],.99);
  if(j%4==1){P q=bez(a,c,e,d,r(.1,.95));P u=q+P{r(-22,14),r(-16,5)};ln(q,u,brn,1.5);knot(u,.75,j%3?rust:jade);}
 }
 for(int i=0;i<7;i++){
  F y=i*11.-2;P a={-174.+i*13,y},e={165.-i*13,y+2};
  stream(a,e,k*(44+7*sin(i)),32*sin(i),i%2?jade:vermilion,3.24);
 }
 for(int j=0;j<5;j++){
   F x=(j&1?1:-1)*(113.+5*j);if(!front)x*=-1;
   plume({x-3,40},{1.51*x,12.-14*j},8.52,7.,j%2?soft(jade,.33):straw,j%2?maroon:carm,123+j);
 }
 if(front)calligraphy({-93,55},112,1,bark,.95,1.42,.14);
 restore();
}
P ovalPoint(F a){
 return P{78.*cos(a)*(1+.185*sin(a)),102.*sin(a)};
}
P crackPt(int i){
 return {-77+i*8.56, -18.+17*sin(i*3.485)-8*cos(i*.85)};
}
void shellHalf(bool upper){
 R r(823);
 auto shape=[&](){
   m(crackPt(0));for(int j=1;j<=18;j++)l(crackPt(j));
   for(int j=0;j<=100;j++)l(ovalPoint(pi*(j/100.)*(upper?-1:1)));closep();
 };
 shape();grad({-77,-56},{81,-6},{{0,0xc18c58},{.18,0xffdfa1},{.44,bone},{.65,0xfff8df},{.91,0xd0b77e},{1,0xb77747}},true);st(bark,1.7);
 save();shape();clip();
 for(int j=0;j<286;j++){
   F x=r(-80,80),y=r(-105.,102.);F w=r(.44,2.15);
   oval({x,y},w,w*r(.9,1.9),j%4?brn:cr,r(.24,.7),r(-.5,.45));
 }
 for(int j=0;j<8;j++){
  F y=27.*j-80;
  pen({-83,y-9},{-60,y+6},{17,y+16},{87,y+2},1.28,brn,.54);
 }
 for(int j=-5;j<=5;j++){
  F x=j*12.;
  pen({x*.42,-99},{x*1.42,-37},{x*1.1,48},{x*.34,98},1.1,brn,.44);
 }
 pen({-43,-41},{-36,-61},{-12,-86},{-4,-84},10,white,.76);
 restore();
}
P swaddle(F u,F radius=1.){
 F a=u*tau*3.31;return hollow+P{cos(a)*84.*radius,-68+104*u+sin(a)*13.+6*sin(T*3.)*sin(u*pi)};
}
void weave(bool front){
 if(T<77.1||T>94.73)return;
 F a=S(78.36,82.36),b=S(88.55,93.72);
 for(int j=0;j<156;j++){
   F v=j/156.;if(v>a||v<b)continue;
   if((sin(v*tau*3.31)>0)!=front)continue;
   P p=swaddle(v),d=swaddle((j+1)/156.);
   line(p,d,8.4,deep,cerulean,.76);ln(p-P{0,1.6},d-P{0,1.6},cr,1.56);
   if(j%12==3)knot(p,.59,straw2);
 }
}
P flightGlyph(){return nestling().point()+P{0,33};}
void nursery(){
 F t=T;
 F angle=.074*sin(2*T)+bobble();
 F h=opening();
 P egg=hollow+P{0,-10-7*abs(bobble())};
 // The tree has working parts. Spools wind down and bobbins ride on their threads.
 for(int i=0;i<3;i++){
   P root=i==0?P{647,326}:i==1?P{851,469}:P{922,339};
   P q=root+P{27*sin(2.1*T+i),175.+167*i+38*sin(1.67*T+.9*i)};
   stream(root,q,4,28*sin(3*T+i),i%2?vermilion:oc,1.5);
   reel(q,.176+.036*i,.54*sin(T*2.2+i),i%2?vermilion:lapis,T*.12-floor(T*.12),T*3);
 }
 for(int i=0;i<5;i++){
  F u=fract(.09*(t-72)+.2*i);
  P q={-45+1147*u,1258.-(i%3)*39.-12*sin(9*u+i)};
  at(q,0,.133+.051*i);boat(false,i%3);restore();
 }
 P d=motherBeak();F turn=1.-2*S(76.04,77.88);
 F phase=T*7.99+.9*sin(4*T);
 Courier mom=withBeak(d,.76+.24*S(74,76.1)-.15*S(78,81.),copysign(.17+.83*abs(turn),turn),.15*sin(3*T),phase,.93*B(80.18,82.38,92.51,93.62),-.32+.32*S(74.9,79.74),.9*pulse(80.56,.4)+.91*pulse(92.1,.32));
 F anchored=B(80.14,82.78,92.48,93.53);
 mom.head+=anchored*(-.38-.33*pulse(85.12,.38)-.34*pulse(87.04,.44)-.26*pulse(92.1,.62));
 mom.tilt=lerp(mom.tilt,.095+.059*sin(3.2*T),anchored);
 P limb={261.,376+4*sin(T*3.)+7*anchored};
 mom.o=mix(mom.o,limb-P{5,65}.rot(mom.tilt)*mom.z,anchored);
 d=mom.point(); P n=d+P{-2.,44.};
 P root={434,572};
 braid(root,{268,529},{358,367},limb,12,oc);
 braid(limb,{212,385},{196,334},{232,332},6,brn);
 pen(limb,{218,385},{208,339},{232,332},1.41,cr);
 for(int j=0;j<6;j++){
   P o=bez(root,{268,529},{358,367},limb,.37+.105*j);
   P v=o+P{-63.+8*j,-19.+14*(j%3)};
   plume(o,v,7,7.,j%2?jade:oc,j%2?moss:vermilion,492+j);knot(o,.63,gilt);
 }
 
 F a=S(78.36,82.36),b=S(88.55,93.72);
 bed(false);weave(false);
 at(egg,angle);
 if(h>.006){oval({0,-15},76,26,0x853c26);ring({0,-15},76,26,cr,3);}
 if(h<.002){
   R r(93);
   m(ovalPoint(0));for(int i=1;i<=119;i++)l(ovalPoint(i*tau/120));closep();
   grad({-77,-56},{81,-6},{{0,0xc18c58},{.18,0xffdfa1},{.44,bone},{.65,0xfff8df},{.91,0xd0b77e},{1,0xb77747}},true);st(bark,1.7);
   save();ellipse({0,1},76,100);clip();
   for(int j=0;j<286;j++){F x=r(-80,80),y=r(-105,102),w=r(.44,2.15);oval({x,y},w,w*r(.9,1.9),j%4?brn:cr,r(.24,.7),r(-.5,.45));}
   for(int j=0;j<8;j++){F y=27.*j-80;pen({-83,y-9},{-60,y+6},{17,y+16},{87,y+2},1.28,brn,.54);}
   pen({-43,-41},{-36,-61},{-12,-86},{-4,-84},10,white,.77);restore();
   int to=int(S(83.41,88.44)*19);if(to){m(crackPt(0));for(int j=1;j<to;j++)l(crackPt(j));st(bark,2.7);}
 }
 if(h>.002){
  at({78,0},h*2.01);tr(-78,0);shellHalf(true);restore();
 }
 restore();
 Courier child=nestling();if(T>89.33&&T<96.66)courier(child);
 if(h>.002){at(egg,angle);shellHalf(false);restore();}
 weave(true);
 if(T<83){
   F h0=S(77.44,79.56);
   P point=mix(n,swaddle(0),h0);
   P tail=mix(n+P{204.,73.+64*sin(T*4)},swaddle(a),S(77.8,78.7));
   if(a<.01)stream(point,tail,128*(1-a),79*sin(T*4.),lapis,5.46,1.-S(78.1,78.42));
   if(a>0)stream(swaddle(a),d,15+53*sin(a*pi),39*sin(T*4),lapis,5.46,1-S(81.47,82.41));
 }
 bed(true);
 if(T<96.76){ // a red parent, then a blue fledgling
  if(T>92.5){F k=S(92.5,97.31);mom.o=mom.o+P{-594*k,-279*k};}
  courier(mom);
 }
 if(T>=96.66)courier(child);
 P stitch=mix(n,swaddle(0),S(77.44,79.56));
 P p=mix(stitch,hollow+P{-125,8},S(79.56,82.44));
 if(T>90.)p=mix(p,flightGlyph(),S(90.5,94.25));
 if(T>91.4){
   F q=S(91.46,94.19);
   P end=mix(swaddle(b),p+P{116+78*sin(T*2.32),75+42*sin(T*4.1)},q);
   stream(p,end,46.+82*q,34*sin(T*3.35),lapis,4.1);
 }
 figure(p,1.36-.34*S(89.22,93.5),true,.16*sin(T*5.));
 if(T>83&&T<89)for(int i=0;i<4;i++){
   F v=fract(.78*T+i*.25);F k=sin(pi*v)*B(83.28,83.8,87.94,88.76);
   P o=egg+P{-80.-v*88,-47.-61*v};
   pen(o+P{12,-17},o-P{13,5},o-P{9,-6},o+P{3,14},1.76,maroon,k);
 }
}

