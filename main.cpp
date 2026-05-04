#include <iostream>
#include <limits>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

char board[3][3];
string playerName;
int playerScore = 0, aiScore = 0, draws = 0;

// 🔊 SOUND FUNCTION
void playSound(const char* file) {
    PlaySoundA(file, NULL, SND_FILENAME | SND_ASYNC);
}

void resetBoard() {
    char val = '1';
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j] = val++;
}

void displayBoard() {
    system("cls");

    cout << "\033[36m\n=== TIC TAC TOE ===\033[0m\n\n";

    for(int i=0;i<3;i++) {
        cout << " ";
        for(int j=0;j<3;j++) {
            if(board[i][j]=='X')
                cout << "\033[32m" << board[i][j] << "\033[0m";
            else if(board[i][j]=='O')
                cout << "\033[31m" << board[i][j] << "\033[0m";
            else
                cout << board[i][j];

            if(j<2) cout << " | ";
        }
        cout << endl;
        if(i<2) cout << "---|---|---\n";
    }

    cout << "\nScore -> " << playerName << ": " << playerScore
         << " | AI: " << aiScore
         << " | Draws: " << draws << "\n\n";
}

bool isMovesLeft() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return true;
    return false;
}

int evaluate() {
    for(int i=0;i<3;i++) {
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2]) {
            if(board[i][0]=='O') return +10;
            if(board[i][0]=='X') return -10;
        }
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i]) {
            if(board[0][i]=='O') return +10;
            if(board[0][i]=='X') return -10;
        }
    }

    if(board[0][0]==board[1][1] && board[1][1]==board[2][2]) {
        if(board[0][0]=='O') return +10;
        if(board[0][0]=='X') return -10;
    }

    if(board[0][2]==board[1][1] && board[1][1]==board[2][0]) {
        if(board[0][2]=='O') return +10;
        if(board[0][2]=='X') return -10;
    }

    return 0;
}

int minimax(int depth, bool isMax) {
    int score = evaluate();

    if(score == 10) return score - depth;
    if(score == -10) return score + depth;
    if(!isMovesLeft()) return 0;

    if(isMax) {
        int best = -1000;
        for(int i=0;i<3;i++) {
            for(int j=0;j<3;j++) {
                if(board[i][j] != 'X' && board[i][j] != 'O') {
                    char backup = board[i][j];
                    board[i][j] = 'O';
                    best = max(best, minimax(depth+1, false));
                    board[i][j] = backup;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for(int i=0;i<3;i++) {
            for(int j=0;j<3;j++) {
                if(board[i][j] != 'X' && board[i][j] != 'O') {
                    char backup = board[i][j];
                    board[i][j] = 'X';
                    best = min(best, minimax(depth+1, true));
                    board[i][j] = backup;
                }
            }
        }
        return best;
    }
}

pair<int,int> findBestMove() {
    int bestVal = -1000;
    pair<int,int> bestMove = {-1,-1};

    for(int i=0;i<3;i++) {
        for(int j=0;j<3;j++) {
            if(board[i][j] != 'X' && board[i][j] != 'O') {
                char backup = board[i][j];
                board[i][j] = 'O';

                int moveVal = minimax(0,false);

                board[i][j] = backup;

                if(moveVal > bestVal) {
                    bestMove = {i,j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

bool checkWin(char p) {
    for(int i=0;i<3;i++)
        if(board[i][0]==p && board[i][1]==p && board[i][2]==p)
            return true;

    for(int i=0;i<3;i++)
        if(board[0][i]==p && board[1][i]==p && board[2][i]==p)
            return true;

    if(board[0][0]==p && board[1][1]==p && board[2][2]==p)
        return true;

    if(board[0][2]==p && board[1][1]==p && board[2][0]==p)
        return true;

    return false;
}

void playerMove() {
    int choice;
    while(true) {
        cout << playerName << " (X), choose (1-9): ";
        cin >> choice;

        if(cin.fail() || choice < 1 || choice > 9) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        int r = (choice-1)/3;
        int c = (choice-1)%3;

        if(board[r][c] != 'X' && board[r][c] != 'O') {
            board[r][c] = 'X';
            playSound("click.wav"); // 🔊
            break;
        }
    }
}

void aiMove() {
    auto move = findBestMove();
    board[move.first][move.second] = 'O';
    playSound("click.wav"); // 🔊
}

int main() {
    cout << "Enter your name: ";
    getline(cin, playerName);

    char again;

    do {
        resetBoard();

        while(true) {
            displayBoard();
            playerMove();

            if(checkWin('X')) {
                displayBoard();
                playSound("win.wav"); // 🔊
                cout << "\n🎉 " << playerName << " wins!\n";
                playerScore++;
                break;
            }

            if(!isMovesLeft()) {
                displayBoard();
                playSound("draw.wav"); // 🔊
                cout << "\nIt's a draw!\n";
                draws++;
                break;
            }

            aiMove();

            if(checkWin('O')) {
                displayBoard();
                playSound("lose.wav"); // 🔊
                cout << "\n💀 AI wins!\n";
                aiScore++;
                break;
            }

            if(!isMovesLeft()) {
                displayBoard();
                playSound("draw.wav"); // 🔊
                cout << "\nIt's a draw!\n";
                draws++;
                break;
            }
        }

        cout << "\nPlay again? (y/n): ";
        cin >> again;

    } while(again=='y' || again=='Y');

    return 0;
}