/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
    
    Added file for parser (Prog. 3) 
************************/


#include <stdio.h>
#include <string.h>

#include "file.h"
#include "scanner.h"
#include "parser.h"
#include "action.h"

// current token
static TokenType currentToken;

// syntax error count
static int syntaxErrorCount = 0;

// buffer for statements
static char statementBuffer[256];

// clear buffer
static void clearStatement(void)
{
    statementBuffer[0] = '\0';
}
// append current token to buffer
static void appendToken(void)
{
    strcat(statementBuffer, tokenBuffer);
}
// print statement
static void printStatement(void)
{
    //fprintf(outputFile,"Statement: %s\n",statementBuffer);
    clearStatement();
}

// parser start point

void system_goal(void)
{
    currentToken = scanner(); // get first token
	
	start_codegen();
	
    program(); // start parsing

    match(SCANEOF); // reached eof
    
    finish_codegen();

   // fprintf(outputFile,"Statement: EOF\n");
	// printing total errors
    fprintf(listingFile,
        "\n%d Syntax Error(s).\n",
        syntaxErrorCount);
}

// parsing the program

static void program(void)
{
    match(BEGIN);

    statement_list();

    if(currentToken == END)
    {
        match(END);
        //fprintf(outputFile,"Statement: END\n");
    }
    else
    {
        syntax_error("Missing END");
    }
}

// Handling multiple statements

static void statement_list(void)
{
    while(currentToken == ID ||
          currentToken == READ ||
          currentToken == WRITE ||
          currentToken == IF ||
          currentToken == WHILE)
    {
        statement();
    }
}

// handling different statement types
static void statement(void)
{
	// asign type
    if(currentToken == ID)
    {
        clearStatement();

        char lhs[50];
		strcpy(lhs,tokenBuffer);
		declare_id(lhs);
		
		match(ID);
		
		match(ASSIGNOP);
		
		expression();
		assign_codegen(lhs);
		
		match(SEMICOLON);

        printStatement();
    }
	// READ token
    else if(currentToken == READ)
    {
        clearStatement();

        match(READ);
        match(LPAREN);

        id_list();

        match(RPAREN);
        match(SEMICOLON);

        printStatement();
    }
	// WRITE token
    else if(currentToken == WRITE)
    {
        clearStatement();

        match(WRITE);
        match(LPAREN);

        expr_list();

        match(RPAREN);
        match(SEMICOLON);

        printStatement();
    }
	// IF token
    else if(currentToken == IF)
    {
        clearStatement();

        match(IF);
        match(LPAREN);
        // START BUILDING IF CONDITION
        open_tmp();

        condition();

        match(RPAREN);
        // WRITE IF HEADER AFTER CONDITION IS COMPLETE
        start_if_codegen();
	// look for THEN
        if(currentToken == THEN)
        {
            match(THEN);
        }
        else
        {
            syntax_error("Missing THEN");
            recover();
            return;   
        }

        printStatement();

        statement_list();
		// else or end if
        if(currentToken == ELSE || currentToken == ENDIF)
        {
            if_tail();
        }
        else
        {
            syntax_error("Missing ENDIF");
            recover();
            return;   
        }
    }
	// WHILE token
    else if(currentToken == WHILE)
    {
        clearStatement();
        match(WHILE);
        match(LPAREN);
        // START BUILDING WHILE CONDITION
        open_tmp();

        condition();
        match(RPAREN);
        // WRITE WHILE HEADER AFTER CONDITION IS COMPLETE
        write_temp();
		statement_list();
		
        if(currentToken == ENDWHILE)
        {
           match(ENDWHILE);
           end_block_codegen();
        }
        else
        {
            syntax_error("Missing ENDWHILE");
            recover();
        }
    }
	// error handle
    else
    {
        syntax_error("Invalid statement");
        recover();
    }
}

