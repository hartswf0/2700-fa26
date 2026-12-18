// REPLY. The bird's bill, the traveling curl and the tail-eye are registered points.
constexpr C lapis=0x087098,cerulean=0x3899ae,vermilion=0xd43926,blood=0x8e3028,gilt=0xe4a137,straw2=0xffdfa2,jade=0x447e71,bluegrey=0x8ab0b6;
F radian(P a){return atan2(a.y,a.x);}
F sizeOf(P a){return hypot(a.x,a.y);}
void braid(P a,P c,P d,P e,F w,C color,F op=1){
 stroke(a,c,d,e,w+1.17,ink,op*.9);stroke(a,c,d,e,w,color,op);pen(a+P{0,-w*.21},c+P{0,-w*.21},d+P{0,-w*.21},e+P{0,-w*.21},w*.27,cr,op);
}
void knot(P a,F z,C co,F k=1){
 at(a,0,z);oval({0,0},6,6,co,k);ring({0,0},6,6,bark,.88,k);
 pen({-4,2},{-5,-1},{-2,-6},{2,-4},2.1,white,k);dot({-1,-1},1.1,bone,k);restore();
}
void figure(P a,F z,bool blue,F turn=0,F op=1,F wind=0){
 if(op<.01||z<.01)return;
 at(a,turn,z);C c=blue?lapis:vermilion;F h=blue?1.:.68;
 P end={27+5*sin(T*4.2),12.+wind};
 auto curl=[&](P a,P b,P d,P e,F w){
   stroke(a,b,d,e,w+1.45,blue?deep:blood,op);stroke(a,b,d,e,w,blue?cerulean:0xea5132,op);
   pen(a+P{0,-1},b+P{0,-2},d+P{0,-1},e,w*.31,bone,op);
 };
 curl({-24,11},{-10,15},{-7,3},{6,-12*h},4.8);
 curl({6,-12*h},{41,-74*h},{-29,-56*h},{-3,0},6.4);
 curl({-3,0},{6,21},{21,16},end,4.8);
 if(blue)curl({4,-7},{21,3},{15,-21},{31,-13},3.9);
 knot({-24,11},.65,c,op);knot(end,.62,c,op);knot({3,-24*h},.92,blue?0x2da4b7:0xd21d1e,op);
 restore();
}
void plume(P root,P tip,F wide,F bend,C base,C shade,int id,bool eye=false){
 P w=(tip-root).unit().norm();F mag=sizeOf(tip-root);
 auto pt=[&](F u,F v){
  F q=sin(pi*sat(u));return mix(root,tip,u)+w*(bend*q + v*wide*pow(q,.61)*(.71+u*.54));
 };
 auto edge=[&](F u,F v){return pt(u,v*(1-.067*pow(abs(sin(17*pi*u)),12)));};
 m(root);for(int j=1;j<=22;j++)l(edge(j/22.,-1));for(int j=22;j>=0;j--)l(edge(j/22.,1));closep();
 grad(root,tip,{{0,soft(base,.33)},{.21,base},{.63,soft(base,.16)},{.82,shade},{.93,soft(shade,.29)},{1,cr}},true);st(ink,.96);
 R r(1421+id);
 for(int i=0;i<17;i++){
  F u=.055+.053*i;
  for(int s:{-1,1}){
   F k=u+r(.02,.122)*(1.-u*u);
   P a=pt(u,.05*s),d=pt(k,s*.91);
   pen(a,mix(a,d,.4)-w*(.8*s),mix(a,d,.86)-w*(.3*s),d,r(.51,1.75),i%3?bone:ink,r(.42,.85),7);
  }
 }
 stroke(root,mix(root,tip,.33)+w*(bend*1.32),mix(root,tip,.67)+w*(bend*1.32),tip,1.8,ink,.72);
 pen(root,mix(root,tip,.33)+w*(bend*1.32),mix(root,tip,.67)+w*(bend*1.32),tip,1.83,cr);
 if(eye){P p=pt(.805,0);F a=radian(tip-root)-atan2(bend*2.45,mag);
  ellipse(p,wide*.98,wide*.68,a);fs(gilt,bark,1);oval(p,wide*.77,wide*.5,deep,1,a);oval(p,wide*.54,wide*.35,sky,1,a);dot(p,wide*.2,bone);}
}
struct Courier{
 P o;F z,face,tilt,phase,fold,head,bill;bool young;
 P abs(P a)const{return o+P{a.x*face,a.y}.rot(tilt)*z;}
 P eyePos()const{return {-67+5*sin(head),-23+12*head};}
 P point()const{return abs(eyePos()+P{-96.,11.}.rot(head));}
};
void birdWing(Courier u,bool back){
 F ang=u.phase+(back?.49:0),t=u.fold,v=(back?-.16:.19);
 P shoulder={-8.,back?-16.:0.};
 P elbow=mix(P{28+21*cos(ang),-64*sin(ang)-34+v*83},P{36,-15},t);
 P wrist=mix(elbow+P{31.+25*sin(ang),-73*sin(ang-.44)-20+v*98},P{73,-8},t);
 C a=u.young?cerulean:vermilion;
 F len0=u.young?.84:1;
 for(int j=0;j<11;j++){
  F r=j*.1,theta=lerp(.72-1.38*r-1.31*sin(ang-.69)+v,.34-.48*r,t);
  P tip=wrist+polar(theta,(85.+32*sin(pi*r)-18*r)*len0*(1-.43*t));
  P root=mix(elbow,wrist,.09+.72*r);
  plume(root,tip,(8.2+4.1*r)*(1-.38*t),(-10.+13*r)*(1.-.73*t),j%4==0?straw2:soft(a,back?.38:.09),j%3==0?jade:j%3==1?gilt:maroon,13+j,j==2||j==8);
 }
 for(int j=0;j<8;j++){
  F r=j/7.;
  P end=mix(elbow,wrist,r)+P{25.-13*r,26.*(1-r)*(1.-t)+8*cos(ang)};
  plume(shoulder,end,12.-4*t,5*sin(r*4),j%2?a:soft(a,.47),j%2?oc:straw,50+j);
 }
 tendon(shoulder,elbow+P{-12,1},wrist+P{-14,7},wrist,3.3,cr);
}
void courier(Courier u){
 if(u.z<.001)return;
 R r(719);at(u.o,u.tilt,u.z);sc(u.face,1);
 C crown=u.young?lapis:vermilion;
 F ph=u.phase;
 for(int j=-2;j<=2;j++){
   P end={166.-11*abs(j)+11*sin(ph*.65+1.5*j),28.*j+13+13*cos(ph*.47+j*.71)};
   plume({42,3},end,14-abs(j),6.+sin(ph*.23)*9,j%2?crown:straw,j%2?jade:crown,j+6,true);
 }
 birdWing(u,true);
 for(int k=0;k<2;k++){
  F a=-.09+u.fold*1.31+k*.30;
  P hip={14.-19*k,20},knee=hip+polar(a,24),foot=knee+polar(a+.71,23);
  line(hip,knee,4,bark,sand);line(knee,foot,3.2,ink,oc);
  for(int h=-1;h<=1;h++)stroke(foot,foot+P{-3.,2},foot+P{-10.,4},foot+P{-12.+4*h,3.+h*3},1.6,bark);
 }
 // Ribbed chest, cream belly and a highland kingfisher's cap.
 m(-70,-33);b(-21,-29,17,-51,78,-3);b(32,46,-58,65,-70,-5);closep();
 grad({7,-30},{-3,39},{{0,crown},{.19,peach},{.41,straw},{.7,cr},{1,0xb3b68e}},true);st(ink,1.55);
 for(int i=0;i<88;i++){
   F x=r(-60.,31),y=r(-18,16.+(x+60)*.16);P a={x,y},d=a+P{r(5,18),r(4,12)};
   pen(a,a+P{2,3},d-P{4,-1},d,r(.74,2.98),i%4==1?bone:i%4==2?gilt:i%4==3?bark:crown,r(.44,.97));
 }
 P head=u.eyePos();at(head,u.head);
 for(int j=0;j<4;j++)plume({-1,-22},{25.+15*j,-73.+11*j+6*sin(T*4+j)},6,-7,j%2?straw:crown,j%2?vermilion:lapis,84+j);
 m(-24,7);b(-24,-52,46,-45,37,4);b(28,41,-14,30,-24,7);closep();
 grad({13,-31},{-3,25},{{0,crown},{.45,soft(crown,.28)},{.59,cr},{1,straw}},true);st(ink,1.43);
 for(int j=0;j<19;j++){
  F q=j/19.;pen({-21+11*q,-10+7*q},{-12+11*q,-35+12*q},{24-7*q,-34+17*q},{33+7*q,5-11*q},1.32,j%3?bone:bark,.67);
 }
 for(int j=0;j<6;j++)pen({4.,4.+j*2},{8.,11.+j*2},{23.,4.+j*3},{35.,-4.+j*5},2.19,j%2?maroon:crown,.81);
 // The two halves of the bill rotate about the cheek. The upper tip is the pickup point.
 m(-10,1);b(-26,-7,-68,2,-96,11);b(-66,8,-31,8,-9,7);closep();fs(oc,ink,1.3);
 pen({-17,1},{-26,-2},{-62,6},{-92,10},3.4,straw);oval({-25,3},3.8,1.6,ink);
 at({-10.,5.},-.25*u.bill);m(0,0);l(-86,6);b(-62,8,-6,15,0,0);fs(gilt,bark,1.1);restore();
 F blink=1-.92*pow(sat(cos(T*3.78+u.z)),83);
 ellipse({1,-5},11,10);fs(bone,bark,1.22);
 oval({0,-5},8,7.7*blink,jade);oval({-2,-5},5.2,6.51*blink,night);dot({-3,-7},2.18*blink,white);
 if(blink<.5)pen({-9,-6},{-6,-2},{2,-3},{9,-6},2,ink);
 restore();
 birdWing(u,false);
 restore();
}
Courier withBeak(P p,F z,F dir,F rot,F flight,F tuck,F angle,F open,bool chick=false){
 Courier h={{0,0},z,dir,rot,flight,tuck,angle,open,chick};h.o=p-h.point();return h;
}
void stream(P a,P b0,F slack,F wind,C c,F w,F opacity=1){
 P s=mix(a,b0,.35)+P{wind,slack},e=mix(a,b0,.74)+P{-wind,slack*.69};
 stroke(a,s,e,b0,w+1.26,ink,opacity*.83);stroke(a,s,e,b0,w,c,opacity);pen(a,s,e,b0,w*.31,cr,opacity);
}

