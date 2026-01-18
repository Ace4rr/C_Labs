#include <stdio.h>
#include <stdint.h>

union FloatBit{
    float f;
    uint32_t u;
};

int main(){
    union FloatBit fb, fb_modified;
    scanf("%f",&fb.f);
    fb_modified.u=fb.u+(1<<23);
    printf("%f\n",fb_modified.f);
    float result=fb.f+fb_modified.f;
    printf("%f\n",result);
}
