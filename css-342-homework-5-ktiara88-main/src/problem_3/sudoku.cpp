#include <set>
#include "sudoku.h"
#include <iostream>

Sudoku::~Sudoku() {
    delete[] challenge;
}

bool Sudoku::solve() {
    return solve (0,0);
}

bool Sudoku::solve(size_t row, size_t col) {
    // if we were able to go through every row without running into complications, then we have solved the board
    if (row == 9) {
        return true;
    }
    // if we are at the last column of some row, then recursively solve for the next row, starting from the first column
    // of that row
    if (col == 9) {
        return solve (row + 1, 0);
    }
    // if a space is already filled with a number, recursively solve for the next space in the row
    if (*challenge_board(row,col) != 0) {
        return solve (row, col + 1);
    }
    // if a space is not filled with a predetermined number, (such that the number is 0), then we will try to solve for it
    if (*challenge_board(row,col) == 0) {
        // create three sets: candidates will ultimately only store the valid candidates for a selected space, but will
        // initially only hold the candidates based on the space's row. Column and three by three candidates will store
        // the valid candidates based on the space's column and 3 by 3.
        std::set <int> candidates {1, 2, 3, 4, 5, 6, 7, 8, 9};
        std::set <int> column_candidates {1, 2, 3, 4, 5, 6, 7, 8, 9};
        std::set <int> three_by_three_candidates {1, 2, 3, 4, 5, 6, 7, 8, 9};

        // going through the row and columns
        for (int i = 0; i < 9; i++) {
            // this if statement ensures that if the space is filled with a number, that we didn't run into duplicates.
            // Therefore, if the space is filled, and we couldn't find the number to erase in the set, then that means
            // there is a duplicate in the row, and we have an invalid board. We will then return false.
            // Otherwise, we will still erase the candidate from the set. Do the same thing with the column.
            if (*challenge_board (row, i) != 0 && candidates.erase (*challenge_board(row, i)) == 0) {
                return false;
            }
            if (*challenge_board (i, col) != 0 && column_candidates.erase (*challenge_board(i, col)) == 0) {
                return false;
            }
        }

        // finding the top left corner of the space's 3x3 by using modulus since the row and column number of every top
        // left corner is either 0, 3, or 6. (Where 3 and 6 are multiples of 3)
        int rowCorner;
        if (row < 3) {
            rowCorner = 0;
        } else {
            rowCorner = row - (row % 3);
        }
        int rowColumn;
        if (col < 3) {
            rowColumn = 0;
        } else {
            rowColumn = col - (col % 3);
        }

        // after finding the top left corner of the space's 3x3, go through the 3x3, and erase candidates. If we run
        // into a duplicates, return false.
        for (int i = rowCorner; i < rowCorner + 3; i++) {
            for (int j = rowColumn; j < rowColumn + 3; j++) {
               if (*challenge_board (i, j) != 0 && three_by_three_candidates.erase(*challenge_board(i, j)) == 0) {
                   return false;
               }
            }
        }
        // once we have filled the sets for candidates, merge them into the main candidates set
        column_candidates.merge (candidates);
        three_by_three_candidates.merge (candidates);

        // use a for loop to go through all the candidates in the set, setting the space to a value of the set, checking
        // if it returns true by going to the next space and recursively calling the function (and if it does, return
        // true), else reset the space's value to be 0 so that we can backtrack
        for (std::set<int>::iterator it = candidates.begin(); it != candidates.end(); it++) {
            set_board_val(row, col, *it);
            if (solve(row, col + 1)) {
                return true;
            }
            set_board_val(row, col, 0);
        }
    }
    // if we haven't gone through a case in which the board is solved, then return false
    return false;
}
