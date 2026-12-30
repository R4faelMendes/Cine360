typedef struct {const char *base;unsigned calls,bytes;} Session13;
extern int read13(const char*,const char*,unsigned char**,unsigned*,int*);
extern int append13(const unsigned char*,size_t);
static JSValue get13(JSContext *c,JSValueConst self,int argc,JSValueConst *argv){(void)self;
 Session13 *s=JS_GetContextOpaque(c);
 if(!s||argc<1||!JS_IsString(argv[0])||s->calls>=6)return JS_NULL;
 s->calls++;
 size_t size=0;const char *url=JS_ToCStringLen(c,&size,argv[0]);
 if(!url)return JS_EXCEPTION;
 unsigned char *data=NULL;unsigned len=0;int status=0;
 int ok=size&&size<500&&strlen(url)==size&&read13(s->base,url,&data,&len,&status);
 JS_FreeCString(c,url);
 if(!ok||len>2097152-s->bytes)return JS_NULL;
 s->bytes+=len;
 if(status!=200)return JS_NewInt32(c,status);
 return JS_NewArrayBufferCopy(c,data,len);
}
static JSValue push13(JSContext *c,JSValueConst self,int argc,JSValueConst *argv){(void)self;
 if(argc!=1)return JS_FALSE;
 size_t n=0;uint8_t *p=JS_GetArrayBuffer(c,&n,argv[0]);
 if(!p)return JS_EXCEPTION;
 return append13(p,n)?JS_TRUE:JS_FALSE;
}
