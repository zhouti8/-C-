#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/select.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// 定义蛇的节点结构体
typedef struct SnakeNode {
    int x, y;
    struct SnakeNode* next;
} SnakeNode;

// 定义蛇的结构体
typedef struct Snake {
    SnakeNode* head;
    SnakeNode* tail;
    int length;
} Snake;

// 定义食物的结构体
typedef struct Food {
    int x, y;
} Food;

// 全局食物变量
Food* food;

// 设置终端为非阻塞模式
void setNonBlockingMode(int enable) {
    static struct termios original_termios;
    static int original_flags;
    static int initialized = 0;
    
    if (!initialized) {
        tcgetattr(STDIN_FILENO, &original_termios);
        original_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        initialized = 1;
    }
    
    if (enable) {
        struct termios new_termios = original_termios;
        new_termios.c_lflag &= ~(ICANON | ECHO);  // 禁用规范模式和回显
        new_termios.c_cc[VMIN] = 0;  // 最小字符数设置为0
        new_termios.c_cc[VTIME] = 0; // 超时时间为0
        tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
        
        int flags = original_flags;
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    } else {
        // 恢复原始设置
        tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
        fcntl(STDIN_FILENO, F_SETFL, original_flags);
    }
}

// 检测是否有按键按下（Linux版本的_kbhit）
int kbhit(void) {
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

// 获取按下的键（非阻塞，Linux版本的_getch）
char getch_nonblock(void) {
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        return c;
    }
    return 0;
}

// 初始化蛇
Snake* initSnake() {
    Snake* snake = (Snake*)malloc(sizeof(Snake));
    snake->head = (SnakeNode*)malloc(sizeof(SnakeNode));
    snake->head->x = WIDTH / 2;
    snake->head->y = HEIGHT / 2;
    snake->head->next = NULL;
    snake->tail = snake->head;
    snake->length = 1;
    return snake;
}

// 初始化食物
Food* initFood(Snake* snake) {
    Food* new_food = (Food*)malloc(sizeof(Food));
    int valid_position = 0;
    
    while (!valid_position) {
        new_food->x = rand() % (WIDTH - 2) + 1;  // 避免食物生成在边界上
        new_food->y = rand() % (HEIGHT - 2) + 1;
        
        // 检查食物是否生成在蛇身上
        valid_position = 1;
        SnakeNode* current = snake->head;
        while (current != NULL) {
            if (current->x == new_food->x && current->y == new_food->y) {
                valid_position = 0;
                break;
            }
            current = current->next;
        }
    }
    return new_food;
}

// 绘制地图和游戏元素
void drawMap(Snake* snake) {
    system("clear");  // Linux清屏命令
    
    // 绘制上边界
    for (int j = 0; j <= WIDTH; j++) {
        printf("#");
    }
    printf("\n");
    
    for (int i = 1; i < HEIGHT; i++) {
        for (int j = 0; j <= WIDTH; j++) {
            if (j == 0 || j == WIDTH) {
                printf("#");  // 左右边界
            } else if (snake->head->x == j && snake->head->y == i) {
                printf("O");  // 蛇头
            } else {
                int isBody = 0;
                SnakeNode* current = snake->head->next;
                while (current != NULL) {
                    if (current->x == j && current->y == i) {
                        printf("o");  // 蛇身
                        isBody = 1;
                        break;
                    }
                    current = current->next;
                }
                if (!isBody) {
                    if (food->x == j && food->y == i) {
                        printf("*");  // 食物
                    } else {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }
    
    // 绘制下边界
    for (int j = 0; j <= WIDTH; j++) {
        printf("#");
    }
    printf("\n");
    
    printf("Score: %d | Length: %d\n", snake->length - 1, snake->length);
    printf("Use WASD to control, Q to quit\n");
}

// 移动蛇
void moveSnake(Snake* snake, char direction) {
    SnakeNode* newHead = (SnakeNode*)malloc(sizeof(SnakeNode));
    newHead->next = snake->head;
    
    switch (direction) {
        case 'w': case 'W':  // 上
            newHead->x = snake->head->x;
            newHead->y = snake->head->y - 1;
            break;
        case 's': case 'S':  // 下
            newHead->x = snake->head->x;
            newHead->y = snake->head->y + 1;
            break;
        case 'a': case 'A':  // 左
            newHead->x = snake->head->x - 1;
            newHead->y = snake->head->y;
            break;
        case 'd': case 'D':  // 右
            newHead->x = snake->head->x + 1;
            newHead->y = snake->head->y;
            break;
        default:
            // 无效方向，保持原方向
            free(newHead);
            return;
    }
    
    snake->head = newHead;
    snake->length++;
    
    // 检查是否吃到食物
    if (snake->head->x == food->x && snake->head->y == food->y) {
        // 吃到食物，不删除尾部，生成新食物
        free(food);
        food = initFood(snake);
    } else {
        // 没吃到食物，删除尾部
        SnakeNode* temp = snake->head;
        while (temp->next != NULL && temp->next->next != NULL) {
            temp = temp->next;
        }
        if (temp->next != NULL) {
            free(temp->next);
            temp->next = NULL;
            snake->tail = temp;
        }
        snake->length--;
    }
}

// 检查是否碰撞
int checkCollision(Snake* snake) {
    // 检查是否撞墙
    if (snake->head->x <= 0 || snake->head->x >= WIDTH || 
        snake->head->y <= 0 || snake->head->y >= HEIGHT) {
        return 1;
    }
    
    // 检查是否撞到自己（从第二个节点开始检查）
    SnakeNode* current = snake->head->next;
    while (current != NULL) {
        if (snake->head->x == current->x && snake->head->y == current->y) {
            return 1;
        }
        current = current->next;
    }
    
    return 0;
}

// 释放蛇的内存
void freeSnake(Snake* snake) {
    SnakeNode* current = snake->head;
    while (current != NULL) {
        SnakeNode* temp = current;
        current = current->next;
        free(temp);
    }
    free(snake);
}

int main() {
    srand((unsigned int)time(NULL));
    Snake* snake = initSnake();
    food = initFood(snake);
    char direction = 'd';
    char input;
    
    printf("贪吃蛇游戏 - Linux版本\n");
    printf("游戏即将开始...\n");
    sleep(2);
    
    // 设置非阻塞输入
    setNonBlockingMode(1);
    
    while (1) {
        drawMap(snake);
        
        // 检测按键输入
        if (kbhit()) {
            input = getch_nonblock();
            if (input == 'q' || input == 'Q') {
                printf("游戏退出！\n");
                break;
            }
            // 防止反向移动
            if ((input == 'w' || input == 'W') && direction != 's') direction = input;
            else if ((input == 's' || input == 'S') && direction != 'w') direction = input;
            else if ((input == 'a' || input == 'A') && direction != 'd') direction = input;
            else if ((input == 'd' || input == 'D') && direction != 'a') direction = input;
        }
        
        moveSnake(snake, direction);
        
        if (checkCollision(snake)) {
            drawMap(snake);
            printf("游戏结束！最终得分: %d\n", snake->length - 1);
            break;
        }
        
        usleep(200000);  // 200ms延迟
    }
    
    // 恢复终端设置并释放内存
    setNonBlockingMode(0);
    freeSnake(snake);
    free(food);
    
    return 0;
}
