/**
 * @file: commands.c
 * @brief: All command functions used in main program 
 * @author: ist1114559 (Nuno Baltasar Teixeira)
 */


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "validation.h"
/*
int checkLower(char *vacName){
    char c = vacName[0];
    if (islower(c)){
            return 0;

    }
    
    return 1;
}*/

/* Command 'c' */
void createBatch(char *input, Vac *list, Date *date, int pt){
    char bCode[BATCHSIZE];
    int bDosage;
    char bVacName[VACCSIZE];
    int day, month, year;
 
    if (!verifyInput(input, pt)){
        return;
    }

    sscanf(input, "%*s %s %d-%d-%d %d %s", bCode, &day, &month, &year, &bDosage, bVacName);
    
    for (int i = 0; i<list->cnt; i++){
        if (strcmp(list->vList[i].code, bCode)==0){
            puts(pt ? EDBNPT : EDBN);
            return;
        }
    }
    if (!isValidCode(bCode)){
        puts(pt ? EINVBPT : EINVB);
        return;
    }
    /*
    if (!checkLower(bVacName)){
        puts(ECNLL);
        return;
    } */
    if (list->cnt>=MAXBATCH){
        puts(pt ? E2MVPT : E2MV);
        return;
    }
    
    if (bDosage<0){
        puts(pt ? E2MVPT : EINVQ);
        return;
    }
    if (!isValidDate(day, month, year, date, 0)){
        puts(pt ? EINVDPT : EINVD);
        return;
    }
    if (!isValidVacName(bVacName)){
        puts(pt ? EINVNPT : EINVN);
        return;
    }
    insertion(list, day, month, year, bDosage, bCode, bVacName);
    printf("%s\n", bCode);
    (list->cnt)++; 
}

/* Command 'l' */
void sortBatches(char *input, Vac *list, int pt){
    int c = 0;
    char listVac[MAXINPUT][VACCSIZE];
    char *vac = strtok(input, " ");

    if (vac!=NULL){
        vac = strtok(NULL, " ");
    }
    while (vac != NULL){
        strcpy(listVac[c], vac);  
        removeNewline(listVac[c]);      
        vac = strtok(NULL, " ");
        c++;
    }
    findVaccines(listVac, list, c, pt);
}

/* Command 'a' */
void applyVac(char *input, Vac *list, InocList *inoc, Date *date, int pt){
    char *patName = NULL;
    char vacName[VACCSIZE];
    int len, isValid;

    if (getName(input, &len, &patName)==0){
        sscanf(input, "%*s %s %s", patName, vacName);
    }else{
        sscanf(input, "%*s \"%[^\"]\" %s", patName, vacName);  
    }   
    isValid = checkInoc(list, inoc, vacName, patName, date, pt);
    if (isValid == 1){
        createInoc(inoc, date, patName, len, vacName);
        free(patName);
        return;
    }else if(isValid==-1){
        puts(pt ? EAVPT : EAV);
        free(patName);
        return;
    }
    free(patName);
}

/* Command 'r' */
void deleteBatches(char *input, Vac *list, int pt){
    char batch[BATCHSIZE];

    sscanf(input, "%*s %s", batch);
    for (int i = 0; i<list->cnt; i++){
        /* Searches for given batch */
        if (strcmp(list->vList[i].code, batch)==0){
            if (list->vList[i].numberApp>0){
                list->vList[i].dosage=0;
                printf("%d\n", list->vList[i].numberApp);
                return;
                /*
                if(list->vList[i].numberApp == 0){
                    list->vList
                }*/
            }else{
                /* Removes the batch from the system */
                
                if (i==list->cnt-1){
                    (list->cnt)--;
                    printf("%d\n", list->vList[i].numberApp);
                    return;
                }
                
                for (int j =i; j<list->cnt-1;j++){
                    list->vList[j] = list->vList[j+1];
                }
                printf("%d\n", list->vList[i].numberApp);
                (list->cnt)--;
                return;
                
               printf("%d\n", list->vList[i].numberApp);
            }
        }
    }
    printf("%s: ", batch);
    puts(pt ? ENSBPT : ENSB);
}

