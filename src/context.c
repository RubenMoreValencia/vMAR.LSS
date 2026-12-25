#include "vmar_lss/context.h"
#include "vmar_lss/lss.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int present(const char *s){return s && *s;}
int lss_ctx_resolve(const lss_ctx_candidate *c,size_t n,const lss_ctx_features *ctx,
 lss_ctx_decision *d,lss_ctx_outcome *out,size_t *selected){
 if(!ctx||!out||!selected||(n&&(!c||!d)))return 1;
 *selected=SIZE_MAX; *out=LSS_CTX_NO_CANDIDATES;
 size_t best=SIZE_MAX,ties=0;unsigned requested=0;
 for(int j=0;j<LSS_CTX_FEATURES;j++)requested+=present(ctx->value[j]);
 for(size_t i=0;i<n;i++){
  if(!present(c[i].id)||!present(c[i].lemma)||!present(c[i].method))return 1;
  d[i]=(lss_ctx_decision){LSS_CTX_ELIGIBLE,0,0,-1};
  for(int j=0;j<LSS_CTX_FEATURES;j++){
   if(!present(ctx->value[j]))continue;
   if(!present(c[i].features.value[j])){d[i].missing++;continue;}
   if(strcmp(ctx->value[j],c[i].features.value[j])){
    d[i].state=LSS_CTX_REJECT_CONFLICT;d[i].conflict_feature=j;break;
   }
   d[i].matched++;
  }
  if(d[i].state==LSS_CTX_REJECT_CONFLICT)continue;
  if(best==SIZE_MAX||c[i].priority<c[best].priority||
     (c[i].priority==c[best].priority&&d[i].matched>d[best].matched)){best=i;ties=1;}
  else if(c[i].priority==c[best].priority&&d[i].matched==d[best].matched)ties++;
 }
 if(best==SIZE_MAX){if(n)*out=LSS_CTX_INSUFFICIENT;return 0;}
 if(requested&&d[best].missing){*out=LSS_CTX_INSUFFICIENT;return 0;}
 if(ties>1){
  for(size_t i=0;i<n;i++)if(d[i].state==LSS_CTX_ELIGIBLE&&
   c[i].priority==c[best].priority&&d[i].matched==d[best].matched)d[i].state=LSS_CTX_TIED;
  *out=LSS_CTX_AMBIGUOUS;return 0;
 }
 d[best].state=LSS_CTX_SELECTED;*selected=best;*out=LSS_CTX_RESOLVED;return 0;
}
static size_t decode_key(const unsigned char *s,uint32_t *c){
 if(*s<128){*c=*s;return 1;}
 if(*s<224){*c=((s[0]&31u)<<6)|(s[1]&63u);return 2;}
 if(*s<240){*c=((s[0]&15u)<<12)|((s[1]&63u)<<6)|(s[2]&63u);return 3;}
 *c=((s[0]&7u)<<18)|((s[1]&63u)<<12)|((s[2]&63u)<<6)|(s[3]&63u);return 4;
}
static uint32_t compose(uint32_t a,uint32_t b){
 if(b==0x301){switch(a){case 'a':return 0xe1;case 'e':return 0xe9;case 'i':return 0xed;case 'o':return 0xf3;case 'u':return 0xfa;}}
 if(b==0x303&&a=='n')return 0xf1;
 if(b==0x308&&a=='u')return 0xfc;
 return 0;
}
int lss_ctx_key(const char *text,char **out){
 if(!out)return 1;
 *out=NULL;if(!text)return 1;
 size_t n=strlen(text);
 if(vmar_lss_utf8_validate(text,n)!=VMAR_LSS_OK)return 1;
 char *p=malloc(n+1);if(!p)return 2;
 size_t w=0;uint32_t pending=0;
 for(size_t i=0;i<n;){
  uint32_t c;size_t k=decode_key((const unsigned char*)text+i,&c);i+=k;
  if(c==0x2019)c='\'';
  if(c>='A'&&c<='Z')c+=32;
  else if(c>=0xc0&&c<=0xde&&c!=0xd7)c+=32;
  uint32_t combined=compose(pending,c);
  if(combined){pending=combined;continue;}
  if(pending){
   if(pending<128)p[w++]=(char)pending;
   else if(pending<2048){p[w++]=(char)(0xc0|(pending>>6));p[w++]=(char)(0x80|(pending&63));}
   else if(pending<65536){p[w++]=(char)(0xe0|(pending>>12));p[w++]=(char)(0x80|((pending>>6)&63));p[w++]=(char)(0x80|(pending&63));}
   else {p[w++]=(char)(0xf0|(pending>>18));p[w++]=(char)(0x80|((pending>>12)&63));p[w++]=(char)(0x80|((pending>>6)&63));p[w++]=(char)(0x80|(pending&63));}
  }
  pending=c;
 }
 /* Flush final scalar by encoding it directly. */
 if(pending<128){if(pending)p[w++]=(char)pending;}
 else if(pending<2048){p[w++]=(char)(0xc0|(pending>>6));p[w++]=(char)(0x80|(pending&63));}
 else if(pending<65536){p[w++]=(char)(0xe0|(pending>>12));p[w++]=(char)(0x80|((pending>>6)&63));p[w++]=(char)(0x80|(pending&63));}
 else {p[w++]=(char)(0xf0|(pending>>18));p[w++]=(char)(0x80|((pending>>12)&63));p[w++]=(char)(0x80|((pending>>6)&63));p[w++]=(char)(0x80|(pending&63));}
 p[w]=0;*out=p;return 0;
}

int lss_ctx_expand(const char *language,const char *token,lss_ctx_expansion *out){
 static const struct {const char *lang,*form,*rule,*parts[3];size_t count;} rows[]={
  {"es","al","es.al.a_el",{"a","el",NULL},2},
  {"es","del","es.del.de_el",{"de","el",NULL},2},
  {"es","dímelo","es.dimelo.imperativo",{"di","me","lo"},3},
  {"en","can't","en.can_not",{"can","not",NULL},2},
  {"en","doesn't","en.does_not",{"does","not",NULL},2},
  {"en","didn't","en.did_not",{"did","not",NULL},2},
  {"en","won't","en.will_not",{"will","not",NULL},2},
  {"en","isn't","en.is_not",{"is","not",NULL},2}
 };
 if(!out)return 1;
 *out=(lss_ctx_expansion){0};
 if(!language||!token)return 1;
 char *key=NULL;int st=lss_ctx_key(token,&key);if(st)return st;
 for(size_t i=0;i<sizeof(rows)/sizeof(rows[0]);i++){
  if(strcmp(language,rows[i].lang)||strcmp(key,rows[i].form))continue;
  out->language=rows[i].lang;out->rule=rows[i].rule;out->count=rows[i].count;
  for(size_t j=0;j<out->count;j++)out->parts[j]=rows[i].parts[j];
  break;
 }
 free(key);return 0;
}
