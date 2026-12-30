# BasicForth benchmarks

The programs behind the video "BasicForth Optimized: Faster
Than C?", so that you can check the numbers yourself.
[BasicForth](https://github.com/bblodget/BasicForth) is a
Forth for x86-64 and ARM64 Linux, written in assembly.

## Run them

    race/run          one bubble sort: Python, C, BasicForth
    programs/run      five programs in all three

Both run one thing at a time, check every answer, and show
the median of five. `programs/run 5 fib` runs just one of
the five programs. Choose other compilers like this:

    PYTHON=python3.15 CC="gcc clang-20" race/run

You need `basicforth`, `python3` and `gcc`. `programs/run`
also needs four benchmark files that come with Gforth. The
results here used the ones from Gforth 0.7.3. On Ubuntu,
`sudo apt install gforth` puts them where the script looks.
Debian 13 and Raspberry Pi OS 13 have no such package, but
you can get the files without installing anything:

    wget https://ftp.gnu.org/gnu/gforth/gforth-0.7.3.tar.gz
    tar xzf gforth-0.7.3.tar.gz
    GFORTH_FILES=gforth-0.7.3 programs/run

The files from Gforth 1.0 work too. Its sieve is written a
little differently, so its time can differ: see "Where code
lands in memory matters" below.

## Results, 2026-12-28

How BasicForth v0.32.0 did against each. "C" is GCC with its
optimizer off (`-O0`) and on (`-O2`).

**Laptop, x86-64.** GCC 11.4, Python 3.15.3.

| Program     | C, optimizer off | C, optimized | Python     |
|-------------|------------------|--------------|------------|
| matrix      | 2.9× faster      | level        | 88× faster |
| bubble sort | 1.9× faster      | 1.1× slower  | 54× faster |
| sieve       | 1.7× faster      | 1.1× slower  | 63× faster |
| factorial   | 1.6× faster      | 4.7× slower  | 29× faster |
| fib         | 1.2× faster      | 3.7× slower  | 20× faster |

**Raspberry Pi 400, ARM64.** GCC 14.2, Python 3.13.5.

| Program     | C, optimizer off | C, optimized | Python      |
|-------------|------------------|--------------|-------------|
| matrix      | 4.1× faster      | 1.2× slower  | 100× faster |
| sieve       | 2.8× faster      | 1.1× slower  | 45× faster  |
| bubble sort | 2.2× faster      | 1.1× slower  | 51× faster  |
| factorial   | 1.2× faster      | 3.0× slower  | 35× faster  |
| fib         | 1.1× faster      | 2.0× slower  | 33× faster  |

All the times are in `results/`, with `-O3` as well. The
Pi's race is the median of three, not five.

## What to know about them

- **Your compiler matters.** With GCC 12 or 13 at `-O2` on
  the laptop, C is 1.4× faster than BasicForth on matrix,
  where GCC 11 is level, and nearly 3× faster on factorial
  and fib, where GCC 11 is 4.7× and 3.7×. GCC 11 at `-O3` is
  1.4× faster on matrix too.
- **GCC 12 and 13 are slow on this bubble sort** at `-O2` on
  x86-64, and so is GCC 11 at `-O3`: about five times slower
  than GCC 11 at `-O2`, and four times slower than
  BasicForth. They do the swap as one 16-byte load and
  store. Add `-fno-tree-slp-vectorize` and the time comes
  back. GCC 14 on the Pi doesn't have the problem.
- **Clang makes faster code** than GCC 11 for some of these.
  On the laptop, Clang 20 at `-O2` is 2× faster than
  BasicForth on matrix and 1.4× on bubble sort. BasicForth
  is still faster than Clang at `-O0` on all five.
- **The race times the whole program.** BasicForth's time has
  compiling the source in it. For C, "build and run" is the
  same thing: 0.078 s for GCC and 0.103 s for Clang, against
  0.056 s for BasicForth.
- **Your Python matters too.** Python 3.10 took 1.2 to 2.3
  times as long as the 3.15 in the table.
- **Where code lands in memory matters.** On the laptop,
  BasicForth's bubble sort takes from 11.5 to 14 ms when
  the same code is moved, and the sieve from 0.0082 to
  0.0093 ms. A difference of 10 or 20% there says little.
- **These are small programs.** They say how fast loops, calls
  and memory are, not how fast a large program would be.

## The chess and Mandelbrot programs

The video also mentions a chess program and a Mandelbrot
program. Those figures compare BasicForth with its own
earlier versions, not with C or Python, so the programs are
not here. They are timed by
[BasicForth's own benchmark suite](https://github.com/bblodget/BasicForth/tree/main/tests/bench).

- Mandelbrot is `mandel.fs` in that folder.
- The chess program is fcp, by Ian Osgood, from Anton Ertl's
  [appbench](https://www.complang.tuwien.ac.at/forth/appbench.zip).
  It has no license statement, so it is not copied there. It
  was changed to run on BasicForth, with no opening book and
  a stopped clock, so that every run searches the same
  positions.

## Credit

The Forth fib, sieve, matrix and bubble sort in `programs/`
are the benchmark files that come with
[Gforth](https://gforth.org). They are read from there, not
copied here.
Matrix runs at 100 by 100 instead of 200 by 200.
The matrix and bubble sort files say that they were gathered
by John Hennessy at Stanford and translated to Forth by Marty
Fraeman, Johns Hopkins University/Applied Physics Laboratory.

The bubble sort in `race/` is based on Gforth's, so the same
credit applies to it. Ours sorts five times and prints three
of the numbers. The C and Python versions follow the Forth
ones step by step. The factorial is our own.

## License

Copyright (C) 2026 Brandon Blodget. GNU General Public
License, version 3 or (at your option) any later version:
see `LICENSE`. `race/bubble.fs` is based on a file that comes
with Gforth, which is under the same license. The other
Gforth files are read from your copy of Gforth and are not
in this repository.
