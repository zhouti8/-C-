#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define SIZE 15
#define DEPTH 3

// 棋子类型
#define EMPTY 0
#define PLAYER 1
#define AI 2

// 棋盘
int board[SIZE][SIZE];

// 棋型评分表
typedef struct {
    char pattern[6];  // 棋型模式，如"011110"
    int score;        // 对应分数
} PatternScore;

PatternScore patternScores[] = {
    {"022220", 100000}, 
       {"022221", 5000},
    {"022221", 5000},    
    {"012221", 5000},    
    {"022212", 5000},
    {"122220", 5000},
    {"002220", 800},    
    {"022200", 800},
    {"002221", 400},     
    {"122200", 400},
    {"002212", 400},
    {"012220", 400},
    {"000220", 100},     
    {"022000", 100},
    {"000221", 50},      
    {"122000", 50},
    {"000210", 20},      
    {"", 0}
};

// 初始化棋盘
void initBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

// 打印棋盘
void printBoard() {
    printf("\n  ");
    for (int j = 0; j < SIZE; j++) 
        printf("%2d", j + 1);
    printf("\n");
    
    for (int i = 0; i < SIZE; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) printf(" .");
            else if (board[i][j] == PLAYER) printf(" O");
            else printf(" X");
        }
        printf("\n");
    }
    printf("\n");
}

// 检查位置是否有效
int isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

// 检查胜负
int checkWin(int x, int y, int player) {
    int directions[4][2] = {{1,0}, {0,1}, {1,1}, {1,-1}};
    
    for (int d = 0; d < 4; d++) {
        int count = 1;
        int dx = directions[d][0], dy = directions[d][1];
        
        // 正向检查
        for (int i = 1; i <= 4; i++) {
            int nx = x + i * dx, ny = y + i * dy;
            if (!isValid(nx, ny) || board[nx][ny] != player) break;
            count++;
        }
        
        // 反向检查
        for (int i = 1; i <= 4; i++) {
            int nx = x - i * dx, ny = y - i * dy;
            if (!isValid(nx, ny) || board[nx][ny] != player) break;
            count++;
        }
        
        if (count >= 5) return 1;
    }
    return 0;
}

// 检查某个位置是否有邻居棋子（优化用）
int hasNeighbor(int x, int y, int distance) {
    for (int i = -distance; i <= distance; i++) {
        for (int j = -distance; j <= distance; j++) {
            if (i == 0 && j == 0) continue;
            int nx = x + i, ny = y + j;
            if (isValid(nx, ny) && board[nx][ny] != EMPTY)
                return 1;
        }
    }
    return 0;
}

// 评估单个位置的得分
int evaluatePosition(int x, int y, int player) {
    if (board[x][y] != EMPTY) return 0;
    
    int totalScore = 0;
    int directions[4][2] = {{1,0}, {0,1}, {1,1}, {1,-1}};
    
    for (int d = 0; d < 4; d++) {
        char line[7] = {0};
        int idx = 2;  // 中心位置
        
        // 构建棋型字符串（以当前点为中心，左右各延伸2个位置）
        for (int i = -2; i <= 2; i++) {
            int nx = x + i * directions[d][0];
            int ny = y + i * directions[d][1];
            
            if (isValid(nx, ny)) {
                if (board[nx][ny] == EMPTY) line[idx + i] = '0';
                else if (board[nx][ny] == player) line[idx + i] = '2';
                else line[idx + i] = '1';
            } else {
                line[idx + i] = '1';  // 边界视为对方棋子
            }
        }
        
        // 匹配棋型
        for (int p = 0; patternScores[p].score > 0; p++) {
            if (strstr(line, patternScores[p].pattern) != NULL) {
                totalScore += patternScores[p].score;
                break;
            }
        }
    }
    
    return totalScore;
}

// 评估整个棋盘
int evaluateBoard(int player) {
    int score = 0;
    
    // 评估AI的进攻机会
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY && hasNeighbor(i, j, 2)) {
                score += evaluatePosition(i, j, player);
                score -= evaluatePosition(i, j, 3 - player) * 0.8; // 防守考虑
            }
        }
    }
    return score;
}

