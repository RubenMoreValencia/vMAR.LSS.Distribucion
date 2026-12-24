#include "vmar_lss_adtr_textual/alcance_adtr.h"
#include <limits.h>
#include <stdlib.h>
static void pack(const lss_h15_result *r,int *summary,int *ev) {
 summary[0]=r->polarity;summary[1]=r->modality;summary[2]=r->scope;
 summary[3]=r->decision;summary[4]=(int)r->issues;summary[5]=(int)r->context;
 summary[6]=(int)r->scope_start;summary[7]=(int)r->scope_end;
 summary[8]=(int)r->evidence_count;summary[9]=(int)r->certainty;
 for(size_t i=0;i<r->evidence_count;i++){
  ev[4*i]=(int)r->evidence[i].token+1;ev[4*i+1]=(int)r->evidence[i].start;
  ev[4*i+2]=(int)r->evidence[i].end;ev[4*i+3]=r->evidence[i].kind;
 }
}
void lss_h15_tokens(char **text,char **doc,int *n,char **words,int *start,int *end,
 int *clause,int *verb,int *pred,int *ctx,int *summary,int *ev,int *status) {
 *status=LSS_H15_ARGUMENT;
 if(*n<1||*n>4096||*pred<1||*ctx<0) return;
 lss_h15_token *t=calloc((size_t)*n,sizeof(*t));
 if(!t){*status=LSS_H15_MEMORY;return;}
 for(int i=0;i<*n;i++){
  if(start[i]<0||end[i]<0||clause[i]<0){free(t);return;}
  t[i]=(lss_h15_token){words[i],(size_t)start[i],(size_t)end[i],(size_t)clause[i],verb[i]};
 }
 lss_h15_result r;
 *status=lss_h15_analyze(*text,*doc,t,(size_t)*n,(size_t)*pred-1,(unsigned)*ctx,&r);
 if(*status==LSS_H15_OK) pack(&r,summary,ev);
 free(t);
}
/* End-to-end PLN -> UDTMT -> native ADTR.Textual -> H15 guard.
   Single-clause demonstration; transform=-1 when no matching relation exists. */
void lss_h15_pipeline(char **path,char **text,int *pred,int *ctx,int *summary,int *ev,
 int *native_count,int *guard,int *status) {
 *status=10;*native_count=0;*guard=-1;
 lss_es_bundle *es=NULL;lss_lex_engine *lex=NULL;lss_pln_engine *p=NULL;
 lss_pln_analysis *a=NULL;lss_udtmt_unit *u=NULL;lss_atx_unit *atx=NULL;
 lss_es_error err;size_t *clauses=NULL;
 if(*pred<1||*ctx<0) goto done;
 if(lss_es_load(*path,&es,&err)!=LSS_ES_OK ||
    lss_lex_create(es,LSS_LEX_LEGACY_ES,&lex)!=LSS_LEX_OK ||
    lss_pln_create(lex,es,&p)!=LSS_PLN_OK ||
    lss_pln_analyze(p,*text,"",&a)!=LSS_PLN_OK) goto done;
 size_t n=a->lexical->count;
 if(!n||n>4096) goto done;
 clauses=calloc(n,sizeof(*clauses));if(!clauses) goto done;
 lss_h15_result r;
 *status=lss_pln_h15_analyze(a,*text,"h15-r-pipeline",clauses,n,(size_t)*pred-1,(unsigned)*ctx,&r);
 if(*status!=LSS_H15_OK) goto done;
 if(lss_udtmt_create(*text,a,&u)!=LSS_UDTMT_OK ||
    lss_atx_create(*text,"h15-r-pipeline",u,&atx)!=LSS_ATX_OK) { *status=10;goto done; }
 if(lss_atx_transform_count(atx)>INT_MAX) { *status=10;goto done; }
 *native_count=(int)lss_atx_transform_count(atx);
 for(size_t i=0;i<lss_atx_transform_count(atx);i++){
  const lss_atx_transform *tr=lss_atx_transform_at(atx,i);
  if(!tr||tr->relation_index>=u->relation_count) continue;
  if(u->relations[tr->relation_index].operator_index==r.predicate) {
   lss_atx_h15_guard g;
   if(!lss_atx_h15_project(atx,u,i,&r,&g)){*status=10;goto done;}
   *guard=(int)g.reason;break;
  }
 }
 pack(&r,summary,ev);
done:
 free(clauses);lss_atx_free(atx);lss_udtmt_free(u);lss_pln_analysis_free(a);
 lss_pln_free(p);lss_lex_free(lex);lss_es_free(es);
}
