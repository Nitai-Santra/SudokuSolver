#include<iostream>
#include<vector>
using namespace std;

bool isSafe(vector<string>& board, int row, int col, int n, char val) {
    //horizontal
    for (int j = 0; j < n; j++) {
        if (board[row][j] == val) return false;
    }
    //vertical
    for (int i = 0; i < n; i++) {
        if (board[i][col] == val) return false;
    }
    //3*3 box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;
    for (int i = startRow; i < startRow + 3; i++) {
        for (int j = startCol; j < startCol + 3; j++) {
            if (board[i][j] == val) return false;
        }
    }
    return true;
}
bool sudokuSolver(vector<string>& board, int row, int col, int n, vector<vector<string>>& ans) {
    if (row == n) {
        ans.push_back(board);
        return true; //  Stop after first solution
    }

    if (col == n) {
        return sudokuSolver(board, row + 1, 0, n, ans);
    }

    if (board[row][col] != '.') {
        return sudokuSolver(board, row, col + 1, n, ans);
    }

    for (int i = 1; i <= 9; i++) {
        char ch = '0' + i;
        if (isSafe(board, row, col, n, ch)) {
            board[row][col] = ch;
            if (sudokuSolver(board, row, col + 1, n, ans)) {
                return true; //  Stop recursion once solution is found
            }
            board[row][col] = '.';
        }
    }

    return false;
}

int main()
{
     vector<string> arr={"5....3.8.",
                         "..3...6..",
                         ".7..9...2",
                         "...5.....",
                         ".9..6..2.",
                         ".....7...",
                         "6...2..7.",
                         "..5...2..",
                         ".4.7....9"} ;  
     vector<vector<string>> ans;
    sudokuSolver(arr,0,0,9,ans);
    
    if (!ans.empty()) {
        cout << "Solution:\n";
        for (const string& row : ans[0]) {
            cout << row << endl;
        }
    } else {
        cout << "No solution found.\n";
    }

    return 0;
}