#include "vmar_lss/infra.h"
#include <stdio.h>
int main(void){
 vmar_lss_document *d=NULL;char *json=NULL;
 if(vmar_lss_document_create("es-1","es","Niño ve sol",&d)!=VMAR_LSS_OK)return 1;
 vmar_lss_token t[]={
 {"t1","niño","noun","","direct","example",{0,5}},
 {"t2","ver","verb","","direct","example",{6,8}},
 {"t3","sol","noun","","direct","example",{9,12}}};
 for(size_t i=0;i<3;i++)if(vmar_lss_token_add(d,&t[i])!=VMAR_LSS_OK){vmar_lss_document_free(d);return 1;}
 vmar_lss_dependency dep={"s1","t2","t1","subject","example",{0,8}};
 vmar_lss_relation rel={"r1","t1","t2","t3","perception","positive","asserted","example",{0,12}};
 if(vmar_lss_dependency_add(d,&dep)!=VMAR_LSS_OK||vmar_lss_relation_add(d,&rel)!=VMAR_LSS_OK||
    vmar_lss_document_json(d,&json)!=VMAR_LSS_OK){vmar_lss_document_free(d);return 1;}
 puts(json);vmar_lss_string_free(json);vmar_lss_document_free(d);return 0;
}
