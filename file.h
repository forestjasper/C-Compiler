/***********************
		       PROGRAM 4
				CMSC 4180 LANG. TRANSLATION
				GROUP 6 Nik Roebuck & Jasper Martin 
				roe01807@pennwest.edu
				mar3412@pennwest.edu
************************/
#ifndef FUNCTIONS_H_INCLUDED
#define FUNCTIONS_H_INCLUDED

// LIBRARIES
#include <stdio.h>
#include <string.h> 
#include <stdlib.h>

// CONSTANTS
#define DEFAULT_INPUT_EXT ".IN"
#define DEFAULT_OUTPUT_EXT ".C"
#define BACKUP_EXT ".BAK"
#define LISTING_EXT ".LIS"
#define MAX_FILENAME 256
// DEFINING DIFFERENT STATUS STATES
typedef enum {
		CONTINUE, 
		QUIT
	} StatusCode;
// GLOBALS
extern FILE *inputFile, *outputFile, *listingFile; 
extern FILE *tempFile1, *tempFile2 ;
extern char inputFileName [MAX_FILENAME];
extern char outputFileName [MAX_FILENAME]; 
extern char listingFileName [MAX_FILENAME];
extern char tempFile1Name [MAX_FILENAME];
extern char tempFile2Name [MAX_FILENAME];

// FUNCTION PROTOTYPES

StatusCode open_files(int argc, char *argv[]);
StatusCode get_input_filename(int argc, char *argv[]);
StatusCode get_output_filename(int argc, char *argv[]);
StatusCode process_input_filename(void);
StatusCode process_output_filename(void);
void add_default_ext(char *filename, const char *default_ext);
int file_exists(const char *filename);
int files_same_name(const char *filename1, const char *filename2);
StatusCode create_backup(void);
StatusCode open_listing(void);
StatusCode open_temps(void);
void close_all(void);
void delete_temps(void);


#endif

