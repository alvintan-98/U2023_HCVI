// tkn.hxx -- header for ctkn.cxx, a C++ implementation of the util tkn package
// The source file is ctkn.cxx, not tkn.cxx.

#ifndef TKN_HXX
#define TKN_HXX

#ifdef CLASSDOC
NAME
    TKN

BASE CLASS
    none

DESCRIPTION
    TKN is a simple tokenizer based on the util tkn package but which is
re-entrant.  Unlike the util package, more than one TKN tokenizer can be
used in a program.  TKN offers a small subset of the util tkn features.  It
does not offer the error handling mechanism based on the longjmp that is
implemented by the util package nor any of the command options handling features.
Another limitation: only single character delimiters are supported.  Quote characters
are assumed to be double and single-quote character (must match).

METHODS
    TKN (TEXT *delims =  "")
        -- creates a tokenizer object which will use the specified delimiters
           when getting tokens.

    VOID set_line (const char *line)
        -- prepares a line  for tokenizing

    VOID set_delims (TEXT *delims)
        -- sets the delimiter set - characters than delimit tokens

    VOID set_whitespace (TEXT *white_space)
        -- sets the characters considered to be white space
           defaults to " \t"

    VOID set_comment (TEXT *comment)
        -- sets the character or string of characters serving as a comment
           delimiter.  Comments begin with the string and proceed to the end
           of the line.

    COUNT get()
        -- gets next token and returns its type
           For delimiter, the character itself is returned.

    COUNT getstr()
        -- gets next token ignoring whitespace up to delimiter or end of line.
           returns TKN_ID, TOK_DELIM, or TKN_EOL only.

    COUNT type()
        -- returns the type of the most recently gotten token
           types are TKN_INT, TKN_REAL, TKN_ID (string), TKN_QSTRING (quoted
           string), TKN_EOL (end of line), ascii value of character if delimiter

    TEXT *str()
        -- returns the text of the most recently gotten token

    TEXT first()
        -- returns the 0th character of the text of the most recently
           gotten token

    LCOUNT int_val()
        -- returns the integer corresponding to an TKN_INT type token

    DOUBLE real_val()
        -- returns the double corresponding to a TKN_REAL type token

    VOID back()
        -- backs up to the previous token

    TEXT *remove_quotes (TEXT *name)
        -- copies token string without quotes to name, returns address of name
    VOID remove_quotes ()
        -- removes quotes from internal string, subsequent str() call will
           return token without quotes

    BOOL t_*()  inquire type of last gotten token
            t_eol()   -- end of line
            t_cont()  -- command continuator (assumed to be ';' at present
            t_int()   -- integer
            t_real()  -- float, double
            t_str()   -- string, identifier
            t_qstr()  -- quoted string
            t_comment() -- a commented line
            t_delim()   -- a single character delimiter


HISTORY
    29-Mar-94   alb     Added getstr() method, second remove_quotes method
    25-Oct-94   alb     Added remove_quotes
    24-Oct-94   alb     Created

#endif // CLASSDOC

#include "include/tkn.h"

class TKN
    {
    TEXT  _line[MAX_LINE_SIZE];
    TEXT  _delims[MAX_LINE_SIZE];
    TEXT  _str[MAX_LINE_SIZE];
    TEXT  _white_space[MAX_LINE_SIZE];
    TEXT  _comment[MAX_LINE_SIZE];
    TEXT  _quote_chars[3];
    BOOL  _is_comment;
    BOOL  _is_delim;


    COUNT _type;
    LCOUNT _int_val;
    DOUBLE _real_val;
    TEXT *_pos;
    TEXT *_last_pos;

    public:

    TKN (TEXT *delims = (TEXT *)"");
    ~TKN () {}

    VOID set_line (const char *line);
    VOID set_comment (TEXT *comment);
    TEXT *remove_quotes (TEXT *name);

    COUNT get();
    COUNT type()
        { return _type; }

    LCOUNT int_val()
        { return _int_val; }

    DOUBLE real_val()
        { return _real_val; }

    TEXT *str()
        { return _str; }

    VOID back()
        { _pos = _last_pos; }

    BOOL t_eol()
        { return _type == TKN_EOL; }

    BOOL t_int()
        { return _type == TKN_INT; }

    BOOL t_real()
        { return _type == TKN_REAL; }

    BOOL t_str()
        { return _type == TKN_STRING; }

    BOOL t_qstr()
        { return _type == TKN_QSTRING; }

    TEXT first()
        { return _str[0]; }

    BOOL t_cont()
        { return _str[0] == ';' ; }

    BOOL t_comment()
        { return _is_comment; }

    BOOL t_delim()
        { return _is_delim; }


    };

#endif // TKN_HXX






