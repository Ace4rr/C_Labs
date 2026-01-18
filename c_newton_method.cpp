#include <stdio.h>
#include <math.h>
#include <stdbool.h>

double f(double x) {
    return 3.0*sin(sqrt(x))+0.35*x-3.8;
}
double f2(double x) {
    return 0.25*pow(x,3)+x-1.2502;
}
double f3(double x) {
    return x+sqrt(x)+pow(x,1.0/3.0)-2.5;
}
double ddf(double x) {
    return (3.0*cos(sqrt(x)))/(2.0*sqrt(x))+0.35;
}

double ddf2(double x) {
    return 0.75*pow(x,2)+1.0;
}
double ddf3(double x) {
    return 1.0+1.0/(2.0*sqrt(x))+1.0/(3.0*pow(x,2.0/3.0));
}

double newton_method(double a,double b,double eps,double f(double),double ddf(double)){
    double x=(a+b)/2.0;
    double x_next=0.0;
    double fx=0;
    double fpx =0;
    while (true){
        double fx = f(x);
        double fpx = ddf(x);
        x_next=x-fx/fpx;
        if (fabs(x_next - x) < eps) {
            break;
        }
        x=x_next;
    }
    return(x_next);
}


int main(){
    double a=2.0,b=3.0;
    double eps1=2.2985;
    
    double a2=2.0,b2=0.0;
    double eps2=1.0001;
    
    double a3=0.4,b3=1.0;
    double eps3=0.7376;
    
    double final=newton_method(a,b,eps1,f,ddf);
    printf("№16 %f\n",final);
    printf("eps= %f\n",eps1);
    
    double final2=newton_method(a2,b2,eps2,f2,ddf2);
    printf("№17 %f\n",final2);
    printf("eps= %f\n",eps2);
    
    double final3=newton_method(a3,b3,eps3,f3,ddf3);
    printf("№18 %f\n",final3);
    printf("eps= %f\n",eps3);
    
}
