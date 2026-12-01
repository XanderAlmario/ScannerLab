
/* this program computes sums based on the text file input */

#include <stdlib.h> 
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include "scan.h"
#include "parse.h"

int errorcount = 0; // intialize error count which stores number of errors

FILE *fptr;

/**
 * @brief Function to print parse errors to console
 * @param *message Inputted message once parser detects invalid input
 */
void parseerror(char *message)
{
   fprintf(fptr, "Error: %s\n",message);
   exit(0);
}

struct token currenttoken; // initializes currenttoken token object

/** 
 * @brief Prints if current token matches inputted tokenid
 * @param tokenid Int to be checked if matching with current token
 */
void match(int tokenid)
{
	if (currenttoken.id == tokenid)
	{
		currenttoken = gettoken();
	}
	else
	{
		errorcount++;
		fprintf(fptr, "Parse Error: %s expected. (line #%d)\n", tokennames[tokenid], getlinenumber());
		exit(0);
	}
}

void Prg()
{
	Blk();
	match(TokenEndOfFile);
}

void Blk()
{
	if (currenttoken.id == TokenIdentifier || currenttoken.id == TokenPrint || currenttoken.id == TokenIf)
	{
		Stm();
		Blk();
	}
}

void Stm()
{
	if (currenttoken.id == TokenIdentifier)
	{
		match(TokenIdentifier);
		match(TokenAssign);
		Exp();
		match(TokenSemicolon);
		fprintf(fptr, "Assignment Statement Recognized\n");
	}
	else if (currenttoken.id == TokenPrint)
	{
		match(TokenPrint);
		match(TokenLeftParen);
		Arg();
		Argfollow();
		match(TokenRightParen);
		match(TokenSemicolon);
		fprintf(fptr, "Print Statement Recognized\n");
	}
	else if (currenttoken.id == TokenIf)
	{
		fprintf(fptr, "If Statement Begins\n");
		match(TokenIf);
		Cnd();
		match(TokenColon);
		Blk();
		Iffollow();
		fprintf(fptr, "If Statement Ends\n");
	}
	else{
		fprintf(fptr, "Invalid Statement\n");
		errorcount++;
		currenttoken = gettoken();
	}
}

void Argfollow()
{
	if (currenttoken.id == TokenComma)
	{
		match(TokenComma);
		Arg();
		Argfollow();
	}
}

void Arg()
{
	if (currenttoken.id == TokenQuote)
		match(TokenQuote);
	else
		Exp();
}

void Iffollow()
{
	if (currenttoken.id == TokenEndif)
	{
		match(TokenEndif);
		match(TokenSemicolon);
	}
	else if (currenttoken.id == TokenElse)
	{
		match(TokenElse);
		Blk();
		match(TokenEndif);
		match(TokenSemicolon);
	}
	else
	{
		fprintf( fptr, "Incomplete if Statement\n");
		errorcount++;
		currenttoken = gettoken();
	}
}

void Exp()
{
	Trm();
	Trmfollow();
}

void Trmfollow()
{
	if (currenttoken.id == TokenPlus)
	{
		match(TokenPlus);
		Trm();
		Trmfollow();
	}
	else if (currenttoken.id == TokenMinus)
	{
		match(TokenMinus);
		Trm();
		Trmfollow();
	}
}

void Trm()
{
	Fac();
	Facfollow();
}

void Facfollow()
{
	if (currenttoken.id == TokenMultiply)
	{
		match(TokenMultiply);
		Fac();
		Facfollow();
	}
	else if (currenttoken.id == TokenDivide)
	{
		match(TokenDivide);
		Fac();
		Facfollow();
	}
}

void Fac()
{
	Lit();
	Litfollow();
}

void Litfollow()
{
	if (currenttoken.id == TokenRaise)
	{
		match(TokenRaise);
		Lit();
		Litfollow();
	}
}

void Lit()
{
	if (currenttoken.id == TokenMinus)
	{
		match(TokenMinus);
		Val();
	}
	else
	{
		Val();
	}
}

void Val()
{
	if (currenttoken.id == TokenIdentifier)
		match(TokenIdentifier);
	else if (currenttoken.id == TokenNumber)
		match(TokenNumber);
	else if (currenttoken.id == TokenSqrt)
	{
		match(TokenSqrt);
		match(TokenLeftParen);
		Exp();
		match(TokenRightParen);
	}
	else if (currenttoken.id == TokenLeftParen)
	{
		match(TokenLeftParen);
		Exp();
		match(TokenRightParen);
	}
	else
	{
		fprintf(fptr, "Parse Error: Value expected. (line #%d)\n", getlinenumber());
		exit(0);
	}
}

void Cnd()
{
	Exp();
	Rel();
	Exp();
}

void Rel()
{
	if (currenttoken.id == TokenLT)
		match(TokenLT);
	else if (currenttoken.id == TokenEquals)
		match(TokenEquals);
	else if (currenttoken.id == TokenGT)
		match(TokenGT);
	else if (currenttoken.id == TokenGTE)
		match(TokenGTE);
	else if (currenttoken.id == TokenNE)
		match(TokenNE);
	else if (currenttoken.id == TokenLTE)
		match(TokenLTE);
	else
	{
		fprintf(fptr, "Missing relational operator\n");
		errorcount++;
		currenttoken = gettoken();
	}
}

// function that is responsible to remove a substring within a string
char *strremove(char *str, const char *sub) {
    size_t len = strlen(sub);
    if (len > 0) 
    {
        char *p = str;
        while ((p = strstr(p, sub)) != NULL) 
        {
            memmove(p, p + len, strlen(p + len) + 1);
        }
    }
    return str;
}

void output(char *name)
{
	printf("%s\n", name);
	char filename[1000];
	char origFilename[1000];
    char outputFilename[1000];
	errorcount = 0;

	strcpy(filename, name);
	strcpy(origFilename, filename);	

	if (strstr(filename, "input") != NULL) // if filename has input in its name
                                          // removes input from the file name
	{
		if (strstr(filename, "_input_") != NULL) strcpy(outputFilename, strremove(filename, "_input_"));
		else if (strstr(filename, "input_") != NULL) strcpy(outputFilename, strremove(filename, "input_"));
		else if (strstr(filename, "_input") != NULL) strcpy(outputFilename, strremove(filename, "_input"));
		else strcpy(outputFilename, strremove(filename, "input"));
	}
	else strcpy(outputFilename, filename); // if input is not found in file name, just copy file name directly

	strcpy(outputFilename, strcat(strremove(filename, ".txt"), "_output_parse.txt"));
	fptr = fopen(outputFilename, "w");

	openfile(origFilename);
	currenttoken = gettoken();
	Prg();

	if (errorcount == 0)
		fprintf(fptr, "%s is a valid SimpCalc program\n", filename);
	else
		fprintf(fptr, "%s is NOT a valid SimpCalc program (%d error(s))\n", filename, errorcount);

	resetLineNumber();
	fclose(fptr);
}

int main(int argc, char** argv)
{
	DIR *dir;
   	struct dirent *entry;

	if (argc >= 2)
		output(argv[1]);
	else
	{
		dir = opendir(".");
		if (dir == NULL) 
		{
			printf("Unable to open directory\n");
			return 1;
		}

		while ((entry = readdir(dir)) != NULL)
		{
			if (strstr(entry->d_name, ".txt") != NULL && strstr(entry->d_name, "output") == NULL)
			{
				output(entry->d_name);
			}
		}

		if (closedir(dir) == -1)
		{
			printf("Unable to close directory\n");
			return 1;
		}
	}
	
	return 0;
}

