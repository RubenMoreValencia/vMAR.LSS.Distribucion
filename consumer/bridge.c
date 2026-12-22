#include <vmar_lss_observatorio/observatorio.h>
#include <vmar_lss_en/english.h>
#include <string.h>
/* R .C interface. Input is borrowed during the call. Outputs are caller-owned. */
void lss_h12_r_probe(char **path, int *tokens, int *status) {
 *tokens=0; *status=1;
 if(!path || !*path) return;
 lss_es_bundle *es=NULL; lss_es_error error;
 if(lss_es_load(*path,&es,&error)!=LSS_ES_OK) return;
 lss_obs_engine *engine=NULL; lss_obs_result *result=NULL;
 if(lss_obs_create(es,&engine)!=LSS_OBS_OK) goto done;
 if(lss_obs_query(engine,"La evidencia confirma la mejora.","¿Qué confirma la evidencia?",&result)!=LSS_OBS_OK) goto done;
 const lss_obs_metrics *m=lss_obs_get_metrics(result);
 if(!m || m->tokens>1000000) goto done;
 lss_mlng_result *en=NULL;
 if(lss_mlng_analyze(lss_en_profile(),"r-sdk","Evidence confirms improvement.",
    "What evidence confirms improvement?",&en)!=LSS_MLNG_OK) goto done;
 if(!strcmp(lss_mlng_intent(en),"evidence")) { *tokens=(int)m->tokens; *status=0; }
 lss_mlng_free(en);
done:
 lss_obs_result_free(result); lss_obs_free(engine); lss_es_free(es);
}
