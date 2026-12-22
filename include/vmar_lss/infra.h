#ifndef VMAR_LSS_INFRA_H
#define VMAR_LSS_INFRA_H
#include "vmar_lss/lss.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_LSS_SCHEMA_VERSION "lss.document.v1"
#define VMAR_LSS_PROFILE_SCHEMA_VERSION "lss.profile.v1"
typedef struct vmar_lss_catalog vmar_lss_catalog;
typedef struct {
 const char *id, *language, *revision, *normalization, *tokenization;
 const char *morphology, *syntax, *semantics, *resource_id;
} vmar_lss_language_profile;
/* Restricted tag syntax: 2-8 ASCII letters, then optional 1-8 alphanumeric
   subtags separated by '-'. This is not full BCP 47 validation. */
vmar_lss_status vmar_lss_language_tag_validate(const char *tag);
vmar_lss_status vmar_lss_catalog_create(vmar_lss_catalog **out);
void vmar_lss_catalog_free(vmar_lss_catalog *catalog);
/* Copies all fields. IDs and (case-insensitive language, revision) are unique. */
vmar_lss_status vmar_lss_catalog_add(vmar_lss_catalog *catalog, const vmar_lss_language_profile *profile);
size_t vmar_lss_catalog_count(const vmar_lss_catalog *catalog);
/* Returned strings are borrowed until the next successful add or free. */
vmar_lss_status vmar_lss_catalog_get(const vmar_lss_catalog *catalog, size_t index, vmar_lss_language_profile *out);
vmar_lss_status vmar_lss_catalog_find(const vmar_lss_catalog *catalog, const char *language,
 const char *revision, vmar_lss_language_profile *out);
typedef struct vmar_lss_features vmar_lss_features;
vmar_lss_status vmar_lss_features_create(vmar_lss_features **out);
void vmar_lss_features_free(vmar_lss_features *features);
/* Unique UTF-8 keys; no implicit replacement. Values are nonempty UTF-8. */
vmar_lss_status vmar_lss_features_add(vmar_lss_features *features, const char *key, const char *value);
size_t vmar_lss_features_count(const vmar_lss_features *features);
vmar_lss_status vmar_lss_features_get(const vmar_lss_features *features, const char *key, const char **out);
/* Deterministic UTF-8 JSON in insertion order. Caller releases with string_free. */
vmar_lss_status vmar_lss_document_json(const vmar_lss_document *doc, char **out);
void vmar_lss_string_free(char *text);
#ifdef __cplusplus
}
#endif
#endif
