// this file contains enVision-Motif utility functions for the tools.
// started 1-5-93 VG
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 99-08-06  JHJ       LTXun04604: Changed to clear the object finder text
//                       field when it is mapped.
// 05/13/2004 VG       86643 All envision tools changed to handle errors locally
//
// 09/21/2010 MKS     Added module Id for IMA mode.
#include "include/PrivacyEnum.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include <pwd.h>
#include <unistd.h>
#include <Xm/Text.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/ToggleB.h>
#include <Xm/TextF.h>
#include <Xm/DialogS.h>
#include <Xm/RowColumn.h>
#include <Xm/PanedW.h>
#ifndef Spreadsheet_H
#include <spreadsheet.hxx>
#include <enVaccessLib.hxx>
#endif
#include <vector>
#include <string>
using namespace std;

// safe callback to assign to cancel callbacks for (file)selection dialogs 9-30-93 VG
static void evm_dialog_cancel_callback (Widget widget, XtPointer, XtPointer)
{
   XtUnmanageChild ( widget );
}

std::string GetPrivacyItemName(XmString& item)
{
    XmStringContext context;
    XmStringInitContext(&context, item);
    unsigned int length;
    XtPointer value;
    XmStringComponentType type;
    std::string name;
    do 
    {
        type = XmStringGetNextTriple(context, &length, &value);
        char* string = (char*)value;
        if (type == XmSTRING_COMPONENT_TEXT)
            name = (string ?: "");
        XtFree(string);
    } while (type != XmSTRING_COMPONENT_END);

    return name;
}

void PrivacyListCallback (Widget widget, XtPointer client_data,
                                XmListCallbackStruct *callback)
{
    Widget selection_dialog = reinterpret_cast<Widget>(client_data);
    Widget listWidget =  XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST);
    Widget textWidget = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_TEXT);
    XmString item = callback->item;
    XmTextSetString(textWidget, const_cast<char*>(GetPrivacyItemName(item).c_str()));

	if(callback->reason == XmCR_DEFAULT_ACTION)
	 {
         XmPushButtonCallbackStruct pbcb;
         pbcb.reason = XmCR_ACTIVATE;
         pbcb.event = callback->event;
         pbcb.click_count = 1;
         Widget OkButton = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_OK_BUTTON);
         XtCallCallbacks (OkButton, XmNactivateCallback, &pbcb);
	 }
}

// build object list with privacy
void BuildPrivacyObjectList(Widget& object_names, ev_type type, vector<BaseSymbol*> *objVec = nullptr)
{
    XmListDeleteAllItems(object_names); // just clear it out, no items

    int numSymbols = 0;
    vector<BaseSymbol *> symbols;
    if (objVec)
        symbols = *objVec;
    else
    {
        SharedMemory::lock shmLock; // get semaphore
        symbols = EV_GetObjectPtrVector(type, nullptr, FALSE, nullptr);
    }

    if (!symbols.empty())
    {
        XmStringTable stringTable = new XmString[symbols.size()]; // create container
        for (auto symbol : symbols) {
            if (symbol && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(symbol))
            {
                const char *displayName = symbol->GetDisplayName();
                stgcore::Privacy privacy = symbol->GetDerivedPrivacy();
                // wchar_t *wcs = L"\u0342\u0233\u0224";
                // XmString priv = XmStringComponentCreate(XmSTRING_COMPONENT_WIDECHAR_TEXT, 3, (XtPointer)L"\u0342\u0233\u0224");
                // XmString priv = XmStringCreateLtoR(L"\u0342\u0233\u0224", "UTF-8");
                // unsigned char symbol[] = { 0xE2, 0x9B, 0x94 }; 
                // unsigned char symbol[] = "⛔";
                // unsigned char symbol[] = "Ա";
                // unsigned char symbol[] = { 0xD4, 0xB1 };
                const char* symbol = (privacy == stgcore::Privacy::Private) ? "(P)" : "";
                // unsigned char symbol[] = { 0xD4, 0xB0 };
                    //XmString priv = XmStringCreate((char*)symbol, const_cast<char*>("UTF-8"));
                XmString priv = XmStringGenerate((char*)symbol, NULL, XmMULTIBYTE_TEXT, NULL);
                XmString tab = XmStringComponentCreate(XmSTRING_COMPONENT_TAB, 0, (XtPointer)NULL);
                XmString name = XmStringGenerate ((XtPointer)displayName,  const_cast<char*>("MyBold"),
                                        XmCHARSET_TEXT, const_cast<char*>("NAME"));
                XmString tmp = XmStringConcatAndFree (priv, tab);
                stringTable[numSymbols++] = XmStringConcatAndFree (tmp, name);
            }
        }
        // send it to list widget
        XmListAddItems(object_names, stringTable, numSymbols, 0);
        for (int i = 0; i < numSymbols; ++i)
            XmStringFree(stringTable[i]);
        delete[] stringTable;
    }
}

// This callback is used for a spawned object finder. It automatically fills the
// offending selection dialog box with a sorted list of valid enVision objects
static void enVision_object_map(Widget selection_dialog, XtPointer client_data,
                                XmAnyCallbackStruct *) {
  Widget object_names = None; // Widget ID in selection box dialog
  unsigned evtyperaw = reinterpret_cast<uintptr_t>(client_data);
  ev_type which_evtype = (static_cast<ev_type>(evtyperaw)); // ev_type passed from enVision_object_list()

                                  // get list widget from selection dialog box
  object_names = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_LIST);
  BuildPrivacyObjectList(object_names, which_evtype);
}

// reverted 83583 03-23-2004 MEM
Widget enVision_object_list (Widget selection_dialog, Widget parent,
                             ev_type which_evtype, XtCallbackProc ok_callback,
                             const char *list_name, const char * dlog_name)
{
    char * set_dialog_title = NULL; // 88916 b/c linux xserver can't find it

    static ev_type last_evtype =  EV_NOTHING;
    if ( selection_dialog == NULL ) // create selection box if not initialized,
    {                               // otherwise just show it.
        int dlog_len = dlog_name?strlen(dlog_name)+10 :strlen("enVisionObjectDialog")+10;
        char * name = new char [dlog_len];
        memset(name, 0, dlog_len);
        sprintf(name, "%s", dlog_name?dlog_name:"enVisionObjectDialog");

        // create selection dialog
        selection_dialog = XmCreateSelectionDialog( parent, name, NULL,0 );
        delete [] name;
        name = NULL;

        if ( ok_callback )
            XtAddCallback ( selection_dialog, XmNokCallback, (XtCallbackProc)ok_callback, NULL );
        XtAddCallback ( selection_dialog, XmNcancelCallback,
                        (XtCallbackProc)evm_dialog_cancel_callback, NULL );  // added 9-30-93 VG
        // dump these, we dont want to look at them!
        XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_HELP_BUTTON ));
        XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog,
                                                   XmDIALOG_APPLY_BUTTON ));
        if( list_name != NULL && strlen(list_name) && list_name[0] )
        {
            XmString tmpstr = XmStringCreateSimple( (char*)list_name );
            XtVaSetValues(selection_dialog,XmNlistLabelString,tmpstr,NULL);
            XmStringFree(tmpstr);
        }

    }
    XtRemoveCallback( selection_dialog, XmNmapCallback,
                        (XtCallbackProc)enVision_object_map, (XtPointer)last_evtype );
    XtAddCallback ( selection_dialog, XmNmapCallback,
                        (XtCallbackProc)enVision_object_map, (XtPointer)which_evtype );
    Widget listWidget =  XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST);
    Widget textWidget = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_TEXT);
    // Replace the default callbacks for the list widget so that we can remove the privacy icon
    // before we return it to the caller.
    XtRemoveAllCallbacks( listWidget, XmNbrowseSelectionCallback );
    XtRemoveAllCallbacks( listWidget, XmNdefaultActionCallback );
    XtAddCallback ( listWidget, XmNbrowseSelectionCallback, (XtCallbackProc)PrivacyListCallback, (XtPointer)selection_dialog);
    XtAddCallback ( listWidget, XmNdefaultActionCallback, (XtCallbackProc)PrivacyListCallback, (XtPointer)selection_dialog);
    last_evtype = which_evtype;

    XtManageChild ( selection_dialog );  // make the selection dialog box show up.

    // now, make sure that we have a title for this diddy.. reuse the dialog title
    // this is so that linux xserver will pick up the name
    XmString theTitle = NULL;
    XtVaGetValues(selection_dialog, XmNdialogTitle, &theTitle, NULL);
    char * title = NULL;
    if (theTitle && !XmStringEmpty(theTitle))
    {
        XmStringGetLtoR(theTitle, XmSTRING_DEFAULT_CHARSET, &title);
        if (title)
        {
            XStoreName(XtDisplay(selection_dialog), XtWindow(selection_dialog),title);
            XtFree( title );
        }
    }
    if (theTitle) XmStringFree(theTitle);
    return ( selection_dialog );   // added return of selection box widget 9-30-93 VG
}


