#include <stdio.h>
#include <stdlib.h>

// the size of the 2 dimensional array
#define HEIGHT 15
#define WIDTH  15
// for the snake to be able to fit within the 2d array, the dimensions are multiplied then halved
#define SNAKELENGTH ((HEIGHT*WIDTH)/2)

char board[HEIGHT][WIDTH];
int game_status = 0;

struct Snake {
    int length;
    int coordx[SNAKELENGTH];
    int coordy[SNAKELENGTH];
} snake;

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
    for (int i = snake.length - 1; i > 0; i--) {
        snake.coordx[i] = snake.coordx[i-1];
        snake.coordy[i] = snake.coordy[i-1];
    }
    snake.coordx[0] += changex;
    snake.coordy[0] += changey;
}

void usermoves(void) {
    int move = getchar();

    switch (move) {
        case 'w': movesnake( 0, -1); break;
        case 's': movesnake( 0,  1); break;
        case 'a': movesnake(-1,  0); break;
        case 'd': movesnake( 1,  0); break;
        case 'default': game_status = 1;   break;
    }

    while (move != '\n') {
    move = getchar();
    }
}

void snakedeath(void) {
    int i;

    if (snake.coordx[0] <= 0 || snake.coordx[0] >= WIDTH-1 ||
        snake.coordy[0] <= 0 || snake.coordy[0] >= HEIGHT-1) {
        game_status = 1;
        return;
    }

    for (i = 1; i < snake.length; i++) {
        if (snake.coordx[0] == snake.coordx[i] &&
            snake.coordy[0] == snake.coordy[i]) {
            game_status = 1;
            return;
        }
    }
}

void gamestart(void) {
    int repeat, choice;
    spawnpoint();

    while (!game_status) {
        clrscreen();
        printf("=============================\n");
        printf("|      SNAKE GAME START      |\n");
        printf("=============================\n");
        printf("\n---------------------------------\n\n");
        printf("Type WASD to Move Your Snake! Use E to Exit :]\nScore: %d\n\n", snake.length);

        fillgboard();
        drawsnake();
        printgboard();
        usermoves();
        snakedeath();
    }
    printf("\nGame Over! You Have Lost :(\nYou Have Scored: %d\n", snake.length);
    printf("Do You Want To Play Again?\n");
    printf("(1) YES\n");
    printf("(2) NO\n");
    printf("> ");
    scanf("%d",&repeat);
    switch(repeat){
        case 1:
        clrscreen();
        printf("\nChoose Your Difficulty:\n");
        printf("(1) EASY\n");
        printf("(2) DIFFICULT\n");
        printf("> ");
                scanf(" %d", &choice);
                switch(choice){
                    case 1:
                    easy();
                    break;
                    case 2:
                    difficult();
                    break;
                    default:
                    break;
                }
        case 2:
        return 0;
    }
    
    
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
    int start1, start2;

    for (;;) {
        clrscreen();
        printf("=============================\n");
        printf("| Welcome To The Snake Game |\n");
        printf("=============================\n");
        printf("Choose An Option:\n");
        printf("(1) Start Game\n");
        printf("(2) Instructions\n");
        printf("(3) Exit Game\n");
        printf("> ");
        scanf(" %d", &start1);
        switch (start1) {
            case 1:
                printf("\nChoose Your Difficulty:\n");
                printf("(1) EASY\n");
                printf("(2) DIFFICULT\n");
                printf("> ");
                scanf(" %d", &start2)
                switch(start2){
                    case 1:
                    easy();
                    break;
                    case 2:
                    difficult();
                    break;
                    default:
                    break;
                }
            case 2:
                printf("\nMove with w/a/s/d, quit with q.\n");
                printf("Press Enter to go back...");
                getchar();
                break;

            case 3:
                printf("Exiting Game...\n");
                return 0;

            default:
                printf("Invalid option!\n");
                break;
        }
    }
}
