// The same steps as bubble.fs, which is based on Gforth's bubble sort benchmark:
// see there for who wrote it.

#include <stdio.h>

long last = 74755, numbers[6000];

long shuffle() { return last = (last * 1309 + 13849) & 65535; }

void bubble() {
    for (long i = 1; i < 6000; i++)
        for (long j = 0; j < 6000 - i; j++)
            if (numbers[j + 1] > numbers[j]) {
                long t = numbers[j];
                numbers[j] = numbers[j + 1];
                numbers[j + 1] = t;
            }
}

int main() {
    for (int sort = 0; sort < 5; sort++) {
        for (long i = 0; i < 6000; i++) numbers[i] = shuffle();
        bubble();
    }
    printf("%ld %ld %ld\n", numbers[0], numbers[3000], numbers[5999]);
}
