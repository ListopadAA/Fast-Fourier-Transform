#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

size_t cap = 1024;
size_t n = 0;
double *signal;
double *cosine;
double *sine;

#define PI2 (2*M_PI)


int fft(complex double* f, size_t sz) {
	if ( sz == 1 ) return 0;


	double complex* a = calloc(sz/2, sizeof(double complex));
	double complex* b = calloc(sz/2, sizeof(double complex));
	for(int i = 0; i < sz/2; i++) {
		a[i] = f[2*i];
		b[i] = f[2*i+1];
	}
	fft(a, sz/2);
	fft(b, sz/2);
	double complex w = 1.0;
	double complex wk = cexp(-PI2* I / sz);
	for(int i = 0; i < sz/2; i++ ) {
		f[i] = a[i] + w * b[i];
		f[i+sz/2] = a[i] - w * b[i];
		w *= wk;
	}
	free(a);
	free(b);
	return 0;
}


int pof2(int n) {
	int i = 0;
	while ( 1<<i <= n) i++;
	return 1<<(i-1);
}


int main() {
	double x;
	complex double* signal = calloc(cap, sizeof(complex double));
	while(scanf("%lf", &x) == 1) {
		if ( n >= cap ) signal = realloc(signal, sizeof(complex double)*(cap*=2));
		signal[n++] = x;
	}
	fprintf(stderr, "signal size: %lu, pof2: %d\n", n, pof2(n));
	fft(signal, pof2(n)); 
	for(int f = 0; f < pof2(n); f++ ) {
		printf("%lf\n", cabs(signal[f]));
	}
	free(signal);
}
