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
static const char *match(const char *plmn){
 static const char *pairs[][2]={
 {"46000","cmnet"},{"46002","cmnet"},{"46004","cmnet"},{"46007","cmnet"},{"46008","cmnet"},{"46013","cmnet"},{"46060","cmnet"},
 {"46001","3gnet"},{"46009","3gnet"},{"46003","ctnet"},{"46011","ctnet"},
 {"45412","cmhk"},{"45413","cmhk"}};
 for(unsigned i=0;i<sizeof(pairs)/sizeof(*pairs);i++)if(!strcmp(plmn,pairs[i][0]))return pairs[i][1];
 return NULL;
}
static int profile(char *s){
 byte id[]={1,2,0,0,1};unsigned n;
 if(!req(0x2b,id,sizeof id))return 0;
 byte *p=field(0x14,&n);if(!p||n>63)return 0;
 memcpy(s,p,n);s[n]=0;if(strlen(s)!=n)return 0;
 int ok=(!n||!strcasecmp(s,"cmnet")||!strcasecmp(s,"ctnet")||!strcasecmp(s,"3gnet")||!strcasecmp(s,"cmhk"));
 field(0x1b,&n);if(n)ok=0;field(0x1c,&n);if(n)ok=0;
 return ok?1:2;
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
 byte empty=0;char plmn[6]={0},apn[64]={0};unsigned n;
 if(!connectq("nas_qmi_idl_service_object_v01")||!req(0x25,&empty,0)){puts("SIM unavailable");return 3;}
 byte *p=field(1,&n);if(!p||n<5||p[3]||p[2]>99||p[1]!=1)return 3;
 snprintf(plmn,6,"%03u%02u",256+p[0],p[2]);memset(buf,0,sizeof buf);if(strspn(plmn,"0123456789")!=5)return 3;
 const char *target=match(plmn);
 printf("home=%s target=%s\n",plmn,target?target:"unknown");
 if(!connectq("wds_qmi_idl_service_object_v01"))return 4;
 int status=profile(apn);
 printf("profile1=%s\n",status==1?(*apn?apn:"empty"):status==2?"custom":"unavailable");
 if(argc==1){
  byte q[]={16,4,0,8,0,0,0};
  if(req(0x2d,q,sizeof q)){
   p=field(0x14,&n);
   if(p&&n&&n<64){
    memcpy(apn,p,n);apn[n]=0;
    printf("active=%s\n",!strcasecmp(apn,"cmnet")||!strcasecmp(apn,"ctnet")||!strcasecmp(apn,"3gnet")||!strcasecmp(apn,"cmhk")?apn:"other");
   }
  }
 }else{
  if(argc!=4||!target||status!=1||strcmp(argv[2],plmn)||strcmp(argv[3],*apn?apn:"empty"))return 5;
  const char *next=!strcmp(argv[1],"blank")?"":!strcmp(argv[1],"fallback")?target:NULL;
  if(!next)return 6;
  if(strcasecmp(apn,next)){
   byte msg[24]={1,2,0,0,1,0x14,0,0};
   msg[6]=strlen(next);memcpy(msg+8,next,msg[6]);
   if(!req(0x28,msg,8+msg[6]))return 8;
   if(profile(apn)!=1||strcasecmp(apn,next))return 9;
   printf("verified=%s\n",*apn?apn:"empty");
  }
 }
 rel(cl);return 0;
}
#include <stdlib.h>
