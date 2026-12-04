#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#define RUNS 20

extern void asmain(long long n, float* A, float* B, float* sdot);

void dot_c(long long n, const float* A, const float* B, float* sdot)
{
    float sum = 0.0f;
    for (long long i = 0; i < n; i++)
        sum += A[i] * B[i];
    *sdot = sum;
}

static double now_ms(void)
{
    LARGE_INTEGER f, t;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * 1000.0 / (double)f.QuadPart;
}

int main(void)
{
    int exps[] = { 20, 24, 30 };

    for (int t = 0; t < 3; t++) {
        long long n = 1LL << exps[t];

        float* A = (float*)malloc((size_t)n * sizeof(float));
        float* B = (float*)malloc((size_t)n * sizeof(float));
        if (!A || !B) {
            printf("Allocation failed for n = 2^%d\n", exps[t]);
            return 1;
        }

        srand(1);
        for (long long i = 0; i < n; i++) {
            A[i] = (float)rand() / RAND_MAX;
            B[i] = (float)rand() / RAND_MAX;
        }

        float sdot_c = 0.0f, sdot_asm = 0.0f;
        double total_c = 0.0, total_asm = 0.0;

        for (int r = 0; r < RUNS; r++) {
            /* time the C kernel only */
            double s = now_ms();
            dot_c(n, A, B, &sdot_c);
            total_c += now_ms() - s;

            /* time the x86-64 kernel only */
            s = now_ms();
            asmain(n, A, B, &sdot_asm);
            total_asm += now_ms() - s;
        }

        int ok = fabsf(sdot_c - sdot_asm) <= 1e-5f * fabsf(sdot_c);

        printf("n = %lld (2^%d)\n", n, exps[t]);
        printf("  [C]      sdot = %f   avg time = %.4f ms\n", sdot_c, total_c / RUNS);
        printf("  [x86-64] sdot = %f   avg time = %.4f ms\n", sdot_asm, total_asm / RUNS);
        printf("  [x86-64] correctness check vs C: %s\n\n", ok ? "PASS" : "FAIL");

        free(A);
        free(B);
    }
    return 0;
}