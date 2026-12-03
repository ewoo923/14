//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

#define SMMNODE_TYPE_LECTURE        0
#define SMMNODE_TYPE_RESTAURANT     1
#define SMMNODE_TYPE_LABORATORY     2
#define SMMNODE_TYPE_HOME           3
#define SMMNODE_TYPE_GOTOLAB        4
#define SMMNODE_TYPE_FOODCHANCE     5
#define SMMNODE_TYPE_FESTIVAL       6

#define SMMNODE_OBJTYPE_BOARD       0
#define SMMNODE_OBJTYPE_GRADE       1
#define SMMNODE_OBJTYPE_FOOD        2
#define SMMNODE_OBJTYPE_FEST        3

#define SMMNODE_GRADE_AP            0
#define SMMNODE_GRADE_A0            1
#define SMMNODE_GRADE_AM            2
#define SMMNODE_GRADE_BP            3
#define SMMNODE_GRADE_B0            4
#define SMMNODE_GRADE_BM            5
#define SMMNODE_GRADE_CP            6
#define SMMNODE_GRADE_C0            7
#define SMMNODE_GRADE_CM            8

typedef enum {
    lecture = 0,
    restaurant,
    laboratory,
    home,
    gotoLab,
    foodChance,
    festival
} smmNode_e;

typedef enum {
    A_plus = 0,
    A0,
    A_minus,
    B_plus,
    B0,
    B_minus,
    C_plus,
    C0,
    C_minus
} smmGrade_e;

// object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade);

// member retrieving
char* smmObj_getName(void* obj);
int smmObj_getNdType(void* obj);
int smmObj_getCredit(void* obj);
int smmObj_getEnergy(void* obj);
int smmObj_getGrade(void* obj);

// element to string & score
char* smmObj_getNodeName(smmNode_e type);
char* smmObj_getGradeName(smmGrade_e grade);
float smmObj_getGradeScore(smmGrade_e grade);

#endif /* smm_object_h */
