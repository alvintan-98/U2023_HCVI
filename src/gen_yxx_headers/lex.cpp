/* Lexical Analyser using a Finite State Machine
// rrvt 7/16/94

    Copyright Software Design & Engineering, Inc.
    Permission to use is granted to LTX Corp 3/11/04 rrvt

    This is a finate state machine Lexical Analyzer.  It accepts a file name and produces
    a series of tokens that encapsulate aggregates on the input characters.
*/

#include "lex.hxx"
#include <primitives.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>


enum {LineLength = 92};


// character class table

Lex::CharacterClass Lex::character_class_table[] = {
  other, other, other, other, other, other, other, other,  // 00 - 07
  other, tab,   eol,   other, white, cr,    other, other,  // 08 - 15
  other, other, other, other, other, other, other, other,  // 16 - 23
  other, other, eofch, other, other, other, other, other,  // 24 - 31
  white, bang,  quote, lbsgn, dollar,percnt,amper, quote,  // 32 - 39
  lparen,rparen,astrck,plus,  comma, minus, dot,   slash,  // 40 - 47
  digit, digit, digit, digit, digit, digit, digit, digit,  // 48 - 55
  digit, digit, colon, semi,  lt,    equal, gt,    qustn,  // 56 - 63
  atsign,upper, upper, upper, upper, letrE, upper, upper,  // 64 - 71
  upper, upper, upper, upper, upper, upper, upper, upper,  // 72 - 79
  upper, upper, upper, upper, upper, upper, upper, upper,  // 80 - 87
  upper, upper, upper, lbrkt, bslsh, rbrkt, uparrow,sep,   // 88 - 95
  apostr,lower, lower, lower, lower, letre, lower, lower,  // 96 -103
  lower, lower, lower, lower, lower, lower, lower, lower,  //104 -111
  lower, lower, lower, lower, lower, lower, lower, lower,  //112 -119
  lower, lower, lower, lbrace,vrtbr, rbrace,tilde, other,  //120 -127
  other, other, other, other, other, other, other, other,  //128
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  //        Safety
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  // 
  other, other, other, other, other, other, other, other,  //    -255
  };


Lex::Lex(KeywordTableBase& keyTbl, Error& err, bool ReturnAllTokens) : keywordTable(keyTbl),
         error(err), eToken(&token[EV_DIM(token)]), esource(source + SourceLength -1) {
    size_t i;

    returnAllTokens = ReturnAllTokens;

    lu = 0; pbuf = 0; ebuf = buf; no_bytes = 0; bline = pline = 0;
    
    print_source_line = false; rToken = wToken = token;
    
    for (i = 0; i < EV_DIM(token); i++) token[i] = new Token;
    }


Lex::~Lex() {
  size_t i;

  close(); 
  
  for (i = 0; i < EV_DIM(token); i++) delete token[i];
  }


// open lexical analyser file

bool Lex::open(const char *name) {

  if ((lu = ::open(name, O_RDONLY)) < 0) {printf("Unable to open: %s", name); return false;}

  state = begin_tok; pbuf = ebuf = buf; rToken = wToken = token;
  
  line_number = 0; pline = source; setLine(); return true;
  }


// close lexical analyser

void Lex::close() {::close(lu); rToken = wToken = token; (*rToken)->code = NilToken;}


// get next token when token is empty, values set in globals

Token_Code Lex::get(Token*& tok) {
Token*  p = *rToken;
Token** next;

  if (p->code == NilToken)
    for (next = inc(wToken); next != rToken; wToken = next, next = inc(wToken)) 
                                                                          next_tok(*wToken);
  pToken = rToken; tok = p; return p->code;
  }


void Lex::acceptToken() {
Token** next;

  (*rToken)->code = NilToken; rToken = inc(rToken);

  for (next = inc(wToken); next != rToken; wToken = next, next = inc(wToken)) 
                                                                          next_tok(*wToken);
  }


