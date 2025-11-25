/*  Revision History:
 *	
 *  10-Aug-94   alb     added 2nd parameter to create and changed name,
 *                      made it non-inline (implemented now in button.cxx) since
 *                      compiler (6.9) compiler complained of multiple declaration
 *	91-Sep-18  judd		ENTRY is derived from HELP_OBJ now to support -help option.
 *	??-???-??  judd		Created.
 */
#ifndef ENTRY_HXX
#define ENTRY_HXX

#include <Xm/Xm.h>

#include "group_defn.hxx"

class ENTRY : public HELP_OBJ {
public:
    GROUP_DEFN *    owner_group;
            CTOR    ENTRY (GROUP_DEFN * owner_group) { this->owner_group = owner_group; };
    virtual DTOR   ~ENTRY () {};
    virtual const char *class_name () { return "ENTRY"; };
    virtual Widget  create_entry (Widget /*parent*/, Boolean = False); 
                  //  { return NULL; };
    virtual void    print () {};
};


#endif /* ENTRY_HXX */
