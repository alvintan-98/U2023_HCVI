#ifdef CLASS_DOC

NAME
    TOKEN_FILE   -   minimal C++ interface some 'tkn' functionality.

SYNOPSIS

DESCRIPTION

METHODS

EXAMPLES

KEYWORDS

REVISION HISTORY

    21-Jun-94   alb     Added support for line number reporting, declared
                        error functions
    93-Apr-04   judd	Created.

#endif // CLASS_DOC

#ifndef TOKEN_FILE_HXX
#define TOKEN_FILE_HXX

#include <stdio.h>

#include "include/sts.hxx"

class TOKEN_FILE {

/*  WARNING:
    You cannot have two of these going since it's based on 'tkn' which
    is neither object-oriented nor re-entrant.  The problem is that 'tkn'
    keeps a single "current line".
*/

public:

    TOKEN_FILE (TEXT * file_name, const char *comment, STS & status);
    ~TOKEN_FILE ();

    int get_token (TEXT * token, BOOL span_lines);

    TEXT * current_line () { return NULL; /* for debugging purposes */ };

    void flush_tokens ();

private:

    FILE * file;
    TEXT * file_name;
    TEXT   line[1024];
    INT    line_number;

};

#endif /* TOKEN_FILE_HXX */
