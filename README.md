# Matrix Multiplication Parallelism

Compares single-threaded and multithreaded (pthreads) matrix multiplication in C. Written for TCES 420, project 2.

Both programs fill two 3000x3000 integer matrices with random values from 0 to 100, multiply them, and print the elapsed time. Only the multiplication is timed (plus thread creation and joining in the threaded version).

## Files

- `matrix.c`: multithreaded version; each thread computes its own block of rows
- `singlethreadmatrix.c`: single-threaded baseline
- `results.m`: MATLAB script with the recorded timings that plots relative speedup
- `makefile`: builds both programs

## Build and run

Requires GCC with pthreads and Make (Linux, WSL, or MSYS2 on Windows).

```sh
make                    # build both programs
./singlethreadmatrix    # run the baseline
./matrix                # run the threaded version
make clean              # remove build output
```

If linking fails with undefined `pthread` references, use `make CC="gcc -pthread"`.

## Configuration

Edit the constants at the top of the source files, then rebuild:

- `MATRIX_SIZE` (default 3000): set in both files; keep them equal for a fair comparison
- `THREAD_COUNT` (default 16): set in `matrix.c`; must be at least 2 and no more than `MATRIX_SIZE`

## Results

Mean of three runs on 3000x3000 matrices, from `results.m`:

| Threads | Time (s) | Speedup |
|--------:|---------:|--------:|
| 1 | 80.41 | 1.00x |
| 2 | 41.25 | 1.95x |
| 4 | 22.83 | 3.52x |
| 8 | 12.96 | 6.21x |
| 16 | 10.88 | 7.39x |

## License

MIT. See [LICENSE](LICENSE).
