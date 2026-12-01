
/* this module defines a gettoken() function      */
/* call openfile("filename") to set up the module */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "scan.h"
//#include "token.h"

/* character classes */
#define DIGIT        0
#define NEWLINE      1
#define SPACE        2
#define TAB          3
#define OTHER        4
#define PLUS         5
#define MINUS        6
#define DIVIDE       7
#define EQUAL        8
#define EOFCHAR      9
#define MULTIPLY    10
#define COLON       11
#define LT          12
#define GT          13
#define NotEqual    14
#define QUOTE       15
#define UNDERSCORE  16
#define LETTER      17
#define SEMICOLON   18
#define COMMA       19
#define LEFTPAREN   20
#define RIGHTPAREN  21
#define PERIOD      22
#define EXPONENT    23
    
/* state transition table */
int delta[][24] = {
                
    /*          0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, */
    /*  0 */ {  1,  0,  0,  0, 51, 21, 22, 15, 26, 29,  2,  3,  4,  5,  6,  7,  8,  8, 31, 32, 34, 35, 51,  8 },
    /*  1 */ {  1, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 10, 12 },
    /*  2 */ { 43, 43, 43, 43, 43, 43, 43, 43, 43, 43, 25, 43, 43, 43, 43, 43, 43, 43, 43, 43, 43, 43, 43, 43 },
    /*  3 */ { 42, 42, 42, 42, 42, 42, 42, 42, 33, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42, 42 },
    /*  4 */ { 44, 44, 44, 44, 44, 44, 44, 44, 24, 44, 44, 44, 44, 44, 44, 44, 44, 44, 44, 44, 44, 44, 44, 44 },
    /*  5 */ { 45, 45, 45, 45, 45, 45, 45, 45, 27, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45 },
    /*  6 */ { 51, 51, 51, 51, 51, 51, 51, 51, 28, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51 },
    /*  7 */ {  7, 53, 7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  9,  7,  7,  7,  7,  7,  7,  7,  7 },
    /*  8 */ {  8, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47, 47,  8,  8, 47, 47, 47, 47, 47,  8 },
    /*  9 */ { 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46, 46 },
   /*  10 */ { 11, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
   /*  11 */ { 11, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 52, 12 },
   /*  12 */ { 14, 52, 52, 52, 52, 13, 13, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
   /*  13 */ { 14, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
   /*  14 */ { 14, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41 },
   /*  15 */ { 48, 48, 48, 48, 48, 48, 48, 16, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48 },
   ///*  16 */ { 16, 23, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 },
   /*  16 */ { 16,  0, 16, 16, 16, 16, 16, 16, 16, 29, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 },
};

#define MAXLINELEN 1000

FILE *file;
static int linenum = 1; // initializes the scanner to start reading at the first line of an input file
char line[MAXLINELEN]; // array of characters where input lines are stored
int len = 0; 
int ptr = 1;
int pushback = FALSE; // int pushback acting as a boolean if the scanner needs to pushback when scanning
char charread = '\0';

/**
 * @brief Opens file of inputted file name
 * @param pointer to filename
 */
int openfile(char *filename)
{
    file = fopen(filename,"r");
    if (file == NULL)
    {
       printf("File not found.");
       exit(1);
    }
    return 0;
}

// function that returns character from file
char mygetchar()
{
    if (pushback)
    {
        pushback = FALSE;
    }
    else
    {
    	charread = fgetc(file);
    	if (charread == '\n')
    	   linenum++;
    }
    // printf("-->%d\n", charread);
    return charread;
}

// returns scanner's current line number
int getlinenumber()
{
    return linenum;
}

void resetLineNumber()
{
    linenum = 1;
}

/**
 * @brief Scans and detects character type from inputted character
 * @param c Input chracter that the scanner will detect
 * @return Keyword to match to the lookup for the state table
 */
int charclass(char c)
{
    if ((c>='0') && (c<='9'))
        return DIGIT;
    else if (c == 'E' || c == 'e')
        return EXPONENT;
    else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return LETTER;
    switch(c)   
    {
        case  '+': return PLUS;
        case '\r':
        case '\n': return NEWLINE;
        case  ' ': return SPACE;
        case '\t': return TAB;
        case  EOF: return EOFCHAR;
        case  '=': return EQUAL;
        case '-' : return MINUS;
        case '/' : return DIVIDE;
        case '*' : return MULTIPLY;
        case ':' : return COLON;
        case '<' : return LT;
        case '>' : return GT;
        case '!' : return NotEqual;
        case '"' : return QUOTE;
        case '_' : return UNDERSCORE;
        case ';' : return SEMICOLON;
        case ',' : return COMMA;
        case '(' : return LEFTPAREN;
        case ')' : return RIGHTPAREN;
        case '.' : return PERIOD;
        default  : return OTHER;
    }
}

/** 
 * @brief Function that gets called when error message is needed
 * @param errnum Inputted error number when there is an invalid user input
 * @return Corresponding string error message
 */
const char *errormessage(int errnum) 
{
    switch(errnum)
    {
        case 51: return "Illegal character/character sequence";
        case 52: return "Invalid number format";
        case 53: return "Unterminated string";
        default: return "Unspecified error";
    }
}

/**
 * @brief Function that retrieves the next token in an input txt
 * @return Token object
 */
struct token gettoken(FILE *fptr)
{
    int state = 0;      // starting state 0, following DFA
    struct token temp;  // initialized token object

    strcpy(temp.lexeme,"");
    char placeholder[] = {'.','\0'}; /* single character string */
    while (state < 20)
    {
        char c = mygetchar();
        placeholder[0] = c;
        int ch = charclass(c);
        state = delta[state][ch];
        /* printf("class:"+ch+"("+c+") -> state "+ state); */
        if (state == 0)
        /* reset if brought back to state 0 (white spaces and comments) */
            strcpy(temp.lexeme,"");
        else if (state < 40) /* no pushback */
            strcat(temp.lexeme, placeholder);
    }
    if (state > 50) /* greater than 50 means error */
    {
        fprintf(fptr, "Lexical Error: %s (line #%d)\n", errormessage(state), linenum);
        temp.id = 0; /* error token */
        strcpy(temp.lexeme,"");
    }
    else if (state >= 40) /* 40 plus means valid token with pushback */
    {
        temp.id = state % 10;
        pushback = TRUE;
    }
    else if (state >= 20) /* 20 plus means valid token with NO pushback */
    {
        temp.id = state - 10;
        pushback = FALSE;
    }

    if (temp.id == TokenIdentifier)
    {
        if      (strcmp(temp.lexeme, "PRINT") == 0) temp.id = TokenPrint;
        else if (strcmp(temp.lexeme, "IF")    == 0) temp.id = TokenIf;
        else if (strcmp(temp.lexeme, "ELSE")  == 0) temp.id = TokenElse;
        else if (strcmp(temp.lexeme, "ENDIF") == 0) temp.id = TokenEndif;
        else if (strcmp(temp.lexeme, "SQRT")  == 0) temp.id = TokenSqrt;
        else if (strcmp(temp.lexeme, "AND")   == 0) temp.id = TokenAnd;
        else if (strcmp(temp.lexeme, "OR")    == 0) temp.id = TokenOr;
        else if (strcmp(temp.lexeme, "NOT")   == 0) temp.id = TokenNot;
    }
    
    return temp;
}

