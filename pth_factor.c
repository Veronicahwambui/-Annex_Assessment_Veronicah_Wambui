#include <stdio.h>
#include <stdlib.h>

int cmp_long(const void *a, const void *b) {
    long x = *(long *)a;
    long y = *(long *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

long pthFactor(long n, long p) {
    long *factors = NULL;
    int count = 0;
    int capacity = 1024;
    factors = (long *)malloc(capacity * sizeof(long));

    for (long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            if (count + 2 > capacity) {
                capacity *= 2;
                factors = (long *)realloc(factors, capacity * sizeof(long));
            }
            factors[count++] = i;
            if (i != n / i) {
                factors[count++] = n / i;
            }
        }
    }

    qsort(factors, count, sizeof(long), cmp_long);

    long result = (p <= (long)count) ? factors[p - 1] : 0;
    free(factors);
    return result;
}

int main() {
    long n, p;
    scanf("%ld %ld", &n, &p);
    printf("%ld\n", pthFactor(n, p));
    return 0;
}
