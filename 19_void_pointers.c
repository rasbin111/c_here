#include <stdio.h>

int main(){
    int a = 5;
    double b = 10;
    
    void *p;
    int *ptr;
    
    p = &a;
    p = &b;
    
    printf("value of p %.2f\n", *(double*)p);
    
    return 0;
}
