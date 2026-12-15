#include <stdio.h>
#include <unistd.h>
#include <dlfcn.h>
#include <stdint.h>
#include <string.h>
typedef struct { unsigned int info[5]; } ServiceInfo;
typedef int (*GetService)(void *, ServiceInfo *);
typedef int (*Init)(ServiceInfo *, void *, void *, void *, void *, void **);
typedef int (*Send)(void *, unsigned int, void *, unsigned int, void *, unsigned int, unsigned int *, unsigned int);
typedef int (*Release)(void *);
#include <strings.h>
static void *lib,*cl;
static GetService get; static Init init; static Send sendq; static Release rel;
typedef unsigned char byte;
static byte buf[8192];static unsigned len;
static int connectq(const char *sym){
 if(cl){rel(cl);cl=NULL;}
 void *obj=dlsym(lib,sym);ServiceInfo si={{0}};
 return obj&&!get(obj,&si)&&!init(&si,obj,NULL,NULL,NULL,&cl);
}
static byte *field(unsigned tag,unsigned *size){
 *size=0;
 for(unsigned i=0;i+3<=len;){
 unsigned t=buf[i],n=buf[i+1]+256*buf[i+2];i+=3;
 if(n>len-i)return NULL;
 if(t==tag){*size=n;return buf+i;}i+=n;}
 return NULL;
}
static int req(int id,byte *data,unsigned n){
 unsigned s; len=0;
 if(sendq(cl,id,data,n,buf,sizeof buf,&len,1800)||len>sizeof buf)return 0;
 byte *p=field(2,&s);return p&&s==4&&!p[0]&&!p[1];
}
int main(void){
 setbuf(stdout,NULL);
 alarm(5);
 void *h=dlopen("/usr/lib/libqmi_cci.so.1",RTLD_NOW|RTLD_GLOBAL);
 lib=dlopen("/usr/lib/libqmiservices.so.1",RTLD_NOW|RTLD_GLOBAL);
 if(!h||!lib)return 1;
 get=dlsym(h,"qmi_client_get_any_service");init=dlsym(h,"qmi_client_init");
 sendq=dlsym(h,"qmi_client_send_raw_msg_sync");rel=dlsym(h,"qmi_client_release");
 if(!get||!init||!sendq||!rel)return 2;

 byte empty=0;unsigned n;
 if(!connectq("nas_qmi_idl_service_object_v01")||!req(0x24,&empty,0))return 3;
 byte *p=field(1,&n);
 if(!p||n<6||n!=5u+p[4]||p[0]!=1||!memchr(p+5,8,p[4]))return 4;
 if(!connectq("wds_qmi_idl_service_object_v01")||!req(0x85,&empty,0))return 5;
 p=field(0x10,&n);if(!p||!n||n>100)return 6;
 for(unsigned i=0;i<n;i++)if(!p[i]||!strchr("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-",p[i]))return 7;
 printf("%.*s\n",(int)n,p);
 rel(cl);return 0;
}
#include <stdlib.h>
