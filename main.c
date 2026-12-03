//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;
static int player_nr;

typedef struct { //구조체로 바꾸기!!했음
 int credit;
 int energy;
 int position;
 char name[MAX_CHARNAME];
 int isGraduate;
 int isExperiment;   //실험중 상태면 1
 int expThreshold;   //실험 성공 기준값 (주사위 눈 1~6)
} smm_player_t;

smm_player_t player[MAX_PLAYER];

//function prototypes
#if 0
float calcAverageGrade(int player); //calculate average grade of the player
#endif
void* findGrade(int p, char *lectureName); //find the grade from the player's grade history
int rolldie(int p); //roll a die (g 입력 시 성적 출력 후 굴림)


//입력 버퍼에 남은 글자를 줄 끝까지 버림 (fflush(stdin) 대신 사용)
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


//generate a new player 이름저장
void generatePlayers(int n, int initEnergy)
{
    int i;
    for (i=0; i<n; i++)
    {
        printf("%i'th player name : ", i+1);
        scanf("%199s", player[i].name);    //MAX_CHARNAME-1 글자까지만 받음
        clearInputBuffer();
        player[i].credit = 0;
        player[i].energy = initEnergy;
        player[i].position = 0;
        player[i].isGraduate = 0;
        player[i].isExperiment = 0;
        player[i].expThreshold = 0;
    }
}


//check if any player is graduated
int isGraduated(void)
{
    int i;
    for (i=0; i<player_nr; i++)
    {
        if (player[i].isGraduate == 1)
            return 1;
    }
    return 0;
}


//print all player status at the beginning of each turn
void printPlayerStatus(void)
{
    int i;
    printf("\n========================== PLAYER STATUS ==========================\n");
    for (i=0; i<player_nr; i++)
    {
        printf("%s : credit %i, energy %i, position %i(%s)",
               player[i].name, player[i].credit, player[i].energy,
               player[i].position,
               smmObj_getBoardGradeName(smmdb_getData(LISTNO_NODE, player[i].position)));
        if (player[i].isExperiment == 1)
            printf(", experimenting (need %i+)", player[i].expThreshold);
        printf("\n");
    }
    printf("===================================================================\n");
}


//print all the grade history of the player
void printGrades(int p) //매개변수 이름이 player면 전역 배열 player[]를 가려서 p로 바꿈
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE+p);

    printf("\n--- %s's grades ---\n", player[p].name);
    for (i=0; i<len; i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE+p, i);
        printf("%s (credit %i) : %s\n",
               smmObj_getBoardGradeName(gradePtr),
               smmObj_getBoardGradeCredit(gradePtr),
               smmObj_getGradeName(smmObj_getBoardGrade(gradePtr)));
    }
    printf("total credit : %i\n", player[p].credit);
}


//find the grade from the player's grade history (없으면 NULL)
void* findGrade(int p, char *lectureName)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE+p);

    for (i=0; i<len; i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE+p, i);
        if (strcmp(smmObj_getBoardGradeName(gradePtr), lectureName) == 0)
            return gradePtr;
    }
    return NULL;
}


//보드에서 실험실 칸의 위치를 찾음 (없으면 -1)
int findLabPosition(void)
{
    int i;
    for (i=0; i<board_nr; i++)
    {
        if (smmObj_getBoardGradeType(smmdb_getData(LISTNO_NODE, i)) == SMMNODE_TYPE_LABORATORY)
            return i;
    }
    return -1;
}


//실험중인 플레이어의 실험 시도 (주사위가 기준값 이상이면 실험 종료, 이번 턴은 이동 X)
void tryExperiment(int p)
{
    void* labPtr = smmdb_getData(LISTNO_NODE, player[p].position);
    int labEnergy = smmObj_getBoardGradeEnergy(labPtr);
    int die_result;

    printf("\n[%s's turn - experimenting at %s, need %i+]",
           player[p].name, smmObj_getBoardGradeName(labPtr), player[p].expThreshold);
    die_result = rolldie(p);

    player[p].energy -= labEnergy;  //시도할 때마다 에너지 소요 (음수 가능)
    printf("die result : %i, energy -%i (now %i)\n", die_result, labEnergy, player[p].energy);

    if (die_result >= player[p].expThreshold)
    {
        player[p].isExperiment = 0;
        printf("%s's experiment succeeded! (can move from next turn)\n", player[p].name);
    }
    else
    {
        printf("%s's experiment failed... stays at %s.\n", player[p].name, smmObj_getBoardGradeName(labPtr));
    }
}


