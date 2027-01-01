// Mailbox with one producer and one worker. Commands and payloads belong
// to the main thread in FREE/DONE, to the worker in BUSY.
enum {COLUMNS35=8,CARD_W31=189,CARD_H31=282,ART_W35=423,ART_H35=633};
#ifdef CINE_HD_CHECK
#define TEST_FILE39 "https://fixture.invalid/diagnostic.mp4"
extern const unsigned char mp4Start39[],mp4End39[];
#endif
enum {FREE31, BUSY31, DONE31};
enum {COVER31=1, PAGE31, VIDEO31, INFO31, CHECK32, SEASON32,LARGE35,RANGE39,PREPARE40,LISTHD41};
typedef struct {
 U state,stop;
 int kind,status,http,reused,disk;
 U width,length,ms;
 U rangeStart39,rangeTotal39;
 char url[768];
 U pixels[ART_W35*ART_H35];
 unsigned char *bytes;
} Job31;
extern Job31 job31;
static inline U state31(void){return __atomic_load_n(&job31.state,__ATOMIC_ACQUIRE);}
static inline void publish31(U v){__atomic_store_n(&job31.state,v,__ATOMIC_RELEASE);}
int launch31(void);
int shutdown31(void);
unsigned char *takeRange39(unsigned char *);
unsigned char *takeVideo31(unsigned char *);
