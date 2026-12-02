//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9
#define MAX_NODE        50

//7개의 노드 유형
#define SMMNODE_TYPE_LECTURE       0
#define SMMNODE_TYPE_RESTAURANT    1
#define SMMNODE_TYPE_LABORATORY    2
#define SMMNODE_TYPE_HOME          3
#define SMMNODE_TYPE_GOTOLAB       4
#define SMMNODE_TYPE_FOODCHANCE    5
#define SMMNODE_TYPE_FESTIVAL      6


#define SMMMIDE_GRADE_A_PLUS  0
#define SMMMIDE_GRADE_A_ZERO  1
#define SMMMIDE_GRADE_A_MINU  2
#define SMMMIDE_GRADE_B_PLUS  3
#define SMMMIDE_GRADE_B_ZERO  4
#define SMMMIDE_GRADE_B_MINU  5
#define SMMMIDE_GRADE_C_PLUS  6
#define SMMMIDE_GRADE_C_ZERO  7
#define SMMMIDE_GRADE_C_MINU  8

//노드 유형 출력 함수 구현?
static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME]={
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotoLab",
    "foodChance",
    "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME]={
    "A+",
    "A0",
    "A-",
    "B+",
    "B0",
    "B-",
    "C+",
    "C0",
    "C-"
};

//정보 개념 정의

typedef struct smmObj_node {

 char name[MAX_CHARNAME]; 
 int type;
 int credit;
 int energy;
 int grade;
 } smmObj_nodeGrade_t;


 #if 0
smmObj_object_t smmObj_boardNode[MAX_NODE];
#endif

 static int board_nr=0;

//object generation
 void* smmObj_genNodeGradeObj(char*name, int type, int credit, int energy, int grade)
{   smmObj_nodeGrade_t* ptr = malloc(sizeof(smmObj_nodeGrade_t));

    strcpy(&ptr->name[0],name);
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return ptr;
  #if 0
    free(ptr); //main.c로 보내야하니까 ㄴ
    #endif
}


//멤버별 정보 저장
//member retrieving
char* smmObj_getBoardGradeName(void *ptr)//mmObj_nodeGrade_t *ptr를 매개변수로 하면 밖에 유출됨 그래서 포인터로 주소만 내보내게함
{
    smmObj_nodeGrade_t* optr = ptr;
    return &optr->name[0];
}
int* smmObj_getBoardGradeType(void *ptr)
{
    smmObj_nodeGrade_t* optr = ptr;
    return &optr->type;
}

int* smmObj_getBoardGradeCredit(void *ptr)
{
    smmObj_nodeGrade_t* optr = ptr;
    return &optr->credit;
}

int* smmObj_getBoardGradeEnergy(void *ptr)
{
    smmObj_nodeGrade_t* optr =  (smmObj_nodeGrade_t*)ptr;
    return &optr->energy;
}

int* smmObj_getBoardGrade(void *ptr)
{
    smmObj_nodeGrade_t* optr = ptr;
    return &optr->grade;
}




//element to string
char* smmObj_getNodeName(int type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(int grade)
{
    return smmGradeName[grade];
}

