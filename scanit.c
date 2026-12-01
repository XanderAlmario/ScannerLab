
/* this program repeatedly calls gettoken() and prints id and lexeme */

#include <stdio.h>
#include <string.h>
<<<<<<< Updated upstream
=======
#include <stdbool.h>
#include <dirent.h>
>>>>>>> Stashed changes
#include "scan.h"

char keywords [8][6] = { "PRINT", "IF", "ELSE", "ENDIF", "SQRT", "AND", "OR", "NOT"}; // array of case-sensitive keywords
char printedKeywords [8][6] = { "Print", "If", "Else", "Endif", "Sqrt", "And", "Or", "Not"}; // array of what is to be printed for each keyword

// function that is responsible to remove a substring within a string
/**
 * @brief function that is responsible to remove a substring within a string
 * @param str String input
 * @param sub Substring input
 * @return str with sub removed from it
 */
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

/**
 * @brief Creates corresponding output file names from an inputted file name string
 * @param name inputted file name string to be copied and made an output file name 
 */
void output(char *name)
{
<<<<<<< Updated upstream
   char filename[20];
   strcpy(filename,"test1.txt");	
   if (argc >= 2)
      strcpy(filename,argv[1]);
   openfile(filename);
   struct token t = gettoken();
   while ( t.id != TokenEndOfFile )
   {
      printf("%s %s\n", tokennames[t.id], t.lexeme);
      t = gettoken();
=======
   char filename[100];
   char origFilename[100];
   char outputFilename[100];
      
   strcpy(filename,name);
   strcpy(origFilename, filename);	

   if (strstr(filename, "input") != NULL) // if filename has "input" in its name
                                          // removes "input" from the file name
   {
      if (strstr(filename, "_input_") != NULL) strcpy(outputFilename, strremove(filename, "_input_"));
      else if (strstr(filename, "input_") != NULL) strcpy(outputFilename, strremove(filename, "input_"));
      else if (strstr(filename, "_input") != NULL) strcpy(outputFilename, strremove(filename, "_input"));
      else strcpy(outputFilename, strremove(filename, "input"));
   }
   else strcpy(outputFilename, filename); // if "input" is not found in file name, just copy file name directly

   strcpy(outputFilename, strcat(strremove(filename, ".txt"), "_output_scan.txt")); // returns output file with "output" in the filename 
   FILE *fptr;
   fptr = fopen(outputFilename, "w");

   openfile(origFilename); // open the initial input text file
   struct token t = gettoken(fptr, outputFilename); // get initial token using ptr
   while ( t.id != TokenEndOfFile ) // runs until hits End Of File token
   {
      if (t.id == 7) // token is identifier
      {
         bool notKeyword = true;
         for (int i = 0; i < 8; i++)
         {
            if (strcmp(t.lexeme, keywords[i]) == 0) 
            {
               fprintf(fptr, "%s %s\n", printedKeywords[i], t.lexeme); // if it matches a keyword identifier
               notKeyword = false; // updates to it being a keyword
               break;
            }
         }
         if (notKeyword) fprintf(fptr, "%s %s\n", tokennames[t.id], t.lexeme); // prints non keyword identifier as "IDENTIFIER"
      }
      else if (t.id != 13) fprintf(fptr, "%s %s\n", tokennames[t.id], t.lexeme); // if token id is not comment keyword, print keyword
      t = gettoken(fptr);
   }
   resetLineNumber(); // resets line number in scan to 0

   fclose(fptr);
}

int main(int argc, char** argv)
{
   DIR *dir;
   struct dirent *entry;

   if (argc >= 2)
   {
      output(argv[1]);
   }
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
         if (entry->d_type == DT_REG && strstr(entry->d_name, ".txt") != NULL && strstr(entry->d_name, "output") == NULL)
         {
            output(entry->d_name);
         }
      }

      if (closedir(dir) == -1)
      {
         printf("Unable to close directory\n");
         return 1;
      }
>>>>>>> Stashed changes
   }
   return 0;
}

