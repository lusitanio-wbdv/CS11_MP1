
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 15
#define WIDTH 15
#define SNAKELENGTH ((HEIGHT * WIDTH) / 2)
#define FOODSMAX 10
#define BLOCKSMAX 15
#define PLAYING 0
#define LOST    1
#define QUIT    2
#define WIN     3
#define DOORX 14
#define DOORY 7

char board[HEIGHT][WIDTH];

int game_status = PLAYING;
int foodcount = 0;
int userchoicefood = 0;
int foodeaten = 0;
int blockcount = 0;
int userchoiceblock = 0;
int blocktouched = 0;
int dooropen = 0;
int doortouched = 0;
int points = 0;

void clrscreen(void);
void startmenu(void);
void choosediff(void);
void displayinstruk(void);
void askfood(void);
void askblock(void);
void easy(void);
void difficult(void);
void fillgboard(void);
void printgboard(void);
void spawnpoint(void);
void drawsnake(void);
void movesnake(int changex, int changey);
void movebody(void);
void foodsystem(int bodyx, int bodyy);
void playermoves(void);
void drawfood(void);
void placefood(void);
void drawblock(void);
void placeblock(void);
void snakedeath(void);
void statuscheck(void);
void gamestartez(void);
void gamestartdiff(void);

struct Snake {
    int length;
    int coordx[SNAKELENGTH];
    int coordy[SNAKELENGTH];
    int passed[SNAKELENGTH];
} snake;

struct Food {
    int coordx;
    int coordy;
    int consumed;
} food[FOODSMAX];

struct Block {
    int coordx;
    int coordy;
} block[BLOCKSMAX];

void startmenu(void) {
    int choice = 0;
    do {
        clrscreen();
        printf("=============================\n");
        printf("| Welcome To The Snake Game |\n");
        printf("=============================\n\n");
        printf("Choose An Option:\n");
        printf("(1) START GAME\n");
        printf("(2) INSTRUCTIONS\n");
        printf("(3) EXIT GAME\n");
        printf("> ");

        if (scanf("%d", &choice) != 1) {
            printf("INVALID INPUT. PLEASE ENTER FROM THE CHOICES.\n");
            while (getchar() != '\n');
            printf("PRESS ENTER TO CONTINUE...\n");
            getchar();
            choice = 0;
            continue;
        }
        else {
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
                    printf("INVALID INPUT. PLEASE ENTER FROM THE CHOICES.\n");
                    printf("PRESS ENTER TO CONTINUE...");
                    getchar();
                    break;
            }
        }
    } while (choice != 3);
}

void askfood(void) {
    int isFoodtrue = 0;
    do {
        printf("\nHow Much Food Would You Like? Choose From 1 to 10.\n");
        printf("> ");
        if (scanf("%d", &userchoicefood) != 1) {
            printf("INVALID INPUT. PLEASE ENTER A NUMBER.\n");
            while (getchar() != '\n');
            isFoodtrue = 0;
        }
        else {
            while (getchar() != '\n');
            if (userchoicefood >= 1 && userchoicefood <= FOODSMAX) {
                isFoodtrue = 1;
            }
            else {
                printf("INVALID INPUT. PLEASE ENTER FROM 1 TO 10.\n");
                isFoodtrue = 0;
            }
        }
    } while (isFoodtrue == 0);
}

void askblock(void) {
     int isBlocktrue = 0;
    do {
        printf("\nHow Many Obstacle Blocks Would You Like To Spawn? Choose From 5 to 15.\n");
        printf("> ");
        if (scanf("%d", &userchoiceblock) != 1) {
            printf("INVALID INPUT. PLEASE ENTER A NUMBER.\n");
            while (getchar() != '\n');
            isBlocktrue = 0;
        }
        else {
            while (getchar() != '\n');
            if (userchoiceblock >= 5 && userchoiceblock <= BLOCKSMAX) {
                isBlocktrue = 1;
            }
            else {
                printf("INVALID INPUT. PLEASE ENTER FROM 5 TO 15.\n");
                isBlocktrue = 0;
            }
        }
    } while (isBlocktrue == 0);
}