// this function generates the string that is to go into an applications
// window title string area at the top of the tool.  program_string is
// the name of the calling application.
// "correct" format is ... ( as per EV_SetToolTitle() in utility.cxx )
//
//  program name
//  test program number
//  .
//  site number
//  test program name
//  tcid number
//  :
//  user name
//  tester name ( host )
//
char *generate_title_string ( const char *program_string, ev_SiteNumber SiteID )
{
    static char tool_header[512] = "";
    char ProgNumber[42] = "";
    char UserId[64] = "";
    char Host[64] = "";
    char SiteIDString[64] = "";
    char ProgName[33] = "";

    if (( EV_CURTP != NULL) && ( EV_CURTP->GetProgName() != NULL))
        strncpy( ProgName, EV_CURTP->GetProgName(), 32 );
    ProgName[31] = '\0';

    snprintf( ProgNumber, sizeof(ProgNumber), "%d", EV_CURTP->GetProgNumber() );

    snprintf ( UserId, sizeof(UserId), "%s", EV_NS(tr_sp->tester_name) );
    // free( (char *)pw ); -- not a malloc'd
    snprintf ( Host, sizeof(Host), "%s", EV_NS(tr_sp->tshost) ); // 8-4-93 VG
    if ( SiteID == ev_NoSite ) sprintf( SiteIDString, "None" );
    else if ( SiteID == ev_DisplayableSite ) sprintf( SiteIDString, "Any" );
    else sprintf( SiteIDString, "%d", (int)SiteID );

    sprintf ( tool_header, "%s %s.%s:%s :%d:%s:%s head %d",
              EV_NS(program_string),
              EV_NS(ProgNumber),
              EV_NS(SiteIDString),
	      EV_NS(ProgName),
              tr_sp->tcid,
              EV_NS(UserId),
              EV_NS(Host), tr_sp->test_head+1 );

    return ( tool_header );
}

//////////////////////////////////////////////////////////////////////////////
// This function will load the tool name and target into the MWM title bar
// moved ( and fixed ) from utility.cxx 7-16-96 VG
//////////////////////////////////////////////////////////////////////////////

void EV_SetToolTitle (   signed int window,
                         Display *display,
                         const char *prog_name,
                         const char *tester_name,
                         int tcid_number,
                         int test_number,
                         ev_SiteNumber SiteID  )
{
    char *title_bar = NULL;
    char th_str [20] = "";
    char tool_str [60] = "";
    char tcid_str [60] = "";
    char tnum_str [60] = "";
    char SiteIDString[64] = "";  // multisite work 11-9-94 VG
    int l0=0, l1=0, l2=0, l3=0, l4=0, l5 = 0, fat = 20;

    TR_DEBUG0 (UI_SUPPORT,BIT_0,0,"ENTER EV_SetToolTitle()");

    if( SiteID == ev_NoSite ) sprintf( SiteIDString, "None" );
       else if ( SiteID == ev_DisplayableSite ) sprintf( SiteIDString, "Any" );
          else if ( SiteID == ev_AllSites ) sprintf( SiteIDString, "All" );
	    else sprintf( SiteIDString,"%d",(int)SiteID );

     snprintf ( tool_str, sizeof(tool_str), "%s %d.", EV_NS(prog_name), test_number );
     snprintf ( tcid_str, sizeof(tcid_str), "%d:%s",  tcid_number,  EV_NS(tr_sp->tester_name));

//     free( (char *)pw );  pw is not malloc'd

     {
       SharedMemory::lock shmLock;
       tcid_str[59] = '\0';
       if ( ( EV_CURTP != NULL ) && ( EV_CURTP->GetProgName() != NULL ) )
	   {
		   char tmp[32];
		   strncpy( tmp, EV_CURTP->GetProgName(), 32 );
		   tmp[31] = '\0';
		   sprintf ( tnum_str, "%s ", EV_NS(tmp) );
	   }
       else sprintf(tnum_str, "%d",test_number);

	   if (tr_sp != NULL)
	   {
		   // MSeetharaman: Add module number to titlebar when in IMA mode
		   if (tr_sp->InMIMAMode() == true)
		   {
			  // Not an IMA host - we have to show which module the tool belongs to
			  sprintf (th_str, "module %d", tr_sp->GetIMAModuleNum() );
		   }
		   else
		   {
			  //  removing the "head" beign displayed on the title bar
			  //  old code
			  //  sprintf(th_str, " head %d", tr_sp->test_head+1 );
		   }
	   }

     }
     l0 = strlen ( tool_str );
     l1 = strlen ( tester_name );
     l2 = strlen ( tcid_str );
     l3 = strlen ( tnum_str );
     l4 = strlen ( SiteIDString );
     l5 = strlen ( th_str );

     title_bar = (char*) malloc ( sizeof ( char ) * (l0+l1+l2+l3+l4+l5+7+fat) );
     if ( title_bar )
     {
        sprintf (title_bar,"%s%s:%s:%s:%s:%s", EV_NS(tool_str), EV_NS(SiteIDString),
           EV_NS(tnum_str), EV_NS(tcid_str), EV_NS(tester_name), EV_NS(th_str) );
        TR_DEBUG1 (UI_SUPPORT,BIT_0,0," EV_SetToolTitle() = %s", title_bar);
        XStoreName ( display, window, title_bar);
        free ( title_bar );
     }
     else XStoreName ( display, window, "enVision" );
     TR_DEBUG0 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolTitle()");
}

// LTXun07512 Need head information in tool icons and titles
void EV_SetIconTitle(Widget widget, const char *prog_name, int tcid_number, int test_number )
{
   char title[512];
   char htitle[256];
   TR_DEBUG0( UI_SUPPORT, BIT_0,0,"Enter EV_SetIconTitle()");
   if ( tr_sp->test_head == 1 )
     {
       sprintf ( htitle, "%s", EV_NS(prog_name) );
       int len = strlen (EV_NS(prog_name));
       if ( len > 0 )
	 {
	   for ( int nn=0; nn<len; nn++ ) // convert head 2 names to all caps.
	     {
	       htitle[nn] = toupper ( htitle[nn] );
	     }
	 }
     }
   else sprintf ( htitle, "%s", EV_NS(prog_name) );
   sprintf(title,"%s %d:%d head %d", htitle, test_number, tcid_number, tr_sp->test_head+1 );
   if ( widget )
     XtVaSetValues(widget, XmNiconName, title, NULL);
   TR_DEBUG0( UI_SUPPORT,BIT_0,0,"End EV_SetIconTitle()");
}

