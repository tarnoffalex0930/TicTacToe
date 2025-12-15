// TicTacToe.cpp
// C++17 - console Tic-Tac-Toe with modular functions and input validation

#include <iostream>
#include <array>
#include <limits>

using namespace std;

using Board = array<array<char, 3>, 3>;

void initBoard(Board& b) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            b[r][c] = ' ';
}

void displayBoard(const Board& b) {
    cout << "\n";
    for (int r = 0; r < 3; ++r) {
        cout << " ";
        for (int c = 0; c < 3; ++c) {
            char ch = b[r][c];
            if (ch == ' ') {
                // display position number for empty cells
                cout << (char)('1' + r * 3 + c);
            }
            else {
                cout << ch;
            }
            if (c < 2) cout << " | ";
        }
        cout << "\n";
        if (r < 2) cout << "-----------\n";
    }
    cout << "\n";
}

bool isValidMove(const Board& b, int pos) {
    if (pos < 1 || pos > 9) return false;
    int r = (pos - 1) / 3;
    int c = (pos - 1) % 3;
    return b[r][c] == ' ';
}

void applyMove(Board& b, int pos, char player) {
    int r = (pos - 1) / 3;
    int c = (pos - 1) % 3;
    b[r][c] = player;
}

bool checkWin(const Board& b, char player) {
    // rows & cols
    for (int i = 0; i < 3; ++i) {
        if (b[i][0] == player && b[i][1] == player && b[i][2] == player) return true;
        if (b[0][i] == player && b[1][i] == player && b[2][i] == player) return true;
    }
    // diagonals
    if (b[0][0] == player && b[1][1] == player && b[2][2] == player) return true;
    if (b[0][2] == player && b[1][1] == player && b[2][0] == player) return true;
    return false;
}

bool isBoardFull(const Board& b) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (b[r][c] == ' ') return false;
    return true;
}

void gameLoop() {
    Board board;
    initBoard(board);
    char current = 'X';

    while (true) {
        displayBoard(board);
        cout << "Player " << current << ", enter position (1-9): ";

        int pos;
        if (!(cin >> pos)) {
            // invalid (non-integer) input
            cin.clear(); // clear failbit
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard rest of line
            cout << "Invalid input. Please enter a number between 1 and 9.\n";
            continue;
        }

        // consume any leftover newline (not strictly necessary with >>, but safe)
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!isValidMove(board, pos)) {
            cout << "Invalid move. Position out of range or already occupied. Try again.\n";
            continue;
        }

        applyMove(board, pos, current);

        if (checkWin(board, current)) {
            displayBoard(board);
            cout << "Player " << current << " wins!\n";
            break;
        }

        if (isBoardFull(board)) {
            displayBoard(board);
            cout << "It's a tie!\n";
            break;
        }

        // switch player
        current = (current == 'X') ? 'O' : 'X';
    }
}

int main() {
    cout << "Tic-Tac-Toe\n";

    while (true) {
        gameLoop();

        // Ask to play again
        cout << "Play again? (y/n): ";
        char ans;
        if (!(cin >> ans)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Exiting.\n";
            break;
        }

        // normalize to lowercase
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear rest of line
        if (ans != 'y' && ans != 'Y') {
            break;
        }
    }

    cout << "Thanks for playing!\n";
    return 0;
}

