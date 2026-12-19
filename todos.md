# Plan for future
- Return results from functions
- Refactor functions
- Make functions accept number of 2 parasites we want to find
- Divide calculations in pieces to perform them in parallel (?)
- Use GPU????

# Obstacles to overcome
- [DONE] in 64 bits, we hit the wall just after finding all 18 digit numbers. We will use GMP
    references:
    * https://gmplib.org/manual/Integer-Arithmetic.html
    * https://home.cs.colorado.edu/~srirams/courses/csci2824-spr14/gmpTutorial.html
- When we run the program, after finding 36 digit, we get "corrupted size vs. prev_size" error.
    * My assumption is that it is coming from memory allocation mechanism that gmp uses, need to debug.

# Idk, some notes for myself