/////////////////////////////////////////////////////////////////////
// This function will find the Tool Icon bitmap and tell X about it
// This function should be used by tools that don`t use
// GCM objects, i.e. PatternTool, moved from utility.cxx 7-15-96 VG
/////////////////////////////////////////////////////////////////////

Stipple *EV_SetToolIcon ( signed int window,
                          Display *display,
                          const char *bitmap_file,
                          int tool_name)
{
   XWMHints wmhints = { 0, FALSE, 0, 0 /*Pixmap*/, 0, 0, 0/*Window*/, 0/*Pixmap*/, 0 };
     Stipple *bitmap = NULL;
     TR_DEBUG4 (UI_SUPPORT,BIT_0,0,
	"ENTER EV_SetToolIcon: window = %d, display = %d,bitmap_file = %s,tool_name = %d",
	    window, display, bitmap_file, tool_name);
     bitmap = new Stipple ( bitmap_file, display, window );
     if (bitmap != NULL)
     {
    	 if (bitmap->stipple_pixmap != 0)
	 {
      	      wmhints.flags = IconPixmapHint;
      	      wmhints.icon_pixmap = bitmap->stipple_pixmap;
      	      XSetWMHints( display, window, &wmhints );
	      TR_DEBUG1 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolIcon: return bitmap = %x",bitmap);
	      return (bitmap);
   	  }
	 else // failed
	  {
	      delete bitmap;
	      bitmap = NULL;
	      // the consumer will now have to check the returned value for NULL, instead of
              // blindly using the value, assuming it succeeded.  5/13/2004 VG, 86643
	      //    tr_error_handler( ADVISORY, statement_id(tool_name),TR,"ICONBM",0,__FILE__,__LINE__,EV_NS(bitmap_file));
	      TR_DEBUG1 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolIcon: return bitmap = %x",bitmap);
	      return (bitmap);
	  }
     }
     // tr_error_handler(ADVISORY,statement_id(tool_name),TR,"ICONBM",0,__FILE__,__LINE__,EV_NS(bitmap_file));
     TR_DEBUG1 (UI_SUPPORT,BIT_0,0,"EXIT EV_SetToolIcon: return bitmap = %x",bitmap);
     return (bitmap);
}

Pixmap EV_SetToolXpmIcon( Widget displayWindow,const char *bitmap_file)
{
  Pixel bg = 0, fg = 0, parent_bg = 0, yellow_bg = 0;
  Arg wargs[20];           memset( wargs, 0, sizeof( wargs ));
  int argcnt=0;
  Pixmap pmap = None;
  if(displayWindow == NULL || bitmap_file == NULL){return pmap;}
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"Enter EV_SetToolXpmIcon()");

  XWMHints wmhints = { 0, FALSE, 0, 0 /*Pixmap*/, 0, 0, 0/*Window*/, 0/*Pixmap*/, 0 };
  const char *real_disk_file = tr_find_file ( getenv ( "BITMAP_PATH" ), bitmap_file );
  if (real_disk_file != NULL)
  {
     XtVaGetValues ( displayWindow, XmNbackground, &bg, XmNforeground, &fg, NULL );
     pmap = XmGetPixmap ( XtScreen(displayWindow), (char*)real_disk_file, fg, bg );
     XSync(XtDisplay(displayWindow), False);

     if (pmap != None)
	   {
        wmhints.flags = IconPixmapHint;
        wmhints.icon_pixmap = pmap;
        XSetWMHints( XtDisplay(displayWindow), XtWindow(displayWindow), &wmhints );
   	 }
  }
  TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"ot: End set_pixmap_button()");
  return pmap;
}

// This routine creates and installs a bitmap into a label ( or pushbutton ) from
// just a filename specification and label widget reference. It returns the allocated
// pixmap so YOU can dealloc it later. 7-30-93 VG, for use with builderXcessory.
Pixmap install_label_pixmap ( const char *file_name, Widget label )
{
    Pixel backcolor = 0, forecolor = 1;
    Pixmap pixmap = None;
    const char *bitmap_file = NULL;
    if ( file_name && label )
    {
        bitmap_file = tr_find_file( getenv("BITMAP_PATH"), file_name );
        if ( bitmap_file )
        {
            XtVaGetValues ( label, XmNbackground, &backcolor, XmNforeground, &forecolor, NULL );
            pixmap = XmGetPixmap ( XtScreen (label), (char*)bitmap_file, forecolor, backcolor );
            XtVaSetValues ( label, XmNlabelType, XmPIXMAP, XmNlabelPixmap, pixmap, NULL );
        }
    }
    return ( pixmap );
}


static void (*evm_search_proc)( Widget fs,
                                XmFileSelectionBoxCallbackStruct *cbs,
                                XmFileSelectionBoxCallbackStruct *cbs1 );

// this is the top level function that application programs should
// call to create a file selection box.  The added features are
// environment variable expansion.
Widget
enVision_FileSelectionDialog(Widget parent, const char *program_name)
{
    Widget fsbDialog = NULL;
    Arg args[1] = { { NULL, 0 } };
    XmString xmstr[1] = { NULL };
    char buf[128] = "";
    sprintf(buf,"%s File Selector",EV_NS(program_name));
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, "enVision_FileSelectionDialog (%s)", program_name );

    XtSetArg( args[0], XmNdialogTitle, ( xmstr[0]=XmStringCreateLtoR(
        buf, XmSTRING_DEFAULT_CHARSET ) ) );
    fsbDialog = XmCreateFileSelectionDialog(parent, (String)"enVisionFileDialog", args, 1);
    XtVaGetValues(fsbDialog, XmNqualifySearchDataProc, &evm_search_proc, NULL);
    XtVaSetValues(fsbDialog, XmNqualifySearchDataProc, evm_do_dirsearch, NULL);
    XtUnmanageChild(XmSelectionBoxGetChild(fsbDialog, XmDIALOG_HELP_BUTTON));
    XmStringFree( xmstr[0] );
    return(fsbDialog);
}

Widget
enVision_DirSelectionDialog(Widget parent, const char *program_name)
{
    Widget fsbDialog = NULL;
    Arg args[5] = { { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 } };
    char buf[128] = "";
    sprintf(buf,"%s Directory Selector",EV_NS(program_name));
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, "enVision_DirSelectionDialog (%s)", program_name );

    XmString xmstr[3] = { XmStringCreateLtoR( buf, XmSTRING_DEFAULT_CHARSET ),
                          XmStringCreateLtoR( (char *)"Select Directory:",
                                              XmSTRING_DEFAULT_CHARSET ),
    			  XmStringCreateLtoR( (char *)"Enter Directory:", XmSTRING_DEFAULT_CHARSET) };

    XtSetArg( args[0], XmNdialogTitle, xmstr[0] );
    XtSetArg( args[1], XmNfileTypeMask, XmFILE_DIRECTORY);
    XtSetArg( args[2], XmNfileListLabelString, xmstr[1] );
    XtSetArg( args[3], XmNselectionLabelString, xmstr[2] );
    fsbDialog = XmCreateFileSelectionDialog(parent, (String)"enVisionDirDialog", args, 4);
    XtVaGetValues(fsbDialog, XmNqualifySearchDataProc, &evm_search_proc, NULL);
    XtVaSetValues(fsbDialog, XmNqualifySearchDataProc, evm_do_dirsearch, NULL);
    XtUnmanageChild(XmSelectionBoxGetChild(fsbDialog, XmDIALOG_HELP_BUTTON));
    XmStringFree( xmstr[0] );
    XmStringFree( xmstr[1] );
    XmStringFree( xmstr[2] );
    return(fsbDialog);
}


