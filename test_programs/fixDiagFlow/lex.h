// Lexical Analyzer
// rrvt 9/1/94


#ifndef lex_h
#define lex_h


#include "std.h"

                
// Constants
        
enum {Max_Token_Length = 1024,
      No_Tokens        =    5,
      No_RingBuffer    = No_Tokens + 1
      };


//  Token codes

typedef enum {
    No_Token, Name, ExtName, WhiteSpace, String, HexInteger, Integer,
    LBrace, RBrace, LParen, RParen, Equal, Comma, Semicolon, Operator, Comment, EolComment,  
    End_of_Line, End_of_File, Illegal_Token
} Token_Code;


// Token Structure

typedef struct {
Token_Code code;                        // code of current token
char       stg[Max_Token_Length+1];

long       integer;                     // integer value when type = Integer or HexInteger

char*      sourceLine;                  // pointer to source line holding token
int        offset;                      // offset of token in line
int        line_number;                 // line number of source line
} Tokens;



struct Context;


class Lex {

Context* context;
int      error_count;                           // number of syntax errors

public:

  Lex();
  
  Lex(char* name);                              // Define and open lexical anayser file

  void       open_lex(char *name);              // open lexical analyser file

  Token_Code first_token(Tokens** pToken);      // get next token, values set in globals

  Token_Code next_token(Tokens** pToken);       // get next token, values set in globals

  void       accept_tokens(int n = 1);          // Accept n tokens (default to 1)
                                                // Some care must be taken after accept 
                                                // tokens is called when calling next_token.

  void       close_lex();                       // close lexical analyser

  void       error(Tokens* token, char* stg);   // Error processing

private:

  void       reset();
  };

#endif
