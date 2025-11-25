// popup.cxx -- code for Popup and UIPopup classes and support INTERFACE
// methods.

//  Revision History
//
//  96-12-16    jtao    SPR 8943: Added uipopup_notifier data member and
//                      modified activate() of UIPopup for supporting to print
//                      procedures in Editor/debugger.
//  96-11-05    shm     Added isBoxComplete and related lines. See pagemgrw.cxx
//                      and pagemgrw.hxx for more info.
//  96-04-02    inna    SPR-8599: fixed compiler's warning messages.
//  25-Jan-95   dano    Casted args to list.append calls for 95q4 compiler.
//  04-Oct-94   alb     added list_build_functions for standard dynamic
//                      popups fileList and directoryList, added
//                      getPopupInfo and getPopupInformation
//  14-Jun-94   alb     passed this argument to popup error function
//  08-Jun-94   alb     Added support for using f.popup as a field function
//  06-Jun-94   alb     Created
//
//

#include <Xm/Text.h>
#include <sys/types.h>

#include <dirent.h>
#include <unistd.h>
#include <errno.h>
// #include <libc.h>

#include "include/popup.hxx"
#include "popup_defn.hxx"
#include "dialog_defn.hxx"
#include "include/regex.h"
#include "include/filename.hxx"
#include "include/max_line_size.h"


//-h-   Boolean std_popup_notifier (choice, client_data)
//      TEXT *choice                -- user selection from chooser list
//      XtPointer client_data       -- address of UIpopup object:
//                                    client_data passed to parent constructor
//
//  This is the PageChangedCallback function used by the  standard UIPopup
//  class.
//

static Boolean std_popup_notifier (TEXT *choice, XtPointer client_data)
    {
    Popup *popup = (Popup *) client_data;
    if (choice)
        {
        popup->sendSyntax (choice);
        return True;
        }
    return False;
    }




//-h-   VOID (ListBuildFunction) std_filecontents_proc (pmgr, sts)
//      PageManagerWidgetType *pmgr
//      STS &sts
//
//  This is the ListBuildFunction for the built-in dynamic popup,
//  with the default name "__fileList__".
//

