// button_group.hxx -- support for button groups
#ifdef CLASSDOC
Revision History:

05/17/94        alb     removed gnu warning
04/19/94        alb     created

#endif // CLASSDOC

#ifndef BUTTON_GROUP_HXX
#define BUTTON_GROUP_HXX    

#include <Xm/Xm.h>
#include "include/list.hxx" 
#include "include/hash.hxx" 
#include "include/string.hxx"

typedef enum {BG_OFF, BG_ON} BG_STATE;
extern "C"
{
typedef VOID (*BoolStateFunction) (Widget, Boolean);
typedef VOID (*NoArgStateFunction) (Widget);
}
DEFINE_LIST (Widget, Widget_List, NULL); 


class ButtonGroup: public LL_ENTRY
    {
    BG_STATE state;        // current state of the group
    Widget_List wlist;     // list of buttons in the group
    LCOUNT_LIST flist;     // wlist indices for buttons that are forced off
    TEXT *name;            // name of button group

    public:

    ButtonGroup (const char *bname, Widget button = NULL, 
                 BG_STATE initial_state = BG_ON);
                                   

    // gnu wants virtual
    virtual ~ButtonGroup () 
        {
        if (name)
            delete name; 
        wlist.clear();
        flist.clear();
        } 
            
    // compare functions required by LL_ENTRY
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
        
    BOOL isOn () const
        { return state == BG_ON; } 

    VOID setState (BG_STATE the_state)
        { state = the_state; }

    BG_STATE getState () const
        { return state; }

    Boolean boolArg ();

    VOID applyBoolFunction (BoolStateFunction func);

    VOID applyNoArgFunction (NoArgStateFunction func);

    VOID addButton (Widget button); 

    VOID forceOff (Widget button);

    BOOL isForcedOff (LCOUNT index);

    const Widget_List *getWidgetList(VOID) const
        { return (&wlist); }
    };  

DEFINE_HASH (ButtonGroup, ButtonGroupTable);
    
#endif
