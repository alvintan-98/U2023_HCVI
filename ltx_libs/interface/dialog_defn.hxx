/* Revision History:
 *
 *  95-05-25    shm     Added diag_title private member
 *  27-Jun-94   alb     added fromButton member
 *  09-Jun-94   alb     changed 4th argument of post to XtPointer
 *      93-Oct-06       judd    Adding 'generateSyntax' boolean in order
 *                              to support f.action.
 *      93-Oct-05       judd    Updated for new 'post' prototype.
 *	91-Oct-29	judd	Added 'maxLabelLength' to block the labels for
 *				the contained fields.
 *	??-???-??	judd	Created.
 */

#ifndef DIALOG_DEFN_HXX
#define DIALOG_DEFN_HXX

#include "group_defn.hxx"

class DIALOG_DEFN : public GROUP_DEFN {
public:

     DIALOG_DEFN (INTERFACE * parent_interface);
     DIALOG_DEFN (INTERFACE * parent_interface, const char* name, Widget dialog);
     ~DIALOG_DEFN () {};

    const char *class_name() { return "DIALOG_DEFN"; };

    void post (TEXT * args[], COUNT arg_count, Widget w, XtPointer); // posts popup version
    void instantiate ();
    ENTRY * build_entry (TEXT * token);

    void do_ok (XmPushButtonCallbackStruct *);
    void do_cancel ();


//readable: // for creating FIELD labels
    int maxLabelLength;
    
    Boolean generateSyntax;
    Boolean fromButton;

private:
    XmString    diag_title;    //title for prompt dialog instance_widget. This compound string
                               // is allocated in one routine and freed in another with no
                               //contact between the two.
    
    void unpost ();
    void create_actions (Widget parent, int dialog_width); // BOGUS second parameter 'dialog_width'
};

#endif /* DIALOG_DEFN_HXX */
