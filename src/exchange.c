#include "vmar_lss/infra.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
typedef struct {char *p;size_t n,cap;int failed;} buffer;
static void append(buffer *b,const char *s,size_t n){
 if(b->failed)return;
 if(n>SIZE_MAX-b->n-1){b->failed=1;return;}
 size_t need=b->n+n+1;
 if(need>b->cap){
  size_t cap=b->cap?b->cap:256;
  while(cap<need){if(cap>SIZE_MAX/2){cap=need;break;}cap*=2;}
  char *p=realloc(b->p,cap);
  if(!p){b->failed=1;return;}
  b->p=p;b->cap=cap;
 }
 memcpy(b->p+b->n,s,n);b->n+=n;b->p[b->n]='\0';
}
static void lit(buffer *b,const char *s){append(b,s,strlen(s));}
static void quoted(buffer *b,const char *s){
 static const char hex[]="0123456789abcdef";
 lit(b,"\"");
 for(const unsigned char *p=(const unsigned char*)s;*p;p++){
  if(*p=='"'||*p=='\\'){char a[2]={'\\',(char)*p};append(b,a,2);}
  else if(*p<0x20){char a[6]={'\\','u','0','0',hex[*p>>4],hex[*p&15]};append(b,a,6);}
  else append(b,(const char*)p,1);
 }
 lit(b,"\"");
}
static void field(buffer *b,const char *key,const char *val){
 quoted(b,key);lit(b,":");quoted(b,val);
}
static void next_field(buffer *b,const char *key,const char *val){
 lit(b,",");field(b,key,val);
}
static void span(buffer *b,vmar_lss_span s){
 char tmp[96];
 int n=snprintf(tmp,sizeof(tmp),"{\"start\":%zu,\"end\":%zu}",s.start,s.end);
 if(n<0||(size_t)n>=sizeof(tmp)){b->failed=1;return;}
 append(b,tmp,(size_t)n);
}
vmar_lss_status vmar_lss_document_json(const vmar_lss_document *d,char **out){
 if(!out)return VMAR_LSS_ARGUMENT;
 *out=NULL;if(!d)return VMAR_LSS_ARGUMENT;
 buffer b={0};
 lit(&b,"{");field(&b,"schema_version",VMAR_LSS_SCHEMA_VERSION);
 next_field(&b,"id",vmar_lss_document_id(d));
 next_field(&b,"language",vmar_lss_document_language(d));
 next_field(&b,"text",vmar_lss_document_text(d));
 lit(&b,",\"tokens\":[");
 for(size_t i=0;i<vmar_lss_token_count(d);i++){
  vmar_lss_token t;
  if(vmar_lss_token_get(d,i,&t)!=VMAR_LSS_OK){free(b.p);return VMAR_LSS_ARGUMENT;}
  if(i)lit(&b,",");
  lit(&b,"{");field(&b,"id",t.id);next_field(&b,"lemma",t.lemma);
  next_field(&b,"category",t.category);next_field(&b,"features",t.features);
  next_field(&b,"method",t.method);next_field(&b,"producer",t.producer);
  lit(&b,",\"span\":");span(&b,t.span);lit(&b,"}");
 }
 lit(&b,"],\"dependencies\":[");
 for(size_t i=0;i<vmar_lss_dependency_count(d);i++){
  vmar_lss_dependency t;
  if(vmar_lss_dependency_get(d,i,&t)!=VMAR_LSS_OK){free(b.p);return VMAR_LSS_ARGUMENT;}
  if(i)lit(&b,",");
  lit(&b,"{");field(&b,"id",t.id);next_field(&b,"head_id",t.head_id);
  next_field(&b,"dependent_id",t.dependent_id);next_field(&b,"type",t.type);
  next_field(&b,"producer",t.producer);lit(&b,",\"evidence\":");span(&b,t.evidence);lit(&b,"}");
 }
 lit(&b,"],\"relations\":[");
 for(size_t i=0;i<vmar_lss_relation_count(d);i++){
  vmar_lss_relation t;
  if(vmar_lss_relation_get(d,i,&t)!=VMAR_LSS_OK){free(b.p);return VMAR_LSS_ARGUMENT;}
  if(i)lit(&b,",");
  lit(&b,"{");field(&b,"id",t.id);next_field(&b,"source_id",t.source_id);
  next_field(&b,"operator_id",t.operator_id);next_field(&b,"target_id",t.target_id);
  next_field(&b,"type",t.type);next_field(&b,"polarity",t.polarity);
  next_field(&b,"modality",t.modality);next_field(&b,"producer",t.producer);
  lit(&b,",\"evidence\":");span(&b,t.evidence);lit(&b,"}");
 }
 lit(&b,"]}");
 if(b.failed){free(b.p);return VMAR_LSS_MEMORY;}
 *out=b.p;return VMAR_LSS_OK;
}
void vmar_lss_string_free(char *s){free(s);}
