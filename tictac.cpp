#include <iostream>
#include <limits>
using namespace std;

char board[3][3] = {{'1','2','3'}, {'4','5','6'}, {'7','8','9'}};

void printBoard() {
    cout << '\n';
    for (int i = 0; i < 3; i++) {
        cout << ' ' << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << '\n';
        if (i < 2) cout << "---+---+---\n";
    }
    cout << '\n';
}

bool checkWin(char p) {
    
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    // Diagonals
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;
    return false;
}

int main() {
    char player = 'X';
    int moves = 0;

    while (moves < 9) {
        printBoard();
        cout << "Player " << player << ", enter position (1-9): ";

        int pos;
        if (!(cin >> pos)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        if (pos < 1 || pos > 9) {
            cout << "Invalid position!\n";
            continue;
        }

        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "Cell already taken!\n";
            continue;
        }

        board[row][col] = player;
        moves++;

        if (checkWin(player)) {
            printBoard();
            cout << "Player " << player << " wins!\n";
            return 0;
        }

        player = (player == 'X') ? 'O' : 'X';
    }

    printBoard();
    cout << "It's a draw!\n";
    return 0;
}
