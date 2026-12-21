#include<stdio.h>
#include<stdlib.h>
#include<math.h>

double horner(double *p, unsigned n, double x){
    unsigned i;
    double y = 0.0;
    for(i = n; i>0; i--){
        y = x*(p[i] + y);
    }
    return y;
}
