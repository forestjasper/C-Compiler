/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
************************/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "file.h"

// DEFINING VARIABLES

FILE *inputFile = NULL;
FILE *outputFile = NULL;
FILE *listingFile = NULL;
FILE *tempFile1 = NULL;
FILE *tempFile2 = NULL;

char inputFileName[MAX_FILENAME] = "";
char outputFileName[MAX_FILENAME] = "";
char listingFileName[MAX_FILENAME] = "";
char tempFile1Name[MAX_FILENAME] = "";
char tempFile2Name[MAX_FILENAME] = "";


// STARTING FUNCTIONS BELOW

StatusCode open_files(int argc, char *argv[]){
    StatusCode status = CONTINUE;
    
    // FUNCTION TO OPEN FILES. EACH STEP NEEDS TO OCCUR TO MOVE TO THE NEXT
    if (status == CONTINUE)
        status = get_input_filename(argc, argv);
        
    if (status == CONTINUE)
        status = process_input_filename();
        
    if (status == CONTINUE)
        status = get_output_filename(argc, argv);
        
    if (status == CONTINUE)
        status = process_output_filename();
        
    if (status == CONTINUE)
        status = open_listing();
    
    if (status == CONTINUE)
        status = open_temps();
        
    return status;
}

StatusCode get_input_filename(int argc, char *argv[])
{
    StatusCode status = CONTINUE;

    if (argc >= 2)
    {
        // Copy first command line argument as input filename
        strncpy(inputFileName, argv[1], MAX_FILENAME - 1);
        inputFileName[MAX_FILENAME - 1] = '\0';
    }
    else
    {
        // No command line argument
        inputFileName[0] = '\0';
    }

    return status;
}


StatusCode get_output_filename(int argc, char *argv[])
{
    StatusCode status = CONTINUE;

    if (argc == 3)
    {
        // Copy second command line argument as output filename
        strncpy(outputFileName, argv[2], MAX_FILENAME - 1);
        outputFileName[MAX_FILENAME - 1] = '\0';
    }
    else if (argc > 3)
    {
        // Too many arguments, show error
        printf("Too many command-line arguments.\n");
        status = QUIT;
    }
    else
    {
        // No output filename provided
        outputFileName[0] = '\0';
    }

    return status;
}

// PROCESSING FILE NAMES 

StatusCode process_input_filename(void)
{
    StatusCode status = CONTINUE;
    int valid = 0;

    // Keep prompting until valid input file is found or user quits
    while (status == CONTINUE && valid == 0)
    {
        // Prompt user
        if (strlen(inputFileName) == 0)
        {
            printf("Enter input file name: ");
            if (fgets(inputFileName, MAX_FILENAME, stdin) == NULL)
            {
                // fgets failed (EOF/Ctrl+D)
                status = QUIT;
            }
            else
            {
                // Remove newline character from input
                inputFileName[strcspn(inputFileName, "\n")] = '\0';
            }
        }

        // Check if empty
        if (status == CONTINUE && strlen(inputFileName) == 0)
        {
            status = QUIT;
        }
        else if (status == CONTINUE)
        {
            // Add .IN extension 
            add_default_ext(inputFileName, DEFAULT_INPUT_EXT);

            // Check exists
            if (!file_exists(inputFileName))
            {
                printf("File does not exist.\n");
                // Clear filename to reprompt
                inputFileName[0] = '\0';
            }
            else
            {
                // Try to open
                inputFile = fopen(inputFileName, "r");
                if (inputFile == NULL)
                {
                    printf("Cannot open input file.\n");
                    // Clear filename to reprompt
                    inputFileName[0] = '\0';
                }
                else
                {
                    // Successfully opened input file
                    valid = 1;
                }
            }
        }
    }

    return status;
}