//make player go "step" steps on the board
void goForward(int p, int step)
{
    int i;
    for (i=0; i<step; i++)
    {
        void* boardPtr;

        player[p].position = (player[p].position+1)%board_nr; //끝 칸 다음은 0번(우리집)
        boardPtr = smmdb_getData(LISTNO_NODE, player[p].position);
        printf("%s->", smmObj_getBoardGradeName(boardPtr));

        //집 : 지나가는 순간(멈춰도 포함) 보충 에너지만큼 더해짐
        if (smmObj_getBoardGradeType(boardPtr) == SMMNODE_TYPE_HOME)
        {
            player[p].energy += smmObj_getBoardGradeEnergy(boardPtr);
            printf("(home! energy +%i, now %i)->", smmObj_getBoardGradeEnergy(boardPtr), player[p].energy);

            //졸업 학점 이상 이수하고 집으로 이동하면 즉시 졸업 (남은 칸은 이동 X)
            if (player[p].credit >= GRADUATE_CREDIT)
            {
                player[p].isGraduate = 1;
                printf("\n");
                return;
            }
        }
    }
    printf("\n");
}


int rolldie(int p)
{
    int c;

    //g를 입력해야만 성적을 보여주고 주사위를 굴림, 다른 입력은 다시 물어봄
    while (1)
    {
        printf(" Press g + enter to see grade & roll a die: ");
        c = getchar();
        if (c == EOF)   //입력이 끝나버린 경우 (무한 반복 방지)
            exit(0);
        if (c != '\n')
            clearInputBuffer();

        if (c == 'g')
            break;
        printf(" [only g works!]\n");
    }

    printGrades(p);

    return (rand()%MAX_DIE + 1);
}


//action code when a player stays at a node
void actionNode(int p)
{
    void* boardPtr = smmdb_getData(LISTNO_NODE, player[p].position); //지금 플레이어가 있는 칸
    int type = smmObj_getBoardGradeType(boardPtr);
    char* name = smmObj_getBoardGradeName(boardPtr);
    int credit = smmObj_getBoardGradeCredit(boardPtr);
    int energy = smmObj_getBoardGradeEnergy(boardPtr);

    switch(type)
    {
        case SMMNODE_TYPE_LECTURE:
        {
            int grade;
            void* gradePtr;
            int c;

            //이미 들은 강의면 수강 불가
            if (findGrade(p, name) != NULL)
            {
                printf("%s already took %s. (cannot take again)\n", player[p].name, name);
                break;
            }
            //현재 에너지가 소요 에너지보다 적으면 수강 불가
            if (player[p].energy < energy)
            {
                printf("%s doesn't have enough energy for %s. (need %i, now %i)\n",
                       player[p].name, name, energy, player[p].energy);
                break;
            }

            //수강 혹은 드랍 선택 (t 또는 d만 받음)
            while (1)
            {
                printf("Lecture %s (credit %i, energy %i) : take(t) or drop(d)? ", name, credit, energy);
                c = getchar();
                if (c == EOF)
                    exit(0);
                if (c != '\n')
                    clearInputBuffer();
                if (c == 't' || c == 'd')
                    break;
                printf(" [only t or d works!]\n");
            }
            if (c == 'd')
            {
                printf("%s dropped %s.\n", player[p].name, name);
                break;
            }

            grade = rand()%(SMMMIDE_GRADE_C_MINU+1); //A+(0) ~ C-(8) 중 랜덤
            gradePtr = smmObj_genNodeGradeObj(name, type, credit, energy, grade);
            smmdb_addTail(LISTNO_OFFSET_GRADE+p, gradePtr);

            player[p].credit += credit;
            player[p].energy -= energy;
            printf("%s took lecture %s (grade %s, credit +%i, energy -%i)\n",
                   player[p].name, name, smmObj_getGradeName(grade), credit, energy);
            break;
        }

        //보충 찬스 : 음식카드를 한 장 랜덤으로 골라 보충 에너지를 더함
        case SMMNODE_TYPE_FOODCHANCE:
        {
            void* foodPtr = smmdb_getData(LISTNO_FOODCARD, rand()%food_nr);
            int foodEnergy = smmObj_getBoardGradeEnergy(foodPtr);

            player[p].energy += foodEnergy;
            printf("%s picked food card [%s] : energy %+i (now %i)\n",
                   player[p].name, smmObj_getBoardGradeName(foodPtr), foodEnergy, player[p].energy);
            break;
        }

        //축제 : 축제카드를 한 장 랜덤으로 골라 미션 수행
        case SMMNODE_TYPE_FESTIVAL:
        {
            void* festPtr = smmdb_getData(LISTNO_FESTCARD, rand()%festival_nr);

            printf("%s picked festival card! MISSION : %s\n",
                   player[p].name, smmObj_getBoardGradeName(festPtr));
            printf(" Press enter when the mission is done: ");
            clearInputBuffer();
            break;
        }

        //식당 : 보충 에너지만큼 현재 에너지에 더해짐
        case SMMNODE_TYPE_RESTAURANT:
            player[p].energy += energy;
            printf("%s ate at %s : energy +%i (now %i)\n", player[p].name, name, energy, player[p].energy);
            break;

        //집 : 에너지 보충은 goForward()에서 지나갈 때 이미 처리함 (중복 보충 X)
        case SMMNODE_TYPE_HOME:
            break;

        //실험실 : 그냥 멈추는 것만으로는 실험중 상태가 되지 않음 (실험 시도는 main의 턴 처리에서 함)
        case SMMNODE_TYPE_LABORATORY:
            break;

        //실험 : 실험중 상태로 바뀌면서 실험실로 이동, 성공 기준값을 랜덤으로 정함
        case SMMNODE_TYPE_GOTOLAB:
        {
            int labPos = findLabPosition();

            if (labPos < 0)
            {
                printf("[WARNING] there is no laboratory on the board.\n");
                break;
            }
            player[p].isExperiment = 1;
            player[p].expThreshold = rand()%MAX_DIE + 1;
            player[p].position = labPos;  //바로 이동 (집을 지나가는 게 아니라서 에너지 보충 X)
            printf("%s goes to %s for an experiment! (success if die >= %i)\n",
                   player[p].name,
                   smmObj_getBoardGradeName(smmdb_getData(LISTNO_NODE, labPos)),
                   player[p].expThreshold);
            break;
        }

        default:
            break;
    }
}


