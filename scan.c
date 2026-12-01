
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
    
/* state transition table */
int delta[][10] = {
                
<<<<<<< Updated upstream
    /*          0,  1,  2,  3,  4,  5,  6,  7,  8,  9*/
    /*  0 */ {  1,  0,  0,  0, 41, 11, 12, 13, 16, 19},
    /*  1 */ {  1, 31, 31, 31, 31, 31, 31, 31, 31, 31}
    // /*  2 */ { 42, 42, 42, 42, 42, 13, 42, 42, 42,  0},
    ///*  3 */ {   }
    ///*  4 */ {   }
    ///*  5 */ {   }
    ///*  6 */ {   }
    ///*  7 */ {   }
    ///*  8 */ {   }

=======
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
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
    switch(c)
=======
    else if (c == 'E' || c == 'e')
        return EXPONENT;
    else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return LETTER;
    switch(c)   
>>>>>>> Stashed changes
    {
        case  '+': return PLUS;
        case '\r':
        case '\n': return NEWLINE;
        case  ' ': return SPACE;
        case '\t': return TAB;
        case  EOF: return EOFCHAR;
        case  '=': return EQUAL;
        case '-': return MINUS;
        case '/': return DIVIDE;
        // case '*': return MULTIPLY;
        // case '**': return RAISE;
        // case ',': return COMMA;
        // case ';': return SEMICOLON;
        // case ':=': return ASSIGN;
        // case '<=': return LTEQUAL;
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
        case 41: return "Illegal character";
        case 42: return "Use two equal signs";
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
    while (state < 3)
    {
        char c = mygetchar();
        placeholder[0] = c;
        int ch = charclass(c);
        state = delta[state][ch];
        /* printf("class:"+ch+"("+c+") -> state "+ state); */
        if (state == 0)
        /* reset if brought back to state 0 (white spaces and comments) */
            strcpy(temp.lexeme,"");
        else if (state < 30) /* no pushback */
            strcat(temp.lexeme, placeholder);
    }
    if (state > 40) /* greater than 40 means error */
    {
        fprintf(fptr, "Lexical Error: %s (line #%d)\n", errormessage(state), linenum);
        temp.id = 0; /* error token */
        strcpy(temp.lexeme,"");
    }
    else if (state >= 30) /* 20 plus means valid token with pushback */
    {
        temp.id = state % 10;
        pushback = TRUE;
    }
    else if (state >= 10) /* 10 plus means valid token with NO pushback */
    {
        // temp.id = state % 10;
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

