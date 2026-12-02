#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

double mean(const int *a, size_t n) {
    double sum = 0;
    for (size_t i=0; i<n; i++) sum += a[i];
    return sum/n;
}
void sort(int *a, size_t n) {
    for (size_t i=1; i<n; i++) {
        int key=a[i]; size_t j=i;
        while (j && a[j-1]>key) { a[j]=a[j-1]; j--; }
        a[j]=key;
    }
}
double median(const int *a, size_t n) {
    return n%2 ? a[n/2] : ((double)a[n/2-1]+a[n/2])/2;
}
void mode(const int *a, size_t n) {
    size_t best=0;
    for (size_t i=0,j; i<n; i=j) {
        for (j=i+1; j<n && a[j]==a[i]; j++) {}
        if (j-i>best) best=j-i;
    }
    printf("Mode: ");
    int first=1;
    for (size_t i=0,j; i<n; i=j) {
        for (j=i+1; j<n && a[j]==a[i]; j++) {}
        if (j-i==best) { printf("%s%d",first?"":", ",a[i]); first=0; }
    }
    puts("");
}
int main(int argc, char **argv) {
    if (argc<2) { fprintf(stderr,"Provide integers as arguments.\n"); return 1; }
    size_t n=(size_t)argc-1;
    int *a=malloc(n*sizeof *a);
    if (!a) return 1;
    for (size_t i=0; i<n; i++) {
        char *end; errno=0; long v=strtol(argv[i+1],&end,10);
        if (errno || end==argv[i+1] || *end || v<INT_MIN || v>INT_MAX) {
            fprintf(stderr,"Invalid integer\n"); free(a); return 1;
        }
        a[i]=(int)v;
    }
    sort(a,n);
    printf("Mean: %.2f\nMedian: %.2f\n",mean(a,n),median(a,n));
    mode(a,n); free(a); return 0;
}