void choosediff(void) {
    int choice = 0;
    do {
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
            printf("INVALID INPUT. PLEASE ENTER FROM THE CHOICES.\n");
            while (getchar() != '\n');
            printf("PRESS ENTER TO CONTINUE...");
            getchar();
            choice = 0;
            continue;
        }




        while (getchar() != '\n');




        switch (choice) {
            case 1:
                clrscreen();
                printf("=============================\n");
                printf("|          EASY MODE        |\n");
                printf("=============================\n\n");
                askfood();
                easy();
                return;
            case 2:
                clrscreen();
                printf("=============================\n");
                printf("|       DIFFICULT MODE      |\n");
                printf("=============================\n\n");
                askfood();
                askblock();
                difficult();
                return;
            case 3:
                return;
            default:
                printf("INVALID INPUT. PLEASE ENTER FROM THE CHOICES.\n");
                printf("PRESS ENTER TO CONTINUE...");
                getchar();
                break;
        }




    } while (choice != 3);
}

void displayinstruk(void) {
    int choice = 0;
    do {
        clrscreen();
        printf("=============================\n");
        printf("|    PLAYER INSTRUCTIONS    |\n");
        printf("=============================\n\n");
        printf("\nWelcome To The SNAKE GAME! Please Follow These Instructions To Play.\n");
        printf("The SNAKE GAMES has two modes: EASY and DIFFICULT\n\n");
        printf("EASY MODE:\n\n In EASY MODE, you will be asked to give an amount of food from 1 to 10.\n");
        printf("After choosing, the SNAKE GAME will start!\n");
        printf("Type WASD/wasd at the bottom of the game board to control your snake \n");
        printf("After typing your move, press ENTER to move the snake. \n");
        printf("TO WIN: After eating all of the food, a DOOR will activate. \n");
        printf("Make sure to have your entire snake go through this DOOR!\n\n");
        printf("DIFFICULT MODE:\n\n In DIFFICULT MODE, you will be asked to\n");
        printf("give an amount of food from 1 to 10 AND blocks from 5 to 15.\n");
        printf("After choosing, the SNAKE GAME will start!\n");
        printf("Type WASD/wasd at the bottom of the game board to control your snake \n");
        printf("After typing your move, press ENTER to move the snake. \n");
        printf("TO WIN: After eating all of the food, a DOOR will activate. \n");
        printf("Make sure to have your entire snake go through this DOOR!\n");
        printf("\n\n HAPPY PLAYING! \n");
        printf("\nRETURN TO MENU?\n");
        printf("(1) YES\n");
        printf("(2) EXIT GAME\n");
        printf("> ");

        if (scanf("%d", &choice) != 1) {
            printf("INVALID INPUT. PLEASE ENTER FROM THE CHOICES.\n");
            while (getchar() != '\n');
            printf("PRESS ENTER TO CONTINUE...");
            getchar();
            choice = 0;
            continue;
        }
        else {
            while (getchar() != '\n');
            switch (choice) {
                case 1:
                    clrscreen();
                    return;
                case 2:
                    printf("EXITING THE GAME NOW...\n");
                    exit(0);
                default:
                    printf("INVALID INPUT. PLEASE ENTER FROM THE CHOICES.\n");
                    printf("PRESS ENTER TO CONTINUE...");
                    getchar();
                    break;
            }
        }
    } while (choice != 1);
}

