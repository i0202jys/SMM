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
static char board_name[MAX_NODE][MAX_CHARNAME];
static int board_type[MAX_NODE];
static int board_credit[MAX_NODE];
static int board_energy[MAX_NODE];
static int board_nr=0;
 
//object generation
void smmObj_genNode(char*name, int type, int credit, int energy )
{
    strcpy(&board_name[board_nr][0],name);
    board_type[board_nr] = type;
    board_credit[board_nr] = credit;
    board_energy[board_nr] = energy;

    board_nr++;
}


//멤버별 정보 저장
//member retrieving
char* smmObj_getBoardName(int idx)
{
    return &board_name[idx][0];
}
int* smmObj_getBoardType(int idx)
{
    return &board_type[idx];
}

int* smmObj_getBoardCredit(int idx)
{
    return &board_credit[idx];
}

int* smmObj_getBoardEnergy(int idx)
{
    return &board_energy[idx];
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

