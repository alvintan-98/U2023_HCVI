//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
//   DlogFilterExpr.cxx:
//
//      Defines the DlogFilterExpr class and various DlogFilterElem classes
//      use to manage filtering of logged data (by TestId, etc.)
//
//   Author:  Mark Zimarowski
//
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ev_datalog.hxx>


// Member methods for various filter element classes...
DlogFilterElemBase::DlogFilterElemBase()
  : NextElem(NULL)
{
}

DlogFilterElemBase::~DlogFilterElemBase()
{
}

boolean DlogFilterElemBase::Match(int)
{
    return TRUE;
}

boolean DlogFilterElemBase::Match(const char *)
{
    return TRUE;
}


DlogFilterElemInt::DlogFilterElemInt(int val)
  : DlogFilterElemBase(),
    value(val)
{
}

DlogFilterElemInt::~DlogFilterElemInt()
{
}

boolean DlogFilterElemInt::Match(int testval)
{
    return (value == testval);
}



DlogFilterElemRange::DlogFilterElemRange(int val1, int val2)
  : DlogFilterElemBase(),
    min(val1),
    max(val2)
{
}

DlogFilterElemRange::~DlogFilterElemRange()
{
}

boolean DlogFilterElemRange::Match(int testval)
{
    return ((testval >= min) && (testval <= max));
}



DlogFilterElemString::DlogFilterElemString(const char *str)
  : DlogFilterElemBase()
{
    string = str ? strdup(str) : NULL;
}

DlogFilterElemString::~DlogFilterElemString()
{
    if (string)
        free (string);
}

boolean DlogFilterElemString::Match(const char *str)
{
    return (strcmp(string, str) == 0);
}



//////////////////////////////////////////////////////////////////////////////
//
// Class DlogFilterExpr methods...
//

DlogFilterExpr::DlogFilterExpr ()
  : FirstElem(NULL),
    LastElem(NULL)
{
}


DlogFilterExpr::DlogFilterExpr (const char *expr)
  : FirstElem(NULL),
    LastElem(NULL)
{
    SetFilterExpr(expr);
}


DlogFilterExpr::~DlogFilterExpr()
{
    Clear();
}

void DlogFilterExpr::SetFilterExpr (const char *expr)
{
    signed int val1, val2;
    DlogFilterElemBase *elem = NULL;
    char *buffer = (expr) ? strdup(expr) : NULL;

    //parse expression string and create element list...
    char* l;
    char *tok = strtok_r(buffer, ",", &l);
    char *tmp = NULL;

    while (tok)
    {
        elem = NULL;

        val1 = strtol(tok, &tmp, 10);
        if (errno != ERANGE) // strtol ok
        {
            if (strncmp(tmp, "..", 2) == 0)  // look for range delimiter
            {
                tmp += 2;                    // skip over delimiter
                val2 = strtol(tmp, &tmp, 10);
                if (errno != ERANGE)
                {
                    elem = new DlogFilterElemRange((int)val1, (int)val2);
                }
                else
                {
                    fprintf(stderr, "DlogFilterExpr::SetFilterExpr():  Invalid integer range.\n");
                }
            }
            else
            {
                // If we get here, the first value was an int but no valid
                // second value was found in this token...
                elem = new DlogFilterElemInt(val1);
            }
        }
        else
        {
            elem = new DlogFilterElemString(tok);
        }

        if (elem)
            AddElement(elem);

        tok = strtok_r(NULL, ",", &l);
    }

    if (buffer)
        free(buffer);
}


void DlogFilterExpr::AddElement(DlogFilterElemBase *elem)
{
    if (FirstElem == NULL)
        FirstElem = elem;

    if (LastElem != NULL)
        LastElem->SetNext(elem);

    LastElem = elem;
}

void DlogFilterExpr::Clear()
{
    DlogFilterElemBase *elem = NULL;

    while ((elem = FirstElem) != NULL)
    {
        FirstElem = elem->GetNext();
        delete (elem);
    }

    LastElem = NULL;
}

boolean DlogFilterExpr::Match(int testval)
{
    DlogFilterElemBase *elem = FirstElem;
    boolean matched = FALSE;

    while (elem && !matched)
    {
        matched = elem->Match(testval);
        elem = elem->GetNext();
    }

    return matched;
}


// End of file.