// this function checks to see if the filter has a '$' in it and
// if so passes it off to a function for evaluation.  The evaluated
// expression is then passed off to the default file selection box
// directory procedure.
void
evm_do_dirsearch(Widget fs, XmFileSelectionBoxCallbackStruct *cbs,
                 XmFileSelectionBoxCallbackStruct *cbs1)
{
    char *name = NULL;
    char *new_name = NULL;
    XmString val = NULL;
    char buf[1024] = "";
    Boolean string_OK = FALSE;
    int mode = 0;

    if ( cbs->dir_length == 0 ) {
       string_OK = XmStringGetLtoR(cbs->mask, XmSTRING_DEFAULT_CHARSET, &name);
       mode = 0;
    }
    else {
       string_OK = XmStringGetLtoR(cbs->dir, XmSTRING_DEFAULT_CHARSET, &name);
       mode = 1;
    }

    if ( string_OK )
    {
        TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_do_dirsearch (%s)", name);
        if ( evm_need_to_evaluate(name) )
        {
            new_name = evm_evaluate(name);
            sprintf( buf, new_name );
            if (buf[strlen(buf)-1] != '/')
            {
                strcat(buf,"/");
            }
            val = XmStringCreateSimple(buf); // this xmstring is not freed.
            cbs->dir = val;
            cbs->dir_length = strlen(buf);
            if ( mode == 0 ) {
               cbs->mask = val;
               cbs->mask_length = strlen(buf);
            }
        }
        XtFree( name );
    }
    (evm_search_proc)(fs, cbs, cbs1);
}


// New service that the envision tools can call to see if the string
// passed in is a valid parameter name before calling the spec finder.
// In an effort to make the tools take ownership for their own actions,
// tr_errors are being removed from the tools, and are handled in the
// status area for issues that do not require user interaction, the
// embedded tr_error in spawn_spec_param() is of this varity. 86643
int evm_is_spec_param( const char *param_name )
{
  if ( param_name != NULL )
    {
     if (strlen(param_name) < OBJECT_NAME_LENGTH-1)
     {
       char param_buff[OBJECT_NAME_LENGTH];
       memset(param_buff ,0 , OBJECT_NAME_LENGTH);
       strcpy(param_buff ,param_name);
       char* l;
       char *field1 = strtok_r(param_buff , ".", &l);
       if (field1)
       {
         EVO_Parameter *parm_ptr = NULL;
	 SharedMemory::lock shmLock;
	 parm_ptr = (EVO_Parameter *)TR_FindSymbol (field1, EV_PARAM );
	 if ( parm_ptr != NULL ) // is a real-ish param
	     return True;
       }
      }
    }
  // problem with the name... won't spawn spectool
  return False;
}


// A general purpose function to spawn SpecTool with a specific parameter context.
// The "user_comm" object pointer is passed in NULL the first time, then this
// function creates and initializes it. This also requires that tool_window be
// valid for the 1st invocation, usally set to WindowID. Then pass in a parameter
// name, and it is passes all the qualifications, the SpecTool will come up.
// 9-29-93 VG
EV_Comm *spawn_spec_param
(
    EV_Comm *user_comm,  // comm from the application. created if NULL
    Window tool_window,  // tool window id, needed for comm creation only.
    const char *param_name     // the parameter tha will be shown 1st in the spectool
    )
{
    EVO_Parameter *parm_ptr = NULL;  // pointer to named parameter
    EVO_Spec *spec_ptr = NULL;   // pointer to parameter's spec object
    int wheres_waldo = 0;        // "native" index of the param in the spec
    char param_buff[OBJECT_NAME_LENGTH];
    char *field1;
    memset(param_buff ,0 ,OBJECT_NAME_LENGTH);
    strcpy(param_buff ,param_name);

    SharedMemory::lock shmLock;    // hold down the fort

    if ( user_comm == NULL )  // comm object, if not created, create it
    {
      EV_Comm_Container *commholder = EV_CURTP->GetCommContainer();
      if (commholder) // 88214 9-22-04 VG
	{
	  EV_Comm *paren = commholder->lookup_comm ( tool_window );
	  user_comm = commholder->alloc_comm ( paren, tool_window, EVC_spec );  // new comm object
	  // tell it who to spawn
	}
    }                       // changed to enum instead of name, 10-19-94 VG
    char* l;
    field1 = strtok_r(param_buff , ".", &l);
    if(field1)
	parm_ptr = (EVO_Parameter *)TR_FindSymbol ( field1 , EV_PARAM ); // look up param
    if ( parm_ptr != NULL )   // is a real param
    {
        spec_ptr = (EVO_Spec *)parm_ptr->GetParentSpec (); // get containing spec
        if ( spec_ptr != NULL )     // this really had better be non-NULL
            if ( spec_ptr->FindParameterIndex ( parm_ptr ) >= 0 ) // find "native" index
                wheres_waldo = spec_ptr->FindParameterIndex ( parm_ptr ); // and capture
    }
    else  // param name problem, wont spawn spectool
    {
        char str1[320] = "";
        sprintf ( str1, "%s was not found in any Spec sheet.", EV_NS(param_name) );
        tr_error_handler (CONTINUE, UI_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                          str1,
                          "It may not be a parameter, SpecTool will not be spawned." );
    }
    if ( parm_ptr && user_comm ) // spawn spectool if valid spec and mask
    {
        int examine_return = 0;
        user_comm->set_uif1 ( wheres_waldo ); // set index to scroll to in spectool
        examine_return = user_comm->examine_object ( parm_ptr );
        user_comm->set_uif2 ( examine_return ); // send back examine results
        // ideally, the parent tool should change it's cursor to a watch here, but
        // since it is an embedded function without any attachments to the application,
      // its kinda hard to do, but it will be passed back via comm object anyway.
    }
    return ( user_comm ); // return comm object to user, so cursor can be changed.
}

// This function takes a bx generated selection dialog and adds the enVisionObjectFinder
// behavior to it. It is recommended that you dont specify the map callback in bx, because
// that is the one thing that make the object finder work properly. You can specify the
// OK callback either in this function OR in bx. If you want bx to assign the OK callback,
// set this functions parameter to NULL. This function adds map and cancel callbacks, so
// you shouldnt. It also removes the help and apply buttons. It should be called after the
// UI is initialized, in enVisionInit() or similiar function. Otherwise, (Un)Manage it the
// way you normally would with a bx gen-ed dialog box. If you accidently assign another OK,
// Cancel or map callback with bx, all that will happen is that it will call that callback
// in addition to the one  that got assigned internally, though the order is not guarenteed
// by Xt. 9-30-93 VG
void morph_bx_selection_dialog ( Widget selection_dialog, ev_type which_evtype,
                                 XtCallbackProc ok_callback )
{
    if ( selection_dialog  )
   {
      if ( ok_callback )
         XtAddCallback ( selection_dialog, XmNokCallback, (XtCallbackProc)ok_callback, NULL );
      XtAddCallback ( selection_dialog, XmNcancelCallback,
                       (XtCallbackProc)evm_dialog_cancel_callback, NULL );
      XtAddCallback ( selection_dialog, XmNmapCallback,
                       (XtCallbackProc)enVision_object_map, (XtPointer)which_evtype );
      XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_APPLY_BUTTON ));
   }
}