static VOID std_filecontents_proc (PageManagerWidgetType *pmgr, STS &sts)
    {
    POPUP_INFO pinfo;
    TEXT *p;
    TEXT line[MAX_LINE_SIZE];
    TEXT buf[MAX_PNAME];
    INT res;
    TEXTP_LIST list;
    INT item_count = 0;


    getPopupInfo (pmgr, &pinfo);

    TEXT *filename = pinfo.fdname;
    if (!filename || !*filename)
        {
        sts.error (STS_ERROR, "No file name argument");
        freePopupInfo (&pinfo);
        return;
        }

    FILENAME fn;
    fn = filename;  // this statement expands tilde

    if (!fn.exists())
        {
        sts.error (STS_ERROR, "File %s does not exist", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    if (!fn.is_reg())
        {
        sts.error (STS_ERROR, "File %s is not a regular file", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    if (!fn.readable())
        {
        sts.error (STS_ERROR, "No read access to file %s", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    // How can I make sure we have a text file?  Some cumbersome popen with
    // the file command? File gives different outputs on different platforms
    // and has a different pathname as well.

    if (pinfo.pattern && *(pinfo.pattern))
        {
        p = re_comp (pinfo.pattern);
        if (p)
            {
            sts.error (STS_ERROR, "invalid filter expression: %s", pinfo.pattern);
            freePopupInfo (&pinfo);
            return;
            }
        }

    FILE *file = fopen (fn.name(), "r");
    if (!file)
        {
        sts.error (STS_ERROR, "Could not open file %s", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    while (fgets (line, MAX_LINE_SIZE, file))
        {
        line[strlen(line)-1] = '\0';
        if (strlen (line) == 0)
            continue;

        item_count ++;

        if (pinfo.pattern)
            {
            res = (INT)re_exec (line);
            if (res != pinfo.filter_sense)
                continue;
            }

        list.append ((TEXT *)XtNewString (line));
        }

    fclose (file);

    // reverse order of items
    for (LCOUNT i = list.len() - 1; i >= 0; i--)
        {
        pmgr->addPage (list[i]);
        XtFree (list[i]);
        }


    if (pmgr->getNumberOfPages() == 0)
        {
        if (item_count)
            sts.error (STS_ERROR, "No items matched pattern");
        else
            sts.error (STS_ERROR, "No items found");
        }

    else   // items found
        {

        if (!(pinfo.title) || !(*(pinfo.title)))
            {
            fn.leaf(buf);
            sprintf (line, "Contents of File %s", buf);
            pmgr->resetDialogTitle (line);
            }

        if (pinfo.default_value && *pinfo.default_value)
            {
            if (!pmgr->setCurrentPage (pinfo.default_value))
                pmgr->cancelCurrentPage();
            }
        else
            pmgr->cancelCurrentPage();

        }   // else items found

    freePopupInfo (&pinfo);

    }


//-h-   VOID (ListBuildFunction) std_dircontents_proc (pmgr, sts)
//      PageManagerWidgetType *pmgr
//      STS &sts
//
//  This is the ListBuildFunction for the built-in dynamic popup,
//   with the default name "__directoryList__".
//

static VOID std_dircontents_proc (PageManagerWidgetType *pmgr, STS &sts)
    {
    POPUP_INFO pinfo;
    TEXT *p, *p1;
    TEXT line[MAX_PNAME];
    TEXT buf[MAX_PNAME];
    INT res;
    TEXTP_LIST list;
    INT item_count = 0;
    struct dirent *dp;


    getPopupInfo (pmgr, &pinfo);

    TEXT *directory_name = pinfo.fdname;
    if (!directory_name || !*directory_name)
        {
        sts.error (STS_ERROR, "No directory name argument");
        freePopupInfo (&pinfo);
        return;
        }

    FILENAME fn;
    fn = directory_name; // this statement expands tilde

    if (!fn.exists())
        {
        sts.error (STS_ERROR, "Directory %s does not exist", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    if (!fn.is_dir())
        {
        sts.error (STS_ERROR, "%s is not a directory", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    if (!fn.readable())
        {
        sts.error (STS_ERROR, "No read access to directory %s", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    if (pinfo.pattern && *(pinfo.pattern))
        {
        p = re_comp (pinfo.pattern);
        if (p)
            {
            sts.error (STS_ERROR, "invalid filter expression: %s", pinfo.pattern);
            freePopupInfo (&pinfo);
            return;
            }
        }

    DIR *dirp = opendir (fn.name());
    if (!dirp)
        {
        sts.error (STS_ERROR, "Could not open directory %s", fn.name());
        freePopupInfo (&pinfo);
        return;
        }

    errno = 0;
    while (true)
        {
        dp = readdir(dirp);
        if (dp == NULL || errno != 0)
            break;
        if (strcmp (dp->d_name, ".") == 0 ||
            strcmp (dp->d_name, "..") == 0)
        {
            continue;
        }

        item_count ++;

        if (pinfo.pattern)
            {
            res = (INT)re_exec (dp->d_name);
            if (res != pinfo.filter_sense)
                continue;
            }

        list.append ((TEXT *)XtNewString (dp->d_name));
        }
/*        if (errno != 0)
    	{
    		char szError[1024];
    		strerror_r(errno, szError, 1024);
    		fprintf(stderr, "std_dircontents_proc() : readdir_r error: errno #%d, %s\n", errno, szError);
        }
*/

    closedir (dirp);

    // reverse order of items
    for (LCOUNT i = list.len() - 1; i >= 0; i--)
        {
        pmgr->addPage (list[i]);
        XtFree (list[i]);
        }


    if (pmgr->getNumberOfPages() == 0)
        {
        if (item_count)
            sts.error (STS_ERROR, "No files matched pattern");
        else
            sts.error (STS_ERROR, "No files found");
        }

    else   // items found
        {

        if (!(pinfo.title) || !(*(pinfo.title)))
            {
            if (strlen (directory_name) > 32)
                {
                p = &directory_name[strlen (directory_name)] - 32;
                p1 = strchr (p, '/');
                if (p1)
                    sprintf (buf, "...%s", p1);
                else
                    {
                    strncpy (buf, directory_name, 29);
                    buf[29] = '\0';
                    strcat (buf, "...");
                    }
                }
            else
                strcpy (buf, directory_name);

            sprintf (line, "Contents of Directory %s", buf);
            pmgr->resetDialogTitle (line);
            }

        if (pinfo.default_value && *pinfo.default_value)
            {
            if (!pmgr->setCurrentPage (pinfo.default_value))
                pmgr->cancelCurrentPage();
            }
        else
            pmgr->cancelCurrentPage();

        }  // else items found

    freePopupInfo (&pinfo);

    }




//-h-   for Popup class.
//

Popup::Popup
        (
        const char *name,       // name registered with user config
        INTERFACE *iface,       // interface object that activates the popup
        Widget parent,          // parent of chooser dialog
        const char *dialog_title,  // title for chooser dialog window
        PageChangedCallbackType notify,  // the notifier function
        ListBuildFunction builder,       // the list building function
        BOOL isBoxComplete               // a complete selection box or not
        ) :
   ListWidgetType (parent, dialog_title, "Choices:", "Item Selected:",
                   notify, builder,isBoxComplete)
    {
    popup_name = (TEXT *)XtNewString (name);
    interface = iface;
    text_widget = NULL;
    used_in_field = False;
    }

//-h-  for Popup class
//

Popup::~Popup ()
    {
    }

//-h-   VOID sendSyntax (choice)
//      TEXT *choice           -- user selection from chooser list
//
//  Sends choice to user config to execute syntax if popup invoked from
//  a menu.  Copies choice to the first dialog text widget if invoked from
//  a dialog field.  See field_value.cxx/popup_field_activate for detailed
//  comments.
//

VOID Popup::sendSyntax (TEXT *choice)
    {
    if (!usedInField())
        interface->sendSyntax (popup_name, choice);
    else
        {
        if (text_widget)
            XmTextSetString (text_widget, choice);
        usedInField (False);
        enableApply ();
        }
    }


//-h-   VOID dismissDialog ()
//
//  Dismisses the first dialog created by clicking the f.dialog menu button,
//  but only if the popup is used in a dialog field.  Designed to be called
//  by PopupErrorFunctions.
//

VOID Popup::dismissDialog ()
    {
    if (!usedInField())
        return;

    FIELD *field = (FIELD *)owner_field;
    DIALOG_DEFN *dd = (DIALOG_DEFN *)(field->owner_group);
    if (dd)
        dd->do_cancel();
    }


//-h-   VOID getPopupInformation (pinfo)
//       POPUP_INFO *pinfo    -- address of POPUP_INFO struct
//
//   Returns in pinfo members, pertinent information about arguments passed to
//   the popup or declared in field args of the component with the f.popup
//   function.   The following conventions are assumed:
//     argument[0]: popup name
//     argument[1]: file or directory name (in general: key argument)
//     argument[2]: default argument (may be "")
//     argument[3..argcount-1]: other arguments
//   The DN_* constants defined in interface.hxx are designed to maintain
//consistency of processing arguments here and in GROUP_DEFN::buildDynamicArgv.
//Also, the location of the default argument is assumed by POPUP_FV::POPUP_FV
//in field_value.cxx.  There must be agreement among all these code segments.
//   The corresponding syntax is:
//     f.popup popup-name [key-arg [[default-arg or ""] other-arg...]]]
//   If other-arg is present, default-arg must be present as well even if only
//   "".
//

VOID UIPopup::getPopupInformation (POPUP_INFO *pinfo)
    {

    INT argcount = 0;
    INT other_argcount;
    TEXT **argv, **other_argv;
    INT start_other = DN_FD_DEF + 1;

    if (!pinfo)
        return;

    pinfo->fdname = NULL;
    pinfo->pattern = NULL;
    pinfo->default_value = NULL;
    pinfo->title = NULL;
    pinfo->other_args = NULL;
    pinfo->argcount = 0;
    pinfo->filter_sense = 0;

    argv = interface->getPopupArgs (popup_name);
    if (title)
        pinfo->title = (TEXT *)XtNewString (title);

    if (argv)
        {
        pinfo->argcount = argcount = interface->getPopupArgCount (argv);
        if (pinfo->argcount >= DN_FD_DEF)
            pinfo->fdname = (TEXT *)XtNewString (argv[DN_FD_KEY]);

        if  (argcount >= start_other)
            pinfo->default_value = (TEXT *)XtNewString (argv[DN_FD_DEF]);

        other_argcount = argcount - start_other;

        if (other_argcount > 0)
            {
            other_argv = new TEXT *[other_argcount + 1];
            other_argv[other_argcount] = NULL;

            for (INT i = start_other; argv[i]; i++)
                other_argv[i-start_other] = (TEXT *)XtNewString (argv[i]);

            pinfo->other_args = other_argv;
            }
        } // if argv

    if (!used_in_field)
        return;

    FIELD *field = (FIELD *)owner_field;

    if (field->filter_string)
        {
        pinfo->pattern = (TEXT *)XtNewString (field->filter_string);
        pinfo->filter_sense = (INT) field->filter_sense;
        }
    }


//-h-   VOID getPopupInfo (pmgr, popup_info)
//      PageManagerWidgetType *pmgr;
//      POPUP_INFO *popup_info;
//
//  Provides an interface to Popup::getPopupInformation suitable for use
//  with ListBuildFunctions of the fileList and directoryList style.
//

VOID getPopupInfo (PageManagerWidgetType *pmgr, POPUP_INFO *popup_info)
    {
    UIPopup *popup = (UIPopup *)(pmgr->getClientData());

    popup->getPopupInformation (popup_info);
    }

//-h-   VOID freePopupInfo (pinfo)
//      POPUP_INFO *pinfo;
//
//  Frees the members of a POPUP_INFO struct.
//

VOID freePopupInfo (POPUP_INFO *pinfo)
    {

    if (! pinfo)
        return;

    if (pinfo->fdname)
        XtFree (pinfo->fdname);

    if (pinfo->pattern)
        XtFree (pinfo->pattern);

    if (pinfo->default_value)
        XtFree (pinfo->default_value);

    if (pinfo->title)
        XtFree (pinfo->title);

    if (pinfo->other_args)
        {
        for (INT i = 0; pinfo->other_args[i]; i++)
            XtFree (pinfo->other_args[i]);

        delete[] (pinfo->other_args);
        }

    }



//-h-    for UIPopup class.
//

UIPopup::UIPopup
            (
            const char            *name,
            INTERFACE             *interface,
            Widget                parent,
            const char           *dialog_title,
            ListBuildFunction     builder,
            // function to call if error when list building (default NULL)
            PopupErrorFunction    error_funct,
            // delete choice from list after sending syntax if True
            Boolean               delete_selection,
	    //make a complete selection box or take out the text, label,
	    //and apply widgets
            BOOL                  isBoxComplete,
	    PopupCallbackType popup_notifier):
Popup (name, interface, parent, dialog_title,
       (PageChangedCallbackType)std_popup_notifier, builder, isBoxComplete)
    {
    error_function = error_funct;
    dselection = delete_selection;
    uipopup_notifier = popup_notifier;
    if (dialog_title)
        strcpy (title, dialog_title);
    else
        strcpy (title, "");
    interface->register_popup (name, this);
    }

//-h-   VOID activate (XmAnyCallbackStruct * unused)
//
//  Called by user config when a menu button is pushed when the button
//  definition has an f.popup function.  Causes the list to be updated and
//  displayed if there is more than one item to display and there is no error.
// If there is only one item, it is sent back to user config without
//  displaying the list.   If there is an error, the error function is called
//  if provided in the UIPopup constructor.
//

VOID UIPopup::activate (XmPushButtonCallbackStruct *)
    {
    STS sts;

    update (NULL, sts);

    if (!sts.ok())
        {
        if (error_function)
            error_function (sts.msg(), this);
        return;
        }

    else if (getNumberOfPages() == 1)
        sendSyntax ((TEXT *)getCurrentPage());

    else
        if(uipopup_notifier)
	//uipopup_notifier is given when UIPopup
	//is instantiated. - SPR 8943
	    uipopup_notifier();
	else
    //popup window and if a button pressed
    //std_popup_notifier() will be called
	    display ();
    }

//-h-   VOID cleanup (choice)
//      TEXT *choice -- the selection sent to ui config
//
//  Function called by ui config after executing sent syntax.  Deletes the
//  selection from the chooser if member dselect is True.  Set in constructor.
//

VOID UIPopup::cleanup (TEXT *choice)
    {
    if (dselection)
        {
        STS sts;
        notifyOnChange (False);   // otherwise cleanup called recursively thus
                                  // attempting to delete non-existent page
        removePage (choice);

        // LTXun22687 - update deleted list 
        update (NULL, sts);     

        notifyOnChange (True);
        }
    }

//-h-   INTERFACE::createFileContentsPopup (name, dialog_title,
//                                          error_funct, delete_selection)
//      TEXT *name                  -- name popup is registered under
//                                     (default: "fileList")
//      TEXT *dialog_title          -- title of resulting dialog
//                                     (default: "")
//      XtPointer error_funct       -- error reporting function (default NULL)
//      Boolean delete_selection    -- delete selected item from dialog after
//                                     apply (default False)
//
//  Creates and registers a dynamic popup that lists the contents of a file.
//

VOID INTERFACE::createFileContentsPopup
                    (
                    const char *name,
                    const char *title,
                    XtPointer error_funct,
                    Boolean delete_selection)
    {
    new UIPopup (name, this, top_level, title,
                 (ListBuildFunction) std_filecontents_proc,
                 (PopupErrorFunction) error_funct,
                 delete_selection);
    }

//-h-   INTERFACE::createDirectoryContentsPopup (name, dialog_title,
//                                          error_funct, delete_selection)
//      TEXT *name                  -- name popup is registered under
//                                     (default: "directoryList")
//      TEXT *dialog_title          -- title of resulting dialog
//                                     (default: "")
//      XtPointer error_funct       -- error reporting function (default NULL)
//      Boolean delete_selection    -- delete selected item from dialog after
//                                     apply (default False)
//
//  Creates and registers a dynamic popup that lists the contents of a directory.
//

VOID INTERFACE::createDirectoryContentsPopup
                    (
                    const char *name,
                    const char *title,
                    XtPointer error_funct,
                    Boolean delete_selection)
    {
    new UIPopup (name, this, top_level, title,
                 (ListBuildFunction) std_dircontents_proc,
                 (PopupErrorFunction) error_funct,
                 delete_selection);
    }







