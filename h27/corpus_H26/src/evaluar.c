#define _POSIX_C_SOURCE 200809L
#include "h26.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define MAXDOC 64
static int split(char *s,char **v,int n){
 int k=0;char *p=s;
 while(k<n){v[k++]=p;char *t=strchr(p,'\t');if(!t)break;*t=0;p=t+1;}
 return k;
}
static int safe(const char *s){
 if(!*s)return 0;
 for(;*s;s++)if(!isalnum((unsigned char)*s)&&*s!='_'&&*s!='-')return 0;
 return 1;
}
static void trim(char *s){s[strcspn(s,"\r\n")]=0;}
static int save(const h26_result *r,const char *dir,const char *id){
 const char *ext[]={"csv","json","html"};char path[4096];
 for(int j=0;j<3;j++){
  int n=snprintf(path,sizeof path,"%s/%s.%s",dir,id,ext[j]);
  if(n<0||(size_t)n>=sizeof path)return 1;
  FILE *f=fopen(path,"w");if(!f)return 1;
  int err=h26_export(r,f,j);if(fclose(f))err=1;if(err)return 1;
 }
 return 0;
}
int main(int argc,char **argv){
 if(argc!=5){fprintf(stderr,"uso: evaluador recursos_es documentos.tsv casos.tsv directorio_salida\n");return 2;}
 lss_es_bundle *es=NULL;lss_es_error err;
 if(lss_es_load(argv[1],&es,&err)!=LSS_ES_OK){fprintf(stderr,"Recursos ES invalidos\n");return 1;}
 FILE *d=fopen(argv[2],"r"),*c=fopen(argv[3],"r");
 if(!d||!c){fprintf(stderr,"No se abren datos\n");return 1;}
 h26_document docs[MAXDOC];size_t nd=0;char *line=NULL;size_t cap=0;
 if(getline(&line,&cap,d)<0)return 1;
 while(getline(&line,&cap,d)>=0){
  trim(line);if(!*line)continue;char *v[4];
  if(nd==MAXDOC||split(line,v,4)!=4||!safe(v[0]))return 1;
  docs[nd++]=(h26_document){strdup(v[0]),strdup(v[1]),strdup(v[2]),strdup(v[3])};
  if(!docs[nd-1].id||!docs[nd-1].language||!docs[nd-1].category||!docs[nd-1].text)return 1;
 }
 fclose(d);
 if(getline(&line,&cap,c)<0)return 1;
 puts("caso\tidioma\testado\tevidencias\tintencion\tcpu_seg\terror");
 while(getline(&line,&cap,c)>=0){
  trim(line);if(!*line)continue;char *v[5];
  if(split(line,v,5)!=5||!safe(v[0]))return 1;
  /* id, language, question, comma-separated document IDs or *, category or * */
  h26_document chosen[MAXDOC];size_t n=0;
  if(!strcmp(v[3],"*")){memcpy(chosen,docs,nd*sizeof(*docs));n=nd;}
  else {
   char *saveptr=NULL;
   for(char *id=strtok_r(v[3],",",&saveptr);id;id=strtok_r(NULL,",",&saveptr)){
    size_t k=0;while(k<nd&&strcmp(docs[k].id,id))k++;
    if(k==nd||n==MAXDOC)return 1;
    chosen[n++]=docs[k];
   }
  }
  if(!n)return 1;
  h26_result *r=NULL;clock_t t=clock();
  int rc=h26_query(es,chosen,n,v[1],v[2],
      (h26_filter){strcmp(v[4],"*")?v[4]:NULL,NULL,-1},&r);
  double secs=(double)(clock()-t)/CLOCKS_PER_SEC;
  if(rc){printf("%s\t%s\tERROR\t0\t-\t%.6f\t%d\n",v[0],v[1],secs,rc);continue;}
  if(save(r,argv[4],v[0])){h26_free(r);return 1;}
  printf("%s\t%s\t%s\t%zu\t%s\t%.6f\t0\n",v[0],v[1],
     h26_state_name(h26_overall(r)),h26_count(r),h26_intent(r),secs);
  h26_free(r);
 }
 free(line);fclose(c);lss_es_free(es);
 for(size_t i=0;i<nd;i++){free((void*)docs[i].id);free((void*)docs[i].language);
  free((void*)docs[i].category);free((void*)docs[i].text);}
 return 0;
}
