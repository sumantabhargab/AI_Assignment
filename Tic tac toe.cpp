#include <iostream>
using namespace std;

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

// Display the board
void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << endl;
        if (i < 2)
            cout << "---+---+---\n";
    }
    cout << endl;
}

// Check whether a player has won
bool checkWin(char player) {

    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    // Check diagonals
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

// Main game
int main() {
    char currentPlayer = 'X';
    int choice;
    int moves = 0;

    while (moves < 9) {

        displayBoard();

        cout << "Player " << currentPlayer;
        cout << ", enter position (1-9): ";
        cin >> choice;

        // Validate input
        if (choice < 1 || choice > 9) {
            cout << "Invalid position! Try again.\n";
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        // Check whether position is already occupied
        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {
            cout << "Position already occupied!\n";
            continue;
        }

        // Place the symbol
        board[row][col] = currentPlayer;
        moves++;

        // Check winner
        if (checkWin(currentPlayer)) {
            displayBoard();
            cout << "Player " << currentPlayer
                 << " wins!\n";
            return 0;
        }

        // Switch player
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    displayBoard();
    cout << "Game Draw!\n";

    return 0;
}
