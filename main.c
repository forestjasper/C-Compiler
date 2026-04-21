/***********************
               PROGRAM 4
                CMSC 4180 LANG. TRANSLATION
                GROUP 6 Nik Roebuck & Jasper Martin 
                roe01807@pennwest.edu
                mar3412@pennwest.edu
************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "file.h"
#include "scanner.h"
#include "parser.h"

int main(int argc, char *argv[])
{
    StatusCode status;

    status = open_files(argc, argv);

    if (status == CONTINUE)
    {
        system_goal();   // start recursive descent parser
    }

    printLexicalErrors();

    close_all();

    return 0;
}