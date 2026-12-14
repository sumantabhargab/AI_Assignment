#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    bool isSafe(vector<string>& board, int row, int col, int n) {
        // Check upper column
        for (int i = 0; i < row; i++) {
            if (board[i][col] == 'Q')
                return false;
        }

        // Check upper-left diagonal
        for (int i = row - 1, j = col - 1;
             i >= 0 && j >= 0; i--, j--) {
            if (board[i][j] == 'Q')
                return false;
        }

        // Check upper-right diagonal
        for (int i = row - 1, j = col + 1;
             i >= 0 && j < n; i--, j++) {
            if (board[i][j] == 'Q')
                return false;
        }

        return true;
    }

    void solve(int row, int n,
               vector<string>& board,
               vector<vector<string>>& ans) {

        // All queens have been placed
        if (row == n) {
            ans.push_back(board);
            return;
        }

        // Try placing queen in each column
        for (int col = 0; col < n; col++) {
            if (isSafe(board, row, col, n)) {

                board[row][col] = 'Q';

                solve(row + 1, n, board, ans);

                // Backtrack
                board[row][col] = '.';
            }
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;
        vector<string> board(n, string(n, '.'));

        solve(0, n, board, ans);

        return ans;
    }
};

int main() {
    int n;
    cout << "Enter N: ";
    cin >> n;

    Solution obj;
    vector<vector<string>> ans = obj.solveNQueens(n);

    cout << "Total solutions: " << ans.size() << endl;

    for (auto& board : ans) {
        for (auto& row : board) {
            cout << row << endl;
        }
        cout << endl;
    }

    return 0;
}
