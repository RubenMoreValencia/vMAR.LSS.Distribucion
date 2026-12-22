# Run from the distribution project root in RStudio or Rscript.
run <- readLines("build-h12/latest.txt", warn = FALSE, encoding = "UTF-8")
stopifnot(length(run) == 1L, file.exists(file.path(run, "C_PASS.txt")))
ext <- if (Sys.info()[["sysname"]] == "Darwin") ".dylib" else .Platform$dynlib.ext
lib <- file.path(run, "consumer", paste0("liblss_r_bridge", ext))
resources <- file.path(run, "sdk", "share", "vmar_lss", "resources", "es")
stopifnot(file.exists(lib), dir.exists(resources))
dll <- dyn.load(lib)
tryCatch({
  res <- .C("lss_h12_r_probe", path = as.character(resources),
            tokens = integer(1), status = integer(1), PACKAGE = dll[["name"]])
  stopifnot(res$status == 0L, res$tokens > 0L)
  writeLines(c("R_SDK_INTEROP_PASS", paste("tokens", res$tokens),
               paste("R", getRversion()), R.version$platform,
               format(Sys.time(), tz = "UTC", usetz = TRUE)),
             file.path(run, "R_PASS.txt"), useBytes = TRUE)
  cat("LSS-H12 R–SDK interoperabilidad PASS | tokens:", res$tokens, "\n")
}, finally = dyn.unload(lib))
