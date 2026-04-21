/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
    
    Added file for code gen (Prog. 4) 
************************/
#ifndef ACTION_H
#define ACTION_H

extern char operandStack[50][512];
extern int operandTop;

void start_codegen(void);
void finish_codegen(void);

void assign_codegen(const char *lhs);

void read_id_codegen(const char *id);
void write_expr_codegen(const char *expr);

void declare_id(const char *id);
void process_id(const char *id);
void process_literal(const char *lit);
void process_op(const char *op);

void gen_infix(void);
void gen_condition(void);

void open_tmp(void);
void write_temp(void);
void start_if_codegen(void);
void else_codegen(void);
void end_block_codegen(void);

#endif
