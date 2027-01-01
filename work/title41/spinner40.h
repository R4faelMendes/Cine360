// Clockwise 8-octant phase without floating-point or a trigonometry table.
static U phase40(int x,int y){
 int ax=x<0?-x:x,ay=y<0?-y:y;
 if(!ax&&!ay)return 0;
 U angle=ax>ay?64-32*ay/ax:32*ax/ay;
 if(y>0)angle=128-angle;
 return (x<0?256-angle:angle)&255;
}
// Pixel in the native menu format. The video surface uses a different
// byte order and an opaque alpha byte, applied once at the tile write.
static U wheelPixel40(int x,int y,int r,U phase){
 int d=(x*x+y*y)*1024/(r*r);
 if(d<356||d>595)return 0x101c15;
 int edge=d<407?d-356:d>544?595-d:51;
 U trail=(phase-phase40(x,y))&255;
 int intensity=trail>205?0:(205-trail)*220/205;
 int gain=edge*(intensity+35)/51;
 return (16+gain*174/255)|((28+gain*224/255)<<8)|((21+gain*84/255)<<16);
}
