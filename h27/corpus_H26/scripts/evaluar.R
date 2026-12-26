args <- commandArgs(trailingOnly=TRUE)
stopifnot(length(args)==3L)
datos <- args[1]; salida <- args[2]; indice <- args[3]
tsv <- function(p) read.delim(p,quote="",stringsAsFactors=FALSE,
                              check.names=FALSE,na.strings=NULL,encoding="UTF-8")
casos <- tsv(file.path(datos,"casos.tsv"))
gold_doc <- tsv(file.path(datos,"relevancia.tsv"))
gold_firma <- tsv(file.path(datos,"firmas.tsv"))
idx <- tsv(indice)
stopifnot(!anyDuplicated(casos$caso),!anyDuplicated(idx$caso),
          setequal(casos$caso,idx$caso))
idx <- idx[match(casos$caso,idx$caso),]
ratio <- function(a,b) if(b) a/b else NA_real_
score <- function(pred,ref) {
  pred <- unique(pred); ref <- unique(ref)
  tp <- length(intersect(pred,ref)); fp <- length(setdiff(pred,ref)); fn <- length(setdiff(ref,pred))
  c(TP=tp,FP=fp,FN=fn,precision=ratio(tp,tp+fp),exhaustividad=ratio(tp,tp+fn),
    F1=ratio(2*tp,2*tp+fp+fn))
}
fields <- c("documento","sujeto","relacion","objeto","polaridad","modalidad")
key <- function(x) if(nrow(x)) unique(do.call(paste,c(x[fields],sep="|"))) else character()
res <- list(); firma <- list()
for(i in seq_len(nrow(casos))) {
  a <- casos[i,]; b <- idx[i,]
  if(b$estado=="ERROR") {
    vacio <- score(character(),character()); vacio[] <- NA_real_
    res[[i]] <- data.frame(caso=a$caso,idioma=a$idioma,estado="ERROR",esperado=a$estado_esperado,
      coincide=FALSE,CPU=as.numeric(b$cpu_seg),as.list(vacio),check.names=FALSE)
    next
  }
  x <- read.csv(file.path(salida,paste0(a$caso,".csv")),stringsAsFactors=FALSE,
                check.names=FALSE,na.strings=NULL,encoding="UTF-8")
  ref <- gold_doc$documento[gold_doc$caso==a$caso]
  m <- score(x$documento,ref)
  res[[i]] <- data.frame(caso=a$caso,idioma=a$idioma,estado=b$estado,esperado=a$estado_esperado,
    coincide=b$estado==a$estado_esperado,CPU=as.numeric(b$cpu_seg),as.list(m),check.names=FALSE)
  if(a$nivel=="full") {
    y <- gold_firma[gold_firma$caso==a$caso,,drop=FALSE]
    z <- x[x$productor!="lss.observatorio.evidence" & nzchar(x$sujeto) &
             nzchar(x$relacion) & nzchar(x$objeto),,drop=FALSE]
    firma[[length(firma)+1L]] <- data.frame(caso=a$caso,idioma=a$idioma,
      as.list(score(key(z),key(y))),check.names=FALSE)
  }
}
r <- do.call(rbind,res)
write.csv(r,file.path(salida,"resumen_casos.csv"),row.names=FALSE,na="")
if(length(firma)) write.csv(do.call(rbind,firma),file.path(salida,"firmas.csv"),row.names=FALSE,na="")
for(lang in unique(r$idioma)) {
  z <- r[r$idioma==lang,,drop=FALSE]; ok <- z[z$estado!="ERROR",,drop=FALSE]
  cat("\n",lang," casos ",nrow(z)," ejecutados ",nrow(ok)," errores ",nrow(z)-nrow(ok),
      " estados coincidentes ",sum(ok$coincide),"\n",sep="")
  if(nrow(ok)) {
    tp <- sum(ok$TP); fp <- sum(ok$FP); fn <- sum(ok$FN)
    cat("Documentos TP",tp,"FP",fp,"FN",fn,"precision",ratio(tp,tp+fp),
        "exhaustividad",ratio(tp,tp+fn),"F1",ratio(2*tp,2*tp+fp+fn),"\n")
  }
}
print(r[,c("caso","estado","esperado","coincide")],row.names=FALSE)
cat("Resultados descriptivos. Casos ERROR se informan aparte y requieren revisión.\n")
