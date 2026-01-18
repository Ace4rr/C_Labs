#include <stdio.h>
#include <math.h>
#include <stdbool.h>

int main(){
    int n;
    scanf("%d",&n);
    
    int (*matrix)[n] = malloc(n*sizeof(int[n]));

    printf("Начните ввод\n");
    for (int i=0;i<n;i++){
        for (int j=0;j<n;j++){
            scanf("%d", &matrix[i][j]);
        }}

    for (int i=0;i<n;i++){
        int j=n-1-i;
        int obm=matrix[i][i];
        matrix[i][i]=matrix[i][j];
        matrix[i][j]=obm;
    }
    
    for (int i=0;i<n;i++) {
        for (int j=0;j<n;j++) {
            printf("%d",matrix[i][j]);
            if (j+1<n) printf(" ");
        }
        printf("\n");
    }
    
    free(matrix);
}
