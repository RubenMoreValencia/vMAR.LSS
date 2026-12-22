#include "vmar_lss/lss.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct vmar_lss_document {
 char *id,*language,*text;
 size_t bytes, nt, nr;
 vmar_lss_token *tokens;
 vmar_lss_relation *relations;
 size_t nd; vmar_lss_dependency *dependencies;
};
static char *copy_string(const char *s) {
 size_t n=strlen(s);
 if(n==SIZE_MAX) return NULL;
 char *p=malloc(n+1);
 if(p) memcpy(p,s,n+1);
 return p;
}
static int valid_string(const char *s, int required) {
 return s && (!required || *s) && vmar_lss_utf8_validate(s,strlen(s))==VMAR_LSS_OK;
}
/* Bounded RFC 3629 scalar validation, rejecting overlong forms and surrogates. */
vmar_lss_status vmar_lss_utf8_validate(const char *text,size_t n) {
 if(!text && n) return VMAR_LSS_ARGUMENT;
 const unsigned char *s=(const unsigned char *)text;
 for(size_t i=0;i<n;) {
  unsigned c=s[i++], need=0, lo=0x80, hi=0xbf;
  if(c<=0x7f) continue;
  if(c>=0xc2 && c<=0xdf) need=1;
  else if(c>=0xe0 && c<=0xef) {
   need=2; if(c==0xe0) lo=0xa0; if(c==0xed) hi=0x9f;
  } else if(c>=0xf0 && c<=0xf4) {
   need=3; if(c==0xf0) lo=0x90; if(c==0xf4) hi=0x8f;
  } else return VMAR_LSS_UTF8;
  if(n-i<need || s[i]<lo || s[i]>hi) return VMAR_LSS_UTF8;
  ++i;
  for(unsigned j=1;j<need;j++,i++) if(s[i]<0x80 || s[i]>0xbf) return VMAR_LSS_UTF8;
 }
 return VMAR_LSS_OK;
}
const char *vmar_lss_version(void){return VMAR_LSS_VERSION;}
unsigned vmar_lss_abi(void){return VMAR_LSS_ABI;}
const char *vmar_lss_status_string(vmar_lss_status s) {
 switch(s) {
 case VMAR_LSS_OK:return "ok"; case VMAR_LSS_ARGUMENT:return "argument";
 case VMAR_LSS_UTF8:return "utf8"; case VMAR_LSS_RANGE:return "range";
 case VMAR_LSS_MEMORY:return "memory"; case VMAR_LSS_DUPLICATE:return "duplicate";
 case VMAR_LSS_NOT_FOUND:return "not_found"; default:return "unknown";
 }
}
/* Language is an opaque nonempty UTF-8 tag. Full BCP 47 validation is deferred. */
vmar_lss_status vmar_lss_document_create(const char *id,const char *language,
 const char *text,vmar_lss_document **out) {
 if(!out) return VMAR_LSS_ARGUMENT;
 *out=NULL;
 if(!id || !*id || !language || !*language || !text) return VMAR_LSS_ARGUMENT;
 if(!valid_string(id,1)||!valid_string(language,1)||!valid_string(text,0)) return VMAR_LSS_UTF8;
 vmar_lss_document *d=calloc(1,sizeof(*d));
 if(!d) return VMAR_LSS_MEMORY;
 d->id=copy_string(id);d->language=copy_string(language);d->text=copy_string(text);
 if(!d->id||!d->language||!d->text){vmar_lss_document_free(d);return VMAR_LSS_MEMORY;}
 d->bytes=strlen(text);*out=d;return VMAR_LSS_OK;
}
static void token_clear(vmar_lss_token *t) {
 free((void*)t->id);free((void*)t->lemma);free((void*)t->category);
 free((void*)t->features);free((void*)t->method);free((void*)t->producer);
}
static void relation_clear(vmar_lss_relation *r) {
 free((void*)r->id);free((void*)r->source_id);free((void*)r->operator_id);
 free((void*)r->target_id);free((void*)r->type);free((void*)r->polarity);
 free((void*)r->modality);free((void*)r->producer);
}
static void dependency_clear(vmar_lss_dependency *x) {
 free((void*)x->id);free((void*)x->head_id);free((void*)x->dependent_id);
 free((void*)x->type);free((void*)x->producer);
}
void vmar_lss_document_free(vmar_lss_document *d) {
 if(!d)return;
 for(size_t i=0;i<d->nt;i++) token_clear(&d->tokens[i]);
 for(size_t i=0;i<d->nr;i++) relation_clear(&d->relations[i]);
 for(size_t i=0;i<d->nd;i++) dependency_clear(&d->dependencies[i]);
 free(d->dependencies);free(d->tokens);free(d->relations);free(d->id);free(d->language);free(d->text);free(d);
}
const char *vmar_lss_document_id(const vmar_lss_document *d){return d?d->id:NULL;}
const char *vmar_lss_document_language(const vmar_lss_document *d){return d?d->language:NULL;}
const char *vmar_lss_document_text(const vmar_lss_document *d){return d?d->text:NULL;}
size_t vmar_lss_document_bytes(const vmar_lss_document *d){return d?d->bytes:0;}
static int boundary(const vmar_lss_document *d,size_t p) {
 return p==d->bytes || (((unsigned char)d->text[p]&0xc0)!=0x80);
}
vmar_lss_status vmar_lss_span_validate(const vmar_lss_document *d,vmar_lss_span s) {
 if(!d)return VMAR_LSS_ARGUMENT;
 if(s.start>s.end||s.end>d->bytes||!boundary(d,s.start)||!boundary(d,s.end))return VMAR_LSS_RANGE;
 return VMAR_LSS_OK;
}
static int has_token(const vmar_lss_document *d,const char *id) {
 if(!id)return 0;
 for(size_t i=0;i<d->nt;i++)if(!strcmp(d->tokens[i].id,id))return 1;
 return 0;
}
vmar_lss_status vmar_lss_token_add(vmar_lss_document *d,const vmar_lss_token *t) {
 if(!d||!t||!valid_string(t->id,1)||!valid_string(t->lemma,0)||
 !valid_string(t->category,0)||!valid_string(t->features,0)||
 !valid_string(t->method,1)||!valid_string(t->producer,1))return VMAR_LSS_ARGUMENT;
 vmar_lss_status s=vmar_lss_span_validate(d,t->span);
 if(s!=VMAR_LSS_OK)return s;
 if(t->span.start==t->span.end)return VMAR_LSS_RANGE;
 if(has_token(d,t->id))return VMAR_LSS_DUPLICATE;
 if(d->nt>=SIZE_MAX/sizeof(*d->tokens)-1)return VMAR_LSS_MEMORY;
 vmar_lss_token x={0};x.span=t->span;
 x.id=copy_string(t->id);x.lemma=copy_string(t->lemma);x.category=copy_string(t->category);
 x.features=copy_string(t->features);x.method=copy_string(t->method);x.producer=copy_string(t->producer);
 if(!x.id||!x.lemma||!x.category||!x.features||!x.method||!x.producer){token_clear(&x);return VMAR_LSS_MEMORY;}
 void *p=realloc(d->tokens,(d->nt+1)*sizeof(*d->tokens));
 if(!p){token_clear(&x);return VMAR_LSS_MEMORY;}
 d->tokens=p;d->tokens[d->nt++]=x;return VMAR_LSS_OK;
}
vmar_lss_status vmar_lss_relation_add(vmar_lss_document *d,const vmar_lss_relation *r) {
 if(!d||!r||!valid_string(r->id,1)||!valid_string(r->source_id,1)||
 !valid_string(r->operator_id,1)||!valid_string(r->target_id,1)||
 !valid_string(r->type,1)||!valid_string(r->polarity,1)||!valid_string(r->modality,1)||
 !valid_string(r->producer,1))return VMAR_LSS_ARGUMENT;
 vmar_lss_status s=vmar_lss_span_validate(d,r->evidence);
 if(s!=VMAR_LSS_OK)return s;
 if(r->evidence.start==r->evidence.end)return VMAR_LSS_RANGE;
 if(!has_token(d,r->source_id)||!has_token(d,r->operator_id)||!has_token(d,r->target_id))return VMAR_LSS_NOT_FOUND;
 for(size_t i=0;i<d->nr;i++)if(!strcmp(d->relations[i].id,r->id))return VMAR_LSS_DUPLICATE;
 if(d->nr>=SIZE_MAX/sizeof(*d->relations)-1)return VMAR_LSS_MEMORY;
 vmar_lss_relation x={0};x.evidence=r->evidence;
 x.id=copy_string(r->id);x.source_id=copy_string(r->source_id);
 x.operator_id=copy_string(r->operator_id);x.target_id=copy_string(r->target_id);
 x.type=copy_string(r->type);x.polarity=copy_string(r->polarity);
 x.modality=copy_string(r->modality);x.producer=copy_string(r->producer);
 if(!x.id||!x.source_id||!x.operator_id||!x.target_id||!x.type||!x.polarity||!x.modality||!x.producer){relation_clear(&x);return VMAR_LSS_MEMORY;}
 void *p=realloc(d->relations,(d->nr+1)*sizeof(*d->relations));
 if(!p){relation_clear(&x);return VMAR_LSS_MEMORY;}
 d->relations=p;d->relations[d->nr++]=x;return VMAR_LSS_OK;
}
size_t vmar_lss_token_count(const vmar_lss_document *d){return d?d->nt:0;}
size_t vmar_lss_relation_count(const vmar_lss_document *d){return d?d->nr:0;}
vmar_lss_status vmar_lss_token_get(const vmar_lss_document *d,size_t i,vmar_lss_token *out){
 if(!d||!out)return VMAR_LSS_ARGUMENT;
 if(i>=d->nt)return VMAR_LSS_RANGE;
 *out=d->tokens[i];return VMAR_LSS_OK;
}
vmar_lss_status vmar_lss_relation_get(const vmar_lss_document *d,size_t i,vmar_lss_relation *out){
 if(!d||!out)return VMAR_LSS_ARGUMENT;
 if(i>=d->nr)return VMAR_LSS_RANGE;
 *out=d->relations[i];return VMAR_LSS_OK;
}

