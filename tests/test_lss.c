#include "vmar_lss/lss.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 CHECK(vmar_lss_abi()==1);
 CHECK(vmar_lss_utf8_validate("\xc0\xaf",2)==VMAR_LSS_UTF8);
 CHECK(vmar_lss_utf8_validate("\xed\xa0\x80",3)==VMAR_LSS_UTF8);
 CHECK(vmar_lss_utf8_validate("\xf4\x90\x80\x80",4)==VMAR_LSS_UTF8);
 CHECK(vmar_lss_utf8_validate("\xe2\x82",2)==VMAR_LSS_UTF8);
 CHECK(vmar_lss_utf8_validate(NULL,1)==VMAR_LSS_ARGUMENT);
 CHECK(vmar_lss_utf8_validate("\xf0\x9f\x98\x80",4)==VMAR_LSS_OK);
 vmar_lss_document *d=NULL;
 CHECK(vmar_lss_document_create("d1","es","Niño ve sol",&d)==VMAR_LSS_OK);
 CHECK(vmar_lss_document_bytes(d)==12);
 CHECK(vmar_lss_span_validate(d,(vmar_lss_span){2,3})==VMAR_LSS_RANGE);
 CHECK(vmar_lss_span_validate(d,(vmar_lss_span){2,4})==VMAR_LSS_OK);
 CHECK(vmar_lss_span_validate(d,(vmar_lss_span){9,99})==VMAR_LSS_RANGE);
 vmar_lss_token a={"t1","niño","noun","","direct","test",{0,5}};
 vmar_lss_token b={"t2","ver","verb","","direct","test",{6,8}};
 vmar_lss_token c={"t3","sol","noun","","direct","test",{9,12}};
 CHECK(vmar_lss_token_add(d,&a)==VMAR_LSS_OK);
 CHECK(vmar_lss_token_add(d,&a)==VMAR_LSS_DUPLICATE);
 CHECK(vmar_lss_token_add(d,&b)==VMAR_LSS_OK);
 CHECK(vmar_lss_token_add(d,&c)==VMAR_LSS_OK);
 vmar_lss_relation r={"r1","t1","t2","t3","perception","positive","asserted","test",{0,12}};
 CHECK(vmar_lss_relation_add(d,&r)==VMAR_LSS_OK);
 CHECK(vmar_lss_relation_add(d,&r)==VMAR_LSS_DUPLICATE);
 r.id="r2";r.target_id="missing";
 CHECK(vmar_lss_relation_add(d,&r)==VMAR_LSS_NOT_FOUND);
 vmar_lss_dependency dep={"s1","t2","t1","subject","test",{0,8}};
 CHECK(vmar_lss_dependency_add(d,&dep)==VMAR_LSS_OK);
 CHECK(vmar_lss_dependency_add(d,&dep)==VMAR_LSS_DUPLICATE);
 CHECK(vmar_lss_token_count(d)==3 && vmar_lss_relation_count(d)==1 && vmar_lss_dependency_count(d)==1);
 vmar_lss_token view;
 CHECK(vmar_lss_token_get(d,0,&view)==VMAR_LSS_OK && strcmp(view.lemma,"niño")==0);
 CHECK(vmar_lss_token_get(d,3,&view)==VMAR_LSS_RANGE);
 vmar_lss_document_free(d);
 CHECK(vmar_lss_document_create("d2","en","The child sees the sun",&d)==VMAR_LSS_OK);
 CHECK(strcmp(vmar_lss_document_language(d),"en")==0);
 vmar_lss_document_free(d);
 CHECK(vmar_lss_document_create("d3","es","",&d)==VMAR_LSS_OK);
 CHECK(vmar_lss_document_bytes(d)==0);vmar_lss_document_free(d);
 puts("LSS-H01 contracts PASS");return 0;
}
