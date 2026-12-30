\ Based on bubble.fs, one of the benchmark files that come with Gforth.
\ That file says it is part of the programs gathered by John Hennessy for the
\ MIPS project at Stanford, translated to Forth by Marty Fraeman, Johns Hopkins
\ University/Applied Physics Laboratory.

variable last   74755 last !
create numbers  6000 cells allot

: shuffle ( -- n )  last @ 1309 * 13849 + 65535 and  dup last ! ;
: scramble  6000 0 do  shuffle  numbers i cells + !  loop ;

: bubble
    6000 1 do
        numbers  6000 i - cells  bounds do
            i 2@ > if  i 2@ swap i 2!  then
        1 cells +loop
    loop ;

: sorts  5 0 do  scramble bubble  loop ;
sorts
numbers @ .  numbers 3000 cells + @ .  numbers 5999 cells + @ . cr
0 bye-code
