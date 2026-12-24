#include "vmar_lss_multilingue/native_es.h"
#include "vmar_lss_multilingue/coordination.h"
#include "vmar_lss_en/english.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"H19 FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char **argv){
 CHECK(argc==2);lss_mlng_result *en=NULL,*es=NULL; lss_mlng_alignment a;
 CHECK(lss_en_analyze("en","Evidence does not confirm improvement.","What evidence?",&en)==0);
 CHECK(lss_mlng_analyze(lss_es_profile(),"es","La evidencia no confirma la mejora.","Que evidencia",&es)==0);
 CHECK(lss_mlng_compare(en,es,&a)==0&&a.matched==1&&a.left_only==0&&a.right_only==0);
 lss_mlng_signature s;CHECK(lss_mlng_signature_at(es,0,&s)==0&&s.resolved&&!strcmp(s.polarity,"negative"));
 double features[4]={.9,.9,.9,.9};lss_rel_result relevance;
 CHECK(lss_mlng_assess(&s,"rel","es",features,1,0,&relevance)==0&&relevance.decision==LSS_REL_RELEVANT);
 s.resolved=0;
 CHECK(lss_mlng_assess(&s,"rel","es",features,1,0,&relevance)==0&&relevance.decision==LSS_REL_ABSTAIN);
 CHECK(lss_mlng_signature_at(es,99,&s)==LSS_MLNG_ARGUMENT);
 lss_mlng_free(en);lss_mlng_free(es);
 lss_es_bundle *bundle=NULL;lss_es_error err;lss_mlng_es_result *native=NULL;
 CHECK(lss_es_load(argv[1],&bundle,&err)==0);
 CHECK(lss_mlng_es_native(bundle,"es","La evidencia confirma la mejora.","Que evidencia",0,&native)==0);
 lss_mlng_es_metrics m=lss_mlng_es_get_metrics(native);
 CHECK(m.lexical_tokens>0&&m.udt_relations>0&&m.exp_candidates>0&&m.mapped>0);
 lss_mlng_es_free(native);native=NULL;
 CHECK(lss_mlng_es_native(bundle,"es","La evidencia no confirma la mejora.","Que evidencia",0,&native)==0);
 CHECK(lss_mlng_es_signature_at(native,0,&s)==0&&s.resolved&&!strcmp(s.polarity,"negative"));
 lss_mlng_es_free(native);lss_es_free(bundle);
 puts("H19 coordinacion multilingue PASS");return 0;
}
