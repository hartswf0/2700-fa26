// Chapter XI. The houses and the stratum of light beneath them share one state.
// A curve is measured at the same material coordinates as the bridge deck.
constexpr C prism[7]={0xd95039,0xf08d37,0xeabf37,0x72a765,0x39a6a1,0x296e9c,0x87577f};
F fireUp(){return B(50.,52.,61.47,62.76)+S(113.49,116.81);}
F fireLight(){return B(53.,58.,60.72,62.3)+S(116.9,119.62);}
void underside(int side,F k){
 const F power=fireUp()*joined(), glow=fireLight();
 if(power<.001)return;
 F l0=sat(power*1.35-.35), right=side==1;
 for(int j=0;j<7;j++){
  C c=prism[j];
  Path p;
  for(int i=0;i<=72;i++){
   F u=k*i/72.;
   F y=5+j*3.8+2.5*(1.-pow(u,.79));
   p.push_back(deckAt(side,u,y));
  }
  draw(p,c,6.8,.71*power);
  draw(p,blend(c,bone,.49),1.1,.85*power);
 }
 for(int i=0;i<33;i++){
   F q=(i+.11)/33;if(q>k)break;
   P a=deckAt(side,q,6),b=deckAt(side,q,30);
   ln(a,b,bone,.76,power*.8);
 }
 for(int i=0;i<31;i++){
   F u=(i+.37)/31.;
   F phase=fract(.61*T+sin(i*41.7+side));
   F g=glow*power*sin(pi*phase)*(.5+.5*cos(i*67.+T*2.));
   if(g<.008)continue;
   P a=deckAt(side,u,31.+74*phase*phase);
   pen(a-P{4,9},a-P{2,3},a,a+P{1,5},1.25,prism[i%7],g);
   dot(a,1.4+sin(T*4+i)*.64,prism[i%7],g);
 }
}
void arcFront(F p){
 if(p<.01)return;
 for(int i=0;i<7;i++){
  Path band;
  for(int j=0;j<=144;j++)band.push_back(onSpan(274+518.*j/144,-5.+i*2.59));
  draw(band,prism[i],3.27,p*.98);
  draw(band,bone,.53,p*.62);
 }
 for(int j=0;j<28;j++){
  F u=fract(.076*T+j/28.);
  P a=onSpan(274+518*u,2.6+sin(j*38.+T*2.)*6.);
  F v=sin(pi*u)*p;
  if(v<.02)continue;
  oval(a,5.,1.9,0xffffef,v*.9,incline(a.x));
 }
}
// One looping rainbow, separate strands, carried in the wake of the pilot.
void aftersail(P anchor,F length,F shift,F a){
 if(length<.8||a<.008)return;
 for(int j=0;j<7;j++){
  Path curve;
  for(int n=0;n<=126;n++){
   F u=n/126.,v=shift+u*3.7;
   F z=sin(pi*u)*S(0,121,length);
   curve.push_back(anchor+P{length*u+26*sin(v*1.61)*z,15*u+41*z*cos(v*1.61)-50*z+z*12*sin(T*3-4*u)+(j-3)*3.7*(.19+1.07*z)});
  }
  draw(curve,prism[j],3.74,a*.88);
  draw(curve,bone,.6,a*.91);
 }
}
