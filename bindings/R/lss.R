# Load the shared library with dyn.load() before calling this function.
lss_check_spans <- function(texto, inicio, fin, id = "doc", idioma = "es") {
  .Call("lss_check_spans", as.character(id), as.character(idioma),
        enc2utf8(as.character(texto)), as.double(inicio), as.double(fin),
        PACKAGE = "vmar_lss_r")
}
