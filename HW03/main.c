#include <stdio.h>
#include <math.h>
#include <Windows.h>

#define PI 3.14159226535897

void moveCursor(int x, int y)
{
    printf("\x1b[%d;%dH", y, x);
}

//매개변수 isExploded
//0: 폭발전 폭탄
//1: 폭발함
void printBomb(int isExploded)
{
    //폭탄은 항상 7칸
    if (isExploded)
    {
        printf("\x1b[A^^^^^^^");
        printf("\x1b[B\x1b[7D!!BAM!!");
        printf("\x1b[B\x1b[7D^^^^^^^");
    }
    else
        printf("(  b  )");
}

int main()
{
    // 여기부터 코드를 작성하세요----------------------   
    int pathX[200], pathY[200];
    int pathLength = 0;

    int currentX = 14;
    int currentY = 9;

    int directions[] = { 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3 };
    int steps[] = { 2, 2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12 };

    for (int i = 0; i < 12; i++)
    {
        int dir = directions[i];
        int stp = steps[i];

        for (int j = 0; j < stp; j++)
        {
            if (dir == 0) currentY++;
            else if (dir == 1) currentX++;
            else if (dir == 2) currentY--;
            else if (dir == 3) currentX--;

            pathX[pathLength] = currentX;
            pathY[pathLength] = currentY;
            pathLength++;
        }
    }

    for (int i = 0; i < pathLength; i++)
    {
        moveCursor(pathX[i], pathY[i]);
        printf("#");
    }

    int bombX = pathX[pathLength - 1];
    int bombY = pathY[pathLength - 1];
    moveCursor(bombX, bombY);
    printBomb(0);

    int sparkX = 14;
    int sparkY = 9;
    moveCursor(sparkX, sparkY);
    printf("*");

    for (int i = 0; i < pathLength; i++)
    {
        Sleep(200);

        moveCursor(sparkX, sparkY);
        printf(" ");

        sparkX = pathX[i];
        sparkY = pathY[i];

        moveCursor(sparkX, sparkY);
        printf("*");
    }

    Sleep(200);
    moveCursor(bombX, bombY);
    printBomb(1);



    // 여기까지 코드를 작성하세요----------------------   
    moveCursor(10, 20);
    return 0;
}