StatusCode process_output_filename(void)
{
    StatusCode status = CONTINUE;
    int valid = 0;
    char choice[10];

    // Keep prompting until valid output file is created or user quits
    while (status == CONTINUE && valid == 0)
    {
        int ok = 1;  // Flag to track if current filename is acceptable
        int fileAlreadyExists = 0;  // Track if file exists before user choice

        // Prompt for input
        if (strlen(outputFileName) == 0)
        {
            printf("Enter output file name (Enter = default): ");
            if (fgets(outputFileName, MAX_FILENAME, stdin) == NULL)
            {
                // fgets failed (EOF/Ctrl+D)
                status = QUIT;
            }
            else
            {
                // Remove newline character from input
                outputFileName[strcspn(outputFileName, "\n")] = '\0';
            }
        }

        // Use input name
        if (status == CONTINUE && strlen(outputFileName) == 0)
        {
            char base[MAX_FILENAME];
           
            strcpy(base, inputFileName);
            // Remove extension 
            char *dot = strrchr(base, '.');
            if (dot) *dot = '\0';
            // default name for output
            strcpy(outputFileName, base);
            printf("Using default name: %s\n", outputFileName);
        }

        // Add .OUT extension 
        add_default_ext(outputFileName, DEFAULT_OUTPUT_EXT);

        // checking names
        if (files_same_name(inputFileName, outputFileName))
        {
            printf("Input and output cannot match.\n");
            ok = 0;
            outputFileName[0] = '\0';
        }

        // Checking listing file conflicts
        if (ok)
        {
            char proposedListing[MAX_FILENAME];
            //Make listing file name.
            strcpy(proposedListing, outputFileName);
            char *dot = strrchr(proposedListing, '.');
            
          
            if (dot != NULL && strcmp(dot, DEFAULT_OUTPUT_EXT) == 0)
            {
                // Output has .OUT, replace with .LIS
                strcpy(dot, LISTING_EXT);
            }
            else if (dot != NULL)
            {
                // Output has different extension, add .LIS after 
                strcat(proposedListing, LISTING_EXT);
            }
            else
            {
                // add .LIS
                strcat(proposedListing, LISTING_EXT);
            }
            
            // Check for input-listing conflict 
            if (files_same_name(proposedListing, inputFileName))
            {
                printf("Error: Output file '%s' would create listing file '%s'\n", 
                       outputFileName, proposedListing);
                printf("which conflicts with input file '%s'.\n", inputFileName);
                ok = 0;
                outputFileName[0] = '\0';
            }
        }

		// Checking file existence
        if (ok)
        {
            fileAlreadyExists = file_exists(outputFileName);
        }

        // If output file already exists, give user options
        if (ok && fileAlreadyExists)
        {
            printf("Output file '%s' already exists.\n", outputFileName);
            printf("Choose: (O)verwrite, (R)ename, or (Q)uit: ");
            
            if (fgets(choice, sizeof(choice), stdin) == NULL)
            {
                // fgets failed
                status = QUIT;
            }
            else
            {
                // Remove newline from choice
                choice[strcspn(choice, "\n")] = '\0';

                if (choice[0] == 'O' || choice[0] == 'o')
                {
                    // User chose to overwrite - create backup first
                    create_backup();
                    // IMPORTANT: After backup, the original file is gone (renamed to .BAK)
                    fileAlreadyExists = 0;  // File no longer exists after rename
                }
                else if (choice[0] == 'R' || choice[0] == 'r')
                {
                    // User chose to rename - clear filename to reprompt
                    ok = 0;
                    outputFileName[0] = '\0';
                    printf("Please enter a different filename.\n");
                }
                else if (choice[0] == 'Q' || choice[0] == 'q')
                {
                    // User chose to quit
                    status = QUIT;
                }
                else
                {
                    // Invalid choice entered
                    printf("Invalid choice. Please enter O, R, or Q.\n");
                    ok = 0;
                    outputFileName[0] = '\0';
                }
            }
        }

        // No errors - make file
        if (ok && status == CONTINUE && !fileAlreadyExists)
        {
            outputFile = fopen(outputFileName, "w");
            if (outputFile == NULL)
            {
                printf("Cannot create output file.\n");
                outputFileName[0] = '\0';
            }
            else
            {
                // Successfully created output
                valid = 1;
                printf("Output file '%s' created.\n", outputFileName);
            }
        }
    }

    return status;
}


void add_default_ext(char *filename, const char *default_ext)
{
    char *dot = NULL;

    if (filename != NULL && default_ext != NULL)
    {
        // Find the last . in the name
        dot = strrchr(filename, '.');
        if (dot == NULL)
        {
            // No extension, add default
            strncat(filename, default_ext, MAX_FILENAME - strlen(filename) - 1);
        }
        // If . exists, theres an extension 
    }
}

int file_exists(const char *filename)
{
    int exists = 0;
    FILE *fp = NULL;

    if (filename != NULL)
    {
        // Open file
        fp = fopen(filename, "r");
        if (fp != NULL)
        {
            // File openable
            exists = 1;
            fclose(fp);
        }
        // If fopen returns NULL, file isue
    }

    return exists;
}


