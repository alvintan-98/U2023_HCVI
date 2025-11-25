/* Lexical Analyzer
// rrvt 9/1/94

    Copyright Software Design & Engineering, Inc.
    Permission to use is granted to LTX Corp 3/11/04 rrvt
    
    This is a finate state machine Lexical Analyzer.  It accepts a file name and produces
    a series of tokens that encapsulate aggregates on the input characters.
    
    The Lex class member function open accepts a file name from which to draw characters.  
    The function get returns both a pointer to the next token and as its value the TokenCode 
    that describes the token.  Get will return the same token until an acceptToken is 
    executed.
    
*/

#ifndef lex_hxx
#define lex_hxx


#include "KeywordTableBase.hxx"                   // For unique symbol table, co-locate
                                                  // the include file with lex.cxx file


// Token Structure

struct Token {
Token_Code    code;  			          // code of current token
char*         name;              

union {                                           
  signed int        integer;			          // integer value when type = IntegerToken
  double      real;				  // real value    when type = RealToken
  Symbol*     sym;                                // pointer to an arbitrary symbol table 
                                                  // entry
  }               value;			  // value of literal, depends on type

char*         source;			          // pointer to source line holding token
int           line_number;			  // line number of source line
int           offset;			          // offset of token in line

  Token()       {code = NilToken; name = wp = end = 0;}
 ~Token()       {}

  // display source line associated with current token.
  // Return offset of current token from left margin
  
  int  display_source_line() const;
  
  void error(const char* stg) const;	          // Error processing

  Symbol* symbol() const {return code == IdentifierToken ? value.sym : 0;}

private:

char* wp;                                                       // write pointer
char* end;                                                      // end of name pointer

  void reset()      {wp = name; value.real = 0;}

  void add(char ch) {if (wp >= end) doubleSize(); *wp++ = ch;}

  void doubleSize();

  friend class Lex;
  };



class Error {
unsigned count;

public:

  Error() {count = 0;}

  void msg(Token* tok, const char* stg) {tok->error(stg); count++;}
  };


class Lex {

bool         returnAllTokens;                   // return all tokens, including white space
                                                // eol, comments, etc.
 
int          lu;			        // File logical unit value
char*        pbuf;			        // Pointer to next character in buf
char*        ebuf;		                // Pointer to last character in buf + 1
int          no_bytes;		                // Number of bytes read from file
 
char*        bline;                             // Ptr to beginning of current source line
char*        pline;		                // Ptr to end of current source line string
int          pos;			        // Initial offset to convert tabs to spc
 
signed int         val;			        // Collect integer part of number
signed int         last_val;		                // Used to check for overflow
signed int         no_digits;		                // Number of digits seen
signed int         frac;			        // collect fraction part of number
signed int         divisor;		                // collect divisor (10^n, n = 0..9)
int          exponent;		                // collect exponent value
bool         neg_exponent;		        // negative exponent seen when true
double       ten_exp;		                // value of 10^exponent

KeywordTableBase& keywordTable;                 // Table to use to find reserved 
                                                // words

enum States {nilState,                begin_tok,               collect_whitespace, 
             collect_symbol,          got_slash,               collect_comment, 
             collect_bounded_comment, get_right_slash,         collect_integer, 
             got_dot,                 collect_fraction,        got_E, 
             collect_exponent,        collect_string,          got_backslash, 
             got_amper,               got_vrtbr,               got_dash, 
             got_colon,               got_bang,                got_equal, 
             got_l_angle_brkt,        got_r_angle_brkt,        end_of_file, 
             illegal_tok
             };

enum CharacterClass { other, 
                      white,  tab,    lower,  letre,    upper,  letrE,  
                      digit,  bang,   quote,  lbsgn,    dollar, percnt, 
                      amper,  lparen, rparen, astrck,   plus,   comma, 
                      minus,  dot,    slash,  colon,    semi,   lt, 
                      equal,  gt,     qustn,  atsign,   lbrkt,  bslsh, 
                      rbrkt,  lbrace, rbrace, uparrow,  sep,    apostr, 
                      eol,    cr,     vrtbr,  tilde,    eofch
  };

States		  state;		        // Current state
char 		  ch;		                // Current character
CharacterClass    ch_class;	                // character class of current character
char		  quote_ch;	                // Current quote character

bool              print_source_line;		// print source line when true
int               line_number;		        // current line number
int               offset;			// offset to token
Error&            error;                        // Error Processing

Token**           rToken;                       // Read pointer to token array 
Token**           pToken;                       // Peak ahead read pointer
Token**           wToken;                       // Write pointer to token array
Token**           eToken;                       // End of token array
Token*            token[20];                    // Tokens in lookahead

enum {SourceLength = 4096};

char* const       esource;                      // Pointer to the end of the line buffer
char              source[SourceLength];         // Buffer to hold incoming lines as they
                                                // are being processed.
char              buf[512];			// File input buffer for reading

static CharacterClass character_class_table[];

public:


  Lex(KeywordTableBase& KeywordTable, Error& err, bool ReturnAllTokens = false);

 ~Lex();

  bool open(const char *name);		                // open lexical analyser file

  void close();                                         // close lexical analyser

  // Set print flag, true will cause source line to be printed

  void print_flag(bool flag) {print_source_line = flag;}  // Set print flag, true will cause
  bool print_flag() const    {return print_source_line;}  // source line to be printed

  // Lex maintains the next two tokens in the input stream.
  // get returns the code and token for the next token in the input stream.  
  // peek gets the token after the current token.
  // When the caller is through with a token it must be "accepted" with a call to:
  //
  //  tok->accept();

  Token_Code get( Token*& tok);

  // Peek at next token and increment peek pointer.  Each call after a single get will 
  // yield one more node in the future from the current get node.

  Token_Code peek(Token*& tok) {tok = *++pToken; return tok->code;}

  // Accept token increments to the next token in the input.

  void       acceptToken();

private:

  Token** inc(Token** p) {return ++p < eToken ? p : token;}

  void next_tok(Token* tok);

  void start_token(Token* tok) {tok->reset(); tok->offset = offset;}
  void accept_char() {pbuf++;}
  void add_to_line(char c) {                   if (pline < esource) *pline++ = c; offset++;}
  void move_char(Token* tok, char c)      
                         {pbuf++; tok->add(c); if (pline < esource) *pline++ = c; offset++;}

  // diana, this use to be called "terminate" - I changed the name because when doing
  // a WS6 debug build, the compiler said that the next line after every place where
  // "terminate" was called was unreachable - huh? I can't explain it - but changing the
  // name fixed it.
  void terminateTok(Token* tok) 
            {*pline = 0; tok->add(0); tok->line_number = line_number; tok->source = bline;}

  // set line pointers, leave one byte for terminator

    void setLine() {
      if (esource - ++pline < 512) pline = source;
      bline = pline; line_number++; offset = 0;
    }
  };

#endif

