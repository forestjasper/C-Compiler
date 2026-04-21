/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
    
    Added file for parser (Prog.3) 
************************/

#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"
#include "parser.h"

void system_goal(void);

static void program(void);
static void statement_list(void);
static void statement(void);
static void if_tail(void);

static void id_list(void);
static void expr_list(void);

static void condition(void);
static void expression(void);
static void term(void);
static void factor(void);
static void primary(void);
static void c_expression(void);
static void c_term(void);
static void c_factor(void);
static void c_primary(void);

static void match(TokenType expected);
static void syntax_error(const char *msg);
static void recover(void);

static void clearStatement(void);
static void appendToken(void);
static void printStatement(void);

#endif
