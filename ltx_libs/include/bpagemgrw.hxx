#ifndef _BPAGEMGRW_HXX_
#define _BPAGEMGRW_HXX_

#include "include/pagemgrw.hxx"

#ifdef CLASSDOC

NAME
    BanneredPageManagerWidgetType (bpagemgrw.hxx)

BASE CLASSES
    PageManagerWidgetType (pagemgrw.hxx)

SYNOPSIS
    See class definition

DATA TYPES
    PageChangedCallbackType

DESCRIPTION
        The bannered page manager widget class (herein refered to as banners)
    is a group of widgets that represent a front end to a page manager widget.
    The page manager widget is essentially a selection box. The callback must
    be set in either the constructor or the create member function.
        All of the widgets in the banner are publicly accessible. The top level
    form should be the parent of the widget to which the page manager is
    associated. For example, a text editor with a banner would constrain the
    text widget to the banner frame and the bottom, left and right of the form.
    This can be done through the setAreas member function.
        The widget heirarchy is as follow, based on a name template:
            +----------------------------------------------------+   +-------+
            | Label:|Text Field        |[... btn][up btn][dn btn]|   | Page- |
            +--+-------------------------------------------------+   |Manager|
                                                                     +-------+

            1) <name>Form (XmForm)
            2) <name>BannerFrame (XmFrame)
            3) <name>BannerForm (XmForm)
            4) <name>BannerUpButton (XmArrowButtonGadget)
               <name>BannerDownButton (XmArrowButtonGadget)
               <name>BannerLabel (XmLabel)
               <name>BannerTextField (XmTextField)
               <name>BannerChooserButton (XmPushButtonGadget)

        This class gives the owner basically simple management of multiple
    complex widget classes.

METHODS
    BanneredPageManagerWidgetType (PageChangedCallbackType pccbt)
            The constructor accepts a callback function. The callback will be
        called whenever a page is changed either on the banner, the chooser or
        by calling member functions.
            
    Boolean create (Widget wParent, String szNameTemplate, String szBannerLabel,
                    String szChooserTitle, String szChooserList,
                    String szChooserCurrent, XtAppContext appContext,
                    PageChangedCallbackType pccbt = NULL)
            The create member instantiates the widgets. It create the widgets
        as managed. The parameters specify how the widgets will be named, who
        the parent is, and the labels with the associated widgets in the banner
        and the chooser. The callback will be set if it is specified.

    VOID setTextField (String szText)
            This member will set the contents of the text field in the banner to
        the specified string.
    
    Widget wBannerTextField, wForm, wBannerFrame, wBannerForm
    Widget wDownButton, wUpButton, wChooserButton, wPageLabel
            This is the list of widgets that are created for the banner.

    Boolean setAreas (Widget wWidget)
            This function will constrain the given widget within the form
        that the banner is constrained within. The wWidget parameter must be a 
        child of wForm.
                
CALLBACKS
    PageChangedCallbackType
            
ACTIONS
        
    (NOTE: the actions are tied to the attributed text field banner widget,
     which is named by the template in the create member function.)
        
    page-up () - go up a page (same as banner up button)
    page-down () - go down a page (same as banner down button)
    pop-page-chooser () - pop up the page selection box (same as "..." banner
                          button)
        
EXAMPLES
            
SEE ALSO
    XmTextField
    XmForm
    XmFrame
    XmPushButtonGadget
    XmArrowButtonGadget
            
KEYWORDS
    BanneredPageManagerWidgetType
            
REVISION HISTORY
    03-21-94    Alski   Made the destructor virtual.
    02-01-94    Alski   Made 'actions' static in the .cxx file since X requires
                        that it be static. Removed 'actions' from the private
                        data.
    01-31-94    judd    Temporarily made 'actions' not a static member
                        so that we can compile with ALIGN_OPTS (i.e., +T on HP).       
    06-21-93    Alski   Added a constructor that accepts no parameters and added
                        the ability to specify the page change callback in the
                        create member function.
                        Made the ctrl+click on arrow button go to the top or
                        bottom.
    06-16-93    Alski   Added the setAreas member function.
    06-15-93    Alski   Big Bang!
                        
#endif // CLASSDOC

#ifndef STATIC_MEMBER
#define STATIC_MEMBER static
#endif

class BanneredPageManagerWidgetType : public PageManagerWidgetType
{
public:
    
    // Class Functions
    BanneredPageManagerWidgetType (PageChangedCallbackType pccbt);
    BanneredPageManagerWidgetType ();
    virtual ~BanneredPageManagerWidgetType ();

    // Banner Modification Functions
    VOID setTextField (String szText);
    
    // The Widgets
    Widget wBannerTextField, wForm, wBannerFrame, wBannerForm;
    Widget wDownButton, wUpButton, wChooserButton, wPageLabel;
        
private:

    // The pageChanged Virtual Function to Set the Banner
    Boolean pageChanged (VOID);
};

#endif // _BPAGEMGRW_HXX_
