// multi_level.cxx -- multi_level dialog

/*  Revision History
 *  01-07-03    phu     Added:
 *                         1. program_formats[] array that holds valid file extensions  - no longer used 07/21/01 
 *                         2. browseCallback() function = callback routine for XmNbrowseSelectionCallback
 *                         3. is_a_loadable_program() to check for a loadable file  - no longer used 07/21/01
 *                         4. setOkButtonLabel() to set the label of Ok button
 *                         5. create_string() to concatenate two strings 
 *                      Modified:
 *                         1. displayLevel() as needed for spr LTXun16842
 *                         2. buttonCallback() as needed for spr LTXun16842
 *                         3. createDialog() needed for spr LTXun16842
 *
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 *  95-04-19    alb     Made dialog text field non-editable
 *  06-Mar-95   alb     Added reparse_always flag.
 *  06-Feb-95   alb     Created
 */

#include <strings.h>
#include <Xm/List.h>
#include <Xm/RowColumn.h>
#include <Xm/Text.h>
#include <Xm/ToggleB.h>

#include "include/multi_level.hxx"
#include "include/filename.hxx"



// LTXun16842 - phu
// Currently support only 5 formats.
// Can add more formats in the future.
const TEXT *program_formats[] = {".eva", ".evc", ".evo", ".tp", ".mod", ".vti"};


// LTXun16842 - phu
BOOL is_a_loadable_program(TEXT *file_name)
    {
    INT format_index, file_length;
    INT num_formats = XtNumber(program_formats);
    
    if((file_length = strlen(file_name)) < 4)
        return FALSE;              // Can't be a valid loadable program with name < 4 characters
           
    // Check if the program is one of the accepted formats 
    for (int i=0; i < num_formats; i++)
        {
	    format_index = strlen(program_formats[i]);
	    if(strcmp((const char *) &file_name[file_length-format_index],program_formats[i]) == 0)
	        return TRUE;  // This is a loadable program
	}
    return FALSE;             // This is not a loadable program
    }


/*
 * create_string: create a new string from two given strings
 *                return the (pointer to the) new string
 */
TEXT *create_string(const TEXT *str1, const TEXT *str2)
    {
    TEXT *new_str;
    if (!str1 && !str2)
        new_str = NULL;
    else if (!str1)
        {
        new_str = new TEXT [strlen(str2)+1];
	bzero(new_str, strlen(str2)+1);
        strcpy(new_str, str2);
	}	
    else if (!str2)
        {
        new_str = new TEXT [strlen(str1)+1];
	bzero(new_str, strlen(str1)+1);
        strcpy(new_str, str1);
	}	
    else
        {
        new_str = new TEXT [strlen(str1) + strlen(str2) +1];
	bzero(new_str, strlen(str1) + strlen(str2) +1);
        strcpy(new_str, str1);
        strcat(new_str, str2);
    	}
    return new_str;
    }


/*
 * LTXun16842 -phu
 * browseCallback: callback routine for browse selection
 */
static VOID browseCallback(Widget, XtPointer cd,
			      XmSelectionBoxCallbackStruct *cbs)
    {
    MultiLevel *ml = (MultiLevel *)cd;
    INT *position_list, num_positions;  
    
    Widget wList = ml->getList();
    XmListGetSelectedPos (wList, &position_list, &num_positions);
    INT choice = position_list[0] - 1;
    
    if (cbs->reason == XmCR_BROWSE_SELECT)
	ml->setOkButtonLabel(choice);
    }



/*-h- VOID buttonCallback (w, cd, cbs)
 *    Widget w   -- unused
 *    XtPointer cd -- address of MultiLevel object
 *    XmSelectionBoxCallbackStruct *cbs  -- call back struct for button press
 *
 *  The common callback routine for all buttons of the multilevel dialog.
 */

