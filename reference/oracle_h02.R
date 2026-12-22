# Independent base-R oracle for the restricted language tag grammar.
tag_oracle <- function(x) {
  vapply(x, function(s) {
    if (is.na(s)) return(NA)
    grepl("^[A-Za-z]{2,8}(-[A-Za-z0-9]{1,8})*\\z", s, perl = TRUE, useBytes = TRUE)
  }, logical(1), USE.NAMES = FALSE)
}
validar_oraculo_h02 <- function(native) {
  tags <- c("es", "en", "es-PE", "en-Latn-US", "und", "fr", "pt-BR",
            "", "e", "es_PE", "es--PE", "en-", "es-123456789", "es\n",
            "123", "es-é", NA_character_)
  stopifnot(identical(native(tags), tag_oracle(tags)))
  cat("LSS-H02 R–C language tag oracle PASS:", length(tags), "tags\n")
}
