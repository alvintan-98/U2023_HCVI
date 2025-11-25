// test_tkn.cxx -- test program for TKN class


/* Revision History
 *
 *  29-Mar-95   alb     Added tests for non-matching quotes and getstr method
 *  25-Oct-94   alb     Added test for remove_quotes method
 *  24-Oct-94   alb     Created
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/tkn.hxx"  


static TEXT *tkn_text (COUNT typ)
    {
    switch (typ)
        {
        case TKN_EOL:       return ("end of line");
        case TKN_ID:        return ("identifier");
        case TKN_INT:       return ("integer number");
        case TKN_REAL:      return ("real number");
        case TKN_QSTRING:   return ("quoted string");

        default:            return ("delimiter");
        }
    } 

static VOID test_line (TKN &tkn, TEXT *line, BOOL use_getstr)
    {
    COUNT type;

    tkn.set_line (line);

    do
        { 
        if (use_getstr)
            type = tkn.getstr();
        else
            type = tkn.get(); 

        if (type != TKN_EOL) 
            {
            printf ("%s %s\n", tkn.str(), tkn_text (type)); 
            if (tkn.t_qstr())
                {
                tkn.remove_quotes ();
                printf ("Without quotes: %s\n", tkn.str());
                }
            } 
        else
            printf ("end of line\n");

        } 
    while (type != TKN_EOL);
    
    printf ("\n");

    }

int main (int , char **)

    {
    TKN tkn (";=");
    TKN tkng (";"); 
    

    test_line (tkn, "var = 4.9;var=1.0e-6\"var=17;' = 10\"", NO); 
    test_line (tkng, "var = 4.9;var=1.0e-6\"var=17;' = 10\"", YES); 

    tkn.set_comment ("--"); 
    tkng.set_comment ("--");
    test_line (tkn, "--var = 4.9;var=1.0e-6\"var=17;' = 10\"", NO);     
    test_line (tkng, "--var = 4.9;var=1.0e-6\"var=17;' = 10\"", YES);         
    test_line (tkn, "var = 4.9;var=1.0e-6\"var=17;'-- = 10\"", NO);     
    test_line (tkng, "var = 4.9;var=1.0e-6\"var=17;'-- = 10\"", YES); 
    test_line (tkn, "var = 4.9;var=1.0e-6 var=17; -- = 10", NO);     
    test_line (tkng, "var = 4.9;var=1.0e-6 var=17;-- = 10", YES); 
    test_line (tkn,  "kd f1   \"echo 'resume to line';set_brkpt;resume;del_brkpt\" -c \"resume to line\"", NO); 
    test_line (tkng, "kd f1   \"echo 'resume to line';set_brkpt;resume;del_brkpt\" -c \"resume to line\"", YES); 
    test_line (tkng, "kd f1   \"echo 'resume to line';set_brkpt;resume;del_brkpt\" -c 'resume to line'", YES); 
            

   }
