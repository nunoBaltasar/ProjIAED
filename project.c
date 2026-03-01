/**
 * @file: project.c
 * @brief: A program that manages a system of vaccines and their respective inoculations
 * @author: ist1114559 (Nuno Baltasar Teixeira)
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "commands.h"


int main(int argc, char *argv[]){
	char input[MAXINPUT];
    int pt = 0;
    Vac list;
    InocList inoc;
    Date date;

    inoc.patCnt = 0;
    list.cnt = 0;
    date.defD = 1;
    date.defM = 1;
    date.defY = 2025;
    inoc.list = (Inoc*) malloc(sizeof(Inoc));

    if (argc>1 && strcmp(argv[1], "pt")==0){
        pt = 1;
    }
	while (fgets(input, MAXINPUT, stdin)){
    	switch (input[0]) {
		    case 'q': 
                for (int i = 0; i<inoc.patCnt;i++){
                    free(inoc.list[i].name);
                } 
                free(inoc.list);
                return 0;
    		case 'c': 
                createBatch(input, &list, &date, pt); 
                break;
		    case 'l': 
                sortBatches(input, &list, pt); 
                break;
	    	case 'a': 
                applyVac(input, &list, &inoc, &date, pt); 
                break;
            case 'r': 
                deleteBatches(input, &list, pt); 
                break;
		    case 'd': 
                deleteApp(input, &inoc, &date, pt);
                break;
			case 'u': 
                displayApp(input, &inoc, pt);
                break;
		    case 't': 
                setDate(input, &date, pt); 
                break;
            case 'v':
                commandV(input, &list, &date);
                break;
		    }
        }
	return 0;
}