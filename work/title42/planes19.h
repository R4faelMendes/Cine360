#ifndef CINE_PLANES19
#define CINE_PLANES19
// Borrowed FFmpeg planes. Retain an AVFrame reference for asynchronous use.
typedef struct {const unsigned char *data[3];int stride[3];} Planes19;
typedef int (*Render9)(const Planes19*,unsigned,unsigned,unsigned,int*);
#endif
