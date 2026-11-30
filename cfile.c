#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

extern void asmvecdist(int n, double* x1, double* x2, double* y1, double* y2, double* z);

void cvecdist(int n, double* x1, double* x2, double* y1, double* y2, double* z) {
    for(int i = 0; i < n; i++) {
        double x = x2[i] - x1[i];
        double y = y2[i] - y1[i];

        z[i] = sqrt((x * x) + (y * y));
    }
}

void fillArray(int n, double* x1, double* x2, double* y1, double* y2) {
    for (int i = 0; i < n; i++) {
        x1[i] = 1.0 + ((double)rand() / RAND_MAX) * 9.0;
        x2[i] = 1.0 + ((double)rand() / RAND_MAX) * 9.0;
        y1[i] = 1.0 + ((double)rand() / RAND_MAX) * 9.0;
        y2[i] = 1.0 + ((double)rand() / RAND_MAX) * 9.0;
    }
}

long long fastExp(int e) {
    if (e == 0) 
        return 1;
    
    long long half = fastExp(e / 2);

    if(e % 2 == 0)    
        return half * half;
    else
        return 2 * half * half;
}

void compareZ(int n, double* asmZ, double* cZ) {
    for(int j = 0; j < n; j++) {
        if(fabs(asmZ[j] - cZ[j]) > 1e-9) {  
            printf("One output is incorrect\n");
            return;
        }
    }
    printf("All outputs are correct\n");
}

void freeMemory(double* x1, double* x2, double* y1, double* y2, double* asmZ, double* cZ, double* asmTime, double* cTime) {
    free(x1);
    free(x2);
    free(y1);
    free(y2);
    free(asmZ);
    free(cZ);
    free(asmTime);
    free(cTime);
}

int main() {
    bool valid = false;
    int e;

    int readEntry;
    printf("Enter e (n = 2^e): ");
    do {
        readEntry = scanf("%d", &e);
        getchar();

        if (readEntry != 1 || e <= 0 || e > 30) {
            printf("Please Enter a Positive Number less than or equal to 30: ");
        }

        else {
            valid = true;
        }

    } while (readEntry != 1 || valid != true);

    long long n = fastExp(e);

    printf("\nInput:\n");
    printf("n:  \t%lld\n", n);

    srand(time(NULL));

    double* x1 = (double*)malloc(n*sizeof(double));
    double* x2 = (double*)malloc(n*sizeof(double));
    double* y1 = (double*)malloc(n*sizeof(double));
    double* y2 = (double*)malloc(n*sizeof(double));

    double* asmZ = (double*)malloc(n*sizeof(double));
    double* cZ = (double*)malloc(n*sizeof(double));

    double* asmTime = (double*)malloc(30*sizeof(double));
    double* cTime = (double*)malloc(30*sizeof(double));

    if(x1 == NULL || x2 == NULL || y1 == NULL || y2 == NULL || asmZ == NULL || cZ == NULL || asmTime == NULL || cTime == NULL) {
        printf("Memory allocation failed");
        freeMemory(x1, x2, y1, y2, asmZ, cZ, asmTime, cTime);
        return 1;
    }

    fillArray(n, x1, x2, y1, y2);

    printf("X1: ");
    for(int j = 0; j < n && j < 10; j++) 
        printf("\t %.10g ", x1[j]);
    printf("\n");

    printf("X2: ");
    for(int j = 0; j < n && j < 10; j++) 
        printf("\t %.10g ", x2[j]);
    printf("\n");

    printf("Y1: ");
    for(int j = 0; j < n && j < 10; j++) 
        printf("\t %.10g ", y1[j]);
    printf("\n");

    printf("Y2: ");
    for(int j = 0; j < n && j < 10; j++) 
        printf("\t %.10g ", y2[j]);
    printf("\n");

    clock_t start; 
    clock_t end; 

    for(int i = 0; i < 30; i++) {

        start = clock(); 
        
        asmvecdist(n, x1, x2, y1, y2, asmZ);

        end = clock(); 

        printf("\nIteration %d:", i + 1);

        asmTime[i] = (double)(end - start) / CLOCKS_PER_SEC;
        printf("\n");
        printf("x86-64 Time: \t%.5lf \bs\n", asmTime[i]); 

        start = clock();

        cvecdist(n, x1, x2, y1, y2, cZ);

        end = clock(); 

        cTime[i] = (double)(end - start) / CLOCKS_PER_SEC;

        printf("C Time: \t%.5lf \bs\n", cTime[i]); 

        printf("\n=========================");
    }

    double asmAvg = 0.0;
    double cAvg = 0.0;

    for(int i = 0; i < 30; i++) {
        asmAvg += asmTime[i];
        cAvg += cTime[i];
    }

    asmAvg = asmAvg / 30;
    cAvg = cAvg / 30;

    printf("\n");

    printf("x86-64 Output:");
    for(int j = 0; j < n && j < 10; j++)
        printf("\t %.10g ", asmZ[j]);

    printf("\n");

    printf("C Output: ");
    for(int j = 0; j < n && j < 10; j++)
        printf("\t %.10g ", cZ[j]);
    
    printf("\n");

    printf("\nCorrectness Check: ");
    compareZ(n, asmZ, cZ);
    printf("\n========================================");
    printf("\n");
    printf("Average Time (x86-64): \t%.5lf seconds\n", asmAvg);
    printf("Average Time (C): \t%.5lf seconds\n", cAvg);

    freeMemory(x1, x2, y1, y2, asmZ, cZ, asmTime, cTime);

    return 0;
}