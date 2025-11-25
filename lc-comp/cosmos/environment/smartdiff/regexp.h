//-----------------------------------------------------------------------------
/*
                (C) Copyright Schlumberger Technologies Corp.
                unpublished work, created 2002. This computer
                program includes Confidential, Proprietary
                Information and is a Trade Secret of Schlumberger
                Technology Corp. All use, disclosure, and/or
                reproduction is prohibited unless authorized in
                writing. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

/*****************************************************************************
 *
 * File: regexp.h
 *
 * Description:
 *
 * Provides regular expressions and their default actions for SapDiff
 *
 *****************************************************************************
 the declarations below are needed both by the flex generated code and the main program.
 *****************************************************************************/

// typedef and constants listing the tokens we are looking for, the possible actions we
// can do on these tokens.  Each token and each action is identified by a unique character.
// This allows to easily change the actions by command-line arguments.

typedef struct {
	char id;
	char action;
} RegToken;

// EXTENSION: add your token, token ids and action ids in the tables below.
typedef enum {
	END_OF_FILE, // this one MUST BE 0, this is what yylex() returns at end of file
	SPACE,
	COMMENT,
	FLOATVALUE,
	JAVA_EXCEPTION,
	PURECOMMENT,  // insert new tokens here
	BEGIN_COMPARE, // keep these at the end.
	END_COMPARE,
	ANY_OTHER,
    FORCE_SIGNED = -1 // this enum is compared against -1, force the enum to be signed
} RegTokenList;

static const char
	SPACE_ID = 'w',
	COMMENT_ID = 'c',
	FLOATVALUE_ID = 'f',
	JAVA_EXCEPTION_ID = 'j',
	PURECOMMENT_ID = 'p';

static const char 
	ACTION_FAILED = -1,
	ACTION_OK = 1;  
	
static const char 
	SKIP = '\0', // this is convenient for options because it is the most common action
	COMPARE = 'c',
	FLOATCOMPARE = 'f',
	ENABLECOMPARE = 'e',
	DISABLECOMPARE = 'd';
	
// reference to the tables of tokens, actions and table sizes
extern RegToken regTokens[];
extern char regActions[];
extern int regTokensNum, regActionsNum;

// input buffers and buffer sizes.  Must be set before starting the lexical analysis.
extern const char *yref_inbuf, *ycmp_inbuf;
extern int yref_size, ycmp_size;
#ifdef VERBOSE
// needed only for debug
extern int yreflex(), ycmplex();
extern int yrefleng, ycmpleng;
#endif
extern char *yreftext, *ycmptext;
extern RegTokenList yreftoken; // the type of the reference token
extern int ycmpSkipAll; // flag to skip everything
extern int yrefProcessToken(), ycmpProcessToken();
extern int ycmpConfigureAction(char *option);

#ifdef FOR_MAIN_PROGRAM
/*****************************************************************************
  definitions for the main program - We can have only one instance of them.
  Putting them in this file is just a convenience to keep the related information
  in only one file.
 *****************************************************************************/

// EXTENSION: add your tokens and actions in the two tables below.
RegToken regTokens[] = {
	{ '\0', '\0' }, // just padding, the zero index is the end of file
	{ SPACE_ID, COMPARE },
	{ COMMENT_ID, COMPARE },
	{ FLOATVALUE_ID, COMPARE },
	{ JAVA_EXCEPTION_ID, COMPARE },
	{ PURECOMMENT_ID, COMPARE },
	{ '\0', COMPARE }, // BEGIN_COMPARE, do not change
	{ '\0', COMPARE }, // END_COMPARE. do not change
	{ '\0', COMPARE } // any_other, do not change
};

char regActions[] = { SKIP, COMPARE, FLOATCOMPARE, ENABLECOMPARE, DISABLECOMPARE };

// number of elements in regTokens and regActions
int regTokensNum = sizeof(regTokens) / sizeof(RegToken);
int regActionsNum = sizeof(regActions) / sizeof(char);

#endif