/* Command 'd' */
void deleteApp(char *input, InocList *inoc, Date *date, int pt){ 
    char *patName;
    char batch[BATCHSIZE];
    int d, m, y, numVar, len, appDel = 0, noName = 0, noBatch = 0, noDate = 0;

    if (getName(input, &len, &patName)==0){
        numVar = sscanf(input, "%*s %s %d-%d-%d %s", patName, &d, &m, &y, batch);
    }else{
        numVar = sscanf(input, "%*s \"%[^\"]\" %d-%d-%d %s", patName, &d, &m, &y, batch);  
    }
    if (numVar > 1 && !isValidDate(d,m,y, date, 1)){
        puts(pt ? EINVDPT : EINVD);
        free(patName);
        return;
    }
    /* Searches for given values */
    for (int i = 0; i<inoc->patCnt;i++){
        if (numVar == 1 && strcmp(inoc->list[i].name, patName)==0){
            shift(inoc, i);
            i--;
            appDel++;
        }else if (numVar == 4 && strcmp(inoc->list[i].name, patName)==0
        && inoc->list[i].day == d && inoc->list[i].month == m && inoc->list[i].year == y){ 
            shift(inoc, i);
            i--;
            appDel++;
        }else if (numVar == 4 && strcmp(inoc->list[i].name, patName)==0){
            noDate = 1;
        }else if (numVar==5 && strcmp(inoc->list[i].name, patName)==0 && strcmp(inoc->list[i].batch, batch)==0
        && inoc->list[i].day == d && inoc->list[i].month == d && inoc->list[i].year == y){
            shift(inoc, i);
            i--;
            appDel++;
        /* If all values were given but batch is not found */
        }else if (numVar==5 && strcmp(inoc->list[i].name, patName)==0 
        && inoc->list[i].day == d && inoc->list[i].month == d && inoc->list[i].year == y){
            noBatch = 1;
        /* If all values were given but patient name was not found */
        }else if (numVar==5 && strcmp(inoc->list[i].batch, batch)==0
        && inoc->list[i].day == d && inoc->list[i].month == d && inoc->list[i].year == y){
            noName = 1;
        }
    }
    displayErrorsDelApp(appDel, noDate, noBatch, noName, batch, patName, pt);
    free(patName);
}

/* Command 'u' */
void displayApp(char *input, InocList *inoc, int pt){
    char *patName = NULL;
    int  len,noUser = 0;

    /* Checks whether any names were given */
    if (input[1]=='\0' || input[1]=='\n'){
        for (int i = 0; i<inoc->patCnt; i++)
            printPatient(inoc, i);
        noUser = 1;
    }else if (getName(input, &len, &patName)==0){
        sscanf(input, "%*s %s", patName);
        for (int i= 0; i<inoc->patCnt; i++){
            if (strcmp(inoc->list[i].name, patName)==0){
                printPatient(inoc, i);
                noUser = 1;
            }
        }
    }else{
        sscanf(input, "%*s \"%[^\"]\"", patName);
        for (int i= 0; i<inoc->patCnt; i++){
            if (strcmp(inoc->list[i].name, patName)==0){
                printPatient(inoc, i);
                noUser = 1;
            }
        }
    }
    if (!noUser){
        printf("%s: ", patName);
        puts(pt ? ENSUPT : ENSU);
    }
    free(patName);
}

/* Command 't' */
void setDate(char *input, Date *date, int pt){
    int newDay, newMonth, newYear;
    
    if (sscanf(input, "%*s %d-%d-%d", &newDay, &newMonth, &newYear)!=3){ 
        printf("%02d-%02d-%d\n", date->defD, date->defM, date->defY);
        return;
    }
    if (!isValidDate(newDay, newMonth, newYear, date, 0)){
        puts(pt ? EINVDPT : EINVD);
        return;
    }
    date->defD = newDay;
    date->defM = newMonth;
    date->defY = newYear;
    printf("%02d-%02d-%d\n", date->defD, date->defM, date->defY);
    return;
}

void commandV(char *input, Vac *list, Date *date){
    char batch[MAXBATCH];
    int d, m, y, isEqual = 0, index = 0;
    sscanf(input, "%*s %s %d-%d-%d", batch, &d, &m, &y);
    for (int i = 0; i< list->cnt; i++){
        if (strcmp(batch, list->vList[i].code)==0){
            isEqual = 1;
            index =i;
            break;
        }
    }
    if (!isEqual){
        printf("%s: ", batch);
        puts(ENSB);
        return;
    }
    if (!isValidDate(d,m,y, date, 0)){
        puts(EINVD);
        return;
    }
    list->vList[index].day = d;
    list->vList[index].month = m;
    list->vList[index].year = y;
    printf("%d\n", list->vList[index].dosage);




}