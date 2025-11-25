#ifndef LISTWIDGET_HXX
#define LISTWIDGET_HXX

#ifdef CLASSDOC

CLASS NAME  ListWidgetType

BASE CLASS  PageManagerWidgetType

DESCRIPTION
    The ListWidgetType adds to the PageManagerWidgetType the ability to create
lists dynamically for display by the PageManagerWidget.  (See 
include/pagemgrw.hxx for a discussion of the PageManagerWidgetType class.) 

    The constructor accepts two call backs: (1) the notify function for the
PageManagerWidgetType parent which will be called when an item in the
dynamically contructed list is selected by the user, and (2) a function used to
construct the list. The notify function is of type PageChangedCallbackType 
defined in include/pagemgrw.hxx.  The list building function is of type
ListBuildFunction defined here.  The constructor also accepts strings which
will appear as labels in the dialog created by the PageManagerWidget:  the
title for the dialog, the title for the list of items, and the title for the
editable text area. 

    The ListBuildFunction argument of the constructor defaults to NULL as does
the ListBuildFunction argument of the update member function.  A one-purpose
object is instantiated by passing a non-NULL ListBuildFunction to the constructor. 
A general purpose object is instantiated by passing a NULL argument to the
constructor and a non-NULL argument to the update function.  In the second
case, different list builders can be used with the same ListWidgetType object.
There is no method at present for changing the dialog titles or the notify
function.  This makes the use of the general purpose object rather limited.

    The ListBuildFunction takes as its argument, the address of the parent
PageManagerWidgetType object and uses this address to call the parent's addPage'
member function in order to build the list. It also takes a second argument,
a reference to an STS object used for returning error status.  It is the
responsibility of the supplied list building function to report errors 
encountered during building a list.  The  ListWidgetType object will not
display the list if an error is reported in the ListBuildFunction sts argument,
but does not itself report error messages since it has no knowledge of the
error reporting mechanism of the application that uses it.

    Building the list and displaying the list are distinctly separate activities.
The list is built by calling ListWidgetType::update.  The list is displayed by
calling ListWidgetType:display.  The list can be hidden by calling ListWidgetType::hide,
but this is often not necessary since the PageManagerWidgetType manages the
display of its dialog as linked with the dialog buttons it provides.

    PageManagerWidgetType notification is turned off during list building and
turned on again by the display member function.  Prior to updating the list,
the current items are cleared.  This is done before list building errors are
reported.  The occurrence of list build errors is one case where
ListWidgetType::hide() called from the list build function may be valuable.

    For an example of how to use ListWidgetType in a program, see 
list_widget_test.cxx in xclasslib.

REVISION HISTORY

    96-11-04    shm     Added isBoxComplete argument, which is passed to the
                        parent class (pagemgrw). See pagemgrw.hxx for more
			info about isComplete member.
    29-Jun-94   alb     listBuildOK inline
    06-Jun-94   alb     Added setClientData inline
    25-May-94   alb     Created

#endif // CLASSDOC

#include "include/pagemgrw.hxx" 
#include "include/sts.hxx"

typedef VOID (*ListBuildFunction)(PageManagerWidgetType *, STS&); 

class ListWidgetType: public PageManagerWidgetType
    { 
    
    ListBuildFunction lbuilder;     // list builder passed to constructor
    Boolean listBuildSuccess;       // result of list building operation
  
    public:

    ListWidgetType  
                        (
                        Widget parent,  // parent of PageManager dialog
                        TEXT const *dialogTitle, // title of the dialog
                        TEXT const *listTitle,   // title of the list
                        TEXT const *textTitle,   // title of the text area
                        PageChangedCallbackType notify = NULL, // the notify function
                        ListBuildFunction builder = NULL,       // the list building function
                        BOOL isBoxComplete = True 
                        );  
    ~ListWidgetType () { }

    Boolean update(ListBuildFunction builder, STS &);
    VOID display ();

    VOID setClientData (XtPointer client_data)
        { clientData = client_data; } 

    Boolean listBuildOK ()
        { return listBuildSuccess; }

    };

#endif // LISTWIDGET_HXX
