#include "vmar_lss/context.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 char *a=NULL,*b=NULL;
 CHECK(!lss_ctx_key("NI\x4e\xCC\x83O ÁRBOL",&a));
 CHECK(!lss_ctx_key("niño árbol",&b));CHECK(!strcmp(a,b));free(a);free(b);
 CHECK(!lss_ctx_key("año",&a));CHECK(!lss_ctx_key("ano",&b));CHECK(strcmp(a,b));free(a);free(b);
 CHECK(lss_ctx_key("\xc0\xaf",&a)==1&&a==NULL);
 lss_ctx_expansion ex;
 CHECK(!lss_ctx_expand("es","DÍMELO",&ex)&&ex.count==3&&!strcmp(ex.parts[0],"di"));
 CHECK(!lss_ctx_expand("en","doesn’t",&ex)&&ex.count==2&&!strcmp(ex.parts[1],"not"));
 CHECK(!lss_ctx_expand("es","doesn’t",&ex)&&ex.count==0);
 CHECK(!lss_ctx_expand("es","desconocido",&ex)&&ex.count==0);
 lss_ctx_candidate c[3]={
  {"a","banco","diccionario","r1",0,{{"sustantivo","masculino","singular"}}},
  {"b","bancar","diccionario","r2",0,{{"verbo",NULL,"singular"}}},
  {"c","banco","lema","r3",1,{{"sustantivo","masculino","plural"}}}
 };
 lss_ctx_features ctx={{0}};lss_ctx_decision d[3];lss_ctx_outcome o;size_t sel;
 CHECK(!lss_ctx_resolve(c,3,&ctx,d,&o,&sel)&&o==LSS_CTX_AMBIGUOUS&&sel==SIZE_MAX);
 ctx.value[LSS_CTX_CATEGORY]="verbo";
 CHECK(!lss_ctx_resolve(c,3,&ctx,d,&o,&sel)&&o==LSS_CTX_RESOLVED&&sel==1&&d[0].conflict_feature==0);
 ctx.value[LSS_CTX_CATEGORY]="adjetivo";
 CHECK(!lss_ctx_resolve(c,3,&ctx,d,&o,&sel)&&o==LSS_CTX_INSUFFICIENT&&sel==SIZE_MAX);
 memset(&ctx,0,sizeof(ctx));ctx.value[LSS_CTX_TENSE]="pasado";
 CHECK(!lss_ctx_resolve(c,3,&ctx,d,&o,&sel)&&o==LSS_CTX_INSUFFICIENT);
 CHECK(!lss_ctx_resolve(NULL,0,&ctx,NULL,&o,&sel)&&o==LSS_CTX_NO_CANDIDATES);
 CHECK(lss_ctx_resolve(c,3,NULL,d,&o,&sel)==1);
 puts("context contracts PASS");return 0;
}
