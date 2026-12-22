# Run from the project root in RStudio.
root <- normalizePath(".", mustWork = TRUE)
tmp <- tempfile("vmar_lss_h02_")
dir.create(tmp)
stopifnot(all(file.copy(file.path(root, c("src/lss.c", "src/infra.c",
  "src/exchange.c", "bindings/R/bridge.c")), tmp)))
oldwd <- setwd(tmp)
oldflags <- Sys.getenv("PKG_CPPFLAGS", unset = NA_character_)
tryCatch({
  Sys.setenv(PKG_CPPFLAGS = paste0('-I"', file.path(root, "include"), '"'))
  result <- system2(file.path(R.home("bin"), "R"), c("CMD", "SHLIB", "-o",
    paste0("vmar_lss_r", .Platform$dynlib.ext), "lss.c", "infra.c", "exchange.c", "bridge.c"))
  if (result != 0L) stop("R CMD SHLIB failed")
}, finally = {
  if (is.na(oldflags)) Sys.unsetenv("PKG_CPPFLAGS") else Sys.setenv(PKG_CPPFLAGS = oldflags)
  setwd(oldwd)
})
dll <- file.path(tmp, paste0("vmar_lss_r", .Platform$dynlib.ext))
dyn.load(dll)
source(file.path(root, "bindings/R/lss.R"), encoding = "UTF-8")
source(file.path(root, "reference/oracle_h01.R"), encoding = "UTF-8")
source(file.path(root, "reference/oracle_h02.R"), encoding = "UTF-8")
native_tag <- function(tags) .Call("lss_tag_valid", tags, PACKAGE = "vmar_lss_r")
validar_oraculo_h01(lss_check_spans)
validar_oraculo_h02(native_tag)
dyn.unload(dll)
unlink(tmp, recursive = TRUE)
