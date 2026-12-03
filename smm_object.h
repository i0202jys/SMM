//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* node type :
    lecture,
    restaurant,
    laboratory,
    home,
    experiment,
    foodChance,
    festival
*/
#define SMMNODE_TYPE_LECTURE       0
#define SMMNODE_TYPE_RESTAURANT    1
#define SMMNODE_TYPE_LABORATORY    2
#define SMMNODE_TYPE_HOME          3
#define SMMNODE_TYPE_GOTOLAB       4
#define SMMNODE_TYPE_FOODCHANCE    5
#define SMMNODE_TYPE_FESTIVAL      6


/* grade :
    A+,
    A0,
    A-,
    B+,
    B0,
    B-,
    C+,
    C0,
    C-
*/
#define SMMMIDE_GRADE_A_PLUS  0
#define SMMMIDE_GRADE_A_ZERO  1
#define SMMMIDE_GRADE_A_MINU  2
#define SMMMIDE_GRADE_B_PLUS  3
#define SMMMIDE_GRADE_B_ZERO  4
#define SMMMIDE_GRADE_B_MINU  5
#define SMMMIDE_GRADE_C_PLUS  6
#define SMMMIDE_GRADE_C_ZERO  7
#define SMMMIDE_GRADE_C_MINU  8



//object generation
void* smmObj_genNodeGradeObj(char *name, int type, int credit, int energy, int grade);

//member retrieving
char* smmObj_getBoardGradeName(void *ptr);
int smmObj_getBoardGradeType(void *ptr);
int smmObj_getBoardGradeCredit(void *ptr);
int smmObj_getBoardGradeEnergy(void *ptr);
int smmObj_getBoardGrade(void *ptr);

//element to string
char* smmObj_getNodeName(int type);
char* smmObj_getGradeName(int grade);



#endif /* smm_object_h */
