#include "vmar_lss_udtmt/memoria.h"
#include <stdlib.h>
/* Batch .C consumer: one H15 observation per revision, at most 256 revisions.
   Output indices are 1-based. All output arrays are caller-owned. */
void lss_h16_batch(char **resources,int *n,char **ids,int *revisions,char **texts,
 int *preds,int *contexts,char **subjects,char **verbs,char **objects,
 int *active,int *pol,int *mod,int *decision,int *start,int *end,int *ps,int *pe,
 int *capacity,int *left,int *right,int *needed,int *failed,int *status) {
 *status=LSS_MEM_ARGUMENT;*failed=0;*needed=0;
 if(*n<1||*n>256||*capacity<0)return;
 lss_memory *m=NULL;lss_es_bundle *es=NULL;lss_lex_engine *lex=NULL;
 lss_pln_engine *p=NULL;lss_pln_analysis *a=NULL;lss_es_error err;
 size_t *clauses=NULL;lss_mem_disagreement *pairs=NULL;
 if(lss_memory_create(&m)!=LSS_MEM_OK)goto done;
 if(lss_es_load(*resources,&es,&err)!=LSS_ES_OK||
    lss_lex_create(es,LSS_LEX_LEGACY_ES,&lex)!=LSS_LEX_OK||
    lss_pln_create(lex,es,&p)!=LSS_PLN_OK){*status=10;goto done;}
 for(int i=0;i<*n;i++){
  *failed=i+1;
  if(revisions[i]<1||preds[i]<1||contexts[i]<0){*status=LSS_MEM_ARGUMENT;goto done;}
  if(lss_pln_analyze(p,texts[i],"",&a)!=LSS_PLN_OK){*status=10;goto done;}
  size_t count=a->lexical->count;
  if(!count||count>4096){*status=LSS_MEM_ARGUMENT;goto done;}
  clauses=calloc(count,sizeof(*clauses));if(!clauses){*status=LSS_MEM_MEMORY;goto done;}
  lss_h15_result scope;
  if(lss_pln_h15_analyze(a,texts[i],ids[i],clauses,count,(size_t)preds[i]-1,
     (unsigned)contexts[i],&scope)!=LSS_H15_OK){*status=10;goto done;}
  *status=lss_memory_commit_h15(m,ids[i],(uint32_t)revisions[i],texts[i],
    subjects[i],verbs[i],objects[i],&scope);
  if(*status!=LSS_MEM_OK)goto done;
  free(clauses);clauses=NULL;lss_pln_analysis_free(a);a=NULL;
 }
 *failed=0;
 for(int i=0;i<*n;i++){
  lss_mem_view v;
  if(lss_memory_at(m,(size_t)i,&v)!=LSS_MEM_OK){*status=10;goto done;}
  active[i]=v.active;pol[i]=v.observation.polarity;mod[i]=v.observation.modality;
  decision[i]=v.observation.decision;start[i]=(int)v.observation.start;
  end[i]=(int)v.observation.end;ps[i]=(int)v.observation.predicate_start;
  pe[i]=(int)v.observation.predicate_end;
 }
 size_t count=0;
 *status=lss_memory_disagreements(m,NULL,0,&count);
 if(*status!=LSS_MEM_OK)goto done;
 *needed=(int)count;
 if(count>(size_t)*capacity){*status=LSS_MEM_CAPACITY;goto done;}
 pairs=count?calloc(count,sizeof(*pairs)):NULL;
 if(count&&!pairs){*status=LSS_MEM_MEMORY;goto done;}
 if(count) *status=lss_memory_disagreements(m,pairs,count,&count);
 if(*status==LSS_MEM_OK)for(size_t i=0;i<count;i++){
  left[i]=(int)pairs[i].left+1;right[i]=(int)pairs[i].right+1;
 }
done:
 free(pairs);free(clauses);lss_pln_analysis_free(a);lss_pln_free(p);
 lss_lex_free(lex);lss_es_free(es);lss_memory_free(m);
}