// This function takes a bx generated selection dialog and adds the enVision_FileSelection
// behavior to it. It assigns a cancel callback and also removes the help button.
// 9-30-93 VG
void morph_bx_file_selection ( Widget file_selection_dialog, XtCallbackProc ok_callback )
{
  if ( file_selection_dialog )
  {
     XtVaGetValues( file_selection_dialog, XmNqualifySearchDataProc, &evm_search_proc, NULL);
     XtVaSetValues( file_selection_dialog, XmNqualifySearchDataProc, evm_do_dirsearch, NULL);
     XtUnmanageChild(XmSelectionBoxGetChild(file_selection_dialog, XmDIALOG_HELP_BUTTON));
     if ( ok_callback )
       XtAddCallback ( file_selection_dialog, XmNokCallback, (XtCallbackProc)ok_callback, NULL );
     XtAddCallback ( file_selection_dialog, XmNcancelCallback,
        (XtCallbackProc)evm_dialog_cancel_callback, NULL );  // like, unmanage...
  }
}

// Usage for enVision_pin_finder() widget...
// Widget pin_finder;
//
// pin_finder = enVision_pin_finder( parent_widget, pin_finder, "A0+A1",
//		   (XtCallbackProc) findpingroup_callback );
namespace
{

Widget toggleLockToSiteButton, siteRadioBox;
// Widget toggleCompositeSiteButton;
Widget toggleDisplayActiveSiteButton;
Widget siteLabel, siteTextField, siteForm;
}
const ev_SiteNumber enVision_get_site( Widget )
{
    ev_SiteNumber siteNumber = ev_NoSite;
    char *instring = NULL;

    if((toggleLockToSiteButton != NULL) &&
    ( XmToggleButtonGetState( toggleLockToSiteButton ) ))  // find out which child toggle is set
    {
        siteNumber = ev_DisplayableSite;
        instring = XmTextGetString( siteTextField );
        if( instring != NULL && *instring != 0 )
        {
           siteNumber = (ev_SiteNumber) atoi(instring); // get the site number from the text field
	   ev_SiteInfo duh =  EV_CURTP->GetLoadedSites();
           if(!ValidSite(siteNumber) || siteNumber > duh.GetMaxSite () )
	     {  // LTXtr12688 Selecting an illegal site for viewing causes the test tool to die.
//               siteNumber = ev_NoSite; // force to this if invalid number...
               siteNumber = 1; // force to a valid number, especially if you arent going to handle it down stream!!! 2-13-95 VG
               tr_error_handler ( ADVISORY, UI_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                   instring, "Can not be used as a valid site number, setting site 1." );
           }
        }
//       }else if (XmToggleButtonGetState( toggleCompositeSiteButton)){
//              siteNumber = ev_AllSites;
     }
     else if (XmToggleButtonGetState(toggleDisplayActiveSiteButton))
     {
///        siteNumber = ev_DisplayableSite; // this isnt useful either 2-13-95 VG
           SharedMemory::lock shmLock;
           siteNumber = EV_CURTP->GetDisplayableSite();
     }
     if ( instring ) XtFree ( (char*)instring ); // thanks for cleaning up...
     return siteNumber;
}

Boolean
enVision_site_locked()
{
    if( toggleLockToSiteButton != NULL )
	{
    if( XmToggleButtonGetState( toggleLockToSiteButton ) )
	{
		return True;
	}
	}
	return False;
}

// create/invoke a little window to aid selection of a Site
Widget enVision_site_dialog( Widget selection_dialog, Widget parent,
                          XtCallbackProc ok_callback, ev_SiteNumber inSite )
{
    if ( selection_dialog == NULL ) // create selection box if not initialized,
    {                               // otherwise just show it.
       Arg args[32] = { { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 },
                        { NULL, 0 }, { NULL, 0 }, { NULL, 0 }, { NULL, 0 } };
        Cardinal argcnt = 0;

        XtInitializeWidgetClass(xmDialogShellWidgetClass);  // create selection dialog
        argcnt = 0;
        // XtSetArg(args[argcnt], XmNx, 84); argcnt++;
        // XtSetArg(args[argcnt], XmNy, 84); argcnt++;
        // XtSetArg(args[argcnt], XmNwidth, 214); argcnt++;
        // XtSetArg(args[argcnt], XmNheight, 140); argcnt++;
        Widget localW  = XtCreatePopupShell("newBox",xmDialogShellWidgetClass, parent,args,argcnt);

        XtInitializeWidgetClass(xmSelectionBoxWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt],XmNdialogType, XmDIALOG_PROMPT); argcnt++;
        // XtSetArg(args[argcnt], XmNx, 0); argcnt++;
        // XtSetArg(args[argcnt], XmNy, 0); argcnt++;
        // XtSetArg(args[argcnt], XmNwidth, 214); argcnt++;
        // XtSetArg(args[argcnt], XmNheight, 140); argcnt++;
        selection_dialog = XtCreateWidget("enVisionSiteDialog",xmSelectionBoxWidgetClass,localW,
                                            args,argcnt);

//       selection_dialog = XmCreateSelectionDialog( parent, "enVisionSiteDialog", NULL, 0 );
//       XtUnmanageChild(XmSelectionBoxGetChild(selection_dialog, XmDIALOG_LIST));
//       XtUnmanageChild(XmSelectionBoxGetChild(selection_dialog, XmDIALOG_LIST_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(selection_dialog, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(selection_dialog, XmDIALOG_PROMPT_LABEL));

        XtInitializeWidgetClass(xmFormWidgetClass);   // add a form inside the dialog
        argcnt = 0;
        XtSetArg(args[argcnt], XmNresizePolicy, XmRESIZE_GROW); argcnt++;
        XtSetArg(args[argcnt], XmNx, 11); argcnt++;
        XtSetArg(args[argcnt], XmNy, 11); argcnt++;
        XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM); argcnt++;
        XtSetArg(args[argcnt], XmNwidth, 450); argcnt++;
        XtSetArg(args[argcnt], XmNheight, 60); argcnt++;
        siteForm  = XtCreateWidget("siteForm", xmFormWidgetClass, selection_dialog, args, argcnt);
        XtManageChild(siteForm);

        XtInitializeWidgetClass(xmRowColumnWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt], XmNpacking, XmPACK_COLUMN); argcnt++;
        XtSetArg(args[argcnt], XmNradioAlwaysOne, True); argcnt++;
        XtSetArg(args[argcnt], XmNradioBehavior, True); argcnt++;
        XtSetArg(args[argcnt], XmNx, 0); argcnt++;
        XtSetArg(args[argcnt], XmNy, 0); argcnt++;
        XtSetArg(args[argcnt], XmNwidth, 115); argcnt++;
        XtSetArg(args[argcnt], XmNheight, 90); argcnt++;
        siteRadioBox = XtCreateWidget("siteRadioBox", xmRowColumnWidgetClass, siteForm, args, argcnt);
        XtManageChild(siteRadioBox);

        XtInitializeWidgetClass(xmToggleButtonWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt], XmNwidth, 109); argcnt++;
        XtSetArg(args[argcnt], XmNheight, 26); argcnt++;
        toggleDisplayActiveSiteButton = XtCreateWidget("toggleDisplayActiveSiteButton",
              xmToggleButtonWidgetClass,  siteRadioBox, args, argcnt);

        XtManageChild(toggleDisplayActiveSiteButton);
        
  /* remove toggleCompositeSiteButton per DVO 11/1/94mft
        XtInitializeWidgetClass(xmToggleButtonWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt], XmNwidth, 109); argcnt++;
        XtSetArg(args[argcnt], XmNheight, 26); argcnt++;
        toggleCompositeSiteButton = XtCreateWidget("toggleCompositeSiteButton",
              xmToggleButtonWidgetClass, siteRadioBox, args, argcnt);
        XtManageChild(toggleCompositeSiteButton);
  */

        XtInitializeWidgetClass(xmToggleButtonWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt], XmNwidth, 109); argcnt++;
        XtSetArg(args[argcnt], XmNheight, 26); argcnt++;
        toggleLockToSiteButton = XtCreateWidget("toggleLockToSiteButton",
              xmToggleButtonWidgetClass, siteRadioBox,  args,  argcnt);

        XtManageChild(toggleLockToSiteButton);
                
        XtInitializeWidgetClass(xmLabelWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt], XmNy, 28); argcnt++;
        XtSetArg(args[argcnt], XmNwidth, 100); argcnt++;
        XtSetArg(args[argcnt], XmNheight, 32); argcnt++;
        XtSetArg(args[argcnt], XmNleftOffset, 20); argcnt++;
        XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_WIDGET); argcnt++;
        XtSetArg(args[argcnt], XmNleftWidget, siteRadioBox); argcnt++;
        siteLabel = XtCreateWidget("siteLabel", xmLabelWidgetClass,
              siteForm, args, argcnt);
        XtManageChild(siteLabel);

        XtInitializeWidgetClass(xmTextFieldWidgetClass);
        argcnt = 0;
        XtSetArg(args[argcnt], XmNtopOffset, 0); argcnt++;
        XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET); argcnt++;
        XtSetArg(args[argcnt], XmNtopWidget, siteLabel); argcnt++;
        XtSetArg(args[argcnt], XmNleftOffset, 10); argcnt++;
        XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_WIDGET); argcnt++;
        XtSetArg(args[argcnt], XmNleftWidget, siteLabel); argcnt++;
        XtSetArg(args[argcnt],XmNwidth,100);argcnt++;
        siteTextField = XtCreateWidget("siteTextField",
           xmTextFieldWidgetClass, siteForm, args,  argcnt);
        XtManageChild(siteTextField);

        if ( ok_callback!=NULL )
            XtAddCallback ( selection_dialog, XmNokCallback, (XtCallbackProc)ok_callback, NULL );
        XtAddCallback ( selection_dialog, XmNcancelCallback,
                   (XtCallbackProc)evm_dialog_cancel_callback, NULL );

       // dump these, we dont want to look at them!
        XtUnmanageChild ( XmSelectionBoxGetChild( selection_dialog, XmDIALOG_HELP_BUTTON ));
        XtUnmanageChild ( XmSelectionBoxGetChild( selection_dialog, XmDIALOG_APPLY_BUTTON ));
   }

   XmTextRemove(siteTextField);  // first, remove any existing number in the field

   // now use the passed-in site number to initialize the popup

