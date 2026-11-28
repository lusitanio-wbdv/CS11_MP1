// CMSC11
#include <stdio.h>
int main() {
    int start1;
    printf("=============================\n");
    printf("| Welcome To The Snake Game |\n");
     printf("============================\n");
    printf("Choose An Option:");
    printf("\n(1) Start Game \n (2) Instructions \n (3 Exit Game\n");
    scanf("%d", &start1);
    switch(start1){
       case 1: 
       printf("Choose Your Difficulty\n");
       printf("EASY\n DIFFICULT \n");
       break;
       case 2: 
       printf(" Snake Game Etc etc");
       break;
       case 3:
       break;
        default:
            printf("Invalid option!\n");
    }
  

}