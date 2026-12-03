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

#define BOARDFILEPATH               "marbleBoardConfig.txt"
#define FOODFILEPATH                "marbleFoodConfig.txt"
#define FESTIVALFILEPATH            "marbleFestivalConfig.txt"

// board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;

static int player_nr;
static int lab_index;
static int homeCharge;
static int turn = 0;

typedef struct player {
    int pos;
    int credit;
    int energy;
    int flag_exp;
    int exp_threshold;
    char name[MAX_CHARNAME];
} player_t;

static player_t *players;

// function prototypes
int isGraduated(void);
void generatePlayers(int n, int initEnergy);
void goForward(int player, int step);
void printPlayerStatus(void);
float calcTotalGrade(int player);
void takeLecture(int player, char *lectureName, int credit);
void* findGrade(int player, char *lectureName);
void printGrades(int player);
void actionNode(int player);
int rolldie(int player);

int isGraduated(void)
{
    int i;
    for (i = 0; i < player_nr; i++)
    {
        if (players[i].flag_exp == 1)
            return i;
    }
    return -1;
}

void generatePlayers(int n, int initEnergy)
{
    int i;
    players = (player_t*)malloc(n * sizeof(player_t));

    for (i = 0; i < n; i++)
    {
        printf("Input player %i name : ", i);
        scanf("%s", players[i].name);
        fflush(stdin);

        players[i].pos = 0;
        players[i].credit = 0;
        players[i].energy = initEnergy;
        players[i].flag_exp = 0;
        players[i].exp_threshold = 0;
    }
}

int rolldie(int player)
{
    char c;
    printf(" Press any key to roll a die (press g to see grade): ");
    c = getchar();
    fflush(stdin);

    if (c == 'g')
        printGrades(player);

    return (rand() % MAX_DIE + 1);
}

void goForward(int player, int step)
{
    int i;
    void *boardObj;

    for (i = 0; i < step; i++)
    {
        players[player].pos = (players[player].pos + 1) % board_nr;
        boardObj = smmdb_getData(LISTNO_NODE, players[player].pos);
        printf("  => Jump to %s\n", smmObj_getName(boardObj));

        if (players[player].pos == 0)
        {
            players[player].energy += homeCharge;
            printf("     -> returned to HOME! energy charged by %i (total : %i)\n",
                   homeCharge, players[player].energy);

            if (players[player].credit >= GRADUATE_CREDIT)
            {
                players[player].flag_exp = 1;
                break;
            }
        }
    }
}

void printPlayerStatus(void)
{
    int i;
    void *boardObj;

    printf("\n\n========================== PLAYER STATUS ==========================\n");
    for (i = 0; i < player_nr; i++)
    {
        boardObj = smmdb_getData(LISTNO_NODE, players[i].pos);
        if (players[i].exp_threshold > 0)
        {
            printf("%s at %i.%s(exp.), credit: %i, energy: %i\n",
                   players[i].name,
                   players[i].pos,
                   smmObj_getName(boardObj),
                   players[i].credit,
                   players[i].energy);
        }
        else
        {
            printf("%s at %i.%s, credit: %i, energy: %i\n",
                   players[i].name,
                   players[i].pos,
                   smmObj_getName(boardObj),
                   players[i].credit,
                   players[i].energy);
        }
    }
    printf("========================== PLAYER STATUS ==========================\n\n");
}

float calcTotalGrade(int player)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player);
    float totalScore = 0.0f;
    int totalCredit = 0;
    void *gradeObj;

    if (len == 0)
        return 0.0f;

    for (i = 0; i < len; i++)
    {
        gradeObj = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        int credit = smmObj_getCredit(gradeObj);
        float score = smmObj_getGradeScore((smmGrade_e)smmObj_getGrade(gradeObj));

        totalScore += score * credit;
        totalCredit += credit;
    }

    if (totalCredit == 0)
        return 0.0f;

    return totalScore / totalCredit;
}

void takeLecture(int player, char *lectureName, int credit)
{
    int grade = rand() % 9;
    void *gradeObj = smmObj_genObject(lectureName, SMMNODE_OBJTYPE_GRADE, 0, credit, 0, grade);
    if (gradeObj == NULL)
    {
        printf("[ERROR] failed to create a grade object!\n");
        return;
    }
    smmdb_addTail(LISTNO_OFFSET_GRADE + player, gradeObj);
}

void* findGrade(int player, char *lectureName)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player);
    void *gradeObj;

    for (i = 0; i < len; i++)
    {
        gradeObj = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        if (strcmp(smmObj_getName(gradeObj), lectureName) == 0)
            return gradeObj;
    }

    return NULL;
}

