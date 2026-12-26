#include "h26.h"
#include <stdio.h>
#include <string.h>
int main(int argc,char **argv){
 if(argc!=5){fprintf(stderr,"uso: lss_h27_consumer recursos_es es|en texto pregunta\n");return 2;}
 lss_es_bundle *es=NULL;lss_es_error err;h26_result *r=NULL;
 if(lss_es_load(argv[1],&es,&err)!=LSS_ES_OK)return 1;
 int status=h26_query(es,(h26_document[]){{"consulta",argv[2],"general",argv[3]}},
                      1,argv[2],argv[4],(h26_filter){NULL,NULL,-1},&r);
 if(!status)status=h26_export(r,stdout,1);
 h26_free(r);lss_es_free(es);return status?1:0;
}
