/**
 * @file structures.h
 * File containing all the data structures, error messages and definitions of constants of the main program
 * @author: ist1114559 (Nuno Baltasar Teixeira)
 */


#ifndef STRUCTURES_H
#define STRUCTURES_H


/** Values of the constants used */
#define MAXINPUT    65535   /**< Max. length of input   */
#define MAXBATCH    1000    /**< Max. length of the batch list   */
#define BATCHSIZE   20      /**< Max. length of a batch    */
#define VACCSIZE    50      /**< Max. length of the name of a vaccine   */
#define PATIENTSIZE 200     /**< Max. length of a patient name  */
#define NUMMONTHS   12      /**< Num. of months    */

/** Error messages in english */
#define EDBN    "duplicate batch number"    /**< Duplicate name in the system */
#define EINVQ   "invalid quantity"          /**< Invalid quantity of vaccine doses */
#define EINVB   "invalid batch"             /**< Invalid batch code   */
#define EINVN   "invalid name"              /**< Invalid patient name  */
#define E2MV    "too many vaccines"         /**< Too much vaccines */
#define EINVD   "invalid date"              /**< Invalid date  */
#define ENSV    "no such vaccine"           /**< No vaccine in the system    */
#define ENS     "no stock"                  /**< No vaccines left in the system  */
#define EAV     "already vaccinated"        /**< Patient has already been vaccinated   */
#define ENSB    "no such batch"             /**< No batch in the system    */
#define ENSU    "no such user"              /**< No patient registered in the system    */
#define ECNLL   "vaccine name cannot begin with a lowercase letter"

/** Error messages in portuguese */
#define EDBNPT  "número de lote duplicado"  /**< Duplicate name in the system */
#define EINVQPT "quantidade inválida"       /**< Invalid quantity of vaccine doses */
#define EINVBPT "lote inválido"             /**< Invalid batch code   */
#define EINVNPT "nome inválido"             /**< Invalid patient name  */
#define E2MVPT  "demasiadas vacinas"        /**< Too much vaccines */
#define EINVDPT "data inválida"             /**< Invalid date  */
#define ENSVPT  "vacina inexistente"        /**< No vaccine in the system    */
#define ENSPT   "esgotado"                  /**< No vaccines left in the system  */
#define EAVPT   "já vacinado"               /**< Patient has already been vaccinated   */
#define ENSBPT  "lote inexistente"          /**< No batch in the system    */
#define ENSUPT  "utente inexistente"        /**< No patient registered in the system    */

/** Structure representing a vaccine batch */
typedef struct {
    char code[BATCHSIZE];   /**< Batch code   */
    int dosage;             /**< Dosage of the vaccine  */
    char vacName[VACCSIZE]; /**< Vaccine name   */
    int day;                /**< Day the vaccine was added to the system  */
    int month;              /**< Month the vaccine was added to the system    */
    int year;               /**< Year the vaccine was added to the system    */
    int numberApp;          /**< Number of applications of the vaccine   */
}Batch;

/** Structure managing all vaccine batches */
typedef struct{
    Batch vList[MAXBATCH];  /**< List of all the vaccines in the system  */
    int cnt;                /**< Number of vaccines added to the system    */
}Vac;

/** Structure representing a vaccination record */
typedef struct{
    char batch[BATCHSIZE];  /**< Batch code of the inoculation   */
    char vac[VACCSIZE];     /**< Vaccine name of the inoculation    */
    char *name;             /**< Name of the patient who received the inoculation   */
    int day;                /**< Day the inoculation occured  */
    int month;              /**< Month the inoculation occcured */
    int year;               /**< Year the inoculation occured    */
}Inoc;

/** Structure managing all vaccination records */
typedef struct{
    Inoc *list; /**< List of all the inoculations in the system */
    int patCnt; /**< Number of inoculations added to the system */
}InocList;

/** Structure representing the current system date */
typedef struct{
    int defD;   /**< Default day  */
    int defM;   /**< Default month    */
    int defY;   /**< Default year */
}Date;

#endif