#ifdef NOW_FOR_SOMETHING_COMPLETELY_DIFFERENT

// removed from service 2-13-95 VG

//  if(inSite == ev_AllSites)
//  {
//     XmToggleButtonSetState(toggleCompositeSiteButton,TRUE,FALSE);
//  } else
    if ( inSite == ev_DisplayableSite )
    {
        XmToggleButtonSetState(toggleDisplayActiveSiteButton,TRUE,FALSE);
        XmToggleButtonSetState(toggleLockToSiteButton,FALSE,FALSE);
    }
    else if ( ValidSite(inSite) )
    {
        char sitenum[64] = "";
        sprintf(sitenum,"%d",(int)inSite);
        XmToggleButtonSetState(toggleLockToSiteButton,TRUE,FALSE);
        XmToggleButtonSetState(toggleDisplayActiveSiteButton,FALSE,FALSE);
        XmTextSetString(siteTextField,sitenum);   // parse the value and jam it in
   }

#endif

   if ( ValidSite(inSite) )  // do this under all circumstances ....
   {
        char sitenum[64] = "";
        sprintf(sitenum,"%d",(int)inSite);
        XmTextSetString(siteTextField,sitenum);   // parse the value and jam it in
   }

   // we do this because the user may want to set the state of this selection thru
   // Xdefaults, possibly globally. we will allow this, and yet privide a default. 2-13-95 VG

   if ( XmToggleButtonGetState(toggleLockToSiteButton )  == False  &&
        XmToggleButtonGetState(toggleDisplayActiveSiteButton ) == False  ) // neither is set...
   {
      // set one and get on with our lives....
      XmToggleButtonSetState(toggleDisplayActiveSiteButton, TRUE, FALSE); // set default
   }

   XtManageChild ( selection_dialog );  // make the selection dialog box show up.
   return ( selection_dialog );   // added return of selection box widget 9-30-93 VG
}


// The function XmProcessTraversal does not work correctly
// under Motif 1.2. I replaced it with the workaround from
// the FAQ.  -Bob

static void focusTO(void *data, XtIntervalId *) {
    XmProcessTraversal((Widget) data, XmTRAVERSE_CURRENT);
}

void
ev_ProcessTraversal( Widget w, XmTraversalDirection )
{

   XtAppAddTimeOut(XtWidgetToApplicationContext(XtParent(w)), 0, focusTO, w);

}

void move_insert_position( Widget text_widget ) // for LTXtr04961 1-26-98 VG
{                                               // Cursor inconsitance in all tools
  if (text_widget)
    {
      if ( XmIsTextField(text_widget) )
	XmTextFieldSetInsertionPosition( text_widget, XmTextFieldGetLastPosition(text_widget));
      else if ( XmIsText(text_widget) )
	XmTextSetInsertionPosition( text_widget, XmTextGetLastPosition(text_widget));
    }
}

// this function attempts to determine the widget that has the
// motif focus, and see it is can copy something to the clipboard.
void evm_copy ( Widget mainw_widget )
{
  Widget focused_w = XmGetFocusWidget ( mainw_widget );
  if ( focused_w )
    {
      if ( XmIsText(focused_w) )
	{
	  XmTextCopy (focused_w, CurrentTime);
	}
      else if ( XmIsTextField(focused_w) )
	{
	  XmTextFieldCopy (focused_w, CurrentTime);
	}
      else if ( XtIsSubclass( focused_w, spreadsheetWidgetClass)  )
	{
	  SpreadsheetInterface *loco = NULL;
	  XtVaGetValues ( focused_w, spreadsheetNinterface, &loco, NULL );
	  if (loco)
	    loco->CopyToClipboard();
	}
      else // cant copy from focused widget
	{
          // sometimes focused_w can be a gadget. While the XtDisplay in Xm/XmP.h
          // uses XtDisplayOfObject, the XtDisplay in X11/IntrinsicsP.h uses the
          // CorePart of the argument.... gadgets don't have CoreParts - KABOOM!
          // 90171 08-06-2004 MEM
	  XBell( XtDisplayOfObject(focused_w), 0);
	}
    }
}

void evm_cut( Widget mainw_widget )
{
  Widget focused_w = XmGetFocusWidget ( mainw_widget );
  if ( focused_w )
    {
      if ( XmIsText( focused_w ) )
	{
	  XmTextCut (focused_w, CurrentTime );
	}
      else if ( XmIsTextField( focused_w ) )
	{
	  XmTextFieldCut (focused_w, CurrentTime );
	}
      else if ( XtIsSubclass( focused_w, spreadsheetWidgetClass )  )
	{
	  SpreadsheetInterface *loco = NULL;
	  XtVaGetValues ( focused_w, spreadsheetNinterface, &loco, NULL );
	  if (loco)
	    loco->CutToClipboard();
	}
      else // cant copy from focused widget
	{
          // sometimes focused_w can be a gadget. While the XtDisplay in Xm/XmP.h
          // uses XtDisplayOfObject, the XtDisplay in X11/IntrinsicsP.h uses the
          // CorePart of the argument.... gadgets don't have CoreParts - KABOOM!
          // 90171 08-06-2004 MEM
	  XBell( XtDisplayOfObject(focused_w), 0);
	}
    }
}