void fillgboard(void) {
    int cl, rw;
    for (cl = 0; cl < HEIGHT; cl++) {
        for (rw = 0; rw < WIDTH; rw++) {
            if (cl == DOORY && rw == DOORX && dooropen) {
                board[cl][rw] = '$';
            }
            else if (cl == 0 || rw == 0 || cl == HEIGHT - 1 || rw == WIDTH - 1) {
                board[cl][rw] = '#';
            }
            else {
                board[cl][rw] = ' ';
            }
        }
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
    snake.passed[0] = 0;
    foodeaten = 0;
    foodcount = 0;
    dooropen = 0;
    doortouched = 0;
    points = 0;
    game_status = PLAYING;
}

void drawsnake(void) {
    for (int i = snake.length - 1; i > 0; i--) {
        if (snake.coordx[i] >= 0 && snake.coordx[i] < WIDTH && snake.coordy[i] >= 0 && snake.coordy[i] < HEIGHT) {
            board[snake.coordy[i]][snake.coordx[i]] = 'o';
        }
        else{
        }
    }
    if (snake.coordx[0] >= 0 && snake.coordx[0] < WIDTH && snake.coordy[0] >= 0 && snake.coordy[0] < HEIGHT) {
        board[snake.coordy[0]][snake.coordx[0]] = '@';
    }
    else{
    }
}

void movesnake(int changex, int changey) {
    snake.coordx[0] += changex;
    snake.coordy[0] += changey;
}

void movebody(void) {
    for (int i = snake.length - 1; i > 0; i--) {
        snake.coordx[i] = snake.coordx[i - 1];
        snake.coordy[i] = snake.coordy[i - 1];
        snake.passed[i] = snake.passed[i - 1];
    }
}

void foodsystem(int bodyx, int bodyy) {
    for (int i = 0; i < foodcount; i++) {
        if (!food[i].consumed && food[i].coordx == snake.coordx[0] && food[i].coordy == snake.coordy[0]) {
            food[i].consumed = 1;
            foodeaten++;
            points += 5;
            if (snake.length < SNAKELENGTH) {
                snake.coordx[snake.length] = bodyx;
                snake.coordy[snake.length] = bodyy;
                snake.passed[snake.length] = 0;
                snake.length++;
            }
            else{
            }
            if (foodeaten == foodcount) {
                dooropen = 1;
            }
            else{
            }
            return;
        }
        else {
            continue;
        }
    }
}

void playermoves(void) {
    int move;
    int oldx = snake.coordx[0];
    int oldy = snake.coordy[0];
    int bodyx = snake.coordx[snake.length - 1];
    int bodyy = snake.coordy[snake.length - 1];

    move = getchar();

    if (move == 'e' || move == 'E') {
        game_status = QUIT;
        return;
    }
    else{
    }

    if (doortouched && move != 'd' && move != 'D') {
        while (move != '\n') {
            move = getchar();
        }
        return;
    }
    else{
    }

    switch (move) {
        case 'w':
        case 'W':
            movebody();
            movesnake(0, -1);
            foodsystem(bodyx, bodyy);
            break;
        case 's':
        case 'S':
            movebody();
            movesnake(0, 1);
            foodsystem(bodyx, bodyy);
            break;
        case 'a':
        case 'A':
            movebody();
            movesnake(-1, 0);
            foodsystem(bodyx, bodyy);
            break;
        case 'd':
        case 'D':
            movebody();
            movesnake(1, 0);
            foodsystem(bodyx, bodyy);
            break;
        default:
            break;
    }

    if (game_status == PLAYING && dooropen) {
        if (snake.coordx[0] == DOORX && snake.coordy[0] == DOORY) {
            snake.passed[0] = 1;
        }
        else{
        }

        if (oldx == DOORX && oldy == DOORY && snake.coordx[0] == WIDTH && snake.coordy[0] == DOORY) {
            doortouched = 1;
        }
        else{
        }
        if (doortouched) {
            int allpassed = 1;
            for (int i = 0; i < snake.length; i++) {
                if (snake.passed[i] == 0) {
                    allpassed = 0;
                    break;
                }
                else{
                }
            }
            if (allpassed == 1) {
                game_status = WIN;
            }
            else{
            }
        }
        else{
        }
    }
    else{
    }
    while (move != '\n') {
        move = getchar();
    }
}

void drawfood(void) {
    for (int i = 0; i < foodcount; i++) {
        if (!food[i].consumed) {
            board[food[i].coordy][food[i].coordx] = 'F';
        }
        else{
        }
    }
}

void placefood(void) {
    int isSomethingThere;
    foodcount = userchoicefood;
    for (int i = 0; i < foodcount; i++) {
        do {
            isSomethingThere = 1;
            food[i].coordx = 1 + rand() % (WIDTH - 2);
            food[i].coordy = 1 + rand() % (HEIGHT - 2);
            for (int j = 0; j < snake.length; j++) {
                if (food[i].coordx == snake.coordx[j] && food[i].coordy == snake.coordy[j]) {
                    isSomethingThere = 0;
                    break;
                }
                else{
                }
            }

            if (isSomethingThere == 1) {
                for (int j = 0; j < i; j++) {
                    if (food[i].coordx == food[j].coordx && food[i].coordy == food[j].coordy) {
                        isSomethingThere = 0;
                        break;
                    }
                    else{
                    }
                }
            }
        } while (isSomethingThere == 0);
        food[i].consumed = 0;
    }
}

void drawblock(void) {
    for (int i = 0; i < blockcount; i++) {
        board[block[i].coordy][block[i].coordx] = '|';
    }
}

void placeblock(void) {
    int isSomethingThere;
    blockcount = userchoiceblock;
    for (int i = 0; i < blockcount; i++) {
        do {
            isSomethingThere = 1;
            block[i].coordx = 1 + rand() % (WIDTH - 2);
            block[i].coordy = 1 + rand() % (HEIGHT - 2);
            for (int j = 0; j < snake.length; j++) {
                if (block[i].coordx == snake.coordx[j] && block[i].coordy == snake.coordy[j]) {
                    isSomethingThere = 0;
                    break;
                }
                else{
                }
            }

            for (int j = 0; j < foodcount; j++) {
                if (block[i].coordx == food[j].coordx && block[i].coordy == food[j].coordy) {
                    isSomethingThere = 0;
                    break;
                }
                else{
                }
            }
            if (isSomethingThere == 1) {
                for (int j = 0; j < i; j++) {
                    if (block[i].coordx == block[j].coordx && block[i].coordy == block[j].coordy) {
                        isSomethingThere = 0;
                        break;
                    }
                    else{
                    }
                }
            }
            else{
            }
        } while (isSomethingThere == 0);
    }
}


void snakedeath(void) {
    if (game_status != PLAYING) {
        return;
    }
    else{
    }

    if (snake.coordx[0] <= 0 || snake.coordy[0] <= 0 || snake.coordy[0] >= HEIGHT - 1) {
        game_status = LOST;
        return;
    }
    else{
    }

    if (snake.coordx[0] >= WIDTH - 1) {
        if (!(dooropen && snake.coordx[0] == DOORX && snake.coordy[0] == DOORY) &&
            !(doortouched && snake.coordx[0] >= WIDTH && snake.coordy[0] == DOORY)) {
            game_status = LOST;
            return;
        }
        else{
        }
    }
    else{
    }

    for (int i = 1; i < snake.length; i++) {
        if (snake.coordx[0] == snake.coordx[i] && snake.coordy[0] == snake.coordy[i]) {
            game_status = LOST;
            return;
        }
        else{
        }
    }
 
    blockcount = userchoiceblock;
    for (int i = 0; i < blockcount; i++) {
        if (snake.coordx[0]== block[i].coordx && snake.coordy[0] == block[i].coordy) {
            game_status = LOST;
            return;
        }
        else{
        }
    }
    return;
}

void statuscheck(void) {
    if (game_status == WIN) {
        printf("=============================\n");
        printf("|       YOU WIN!            |\n");
        printf("=============================\n");
        printf("Congratulations! Your entire snake passed through the gate!\n");
    }
    else if (game_status == LOST) {
        printf("=============================\n");
        printf("|       GAME OVER           |\n");
        printf("=============================\n");
        printf("You lost!\n");
    }
    else{
    }
    printf("Total Points: %d\n", points);
    printf("\nPress ENTER to return to the menu...");
    while (getchar() != '\n');
}

void gamestartez(void) {
    spawnpoint();
    placefood();
    while (game_status == PLAYING) {
        clrscreen();
        printf("=============================\n");
        printf("|      SNAKE GAME START     |\n");
        printf("=============================\n\n");
        printf("\n---------------------------------\n\n");
        printf("Type WASD to Move Your Snake! Use E to RETURN TO MENU :]\n");
        printf("Total Points: %d\n\n", points);
        if (dooropen) {
            printf("GATE ACTIVATED! GO THROUGH $ DOOR TO WIN!\n\n");
        }
        else{
        }
        fillgboard();
        drawsnake();
        drawfood();
        printgboard();
        playermoves();
        if (game_status == QUIT) {
            return;
        }
        else{
        }
        snakedeath();
    }
    clrscreen();
    statuscheck();
}

void gamestartdiff(void) {
    spawnpoint();
    placefood();
    placeblock();

    while (game_status == PLAYING) {
        clrscreen();
        printf("=============================\n");
        printf("|      SNAKE GAME START     |\n");
        printf("=============================\n\n");
        printf("\n---------------------------------\n\n");
        printf("Type WASD to Move Your Snake! Use E to RETURN TO MENU :]\n");
        printf("Total Points: %d\n\n", points);
        if (dooropen) {
            printf("GATE ACTIVATED! GO THROUGH $ DOOR TO WIN!\n\n");
        }
        else{
        }
        fillgboard();
        drawsnake();
        drawfood();
        drawblock();
        printgboard();
        playermoves();
        if (game_status == QUIT) {
            return;
        }
        else{
        }
        snakedeath();
    }
    clrscreen();
    statuscheck();
}

void easy(void) {
    clrscreen();
    gamestartez();
}

void difficult(void) {
    clrscreen();
    gamestartdiff();
}

int main(void) {
    srand(time(0));
    startmenu();
    return 0;
}



