#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// the size of the 2 dimensional array
#define HEIGHT 15
#define WIDTH  15
// for the snake to be able to fit within the 2d array, the dimensions are multiplied then halved
#define SNAKELENGTH ((HEIGHT*WIDTH)/2)
#define FOODSMAX ((HEIGHT*WIDTH)/10)

char board[HEIGHT][WIDTH];
int game_status = 0;

void clrscreen(void);
void startmenu(void);
int choosediff(void);
int displayinstruk(void);
void easy(void);
void difficult(void);
void fillgboard(void);
void printgboard(void);
void spawnpoint(void);
void drawsnake(void);
void movesnake(int changex, int changey);
void playermoves(void);
void snakedeath(void);
void gamestart(void);


struct Snake {
    int length;
    int coordx[SNAKELENGTH];
    int coordy[SNAKELENGTH];
} snake;

struct Food {
    int coordx, coordy;
    int consumed;
} food[FOODSMAX];

void startmenu(void) {
    int choice;

    do {
    
        printf("=============================\n");
        printf("| Welcome To The Snake Game |\n");
        printf("=============================\n");
        printf("Choose An Option:\n");
        printf("(1) START GAME\n");
        printf("(2) INSTRUCTIONS\n");
        printf("(3) EXIT GAME\n");
        printf("> ");

        if (scanf("%d", &choice) != 1) {
        printf("Please Try Again!\n");
        while (getchar() != '\n');
        continue;
        }
        switch (choice) {
            case 1:
                choosediff();
                break;

            case 2:
                displayinstruk();
                break;

            case 3:
                printf("EXITING THE GAME NOW...\n");
                exit(0);

              default:
                 printf("Press ENTER to continue...");
                getchar();
                break;
        }

    } while (choice != 3);
}


int choosediff(void) {
    int choice;

    do {
        clrscreen();

        printf("=============================\n");
        printf("| CHOOSE YOUR DIFFICULTY    |\n");
        printf("=============================\n");
        printf("Choose An Option:\n");
        printf("(1) EASY mode \n");
        printf("(2) DIFFICULT mode \n");
        printf("(3) RETURN MENU\n");
        printf("> ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");

            while (getchar() != '\n');

            printf("Press ENTER to continue...");
            getchar();

            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1:
                easy();
                return 1;

            case 2:
                difficult();
                return 1;

            case 3:
                clrscreen();
                return 3;

            default:
                printf("Invalid option! Please Try Again.\n");
                printf("Press ENTER to continue...");
                getchar();
                break;
        }

    } while (choice != 3);

    return 0;
}



int displayinstruk(void) {
    int choice;

    do {
        clrscreen();

        printf("=============================\n");
        printf("|    PLAYER INSTRUCTIONS    |\n");
        printf("=============================\n");
        printf("Yadayadadada\n\n");

        printf("RETURN TO MENU?\n");
        printf("(1) YES\n");
        printf("(2) EXIT GAME\n");
        printf("> ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");

            while (getchar() != '\n');

            printf("Press ENTER to continue...");
            getchar();

            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1:
                clrscreen();
                return 1;

            case 2:
                printf("EXITING THE GAME NOW...\n");
                exit(0);

            default:
                printf("Invalid option! Please Try Again.\n");
                printf("Press ENTER to continue...");
                getchar();
                break;
        }

    } while (choice != 1);

    return 0;
}

void fillgboard(void) {
    int cl, rw;
    for (cl = 0; cl < HEIGHT; cl++) {
        for (rw = 0; rw < WIDTH; rw++) {
            if (cl == 0 || rw == 0 || cl == HEIGHT-1 || rw == WIDTH-1)
                board[cl][rw] = '#';
            else
                board[cl][rw] = ' ';
        }
    }
}

void printgboard(void) {
    int cl, rw;
    for (cl = 0; cl < HEIGHT; cl++) {
        for (rw = 0; rw < WIDTH; rw++)
            printf("%c ", board[cl][rw]);
        printf("\n");
    }
}

void clrscreen(void) {
    printf("\033[2J\033[H");
}

void spawnpoint(void) {
    snake.length = 1;
    snake.coordx[0] = 1;
    snake.coordy[0] = 1;
    game_status = 0;
}

