/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
************************/
#ifndef SCANNER_H
#define SCANNER_H

#define MAX_TOKEN_LENGTH 100
#define MAX_LINE_LENGTH 256

// TOKENS FROM ASSIGNMENT
// DONT FORGET COMMA WHEN EDITING HARD TO SEE

typedef enum {
    BEGIN,
    END,
    READ,
    WRITE,
    IF,
    THEN,
    ELSE,
    ENDIF,
    WHILE,
    ENDWHILE,
    ID,
    INTLITERAL,
    FALSEOP,
    TRUEOP,
    NULLOP,
    LPAREN,
    RPAREN,
    SEMICOLON,
    COMMA,
    ASSIGNOP,
    PLUSOP,
    MINUSOP,
    MULTOP,
    DIVOP,
    NOTOP,
    LESSOP,
    LESSEQUALOP,
    GREATEROP,
    GREATEREQUALOP,
    EQUALOP,
    NOTEQUALOP,
    ANDOP,
    OROP,
    SCANEOF,
    ERROR
} TokenType;

// CURRENT TOKEN
extern char tokenBuffer[MAX_TOKEN_LENGTH]; 
// CURRENT LINE
extern char lineBuffer[MAX_LINE_LENGTH];
// TOKEN TO STRING
const char* tokenTypeToString(TokenType token);

TokenType scanner(void);
void printLexicalErrors(void);

#endif
