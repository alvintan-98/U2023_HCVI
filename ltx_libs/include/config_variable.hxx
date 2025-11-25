// config_variable.hxx  -- support for user config variables
#ifdef CLASSDOC
Revision History:
96-02-05    dpt     Fixed SUN compiler warnings - SPR 7733.
16-Jun-94   alb     Created

#endif // CLASSDOC

#ifndef CONFIG_VARIABLE_HXX
#define CONFIG_VARIABLE_HXX


#include <Xm/Xm.h>
#include "include/hash.hxx"



class ConfigVariable: public LL_ENTRY
    {
    TEXT *name;
    TEXT *val;

    public:

    ConfigVariable (TEXT *vname, TEXT *vvalue = NULL);

    virtual ~ConfigVariable ()
        {
        if (name)
            XtFree (name);
        if (val)
            XtFree (val);
        }


    INT compare (const char *str)
        {
        return strcmp (str, name);
        }

    INT compare (INT)
        { return -1; }

    INT compare (const LL_ENTRY *)
        { return -1; }

    INT compare (VOID *vp, WORD n)
        { return LL_ENTRY::compare(vp, n); }
        
    TEXT *value()
        { return val; }

    VOID value (TEXT *v)
        {
        if (val)
            XtFree (val);
        val = NULL;
        if (v)
            val = (TEXT *)XtNewString (v);
        }  

    VOID unset ()
        { value (NULL); } 

    Boolean isSet ()
        { return val != NULL; } 

    TEXT *vname()
        { return name; }

    };

DEFINE_HASH (ConfigVariable, ConfigVariableTable);

#endif // CONFIG_VARIABLE_HXX
