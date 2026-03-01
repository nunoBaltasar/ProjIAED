/**
 * @file: commands.h
 * @brief: All command functions used in main program 
 * @author: ist1114559 (Nuno Baltasar Teixeira)
 */


#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "validation.h"


/** Checks if batch is valid, then adds it into the system
 * @param input input
 * @param list batch list
 * @param date default system date
 * @param pt language mode
 */
void createBatch(char *input, Vac *list, Date *date, int pt);

/** Prints the vaccines informations in specified order
 * @param input input
 * @param list batch list
 * @param pt language mode
 */
void sortBatches(char *input, Vac *list, int pt);

/** Applies vaccine to specified patient, storing an inoculation into the list of inoculations
 * @param input input
 * @param list batch list
 * @param inoc list of inoculations
 * @param date default system date
 * @param pt language mode
 */
void applyVac(char *input, Vac *list, InocList *inoc, Date *date, int pt);

/** Deletes a batch from the system
 * @param input input
 * @param list batch list
 * @param pt language mode
 */
void deleteBatches(char *input, Vac *list, int pt);

/** Deletes a given patient application from the system
 * @param input input
 * @param inoc list of inoculations
 * @param date default system date
 * @param pt language mode
 */
void deleteApp(char *input, InocList *inoc, Date *date, int pt);

/** Display vaccines applications
 * @param input input
 * @param inoc list of inoculation
 * @param pt language mode
 */
void displayApp(char *input, InocList *inoc, int pt);

/** Changes system date
 * @param input input
 * @param default system date
 * @param language modes
 */
void setDate(char *input, Date *date, int pt); 

void commandV(char *input, Vac *list, Date *date);

#endif