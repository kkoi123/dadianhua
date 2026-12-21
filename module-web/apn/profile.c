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
 if(sendq(cl,id,data,n,buf,sizeof buf,&len,4000)||len>sizeof buf)return 0;
 byte *p=field(2,&s);return p&&s==4&&!p[0]&&!p[1];
}
static int valid(const char *s){
 size_t n=strlen(s);
 if(!n||n>63||strspn(s,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-")!=n)return 0;
 return !strchr(".-",*s)&&!strchr(".-",s[n-1])&&!strstr(s,"..")&&!strstr(s,".-")&&!strstr(s,"-.");
}
static int profile(char *s){
 byte id[]={1,2,0,0,1};unsigned n;
 if(!req(0x2b,id,sizeof id))return 0;
 byte *p=field(0x14,&n);if(!p||n>63)return 0;
 memcpy(s,p,n);s[n]=0;if(strlen(s)!=n)return 0;

 if(n && (!valid(s)))return 0;
 field(0x1b,&n);if(n)return 0;field(0x1c,&n);if(n)return 0;
 return 1;
}
int main(int argc,char **argv){
 setbuf(stdout,NULL);
 alarm(20);
 void *h=dlopen("/usr/lib/libqmi_cci.so.1",RTLD_NOW|RTLD_GLOBAL);
 lib=dlopen("/usr/lib/libqmiservices.so.1",RTLD_NOW|RTLD_GLOBAL);
 if(!h||!lib)return 1;
 get=dlsym(h,"qmi_client_get_any_service");init=dlsym(h,"qmi_client_init");
 sendq=dlsym(h,"qmi_client_send_raw_msg_sync");rel=dlsym(h,"qmi_client_release");
 if(!get||!init||!sendq||!rel)return 2;
 byte empty=0;char plmn[8]={0},apn[64]={0};unsigned n;
 if(!connectq("nas_qmi_idl_service_object_v01")||!req(0x25,&empty,0)){puts("SIM unavailable");return 3;}
 byte *p=field(1,&n);if(!p||n<5)return 3;
 unsigned mcc=p[0]+256*p[1],mnc=p[2]+256*p[3];
 if(!mcc||mcc>999||mnc>999)return 3;
 snprintf(plmn,sizeof plmn,"%03u%02u",mcc,mnc);
 if(!connectq("wds_qmi_idl_service_object_v01")||!profile(apn))return 4;
 if(argc==4){
  if(strcmp(argv[1],plmn)||strcmp(argv[2],*apn?apn:"_")||(strcmp(argv[3],"_")&&!valid(argv[3])))return 5;
  char *next=!strcmp(argv[3],"_")?"":argv[3];
  if(strcmp(apn,next)){
   byte msg[71]={1,2,0,0,1,0x14,0,0};
   msg[6]=strlen(next);memcpy(msg+8,next,msg[6]);
   if(!req(0x28,msg,8+msg[6]))return 8;
  }
  if(!profile(apn)||strcmp(apn,next))return 9;
 }else if(argc!=1)return 6;
 printf("%s %s\n",plmn,*apn?apn:"_");
 rel(cl);return 0;
}
#include <stdlib.h>
