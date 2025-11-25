#ifndef EV_TEXTINPUT_HXX
#define EV_TEXTINPUT_HXX

/* -----------------------------------------------------------------------------

    Module:     TextInput.hxx
    Author:     Ed McLaughlin
    Date:       April 1992
    Purpose:    To provide a simple text input interface.
                See 4gl/class/pattern_sim/test_TextInput.as_ghost for usage.
----------------------------------------------------------------------------- */

#include <stdio.h>

    enum EV_Token_Case {
        Upper_Case,
        Lower_Case,
        As_Is
    };

    class EV_TextInput
    {
        public:

        EV_TextInput (FILE * file = stdin, int line_size = 256);
        ~EV_TextInput ();
        void SetPrompt (char *prompt);    /* Define prompt string  */
        void SetIgnore (char comment);    /* Define column 1 comment char  */
        int Read (int echo = 0);          /* Reads input into line buffer.
                                           * echo != 0 to print input  */
        char *NextToken (EV_Token_Case token_case = As_Is);    /* Returns next token  */
        int GetTokenSize ();              /* Returns size of current token (excluding
                                           * NUll terminator)  */
        int GetInt ();           /* Returns value of current decimal token.   */
        int GetHex ();           /* Returns value of current hex token.  */
        int GetTokenIndex (char *Table[], int n_entries);
        char *GetString (char term = 0);    /* returns string ending in
                                             * term of first char of
                                             * field.  */
        char NextChar ();      /* returns next character  */
        char SkipWhite ();     /* Skip all white. Return first non-white.      */
        char *GetLine ();      /* Returns pointer to last line read into
                                * buffer.  */
        char *GetTail ();      /* Returns 0 or pointer from next token to
                                * end of line.   */

        int SetTest (char *input);    /* Used inplace of Read() to force
                                       * input line.  */

         private:

         FILE * file;    /* stdin or users file   */
        char *prompt;    /* Default/Users prompt string  */
        char comment;    /* lines starting with this char are ignored  */
        char *line;      /* buffer for input line last read  */
        int line_size;   /* max number of characters in line buffer  */
        int lix;         /* line index (0 to line_size-1) to token   */
        char *token_at;  /* pointer to current token  */
        int token_size;  /* size of current token  */
        int save_lix;    /* location in buffer of a null (ends string) */
        char save_char;  /* original contents of line[save_lix]  */
        int match_ix;    /* last GetTokenIndex() return value.  */
    };

#endif
