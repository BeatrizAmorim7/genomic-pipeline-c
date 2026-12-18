# Genomic Data Pipeline in C

Two Linux programs that process DNA sequences from many patients. `converter` transcribes each sequence into mRNA and counts the bases, and `aggregator` adds up the counts for all patients. Built with Linux system calls only, with two optimisations whose effect on run time was measured.

Developed for the *Software Platforms* course (MSc in Biomedical Engineering, University of Minho, 2024/2025).

## How it works

1. `converter` reads one DNA sequence per patient and transcribes it into mRNA (A→U, T→A, C→G, G→C), counting each base.
2. The patients can be split across several child processes created with `fork()`.
3. Each patient's counts go to `aggregator` either through one binary file per patient or through a named pipe (FIFO).
4. `aggregator` adds up the counts and writes `estatisticas.txt`.

## Highlights

- File and process handling with system calls (`open`, `read`, `write`, `lseek`, `fork`, `wait`, `mkfifo`).
- Two optimisations that can be turned on separately: process parallelism and a FIFO instead of temporary files.
- Input validation, such as checking that the sequence size and number of patients match the file.
- A script that runs every configuration and times it.

## Results

100 patients with 200,000 bases each.

| Parallelism (4 processes) | FIFO | Time (s) | Patients / s |
|:---:|:---:|---:|---:|
| ✗ | ✗ | 0.740 | 135 |
| ✓ | ✗ | 0.343 | 292 |
| ✗ | ✓ | 0.618 | 162 |
| ✓ | ✓ | 0.353 | 283 |

Patients / s = 100 patients ÷ time.

Parallelism had the biggest effect, halving the run time. The best results came with 2 to 4 processes, and more processes made it slightly slower because of the cost of managing them. The FIFO helps less, because the bottleneck is processing the sequences, not reading and writing files.

## Run

Requires Linux (or WSL on Windows) and `gcc`.

```bash
make                                   # builds converter and aggregator
make -C data                           # builds the data generator
./data/gen_data 200000 100 dna_100.txt # 100 patients, 200,000 bases each

# Binary files
./converter dna_100.txt 200000 100 4 binary
./aggregator 100 binary
cat estatisticas.txt

# FIFO (aggregator waits for converter)
./aggregator 100 fifo & ./converter dna_100.txt 200000 100 4 fifo

# All configurations, timed
./benchmark.sh
```

The generator uses a fixed seed, so these arguments always create the same `dna_100.txt` used for the results above.

## Structure

```
converter.c, converter_functions.c, main_c.c        transcription, counting and parallelism
aggregator.c, aggregator_functions.c, main_a.c      reading results and adding them up
data/                                               data generator (provided by the course)
benchmark.sh                                        runs and times every configuration
```
