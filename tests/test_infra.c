#include "vmar_lss/infra.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 CHECK(vmar_lss_language_tag_validate("es-PE")==VMAR_LSS_OK);
 CHECK(vmar_lss_language_tag_validate("en-Latn-US")==VMAR_LSS_OK);
 CHECK(vmar_lss_language_tag_validate("und")==VMAR_LSS_OK);
 CHECK(vmar_lss_language_tag_validate("es--PE")==VMAR_LSS_ARGUMENT);
 CHECK(vmar_lss_language_tag_validate("e")==VMAR_LSS_ARGUMENT);
 CHECK(vmar_lss_language_tag_validate("es_PE")==VMAR_LSS_ARGUMENT);
 CHECK(vmar_lss_language_tag_validate("en-")==VMAR_LSS_ARGUMENT);
 CHECK(vmar_lss_language_tag_validate("es-123456789")==VMAR_LSS_ARGUMENT);
 vmar_lss_catalog *c=NULL;
 CHECK(vmar_lss_catalog_create(&c)==VMAR_LSS_OK);
 vmar_lss_language_profile es={"es-v1","es-PE","1","n1","t1","m1","s1","sem1","es-data"};
 vmar_lss_language_profile en={"en-v1","en","1","n2","t2","m2","s2","sem2","en-data"}, view;
 CHECK(vmar_lss_catalog_add(c,&es)==VMAR_LSS_OK);
 es.id="other";es.language="ES-pe";
 CHECK(vmar_lss_catalog_add(c,&es)==VMAR_LSS_DUPLICATE);
 CHECK(vmar_lss_catalog_add(c,&en)==VMAR_LSS_OK);
 CHECK(vmar_lss_catalog_find(c,"ES-pe","1",&view)==VMAR_LSS_OK && !strcmp(view.id,"es-v1"));
 CHECK(vmar_lss_catalog_find(c,"es","1",&view)==VMAR_LSS_NOT_FOUND);
 CHECK(vmar_lss_catalog_count(c)==2);
 CHECK(vmar_lss_catalog_get(c,2,&view)==VMAR_LSS_RANGE);
 vmar_lss_catalog_free(c);
 vmar_lss_features *f=NULL;const char *v=NULL;
 CHECK(vmar_lss_features_create(&f)==VMAR_LSS_OK);
 CHECK(vmar_lss_features_add(f,"Number","Sing")==VMAR_LSS_OK);
 CHECK(vmar_lss_features_add(f,"Number","Plur")==VMAR_LSS_DUPLICATE);
 CHECK(vmar_lss_features_get(f,"Number",&v)==VMAR_LSS_OK&&!strcmp(v,"Sing"));
 CHECK(vmar_lss_features_get(f,"Gender",&v)==VMAR_LSS_NOT_FOUND && v==NULL);
 CHECK(vmar_lss_features_count(f)==1);vmar_lss_features_free(f);
 vmar_lss_document *d=NULL;char *json=NULL;
 CHECK(vmar_lss_document_create("d","es","a\"\\\nñ",&d)==VMAR_LSS_OK);
 CHECK(vmar_lss_document_json(d,&json)==VMAR_LSS_OK);
 CHECK(strstr(json,"a\\\"\\\\\\u000añ")!=NULL);
 CHECK(strstr(json,"\"schema_version\":\"lss.document.v1\"")!=NULL);
 vmar_lss_string_free(json);vmar_lss_document_free(d);
 puts("LSS-H02 infrastructure PASS");return 0;
}