int files_same_name(const char *filename1, const char *filename2)
{
    int sameName = 0;

    if (filename1 != NULL && filename2 != NULL)
    {
        // Compare filenames
        if (strcmp(filename1, filename2) == 0)
        {
            sameName = 1;
        }
    }

    return sameName;
}


StatusCode create_backup(void)
{
    StatusCode status = CONTINUE;
    char backupName[MAX_FILENAME];
    char *dot;

    // Start with output 
    strcpy(backupName, outputFileName);
    
    // Find the extension
    dot = strrchr(backupName, '.');
    
    if (dot != NULL)
    {
        // Replace  with .BAK
        strcpy(dot, BACKUP_EXT);  
    }
    else
    {
        // No extension found, just add .BAK
        strcat(backupName, BACKUP_EXT);
    }

    // Try to remove old backup if it exists
    remove(backupName);
    
    // Rename current output to backup 
    if (rename(outputFileName, backupName) == 0)
    {
        printf("Backup created: %s\n", backupName);
    }
    else
    {
        printf("Warning: Could not create backup.\n");
   
    }

    return status;
}

StatusCode open_listing(void)
{
    StatusCode status = CONTINUE;
    char *dot = NULL;

    // Create listing file
    strcpy(listingFileName, outputFileName);
    
    // Find the extension 
    dot = strrchr(listingFileName, '.');
    if (dot != NULL && strcmp(dot, DEFAULT_OUTPUT_EXT) == 0)
    {
        // replace with .LIS
        strcpy(dot, LISTING_EXT);
    }
    else if (dot != NULL)
    {
        // Output has different extension, add .LIS after it
        strcat(listingFileName, LISTING_EXT);
    }
    else
    {
        // Output has no extension, add .LIS
        strcat(listingFileName, LISTING_EXT);
    }

    // Check for input-listing conflict
    if (files_same_name(listingFileName, inputFileName))
    {
        printf("Error: Listing file '%s' would have same name as input file.\n", listingFileName);
        status = QUIT;
    }
    else
    {
        // Create the listing file
        listingFile = fopen(listingFileName, "w");
        if (listingFile == NULL)
        {
            printf("Error: Cannot create listing file '%s'.\n", listingFileName);
            status = QUIT;
        }
        else
        {
            printf("Listing file '%s' created.\n", listingFileName);
        }
    }

    return status;
}


StatusCode open_temps(void)
{
    StatusCode status = CONTINUE;

    strcpy(tempFile1Name, "temp1.tmp");
    strcpy(tempFile2Name, "temp2.tmp");

    tempFile1 = fopen(tempFile1Name, "w+");
    tempFile2 = fopen(tempFile2Name, "w+");

    if (tempFile1 == NULL || tempFile2 == NULL)
    {
        status = QUIT;
    }

    // temp files empty for prog. 3

    return status;
}


void close_all(void)
{
    char ch;

    /* ---- Append Temp1 to Output ---- */
    /*
    if (tempFile1 != NULL && outputFile != NULL)
    {
        rewind(tempFile1);

        while ((ch = fgetc(tempFile1)) != EOF)
        {
            fputc(ch, outputFile);
        }
    }
    */

    /* ---- Append Temp2 to Output ---- */
    /*
    if (tempFile2 != NULL && outputFile != NULL)
    {
        rewind(tempFile2);

        while ((ch = fgetc(tempFile2)) != EOF)
        {
            fputc(ch, outputFile);
        }
    }
    */

    /* ---- Close all open files ---- */
    if (inputFile != NULL) fclose(inputFile);
    if (outputFile != NULL) fclose(outputFile);
    if (listingFile != NULL) fclose(listingFile);
    if (tempFile1 != NULL) fclose(tempFile1);
    if (tempFile2 != NULL) fclose(tempFile2);

    /* ---- Delete ONLY Temp1 ---- */
    remove(tempFile1Name);

    /* remove(tempFile2Name); */  /* Must remain commented */

    /* Reset pointers */
    inputFile = outputFile = listingFile = NULL;
    tempFile1 = tempFile2 = NULL;
}



void delete_temps(void){
    
    // DELETING TEMPORARY FILES. COMMENT OUT FOR PROGRAM 1
    // remove(tempFile1Name);
    // remove(tempFile2Name);
    
}
