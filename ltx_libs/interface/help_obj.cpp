/*
  *    help_obj.cxx
 */    


/*  Revision History:
 *
 *  96-12-17    sgorin  SPR 9093: Don't exit() when there is no global helpMgr.
 *  96-04-02   inna     SPR-8599: fixed compiler's warning message.
 *  18-Nov-94   shm     Added calls to error_print method of class INTERFACE
 *                      which uses ErrorManager class to show errors. Removed
 *                      fprintf statements. 
 *  08-Oct-94   alb     Added variable argument to processVariable Definition
 *  24-Jun-94   alb     Added double_percents
 *  16-Jun-94   alb     Added support for variables.
 *	91-Sep-30	judd	Created.
 */

#include <stdio.h>

#include <Xm/Xm.h>
#include <ctype.h>
#include "help_obj.hxx"
#include "include/help.hxx"
#include "include/debug.hxx"

/*-h-
 */
CTOR HELP_OBJ::HELP_OBJ ()
    {
    TRACE trace = "CTOR HELP_OBJ::HELP_OBJ ()";
    storedText = NULL; 
    configVariable = NULL;
    }

/*-h-
 */
DTOR HELP_OBJ::~HELP_OBJ ()
    {
    TRACE trace = "DTOR HELP_OBJ::~HELP_OBJ ()";
                          
    if (storedText)
        XtFree (storedText);
    }

static TEXT *helpObjgetEnv (TEXT *string, TEXT, XtPointer data)
{
  const char* mystring = string;
  char* temp;
  temp = getenv(mystring);

  if(temp && data)
    return(temp);
  else return(NULL);
}

/*-h-
 */
VOID HELP_OBJ::setHelp (TEXT * helpText, INTERFACE* interface)
    {
    TRACE trace = "VOID HELP_OBJ::setHelp (TEXT * helpText)";
    TEXT exphelpText[SYNTAX_LEN];
    const char *symbol = "$";
    STS sts;
    
    // Supports ENVIRONMENT variables ($var$) in help targets
    if(interface)
      {
        interface->processVariableReference (&helpText[0], 
                                             &exphelpText[0],
                                             symbol,
                                             (VariableLookupFunction)helpObjgetEnv, 
                                             interface);
      }
    else
      {
        str_expand_from_env (helpText, exphelpText, sts);
      }

    storedText = (TEXT *)XtNewString(exphelpText);
  }

/*-h-
 */
VOID HELP_OBJ::displayHelp ()
    {
    TRACE trace = "VOID HELP_OBJ::displayHelp ()";

    ltx_debug ("help", "This (%x) object.\n", this);

    TEXT * text = (TEXT *)(!storedText || (strcmp (storedText, "") == 0) ? "None" : storedText);

    ltx_debug ("help", "Help: \n%s\n\n", text);	

    if (!helpMgr)
        { 
        fprintf (stderr, "interface/help_obj.cxx: HELP_OBJ::displayHelp\n");
        fprintf (stderr, "INTERNAL HELP ERROR: global helpMgr not set\n"); 
        }
    else
        helpMgr->display (text);
    }

/*-h-
 */
TBOOL HELP_OBJ::hasHelp ()
    {
    TRACE trace = "TBOOL HELP_OBJ::hasHelp ()";

    return storedText && strcmp (storedText, "");
    } 


/*-h- TEXT *double_percents (buffer)
 *    TEXT *buffer   -- input string
 *
 *  Doubles the percent signs in the input and leaves the converted string
 *  in static storage.  Returns the address of the converted string.
 */

static TEXT *double_percents (TEXT *buffer)
    {
    static TEXT output[256];
    TEXT *in = buffer;
    TEXT *out = output;
                      
    for (; *in; in++)
        { 
        *out++ = *in;
        if (*in != '%') 
            continue;

        if (*(in + 1) != 's')
            *out++ = '%';
        }
    *out = '\0';
    return output;
    }


/*-h-   TEXT *processVariableDefinition (interface, syntax, variable)
 *      INTERFACE *interface  -- the current interface object
 *      TEXT *syntax          -- original syntax string 
 *      TEXT *variable        -- name of variable copied back here if not NULL
 *
 *  Removes variable definition from syntax string, stores the variable
 *  and returns the address of the altered syntax string from static
 *  storage.  Looking for %s:var with no whitespace on either side of colon.  
 *  If there is no variable definition, the original string is returned. 
 *  Any % characters not followed by 's' are doubled so later sprintf will
 *  work properly.  ENVIRONMENT VARIABLES %VAR% CANNOT BEGIN WITH 's'. 
 *  If there is no variable definition, 'variable' contains ""
 */

TEXT *HELP_OBJ::processVariableDefinition (INTERFACE *interface, TEXT *syntax,
                                           TEXT *variable)
    {
    static TEXT buffer[256]; 
    TEXT var[256];
    TEXT *begin;
    TEXT *end;
    INT len; 
    ConfigVariable *temp = NULL; 
    BOOL found; 

    if (variable)
        strcpy (variable, "");

    if (!syntax)
        return NULL;

    begin = strstr (syntax, "%s:");
    if (!begin)
        return double_percents (syntax);

    begin += 2; // pointing at colon 

    // no embedded whitespace allowed.  To use colons in syntax string
    // put blank before or after colon.

    if (isspace (*(begin + 1)))
        return double_percents (syntax);

    for (end = begin+1; *end && (isalnum (*end) || *end == '_') ; end++); 
    // end points after variable name

    len = (INT)(end - begin -1);
    strncpy (var, begin + 1, len);
    var[len] = '\0';  
    if (variable)
        strcpy (variable, var);
              
    temp = interface->installVariable (var, &found); 
    if (!configVariable && found)
        {
         interface->error_print(ERR_ERROR,"variable '%s' defined more than once. Ignored.\n",var);
         strcat (var, "_MULTIPLY_DEFINED_");
         configVariable = new ConfigVariable (var);
         if (variable)
            strcpy (variable, "");
        }

    else if (!found)
        configVariable = temp; 

    len = (INT)(begin - syntax);
    strncpy (buffer, syntax, len);
    buffer[len] = '\0';

    strcat (buffer, end);
    return double_percents (buffer);
    }
    
