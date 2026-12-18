// Cut from the same stock as the first moving illustration.
using namespace pressroom;
namespace paperbook {
constexpr C tea=0x493028, rufous=0x9d3927, bk=0x35241c, mineral=0x246479, page=0xf7f1e9;
Canvas harbor(sx,sy),cliffs(sx,sy),figtree(sx,sy),station(sx,sy);
void loadSheets(){
 FILE *fp=fopen("stage.bgra","rb");assert(fp);
 for(Canvas *p:{&harbor,&station,&cliffs,&figtree})assert(fread(p->arr.data(),4,sx*sy,fp)==sx*sy);fclose(fp);
}
// Let the paper continue to the edge of the frame. The hills at either edge are part of the setting.
void field(Canvas &p,F scale=1.,P q={0,0},F a=1){
 p.place(q,sx*scale,sy*scale,a);
}
void swash(P p,F z,F k=1){
 at(p,0,z);
 for(int i:{-1,1}){
  save();sc(i,1);
  F w=234*k;
  if(k>.003){
   pen({16,0},{45,-2},{w*.88,1},{w,0},2.23,brn);
   for(int j=0;j<3;j++){
    F r=(j+1)*20*k;
    P a={r,0},b1=a+P{14.-j*2.,(j%2?6.:-6.)};
    pen(a,a+P{4,0},b1-P{9,0},b1,4.3,j==1?moss:oc);
   }
   knot({w,0},.45,vermilion);
  }restore();
 }
 at({0,-5},.03,.33);patina({0,0},1.26,T*.41,gilt);restore();
 restore();
}
void name(string str,F x,F y,F size,int style=0,C c=bk,F spacing=0,F limit=950,F k=1){
 label(str,{x,y},size,c,style,spacing,.5,limit,k);
}
void lining(P p,int seed,F width,F z,F a,F t){
 if(a<.005)return;
 R r(seed);at(p,r(-.027,.027),z);int k=0;
 for(int j=0;j<5;j++){
  F h=width/(1.3*z);
  F v=r(46,142),f0=r(-1.8,1.8);
  if(h<=12)break;
  F d=min(v,h);
  calligraphy({k*1.,0},min(d,max(0.,t*width/z-k)),f0,j%2?bark:tea,a,r(.92,1.15),0);
  k+=d+20;width-=(d+20)*z;
 }
 restore();
}
void people(F progress,int n=9){
 for(int j=0;j<n;j++){
  F v=fract(progress*.077+.478*j);
  int side=j%2?-1:1;
  F x=lerp(193.,887.,side<0?1.-v:v);
  P a=onSpan(x,1),ref=bez({79,1147},{159,1244},{202,1288},{372,1319},.52);
  F alpha=B(.02,.114,.89,.98,v);
  opacity(alpha,[&](){at(a,0,1.27);tr(-ref.x,-ref.y);traveller(.52,j,side);restore();});
 }
}
// Original drawing of the film's town. The radius, gearing, people and window light are those of span.h.
void town(P pivot,F scale0,F moment,F walk,bool terminals=true){
 F prev=T;T=moment;
 at(pivot,0,scale0);tr(-533,-711);
 for(int n:{-1,1})section(n,false);
 if(awake()>.2)people(walk);
 for(int n:{-1,1}){section(n,true);if(terminals)terminal(n,true);}
 arcFront(fireUp()*joined());
 if(joined()>.01){
   village({533,603},1.45,awake(),20);
   wheel({533,613},26*joined(),T*1.13,22,gilt);patina({533,613},.82*joined(),-T*2.,jade);
   for(int j=0;j<7;j++)knot({533.,636.+j*4.3},.53,j%2?maroon:gilt,joined());
 }
 restore();T=prev;
}
void river(P centre,F width,F h,F a,F t){
 R r(366);
 at(centre,0,width/800.);
 for(int i=0;i<185;i++){
  F v=r(0,1),y=h*v;
  F x=r(-397.,372.)*pow(1-v,.51)+6*sin(t*1.49+v*8);
  F w=r(14,93)*(1-.55*v);
  pen({x-w*.42,y},{x-w*.17,y-2},{x+w*.18,y+2},{x+w*.48,y},r(.69,2.1),i%3?cerulean:jade,a*(1.-.67*v)*r(.31,.86));
 }
 restore();
}
void glass(P o,F radius,F t){
 R r(48972);at(o,-.11,radius/89.);
 ellipse({},93,93);fs(0xede1bd,bark,1.7);
 ring({},89,89,sand,4);ring({},86,86,bark,1.3);ring({},82,82,oc,2.1);
 save();iris({},80);area(-82,-82,165,165,page);
 for(int j=0;j<45;j++){
  P v={r(-98,91),r(-40,60)};
  stroke(v,v+P{35,-5},v+P{40,5},v+P{89,0},r(.48,1.9),j%2?sky:moss,.58);
 }
 for(int j=0;j<8;j++){
  F u=fract(.17*t+j*.3934);
  fish({-119+238*u,(j%3-1)*32.+7*sin(9*u+j)},.07*sin(7*u),.76+.14*cos(j*8),j);
 }
 pen({-64,-25},{-63,-50},{-12,-87},{18,-67},12.,bone,.82);
 restore();restore();
}
void bracket(F x,F y,F z,F phase){
 at({x,y},0,z);for(int i=0;i<3;i++){
   at({0,0},tau/3*i+.23*sin(phase));
   knot({0,-14},.8,i==1?jade:gilt);
   pen({0,0},{4,-4},{2,-10},{0,-14},3,rufous);restore();}
 knot({},1,rufous);restore();
}
}

