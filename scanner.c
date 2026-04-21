/***********************
    PROGRAM 4
    CMSC 4180 LANG. TRANSLATION
    GROUP 6 Nik Roebuck & Jasper Martin 
    roe01807@pennwest.edu
    mar3412@pennwest.edu
    
    Added file for scanner (Prog. 3) 
************************/

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "file.h"
#include "scanner.h"

char tokenBuffer[MAX_TOKEN_LENGTH];
char lineBuffer[MAX_LINE_LENGTH];


static int linePos = 0; // CURRENT POSITION
static int lineNumber = 0; // CURRENT LINE NUM
static int lexicalErrorCount = 0; // ERROR COUNT


static TokenType checkKeyword(const char *word);
static TokenType checkSymbol(char ch);



TokenType scanner(void)
{
    TokenType token = ERROR;
    int i = 0;
    char ch;

    memset(tokenBuffer, 0, sizeof(tokenBuffer));

    // NEW LINE
    while (lineBuffer[linePos] == '\0')
    {
        if (fgets(lineBuffer, MAX_LINE_LENGTH, inputFile) == NULL)
        {
            strcpy(tokenBuffer, "EOF");
            return SCANEOF;
        }

        lineNumber++;
        linePos = 0;

        // COPYING TO .LIS AND GIVING LINE NUM
        fprintf(listingFile, "%d %s", lineNumber, lineBuffer);
    }

    ch = lineBuffer[linePos];

    // SKIPPING OVER SPACES
    while (isspace(ch))
    {
        linePos++;
        ch = lineBuffer[linePos];

        if (ch == '\0')
            return scanner();
    }

    // lOOKING FOR -- AND THEN IGNORING WHATS AFTER. 
    
    if (ch == '-' && lineBuffer[linePos + 1] == '-')
    {
        linePos = strlen(lineBuffer);
        return scanner();
    }

    // SEEING IF KEYWORDS OR ID
    if (isalpha(ch))
    {
        while (isalnum(ch))
		{
   			tokenBuffer[i++] = tolower(ch);  // convert to lowercase
    		linePos++;
    		ch = lineBuffer[linePos];
		}

        tokenBuffer[i] = '\0';
        token = checkKeyword(tokenBuffer);
    }

    // CHECKING IF IT IS A DIGIT
    else if (isdigit(ch))
    {
        while (isdigit(ch))
        {
            tokenBuffer[i++] = ch;
            linePos++;
            ch = lineBuffer[linePos];
        }

        tokenBuffer[i] = '\0';
        token = INTLITERAL;
    }

    // LOOKING FOR SYMBOLS OR OPERATORS
    else
    {
        token = checkSymbol(ch);
    }

    return token;
}

// CHECKING FOR KEYWORDS

static TokenType checkKeyword(const char *word)
{
    if (strcmp(word, "begin") == 0) return BEGIN;
    if (strcmp(word, "end") == 0) return END;
    if (strcmp(word, "read") == 0) return READ;
    if (strcmp(word, "write") == 0) return WRITE;
    if (strcmp(word, "if") == 0) return IF;
    if (strcmp(word, "then") == 0) return THEN;
    if (strcmp(word, "else") == 0) return ELSE;
    if (strcmp(word, "endif") == 0) return ENDIF;
    if (strcmp(word, "while") == 0) return WHILE;
    if (strcmp(word, "endwhile") == 0) return ENDWHILE;
    if (strcmp(word, "true") == 0) return TRUEOP;
    if (strcmp(word, "false") == 0) return FALSEOP;
    if (strcmp(word, "null") == 0) return NULLOP;
    if (strcmp(word, "and") == 0) return ANDOP;
    if (strcmp(word, "or") == 0) return OROP;

    return ID;
}

// CHECKING FOR DIFFERENT SYMBOLS