void Lex::next_tok(Token* tok) {

  tok->reset();

  FOREVER {
    if (pbuf >= ebuf) {
      no_bytes = read(lu, buf, sizeof(buf));

      if (no_bytes < 0) {printf("Read Error\n"); exit(1);}

      if (no_bytes == 0) {

	pbuf = buf;       if (offset > 0) *pbuf++ = '\n';

	*pbuf++ = 26; no_bytes = (int) (pbuf - buf);
	}

      ebuf = (pbuf = buf) + no_bytes;  
      }

    ch = *pbuf; ch_class = character_class_table[(unsigned char)ch];


    switch (state) {

      // Begin Token State, Look for the first character of each token type
      // Convert tabs to spaces (the display always moves to specific columns)

      case begin_tok:

	switch (ch_class) {

	  case white:	if (returnAllTokens) {state = collect_whitespace; start_token(tok);}
                        break;

          case tab:	pos = offset; offset = (offset + 8) / 8; offset = offset * 8;
			while (pos++ < offset) if (pline < esource) *pline++ = ' '; 
			accept_char(); continue;

	  case cr:	accept_char(); continue;

	  case letre:
	  case letrE:
	  case lower:
	  case upper:	state = collect_symbol; start_token(tok); break;

	  case digit:	state = collect_integer; val = '0' - ch; no_digits = 1;
			start_token(tok); break;

	  case quote:	state = collect_string; quote_ch = ch; val = 0;
			start_token(tok); accept_char(); add_to_line(ch); continue;

          case dot:	state = got_dot; val = 0; no_digits = 0; start_token(tok); break;

	  case astrck:	tok->code = AsterickToken;   goto fin_op;
          case lbsgn :  tok->code = LbSignToken;     goto fin_op;
          case dollar:  tok->code = DollarToken;     goto fin_op;
          case percnt:  tok->code = PercentToken;    goto fin_op;
	  case lparen:	tok->code = LParenToken;     goto fin_op;
	  case rparen:	tok->code = RParenToken;     goto fin_op;
	  case plus:	tok->code = PlusToken;       goto fin_op;
          case qustn:   tok->code = QuestionToken;   goto fin_op;
          case atsign:  tok->code = AtSignToken;     goto fin_op;
	  case lbrkt:	tok->code = LBracketToken;   goto fin_op;
	  case rbrkt:	tok->code = RBracketToken;   goto fin_op;
	  case lbrace:	tok->code = LBraceToken;     goto fin_op;
	  case rbrace:	tok->code = RBraceToken;     goto fin_op;
	  case semi:	tok->code = SemicolonToken;  goto fin_op;
	  case comma:	tok->code = CommaToken;      goto fin_op;
          case apostr:  tok->code = ApostropheToken; goto fin_op;
          case tilde:   tok->code = TildeToken;
fin_op:			start_token(tok); move_char(tok, ch); terminateTok(tok); return;

	  case slash:	state = got_slash;	  start_token(tok); break;
	  case amper:	state = got_amper;        start_token(tok); break;
          case vrtbr:	state = got_vrtbr;        start_token(tok); break;
	  case minus:	state = got_dash;         start_token(tok); break;
	  case colon:	state = got_colon;	  start_token(tok); break;
          case equal:	state = got_equal;        start_token(tok); break;
	  case lt:	state = got_l_angle_brkt; start_token(tok); break;
	  case gt:	state = got_r_angle_brkt; start_token(tok); break;
          case bang:    state = got_bang;         start_token(tok); break;

eof:	  case eofch:	tok->code = EndOfFileToken; tok->offset = offset; 
			state = end_of_file; terminateTok(tok); return;

print_line:
	  case eol:     if (print_source_line) {terminateTok(tok); tok->display_source_line();}

                        if (returnAllTokens) {
                          tok->code = EndOfLineToken; 
                          
                          start_token(tok); move_char(tok, ch); terminateTok(tok); 
                          
                          *--pline = 0; setLine(); return;    // Remove eol from source line
                          }

fin_eol:		accept_char(); setLine(); tok->reset(); continue;

	  default:	start_token(tok); state = illegal_tok;
	  }
	move_char(tok, ch); continue;


      case collect_whitespace:              // Collect white space and return (only valid
                                            // when returnAllTokens is true)
        switch (ch_class) {

          case white:   break;

          default   :   tok->code = WhiteSpaceToken; goto fin_tok;
          }
        move_char(tok, ch); continue;


      // Collect symbol composed of a letter followed by letters, digits or underscore
      
      case collect_symbol:

	switch (ch_class) {
	  case digit:
	  case sep:
	  case letre:
	  case letrE:
	  case lower:
	  case upper:	break;

          case white:	if (returnAllTokens) goto fin_sym;        add_to_line(ch);

          case cr:	accept_char();
fin_sym:
          default:	terminateTok(tok);

                        if (!keywordTable.find(tok->name, tok->code, tok->value.sym)) 
                                                                tok->code = IdentifierToken; 
			state = begin_tok; return;
	  }
	move_char(tok, ch); continue;


      // Collect Integer (or possibly a real)

      case collect_integer:

	switch (ch_class) {

          case digit:	last_val = val; val = 10*val - (ch - '0'); no_digits++;

			if ((val >= last_val || no_digits > 11) && no_digits <= 12) {

			   move_char(tok, ch); terminateTok(tok); 
                           
                           error.msg(tok, "Integer overflow"); continue;
			   }
			break;

	  case dot:	state = got_dot; break;

	  case letrE:
	  case letre:	tok->value.real = (double) -val; 
          
                        state = got_E; tok->code = RealToken; break;

	  case white:	if (returnAllTokens) goto fin_int;    add_to_line(ch);
          case cr:	accept_char();
fin_int:
	  default:	tok->code = IntegerToken; tok->value.integer = val;
fin_tok:		state = begin_tok; terminateTok(tok); return;
	  }
	move_char(tok, ch); continue;


      // Continue processing a real

      case got_dot:
	switch (ch_class) {

	  case digit:	val = -val;
			frac = ch - '0'; divisor = 10; state = collect_fraction;

			if (no_digits > DBL_DIG) {
			  move_char(tok, ch); terminateTok(tok);
			  error.msg(tok, "Invalid Number"); continue;
			  }
			break;

	  case letrE:
	  case letre:	tok->value.real = (double) -val;
			state = got_E; tok->code = RealToken; break;

	  case white:	if (returnAllTokens) goto fin_real;     add_to_line(ch);
          case cr:	accept_char();
fin_real:
	  default:	if (no_digits > 0) 
                                   {tok->code = RealToken; tok->value.real = (double) -val;}
			else tok->code = PeriodToken; 
			goto fin_tok;
	  }      
	move_char(tok, ch); continue;


      // Get fractional part of a real

      case collect_fraction:

	switch (ch_class) {

          case digit:	frac = 10*frac + (ch - '0'); divisor *= 10; no_digits++;

			if (no_digits > DBL_DIG ) {
			  move_char(tok, ch); terminateTok(tok);
			  error.msg(tok, "Invalid Number"); continue;
			  }
			break;

	  case letrE:
          case letre:	tok->value.real = (double) val + (double) frac / (double) divisor;

			state = got_E; tok->code = RealToken; break;

	  case white:	if (returnAllTokens) goto fin_frac;       add_to_line(ch);
          case cr:	accept_char();
fin_frac:
	  default:	tok->code = RealToken; 
			tok->value.real = (double) val + (double) frac / (double) divisor;
			goto fin_tok;
	  }
	move_char(tok, ch); continue;


      case got_E:
	switch (ch_class) {

	  case minus:	neg_exponent = true;  exponent = 0; state = collect_exponent; break;

	  case plus:	neg_exponent = false; exponent = 0; state = collect_exponent; break;

	  case digit:	exponent = ch - '0'; neg_exponent = false; 
			state = collect_exponent; break;

	  case white:	if (returnAllTokens) goto fin_Edd;      add_to_line(ch);
	  case cr:	accept_char();
fin_Edd:	  
          default:	terminateTok(tok); error.msg(tok, "Invalid Exponent"); goto fin_tok;
	  }
	move_char(tok, ch); continue;


// Collect exponent value of real
	
      case collect_exponent:
	switch (ch_class) {

	  case digit:	exponent = 10*exponent + (ch - '0'); break;

	  case white:	if (returnAllTokens) goto fin_exp;      add_to_line(ch);
	  case cr:	accept_char();
fin_exp:	  
          default:	if ((!neg_exponent && exponent <=  DBL_MAX_10_EXP) || 
                            ( neg_exponent && exponent <= -DBL_MIN_10_EXP))
                                                                ten_exp = pow(10.0, exponent);
			else {
                          terminateTok(tok); error.msg(tok, "Invalid Exponent"); ten_exp = 1.0;
                          }

			if (neg_exponent) tok->value.real /= ten_exp;
			else		  tok->value.real *= ten_exp;
			goto fin_tok;
	  }      
	move_char(tok, ch); continue;


      // Collect string or character literal with hardly any discrimination between 
      // the two.  Remove quote characters from token.  Backslash is the escape character
      // and it is not placed in token unless there are two backslashes in consecutive 
      // order.
	
      case collect_string:

	switch(ch_class) {
	  case bslsh:	state = got_backslash; accept_char(); add_to_line(ch); continue;
	  case cr:
          case eol:	terminateTok(tok); error.msg(tok, "Expected closing quote");

			tok->code = quote_ch == '"' ? StringToken : SQuoteToken; 
                        goto fin_tok;

	  case quote:	if (ch == quote_ch) {
			  if (quote_ch == '"') tok->code = StringToken;
			  else                 tok->code = SQuoteToken;
			
			  accept_char(); add_to_line(ch); goto fin_tok;
			  }
	  default:	break;
	  }
	move_char(tok, ch); continue;


      // Look for almost anything following a backslash as a method or allowing a quote to 
      // be in the string

      case got_backslash:
	switch (ch_class) {
	  case cr:
	  case eol:	state = collect_string; continue;
	  default:	state = collect_string;
	  }
	move_char(tok, ch); continue;
      

      case got_colon:

	switch (ch_class) {

	  case equal:	tok->code = ColonEqualToken; move_char(tok, ch); goto fin_tok;

	  case white:	if (returnAllTokens) goto fin_colon;      add_to_line(ch);
          case cr:	accept_char();
fin_colon:
	  default:	tok->code = ColonToken; goto fin_tok;
	  }	

        
      case got_amper:

        switch (ch_class) {
          case amper:   tok->code = AndAndToken; move_char(tok,ch); goto fin_tok;
          default   :   tok->code = AndToken;                       goto fin_tok;
          }

        
      case got_vrtbr:
        switch (ch_class) {
          case vrtbr:   tok->code = OrOrToken; move_char(tok, ch); goto fin_tok;
          default   :   tok->code = OrToken;                       goto fin_tok;
          }


      case got_dash:

        switch (ch_class) {
          case gt   :   tok->code = RightArrowToken; move_char(tok, ch); goto fin_tok;
          default   :   tok->code = MinusToken;                          goto fin_tok;
          }


      case got_equal:

        switch (ch_class) {
          case equal:   tok->code = EqualEqualsToken; move_char(tok, ch); goto fin_tok;
          default   :   tok->code = EqualsToken;                          goto fin_tok;
          }


      case got_bang:

        switch (ch_class) {
          case equal:   tok->code = NotEqualsToken; move_char(tok, ch); goto fin_tok;
          default   :   tok->code = NotToken;                           goto fin_tok;
          }


      case got_l_angle_brkt:

	switch (ch_class) {

	  case equal:	tok->code = LessEqualsToken;  move_char(tok, ch); goto fin_tok;
          case gt   :	tok->code = LessGreaterToken; move_char(tok, ch); goto fin_tok;
          case lt   :   tok->code = LessLessToken;    move_char(tok, ch); goto fin_tok;
          case minus:   tok->code = LeftArrowToken;   move_char(tok, ch); goto fin_tok;

	  case white:	if (returnAllTokens) goto fin_lab;      add_to_line(ch);
          case cr:	accept_char();
fin_lab:  default:	tok->code = LessThanToken;                        goto fin_tok;
	  }	


      case got_r_angle_brkt:

	switch (ch_class) {

          case equal:	tok->code = GreaterEqualsToken;  move_char(tok, ch); goto fin_tok;
          case gt   :   tok->code = GreaterGreaterToken; move_char(tok, ch); goto fin_tok;
	  case white:	if (returnAllTokens) goto fin_rab;      add_to_line(ch);
          case cr:	accept_char();
fin_rab:  default:	tok->code = GreaterThanToken;                        goto fin_tok;
	  }	


      case got_slash:

	switch (ch_class) {

	  case slash:	state = collect_comment;         break;
          case astrck:	state = collect_bounded_comment; break;

	  case white:	if (returnAllTokens) goto fin_slash;    add_to_line(ch);
	  case cr:	accept_char();
fin_slash:	  
          default:	tok->code = SlashToken; goto fin_tok;
	  }
        move_char(tok, ch); continue;  


      case collect_comment:                               // Collect and either throw away 
                                                          // comment or return
	switch (ch_class) {

	  case cr:	accept_char(); continue;

	  case eol:     if (returnAllTokens) {tok->code = CommentToken; goto fin_tok;}

                        goto print_line;

	  case eofch:	goto eof;
 
	  default:	break;
	  }	
	move_char(tok, ch); continue;


      case collect_bounded_comment:

        switch (ch_class) {
          case astrck : state = get_right_slash; break;

	  case eol:     if (print_source_line) {terminateTok(tok); tok->display_source_line();}
			
                        goto fin_eol;

	  case eofch:	goto eof;
	
          default     : break;
          }
        move_char(tok, ch); continue;  


      case get_right_slash:

        switch (ch_class) {
	  case slash :  state = begin_tok; break;

          case eol:     if (print_source_line) {terminateTok(tok); tok->display_source_line();}

			goto fin_eol;

	  case eofch:	goto eof;

          default    : state = collect_bounded_comment; break;
          }
        move_char(tok, ch); continue;


      // End of file has been seen, do nothing except return end of file tokens

      case end_of_file: tok->code = EndOfFileToken; terminateTok(tok); return;


      // Illegal token, gather all illegal characters into one token and return as a
      // group

      case illegal_tok:
	switch (ch_class) {
	  case white: case tab:    case lower:  case letre:   case upper:  case letrE: 
          case digit: case bang:   case quote:  case lbsgn:   case dollar: case percnt:
          case amper: case lparen: case rparen: case astrck:  case plus:   case comma: 
	  case minus: case dot:    case slash:  case colon:   case semi:   case lt:    
          case equal: case gt:     case qustn:  case atsign:  case lbrkt:  case bslsh:
          case rbrkt: case lbrace: case rbrace: case uparrow: case sep:    case apostr:
          case eol:   case cr:     case vrtbr:  case tilde:   case eofch:     

			tok->code = IllegalToken; goto fin_tok;

	  default:	break;
	  }
	move_char(tok, ch); continue;


      // This should never happen, but ...

      default:          state = begin_tok; continue;
      };
    }
  }



