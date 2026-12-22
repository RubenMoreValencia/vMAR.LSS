#include "vmar_lss/infra.h"
#include <stdio.h>
int main(int argc,char **argv){
 if(argc!=3){fprintf(stderr,"usage: core LANGUAGE TEXT\n");return 2;}
 vmar_lss_document *d=NULL;char *json=NULL;
 if(vmar_lss_document_create("python",argv[1],argv[2],&d)!=VMAR_LSS_OK)return 3;
 int rc=vmar_lss_document_json(d,&json);
 if(!rc)puts(json);
 vmar_lss_string_free(json);vmar_lss_document_free(d);return rc?4:0;
}
