// CodeAlpha C++ Internship - Task 3: Sudoku Solver (backtracking)
// Build: g++ -std=c++17 -O2 task3_sudoku_solver.cpp -o sudoku
#include <array>
#include <iostream>
#include <string>
using namespace std;

using Grid = array<array<int, 9>, 9>;  // 0 = empty cell

void printGrid(const Grid& g) {
    for (int r = 0; r < 9; r++) {
        if (r % 3 == 0) cout << "+-------+-------+-------+\n";
        for (int c = 0; c < 9; c++) {
            if (c % 3 == 0) cout << "| ";
            cout << (g[r][c] ? char('0' + g[r][c]) : '.') << ' ';
        }
        cout << "|\n";
    }
    cout << "+-------+-------+-------+\n";
}

// Can number n be placed at (row, col) without breaking row / column / 3x3 rules?
bool isSafe(const Grid& g, int row, int col, int n) {
    for (int i = 0; i < 9; i++) {
        if (g[row][i] == n) return false;  // row
        if (g[i][col] == n) return false;  // column
    }
    int br = row / 3 * 3, bc = col / 3 * 3;
    for (int r = br; r < br + 3; r++)
        for (int c = bc; c < bc + 3; c++)
            if (g[r][c] == n) return false;  // 3x3 subgrid
    return true;
}

// Checks that the starting clues don't already contradict each other.
bool initialGridValid(Grid g) {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            int v = g[r][c];
            if (!v) continue;
            g[r][c] = 0;  // temporarily remove so we can test it against the rest
            bool ok = isSafe(g, r, c, v);
            g[r][c] = v;
            if (!ok) return false;
        }
    return true;
}

// Picks the empty cell with the fewest candidates (speeds up backtracking a lot).
bool findBestCell(const Grid& g, int& bestR, int& bestC) {
    int bestCount = 10;
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (g[r][c]) continue;
            int count = 0;
            for (int n = 1; n <= 9; n++) count += isSafe(g, r, c, n);
            if (count < bestCount) { bestCount = count; bestR = r; bestC = c; }
        }
    return bestCount != 10;  // false => no empty cells left
}

bool solve(Grid& g) {
    int r, c;
    if (!findBestCell(g, r, c)) return true;  // board full => solved
    for (int n = 1; n <= 9; n++) {
        if (isSafe(g, r, c, n)) {
            g[r][c] = n;                // try it
            if (solve(g)) return true;  // recurse
            g[r][c] = 0;                // dead end => backtrack
        }
    }
    return false;
}

bool readGrid(Grid& g) {
    cout << "Enter 9 rows of 9 characters. Use digits 1-9, and 0 or . for empty cells.\n";
    for (int r = 0; r < 9; r++) {
        string line;
        while (true) {
            cout << "Row " << r + 1 << ": ";
            if (!getline(cin, line)) return false;
            string clean;
            for (char ch : line) if (ch != ' ') clean += ch;
            bool ok = clean.size() == 9;
            for (char ch : clean) if (!(ch == '.' || (ch >= '0' && ch <= '9'))) ok = false;
            if (ok) {
                for (int c = 0; c < 9; c++) g[r][c] = clean[c] == '.' ? 0 : clean[c] - '0';
                break;
            }
            cout << "  Invalid row. Enter exactly 9 characters (digits, 0 or .).\n";
        }
    }
    return true;
}

int main() {
    Grid demo = {{{5, 3, 0, 0, 7, 0, 0, 0, 0}, {6, 0, 0, 1, 9, 5, 0, 0, 0}, {0, 9, 8, 0, 0, 0, 0, 6, 0},
                  {8, 0, 0, 0, 6, 0, 0, 0, 3}, {4, 0, 0, 8, 0, 3, 0, 0, 1}, {7, 0, 0, 0, 2, 0, 0, 0, 6},
                  {0, 6, 0, 0, 0, 0, 2, 8, 0}, {0, 0, 0, 4, 1, 9, 0, 0, 5}, {0, 0, 0, 0, 8, 0, 0, 7, 9}}};
    Grid g{};

    cout << "===== Sudoku Solver =====\n1. Enter my own puzzle\n2. Solve built-in demo puzzle\nChoose: ";
    string choice;
    getline(cin, choice);
    if (choice == "2") g = demo;
    else if (!readGrid(g)) return 0;

    cout << "\nPuzzle:\n";
    printGrid(g);

    if (!initialGridValid(g)) {
        cout << "\nThis puzzle breaks the Sudoku rules (duplicate number in a row, column or box).\n";
        return 1;
    }
    if (solve(g)) {
        cout << "\nSolution:\n";
        printGrid(g);
    } else {
        cout << "\nNo solution exists for this puzzle.\n";
        return 1;
    }
    return 0;
}