void drawsnake(void) {
    for (int i = snake.length - 1; i > 0; i--)
    board[snake.coordy[i]][snake.coordx[i]] = 'o';
    board[snake.coordy[0]][snake.coordx[0]] = '@';
}

void movesnake(int changex, int changey) {

    snake.coordx[0] += changex;
    snake.coordy[0] += changey;

}
void movebody(void) {

    for (int i = snake.length - 1; i > 0; i--) {
        snake.coordx[i] = snake.coordx[i-1];
        snake.coordy[i] = snake.coordy[i-1];
    }

}
void foodsystem(int tailx, int taily) {

    for (int i = 0; i < FOODSMAX; i++) {

        if (!food[i].consumed) {

            if (food[i].coordx == snake.coordx[0] &&
                food[i].coordy == snake.coordy[0]) {

                food[i].consumed = 1;

                if (snake.length < SNAKELENGTH) {

                    snake.coordx[snake.length] = tailx;
                    snake.coordy[snake.length] = taily;

                    snake.length++;
                }
            }
        }
    }
}
void playermoves(void) {
    int move;
    int tailx = snake.coordx[snake.length-1];
    int taily = snake.coordy[snake.length-1];

    move = getchar();

    switch (move) {
        case 'w':
            movebody();
            movesnake(0, -1);
            foodsystem(tailx, taily);
            break;

        case 's':
            movebody();
            movesnake(0, 1);
            foodsystem(tailx, taily);
            break;

        case 'a':
            movebody();
            movesnake(-1, 0);
            foodsystem(tailx, taily);
            break;

        case 'd':
            movebody();
            movesnake(1, 0);
            foodsystem(tailx, taily);
            break;

        case 'e':
            game_status = 1;
            break;

        default:
            break;
    }

    while (move != '\n') {
        move = getchar();
    }
}
void drawfood() {

    for(int i=0; i<FOODSMAX; i++) {
        if( !food[i].consumed ) {
            board[food[i].coordy][food[i].coordx] = 'F';
        }
    }
}

void placefood() {
    int isSomethingThere;

    for (int i = 0; i < FOODSMAX; i++) {

        do {
            isSomethingThere = 1;

            food[i].coordx = 1 + rand() % (WIDTH-2);
            food[i].coordy = 1 + rand() % (HEIGHT-2);

            // Check if food overlaps with snake
            for (int j = 0; j < snake.length; j++) {
                if (food[i].coordx == snake.coordx[j] &&
                    food[i].coordy == snake.coordy[j]) {
                    isSomethingThere = 0;
                    break;
                }
            }

            // Check if food overlaps with another food
            for (int j = 0; j < i; j++) {
                if (food[i].coordx == food[j].coordx &&
                    food[i].coordy == food[j].coordy) {
                    isSomethingThere = 0;
                    break;
                }
            }

        } while (!isSomethingThere);

        food[i].consumed = 0;
    }
}

void snakedeath(void) {

    if (snake.coordx[0] <= 0 || snake.coordx[0] >= WIDTH-1 ||
        snake.coordy[0] <= 0 || snake.coordy[0] >= HEIGHT-1) {
        game_status = 1;
        return;
    }

    for (int i = 1; i < snake.length; i++) {
        if (snake.coordx[0] == snake.coordx[i] && snake.coordy[0] == snake.coordy[i]) {
            game_status = 1;
            return;
        }
    }
}


void gamestart(void) {
     srand(time(0));

     spawnpoint();
    placefood();
    

    while (!game_status) {
        clrscreen();
        printf("=============================\n");
        printf("|      SNAKE GAME START      |\n");
        printf("=============================\n");
        printf("\n---------------------------------\n\n");
        printf("Type WASD to Move Your Snake! Use E to Exit :]\n Score: %d\n\n", snake.length);

        fillgboard();
        drawsnake();
        drawfood();
        printgboard();
        playermoves();
        snakedeath();
    }
    printf("you lost");
}

void easy(void) {
    clrscreen();
    gamestart();
}

void difficult(void) {
    clrscreen();
    gamestart();
}


int main(void) {
    startmenu();
    return 0;
}
