
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 15
#define WIDTH 15
#define SNAKELENGTH ((HEIGHT * WIDTH) / 2)
#define FOODSMAX ((HEIGHT * WIDTH) / 10)
#define PLAYING 0
#define LOST    1
#define QUIT    2
#define WIN     3
#define GATEX 14
#define GATEY 7

char board[HEIGHT][WIDTH];
int game_status = PLAYING;

int food_count = 0;
int food_eaten = 0;
int gate_active = 0;
int gate_touched = 0;

void clrscreen(void);
void startmenu(void);
void choosediff(void);
void displayinstruk(void);
void easy(void);
void difficult(void);
void fillgboard(void);
void printgboard(void);
void spawnpoint(void);
void drawsnake(void);
void movesnake(int changex, int changey);
void movebody(void);
void foodsystem(int tailx, int taily);
void playermoves(void);
void drawfood(void);
void placefood(void);
void snakedeath(void);
void statuscheck(void);
void gamestart(void);

struct Snake {
    int length;
    int coordx[SNAKELENGTH];
    int coordy[SNAKELENGTH];
} snake;

struct Food {
    int coordx;
    int coordy;
    int consumed;
} food[FOODSMAX];

void startmenu(void) {

    int choice;

    do {
        clrscreen();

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

        while (getchar() != '\n');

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
                printf("Invalid option! Please Try Again.\n");
                printf("Press ENTER to continue...");
                getchar();
                break;
        }

    } while (choice != 3);
}


void choosediff(void) {

    int choice;

    for (;;) {

        clrscreen();

        printf("=============================\n");
        printf("| CHOOSE YOUR DIFFICULTY    |\n");
        printf("=============================\n");
        printf("Choose An Option:\n");
        printf("(1) EASY mode\n");
        printf("(2) DIFFICULT mode\n");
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
                return;

            case 2:
                difficult();
                return;

            case 3:
                clrscreen();
                return;

            default:
                printf("Invalid option! Please Try Again.\n");
                printf("Press ENTER to continue...");
                getchar();
                break;
        }
    }
}


void displayinstruk(void) {

    int choice;

    for (;;) {

        clrscreen();

        printf("=============================\n");
        printf("|    PLAYER INSTRUCTIONS    |\n");
        printf("=============================\n");

        printf("Use W A S D to move your snake.\n");
        printf("Eat the F food to grow longer.\n");
        printf("Don't hit the walls or your own body.\n");
        printf("Eat all the food to activate the gate.\n");
        printf("Reach the $ gate with your entire snake to win.\n");
        printf("Press E to quit the game.\n\n");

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
                return;

            case 2:
                printf("EXITING THE GAME NOW...\n");
                exit(0);

            default:
                printf("Invalid option! Please Try Again.\n");
                printf("Press ENTER to continue...");
                getchar();
                break;
        }
    }
}

void fillgboard(void) {

    int cl, rw;

    for (cl = 0; cl < HEIGHT; cl++) {

        for (rw = 0; rw < WIDTH; rw++) {

            if (cl == 0 || rw == 0 ||
                cl == HEIGHT - 1 || rw == WIDTH - 1) {

                board[cl][rw] = '#';
            }

            else {

                board[cl][rw] = ' ';
            }
        }
    }

    if (gate_active) {

        board[GATEY][GATEX] = '$';
    }
}


