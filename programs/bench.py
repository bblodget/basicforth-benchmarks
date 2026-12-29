# The scoreboard's programs in Python, step for step like the Forth versions.
# usage: python3 bench.py NAME REPS    prints the answer and ms per run
import sys
import time

seed = 0


def rnd():
    global seed
    seed = (seed * 1309 + 13849) & 65535
    return seed


def fib(n):
    return 1 if n < 2 else fib(n - 1) + fib(n - 2)


def fact(n):
    return fact(n - 1) * n if n > 1 else 1


def primes():
    size = 8190
    flags = bytearray(b"\1") * size
    count = 0
    for i in range(size):
        if flags[i]:
            prime = i + i + 3
            for k in range(i + prime, size, prime):
                flags[k] = 0
            count += 1
    return count


def matrix():
    global seed
    seed = 74755
    n = 100
    a = [[rnd() % 120 - 60 for _ in range(n)] for _ in range(n)]
    b = [[rnd() % 120 - 60 for _ in range(n)] for _ in range(n)]
    r = [[0] * n for _ in range(n)]
    for i in range(n):
        row = a[i]
        for j in range(n):
            total = 0
            for k in range(n):
                total += row[k] * b[k][j]
            r[i][j] = total
    return [x for row in r for x in row]


def bubble():
    global seed
    seed = 74755
    n = 6000
    items = [rnd() for _ in range(n)]
    for i in range(1, n):
        for j in range(n - i):
            if items[j + 1] > items[j]:
                items[j], items[j + 1] = items[j + 1], items[j]
    return items


def checksum(items):
    c = 0
    for x in items:
        c = (c * 31 + x) & 1048575
    return c


RUN = {"fib": lambda: fib(34), "fact": lambda: fact(20), "sieve": primes, "matrix": matrix, "bubble": bubble}

name, reps = sys.argv[1], int(sys.argv[2])
work = RUN[name]
start = time.perf_counter()
for _ in range(reps):
    out = work()
took = time.perf_counter() - start
print(checksum(out) if isinstance(out, list) else out, f"{took * 1e3 / reps:.9f}")