void printGrades(int player)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player);
    void *gradeObj;

    printf(" --> Printing player %s's grade (average %f) ::::\n",
           players[player].name, calcTotalGrade(player));

    for (i = 0; i < len; i++)
    {
        gradeObj = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        printf("   => %s (credit:%i) : %s\n",
               smmObj_getName(gradeObj),
               smmObj_getCredit(gradeObj),
               smmObj_getGradeName((smmGrade_e)smmObj_getGrade(gradeObj)));
    }
}

void actionNode(int player)
{
    void *boardObj = smmdb_getData(LISTNO_NODE, players[player].pos);
    int type = smmObj_getNdType(boardObj);
    char *name = smmObj_getName(boardObj);
    int credit = smmObj_getCredit(boardObj);
    int energy = smmObj_getEnergy(boardObj);

    char input[MAX_CHARNAME];
    int dieRes;
    int cardIdx;
    void *cardObj;

    switch (type)
    {
        case SMMNODE_TYPE_LECTURE:
            if (findGrade(player, name) != NULL)
            {
                printf("     -> %s has already taken the lecture %s!!\n", players[player].name, name);
                break;
            }

            if (players[player].energy < energy)
            {
                printf("     -> %s is too hungry to take the lecture %s (remained:%i, required:%i)\n",
                       players[player].name, name, players[player].energy, energy);
                break;
            }

            while (1)
            {
                printf("     -> Lecture %s (credit:%i, energy:%i) starts! are you going to join? or drop? : ",
                       name, credit, energy);
                scanf("%s", input);
                fflush(stdin);

                if (strcmp(input, "join") == 0)
                {
                    players[player].energy -= energy;
                    players[player].credit += credit;
                    takeLecture(player, name, credit);

                    void *takenObj = findGrade(player, name);
                    printf("     -> %s successfully takes the lecture %s with grade %s (average : %f), remained energy : %i)\n",
                           players[player].name,
                           name,
                           smmObj_getGradeName((smmGrade_e)smmObj_getGrade(takenObj)),
                           calcTotalGrade(player),
                           players[player].energy);
                    break;
                }
                else if (strcmp(input, "drop") == 0)
                {
                    printf("     -> Player %s drops the lecture %s!\n", players[player].name, name);
                    break;
                }
                else
                {
                    printf("     -> invalid input! input \"drop\" or \"join\"!\n");
                }
            }
            break;

        case SMMNODE_TYPE_RESTAURANT:
            players[player].energy += energy;
            printf("     -> Let's eat in %s and charge %i energies (remained energy : %i)\n",
                   name, energy, players[player].energy);
            break;

        case SMMNODE_TYPE_LABORATORY:
            if (players[player].exp_threshold > 0)
            {
                players[player].energy -= energy;
                printf("     -> Experiment time! Let's see if you can satisfy professor (threshold: %i)\n",
                       players[player].exp_threshold);
                dieRes = rolldie(player);
                printf("     -> Experiment result : %i, ", dieRes);

                if (dieRes >= players[player].exp_threshold)
                {
                    printf("success! %s can exit this lab!\n", players[player].name);
                    players[player].exp_threshold = 0;
                }
                else
                {
                    printf("fail T_T. %s needs more experiment......\n", players[player].name);
                }
            }
            else
            {
                printf("     -> This is not experiment time. You can go through this lab.\n");
            }
            break;

        case SMMNODE_TYPE_HOME:
            break;

        case SMMNODE_TYPE_GOTOLAB:
            players[player].pos = lab_index;
            players[player].exp_threshold = (rand() % MAX_DIE) + 1;
            printf("     -> OMG! This is experiment time!! Player %s goes to the lab.\n",
                   players[player].name);
            break;

        case SMMNODE_TYPE_FOODCHANCE:
            printf("     -> %s gets a food chance! press any key to pick a food card: ",
                   players[player].name);
            getchar();
            fflush(stdin);

            cardIdx = rand() % food_nr;
            cardObj = smmdb_getData(LISTNO_FOODCARD, cardIdx);
            players[player].energy += smmObj_getEnergy(cardObj);
            printf("     -> %s picks %s and charges %i (remained energy : %i)\n",
                   players[player].name,
                   smmObj_getName(cardObj),
                   smmObj_getEnergy(cardObj),
                   players[player].energy);
            break;

        case SMMNODE_TYPE_FESTIVAL:
            printf("     -> %s participates to Snow Festival! press any key to pick a festival card: ",
                   players[player].name);
            getchar();
            fflush(stdin);

            cardIdx = rand() % festival_nr;
            cardObj = smmdb_getData(LISTNO_FESTCARD, cardIdx);
            printf("     -> MISSION : %s !!\n", smmObj_getName(cardObj));
            printf("     (Press any key when mission is ended.)\n");
            getchar();
            fflush(stdin);
            break;

        default:
            break;
    }
}