static VOID buttonCallback (Widget, XtPointer cd,
                             XmSelectionBoxCallbackStruct *cbs)
    {
    MultiLevel *ml = (MultiLevel *)cd;
    INT choice;
    Widget wList;
    INT *position_list;
    INT num_positions;
    TEXT *file_name;
    
    switch (cbs->reason)
        {
        case XmCR_OK:
            wList = ml->getList();
            if (!XmListGetSelectedPos (wList, &position_list, &num_positions))
                break;
            if (!num_positions)
                break;
            choice = position_list[0] - 1;

	    // LTXun16842 -phu
	    file_name = ml->nth_name(choice);
	    
            //if (ml->is_bottom())
	    if (ml->is_leaf_node(choice) || is_a_loadable_program(file_name))  // LTXun16842
	        {
                ml->callNotifierByNumber (choice);
                ml->hideDialog();
                }
            else
                {
                ml->down (choice);
                ml->displayLevel ();
                XmProcessTraversal(wList, XmTRAVERSE_CURRENT);
                }
            XtFree ((char *)position_list);
            break;

        case  XmCR_APPLY:
            if (ml->is_top())
                break;
            ml->up();
            ml->displayLevel ();
            wList = ml->getList();
            XmProcessTraversal(wList, XmTRAVERSE_CURRENT);
            break;

        case XmCR_CANCEL:
            ml->hideDialog();
            break;
        }
    }


/*-h-   VOID toggle_leaf ( -- standard args ---)
 *
 *  Call back for leaf/full name toggle button.
 */

static VOID toggle_leaf (Widget,  XtPointer cd, XmAnyCallbackStruct *)
    {
    MultiLevel *ml = (MultiLevel *)cd;

    ml->show_leaf = ! ml->show_leaf;
    ml->displayLevel ();
    }

 /*-h-  Widget createDialog ()
  *
  * Creates the multilevel dialog and returns a pointer to its shell.
  */

Widget MultiLevel::createDialog ()
    {
    shell = XtVaCreatePopupShell ("multiLevelShell",
                                  xmDialogShellWidgetClass, top_level,
                                  XmNshellUnitType, XmPIXELS,
                                  XmNtitle, "MultiLevel",
                                  NULL);


    selection_box = XtVaCreateWidget ("multiLevelSelectionBox",
                                      xmSelectionBoxWidgetClass, shell,
                                      XmNselectionLabelString,  textLabel,
                                      XmNlistLabelString, listLabel,
                                      XmNcancelLabelString, cancelLabel,
                                      XmNokLabelString, okLabel,
                                      XmNapplyLabelString, applyLabel,
                                      XmNdialogType, XmDIALOG_SELECTION,
                                      XmNdialogTitle, dialogLabel,
                                      XmNtextString, topLevelTextString,
                                      XmNunitType, XmPIXELS,
                                      XmNmustMatch, True,
                                      XmNautoUnmanage, False,
                                      XmNwidth, 479,
                                      XmNlistVisibleItemCount, 14,
                                      NULL);

    XmString toggle_label = XmStringCreateLocalized ((char *) "Show leaf names");
    work_area = XtVaCreateManagedWidget("multiLevelCheckBox",
                                        xmRowColumnWidgetClass,
                                        selection_box,
                                        NULL);
    Widget rc = XtVaCreateManagedWidget("multiLevelWorkArea",
                                        xmRowColumnWidgetClass,
                                        work_area,
                                        XmNorientation, XmHORIZONTAL,
                                        XmNpacking, XmPACK_TIGHT,
                                        XmNadjustLast, True,
                                        NULL);
    show_leaf_button =
        XtVaCreateManagedWidget("multiLevelCheckButton",
                                xmToggleButtonWidgetClass, rc,
                                XmNlabelString, toggle_label,
                                NULL);
    XmStringFree (toggle_label);
    XtAddCallback (show_leaf_button, XmNvalueChangedCallback,
                   (XtCallbackProc) toggle_leaf, (XtPointer) this);


    XtAddCallback (selection_box, XmNokCallback,
                   (XtCallbackProc)buttonCallback, (XtPointer)this);

    XtAddCallback (selection_box, XmNapplyCallback,
                   (XtCallbackProc)buttonCallback, (XtPointer)this);

    XtAddCallback (selection_box, XmNcancelCallback,
                   (XtCallbackProc)buttonCallback, (XtPointer)this);

    //LTXun18642 -phu
    Widget list = getList();
    XtAddCallback (list, XmNbrowseSelectionCallback,
		   (XtCallbackProc)browseCallback, (XtPointer)this);

    ok_button = XmSelectionBoxGetChild (selection_box, XmDIALOG_OK_BUTTON);
    apply_button = XmSelectionBoxGetChild (selection_box,
                                           XmDIALOG_APPLY_BUTTON);
    text_box = XmSelectionBoxGetChild (selection_box, XmDIALOG_TEXT);
    XtVaSetValues (text_box, XmNeditable, False, NULL);

    XtUnmanageChild (XmSelectionBoxGetChild (selection_box,
                                             XmDIALOG_HELP_BUTTON));
    XtVaSetValues (selection_box, XmNdefaultButton, ok_button, NULL);
    return shell;
    }



