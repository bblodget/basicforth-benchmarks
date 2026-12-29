// The scoreboard's programs in C, step for step like the Forth versions.
// usage: bench NAME REPS      prints the answer and the time in ms per run
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef long cell;

static cell seed;
static cell rnd(void) { return seed = (seed * 1309 + 13849) & 65535; }

static cell fib(cell n) { return n < 2 ? 1 : fib(n - 1) + fib(n - 2); }

static cell fact(cell n) { return n > 1 ? fact(n - 1) * n : 1; }

#define FLAGS 8190
static char flags[FLAGS];
static cell primes(void) {
    cell count = 0;
    memset(flags, 1, FLAGS);
    for (cell i = 0; i < FLAGS; i++)
        if (flags[i]) {
            cell prime = i + i + 3;
            for (cell k = i + prime; k < FLAGS; k += prime) flags[k] = 0;
            count++;
        }
    return count;
}

#define ROW 100
static cell a[ROW][ROW], b[ROW][ROW], r[ROW][ROW];
static void fill(cell m[ROW][ROW]) {
    for (cell i = 0; i < ROW; i++)
        for (cell j = 0; j < ROW; j++) m[i][j] = rnd() % 120 - 60;
}
static void matrix(void) {
    seed = 74755;
    fill(a);
    fill(b);
    for (cell i = 0; i < ROW; i++)
        for (cell j = 0; j < ROW; j++) {
            cell sum = 0;
            for (cell k = 0; k < ROW; k++) sum += a[i][k] * b[k][j];
            r[i][j] = sum;
        }
}

#define ELEMENTS 6000
static cell list[ELEMENTS];
static void bubble(void) {
    seed = 74755;
    for (cell i = 0; i < ELEMENTS; i++) list[i] = rnd();
    for (cell i = 1; i < ELEMENTS; i++)
        for (cell j = 0; j < ELEMENTS - i; j++)
            if (list[j + 1] > list[j]) {
                cell t = list[j];
                list[j] = list[j + 1];
                list[j + 1] = t;
            }
}

static cell checksum(cell *p, cell n) {
    cell c = 0;
    while (n--) c = (c * 31 + *p++) & 1048575;
    return c;
}

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

int main(int argc, char **argv) {
    const char *name = argv[1];
    long reps = atol(argv[2]);
    volatile cell in, out = 0;   // so the compiler can't skip the work
    double start = now();
    if (!strcmp(name, "fib")) { in = 34; for (long i = 0; i < reps; i++) out = fib(in); }
    if (!strcmp(name, "fact")) { in = 20; for (long i = 0; i < reps; i++) out = fact(in); }
    if (!strcmp(name, "sieve")) for (long i = 0; i < reps; i++) out = primes();
    if (!strcmp(name, "matrix")) for (long i = 0; i < reps; i++) { matrix(); out = r[i % ROW][0]; }
    if (!strcmp(name, "bubble")) for (long i = 0; i < reps; i++) { bubble(); out = list[i % ROW]; }
    double took = now() - start;
    if (!strcmp(name, "matrix")) out = checksum(&r[0][0], ROW * ROW);
    if (!strcmp(name, "bubble")) out = checksum(list, ELEMENTS);
    printf("%ld %.9f\n", (long)out, took / reps);
}
