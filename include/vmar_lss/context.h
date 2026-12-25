#ifndef VMAR_LSS_CONTEXT_H
#define VMAR_LSS_CONTEXT_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_LSS_CONTEXT_CONTRACT "lss.context.v1"
/* Values are canonical resource labels. NULL or "" means unavailable. */
enum { LSS_CTX_CATEGORY, LSS_CTX_GENDER, LSS_CTX_NUMBER, LSS_CTX_PERSON,
       LSS_CTX_TENSE, LSS_CTX_MOOD, LSS_CTX_FEATURES };
typedef struct { const char *value[LSS_CTX_FEATURES]; } lss_ctx_features;
typedef struct {
 const char *id, *lemma, *method, *evidence;
 unsigned priority; /* lower values have precedence */
 lss_ctx_features features;
} lss_ctx_candidate;
typedef enum { LSS_CTX_REJECT_CONFLICT, LSS_CTX_ELIGIBLE,
 LSS_CTX_SELECTED, LSS_CTX_TIED } lss_ctx_state;
typedef struct {
 lss_ctx_state state;
 unsigned matched, missing;
 int conflict_feature; /* -1 if no conflict, otherwise first conflicting feature */
} lss_ctx_decision;
typedef enum { LSS_CTX_RESOLVED, LSS_CTX_AMBIGUOUS, LSS_CTX_INSUFFICIENT,
 LSS_CTX_NO_CANDIDATES } lss_ctx_outcome;
/* Caller owns all arrays. No strings are retained. decisions has n elements.
   Known conflicts reject a candidate. Rank by priority then matched features.
   A tied best rank remains ambiguous. A unique candidate with any
   requested feature missing is insufficient. With no requested features,
   a unique best priority can resolve by lexical evidence alone. */
int lss_ctx_resolve(const lss_ctx_candidate *candidates, size_t n,
 const lss_ctx_features *context, lss_ctx_decision *decisions,
 lss_ctx_outcome *outcome, size_t *selected);
/* UTF-8 key for Latin Spanish/English. Case-folds ASCII and Latin-1 uppercase
   and composes supported Spanish combining sequences. Does not remove accents
   or change source offsets. Returns 0 on success, 1 argument/UTF-8, 2 memory.
   Release *out with vmar_lss_string_free. */
int lss_ctx_key(const char *text, char **out);
/* Curated pilot only. Components are borrowed static strings and all refer
   to the original token span. No productive clitic segmentation is inferred. */
typedef struct { const char *language, *rule; size_t count; const char *parts[3]; } lss_ctx_expansion;
int lss_ctx_expand(const char *language,const char *token,lss_ctx_expansion *out);
#ifdef __cplusplus
}
#endif
#endif