/*-h-    MultiLevel (topLevel, filename, notifier, dialogTitle, okTitle)
 *      Widget topLevel -- parent of dialog shell
 *      TEXT *filename  -- name of description file (default NULL)
 *      PageChangedCallbackType notifier  -- called after selection at bottom level
 *                                           (default NULL)
 *      TEXT *dialogTitle -- title of dialog shell  (default NULL)
 *      TEXT *okTitle  -- title of OK button at lowest level (default NULL)
 */

MultiLevel::MultiLevel (Widget topLevel, char *filename,
                        PageChangedCallbackType notifier,
                        const char *dialogTitle, const char *okTitle,
                        STS &sts):
        MTREE (0x7fffffff, 0x7fffffff, 9)

    {
    top_level = topLevel;
    ml_notifier = notifier;
    shell = (Widget)NULL;
    top_level_name = (TEXT *) "Top Level";
    title_given = (dialogTitle != NULL);
    ok_title_given = (okTitle != NULL);
    parse_error = False;
    description_file[0] = '\0';
    show_leaf = False;
    reparse_always = True;

    // parse the description file if filename given

    if (filename)
        {
        strcpy (description_file, filename);
        parse (filename, sts);

        if (!sts.ok())
            parse_error = True;
        }

    cancelLabel = XmStringCreateLocalized (const_cast<char*>("Dismiss"));
    applyLabel  = XmStringCreateLocalized (const_cast<char*>("Up"));
    okLabel     = XmStringCreateLocalized (const_cast<char*>("Down"));
    listLabel = XmStringCreateLocalized (const_cast<char*>("Contents of Current Level:"));
    textLabel = XmStringCreateLocalized (const_cast<char*>("Level Name or Item Selected:"));
    flatTextLabel = XmStringCreateLocalized (const_cast<char*>("Item Selected:"));
    defaultOkLabel = XmStringCreateLocalized (const_cast<char*>("OK"));

    if (dialogTitle)
        dialogLabel = XmStringCreateLocalized (const_cast<char*>(dialogTitle));
    else  if (filename)
        dialogLabel = XmStringCreateLocalized (filename);
    else
        dialogLabel = XmStringCreateLocalized (const_cast<char*>("MultiLevel Dialog"));

    topLevelTextString = XmStringCreateLocalized (top_level_name);

    if (!okTitle)
        bottomLevelokString = defaultOkLabel;
    else
        bottomLevelokString = XmStringCreateLocalized (const_cast<char*>(okTitle));

    createDialog ();

    }


/*-h-  ~MultiLevel ()
 */

MultiLevel::~MultiLevel()
    {
    XmStringFree (cancelLabel);
    XmStringFree (applyLabel);
    XmStringFree (okLabel);
    XmStringFree (listLabel);
    XmStringFree (textLabel);
    XmStringFree (dialogLabel);
    XmStringFree (topLevelTextString);
    XmStringFree (flatTextLabel);
    XmStringFree (defaultOkLabel);
    // next line could free the same string twice
    //XmStringFree (bottomLevelokString);
    }

