# CSC 7 — Mastermind AI

A C++ Mastermind code-breaking AI for **CSC 7** (Dr. Mark E. Lehr). The program generates a random 4-digit code (digits 0–9) and uses a systematic AI to crack it, reporting how many guesses it took.

**Author:** Demetri Nicart  
**Based on:** CSC 7 Mastermind AI template by Dr. Mark E. Lehr

## How it works

The AI solves the code in three phases:

1. **Find digits** — Guess patterns like `0000`, `1111`, … to learn which digits appear in the code (and how often). Stops early once all 4 digits are known.
2. **Find positions** — Place each known digit in each unknown slot (using a filler digit elsewhere) and use right/wrong-place feedback to pin down order. Skips digits that don’t appear and auto-fills when only one placement remains.
3. **Return the solution** — Output the cracked 4-digit code.

Feedback from each guess uses the classic Mastermind rules:

- **RR** — right digit in the right place  
- **RW** — right digit in the wrong place  

## Build & run

Requires a C++ compiler (g++ or clang++).

```bash
g++ -o mastermind main.cpp
./mastermind
```

Example output:

```
Number of guesses using Linear Search = 12
4821=4821
```

## Project structure

| File       | Description                                      |
|------------|--------------------------------------------------|
| `main.cpp` | Full program: random code, AI solver, evaluation |

### Main functions

- `set()` — generates a random 4-digit code  
- `AI(rr, rw)` — produces the next guess from previous feedback  
- `eval(code, guess, rr, rw)` — scores a guess and returns whether to keep guessing  

## Course

CSC 7 — Riverside City College / Dr. Mark E. Lehr
