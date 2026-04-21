/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
    
    Added file for code gen (Prog. 4) 
************************/
#include <stdio.h>
#include <string.h>

#include "file.h"
#include "action.h"

static int tempCount=0;
static int conditionMode = 0;
static void create_temp(char *result);
static void add_symbol(const char *id);
static FILE *statementFile = NULL;
static FILE *footerFile = NULL;
static const char *map_operator(const char *op);

// Operand stack
char operandStack[50][512];
int operandTop=-1;

// Operator stack
static char operatorStack[50][10];
static int operatorTop=-1;

static char symbolTable[100][50];
static int symbolCount = 0;
static FILE *codeFile = NULL;

void push_operand(const char *s)
{
    operandTop++;

    strcpy(operandStack[operandTop],s);
}

void push_operator(const char *s)
{
    operatorTop++;

    strcpy(operatorStack[operatorTop],s);
}

// start generated C file
void start_codegen(void)
{
    codeFile = outputFile;
    // TEMP FILE WRITES COMMENTED OUT
    /* statementFile = tempFile1; */
    /* footerFile = tempFile2; */
    statementFile = codeFile;
    footerFile = codeFile;
    fprintf(codeFile,"#include <stdio.h>\n");
    fprintf(codeFile,"int main()\n{\n");

}


// finish generated C file
void finish_codegen(void)
{
    fprintf(footerFile,"return 0;\n");
    fprintf(footerFile,"}\n");
}


// assignment action
void assign_codegen(const char *lhs)
{
    if (operandTop >= 0)
    {
        // WRITE FINAL ASSIGNMENT STATEMENT
        fprintf(statementFile,"%s=%s;\n", lhs, operandStack[operandTop--]);
    }
}


// generate scanf
void read_id_codegen(const char *id)
{
    fprintf(statementFile,
       "scanf(\"%%d\",&%s);\n",
       id);
}


// generate printf
void write_expr_codegen(const char *expr)
{
    fprintf(statementFile,
       "printf(\"%%d\\n\",%s);\n",
       expr);
}

void declare_id(const char *id)
{
    add_symbol(id);
}


// process identifiers
void process_id(const char *id)
{
    push_operand(id);
    add_symbol(id);
}


// process integer literals
void process_literal(const char *lit)
{
    push_operand(lit);
}


// process operators
void process_op(const char *op)
{
   push_operator(map_operator(op));
}


// generate infix
// generate infix using temps
void gen_infix(void)
{
    char left[256];
    char right[256];
    char op[10];
    char newTemp[50];

    if(operandTop >=1 && operatorTop >=0)
    {
        strcpy(right,operandStack[operandTop--]);

        strcpy(left,operandStack[operandTop--]);

        strcpy(op,operatorStack[operatorTop--]);

        if (conditionMode)
        {
            // CONDITIONS STAY AS C EXPRESSIONS
            snprintf(operandStack[++operandTop], sizeof(operandStack[0]), "(%s %s %s)", left, op, right);
        }
        else
        {
            // EXPRESSIONS USE TEMP VARIABLES
            create_temp(newTemp);
            fprintf(statementFile,"%s=%s %s %s;\n", newTemp, left, op, right);
            push_operand(newTemp);
        }
    }
}

void gen_condition(void)
{
    gen_infix();
}

/* while support */
void open_tmp(void)
{
    // START CONDITION BUILD FOR IF/WHILE
    conditionMode = 1;
}

void write_temp(void)
{
   conditionMode = 0;
   fprintf(statementFile,"while(%s)\n{\n", operandStack[operandTop--]);
}

void start_if_codegen(void)
{
   // WRITE IF HEADER
   conditionMode = 0;
   fprintf(statementFile,"if(%s)\n{\n", operandStack[operandTop--]);
}

void else_codegen(void)
{
   // WRITE ELSE BLOCK
   fprintf(statementFile,"}\nelse\n{\n");
}

void end_block_codegen(void)
{
   // CLOSE IF/WHILE BLOCK
   fprintf(statementFile,"}\n");
}

static void create_temp(char *result)
{
    // TEMP VARIABLE NAMES FOR GENERATED CODE
    sprintf(result,"Temp%d",tempCount + 1);
    tempCount++;
    add_symbol(result);
}
static void add_symbol(const char *id)
{
    for(int i = 0; i < symbolCount; i++)
    {
        if(strcmp(symbolTable[i], id) == 0)
            return; // already exists
    }

    strcpy(symbolTable[symbolCount], id);
    symbolCount++;
    fprintf(codeFile, "int %s;\n", id);
}

static const char *map_operator(const char *op)
{
    // CHANGE MICRO OPERATORS TO C OPERATORS
    if (strcmp(op, "=") == 0)
        return "==";
    if (strcmp(op, "<>") == 0)
        return "!=";
    if (strcmp(op, "and") == 0)
        return "&&";
    if (strcmp(op, "or") == 0)
        return "||";
    return op;
}