/*-h-   VOID setText (name)
 *      TEXT *name -- the level name
 *
 *  Sets the contents of the text box to the level name.  If name is NULL or "",
 *  uses the default top level name except when the description file has a single
 *  level, in which case the text box is cleared.
 */

VOID MultiLevel::setText (TEXT *name)
    {
    if (!name || ! *name)
        {
        if (is_flat())
            XmTextSetString (text_box, (char *) "");
        else
            XmTextSetString (text_box, top_level_name);
        }
    else
        XmTextSetString (text_box, name);
    }

/*-h-   VOID displayLevel ()
 *
 *  Displays the current level of the multilevel tree.
 */

VOID MultiLevel::displayLevel ()
    {
    XmString *table = NULL;
    STS sts;
    NAME_LIST nlist = gen_list (sts);
    LCOUNT len = num_choices ();
    INT i;
    Widget wList;
    FILENAME fn;
    TEXT leaf[MAX_PNAME];
    INT *position_list, num_positions, index=0;     //LTXun16842 -phu
    BOOL display_leaf;
    //BOOL display_leaf = show_leaf && is_bottom();

    BOOL level_ok = (sts.ok() && nlist && len > 0);


    if (!level_ok)
        {
        XtVaSetValues (selection_box, XmNlistItemCount, 0, XmNlistItems, table, NULL);
        XtSetSensitive (ok_button, False);
	index = -1;
        }

    setText (level_name());


    if (level_ok)
        {
        XtSetSensitive (ok_button, True);
        wList = getList();

        table = new XmString [len];
	
        TEXT *new_string = NULL;    //LTXun18642 -phu
		
        for (i = 0; nlist[i]; i++)
            {
	    display_leaf = show_leaf && (is_bottom() || is_leaf_node(i));   //LTXun18642
	    
            if (display_leaf)
                {
                fn = nlist[i];
                fn.leaf (leaf);
		//if(is_a_loadable_program(leaf))                    // begin LTXun18642 -phu
		//new_string = create_string(leaf,"*");
		//else if(!is_leaf_node(i))
		if(!is_leaf_node(i))
		    new_string = create_string(leaf,"/");
		else
		    new_string = create_string(leaf,NULL);
		}
            else
	        {
		//if (is_a_loadable_program(nlist[i]))
		//new_string = create_string(nlist[i],"*");
		//else if (!is_leaf_node(i))
		if (!is_leaf_node(i))
		    new_string = create_string(nlist[i],"/");
		else
		    new_string = create_string(nlist[i],NULL);
		}

	    table[i] = XmStringCreateLocalized (new_string);
	    delete [] new_string;                                    //End LTXun16842 -phu
            }

        XmListDeleteAllItems (wList);
        XmListAddItemsUnselected (wList, table, (INT)len, 1);
        XmListSelectPos(wList, 1, True);

	XmListGetSelectedPos (wList, &position_list, &num_positions);// LTXun16842 -phu
        index = position_list[0] - 1;                                // LTXun16842 -phu
	}
    
       setOkButtonLabel(index);                                      // LTXun16842 -phu
   
    
    //if (is_bottom() && !is_flat()) 
    //  XtVaSetValues (selection_box, XmNokLabelString, bottomLevelokString, NULL);
    //else if (is_flat())
    //  XtVaSetValues (selection_box, XmNokLabelString, defaultOkLabel, NULL);
    //else
    //  XtVaSetValues (selection_box, XmNokLabelString, okLabel, NULL);

    if (is_top())
        enableApply (False);
    else
        enableApply (True);

    if (table)
        {
        for (i = 0; i < len; i++)
            XmStringFree (table[i]);
        delete[] table;
        }
    }

