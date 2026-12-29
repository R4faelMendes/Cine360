static void scale18(U *dst,U width,U height){
 if(width==1280&&height==720){
 for(U y=0;y<360;y++,dst+=2560){
 for(U x=0;x<640;x++){
 U value=frame[y][x];U i=2*x;
 dst[i]=dst[i+1]=dst[1280+i]=dst[1281+i]=value;
 }}
 return;
 }
 static unsigned short map[1920];static U cached;
 if(width!=cached){for(U x=0;x<width;x++)map[x]=(unsigned short)(x*640/width);cached=width;}
 U previousRow=360;
 for(U j=0;j<height;j++,dst+=width){
 U y=j*360/height;
 if(y==previousRow){const U *prev=dst-width;for(U i=0;i<width;i++)dst[i]=prev[i];continue;}
 previousRow=y;const U *src=frame[y];
 if(width==1280){for(U i=0;i<640;i++){U p=src[i];dst[2*i]=p;dst[2*i+1]=p;}}
 else if(width==1920){for(U i=0;i<640;i++){U p=src[i];dst[3*i]=p;dst[3*i+1]=p;dst[3*i+2]=p;}}
 else for(U x=0;x<width;x++)dst[x]=src[map[x]];
 }
}
static int convert18(const unsigned char *pic,U w,U h){
 if(!w||!h||w>864||h>576||((w|h)&1))return 1;
 U dw=640,dh=360;if(w*360>640*h)dh=640*h/w;else dw=360*w/h;
 if(!dh||!dw)return 1;
 static U cols[640],lastW,lastDW;
 if(lastW!=w||lastDW!=dw){
 for(U i=0;i<dw;i++)cols[i]=i*w/dw;
 lastDW=dw;lastW=w;
 }
 for(U j=0;j<dh;j++){
 U y=j*h/dh;U *row=frame[j+(360-dh)/2]+(640-dw)/2;
 const unsigned char *lum=pic+y*w,*ub=pic+w*h+(y/2)*(w/2),*vb=ub+w*h/4;
 for(U i=0;i<dw;i++){
 U x=cols[i];int l=(lum[x]-16)*298+128,u=ub[x/2]-128,v=vb[x/2]-128;
 row[i]=clamp8((l+409*v)>>8)|(clamp8((l-100*u-208*v)>>8)<<8)|(clamp8((l+516*u)>>8)<<16);
 }}
 return 0;
}