// Minimax算法 with Alpha-Beta剪枝
int minimax(int depth, int alpha, int beta, int isMaximizing) {
    // 终止条件：达到深度或游戏结束
    if (depth == 0) return evaluateBoard(AI);
    
    int bestValue = isMaximizing ? INT_MIN : INT_MAX;
    int player = isMaximizing ? AI : PLAYER;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY && hasNeighbor(i, j, 2)) {
                // 尝试落子
                board[i][j] = player;
                
                // 检查是否获胜
                if (checkWin(i, j, player)) {
                    board[i][j] = EMPTY;
                    return isMaximizing ? 100000 - depth : -100000 + depth;
                }
                
                int value = minimax(depth - 1, alpha, beta, !isMaximizing);
                board[i][j] = EMPTY;  // 回溯
                
                if (isMaximizing) {
                    if (value > bestValue) bestValue = value;
                    if (value > alpha) alpha = value;
                } else {
                    if (value < bestValue) bestValue = value;
                    if (value < beta) beta = value;
                }
                
                if (alpha >= beta) break;
            }
        }
    }
    
    return bestValue;
}


void aiMove(int *x, int *y) {
    int bestScore = INT_MIN;
    int bestX = -1, bestY = -1;
    
    printf("AI思考中");
    fflush(stdout);
    
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY && hasNeighbor(i, j, 2)) {
                board[i][j] = AI;
                if (checkWin(i, j, AI)) {
                    *x = i; *y = j;
                    board[i][j] = EMPTY;
                    return;
                }
                board[i][j] = EMPTY;
            }
        }
    }
    
   
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY && hasNeighbor(i, j, 2)) {
                board[i][j] = PLAYER;
                if (checkWin(i, j, PLAYER)) {
                    *x = i; *y = j;
                    board[i][j] = EMPTY;
                    printf(" -> AI进行堵截!\n");
                    return;
                }
                board[i][j] = EMPTY;
            }
        }
    }
    
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY && hasNeighbor(i, j, 2)) {
                printf(".");
                fflush(stdout);
                
                board[i][j] = AI;
                int score = minimax(DEPTH - 1, INT_MIN, INT_MAX, 0);
                board[i][j] = EMPTY;
                
                if (score > bestScore) {
                    bestScore = score;
                    bestX = i;
                    bestY = j;
                }
            }
        }
    }
    
    *x = bestX;
    *y = bestY;
    printf(" -> 完成!\n");
}

int main() {
    initBoard();
    srand(time(NULL));
    
    printf("========== 五子棋人机对战 ==========\n");
    printf("说明：玩家使用 O，AI使用 X\n");
    printf("      输入坐标格式：行 列（如：8 8）\n");
    printf("=====================================\n");
    
    int gameOver = 0;
    int currentPlayer = PLAYER;
    
    while (!gameOver) {
        printBoard();
        
        if (currentPlayer == PLAYER) {
            int x, y;
            printf("请输入你的落子坐标（行 列）: ");
            
            if (scanf("%d %d", &x, &y) != 2) {
                printf("输入格式错误！请重新输入。\n");
                while (getchar() != '\n'); // 清空输入缓冲区
                continue;
            }
            
            x--; y--; 
            
            if (!isValid(x, y)) {
                printf("坐标超出范围！有效范围：1-%d\n", SIZE);
                continue;
            }
            
            if (board[x][y] != EMPTY) {
                printf("该位置已有棋子！请选择空位。\n");
                continue;
            }
            
            board[x][y] = PLAYER;
            
            if (checkWin(x, y, PLAYER)) {
                printBoard();
                printf("🎉 恭喜！你赢了！\n");
                gameOver = 1;
            }
            currentPlayer = AI;
            
        } else {
            int aiX, aiY;
            aiMove(&aiX, &aiY);
            
            if (aiX != -1 && aiY != -1) {
                board[aiX][aiY] = AI;
                printf("AI落子于：%d %d\n", aiX + 1, aiY + 1);
                
                if (checkWin(aiX, aiY, AI)) {
                    printBoard();
                    printf("🤖 AI获胜！继续努力！\n");
                    gameOver = 1;
                }
                currentPlayer = PLAYER;
            } else {
                printf("AI无法找到合适落子点！\n");
                break;
            }
        }
        
        // 检查平局
        int isFull = 1;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    isFull = 0;
                    break;
                }
            }
            if (!isFull) break;
        }
        
        if (isFull) {
            printBoard();
            printf("平局！棋盘已满。\n");
            gameOver = 1;
        }
    }
    
    printf("游戏结束！\n");
    return 0;
}
