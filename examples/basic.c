#include "vmar_lss/lss.h"
#include <stdio.h>
int main(void){
 vmar_lss_document *d=NULL;
 vmar_lss_status s=vmar_lss_document_create("demo-es","es","La evidencia confirma la mejora.",&d);
 if(s!=VMAR_LSS_OK){fprintf(stderr,"%s\n",vmar_lss_status_string(s));return 1;}
 printf("vMAR.LSS %s ABI %u | %s | %zu bytes\n",vmar_lss_version(),vmar_lss_abi(),
 vmar_lss_document_language(d),vmar_lss_document_bytes(d));
 vmar_lss_document_free(d);return 0;
}
