#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <conio.h>
char getchWrapper(){
    return _getch();
}
#else
#endif
char *getInput(char board[][3]){
    char first=getchWrapper();
    printf("%c",first);
    char second=getchWrapper();
    printf("%c\n",second);
    
    if(first>='a'&&first<='c'){
        char temp=second;
        second=first;
        first=temp;
    }
    if (first < '1' || first > '3') {
        return "W";  
    }

    if (second < 'a' || second > 'c') {
        return "W";  
    }

    int row=second-'a';
    int col=first-'1';

    return &board[row][col];
}

void initBoard(char board[][3]){
    for(short i=0;i<3;i++){
        for(short j=0;j<3;j++){
            board[i][j]=' ';
        }
    }
}

char makeMove(char *cell,short *currentPlayer){
    char currentChar= *currentPlayer==1? 'X':'O';

    if(*cell!=' '){
        return 'W';
    }

    *cell=currentChar;
    *currentPlayer= *currentPlayer==1?0:1;
    return 'R';
}
void checkMoves(char board[3][3],short *currentPlayer){

    short prevPlayer = *currentPlayer^1;
    char prevChar= prevPlayer==1? 'X':'O';

    //Check all Rows
    for(short i=0;i<3;i++){
        //Check for Rows
        if(board[i][0]==prevChar&&board[i][1]==prevChar&&board[i][2]==prevChar){
            printf("Player %d has won!",prevPlayer);
            exit(0);
        }
        //Check for Columns
        if(board[0][i]==prevChar&&board[1][i]==prevChar&&board[2][i]==prevChar){
            printf("Player %d has won!",prevPlayer);
            exit(0);
        }
    } 
    //Check for diagonal line upleft-downright
    if(board[0][0]==prevChar&&board[1][1]==prevChar&&board[2][2]==prevChar){
        printf("Player %d has won!",prevPlayer);
        exit(0);
    } 
    //Check for diagonal line downleft-upright
    if(board[0][2]==prevChar&&board[1][1]==prevChar&&board[2][0]==prevChar){
        printf("Player %d has won!",prevPlayer);
        exit(0);
    } 
}


char board[3][3];
short curPlayer=1;

int main (int argc , char *argv[]){
    initBoard(board);

    while(1){
        printf("  1 2 3\n");
        printf("a %c|%c|%c\n",board[0][0],board[0][1],board[0][2]);
        printf("  -----\n");
        printf("b %c|%c|%c\n",board[1][0],board[1][1],board[1][2]);
        printf("  -----\n");
        printf("c %c|%c|%c\n",board[2][0],board[2][1],board[2][2]);

        checkMoves(board,&curPlayer);

        printf("Player %d is moving: ",curPlayer);
        char *move=getInput(board);
        if(*move=='W'){
            printf("Wrong Input!\n\n");
            continue;
        }
        if(makeMove(move,&curPlayer)=='W'){
            continue;
        }

    }
}

