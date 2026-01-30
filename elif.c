#include <stdio.h>
#include <math.h>
#define N 16
#define PI 3.14f


void dump_arr(float arr[], size_t n){
    for(size_t i = 0; i < n; ++i){
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

int main(void){
    float arr[N];
    for(size_t i = 0; i < N; ++i){
        float t = (float)i/N;
        arr[i] = sinf(2 * PI * t * 1) + 3 * sinf(2 * PI * t * 4);
    }

    float freqs[N];

    for(size_t f = 0; f < N; ++f){
        freqs[f] = 0;

        for(size_t j = 0; j < N; ++j){
            float t = (float)j/N;
            freqs[f] += arr[j] * sinf(2 * PI * t * f);
        }
    }





    dump_arr(freqs, N);
    return 0;
}


