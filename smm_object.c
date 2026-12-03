//
//  smm_object.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotoLab",
    "foodChance",
    "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {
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

static float smmGradeScore[MAX_GRADE] = {
    4.3f,
    4.0f,
    3.7f,
    3.3f,
    3.0f,
    2.7f,
    2.3f,
    2.0f,
    1.7f
};

// 구조체는 smm_object.c 내부에서만 정의 및 접근 (Data Encapsulation)
typedef struct smmObject {
    char name[MAX_CHARNAME];
    int objType;
    int type;
    int credit;
    int energy;
    int grade;
} smmObj_t;

// object generation (표준 입출력 미사용)
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade)
{
    smmObj_t* ptr = (smmObj_t*)malloc(sizeof(smmObj_t));
    if (ptr == NULL)
    {
        return NULL;
    }

    strcpy(ptr->name, name);
    ptr->objType = objType;
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return (void*)ptr;
}

// member retrieving
char* smmObj_getName(void* obj)
{
    smmObj_t* ptr = (smmObj_t*)obj;
    return ptr->name;
}

int smmObj_getNdType(void* obj)
{
    smmObj_t* ptr = (smmObj_t*)obj;
    return ptr->type;
}

int smmObj_getCredit(void* obj)
{
    smmObj_t* ptr = (smmObj_t*)obj;
    return ptr->credit;
}

int smmObj_getEnergy(void* obj)
{
    smmObj_t* ptr = (smmObj_t*)obj;
    return ptr->energy;
}

int smmObj_getGrade(void* obj)
{
    smmObj_t* ptr = (smmObj_t*)obj;
    return ptr->grade;
}

// element to string & score
char* smmObj_getNodeName(smmNode_e type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}

float smmObj_getGradeScore(smmGrade_e grade)
{
    return smmGradeScore[grade];
}
