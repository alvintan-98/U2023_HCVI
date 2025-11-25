// ctkn.cxx -- simple re-entrant tokenizer
// The header file is tkn.hxx, not ctkn.hxx

/* Revision History
 *
 *  29-Mar-94   alb     Added getstr method, fixed remove_quotes,
 *                      added second remove_quotes signature
 *  25-Oct-94   alb     Added remove_quotes method
 *  24-Oct-94   alb     Created
 */


#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "include/tkn.hxx"

/*-h-   CONTRUCTOR TKN (delims)
 *      TEXT *delims            -- set of delimiters (default "")
 *
 *  Creates a TKN object.
 */

TKN::TKN (TEXT *delims)
    {
    strcpy (_delims, delims);
    strcpy (_white_space, " \t");
    strcpy (_quote_chars, "\"'");
    _comment[0] = '\0';
    _is_comment = NO;
    _is_delim = NO;
    _pos = _line;
    _last_pos = _line;
    _line[0] = '\0';
    _type = TKN_EOL;
    }


/*-h-   VOID set_line (line)
 *      TEXT *line  -- a line of text to be tokenized
 *
 *  Prepares a line of text for tokenizing.
 */

VOID TKN::set_line (const char *line)
    {
    _line[0] = '\0';
    _pos = _line;
    _last_pos = _line;
    _type = TKN_EOL;
    _is_comment = NO;

    if (line)
        strcpy (_line, line);
    }


/*-h-   VOID set_comment (comment)
 *      TEXT *comment
 *
 *  Sets the comment string which can consist of more than one character.
 *  Defaults to "" (no comment character) in the contructor.  There can
 *  be only one kind of comment string.  It is assumed that the comment
 *  string appears as the first non-whitespace string in the line.
 */

VOID TKN::set_comment (TEXT *comment)
    {
    if (!comment)
        return;
    strcpy (_comment, comment);
    }


/*-h-   COUNT get()
 *
 *  Gets the next token and returns its type.
 */

COUNT TKN::get()
    {
    FAST TEXT   *c = _pos;
    TEXT        *comm;
    TEXT       *delim = NULL;
    BOOL        done = NO;
    TEXT        *sc;
    TEXT        *v = _str;
    BOOL        white_space;
    BOOL        quote;
    _type       = TKN_EOL;
    _is_delim   = NO;


    while (*c && !done)
        {
        if ((_comment[0]) && (_type != TKN_QSTRING))
            {
            comm = _comment;
            for (sc = c; (*comm && (*comm == *sc)); comm++, sc++)
                ;
            if (!*comm)
                {
                _is_comment = YES;
                break;
                }
            }

        if (strchr (_delims, *c))
            delim = c;
        white_space = (strchr (_white_space, *c) != NULL);
        quote = (strchr (_quote_chars, *c) != NULL);

        switch (_type)
            {
            case TKN_ID:
                if (delim || white_space || quote)
                    done = YES;
                else
                    *v++ = *c++;
                break;

            case TKN_INT:
                if (*c == '.' && !delim)
                    {
                    _type = TKN_REAL;
                    *v++ = *c++;
                    }
                else if (delim || white_space || quote)
                    done = YES;
                else if (!isdigit (*c))
                    {
                    _type = TKN_ID;
                    *v++ = *c++;
                    }
                else
                    *v++ = *c++;
                break;

            case TKN_REAL:
                if (delim || white_space || quote)
                    done = YES;
                else
                    {
                    if (!isdigit (*c))
                        {
                        if ((*c == 'e') || (*c == 'E'))     /* exponent? */
                            {
                            *v++ = *c++;
                            if ((*c == '-') || (*c == '+'))
                                *v++ = *c++;
                            }
                        else
                            {
                            _type = TKN_ID;
                            *v++ = *c++;
                            }
                        }
                    else    /* Still numbers */
                        *v++ = *c++;
                    }
                break;

            case TKN_QSTRING:
                if (*c == _str[0])
                    {
                    if (*(c+1) == _str[0])
                        *v++ = *c++;
                    else
                        done = YES;
                    }
                *v++ = *c++;
                break;

            default:
                if (white_space)
                    c++;
                else
                    {
                    if (delim)
                        {
                        done = YES;
                        _type = *delim;
                        _is_delim = YES;
                        }
                    else if (isdigit (*c))
                        _type = TKN_INT;

		    //***********************************************
		    // Numbers beginning with a decimal point
		    //  should be recognized as floats. Furthermore
		    //  the same should apply for negative numbers.
		    else if ((*c == '.') && isdigit (*(c+1)))
		        _type = TKN_REAL;
		    else if ((*c == '-') &&
			     (*(c+1) == '.') && isdigit (*(c+2)))
		        {
			// Adds sign to value, adds zero, adds decimal
			// point.  Points c at first digit, and then
			// processes as regular real.
			*v++ = *c++;
			*v++ = '0';
			*v++ = *c++;
			_type  = TKN_REAL;
			}
		    //***********************************************

                    else if ((*c == '-') && isdigit (*(c+1)))
                        _type = TKN_INT;
                    else if (strchr (_quote_chars, *c))
                        _type = TKN_QSTRING;
                    else
                        _type = TKN_ID;

                    *v++ = *c++;
                    }
                break;
            }
        }

    *v              = '\0';
    _last_pos  = _pos;
    _pos       = c;

    if (_type == TKN_INT)
        _int_val = atoi (_str);
    else if (_type == TKN_REAL)
        _real_val = atof (_str);

    return (_type);
    }


/*-h-   TEXT *remove_quotes (name)
 *      TEXT *name           -- address of buffer for name without quotes
 *
 *  Copies into 'name', the token string without matching quotes.  Returns
 *  the address of name.
 */

TEXT *TKN::remove_quotes (TEXT *name)
    {
    TEXT *p, *q;

    p = strpbrk (_str, _quote_chars);
    if (!p || p != _str)
        {
        strcpy (name, _str);
        return name;
        }

    q = strchr (p+1, *p);
    if (!q || *(q+1) || *p != *q)
        {
        strcpy (name, _str);
        return name;
        }

    strncpy (name, p+1, q - p - 1);
    name[q - p - 1] = '\0';
    return name;
    }


