<h1 align="center">Needleman-Wunsch Algorithm in C</h1>
<p align="center">Global sequence alignment using dynamic programming</p>

### About the project
The Needleman-Wunsch algorithm (1970) aligns two sequences, such as DNA, RNA or protein, from end to end and finds the best alignment for a chosen scoring scheme. This is an implementation in C.

### How it works
1. **Initialize:** fill the first row and column with gap penalties.
2. **Fill the matrix:** each cell takes the best of the diagonal, up or left move.
   `F(i,j) = max{ F(i-1,j-1) + s, F(i-1,j) + gap, F(i,j-1) + gap }`
3. **Traceback:** walk from the bottom-right cell to the top-left to build the alignment.
Here `s` is the match or mismatch score and `gap` is the gap penalty. Time and space complexity are O(m × n).

### Languages and Tools
<p align="left">
<img alt="C" width="40" height="40" src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/c/c-original.svg"/>
<img alt="VS Code" width="40" height="40" src="https://cdn.jsdelivr.net/gh/devicons/devicon/icons/vscode/vscode-original.svg"/>
</p>

### How to run
```bash
gcc needleman_wunsch.c -o needleman_wunsch
./needleman_wunsch
```

On Windows, run `needleman_wunsch.exe` instead. Then type the two sequences when asked.

### Scoring scheme
| Match | Mismatch | Gap |
|---|---|---|
| +1 | -1 | -1 |
Each sequence can be up to 99 characters, without spaces. Comparison is case-sensitive. If several alignments share the best score, one is shown.

### Sample output
```text
Enter first sequence: GATTACA
Enter second sequence: GCATGCU

SCORING MATRIX

         -  |  G  |  C  |  A  |  T  |  G  |  C  |  U  |
  -   |  0* | -1  | -2  | -3  | -4  | -5  | -6  | -7  |
  G   | -1  |  1* |  0* | -1  | -2  | -3  | -4  | -5  |
  A   | -2  |  0  |  0  |  1* |  0  | -1  | -2  | -3  |
  T   | -3  | -1  | -1  |  0* |  2  |  1  |  0  | -1  |
  T   | -4  | -2  | -2  | -1  |  1* |  1  |  0  | -1  |
  A   | -5  | -3  | -3  | -1  |  0  |  0* |  0  | -1  |
  C   | -6  | -4  | -2  | -2  | -1  | -1  |  1* |  0  |
  A   | -7  | -5  | -3  | -1  | -2  | -2  |  0  |  0* |

OPTIMAL ALIGNMENT
G-ATTACA
GCA-TGCU

Optimal Score = 0

* = Traceback path
Match = +1, Mismatch = -1, Gap = -1
```

### Author

**Kanika**, M.Sc. Systems and Computational Biology, University of Hyderabad