int main(int argc, const char * argv[])
{
    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int gradPlayer;

    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;

    srand((unsigned int)time(NULL));

    // 1. import parameters ---------------------------------------------------------------------------------
    // 1-1. boardConfig
    if ((fp = fopen(BOARDFILEPATH, "r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }

    printf("Reading board component......\n");
    while (fscanf(fp, "%s %i %i %i", name, &type, &credit, &energy) == 4)
    {
        void *boardObj = smmObj_genObject(name, SMMNODE_OBJTYPE_BOARD, type, credit, energy, 0);
        if (boardObj == NULL)
        {
            printf("[ERROR] failed to create a board object!\n");
            fclose(fp);
            return -1;
        }
        smmdb_addTail(LISTNO_NODE, boardObj);

        if (type == SMMNODE_TYPE_HOME)
            homeCharge = energy;
        else if (type == SMMNODE_TYPE_LABORATORY)
            lab_index = board_nr;

        printf("     => %i. %s (%s), credit:%i, energy:%i\n",
               board_nr, name, smmObj_getNodeName((smmNode_e)type), credit, energy);
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);

    // 1-2. food card config
    if ((fp = fopen(FOODFILEPATH, "r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        getchar();
        return -1;
    }

    printf("\n\nReading food card component......\n");
    while (fscanf(fp, "%s %i", name, &energy) == 2)
    {
        void *foodObj = smmObj_genObject(name, SMMNODE_OBJTYPE_FOOD, 0, 0, energy, 0);
        if (foodObj == NULL)
        {
            printf("[ERROR] failed to create a food object!\n");
            fclose(fp);
            return -1;
        }
        smmdb_addTail(LISTNO_FOODCARD, foodObj);

        printf("     => %i. %s, charge:%i\n", food_nr, name, energy);
        food_nr++;
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", food_nr);

    // 1-3. festival card config
    if ((fp = fopen(FESTIVALFILEPATH, "r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTIVALFILEPATH);
        getchar();
        return -1;
    }

    printf("\n\nReading festival card component......\n");
    while (fscanf(fp, "%s", name) == 1)
    {
        void *festObj = smmObj_genObject(name, SMMNODE_OBJTYPE_FEST, 0, 0, 0, 0);
        if (festObj == NULL)
        {
            printf("[ERROR] failed to create a festival object!\n");
            fclose(fp);
            return -1;
        }
        smmdb_addTail(LISTNO_FESTCARD, festObj);

        printf("     => %i. %s\n", festival_nr, name);
        festival_nr++;
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);

    // 2. Player configuration ---------------------------------------------------------------------------------
    printf("\n\n\n=======================================================================\n");
    printf("-----------------------------------------------------------------------\n");
    printf("          Sookmyung Marble !! Let's Graduate (total credit : %i)!!\n", GRADUATE_CREDIT);
    printf("-----------------------------------------------------------------------\n");
    printf("=======================================================================\n\n\n");

    do
    {
        printf("Input No. of players (1 ~ %i) : ", MAX_PLAYER);
        scanf("%i", &player_nr);
        fflush(stdin);
    } while (player_nr <= 0 || player_nr > MAX_PLAYER);

    generatePlayers(player_nr, homeCharge);

    // 3. SM Marble game starts ---------------------------------------------------------------------------------
    while ((gradPlayer = isGraduated()) == -1)
    {
        int die_result;

        // 4-1. initial printing
        printPlayerStatus();

        // 4-2. die rolling (if not in experiment)
        printf("This is %s's turn ::::", players[turn].name);
        if (players[turn].exp_threshold == 0)
        {
            die_result = rolldie(turn);
            printf(" --> result : %i\n", die_result);

            // 4-3. go forward
            goForward(turn, die_result);
        }
        else
        {
            printf("\n");
        }

        // 4-4. take action at the destination node of the board
        actionNode(turn);

        // 4-5. next turn
        turn = (turn + 1) % player_nr;
    }

    // 4. Game Over & Graduation Celebration -------------------------------------------------------------------
    printf("\n\n\n=======================================================================\n");
    printf("-----------------------------------------------------------------------\n");
    printf("Congraturation!!!! %s graduates with credits %i (grade:%f)!\n",
           players[gradPlayer].name,
           players[gradPlayer].credit,
           calcTotalGrade(gradPlayer));
    printf("-----------------------------------------------------------------------\n");
    printf("=======================================================================\n\n\n");

    printGrades(gradPlayer);

    free(players);
    return 0;
}