// handles else/endif from if statements
static void if_tail(void)
{
    if(currentToken == ELSE)
    {
        match(ELSE);
        else_codegen();
        //fprintf(outputFile,"Statement: ELSE\n");

        statement_list(); // parse statements from ELSE
	//  closing endif
        if(currentToken == ENDIF)
        {
            match(ENDIF);
            end_block_codegen();
            //fprintf(outputFile,"Statement: ENDIF\n");
        }
        else
        {
            syntax_error("Missing ENDIF");
            recover();
            return;
        }
    }

    else if(currentToken == ENDIF)
    {
        match(ENDIF);
        end_block_codegen();
        //fprintf(outputFile,"Statement: ENDIF\n");
    }

    else if(currentToken == END)
    {
        return; // allow program() to handle END
    }
	// anything not expected is an error
    else
    {
        syntax_error("Missing ENDIF");
        recover();
    }
}
// ID list
static void id_list(void)
{
    char id[50];

    strcpy(id, tokenBuffer);
    match(ID);
    process_id(id);
    read_id_codegen(id);

    while(currentToken == COMMA)
    {
        match(COMMA);
        strcpy(id, tokenBuffer);
        match(ID);
        process_id(id);
        read_id_codegen(id);
    }
}

// expression list
static void expr_list(void)
{
    expression();
    write_expr_codegen(operandStack[operandTop--]);

    while(currentToken == COMMA)
    {
        match(COMMA);
        expression();
        write_expr_codegen(operandStack[operandTop--]);
    }
}

// condition expressions
static void condition(void)
{
    if(currentToken == LPAREN)
    {
        // HANDLE NESTED CONDITIONS
        match(LPAREN);
        condition();
        match(RPAREN);
    }
    else if(currentToken == MINUSOP)
    {
        // HANDLE NEGATIVE CONDITION VALUE
        match(MINUSOP);
        condition();
        if(operandTop >= 0)
        {
            char value[256];
            strcpy(value, operandStack[operandTop--]);
            snprintf(operandStack[++operandTop], sizeof(operandStack[0]), "(-%s)", value);
        }
    }
    else
    {
        c_expression();
    }

    while(currentToken == ANDOP ||
          currentToken == OROP)
    {
        // COMBINE CONDITION PARTS
        process_op(tokenBuffer);
        match(currentToken);
        c_expression();
        gen_condition();
    }
}

// parse expressions

static void expression(void)
{
    term();

    while(currentToken == PLUSOP ||
          currentToken == MINUSOP)
    {
        process_op(tokenBuffer);
		match(currentToken);

		term();
		gen_infix();
    }
}

// terms
static void term(void)
{
    factor();

    while(currentToken == MULTOP ||
          currentToken == DIVOP)
    {
        process_op(tokenBuffer);
		match(currentToken);
		factor();
		gen_infix();
    }
}

// handling - or !

static void factor(void)
{
    if(currentToken == MINUSOP)
    {
        match(MINUSOP);
        factor();
        if(currentToken == ERROR)
        {
            return;
        }
        if(operandTop >= 0)
        {
            char value[256];
            strcpy(value, operandStack[operandTop--]);
            snprintf(operandStack[++operandTop], sizeof(operandStack[0]), "(-%s)", value);
        }
    }
    else if(currentToken == NOTOP)
    {
        match(NOTOP);
        factor();
        if(currentToken == ERROR)
        {
            return;
        }
        if(operandTop >= 0)
        {
            char value[256];
            strcpy(value, operandStack[operandTop--]);
            snprintf(operandStack[++operandTop], sizeof(operandStack[0]), "(!%s)", value);
        }
    }
    else
    {
        primary();
    }
}

