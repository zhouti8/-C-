#include<stdio.h>
#define SIZE 15//定义棋牌的大小，以及以数字代替部分
#define EMPTY 0
#define BLACK 1
#define WHITE 2

int board[SIZE][SIZE];
void initialBoard(){//初始认为整个棋盘为空
	for(int i=0;i<SIZE;i++){
		for(int j=0;j<SIZE;j++){
			board[i][j]=EMPTY;
		}
	}
}
void printBoard(){
	for(int i=0;i<15;i++){
		printf("%2d",i);
	}
	printf("\n");
	for(int i=0;i<15;i++){
		printf("%2d",i);
		for(int j=0;j<15;j++){
			if(board[i][j]==EMPTY){
				printf(" . ");
			}
			else if(board[i][j]==BLACK){
				printf(" X ");
			}
			else{
				printf(" O ");
			}
		}
		printf("\n");
	}
}
int place( int x,int y,int player){
	if(x<0||x>=15||y<0||y>=15){
		printf("无效落子");
	return 0;
	}
	if(board[x][y]!=0){
		printf("无效落子");
		return 0;
	}
	board[x][y]=player;
	return 1;
}
int checkWin(int row, int col, int player){
    int directions[4][2] = {{0,1}, {1,0}, {1,1}, {1,-1}}; // 右, 下, 右下, 左下

    for(int d=0; d<4; d++){
        int dx = directions[d][0];
        int dy = directions[d][1];
        int count = 1; // 关键修正：每个方向单独计数，从1开始（当前落子）

        // 正方向检查（最多4步）
        for(int i=1; i<5; i++){ // 修正：检查4步，确保能形成五子
            int nR = row + i*dx;
            int nC = col + i*dy;
            if(nR<0||nR>=SIZE||nC<0||nC>=SIZE||board[nR][nC]!=player){
                break;
            }
            count++;
        }


        for(int i=1; i<5; i++){
            int nR = row - i*dx;
            int nC = col - i*dy;
            if(nR<0||nR>=SIZE||nC<0||nC>=SIZE||board[nR][nC]!=player){
                break;
            }
            count++;
        }


        if(count >= 5){
            return 1;
        }
    }
    return 0;
}

int main(){
	int currentPlayer=BLACK;
	int row,col;
	initialBoard();
	while(1){
		printBoard();
		printf("玩家%c的回合，输入行和列：",(currentPlayer==BLACK)?'X':'O');
		scanf("%d%d",&row,&col);
		if(!place(row,col,currentPlayer)){
			printf("请重新输入行和列");
			continue;
		}
		board[row][col]=currentPlayer;
		if(checkWin(row,col,currentPlayer)){
			printBoard();
			printf("玩家%c获胜\n",(currentPlayer==BLACK)?'X':'O');
			break;
		}
		currentPlayer=(currentPlayer==BLACK)?WHITE:BLACK;
		
	}
		return 0;
}
	


        
   