static TokenType checkSymbol(char ch)
{
    TokenType token = ERROR;

    if (ch == '(') { token = LPAREN; strcpy(tokenBuffer, "("); linePos++; }
    else if (ch == ')') { token = RPAREN; strcpy(tokenBuffer, ")"); linePos++; }
    else if (ch == ';') { token = SEMICOLON; strcpy(tokenBuffer, ";"); linePos++; }
    else if (ch == ',') { token = COMMA; strcpy(tokenBuffer, ","); linePos++; }
    else if (ch == '+') { token = PLUSOP; strcpy(tokenBuffer, "+"); linePos++; }
    else if (ch == '-') { token = MINUSOP; strcpy(tokenBuffer, "-"); linePos++; }
    else if (ch == '*') { token = MULTOP; strcpy(tokenBuffer, "*"); linePos++; }
    else if (ch == '/') { token = DIVOP; strcpy(tokenBuffer, "/"); linePos++; }
    else if (ch == '!') { token = NOTOP; strcpy(tokenBuffer, "!"); linePos++; }
    else if (ch == '=') { token = EQUALOP; strcpy(tokenBuffer, "="); linePos++; }
	// CHECKING FOR LESS/NOT EQUAL SYMBOL
    else if (ch == '<')
    {
        if (lineBuffer[linePos + 1] == '=')
        {
            strcpy(tokenBuffer, "<=");
            linePos += 2;
            token = LESSEQUALOP;
        }
        else if (lineBuffer[linePos + 1] == '>')
        {
            strcpy(tokenBuffer, "<>");
            linePos += 2;
            token = NOTEQUALOP;
        }
        else
        {
            strcpy(tokenBuffer, "<");
            linePos++;
            token = LESSOP;
        }
    }
	// CHECKING GREATER/EQUAL
    else if (ch == '>')
    {
        if (lineBuffer[linePos + 1] == '=')
        {
            strcpy(tokenBuffer, ">=");
            linePos += 2;
            token = GREATEREQUALOP;
        }
        else
        {
            strcpy(tokenBuffer, ">");
            linePos++;
            token = GREATEROP;
        }
    }

    else if (ch == ':' && lineBuffer[linePos + 1] == '=')
    {
        strcpy(tokenBuffer, ":=");
        linePos += 2;
        token = ASSIGNOP;
    }

    else
    {
        tokenBuffer[0] = ch;
        tokenBuffer[1] = '\0';
		// COMMENT FOR ERRORS AND UPDATING ERROR COUNT
        fprintf(listingFile,
            "Error. %c not recognized in line %d.\n",
            ch, lineNumber);

        lexicalErrorCount++;
        linePos++;
        token = ERROR;
    }

    return token;
}

// TAKING THE TOKEN TO STRING

  const char* tokenTypeToString(TokenType token)
{
    switch (token)
    {
        case BEGIN: return "BEGIN";
        case END: return "END";
        case READ: return "READ";
        case WRITE: return "WRITE";
        case IF: return "IF";
        case THEN: return "THEN";
        case ELSE: return "ELSE";
        case ENDIF: return "ENDIF";
        case WHILE: return "WHILE";
        case ENDWHILE: return "ENDWHILE";
        case TRUEOP: return "TRUEOP";
        case FALSEOP: return "FALSEOP";
        case NULLOP: return "NULLOP";
        case ANDOP: return "ANDOP";
        case OROP: return "OROP";
        case ID: return "ID";
        case INTLITERAL: return "INTLITERAL";
        case LPAREN: return "LPAREN";
        case RPAREN: return "RPAREN";
        case SEMICOLON: return "SEMICOLON";
        case COMMA: return "COMMA";
        case PLUSOP: return "PLUSOP";
        case MINUSOP: return "MINUSOP";
        case MULTOP: return "MULTOP";
        case DIVOP: return "DIVOP";
        case NOTOP: return "NOTOP";
        case EQUALOP: return "EQUALOP";
        case LESSEQUALOP: return "LESSEQUALOP";
        case NOTEQUALOP: return "NOTEQUALOP";
        case LESSOP: return "LESSOP";
        case GREATEREQUALOP: return "GREATEREQUALOP";
        case GREATEROP: return "GREATEROP";
        case ASSIGNOP: return "ASSIGNOP";
        case SCANEOF: return "SCANEOF";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

//  WRITING THE ERRORS AND HOW MANY

void printLexicalErrors(void)
{
    fprintf(listingFile,
        "\n%d Lexical Error(s).\n",
        lexicalErrorCount);
}