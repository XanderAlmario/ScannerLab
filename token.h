
/* structure definition for tokens and #defines for token id constants */
 
struct token
{
	int id;
	char lexeme[1000];
	int line;
};

extern const char *tokennames[]; /* contains token names for each token below */ 
/* constants representing valid token ids */
#define TokenNumber      1
<<<<<<< Updated upstream
#define TokenPlus        11
#define TokenMinus  	 12
#define TokenDivide		 13
=======
#define TokenColon		 2
#define TokenMultiply	 3
#define TokenLT 		 4
#define TokenGT			 5
#define TokenQuote		 6
#define TokenIdentifier	 7
#define TokenDivide		 8
#define TokenPlus        11
#define TokenMinus  	 12
#define TokenComment	 13
#define TokenLTE		 14
#define TokenRaise		 15
>>>>>>> Stashed changes
#define TokenEquals      16
#define TokenEndOfFile	 19