void Token::doubleSize() {
int   oldLng = end - name;
int   newLng = oldLng ? oldLng * 2 : 1;
char* n      = new char[newLng];
char* p = name;
char* q = n;
  
  for (p = name, q = n; p < wp; ) *q++ = *p++;

  wp = n - name + wp; delete [] name; name = n; end = name + newLng;
  }



void Token::error(const char* stg) const {
int offst = display_source_line();
int lng   = strlen(stg);

  if (offst + lng + 5 > LineLength - 1) 
    {offst -= lng + 5; printf("%*s%s *** ^\n", offst, "", stg);}
  else                 printf("%*s^ *** %s\n", offst, "", stg);
  }


// display source line associated with current tok.  
// Return offset of current tok

int Token::display_source_line() const {
char* pstg    = source;
char* p	      = pstg;
int   retval  = offset + 5;
char  savech;

  while (*p && *p <= ' ') p++;
  
  if (*p == 0)           printf("\n");

  else if (offset  < LineLength - 6) printf("%3i: %s\n", line_number, pstg);
  else {
    savech = pstg[LineLength - 6]; pstg[LineLength - 6] = '\0'; 

    printf("%3i: %s\n", line_number, pstg);

    pstg[LineLength - 6] = savech;

    printf("     %s\n", &pstg[LineLength - 6]);

    if (offset >= LineLength - 6) retval = offset - LineLength - 11;
    }

  return retval;
  }
