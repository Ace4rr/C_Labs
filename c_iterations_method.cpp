#include <stdio.h>
#include <math.h>
#include <stdbool.h>

double f(double x) {
    return(3.8-3.0*sin(sqrt(x)))/0.35;
}
double f2(double x) {
    return((-0.25*(x*x*x)+1.2502));
}
double f3(double x) {
    return(2.5-sqrt(x)-pow(x, 1.0/3.0));
}
double iterations_method(double a,double b,double eps,double f(double)){
    double x_0=(a+b)/2.0;
    double x_next;
    while (true){
        x_next=f(x_0);
        if (fabs((x_0)-(x_next))<eps){
            break;
        }
        x_0=x_next;
    }
    return(x_next);
}

int main(){
    double a=2.0,b=3.0;
    double eps=1e-8;
    
    double a2=2.0,b2=0.0;

    
    double a3=0.4,b3=1.0;

    
    double final=iterations_method(a,b,eps,f);
    printf("№16 %f\n",final);

    
    double final2=iterations_method(a2,b2,eps,f2);
    printf("№17 %f\n",final2);

    
    double final3=iterations_method(a3,b3,eps,f3);
    printf("№18 %f\n",final3);
