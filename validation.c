/** 
 * @file: validation.c
 * @brief: All auxiliar functions used in command functions
 * @author: ist1114559 (Nuno Baltasar Teixeira)
 */


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "structures.h"


void printPatient(InocList *inoc, int i){
    printf("%s %s %02d-%02d-%d\n", inoc->list[i].name, inoc->list[i].batch, inoc->list[i].day, inoc->list[i].month,inoc->list[i].year);
}

void insertion(Vac *list, int d, int m, int y, int dosage, char *code, char *vacName){
    int i=-1, x = list->cnt;

    /* Finds the correct place to insert the batch */
    if (list->cnt>0){
        for (i = list->cnt-1;i>=0;i--){
            if (((list->vList[i].year > y) || 
            (list->vList[i].month > m && list->vList[i].year == y) || 
            (list->vList[i].day > d && list->vList[i].month == m && list->vList[i].year == y) ||
            (list->vList[i].day == d && list->vList[i].month == m && list->vList[i].year == y && strcmp(list->vList[i].code, code)>0))){
                list->vList[i+1]=list->vList[i];
            }else{
                break;
            }
        }
    }
    if (x>i+1 && x!=0){
        x = i+1;
    }
    /* Adds batch to the system */
    strcpy(list->vList[x].code, code);
    list->vList[x].day = d;
    list->vList[x].month = m;
    list->vList[x].year = y;
    list->vList[x].dosage = dosage;
    strcpy(list->vList[x].vacName, vacName);
    list->vList[x].numberApp = 0;
}

void printVac(Vac *list, int j){
    printf("%s %s %02d-%02d-%d %d %d\n", list->vList[j].vacName, list->vList[j].code, list->vList[j].day,
    list->vList[j].month, list->vList[j].year, list->vList[j].dosage, list->vList[j].numberApp);
}

void removeNewline(char *vac) {
    size_t len = strlen(vac);

    if (len > 0 && vac[len - 1] == '\n') {
        vac[len - 1] = '\0';
    }
}

void findVaccines(char listVac[][VACCSIZE], Vac *list, int c, int pt){
    int noVac = 0, acc = 0;

    /* No vaccines names in input */
    if (c==0){
        for (int i = 0; i<list->cnt; i++){
            printVac(list, i);
        }
    }else{
        /* Finds vaccine given its name */
        for (int i = 0; i<c; i++){
            for (int j = 0; j<list->cnt; j++){
                if (strcmp(listVac[i], list->vList[j].vacName)==0){
                    printVac(list, j);
                    acc++;
                }else if (acc!=0 && strcmp(listVac[i], list->vList[j].vacName)!=0){
                        break;
                }
            }    
            if (noVac==acc){
                printf("%s: ", listVac[i]);
                puts(pt ? ENSVPT : ENSV);
            }
            acc=0;
        }
    }
}

void storeValues(InocList *inoc, Vac *list, int i){
    strcpy(inoc->list[inoc->patCnt].batch,list->vList[i].code);
    list->vList[i].numberApp++;
    list->vList[i].dosage--;
    printf("%s\n",list->vList[i].code);
}

void getLen(char*input, char c, int *indexI, int *indexF, int *len){
    char *charI = strchr(input, c);
    char *charF = strchr(charI + 1, c);

    if (charF == NULL){
        charF = strchr(input, '\0');
    }
    *indexI = charI - input;
    *indexF = charF - input;
    *len = *indexF - *indexI;
}

void createInoc(InocList *inoc, Date *date, char *patName, int len, char *vacName){
    inoc->list[inoc->patCnt].day = date->defD;
    inoc->list[inoc->patCnt].month = date->defM;
    inoc->list[inoc->patCnt].year = date->defY;
    inoc->list[inoc->patCnt].name = (char*) malloc(sizeof(char)*(len+1));
    strcpy(inoc->list[inoc->patCnt].name, patName);
    strcpy(inoc->list[inoc->patCnt].vac, vacName);
    (inoc->patCnt)++;
    inoc->list = realloc(inoc->list, (inoc->patCnt+1)*sizeof(Inoc));
}

