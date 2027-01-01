// Only prepare the BR provider page for the highlighted episode. No
// media request, persisted URL, or separate connection pool in the menu.
static char pending40[512],resolved40[512];
static uint64_t readyAt40;
static int usePrepared40(const char *page,char *out){
 if(!*resolved40||strcmp(page,pending40))return 0;
 int valid=now()-readyAt40<20000000&&source17(resolved40)==6&&supported6(resolved40);
 if(valid)add(out,resolved40);
 resolved40[0]=pending40[0]=0;
 return valid;
}
static void finishPrepare40(void){
 if(job31.status||!job31.length||job31.length>=sizeof list6||strcmp(pending40,job31.url))return;
 char tmp[512];
 if(!upbolt17((char*)job31.bytes,tmp)||source17(tmp)!=6||!supported6(tmp))return;
 add(resolved40,tmp);readyAt40=now();
}
static void prepare40(unsigned ep){
 if(ep>=128||!firstOriginal35[ep])return;
 const char *url=providers[ep][0];
 if(source17(url)!=6||supported6(url)||!strcmp(url,pending40))return;
 if(startJob31(PREPARE40,url)){add(pending40,url);resolved40[0]=0;}
}