void evm_paste ( Widget mainw_widget )
{
  Widget focused_w = XmGetFocusWidget ( mainw_widget );
  if (  focused_w )
    {
      if ( XmIsText( focused_w ) )
	{
	  XmTextPaste (focused_w );
	}
      else if ( XmIsTextField( focused_w ) )
	{
	  XmTextFieldPaste (focused_w );
	}
      else if ( XtIsSubclass( focused_w, spreadsheetWidgetClass )  )
	{
	  SpreadsheetInterface *loco = NULL;
	  XtVaGetValues ( focused_w, spreadsheetNinterface, &loco, NULL );
	  if (loco)
	    loco->PasteFromClipboard();
	}
      else
	{
          // sometimes focused_w can be a gadget. While the XtDisplay in Xm/XmP.h
          // uses XtDisplayOfObject, the XtDisplay in X11/IntrinsicsP.h uses the
          // CorePart of the argument.... gadgets don't have CoreParts - KABOOM!
          // 90171 08-06-2004 MEM
	  XBell( XtDisplayOfObject(focused_w), 0);
	}
    }
}
/*
 * FUNCTION:    getUniqueName
 * PURPOSE:     creates a string containing a unique name for the given type
 *
 *              caller is responsible for releasing the created string
 */
char * getUniqueName(ev_type type)
{
    int ii = 0;
    int max_iterations = 10000; // one would imagine this would be enough
    int prefix_len = 0;
    char * str = NULL;
    const char * prefix = NULL;

    prefix = ev_GetTypeStr(type);
    if(prefix == NULL) {
        prefix = "Unknown_Type"; // got to give it something!
    }

    // allocate enough space to hold the prefix and 20 characters
    // for uniqueness
    prefix_len = strlen(prefix);
    str = new char[prefix_len + 20];

    if(str == NULL) {
        return str; // out of memory?
    }

    SharedMemory::lock shmLock;
    for(ii = 0; ii < max_iterations; ii++) {
        sprintf(str, "%s_%d", prefix, ii);
        if ( !TR_SymbolExists ( str ) ) {
            break; // we're done when we find a string that doesn't already exist.
        }
    }
    // at least we tried
    if(ii == max_iterations) {
        sprintf(str, "%s__", prefix);
    }
    return str;
}


/*
 * FUNCTION:    ev_sash_handler (was vals_pain_handler)
 * PURPOSE:     this makes a pane window's sash go all the way across the width
 *              or height depending upon orientation
 */
void ev_sash_handler ( Widget widget, XtPointer client_data, XEvent *event)
{
    unsigned char value = XmHORIZONTAL; // pretty import to make this a u char!
                                        // 103094 08-25-2005
    int sash_dimension = reinterpret_cast<intptr_t>(client_data);
    if (XmIsPanedWindow(widget))
    {
        switch( event->type )
        {
            case ConfigureNotify :
                XtVaGetValues ( widget, XmNorientation, &value, NULL );
                if( value == XmHORIZONTAL ) {
                    // 103094 08-25-2005
                    // mainPanedWindow is layed out horizontally, so the
                    // sash is configured vertically.... so set the height
                    XtVaSetValues( widget,
                                   XmNsashHeight,event->xconfigure.height,
                                   XmNsashWidth,
                                   (sash_dimension >= 0)? sash_dimension: 10,
                                   NULL );
                }
                else {
                    // 103094 08-25-2005
                    // theadeditor / paned2Window is layed out vertically, so
                    // the sash is configure horizontally ... so set the width
                    XtVaSetValues( widget,
                                   XmNsashHeight,
                                   (sash_dimension >= 0)? sash_dimension: 10,
                                   XmNsashWidth, event->xconfigure.width,
                                   NULL );
                }
                break;
            default:
                break;
        }
    }
}


// =================================
//  Unified "About" text management
// =================================
const char* GetProductName()
{
    return "Unison";
}

const char* GetCompanyName()
{
    return "LTX-Credence";
}

char* GetVersionString(const char* toolname)
{
    const char* szProduct = GetProductName();
    const char* szCompany = GetCompanyName();
    const char* szTarget  = ev_GetTargetName();
    const char* szLibVersion = ev_GetLibraryRevision();

    int len = 10;
    if(szProduct)
        len += strlen(szProduct);
    if(toolname)
        len += strlen(toolname);
    if(szCompany)
        len += strlen(szCompany);
    if(szTarget)
        len += strlen(szTarget);
    if(szLibVersion)
        len += strlen(szLibVersion);

    char* szResultStr = new char[len];
    *szResultStr = '\0';

    if(szProduct)
    {
        strcpy(szResultStr, szProduct);
        strcat(szResultStr, " @ ");
    }
    if(toolname)
    {
        strcat(szResultStr, toolname);
        strcat(szResultStr, ", ");
    }
    if(szCompany)
    {
        strcat(szResultStr, szCompany);
        strcat(szResultStr, ", ");
    }
    if(szTarget)
    {
        strcat(szResultStr, szTarget);
        strcat(szResultStr, ", ");
    }
    if(szLibVersion)
        strcat(szResultStr, szLibVersion);

    return szResultStr;
}



//138994 testgroup finder -- seeks testgroups and concurrent testgroups
// custom map function
static void unison_testgroup_map ( Widget selection_dialog,
				   XtPointer client_data,
				   XtPointer )
{
  SharedMemory::lock shmLock;     // get semaphore
  char_list_xt *Items = NULL;  // char list object for converting char** list to motif
  Widget object_names = None;  // Widget ID in selection box dialog
  ev_type objtype = EV_FLOWNODE; // the hidden testgroups...
  int nn = 0, num = TR_GetNumOfNames ( objtype ); // get number of SM objects
  int wanted = 0;
  int num_allocated = num + 400;
  EVO_FlowNode* fn = NULL;
  EVO_Test *exec_obj = NULL;
  BaseSymbol** bslist = NULL;
  int aquire = reinterpret_cast<intptr_t>(client_data);

  bslist = new BaseSymbol*[ num_allocated ];
  memset( bslist, 0, sizeof( BaseSymbol* ) * num_allocated );
  num = EV_GetObjectPtrList( bslist, num_allocated, objtype, NULL, true );

   for ( nn=0; nn<num; nn++) // walk the list
    {
      fn = (EVO_FlowNode*) bslist[nn];
      // 143919 2012-08-08 MEM - added check for IsTempObj as the flowtool's CCP creates a live object we don
      // want showing up all over the place
      if ((aquire==0||aquire==2) && fn && fn->IsTestGroup() && !fn->IsTempObj()) wanted++; // count testgroup fns
      else if ( (aquire==1||aquire==2) && fn && fn->IsCTestGroup() && !fn->IsTempObj()) wanted++; // count ctestgroup fns
    }

  object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST );
  XmListDeleteAllItems ( object_names ); // just clear it out, no items
  if ( wanted > 0 )                      // lets fill it up, its got contents
    {
      Items = new char_list_xt ( wanted, OBJECT_NAME_LENGTH ); // create str container

      wanted = 0;
      for ( nn=0; nn<num; nn++)
	{
	  fn = (EVO_FlowNode*) bslist[nn];
    // 143919 2012-08-08 MEM - added check for IsTempObj as the flowtool's CCP creates a live object we don
    // want showing up all over the place
	  if ((aquire==0||aquire==2) &&  fn && fn->IsTestGroup() && !fn->IsTempObj())
	    {
	      Items->set_entry( wanted, fn->GetDisplayName() );
	      wanted ++; // add this to list
	    }
    // 143919 2012-08-08 MEM - added check for IsTempObj as the flowtool's CCP creates a live object we don
    // want showing up all over the place
	  else if ((aquire==1||aquire==2) && fn && fn->IsCTestGroup() && !fn->IsTempObj())
	    {
	      Items->set_entry( wanted, fn->GetDisplayName() );
	      wanted ++; // add this to list
	    }
	}
    }
  delete [] bslist;
  bslist = NULL;
  if (Items)
    {
      XmListAddItems ( object_names, Items->create_string_table(), wanted, 0 );
      delete Items; // destroy transport data structures
      Items = NULL;
    }
}

