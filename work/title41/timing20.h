// MPEG-TS carries presentation timestamps in decode order. FFmpeg outputs display order.
static U cadence20(U count,U fallback){
 nclock6=0;
 if(count<2||count>2048)return fallback;
 U origin=time6[0]-900000u;
 for(U i=0;i<count;i++){
 U stamp=time6[i]-origin;
 if(stamp>900000u+90000u*360u)return fallback;
 U j=i;
 while(j&&time6[j-1]>stamp){time6[j]=time6[j-1];--j;}
 time6[j]=stamp;
 }
 for(U i=1;i<count;i++){
 U delta=time6[i]-time6[i-1];
 if(delta<900||delta>18000)return fallback;
 }
 nclock6=count;
 return (U)(((uint64_t)(time6[count-1]-time6[0])*100+4*(count-1))/(9*(count-1)));
}
// Preserve the old nearest-neighbour resampling exactly without per-sample division.
static __attribute__((unused)) U resample20(const short *samples,U frames,U ch,U rate,short *out){
 if(!samples||!out||!frames||frames>1024||!ch||ch>2||rate<16000||rate>48000)return 0;
 U n=frames*48000/rate,j=0,phase=0;
 for(U i=0;i<n;i++){
 out[2*i]=samples[j*ch];out[2*i+1]=samples[(j+1)*ch-1];
 phase+=rate;if(phase>=48000){phase-=48000;j++;}
 }
 return n;
}
