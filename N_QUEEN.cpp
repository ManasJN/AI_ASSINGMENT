//2481102419ManasJyotiNath2024-2028

#include <bits/stdc++.h>
using namespace std;

void printBoard(vector<vector<int>>& board, int n)
{
    cout << "\nChessboard:\n\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 1)
                cout << " Q ";
            else
                cout << " . ";
        }
        cout << "\n";
    }
}

bool isSafe(vector<vector<int>>& board, int row, int col, int n)
{
    int i, j;

    // Check the same row on the left
    for (i = 0; i < col; i++)
        if (board[row][i])
            return false;

    // Check upper left diagonal
    for (i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;

    // Check lower left diagonal
    for (i = row, j = col; i < n && j >= 0; i++, j--)
        if (board[i][j])
            return false;

    return true;
}

bool placeQueens(vector<vector<int>>& board, int col, int n)
{
    if (col >= n)
        return true;

    for (int row = 0; row < n; row++) {

        if (isSafe(board, row, col, n)) {

            board[row][col] = 1;

            if (placeQueens(board, col + 1, n))
                return true;

            board[row][col] = 0;
        }
    }

    return false;
}

int main()
{
    int n;

    cout << "Enter the value of N: ";
    cin >> n;

    if (n <= 0 || n > 100) {
        cout << "Invalid board size!";
        return 0;
    }

    vector<vector<int>> board(n, vector<int>(n, 0));

    if (!placeQueens(board, 0, n)) {
        cout << "\nNo solution exists for N = " << n << "\n";
    }
    else {
        cout << "\nSolution found for N = " << n << "\n";
        printBoard(board, n);
    }

    return 0;
}

