#include <vector>
#include <unordered_set>
using namespace std;

// Solution 1: HashSet for each row, column, and 3x3 block
// - rows[i], cols[j], blocks[b] record the digits already seen
// - block index b = (i / 3) * 3 + (j / 3) maps each cell to one of 9 blocks
// - if a digit already exists in its row, column, or block, the board is invalid
// Time Complexity: O(1) - the board is fixed at 9x9 (81 cells); O(n^2) for n x n
// Space Complexity: O(1) - at most 81 digits stored; O(n^2) for n x n
bool isValidSudoku(vector<vector<char>>& board) {
    vector<unordered_set<char>> rows(9);
    vector<unordered_set<char>> cols(9);
    vector<unordered_set<char>> blocks(9);

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int b = (i / 3) * 3 + (j / 3);

            if (board[i][j] == '.') {
                continue;
            }

            if (rows[i].count(board[i][j]) || cols[j].count(board[i][j]) || blocks[b].count(board[i][j])) {
                return false;
            }

            rows[i].insert(board[i][j]);
            cols[j].insert(board[i][j]);
            blocks[b].insert(board[i][j]);
        }
    }
    return true;
}

// Solution 2: Bitmask
// - each row/column/block uses one int as a bitmask
// - bit d of the mask is 1 if digit (d + 1) has already appeared
// - checking and setting a digit are single bitwise operations (no hashing)
// Time Complexity: O(1) - the board is fixed at 9x9; O(n^2) for n x n
// Space Complexity: O(1) - 27 integers; O(n) for n x n
bool isValidSudokuWithBitmask(vector<vector<char>>& board) {
    vector<int> rows(9, 0);
    vector<int> cols(9, 0);
    vector<int> blocks(9, 0);

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == '.') {
                continue;
            }

            int b = (i / 3) * 3 + (j / 3);
            int bit = 1 << (board[i][j] - '1');  // '1' -> bit 0, '9' -> bit 8

            if ((rows[i] & bit) || (cols[j] & bit) || (blocks[b] & bit)) {
                return false;
            }

            rows[i] |= bit;
            cols[j] |= bit;
            blocks[b] |= bit;
        }
    }
    return true;
}