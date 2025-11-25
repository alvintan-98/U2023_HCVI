/*  Revision History:
 *
 *  08-Oct-94   alb     added third parameter to processVariableDefinition
 *  16-Jun-94   alb     added support for variables
 *      93-Jul-29  judd         Making 'storedText' visible to use new
 *                              HELP style.
 *	91-Oct-21  judd		Changed 'setText' and 'displayText' to 'setHelp'
 *	                        'displayHelp'.  Added 'hasHelp'.
 *	91-Sep-20  judd		Created.
 */

#ifndef HELP_OBJ_HXX
#define HELP_OBJ_HXX

#include "include/ltx_std.hxx"
#include "object.hxx"
#include "include/interface.hxx"

class HELP_OBJ : public OBJECT
    {
    public:
               CTOR  HELP_OBJ ();
       virtual DTOR ~HELP_OBJ ();
               VOID  setHelp (TEXT * helpText, INTERFACE* interface=NULL);
               VOID  displayHelp ();
               TBOOL hasHelp ();

       virtual const char *class_name() { return "HELP_OBJ"; };
       virtual void    print () {};  

       TEXT *processVariableDefinition (INTERFACE *interface, TEXT *syntax,
                                        TEXT *variable = NULL);

       //private:
        TEXT * storedText; 
        ConfigVariable *configVariable;
    };

#endif /* HELP_OBJ_HXX */
