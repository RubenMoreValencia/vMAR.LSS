# Independent base-R oracle for UTF-8 byte boundaries, including empty spans.
span_oracle <- function(texto, inicio, fin) {
  bytes <- as.integer(charToRaw(enc2utf8(texto)))
  n <- length(bytes)
  boundary <- c(if (n) !(bytes >= 128L & bytes <= 191L) else logical(), TRUE)
  valid <- function(x) is.finite(x) && x >= 0 && x <= n && x == floor(x) && boundary[x + 1]
  vapply(seq_along(inicio), function(i) {
    valid(inicio[i]) && valid(fin[i]) && inicio[i] <= fin[i]
  }, logical(1))
}
validar_oraculo_h01 <- function(native) {
  textos <- c("", "Niño ve sol", "The child sees the sun", "¿Qué acción? ¡Sí!", "A😀éZ",
              paste0("e", "\u0301"))
  total <- 0L
  for (txt in textos) {
    n <- nchar(enc2utf8(txt), type = "bytes")
    pares <- expand.grid(inicio = 0:(n + 1L), fin = 0:(n + 1L))
    expected <- span_oracle(txt, pares$inicio, pares$fin)
    actual <- native(txt, pares$inicio, pares$fin)
    stopifnot(identical(actual, expected))
    total <- total + length(expected)
  }
  cat("LSS-H01 R–C span oracle PASS:", total, "intervals\n")
  invisible(total)
}