vmar_lss_status vmar_lss_dependency_add(vmar_lss_document *d,const vmar_lss_dependency *r) {
 if(!d||!r||!valid_string(r->id,1)||!valid_string(r->head_id,1)||
 !valid_string(r->dependent_id,1)||!valid_string(r->type,1)||!valid_string(r->producer,1))
 return VMAR_LSS_ARGUMENT;
 vmar_lss_status s=vmar_lss_span_validate(d,r->evidence);
 if(s!=VMAR_LSS_OK)return s;
 if(r->evidence.start==r->evidence.end)return VMAR_LSS_RANGE;
 if(!has_token(d,r->head_id)||!has_token(d,r->dependent_id))return VMAR_LSS_NOT_FOUND;
 if(!strcmp(r->head_id,r->dependent_id))return VMAR_LSS_ARGUMENT;
 for(size_t i=0;i<d->nd;i++)if(!strcmp(d->dependencies[i].id,r->id))return VMAR_LSS_DUPLICATE;
 if(d->nd>=SIZE_MAX/sizeof(*d->dependencies)-1)return VMAR_LSS_MEMORY;
 vmar_lss_dependency x={0};x.evidence=r->evidence;
 x.id=copy_string(r->id);x.head_id=copy_string(r->head_id);x.dependent_id=copy_string(r->dependent_id);
 x.type=copy_string(r->type);x.producer=copy_string(r->producer);
 if(!x.id||!x.head_id||!x.dependent_id||!x.type||!x.producer){dependency_clear(&x);return VMAR_LSS_MEMORY;}
 void *p=realloc(d->dependencies,(d->nd+1)*sizeof(*d->dependencies));
 if(!p){dependency_clear(&x);return VMAR_LSS_MEMORY;}
 d->dependencies=p;d->dependencies[d->nd++]=x;return VMAR_LSS_OK;
}
size_t vmar_lss_dependency_count(const vmar_lss_document *d){return d?d->nd:0;}
vmar_lss_status vmar_lss_dependency_get(const vmar_lss_document *d,size_t i,vmar_lss_dependency *out){
 if(!d||!out)return VMAR_LSS_ARGUMENT;
 if(i>=d->nd)return VMAR_LSS_RANGE;
 *out=d->dependencies[i];return VMAR_LSS_OK;
}