// parse literals
static void primary(void)
{
    if(currentToken == ID)
    {
    	process_id(tokenBuffer);
        match(ID);
    }
    else if(currentToken == INTLITERAL)
    {
    	process_literal(tokenBuffer);
        match(INTLITERAL);
    }
    else if(currentToken == TRUEOP)
    {
        process_literal("1");
        match(TRUEOP);
    }
    else if(currentToken == FALSEOP)
    {
        process_literal("0");
        match(FALSEOP);
    }
    else if(currentToken == NULLOP)
    {
        process_literal("0");
        match(NULLOP);
    }
    else if(currentToken == LPAREN)
    {
        match(LPAREN);
        expression();
        match(RPAREN);
    }
    else
    {
        syntax_error("Invalid primary");
        recover();
    }
}

static void c_expression(void)
{
    c_term();

    while(currentToken == LESSOP ||
          currentToken == LESSEQUALOP ||
          currentToken == GREATEROP ||
          currentToken == GREATEREQUALOP ||
          currentToken == EQUALOP ||
          currentToken == NOTEQUALOP)
    {
        // RELATIONAL PART OF CONDITION
        process_op(tokenBuffer);
        match(currentToken);
        c_term();
        gen_condition();
    }
}

static void c_term(void)
{
    c_factor();

    while(currentToken == PLUSOP ||
          currentToken == MINUSOP)
    {
        // ADD/SUBTRACT INSIDE CONDITION
        process_op(tokenBuffer);
        match(currentToken);
        c_factor();
        gen_condition();
    }
}

static void c_factor(void)
{
    c_primary();

    while(currentToken == MULTOP ||
          currentToken == DIVOP)
    {
        // MULTIPLY/DIVIDE INSIDE CONDITION
        process_op(tokenBuffer);
        match(currentToken);
        c_primary();
        gen_condition();
    }
}

static void c_primary(void)
{
    if(currentToken == MINUSOP)
    {
        match(MINUSOP);
        c_primary();
        if(operandTop >= 0)
        {
            char value[256];
            strcpy(value, operandStack[operandTop--]);
            snprintf(operandStack[++operandTop], sizeof(operandStack[0]), "(-%s)", value);
        }
    }
    else if(currentToken == NOTOP)
    {
        match(NOTOP);
        c_primary();
        if(operandTop >= 0)
        {
            char value[256];
            strcpy(value, operandStack[operandTop--]);
            snprintf(operandStack[++operandTop], sizeof(operandStack[0]), "(!%s)", value);
        }
    }
    else if(currentToken == LPAREN)
    {
        match(LPAREN);
        c_expression();
        match(RPAREN);
    }
    else if(currentToken == ID)
    {
        process_id(tokenBuffer);
        match(ID);
    }
    else if(currentToken == INTLITERAL)
    {
        process_literal(tokenBuffer);
        match(INTLITERAL);
    }
    else if(currentToken == TRUEOP)
    {
        process_literal("1");
        match(TRUEOP);
    }
    else if(currentToken == FALSEOP)
    {
        process_literal("0");
        match(FALSEOP);
    }
    else if(currentToken == NULLOP)
    {
        process_literal("0");
        match(NULLOP);
    }
    else
    {
        syntax_error("Invalid condition");
        recover();
    }
}

// Match expected tokens
static void match(TokenType expected)
{
    if(currentToken == expected)
    {
       /* fprintf(outputFile,
            "Expected Token: %s Actual Token: %s\n",
            tokenTypeToString(expected),
            tokenBuffer);
		*/
        appendToken();

        currentToken = scanner();
    }
    else
    {
        syntax_error("Unexpected token");
        recover();   // error handling
    }
}

// count syntax errors
static void syntax_error(const char *msg)
{
    fprintf(listingFile,
        "Syntax Error: %s near %s\n",
        msg,
        tokenBuffer);

    syntaxErrorCount++;
}

// skipping invalid tokens
static void recover(void)
{
    while(currentToken != SEMICOLON &&
          currentToken != ENDIF &&
          currentToken != ELSE &&
          currentToken != ENDWHILE &&
          currentToken != END &&
          currentToken != SCANEOF)
    {
        currentToken = scanner();
    }
	// skip semicolon
    if(currentToken == SEMICOLON)
        currentToken = scanner();
}
