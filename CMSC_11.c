#include <stdio.h>
#include <stdlib.h>

int game_status=0;
typedef int GAME_BOARD;
GAME_BOARD height=15, width=15;
// typedef is used for less confusion in drawing the board, this is for the size of the whole board
char board[height][width];



void fill_gboard()  {

    int rows,cols;
    
    for(cols = 0; cols<width; cols++) {
        for(rows=0; rows<height; rows++) {
            if(rows == 0 || cols == 0|| rows == height-1 || cols == width-1) {
                board[cols][rows]= '#';
            }else{
                board[cols][rows] = ' ';
            }
        }
    }
}

void print_board() {
    int rows,cols;
        
    for(cols=0; cols<width; cols++) {
        for(rows=0; rows<height; rows++) {
            printf("%c%c", board[rows][cols], board[rows][cols]);
        }
        printf('\n');
    }    
}

void clrscreen() {
    printf("\033[2J\033[1;1H");
     system("cls");  
     system("clear");  
}


void easy (){
    clrscreen();
    printf("=============================\n");
    printf("|        GAME START         |\n");
    printf("=============================\n");
    fill_gboard();
    print_board();
    system("");     

}
void difficult(){
    clrscreen();
    printf("=============================\n");
    printf("|        GAME START         |\n");
    printf("=============================\n");
    fill_gboard();
    print_board();
    system("");     
}
int main() {

    int start1, start2;

    printf("=============================\n");
    printf("| Welcome To The Snake Game |\n");
    printf("=============================\n");

    printf("Choose An Option:\n");
    printf("(1) Start Game\n");
    printf("(2) Instructions\n");
    printf("(3) Exit Game\n");

    scanf("%d", &start1);
do{
            clrscreen();

            
switch(start1) {
        case 1:
            printf("\nChoose Your Difficulty:\n");
            printf("1 - EASY\n");
            printf("2 - DIFFICULT\n\n");
            scanf("%d", &start2);
            switch(start2){
                case 1:
                printf("\n");
                easy();
                break;
                case 2:
                 printf("\n");
                
                difficult();
                break;
                default:
                printf("Invalid option!\n");
                
                break;
            }
            break;
            

        case 2:
            printf("Snake Game Etc etc\n");
            break;

        case 3:
            printf("Exiting Game...\n");
            exit(0);
            break;

        default:
            printf("Invalid option!\n");
            break;
    } 
}
    while(start1 != 3);

    return 0;
}