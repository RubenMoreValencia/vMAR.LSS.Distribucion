h21_validar <- function() {
 base <- Sys.getenv("LSS_ROOT", "/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto")
 run <- normalizePath(readLines(file.path(base, ".h21-validation", "latest.txt"),
                                 warn=FALSE)[1], mustWork=TRUE)
 stopifnot(file.exists(file.path(run,"H21_C_PASS.txt")),
           file.exists(file.path(run,"H21_PYTHON_PASS.txt")))
 state <- file.path(run,"H21_ULTIMO_ESTADO.txt")
 writeLines("IN_PROGRESS",state)
 ok <- FALSE
 old <- Sys.getenv("LSS_H20_RUN",unset=NA_character_)
 on.exit({
  if(!ok)writeLines("FAIL",state)
  if(is.na(old))Sys.unsetenv("LSS_H20_RUN") else Sys.setenv(LSS_H20_RUN=old)
 },add=TRUE)
 Sys.setenv(LSS_H20_RUN=run)
 source(file.path(run,"vMAR.LSS.Validacion","scripts","validar_H20_completo.R"),
        encoding="UTF-8",local=new.env(parent=globalenv()))
 ext <- if(Sys.info()[["sysname"]]=="Darwin") ".dylib" else .Platform$dynlib.ext
 lib <- file.path(run,"consumer-h21",paste0("liblss_h21_r_bridge",ext))
 dll <- dyn.load(lib)
 on.exit(dyn.unload(lib),add=TRUE)
 res <- .C("lss_h21_probe",path=as.character(file.path(run,"sdk","share","vmar_lss","resources","es")),
            status=integer(1),es=integer(1),en=integer(1),PACKAGE=dll[["name"]])
 stopifnot(res$status==0L,res$es>0L,res$en>0L)
 writeLines(c("H21_R_SDK_PASS",paste("ES",res$es,"EN",res$en),
              paste("R",getRversion()),R.version$platform,
              format(Sys.time(),tz="UTC",usetz=TRUE)),file.path(run,"H21_R_PASS.txt"))
 python <- Sys.which("python3")
 if(!nzchar(python))stop("Falta python3 para sellar el expediente")
 code <- system2(python, c(shQuote(file.path(run,"sellar_h21.py")), "seal",
                           shQuote(base), shQuote(run)))
 stopifnot(code==0L)
 writeLines("PASS",state)
 ok <- TRUE
 cat("H21 C + SDK + Python + R + regresiones H20 PASS\n")
}
h21_validar()
