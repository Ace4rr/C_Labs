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

double dihotomy_method(double a, double b, double eps, double (*f)(double)) {
    double a_n = a;
    double b_n = b;
    while(true) {
        double c =(a_n+b_n)/2.0;
        double fc=f(c);
        if (f(a_n)*fc>0) {
            a_n=c;
        }
        if(f(b_n)*fc>0){
            b_n=c;
        }

        if (fabs(b_n-a_n)<eps) {
            break;
        }
    }
    return(a_n+b_n)/2.0;
}


int main(){
    double a=2.0,b=3.0;
    double eps1=2.2985;
    
    double a2=2.0,b2=0.0;
    double eps2=1.0001;
    
    double a3=0.4,b3=1.0;
    double eps3=0.7376;
    
    double final=dihotomy_method(a,b,eps1,f);
    printf("№16 %f\n",final);
    printf("eps= %f\n",eps1);
    
    double final2=dihotomy_method(a2,b2,eps2,f2);
    printf("№17 %f\n",final2);
    printf("eps= %f\n",eps2);
    
    double final3=dihotomy_method(a3,b3,eps3,f3);
    printf("№18 %f\n",final3);
    printf("eps= %f\n",eps3);
    
}