void shift(InocList *inoc, int i){
    free(inoc->list[i].name);
    for (int j =i; j<inoc->patCnt-1;j++){
        inoc->list[j] = inoc->list[j+1];
    }
    (inoc->patCnt)--;
    inoc->list = realloc(inoc->list, (inoc->patCnt+1)*sizeof(Inoc));
}

void displayErrorsDelApp(int appDel, int noDate, int noBatch, int noName ,char *batch, char *patName, int pt){
    if (appDel!=0){
        printf("%d\n", appDel);
    }else if (appDel == 0 && noDate){
        printf("%d\n", appDel);
    
    }else if (noName){
        printf("%s: ", patName);
        puts(pt ? ENSUPT : ENSU);
    }else if (noBatch){ 
        printf("%s: ", batch);
        puts(pt ? ENSBPT : ENSB);
    }else{
        printf("%s: ", patName);
        puts(pt ? ENSUPT : ENSU); 
    }
}

int isValidCode(char *batchCode){
    for (int c = 0; batchCode[c]!='\0'; c++){
        if (!isxdigit(batchCode[c]) || (isxdigit(batchCode[c])&&isalpha(batchCode[c])&&!isupper(batchCode[c]))){
            return 0;
        }
    }
    return 1;
}

int isValidVacName(char *batchVacName){
    for (int c = 0; batchVacName[c]!='\0'; c++){
        if (isspace(batchVacName[c])){ 
            return 0;
        }
    }
    return 1;
}

int isValidDate(int d, int m, int y, Date *date, int mode){
    int days[NUMMONTHS] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if (m>12){
        return 0;
    }
    if (d>days[m-1]){
        return 0;
    }
    /* Command 'c' and 't' criteria */
    if (mode == 0){
        if((d<=0) || m>12 || ((d<date->defD)&&(m==date->defM) && (y==date->defY))
        || ((m<date->defM) && (y==date->defY)) || (y<date->defY)){
            return 0;
        }  
    /* Command 'd' criteria */  
    }else{
        if ((d>date->defD && m==date->defM && y == date->defY) || (m > date->defM && y == date->defY)
        || y > date->defY){
            return 0;
        }
    }
    return 1;
}
    
int verifyInput(char *input, int pt){
    int  isWord = 1, acc=0;
    
    for (int c = 0; (isWord<=7&&acc<=55); c++){
        if (isWord == 2 && acc>=20){
            puts(pt ? EINVBPT : EINVB);
            return 0;
        }else if (isWord == 7 && acc>=50){
            puts(pt ? EINVNPT : EINVN);
            return 0;
        }else if((isspace(input[c])||input[c]=='-')){
            isWord++;
            acc = 0;
        }else if (isalpha(input[c])||isdigit(input[c])){
            acc++;
        }
    }
    return 1;
}

int checkInoc(Vac *list, InocList *inoc, char *vacName, char *patName, Date *date, int pt){
    /* Searches to check if patient has already been vaccinated in the list of inoculation  */
    for (int i = 0; i<inoc->patCnt; i++){
        if (inoc->list[i].day==date->defD && inoc->list[i].month==date->defM && inoc->list[i].year==date->defY 
            && strcmp(inoc->list[i].name, patName)==0 && strcmp(inoc->list[i].vac, vacName)==0){
            return -1;
        }
    }
    /* Checks if vaccine, patient and date is valid (according to the values stored in the system) */
    for (int j = 0; j<list->cnt; j++){
        if (list->vList[j].dosage>0 && isValidDate(list->vList[j].day, list->vList[j].month, list->vList[j].year, date, 0)
        && strcmp(list->vList[j].vacName, vacName)==0){
            storeValues(inoc, list, j);
            return 1;
        }
    }
    puts(pt ? ENSPT : ENS);
    return 0;
}

int getName(char *input, int *len, char **patName){
    int indexI, indexF;
    char c = '\"';
    char *charI = strchr(input, c);
    if (charI == NULL){
        c = ' ';
    }
    getLen(input, c, &indexI, &indexF, len);
    *patName = (char*) malloc(sizeof(char)*(*len+1));
    /* Return 1 if name inside quotes, else 0 */
    return (c=='\"') ? 1 : 0;

}
