#include <lss_h20_validacion.h>
#include <stdio.h>
int main(int argc,char **argv){
 if(argc!=2)return 2;
 lss_es_bundle *es=NULL;lss_es_error error;
 if(lss_es_load(argv[1],&es,&error)!=LSS_ES_OK)return 3;
 lss_h20_result *a=NULL,*b=NULL;lss_h20_session *s=NULL;
 int rc=4;
 if(lss_h20_analyze(es,"doc_es","es","La evidencia confirma la mejora.","¿Qué confirma la evidencia?",&a)||
    lss_h20_analyze(es,"doc_en","en","Evidence confirms improvement.","What evidence confirms improvement?",&b)||
    lss_h20_session_create(&s))goto done;
 if(!lss_h20_get_metrics(a).tokens||!lss_h20_get_metrics(b).tokens||
    !lss_h20_signature_count(a)||!lss_h20_signature_count(b))goto done;
 printf("H21 SDK instalado ES/EN PASS\n");rc=0;
done:
 lss_h20_session_free(s);lss_h20_free(a);lss_h20_free(b);lss_es_free(es);return rc;
}
