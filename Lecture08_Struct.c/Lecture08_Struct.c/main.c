#include <stdio.h>
#include <stdlib.h> 
#include <conio.h>  
#include <windows.h> 
#include <time.h>   

struct Fish
{
    char* name;
    char* talk;
    char* answer;
    char* talk_O;
    char* talk_X;
};

void read_score(int* gamecount, int* correctcount) {
    FILE* file = fopen("score.txt", "r");
    if (file == NULL) {
        *gamecount = 0;
        *correctcount = 0;
    }
    else {
        fscanf(file, "%d %d", gamecount, correctcount);
        fclose(file);
    }
}

void write_score(int gamecount, int correctcount) {
    FILE* file = fopen("score.txt", "w");
    if (file != NULL) {
        fprintf(file, "%d %d", gamecount, correctcount);
        fclose(file);
    }
    else {
        printf("!! 점수 파일 쓰기 오류 !!\n");
    }
}

void dots()
{
    for (int i = 0; i < 5; i++)
    {
        printf(".");
        Sleep(500);
    }
}

void log_result(const char* name, const char* result) {
    FILE* file = fopen("log.txt", "a");
    if (file != NULL) {
        fprintf(file, "%s\n%s\n", name, result);
        fclose(file);
    }
}


void play_game(struct Fish fishes[5])
{
    int gamecount = 0;
    int correctcount = 0;
    read_score(&gamecount, &correctcount);

    gamecount++;
    printf("\n%d번째 게임을 시작합니다.\n", gamecount);

    printf("입질이 오는 중");
    dots();

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 10);
    printf("\n입질이 왔다!!!!\n");
    SetConsoleTextAttribute(hConsole, 7);

    srand(time(NULL));
    int fishIndex = rand() % 5;
    struct Fish selectedFish = fishes[fishIndex];

    printf("\n%s : %s\n", selectedFish.name, selectedFish.talk);

    char Answer;
    do
    {
        printf("정답을 입력하세요 (A/B/C/D) : ");
        Answer = _getch();

        if (Answer >= 'a' && Answer <= 'd') {
            Answer = Answer - 32;
        }

        printf("%c\n", Answer);

        if (Answer < 'A' || Answer > 'D') {
            printf("잘못된 입력입니다. A, B, C, D 중 하나를 입력하세요.\n");
        }
    } while (Answer < 'A' || Answer > 'D');

    if (Answer == selectedFish.answer[0]) {
        printf("%s\n", selectedFish.talk_O);
        correctcount++;
        log_result(selectedFish.name, "O");
    }
    else {
        printf("%s\n", selectedFish.talk_X);
        log_result(selectedFish.name, "X");
    }

    write_score(gamecount, correctcount);

    printf("정답률: %d/%d\n", correctcount, gamecount);
}


int main()
{
    SetConsoleTitleA("C언어 낚시 게임");

    struct Fish fishes[5] = {
       { "상어", "1+1 = ? (A) 1 (B) 2 (C) 3 (D) 4", "B", "정답!", "땡!" },
       { "고래", "2+3 = ? (A) 3 (B) 4 (C) 5 (D) 6", "C", "맞았어!", "틀" },
       { "돌고래", "4+5 = ? (A) 7 (B) 8 (C) 9 (D) 10", "C", "맞", "틀 },
       { "고등어", "1+3 = ? (A) 2 (B) 3 (C) 4 (D) 5", "C", "맞", "틀" },
       { "금붕어", "2+9 = ? (A) 10 (B) 11 (C) 12 (D) 13", "B", "맞", "틀" }
    };

    printf("찌를 던진다 (Y/N) > ");
    char yn;
    do
    {
        yn = _getch();
    } while (yn != 'Y' && yn != 'y' && yn != 'N' && yn != 'n');

    printf("%c\n", yn);

    if (yn == 'Y' || yn == 'y')
    {
        play_game(fishes);
    }
    else
    {
        printf("게임이 종료되었습니다.\n");
    }

    printf("\n아무 키나 누르면 종료됩니다...");
    _getch();

    return 0;
}