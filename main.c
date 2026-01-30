#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "raylib.h"
#include <complex.h>
#include <assert.h>

typedef struct Frame{
    float left;
    float right;
} Frame;

#define N 256
float in[N];
float complex out[N];
float maxAmp;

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
        float complex v = cexp(-2*I*PI*t)*out[k + n/2];
        float complex e = out[k];
        out[k] = e + v;
        out[k + n/2] = e - v;
    }
}

float amp(float complex x){
    float c = crealf(x);
    float s = cimagf(x);
    if(c > s) return c;
    else return s;
}

void callback(void *bufferData, unsigned int frames){
    if(frames < N) return;

    Frame *frameData = bufferData;

    for(size_t i = 0; i < frames; ++i){
        in[i] = frameData[i].left;
    }

    fft(in, 1, out, N);

    maxAmp = 0;
    for(size_t i = 0; i < frames; ++i){
        float a = amp(out[i]);
        if (a > maxAmp){
            maxAmp = a;
        }
    }
}

int main(int argc, char **argv){
    printf("Hello, World\n");

    const int screenWidth = 800;
    const int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "My Window");
    SetTargetFPS(60);
    
    InitAudioDevice();
    Music music = LoadMusicStream("Imagine Dragons - Believer.ogg");
    
    PlayMusicStream(music);
    SetMusicVolume(music, 0.5f);
    AttachAudioStreamProcessor(music.stream, callback);

    while(!WindowShouldClose()){
        UpdateMusicStream(music);
        int w = GetRenderWidth();
        int h = GetRenderHeight();
        BeginDrawing();
        const float cellWidth = (float)w / N;
        const float cellMaxWidth = 300;
        ClearBackground(CLITERAL(Color){0x18, 0x18, 0x18, 0xFF});
        for(size_t i = 0; i < N; ++i){
            float t = amp(out[i]);
            DrawRectangle(i * cellWidth, h/2 - h/2*t, cellWidth, h*t / 2, RED);
        }
        EndDrawing();
    }
}
