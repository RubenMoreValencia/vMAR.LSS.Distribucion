#include "vmar_lss_en/english.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef LSS_PILOT_ES
const lss_mlng_profile *lss_pilot_es(void);
#endif
static void json_string(const char *s){
 putchar('"');for(const unsigned char *p=(const unsigned char*)s;*p;p++){
  if(*p=='"'||*p=='\\')putchar('\\');
  if(*p<32)printf("\\u%04x",(unsigned)*p);else putchar(*p);
 }putchar('"');
}
static const char *concept(const lss_mlng_profile *p,const lss_mlng_result *r,const char *id){
 if(!id||id[0]!='t')return "";
 char *end=NULL;unsigned long n=strtoul(id+1,&end,10);
 if(!n||!end||*end)return "";
 const lss_mlng_token *t=lss_mlng_token_at(r,(size_t)n-1);
 return t&&t->entry_index<p->entry_count?p->entries[t->entry_index].concept:"";
}
int main(int argc,char **argv){
 const lss_mlng_profile *p=lss_en_profile();
#ifdef LSS_PILOT_ES
 p=lss_pilot_es();
#endif
 if(argc==2&&!strcmp(argv[1],"--profile")){
  printf("%s\t%s\n",p->contract.language,p->contract.id);return 0;
 }
 int eval=argc==4&&!strcmp(argv[1],"--eval");
 if((!eval&&argc!=3)||(eval&&argc!=4)){
  fprintf(stderr,"Uso: lss_en_cli [--eval] TEXTO PREGUNTA\n");return 2;
 }
 lss_mlng_result *r=NULL;
 lss_mlng_status s=lss_mlng_analyze(p,"pilot-document",argv[eval?2:1],argv[eval?3:2],&r);
 if(s){fprintf(stderr,"Error de analisis: %d\n",s);return 1;}
 const vmar_lss_document *d=lss_mlng_document(r);
 if(eval){
  printf("%s\t",lss_mlng_intent(r));
  for(size_t i=0;i<vmar_lss_relation_count(d);i++){
   vmar_lss_relation x;if(vmar_lss_relation_get(d,i,&x)!=VMAR_LSS_OK)continue;
   if(i)putchar(';');
   printf("%s|%s|%s|%s|%s",concept(p,r,x.source_id),x.type,concept(p,r,x.target_id),x.polarity,x.modality);
  }
  printf("\t%zu\n",lss_mlng_unresolved_count(r));
 }else{
  char *json=NULL;
  if(vmar_lss_document_json(d,&json)!=VMAR_LSS_OK){lss_mlng_free(r);return 1;}
  /* Intent and profile IDs are fixed values in the bundled profile. */
  lss_mlng_metrics m=lss_mlng_get_metrics(r);
  printf("{\"profile\":\"%s\",\"intent\":\"%s\",\"unresolved\":%zu,",p->contract.id,lss_mlng_intent(r),m.unresolved);
  printf("\"metrics\":{\"tokens\":%zu,\"recognized\":%zu,\"unknown\":%zu,\"ambiguous\":%zu,\"relations\":%zu},",
    m.tokens,m.recognized,m.unknown,m.ambiguous,m.relations);
  fputs("\"token_analysis\":[",stdout);
  for(size_t i=0;i<m.tokens;i++){
   const lss_mlng_token *t=lss_mlng_token_at(r,i);if(i)putchar(',');
   fputs("{\"normalized\":",stdout);json_string(t->normalized);fputs(",\"alternatives\":[",stdout);
   for(size_t j=0;j<t->alternatives;j++){if(j)putchar(',');printf("%zu",lss_mlng_alternative(r,i,j));}
   fputs("]}",stdout);
  }
  fputs("],\"unresolved_predicates\":[",stdout);
  for(size_t i=0;i<m.unresolved;i++){
   const lss_mlng_unresolved *u=lss_mlng_unresolved_at(r,i);if(i)putchar(',');
   printf("{\"predicate\":%zu,\"missing_subject\":%s,\"missing_object\":%s,\"ambiguous\":%s}",
    u->predicate,u->missing_subject?"true":"false",u->missing_object?"true":"false",u->ambiguous?"true":"false");
  }
  printf("],\"document\":%s}\n",json);
  vmar_lss_string_free(json);
 }
 lss_mlng_free(r);return fflush(stdout)?1:0;
}
