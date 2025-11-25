#ifdef CLASSDOC

NAME

    MultiLevel

BASE CLASS

    MTREE  (classlib/mtree.cxx, include/mtree.hxx)

SYNOPSIS

    MultiLevel provides Motif hierarchical dialogs which represent general
trees of entries.  The tree is specified with a description file which is read
either by the constructor or by the displayDialog method discussed below.  The
format of a description file is described in include/mtree.hxx.

GUI

    A multi_level dialog is a Motif standard selection dialog but with
altered behavior of buttons.  It contains the OK button (which is either labeled
"Down" or "OK"), a button labeled "Up" (the Apply button) and a "Dismiss" button.
It also contains a scrollable selection list and a text area.  Double clicking
on a list item or selecting and clicking the OK button either opens a
new level of the tree or loading a file into the Optool depending on the leaf status
of the selected file.  By default, all leaf node files are considered as loadable
files.  Thus, if the selected item is a leaf node the OK button displays "OK"
label.  Clicking the OK button causes the item to be passed to a notifier function
(see below) followed by dismissing the dialog.  On the other hand, if the selected
item is not a leaf node the OK button displays "Down" label indicating that the
selected item is a branch and is not a loadable file.  Clicking the OK button now
labeled "Down" shows the immediate descendants of the selected item.  Clicking
the Up Level button shows the descendants of the parent of the current items.
The text area gives the parent name for the currently displayed level.

METHODS

   
   MultiLevel (Widget topLevel, TEXT *filename = NULL,
               PageChangedCallbackType notifier = NULL,
               TEXT *dialogTitle = NULL,
               TEXT *okTitle = NULL, STS &sts);


        topLevel -- the widget serving as parent of the dialog
        filename -- the name of the description file.  If NULL the
                    name is passed to the displayDialog method
        notifier -- the function called when a bottom level item is
                    selected.  Its signature is Boolean (*)(TEXT *, XtPointer).
                    The notifier is passed the selected item and the
                    MultiLevel 'this' pointer
        dialogTitle  -- title of the dialog.  If NULL, the full name of the
                     description file is used.
        okTitle   -- the label of the OK buttom when the tree is at bottom
                     level.  The default is "OK".  The default is used
                     for descriptions files of 1 level in which case this
                     argument is ignored.

        sts      -- errors in parsing the description file are reported here

    ---
    Boolean  displayDialog (TEXT *filename = NULL, STS &sts)
        filename  -- name of description file; if NULL, the name must be
                     passed to the constructor
        sts       -- errors in parsing the description file are reported here
        return value -- True if no parsing error, False otherwise

    displayDialog creates the dialog (if not already created), parses the
        description file (if not already parsed), builds the tree representation
        (if not already built), and puts the dialog on the screen.

        If the dialog was created previously, and the filename is different
        from the one used last time, the tree is destroyed and then
        rebuilt using the new description file.

   ---
   Boolean hideDialog ()
        return value -- True if dialog was previously created, False if not

        hideDialog() removes the dialog from the screen

   ---
   VOID reparseAlways (Boolean rp)
        If 'rp' is True, description file is always reparsed even if it is
        the same file as seen last time displayDialog was called.  This is
        the default.  If False, the file is not reparsed;  the dialog displays
        the contents of the file the previous time it was parsed.

   Boolean reparseAlways ()
        Returns the value of the reparse_always flag which is set by the
        version of reparseAlways above.

   void setShowLeaf(Boolean state)
        Check/uncheck the Show leaf names check box

   BOOL setOkButtonLabel(INT index)
	Set the label of Ok button according to the item selected


   Other methods: enableApply, getList, displayLevel, setText, callNotifier, creatDialog,
   are used internally and not really part of the interface.  They are
   public so they can be called from button CallbackProcs. They should not be
   called from external code.


SEE ALSO

    include/mtree.hxx               -- format of description file
    xclasslib/test_multi_level.cxx  -- simple example

HISTORY
    
    03-Jul-01       phu     Added setOkButtonLabel() prototype
	                    Modified file description. 
    06-Mar-95       alb     Added reparse_always member and reparseAlways
                            inlines
    07-Feb-95       alb     Created


#endif // CLASSDOC

#ifndef MULTILEVEL_HXX
#define MULTILEVEL_HXX


#include <Xm/ToggleB.h>

#include "include/mtree.hxx"
#include "pagemgr.hxx"


class MultiLevel: public  MTREE
   {
       Widget top_level;
       Widget shell;
       Widget ok_button;
       Widget apply_button;
       Widget show_leaf_button;
       Widget text_box;
       XmString cancelLabel, applyLabel, okLabel, listLabel, textLabel,
           dialogLabel;
       XmString topLevelTextString;
       XmString bottomLevelokString;
       XmString flatTextLabel;
       XmString defaultOkLabel;
       PageChangedCallbackType ml_notifier;
       Boolean parse_error;
       Boolean new_file;
       Boolean title_given;
       Boolean ok_title_given;
       Boolean reparse_always;

       TEXT *top_level_name;
       TEXT description_file[MAX_PNAME];

   public:

       Boolean show_leaf;
       Widget selection_box;
       Widget work_area;

       MultiLevel (Widget topLevel, char *filename,
                   PageChangedCallbackType notifier,
                   const char *dialogTitle,
                   const char *okTitle,
                   STS &sts);


       ~MultiLevel ();

       Boolean ok() const { return (!parse_error); }

       Boolean displayDialog (TEXT *filename, STS &sts);
       Boolean hideDialog ();


       Widget createDialog ();
       VOID displayLevel ();
       VOID enableApply (Boolean on)
           {
           XtSetSensitive (apply_button, on);
           }

       VOID callNotifier (TEXT *choice)
           {
           if (ml_notifier && choice)
               ml_notifier (choice, this);
           }

       VOID callNotifierByNumber (INT number);

       Widget getList ()
           { return XmSelectionBoxGetChild (selection_box, XmDIALOG_LIST); }

       VOID reparseAlways (Boolean rp)
           { reparse_always = rp; }

       Boolean reparseAlways ()
           { return reparse_always; }

       void setShowLeaf(Boolean state)
           { XmToggleButtonSetState(show_leaf_button, state, True); }

       VOID setText (TEXT *name);

       VOID setOkButtonLabel(INT index);

   };

#endif   // MULTILEVEL_HXX
