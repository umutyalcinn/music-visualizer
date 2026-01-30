#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <assert.h>

float pi;

void fft(float in[], size_t stride, float complex out[], size_t n){
    assert(n > 0);
    if(n == 1){
        out[0] = in[0];
        return;
    }

    fft(in, stride*2, out, n/2);
    fft(in + stride, stride*2, out + n/2, n/2);

    for(size_t k = 0; k < n/2; ++k){
        float t = (float)k/n;
        float complex v = cexp(-2*I*pi*t)*out[k + n/2];
        float complex e = out[k];
        out[k] = e + v;
        out[k + n/2] = e - v;
    }
}

int main(int argc, char **argv){
    pi = atan2f(1, 1) * 4;
    printf("PI = %f\n", pi);

    size_t n = 64;
    float in[n];
    float complex out[n];
    for(size_t i = 0; i < n; ++i){
        float t = (float)i/n;
        in[i] = sinf(2*pi*t*1) + 3 * sinf(2*pi*t*3) + cosf(2*pi*t*5);
    }

    fft(in, 1, out, n);
    
    for(size_t f = 0; f < n; ++f){
        printf("%zu: %5.2f, %5.2f\n", f, creal(out[f]), cimag(out[f]));
    }
}
