// button_group.cxx -- support for button groups

/*  Revision History
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9373).
 *  25-Jan-95   alb     addButton: set sensitivity to handle popup menus
 *  04/19/94    alb     created
 */


#include "include/button_group.hxx"

/*-h-    ButtonGroup (bname, button, initial_state)
 *      TEXT *bname            -- name of button group
 *      Widget button          -- first button added to group (default NULL)
 *      BG_STATE initial_state -- initial state of group (default BG_ON)
 *
 *  Creates a button group.
 */

ButtonGroup::ButtonGroup (const char *bname, Widget button, BG_STATE initial_state)
    { 
    name = (TEXT *)NULL;
    if  (bname)
        name = str_make (bname);
    setState (initial_state);
    if (button)
        addButton (button);
    }


/*-h-   BOOL boolArg ()
 *      
 *  Converts state to boolean argument for a BoolStateFunction.
 */

Boolean ButtonGroup::boolArg()
    {
    if (state == BG_OFF)
        return False;
    else
        return True;
    }


/*-h-   VOID applyBoolFunction (func)
 *      BoolStateFunction  func  -- function to apply to widgets in group
 *
 *  Applies the function 'func' to all widgets in the button group.  If 
 *  setting the state to BG_ON, a button is skipped if it was previously
 *  forced to off.  This happens when the interface code explicitly makes
 *  the button insensitive due to the -access option or because of an error
 *  in the user config file.    THIS DOES NOT WORK IF XtSetSensitive IS
 *  PASSED AS A FUNCTION ARGUMENT.  AT PRESENT, XtSetSensitive IS HARDWIRED
 *  SO NO OTHER "BoolStateFunction" CAN BE USED.
 */

VOID ButtonGroup::applyBoolFunction (BoolStateFunction )
    {
    Boolean arg = boolArg();
    Widget button; 
    for (LCOUNT i = 0; i < wlist.len(); i++)
        { 
        button = wlist[i];
        if (!isForcedOff (i))
//            func (button, arg); 
              XtSetSensitive (button, arg);
        }
    }

/*-h-   VOID applyNoArgFunction (func)
 *      NoArgStateFunction  func     -- function to apply to widgets in group
 *
 *  Applies a function without arguments to all widgets in the  button group. 
 *  If turning state on and a button is in the forced off list, it is skipped.
 */

VOID ButtonGroup::applyNoArgFunction (NoArgStateFunction func)
    {
    for (LCOUNT i = 0; i < wlist.len(); i++)
        {
        if (state == BG_ON && !isForcedOff (i))
            func (wlist[i]);
        }
    }

/*-h-   VOID addButton (button)
 *      Widget button -- button to add to button group
 *
 *  Adds a button to the button group.
 */

VOID ButtonGroup::addButton (Widget button)
    {  
    if (!button)
        return; 

    wlist.append_uniq (button);
  
    // For popup menus, setSensitivity can be called before the
    // button is created.  In this case, the sensitivity of button must
    // be set according to the initial state of the group if the state
    // BG_OFF.  Since the default state in BG_ON, this is the only case
    // in which initial state is not BG_ON.   setSensitivity will have
    // created the group with a NULL widget argument in this case.

    if (state == BG_OFF)
        XtSetSensitive (button, False);
    } 

/*-h-   VOID forceOff (button)
 *      Widget button  
 *
 *  Forces a button's state to be off independently of other buttons in
 *  the button group.
 */

VOID ButtonGroup::forceOff (Widget button)
    {
    LCOUNT index = wlist.find_elem (button);
    if (index != -1)
        flist.append (index);
    }
                                   
/*-h-   BOOL isForcedOff (LCOUNT index)
 *      LCOUNT index   -- index of button in Widget_List
 *
 *  Returns YES if the button is in the forced off list.
 */

BOOL ButtonGroup::isForcedOff (LCOUNT index)
    {
    return flist.find_elem (index) != -1;
    }

