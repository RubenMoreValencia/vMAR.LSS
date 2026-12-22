#include "vmar_lss/infra.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct vmar_lss_catalog { size_t n; vmar_lss_language_profile *items; };
struct feature { char *key,*value; };
struct vmar_lss_features { size_t n; struct feature *items; };
static int letter(unsigned char c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z');}
static int digit(unsigned char c){return c>='0'&&c<='9';}
static unsigned char lower_ascii(unsigned char c){return c>='A'&&c<='Z'?(unsigned char)(c+32):c;}
static int same_tag(const char *a,const char *b){
 while(*a&&*b){if(lower_ascii((unsigned char)*a)!=lower_ascii((unsigned char)*b))return 0;a++;b++;}
 return *a==*b;
}
static int nonempty(const char *s){return s&&*s&&vmar_lss_utf8_validate(s,strlen(s))==VMAR_LSS_OK;}
static char *dup_text(const char *s){size_t n=strlen(s);char *p=malloc(n+1);if(p)memcpy(p,s,n+1);return p;}
vmar_lss_status vmar_lss_language_tag_validate(const char *tag){
 if(!tag||!*tag)return VMAR_LSS_ARGUMENT;
 const unsigned char *p=(const unsigned char*)tag;size_t n=0;
 while(*p&&*p!='-'){if(!letter(*p)||++n>8)return VMAR_LSS_ARGUMENT;p++;}
 if(n<2)return VMAR_LSS_ARGUMENT;
 while(*p){
  p++;n=0;
  while(*p&&*p!='-'){if((!letter(*p)&&!digit(*p))||++n>8)return VMAR_LSS_ARGUMENT;p++;}
  if(!n)return VMAR_LSS_ARGUMENT;
 }
 return VMAR_LSS_OK;
}
#define PROFILE_FIELDS(X) X(id) X(language) X(revision) X(normalization) X(tokenization) X(morphology) X(syntax) X(semantics) X(resource_id)
static void clear_profile(vmar_lss_language_profile *p){
#define FREE_FIELD(f) free((void*)p->f);
 PROFILE_FIELDS(FREE_FIELD)
#undef FREE_FIELD
}
vmar_lss_status vmar_lss_catalog_create(vmar_lss_catalog **out){
 if(!out)return VMAR_LSS_ARGUMENT;
 *out=calloc(1,sizeof(**out));return *out?VMAR_LSS_OK:VMAR_LSS_MEMORY;
}
void vmar_lss_catalog_free(vmar_lss_catalog *c){
 if(!c)return;
 for(size_t i=0;i<c->n;i++)clear_profile(&c->items[i]);
 free(c->items);free(c);
}
vmar_lss_status vmar_lss_catalog_add(vmar_lss_catalog *c,const vmar_lss_language_profile *p){
 if(!c||!p)return VMAR_LSS_ARGUMENT;
#define VALID_FIELD(f) if(!nonempty(p->f))return VMAR_LSS_ARGUMENT;
 PROFILE_FIELDS(VALID_FIELD)
#undef VALID_FIELD
 if(vmar_lss_language_tag_validate(p->language)!=VMAR_LSS_OK)return VMAR_LSS_ARGUMENT;
 for(size_t i=0;i<c->n;i++){
  const vmar_lss_language_profile *q=&c->items[i];
  if(!strcmp(q->id,p->id)||(same_tag(q->language,p->language)&&!strcmp(q->revision,p->revision)))
   return VMAR_LSS_DUPLICATE;
 }
 if(c->n>=SIZE_MAX/sizeof(*c->items)-1)return VMAR_LSS_MEMORY;
 vmar_lss_language_profile x={0};
#define COPY_FIELD(f) x.f=dup_text(p->f);if(!x.f){clear_profile(&x);return VMAR_LSS_MEMORY;}
 PROFILE_FIELDS(COPY_FIELD)
#undef COPY_FIELD
 void *a=realloc(c->items,(c->n+1)*sizeof(*c->items));
 if(!a){clear_profile(&x);return VMAR_LSS_MEMORY;}
 c->items=a;c->items[c->n++]=x;return VMAR_LSS_OK;
}
size_t vmar_lss_catalog_count(const vmar_lss_catalog *c){return c?c->n:0;}
vmar_lss_status vmar_lss_catalog_get(const vmar_lss_catalog *c,size_t i,vmar_lss_language_profile *out){
 if(!c||!out)return VMAR_LSS_ARGUMENT;
 if(i>=c->n)return VMAR_LSS_RANGE;
 *out=c->items[i];return VMAR_LSS_OK;
}
vmar_lss_status vmar_lss_catalog_find(const vmar_lss_catalog *c,const char *lang,const char *rev,vmar_lss_language_profile *out){
 if(!c||!out||!nonempty(rev)||vmar_lss_language_tag_validate(lang)!=VMAR_LSS_OK)return VMAR_LSS_ARGUMENT;
 for(size_t i=0;i<c->n;i++)if(same_tag(c->items[i].language,lang)&&!strcmp(c->items[i].revision,rev)){
  *out=c->items[i];return VMAR_LSS_OK;
 }
 return VMAR_LSS_NOT_FOUND;
}
vmar_lss_status vmar_lss_features_create(vmar_lss_features **out){
 if(!out)return VMAR_LSS_ARGUMENT;
 *out=calloc(1,sizeof(**out));return *out?VMAR_LSS_OK:VMAR_LSS_MEMORY;
}
void vmar_lss_features_free(vmar_lss_features *f){
 if(!f)return;
 for(size_t i=0;i<f->n;i++){free(f->items[i].key);free(f->items[i].value);}
 free(f->items);free(f);
}
vmar_lss_status vmar_lss_features_add(vmar_lss_features *f,const char *key,const char *value){
 if(!f||!nonempty(key)||!nonempty(value))return VMAR_LSS_ARGUMENT;
 for(size_t i=0;i<f->n;i++)if(!strcmp(f->items[i].key,key))return VMAR_LSS_DUPLICATE;
 if(f->n>=SIZE_MAX/sizeof(*f->items)-1)return VMAR_LSS_MEMORY;
 struct feature x={dup_text(key),dup_text(value)};
 if(!x.key||!x.value){free(x.key);free(x.value);return VMAR_LSS_MEMORY;}
 void *p=realloc(f->items,(f->n+1)*sizeof(*f->items));
 if(!p){free(x.key);free(x.value);return VMAR_LSS_MEMORY;}
 f->items=p;f->items[f->n++]=x;return VMAR_LSS_OK;
}
size_t vmar_lss_features_count(const vmar_lss_features *f){return f?f->n:0;}
vmar_lss_status vmar_lss_features_get(const vmar_lss_features *f,const char *key,const char **out){
 if(!f||!out||!nonempty(key))return VMAR_LSS_ARGUMENT;
 *out=NULL;
 for(size_t i=0;i<f->n;i++)if(!strcmp(f->items[i].key,key)){*out=f->items[i].value;return VMAR_LSS_OK;}
 return VMAR_LSS_NOT_FOUND;
}