void printgboard(void) {

    int cl, rw;

    for (cl = 0; cl < HEIGHT; cl++) {

        for (rw = 0; rw < WIDTH; rw++) {

            printf("%c ", board[cl][rw]);
        }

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

    food_eaten = 0;
    food_count = 0;

    gate_active = 0;
    gate_touched = 0;

    game_status = PLAYING;
}


void drawsnake(void) {

    for (int i = snake.length - 1; i > 0; i--) {

        board[snake.coordy[i]][snake.coordx[i]] = 'o';
    }

    board[snake.coordy[0]][snake.coordx[0]] = '@';
}


void movesnake(int changex, int changey) {

    snake.coordx[0] += changex;
    snake.coordy[0] += changey;
}


void movebody(void) {

    for (int i = snake.length - 1; i > 0; i--) {

        snake.coordx[i] = snake.coordx[i - 1];
        snake.coordy[i] = snake.coordy[i - 1];
    }
}


void foodsystem(int tailx, int taily) {

    for (int i = 0; i < food_count; i++) {

        if (!food[i].consumed &&
            food[i].coordx == snake.coordx[0] &&
            food[i].coordy == snake.coordy[0]) {

            food[i].consumed = 1;

            food_eaten++;
            if (snake.length < SNAKELENGTH) {

                snake.coordx[snake.length] = tailx;
                snake.coordy[snake.length] = taily;

                snake.length++;
            }
            if (food_eaten == food_count) {

                gate_active = 1;
            }

            return;
        }
    }
}


void playermoves(void) {

    int move;

    int tailx = snake.coordx[snake.length - 1];
    int taily = snake.coordy[snake.length - 1];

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
            game_status = QUIT;
            break;

        default:
            break;
    }

    if (gate_active &&
        snake.coordx[0] == GATEX &&
        snake.coordy[0] == GATEY) {

        gate_touched = 1;
    }

    if (gate_active && gate_touched &&
        snake.coordx[snake.length - 1] == GATEX &&
        snake.coordy[snake.length - 1] == GATEY) {

        game_status = WIN;
    }

    while (move != '\n' && move != EOF) {

        move = getchar();
    }
}



void drawfood(void) {

    for (int i = 0; i < food_count; i++) {

        if (!food[i].consumed) {

            board[food[i].coordy][food[i].coordx] = 'F';
        }
    }
}


void placefood(void) {

    int valid;

    food_count = 1 + rand() % FOODSMAX;

    for (int i = 0; i < food_count; i++) {

        do {

            valid = 1;

            food[i].coordx = 1 + rand() % (WIDTH - 2);
            food[i].coordy = 1 + rand() % (HEIGHT - 2);

            for (int j = 0; j < snake.length; j++) {

                if (food[i].coordx == snake.coordx[j] &&
                    food[i].coordy == snake.coordy[j]) {

                    valid = 0;
                    break;
                }
            }

            for (int j = 0; j < i; j++) {

                if (food[i].coordx == food[j].coordx &&
                    food[i].coordy == food[j].coordy) {

                    valid = 0;
                    break;
                }
            }

        } while (!valid);

        food[i].consumed = 0;
    }
}


void snakedeath(void) {

    if (game_status != PLAYING) {

        return;
    }

    if (snake.coordx[0] <= 0 ||
        snake.coordx[0] >= WIDTH - 1 ||
        snake.coordy[0] <= 0 ||
        snake.coordy[0] >= HEIGHT - 1) {

        if (!(gate_active &&
              snake.coordx[0] == GATEX &&
              snake.coordy[0] == GATEY)) {

            game_status = LOST;
            return;
        }
    }

    for (int i = 1; i < snake.length; i++) {

        if (snake.coordx[0] == snake.coordx[i] &&
            snake.coordy[0] == snake.coordy[i]) {

            game_status = LOST;
            return;
        }
    }
}



void statuscheck(void) {

    if (game_status == WIN) {

        printf("=============================\n");
        printf("|       YOU WIN!            |\n");
        printf("=============================\n");

        printf("Congratulations! You reached the gate!\n");
    }

    else if (game_status == QUIT) {

        printf("You quit the game.\n");
    }

    else {

        printf("You lost.\n");
    }

    printf("Final snake length: %d\n", snake.length);
    printf("Food eaten: %d/%d\n", food_eaten, food_count);

    printf("\nPress ENTER to return to the menu...");

    while (getchar() != '\n' && !feof(stdin));
}



void gamestart(void) {

    spawnpoint();

    placefood();

    while (game_status == PLAYING) {

        clrscreen();

        printf("=============================\n");
        printf("|      SNAKE GAME START     |\n");
        printf("=============================\n");

        printf("\n---------------------------------\n\n");

        printf("Type WASD to Move Your Snake! Use E to Exit :]\n");

        printf("Food eaten: %d/%d\n", food_eaten, food_count);
        printf("Snake length: %d\n\n", snake.length);

        if (gate_active) {

            printf("GATE ACTIVATED! Reach the $ to win!\n\n");
        }

        fillgboard();

        drawsnake();

        drawfood();

        printgboard();

        playermoves();

        snakedeath();
    }

    clrscreen();

    statuscheck();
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

    srand(time(0));

    startmenu();

    return 0;
}
