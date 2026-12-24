#include <lss_h20_validacion.h>
void lss_h21_probe(char **path,int *status,int *es_tokens,int *en_tokens){
 *status=1;*es_tokens=0;*en_tokens=0;
 if(!path||!*path)return;
 lss_es_bundle *es=NULL;lss_es_error error;lss_h20_result *a=NULL,*b=NULL;
 if(lss_es_load(*path,&es,&error)!=LSS_ES_OK)return;
 if(!lss_h20_analyze(es,"r_es","es","La evidencia confirma la mejora.","¿Qué confirma la evidencia?",&a)&&
    !lss_h20_analyze(es,"r_en","en","Evidence confirms improvement.","What evidence confirms improvement?",&b)){
  size_t x=lss_h20_get_metrics(a).tokens,y=lss_h20_get_metrics(b).tokens;
  if(x>0&&y>0&&x<1000000&&y<1000000){*es_tokens=(int)x;*en_tokens=(int)y;*status=0;}
 }
 lss_h20_free(a);lss_h20_free(b);lss_es_free(es);
}
