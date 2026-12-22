#include <vmar_lss/infra.h>
#include <stdio.h>
int main(void){
 printf("vMAR.LSS %s ABI %u\n",vmar_lss_version(),vmar_lss_abi());
 return vmar_lss_language_tag_validate("en")!=VMAR_LSS_OK;
}
