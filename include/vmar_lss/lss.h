#ifndef VMAR_LSS_H
#define VMAR_LSS_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_LSS_VERSION "0.2.1-h22-candidate"
#define VMAR_LSS_ABI 1
typedef enum {
 VMAR_LSS_OK=0, VMAR_LSS_ARGUMENT=1, VMAR_LSS_UTF8=2,
 VMAR_LSS_RANGE=3, VMAR_LSS_MEMORY=4, VMAR_LSS_DUPLICATE=5,
 VMAR_LSS_NOT_FOUND=6
} vmar_lss_status;
typedef struct vmar_lss_document vmar_lss_document;
/* Byte offsets into the original UTF-8 source, [start,end). */
typedef struct { size_t start, end; } vmar_lss_span;
typedef struct {
 const char *id, *lemma, *category, *features, *method, *producer;
 vmar_lss_span span;
} vmar_lss_token;
typedef struct {
 const char *id, *source_id, *operator_id, *target_id, *type;
 const char *polarity, *modality, *producer;
 vmar_lss_span evidence;
} vmar_lss_relation;
typedef struct {
 const char *id, *head_id, *dependent_id, *type, *producer;
 vmar_lss_span evidence;
} vmar_lss_dependency;
/* Strings passed to create/add are copied. Release with document_free.
   Borrowed views remain valid until the next successful addition or free. */
const char *vmar_lss_version(void);
unsigned vmar_lss_abi(void);
const char *vmar_lss_status_string(vmar_lss_status status);
vmar_lss_status vmar_lss_utf8_validate(const char *text, size_t length);
vmar_lss_status vmar_lss_document_create(const char *id, const char *language,
 const char *text, vmar_lss_document **out);
void vmar_lss_document_free(vmar_lss_document *doc);
const char *vmar_lss_document_id(const vmar_lss_document *doc);
const char *vmar_lss_document_language(const vmar_lss_document *doc);
const char *vmar_lss_document_text(const vmar_lss_document *doc);
size_t vmar_lss_document_bytes(const vmar_lss_document *doc);
vmar_lss_status vmar_lss_span_validate(const vmar_lss_document *doc, vmar_lss_span span);
vmar_lss_status vmar_lss_token_add(vmar_lss_document *doc, const vmar_lss_token *token);
vmar_lss_status vmar_lss_relation_add(vmar_lss_document *doc, const vmar_lss_relation *relation);
vmar_lss_status vmar_lss_dependency_add(vmar_lss_document *doc, const vmar_lss_dependency *dependency);
size_t vmar_lss_dependency_count(const vmar_lss_document *doc);
vmar_lss_status vmar_lss_dependency_get(const vmar_lss_document *doc, size_t index, vmar_lss_dependency *out);
size_t vmar_lss_token_count(const vmar_lss_document *doc);
size_t vmar_lss_relation_count(const vmar_lss_document *doc);
vmar_lss_status vmar_lss_token_get(const vmar_lss_document *doc, size_t index, vmar_lss_token *out);
vmar_lss_status vmar_lss_relation_get(const vmar_lss_document *doc, size_t index, vmar_lss_relation *out);
#ifdef __cplusplus
}
#endif
#endif
