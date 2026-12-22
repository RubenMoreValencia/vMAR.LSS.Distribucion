#include <vmar_lss_observatorio/observatorio.h>
#include <vmar_lss_en/english.h>
#include <stdio.h>
#include <string.h>
int main(int argc, char **argv) {
 if(argc!=2) return 2;
 vmar_lss_document *doc=NULL;
 if(vmar_lss_document_create("sdk","es","Niño",&doc)!=VMAR_LSS_OK) return 3;
 int bad=vmar_lss_document_bytes(doc)!=strlen("Niño");
 vmar_lss_document_free(doc);
 if(bad || vmar_lss_abi()!=VMAR_LSS_ABI) return 3;
 lss_mlng_result *en=NULL;
 if(lss_mlng_analyze(lss_en_profile(),"en-sdk","Evidence confirms improvement.",
                     "What evidence confirms improvement?",&en)!=LSS_MLNG_OK) return 4;
 int en_ok=strcmp(lss_mlng_intent(en),"evidence")==0;
 lss_mlng_free(en);
 if(!en_ok) return 4;
 lss_es_bundle *es=NULL; lss_es_error error;
 if(lss_es_load(argv[1],&es,&error)!=LSS_ES_OK) return 5;
 lss_obs_engine *engine=NULL; lss_obs_result *result=NULL;
 int rc=0;
 if(lss_obs_create(es,&engine)!=LSS_OBS_OK) rc=6;
 else if(lss_obs_query(engine,"La evidencia confirma la mejora.","¿Qué confirma la evidencia?",&result)!=LSS_OBS_OK) rc=7;
 else {
  const lss_obs_metrics *m=lss_obs_get_metrics(result);
  if(!m || !m->tokens || !lss_obs_answer(result)) rc=8;
  else printf("SDK instalado: ABI %u | EN PASS | ES tokens=%zu\n",vmar_lss_abi(),m->tokens);
 }
 lss_obs_result_free(result); lss_obs_free(engine); lss_es_free(es);
 return rc;
}
