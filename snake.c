#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>

int width = 20, height = 20;
int x, y, foodX, foodY, score;
int gameOver;

int tailX[100], tailY[100];
int nTail=0;

int dir;

void logo() {
    char str[]="Created by Mujtaba Asim!";
    for (int i=0;i<24;i++)
    {
       printf("%c", str[i]);
       for(int j=0;j<40000000;j++){}
    }
}

void Setup() {
    gameOver = 0;
    dir = 0;   
    x = width / 2;
    y = height / 2;
    foodX = rand() % (width - 2) + 1;
    foodY = rand() % (height - 2) + 1;
    score = 0;
}

void Draw() {
    system("cls");

    for (int i = 0; i < width + 2; i++)
    {
        printf("#");
    }
    printf("\n");

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0)
                printf("#");

            if (i == y && j == x)
                printf("O");
            else if (i == foodY && j == foodX)
                printf("*");
            else {
                int printTail = 0;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf("o");
                        printTail = 1;
                        break;
                    }
                }
                if (printTail!=1)
                    printf(" ");
            }

            if (j == width - 1)
                printf("#");
        }
        printf("\n");
    }

    for (int i = 0; i < width + 2; i++)
        printf("#");
    printf("\n");

    printf("Score: %d\n", score);
}

void Input() {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == 'a') dir = 1;   
        else if (ch == 'd') dir = 2;
        else if (ch == 'w') dir = 3; 
        else if (ch == 's') dir = 4; 
        else if (ch == 'x') gameOver = 1;
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    
    if (dir == 1) x--;       
    else if (dir == 2) x++;
    else if (dir == 3) y--;
    else if (dir == 4) y++;

    if (x < 0 || x >= width || y < 0 || y >= height)
        gameOver = 1;

    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = 1;
    }


    if (x == foodX && y == foodY) {
        score += 10;
        foodX = rand() % (width - 2) + 1;
        foodY = rand() % (height - 2) + 1;
        nTail++;
    }
}

int main() {

    logo();

    Setup();

    while (gameOver!=1) {
        Draw();
        Input();
        Logic();
        Sleep(100);
    }
       
    char ch;

    system("cls");
    printf("Game Over!\n");
    printf("Final Score: %d\n\n", score);

    FILE *fp;
    int highscore=0;

    fp=fopen("C:\\VSCode\\C\\snakegame\\score.txt","r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    
    fscanf(fp,"%d",&highscore);
    fclose(fp);

    if (score>highscore)
    {
    fp=fopen("C:\\VSCode\\C\\snakegame\\score.txt","w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    fprintf(fp,"%d",score);    
    fclose(fp);
    }

    fp = fopen("C:\\VSCode\\C\\snakegame\\score.txt", "r");
if (fp != NULL) {
    int scoreFromFile;
    fscanf(fp, "%d", &scoreFromFile);
    printf("Highest Score: %d\n", scoreFromFile);
    fclose(fp);
}

getchar();
    return 0;
}