//메인함수 여기있음
int main(int argc, const char * argv[]) {

    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int initEnergy;
    int turn = 0;

    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;

    srand(time(NULL));


    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }

    printf("Reading board component......\n");
    //fscanf>4가지 데이터 읽기. 4는 성공적으로 읽은 값의  개수
    while (4 == fscanf(fp, "%199s %i %i %i",name,&type,&credit,&energy)) //read a node parameter set
    {    void* nodePtr;
        //store the parameter set
        nodePtr = smmObj_genNodeGradeObj(name, type, credit, energy, 0);
        smmdb_addTail(LISTNO_NODE, nodePtr);
    }
    fclose(fp);
    board_nr = smmdb_len(LISTNO_NODE);
    printf("Total number of board nodes : %i\n", board_nr);

    if (board_nr == 0)
    {
        printf("[ERROR] no board node was read from %s.\n", BOARDFILEPATH);
        return -1;
    }


    //2. food card config
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }

    printf("\n\nReading food card component......\n");
    //한 줄 = (음식 이름) (보충 에너지)
    while (2 == fscanf(fp, "%199s %i", name, &energy)) //read a food parameter set
    {    void* foodPtr;
        //store the parameter set (같은 구조체 사용, 학점/성적은 0)
        foodPtr = smmObj_genNodeGradeObj(name, SMMNODE_TYPE_FOODCHANCE, 0, energy, 0);
        smmdb_addTail(LISTNO_FOODCARD, foodPtr);
    }
    fclose(fp);
    food_nr = smmdb_len(LISTNO_FOODCARD);
    printf("Total number of food cards : %i\n", food_nr);


    //3. festival card config
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }

    printf("\n\nReading festival card component......\n");
    //한 줄 = 띄어쓰기 없는 미션 문자열
    while (1 == fscanf(fp, "%199s", name)) //read a festival card string
    {    void* festPtr;
        //store the parameter set (미션 내용은 name에 저장)
        festPtr = smmObj_genNodeGradeObj(name, SMMNODE_TYPE_FESTIVAL, 0, 0, 0);
        smmdb_addTail(LISTNO_FESTCARD, festPtr);
    }
    fclose(fp);
    festival_nr = smmdb_len(LISTNO_FESTCARD);
    printf("Total number of festival cards : %i\n", festival_nr);

    if (food_nr == 0 || festival_nr == 0)
    {
        printf("[ERROR] food card or festival card is empty.\n");
        return -1;
    }



    //2. Player configuration ---------------------------------------------------------------------------------
    do
    {
        //input player number to player_nr
        printf("Input player no. :");
        if (scanf("%i", &player_nr) != 1)
            player_nr = 0;
        clearInputBuffer();
    }
    while (player_nr <= 0 || player_nr > MAX_PLAYER);

    //시작 에너지 = 0번 칸(우리집)의 에너지 값
    initEnergy = smmObj_getBoardGradeEnergy(smmdb_getData(LISTNO_NODE, 0));
    generatePlayers(player_nr, initEnergy);


    //3. SM Marble game starts ---------------------------------------------------------------------------------
    while (isGraduated() == 0) //is anybody graduated? 끝날때
    {
        int die_result;

        //4-1. initial printing
        printPlayerStatus();

        //실험중이면 실험 시도만 하고 턴 종료
        if (player[turn].isExperiment == 1)
        {
            tryExperiment(turn);
            turn = (turn+1)%player_nr;
            continue;
        }

        //4-2. die rolling (if not in experiment)
        printf("\n[%s's turn]", player[turn].name);
        die_result = rolldie(turn);
        printf("die result : %i\n", die_result);

        //4-3. go forward
        goForward(turn, die_result);

        //집에 도착해서 졸업했으면 게임 즉시 종료
        if (player[turn].isGraduate == 1)
            break;

        //4-4. take action at the destination node of the board
        actionNode(turn);

        //4-5. next turn
        turn = (turn+1)%player_nr;
    }

    printPlayerStatus();
    for (turn=0; turn<player_nr; turn++)
    {
        if (player[turn].isGraduate == 1)
        {
            printf("\n*** GAME OVER : %s graduated! Congratulations! ***\n", player[turn].name);
            printGrades(turn);  //수강한 강의의 이름, 학점, 성적 출력
        }
    }

    return 0;
}