/*-h- Boolean displayDialog (filename, sts)
 *    TEXT *filename  -- description file (default NULL)
 *    STS &sts        -- error object (default sts_die)
 *
 *  Displays the multilevel dialog.  Returns True if successful and False if not.
 *  Uses the filename passed as argument if not NULL as description file.  Otherwise
 *  uses filename passed to constructor if not NULL.
 */

Boolean MultiLevel::displayDialog (TEXT *filename, STS &sts)
    {
    if (parse_error && !filename)
        {
        sts.error (STS_ERROR, "Previous error when parsing description file");
        return False;
        }
    else
        parse_error = False;

    if (!shell)
        createDialog();

    if (filename)
        {
        if (!description_file[0])   // no previous file seen
            {
            parse (filename, sts);
            if (!sts.ok())
                {
                parse_error = True;
                return False;
                }
            strcpy (description_file, filename);
            if (!title_given)
                {
                XmStringFree (dialogLabel);
                dialogLabel = XmStringCreateLocalized (filename);
                XtVaSetValues (selection_box, XmNdialogTitle, dialogLabel, NULL);
                }
            }
        else  // filename passed to constructor or here previously
            {
            if (strcmp (filename, description_file) != 0 ||
                reparse_always) // filename changed
                {
                reparse (filename, sts);
                if (!sts.ok())
                    {
                    parse_error = True;
                    return False;
                    }
                else  // new file successfully parsed
                    {
                    strcpy (description_file, filename);
                    if (!title_given)
                        {
                        XmStringFree (dialogLabel);
                        dialogLabel = XmStringCreateLocalized (filename);
                        XtVaSetValues (selection_box,
                                       XmNdialogTitle, dialogLabel, NULL);
                        }
                    }  // new file successfully parsed
                }  // if filename changed
            }  // filename passed to constructor or here previously
        }  // file name passed here

    else // no file name argument here
        {
        if (!description_file[0])  // no file name passed to constructor either
            {                      // or else file could not be parsed
            sts.error (STS_ERROR, "No valid description file given");
            return False;
            }
        }

    if (is_flat())
        XtVaSetValues (selection_box, XmNselectionLabelString,  flatTextLabel, NULL);
    else
        XtVaSetValues (selection_box, XmNselectionLabelString,  textLabel, NULL);

    top();

    displayLevel ();
    XmProcessTraversal(getList(), XmTRAVERSE_CURRENT);

    XtManageChild (selection_box);
    XtPopup (XtParent (selection_box), XtGrabNone);
    return True;
    }

/*-h-   Boolean hideDialog ()
 *
 *  Pops down the multilevel dialog. Returns False if no dialog to hide.
 */

Boolean MultiLevel::hideDialog()
    {
    if (!shell)
        return False;

    XtUnmanageChild(selection_box);

    return True;
    }

/*-h-   VOID callNotifierByNumber (number)
 *      INT number  -- position in list of dialog selection
 *
 *  Calls the notifier function by identifying the dialog selection by its
 *  position number as opposed to the selected string which is how
 *  the function callNotifier (an inline) works. The caller has corrected for
 *  the fact the XmList numbers selections starting at 1 while MTREE numbers
 *  children starting at 0.
 */

VOID MultiLevel::callNotifierByNumber (INT number)
    {
    TEXT *choice = nth_name (number);
    if (choice)
        callNotifier (choice);
    }


/*
 * LTXun18642 -phu
 * setOkButtonLabel: set the label of OkButton according to
 *                   the file selected
 * index:            the indexth of the file selected
 */
VOID MultiLevel::setOkButtonLabel(INT index)
    {
    BOOL leaf_node = is_leaf_node(index);
    if ((leaf_node || is_bottom()) && !is_flat())
        XtVaSetValues (selection_box, XmNokLabelString, bottomLevelokString, NULL);
    else if (is_flat())
        XtVaSetValues (selection_box, XmNokLabelString, defaultOkLabel, NULL);
    else
        XtVaSetValues (selection_box, XmNokLabelString, okLabel, NULL);
    }