// simp close function
static void unison_testgroup_cancel (Widget widget, XtPointer, XtPointer)
{
   XtUnmanageChild ( widget );
}

// 138994 testgroup finder -- seeks testgroups and concurrent testgroups
// universal api for motif tools
// testgroup_mode lists 0=TestGroups, 1=ConcurrentTestGroups, 2=Both kinds of TestGroups
Widget unison_testgroup_finder (Widget selection_dialog,
				Widget parent,
				int testgroup_mode, // list 0=tg, 1=ctg, 2=tg+ctgs
				XtCallbackProc ok_callback,
				const char *list_name,
				const char *dialog_name)
{
  char *set_dialog_title = NULL;  // 88916 b/c linux xserver can't find it
  if ( selection_dialog == NULL ) // create selection box if not initialized,
    {                             // otherwise just show it.
      int dlog_len = dialog_name?strlen(dialog_name)+10 : strlen("unisonObjectDialog")+10;
      char * name = new char [dlog_len];
      memset(name, 0, dlog_len);
      sprintf(name, "%s", dialog_name?dialog_name:"unisonObjectDialog");

      // create selection dialog
      selection_dialog = XmCreateSelectionDialog( parent, name, NULL, 0 );
      delete [] name;
      name = NULL;

      // dump these, we dont want to look at them!
      XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_APPLY_BUTTON ));
      if( list_name != NULL && strlen(list_name) && list_name[0] )
	{
	  XmString tmpstr = XmStringCreateSimple( (char*)list_name );
	  XtVaSetValues(selection_dialog,XmNlistLabelString,tmpstr,NULL);
	  XmStringFree(tmpstr);
	}
      XtAddCallback ( selection_dialog, XmNcancelCallback, (XtCallbackProc)unison_testgroup_cancel, NULL );
    }
  XtRemoveAllCallbacks ( selection_dialog, XmNokCallback );  // forget, then set callbacks
  XtRemoveAllCallbacks ( selection_dialog, XmNmapCallback ); // forget, then set callbacks
  XtAddCallback ( selection_dialog, XmNokCallback, (XtCallbackProc)ok_callback, NULL );
  XtAddCallback ( selection_dialog, XmNmapCallback, (XtCallbackProc)unison_testgroup_map, reinterpret_cast<XtPointer>(testgroup_mode));
  XtManageChild ( selection_dialog ); // make the selection dialog box show up.

  // now, make sure that we have a title for this diddy.. reuse the dialog title
  // this is so that linux xserver will pick up the name
  XmString theTitle = NULL;
  XtVaGetValues(selection_dialog, XmNdialogTitle, &theTitle, NULL);
  char * title = NULL;
  if (theTitle && !XmStringEmpty(theTitle))
    {
      XmStringGetLtoR(theTitle, XmSTRING_DEFAULT_CHARSET, &title);
      if (title)
	{
	  XStoreName(XtDisplay(selection_dialog), XtWindow(selection_dialog),title);
	  XtFree( title );
	}
    }
  if (theTitle) XmStringFree(theTitle);
  return ( selection_dialog );   // added return of selection box widget 9-30-93 VG
}

#ifndef Spreadsheet_H
#endif
#include <Xm/ScrollBar.h>

/*******************************************************************/
/*                                                                 */
/* NAME:      mouseScroll                                          */
/*                                                                 */
/* FUNCTION:  do scrolling on button 4 and 5                       */
/*            scrolling width depend on shift and control keys     */
/*            without pressed key the scrollwidth 1/2 page         */
/*            with the control key                1   page         */
/*            with the shift key                  1   line         */
/*            Control + Shift is handled as Shift                  */
/*                                                                 */
/* INPUT:     Widget w              not relevant                   */
/*            XtPointer client_data really the scrollbar widget    */
/*            Xevent                the mosuse button event        */
/*                                                                 */
/* OUTPUT:    -                                                    */
/*                                                                 */
/* RETURN:    -                                                    */
/*                                                                 */
/* REMARKS:   Scrolling don't modify the selection.                */
/*            VG fixed unmodified scroll value, protected          */
/*            pointer values                                       */
/*                                                                 */
/*******************************************************************/
static void mouseScroll(Widget, XtPointer client_data, XEvent *event)
{
  Widget scrollbar = (Widget)client_data;
  int value_return = 0;
  int slider_size_return = 0;
  int increment_return = 0;
  int page_increment_return = 0;
  int count = 0;
  int step = 0;

  // protect our pointers a little.
  if ( scrollbar == NULL || event == NULL ) return;
  if ( !XmIsScrollBar(scrollbar) ) return;

  // get values for the scrollbar state
  XmScrollBarGetValues ( scrollbar,           // widget
			 &value_return,        // Returns the ScrollBars slider position
			 &slider_size_return,  // size of the slider
			 &increment_return,    // amount of increment and decrement
			 &page_increment_return); // amount of page increment and decrement

  // calculate the step wide according to the pressed keys
  if ( event->xbutton.state & ShiftMask ) // shift == single step
    step = 1;
  else if ( event->xbutton.state & ControlMask ) // ctrl = page
    step = page_increment_return;
  else // without a pressed key, the scrollwidth is 1/2 page...
    {
      // step = page_increment_return >> 1;  (yeah, under ideal conditions...)
      step = (page_increment_return/4);  // may want to adjust this number
      if (step == 0) step = 1; // fallback for calculation failure
    }

  if ( event->xbutton.button == Button4 )
    {
      value_return -= step;
      if ( value_return < 0 )
	value_return = 0;
    }
  else if ( event->xbutton.button == Button5 )
    { // and the max value for increment
      XtVaGetValues(scrollbar, XmNmaximum, &count, NULL);
      value_return += step;
      if ( value_return > count - slider_size_return )
	value_return = count - slider_size_return;
    }

  // finally perform scrolling with the calculated step
  if ( event->xbutton.button == Button4
       || event->xbutton.button == Button5 )
    {
      XmScrollBarSetValues (scrollbar,              // widget
			    value_return,           // value
			    slider_size_return,     // slider_size
			    increment_return,       // increment
			    page_increment_return,  // page increment
			    True);                  // call notify callbacks
    }
}

/*******************************************************************/
/*                                                                 */
/* NAME:      xmAddMouseEventHandler                               */
/*                                                                 */
/* FUNCTION:  Register the event handler for the button 4 and 5    */
/*                                                                 */
/* INPUT:     Widget widget is The list/text widget                */
/*                                                                 */
/*******************************************************************/
void xmAddMouseEventHandler( Widget widget )
{
  Widget scrollbar = NULL;

  if (XtIsSubclass( widget, spreadsheetWidgetClass)) // ltx exception
    XtVaGetValues( widget, spreadsheetNvScrollBar, &scrollbar, NULL);
  else   /* we need to pass the scrollbar widget to the handler */
    XtVaGetValues(XtParent(widget), XmNverticalScrollBar, &scrollbar, NULL);

  /* handler for the scrolledList/ScrolledText */
  XtAddEventHandler(widget, ButtonReleaseMask, False,
		    (XtEventHandler) mouseScroll, scrollbar);

  /* and for the scrollbar itself */
  XtAddEventHandler(scrollbar, ButtonReleaseMask, False,
		    (XtEventHandler) mouseScroll, scrollbar);
}
