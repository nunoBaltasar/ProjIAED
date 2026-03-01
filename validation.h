/** 
 * @file: validation.h
 * @brief: All auxiliar functions used in command functions
 * @author: ist1114559 (Nuno Baltasar Teixeira)
 */


#ifndef VALIDATION_H
#define VALIDATION_H


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "structures.h"


/** Print a patient information
 * @param inoc list of inoculations
 * @param i index of the specified inoculation
 */
void printPatient(InocList *inoc, int i);

/** Inserts the batch in order into the batch list
 * @param list batch list
 * @param d day
 * @param m month
 * @param y year
 * @param dosage dosage of the vaccine
 * @param code batch code
 * @param vacName vaccine name
 */
void insertion(Vac *list, int day, int month, int year, int dosage, char *code, char *vacName);
                   
/** Prints vaccine information
 * @param list batch list
 * @param j index of the specified vaccine
 */
void printVac(Vac *list, int j);

/** Switches newline character to null character
 * @param vac vaccines
 */
void removeNewline(char *str);

/** Finds the given vaccines in the system
 * @param listVac   temporary list of vaccines
 * @param list batch list
 * @param c integer that determines whether any vaccine was given
 * @param pt language mode
 */
void findVaccines(char listVac[][VACCSIZE], Vac *list, int c, int pt);

/** Updates and stores values in list of inoculation and batch list
 * @param inoc list of inoculation
 * @param list batch list
 * @param i index
 */
void storeValues(InocList *inoc, Vac *list, int i);

/** Gets length of patient name 
 * @param input input
 * @param c character to search for in input 
 * @param indexI index of character c
 * @param indexF index of second occurance of character c
 * @param len length of name
 */
void getLen(char *input, char c, int *indexI, int *indexF, int *len);

/** Adds an inoculation to the system
 * @param inoc list of inoculation
 * @param date deafult system date
 * @param patName patient name
 * @param len length of patient name
 * @param vacName vaccine name
 */
void createInoc(InocList *inoc, Date *date, char *patName, int len, char *vacName);

/** Removes an inoculation from the system
 * @param inoc list of inoculations
 * @param i index of the specified inoculation
 */
void shift(InocList *inoc, int i);

/** Displays error messages related to an application of the vaccine
 * @param appDel number of application that were deleted
 * @param noDate int for date validation
 * @param noBatch int for batch validation
 * @param noName int for name validation
 * @param batch batch code
 * @param patName patient name
 * @param pt language mode
 */
void displayErrorsDelApp(int appDel, int noDate, int noBatch, int noName, char *batch, char *patName, int pt);


/** Checks if a batch code is valid
 * @param batchCode batch code
 * @return 1 (if valid), 0 (if invalid)
 */
int isValidCode(char *batchCode);

/** Checks if the vaccine name is valid
 * @param batchVacName vaccine name
 * @return 1 (if valid), 0 (if invalid)
 */
int isValidVacName(char *batchVacName);

/** Checks if the date is valid
 * @param d day
 * @param m month
 * @param y year
 * @param date default system date
 * @param mode chooses between criteria validation of dates
 * @return 1 (if valid), 0 (if invalid)
 */
int isValidDate(int bDay, int bMonth, int bYear, Date *date, int mode);

/** Checks if the input is valid
 * @param input input
 * @param pt language mode
 * @return 1 (if valid), 0 (if invalid)
 */
int verifyInput(char *input, int pt);

/** Checks if inoculation is valid
 * @param list batch list
 * @param inoc list of inoculation
 * @param vacName vaccine name
 * @param patName patient name
 * @param date default system date
 * @param pt language mode
 * @return 1 (if valid), 0 (if theres no stock) and -1 (if patient already been vaccinated)
 */
int checkInoc(Vac *list, InocList *inoc, char *vacName, char *patName, Date *date, int pt);

/** Gets name of patient
 * @param input input
 * @param len length of name
 * @param patName patient name
 * @return 1 (if name is inside quotes), else 0 
 */
int getName(char *input, int *len, char **patName);

#endif