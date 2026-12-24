#include "vmar_lss_multilingue/native_es.h"
#include "vmar_lss_en/english.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static const char *safe(const char *s){return s&&*s?s:"-";}
static void signature(lss_mlng_signature s){
 printf("S\t%s\t%s\t%s\t%s\t%s\t%d\t%zu\t%zu\n",safe(s.subject),safe(s.relation),
   safe(s.object),safe(s.polarity),safe(s.modality),s.resolved,s.evidence.start,s.evidence.end);
}
static int align(int argc,char **argv){
 if(argc!=7)return 2;
 lss_mlng_result *en=NULL,*es=NULL;lss_mlng_es_result *native=NULL;
 lss_es_bundle *bundle=NULL;lss_es_error err;
 lss_mlng_signature *a=NULL,*b=NULL;size_t na=0,nb=0;int rc=3;
 if(lss_en_analyze("en",argv[3],argv[4],&en))goto done;
 int use_native=!strcmp(argv[1],"align-native");
 if(use_native){
  if(lss_es_load(argv[2],&bundle,&err)||
     lss_mlng_es_native(bundle,"es",argv[5],argv[6],0,&native))goto done;
  nb=lss_mlng_es_signature_count(native);
 }else{
  if(lss_mlng_analyze(lss_es_profile(),"es",argv[5],argv[6],&es))goto done;
  nb=lss_mlng_signature_count(es);
 }
 na=lss_mlng_signature_count(en);
 a=na?calloc(na,sizeof *a):NULL;b=nb?calloc(nb,sizeof *b):NULL;
 if((na&&!a)||(nb&&!b))goto done;
 for(size_t i=0;i<na;i++)if(lss_mlng_signature_at(en,i,&a[i]))goto done;
 for(size_t i=0;i<nb;i++)
  if(use_native?lss_mlng_es_signature_at(native,i,&b[i]):lss_mlng_signature_at(es,i,&b[i]))goto done;
 lss_mlng_alignment result;
 if(lss_mlng_align(a,na,b,nb,&result))goto done;
 printf("A\t%zu\t%zu\t%zu\t%zu\t%zu\n",result.matched,result.left_only,
        result.right_only,result.unresolved_left,result.unresolved_right);rc=0;
done:
 free(a);free(b);lss_mlng_free(en);lss_mlng_free(es);lss_mlng_es_free(native);
 lss_es_free(bundle);return rc;
}
int main(int argc,char **argv){
 if(argc>1&&(!strcmp(argv[1],"align")||!strcmp(argv[1],"align-native")))return align(argc,argv);
 if(argc!=5)return 2;
 const char *mode=argv[1],*text=argv[3],*question=argv[4];
 if(!strcmp(mode,"es-native")){
  lss_es_bundle *es=NULL;lss_es_error err;lss_mlng_es_result *r=NULL;
  if(lss_es_load(argv[2],&es,&err)!=LSS_ES_OK)return 3;
  if(lss_mlng_es_native(es,"h19-doc",text,question,0,&r)!=LSS_MLNG_OK){lss_es_free(es);return 3;}
  lss_mlng_es_metrics m=lss_mlng_es_get_metrics(r);
  printf("M\tes-native\t%zu\t%zu\t%zu\t%zu\t%zu\t%zu\t-\n",
    m.lexical_tokens,m.pln_edges,m.udt_relations,m.exp_candidates,m.mapped,m.unresolved);
  for(size_t i=0;i<lss_mlng_es_signature_count(r);i++){
   lss_mlng_signature s;if(lss_mlng_es_signature_at(r,i,&s))return 3;signature(s);
  }
  lss_mlng_es_free(r);lss_es_free(es);
 }else{
  lss_mlng_result *r=NULL;lss_mlng_status st;
  if(!strcmp(mode,"en"))st=lss_en_analyze("h19-doc",text,question,&r);
  else if(!strcmp(mode,"es"))st=lss_mlng_analyze(lss_es_profile(),"h19-doc",text,question,&r);
  else return 2;
  if(st)return 3;
  lss_mlng_metrics m=lss_mlng_get_metrics(r);
  size_t mapped=0,unknown=0;
  for(size_t i=0;i<lss_mlng_signature_count(r);i++){
   lss_mlng_signature s;if(lss_mlng_signature_at(r,i,&s))return 3;
   if(s.resolved)mapped++;else unknown++;
  }
  printf("M\t%s\t%zu\t%zu\t%zu\t%zu\t%zu\t%zu\t%s\n",mode,m.tokens,
   vmar_lss_dependency_count(lss_mlng_document(r)),m.relations,m.relations,
   mapped,unknown,safe(lss_mlng_intent(r)));
  for(size_t i=0;i<lss_mlng_signature_count(r);i++){
   lss_mlng_signature s;if(lss_mlng_signature_at(r,i,&s))return 3;signature(s);
  }
  lss_mlng_free(r);
 }
 return fflush(stdout)?3:0;
}
