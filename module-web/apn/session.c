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
int main(int argc,char **argv){
 setbuf(stdout,NULL);
 alarm(5);
 void *h=dlopen("/usr/lib/libqmi_cci.so.1",RTLD_NOW|RTLD_GLOBAL);
 lib=dlopen("/usr/lib/libqmiservices.so.1",RTLD_NOW|RTLD_GLOBAL);
 if(!h||!lib)return 1;
 get=dlsym(h,"qmi_client_get_any_service");init=dlsym(h,"qmi_client_init");
 sendq=dlsym(h,"qmi_client_send_raw_msg_sync");rel=dlsym(h,"qmi_client_release");
 if(!get||!init||!sendq||!rel)return 2;

 unsigned n; byte *p;
 if(argc!=3||strlen(argv[2])!=1||argv[2][0]<48||argv[2][0]>55||!connectq("wds_qmi_idl_service_object_v01"))return 5;
 byte b[]={0x10,8,0,5,0,0,0,0,0,0,0,0x11,1,0,1};
 b[14]=1+argv[2][0]-48;
 byte a[]={1,1,0,4},q[]={16,4,0,9,1,0,0};
 if(!req(0xa2,b,sizeof b)||!req(0x4d,a,4)||!req(0x22,a,0))return 6;
 p=field(1,&n);if(!n||*p!=2||!req(0x2d,q,sizeof q))return 7;
 p=field(0x1e,&n);if(n!=4)return 8;
 char ip[20];snprintf(ip,sizeof ip,"%u.%u.%u.%u",p[3],p[2],p[1],p[0]);
 if(strcmp(ip,argv[1]))return 9;
 p=field(0x14,&n);if(!n||n>100)return 10;
 for(unsigned i=0;i<n;i++)if(!p[i]||!strchr("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-",p[i]))return 11;
 printf("%.*s\n",(int)n,p);
 rel(cl);return 0;
}
#include <stdlib.h>
