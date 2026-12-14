//2481102419ManasJyotiNath2024-2028

#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

#define SIZE 3
#define AI 'O'
#define HUMAN 'X'
#define EMPTY '-'

#define WIN 1000
#define DRAW 0
#define LOSE -1000

// All possible winning combinations
vector<vector<pair<int,int>>> winPatterns = {
    {{0,0},{0,1},{0,2}},
    {{1,0},{1,1},{1,2}},
    {{2,0},{2,1},{2,2}},
    {{0,0},{1,0},{2,0}},
    {{0,1},{1,1},{2,1}},
    {{0,2},{1,2},{2,2}},
    {{0,0},{1,1},{2,2}},
    {{0,2},{1,1},{2,0}}
};

// Display the board
void showBoard(char board[3][3])
{
    cout << "\n";
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            cout << board[i][j];
            if(j < 2) cout << " | ";
        }
        cout << "\n";
        if(i < 2) cout << "---------\n";
    }
    cout << "\n";
}

// Check whether a player has won
bool checkWin(char board[3][3], char symbol)
{
    for(auto pattern : winPatterns)
    {
        bool won = true;

        for(auto cell : pattern)
        {
            if(board[cell.first][cell.second] != symbol)
            {
                won = false;
                break;
            }
        }

        if(won) return true;
    }

    return false;
}

// Check whether the board is full
bool isBoardFull(char board[3][3])
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(board[i][j] == EMPTY)
                return false;
        }
    }
    return true;
}

// Return the current game result from AI's perspective
int evaluateBoard(char board[3][3], int depth)
{
    if(checkWin(board, AI))
        return WIN - depth;

    if(checkWin(board, HUMAN))
        return LOSE + depth;

    return DRAW;
}

// Find all empty positions
vector<pair<int,int>> findMoves(char board[3][3])
{
    vector<pair<int,int>> moves;

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(board[i][j] == EMPTY)
                moves.push_back({i,j});
        }
    }

    return moves;
}

// Minimax algorithm with Alpha-Beta Pruning
pair<int,pair<int,int>> minimax(
    char board[3][3], char turn, int depth, int alpha, int beta)
{
    pair<int,int> bestMove = {-1,-1};

    int result = evaluateBoard(board, depth);

    if(result != DRAW || isBoardFull(board))
        return {result, bestMove};

    if(turn == AI)
    {
        int bestScore = LOSE;

        vector<pair<int,int>> moves = findMoves(board);

        for(auto move : moves)
        {
            int r = move.first;
            int c = move.second;

            board[r][c] = AI;

            int score = minimax(
                board, HUMAN, depth + 1, alpha, beta
            ).first;

            board[r][c] = EMPTY;

            if(score > bestScore)
            {
                bestScore = score;
                bestMove = move;
            }

            alpha = max(alpha, bestScore);

            if(beta <= alpha)
                break;
        }

        return {bestScore, bestMove};
    }
    else
    {
        int bestScore = WIN;

        vector<pair<int,int>> moves = findMoves(board);

        for(auto move : moves)
        {
            int r = move.first;
            int c = move.second;

            board[r][c] = HUMAN;

            int score = minimax(
                board, AI, depth + 1, alpha, beta
            ).first;

            board[r][c] = EMPTY;

            if(score < bestScore)
            {
                bestScore = score;
                bestMove = move;
            }

            beta = min(beta, bestScore);

            if(beta <= alpha)
                break;
        }

        return {bestScore, bestMove};
    }
}

// Check whether the game has ended
bool gameOver(char board[3][3])
{
    return checkWin(board, AI) ||
           checkWin(board, HUMAN) ||
           isBoardFull(board);
}

int main()
{
    char board[3][3] = {
        {'-','-','-'},
        {'-','-','-'},
        {'-','-','-'}
    };

    cout << "============================\n";
    cout << "       TIC TAC TOE AI\n";
    cout << "============================\n";
    cout << "Player: X    Computer: O\n";
    cout << "Enter row and column (0 to 2)\n";

    showBoard(board);

    while(!gameOver(board))
    {
        int row, col;

        // Human's turn
        cout << "Enter row: ";
        if(!(cin >> row))
        {
            cout << "Invalid input!\n";
            return 0;
        }

        cout << "Enter column: ";
        if(!(cin >> col))
        {
            cout << "Invalid input!\n";
            return 0;
        }

        if(row < 0 || row >= SIZE ||
           col < 0 || col >= SIZE)
        {
            cout << "Invalid position! Try again.\n";
            continue;
        }

        if(board[row][col] != EMPTY)
        {
            cout << "Position already occupied!\n";
            continue;
        }

        board[row][col] = HUMAN;

        if(gameOver(board))
            break;

        // Computer's turn
        cout << "\nComputer is thinking...\n";

        pair<int,pair<int,int>> result =
            minimax(board, AI, 0, LOSE, WIN);

        int aiRow = result.second.first;
        int aiCol = result.second.second;

        if(aiRow != -1 && aiCol != -1)
        {
            board[aiRow][aiCol] = AI;
            cout << "Computer selected: "
                 << aiRow << " " << aiCol << "\n";
        }

        showBoard(board);
    }

    cout << "\n========== GAME OVER ==========\n";

    showBoard(board);

    if(checkWin(board, HUMAN))
        cout << "Congratulations! You won!\n";
    else if(checkWin(board, AI))
        cout << "Computer wins!\n";
    else
        cout << "Match Draw!\n";

    return 0;
}

