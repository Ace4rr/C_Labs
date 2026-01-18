#include <stdio.h>
int sizeost=0;
char ost[100];
char ostinv[100];

void dvoy(int a) {
    
    int i=0;
    while (a>0){
      ost[i]=(a%2)+'0';
      a=a/2;
      i++;
    }
    
    sizeost=i;
    for (int j=i-1;j>=0;j--) {
        printf("%c",ost[j]);
    }
}
    
void inverse(int sizeost,char ost[]){
  for (int j=sizeost-1;j>=0;j--){
      if (ost[j]=='1'){ 
        ostinv[j]='0';
        }
      else{
        ostinv[j]='1';
      }
    }
  for (int j=sizeost-1;j>=0;j--){
    printf("%c",ostinv[j]);
}}

void pluss(char ostinv[]){
  if (ostinv[0]=='1'){
    ostinv[0]='0';
  }
  else{
    ostinv[0]='1';
  }
  for (int j=sizeost-1;j>=0;j--){
    printf("%c",ostinv[j]);
}}

int main() {
    int a;
    scanf("%d",&a);
    dvoy(a);
    printf("\n");
    inverse(sizeost,ost);
    printf("\n");
    pluss(ostinv);
}
