#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void border(){
    char hashtag[15][15];
     for (int i = 0; i != 15; i++)
    {
        for (int k = 0; k != 15; k++)
        {
            if (i == 0 || i == 14 || k == 0 || k == 14)
            {
                hashtag[i][k] = '#';
                printf("%c ",hashtag[i][k]);
            }
            else
            {
                hashtag[i][k] = '  ';
                printf("%c ", hashtag[i][k]);
            }

        }
         printf("\n");
    }

    
}

void snake(){
    char snake[1][1];
    
}

void food_prompt(){
    printf("Number of food to be spawned: ");
    scanf("%d", &food_num);
    if (food_num > 196 || food_num <=0){
        printf("Invalid number of food! Please select a value between 1 and 196.\n");

    }
}

void initial_food(){
    char food[14][14];
    for (int i = 0; i<foods/2; i++)
    {
        food[i].x = 1 + rand() % (cols-2);
        food[i].y = 1 + rand() % (rows-2);
        food[i].consumed = 0;
    }

}

void easy (){
border();
snake();
}
void difficult(){
border();
}
int main() {
    int start1, start2;
    int food_num;
    
    printf("=============================\n");
    printf("| Welcome To The Snake Game |\n");
    printf("=============================\n");

    printf("Choose An Option:\n");
    printf("(1) Start Game\n");
    printf("(2) Instructions\n");
    printf("(3) Exit Game\n");

    scanf("%d", &start1);

   

    switch(start1) {
        case 1:
            printf("\nChoose Your Difficulty:\n");
            printf("1 - EASY\n");
            printf("2 - DIFFICULT\n\n");
            scanf("%d", &start2);
            switch(start2){
                case 1:
                print("\n");
                easy();
                break;
                case 2:
                 print("\n");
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
    } while(start1 != 3);

    return 0;
}