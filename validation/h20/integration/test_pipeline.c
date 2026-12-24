#include <stdio.h>
/* The bridge is also the public .C entry point for the R integration test. */
void lss_h15_pipeline(char **,char **,int *,int *,int *,int *,int *,int *,int *);
int main(int argc,char **argv) {
 if(argc!=2)return 2;
 char *path=argv[1],*text="La evidencia confirma la mejora";
 int pred=3,ctx=0,s[10]={0},ev[32]={0},n=0,g=-1,status=-1;
 lss_h15_pipeline(&path,&text,&pred,&ctx,s,ev,&n,&g,&status);
 if(status || n<1 || g!=0 || s[3]!=0) {
  fprintf(stderr,"H15 pipeline FAIL status=%d native=%d guard=%d decision=%d\n",status,n,g,s[3]);return 1;
 }
 text="La evidencia no confirma la mejora";pred=4;
 lss_h15_pipeline(&path,&text,&pred,&ctx,s,ev,&n,&g,&status);
 if(status || n<1 || g!=1 || s[0]!=1 || s[3]!=1) {
  fprintf(stderr,"H15 negative FAIL status=%d native=%d guard=%d polarity=%d\n",status,n,g,s[0]);return 1;
 }
 puts("H15 native PLN/UDTMT/ADTR.Textual pipeline PASS");return 0;
}
