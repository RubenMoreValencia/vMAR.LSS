#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include "vmar_lss/infra.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
/* .Call interface for H01 contract checks. UTF-8 is copied by the C core. */
static const char *scalar_utf8(SEXP x) {
 if(TYPEOF(x)!=STRSXP || XLENGTH(x)!=1 || STRING_ELT(x,0)==NA_STRING)
  Rf_error("Expected one non-missing string");
 return Rf_translateCharUTF8(STRING_ELT(x,0));
}
SEXP lss_check_spans(SEXP id,SEXP language,SEXP text,SEXP starts,SEXP ends) {
 /* Copy strings before further translations, which may reuse R storage. */
 const char *a=scalar_utf8(id);
 char *aid=R_alloc(strlen(a)+1,1);strcpy(aid,a);
 const char *b=scalar_utf8(language);
 char *blang=R_alloc(strlen(b)+1,1);strcpy(blang,b);
 const char *t=scalar_utf8(text);
 if(TYPEOF(starts)!=REALSXP || TYPEOF(ends)!=REALSXP || XLENGTH(starts)!=XLENGTH(ends))
  Rf_error("Expected equal-length numeric offset vectors");
 R_xlen_t n=XLENGTH(starts);
 for(R_xlen_t i=0;i<n;i++) {
  double l=REAL(starts)[i],r=REAL(ends)[i];
  if(!R_FINITE(l)||!R_FINITE(r)||l<0||r<0||l>9007199254740991.0||
    r>9007199254740991.0||floor(l)!=l||floor(r)!=r)
   Rf_error("Offsets must be nonnegative exact integers");
 }
 SEXP ok=PROTECT(Rf_allocVector(LGLSXP,n));
 vmar_lss_document *d=NULL;
 vmar_lss_status s=vmar_lss_document_create(aid,blang,t,&d);
 if(s!=VMAR_LSS_OK){UNPROTECT(1);Rf_error("LSS: %s",vmar_lss_status_string(s));}
 size_t bytes=vmar_lss_document_bytes(d);
 for(R_xlen_t i=0;i<n;i++) {
  double l=REAL(starts)[i],r=REAL(ends)[i];
  LOGICAL(ok)[i]=l<=(double)bytes && r<=(double)bytes &&
   vmar_lss_span_validate(d,(vmar_lss_span){(size_t)l,(size_t)r})==VMAR_LSS_OK;
 }
 vmar_lss_document_free(d);UNPROTECT(1);return ok;
}
SEXP lss_tag_valid(SEXP tags) {
 if(TYPEOF(tags)!=STRSXP) Rf_error("Expected character vector");
 R_xlen_t n=XLENGTH(tags);
 SEXP out=PROTECT(Rf_allocVector(LGLSXP,n));
 for(R_xlen_t i=0;i<n;i++) {
  if(STRING_ELT(tags,i)==NA_STRING) { LOGICAL(out)[i]=NA_LOGICAL; continue; }
  const char *s=Rf_translateCharUTF8(STRING_ELT(tags,i));
  LOGICAL(out)[i]=vmar_lss_language_tag_validate(s)==VMAR_LSS_OK;
 }
 UNPROTECT(1);return out;
}
static const R_CallMethodDef calls[]={
 {"lss_tag_valid",(DL_FUNC)&lss_tag_valid,1},
 {"lss_check_spans",(DL_FUNC)&lss_check_spans,5},{NULL,NULL,0}
};
void R_init_vmar_lss_r(DllInfo *dll) {
 R_registerRoutines(dll,NULL,calls,NULL,NULL);
 R_useDynamicSymbols(dll,FALSE);
}
