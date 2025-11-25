#include <alloca.h>
#include <Xm/LabelG.h>
#include <Xm/Text.h>
#include <Xm/SeparatoG.h>
#include "xclasslib/shell.hxx"
#include "include/button_box.hxx"
#include "util/ltx_trans_path.h"
#include <help.hxx>
#include <optool.hxx>
#include <testhead.hxx>
#include "include/inv_comm_defs.h" //for "about_this_tester"
#include "include/colormap.hxx"
#include <ctype.h>
#include <Xm/List.h>
#include <Xm/ScrolledW.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include "xclasslib/radio_box.hxx"
#include <info.hxx>
#include <signal.h>
#include <stdlib.h>
#include "cap/area/CapArea.h"
#include <string>

//the digital crate type
extern EVX_DIGITAL_CRATE_TYPE digCrate;

// Prototypes
Boolean do_pwrup_errors_exist();
char* read_user_config_file();
char* read_unified_config_file();
char* read_SystemFile();
char* read_pwrup_errors_file(char* errors, int* num_errors);
void select_error_callback(Widget w, XtPointer, XtPointer);
void fill_error_list(Widget errlist);
void set_err_indicators(Boolean errors);
void get_config_file(char* choice);
void parse_section_slot(char* choice, char* section, char* slot);
void parse_crate_slot(char* choice, char* crate, char* slot, int* crate_num, int* slot_num);
void strtolabelw(Widget w, char* text);
void strtolistw(Widget myerrlist, char* string);
void strtotextw(Widget my_text_pane, const char* string);
void strtotextpane(const char* string);
static void dismiss_callback(Widget, Widget w, XtPointer);
static void dismiss_config_callback(Widget, Widget w, XtPointer);
static void config_help_callback(Widget, XtPointer, XtPointer call_data);
static void details_radio_notify(XtPointer);
int find_sec_line_no(char* section, char* slot, BOOL unified_config);
int find_line_no(char* crate, char* slot, int* crate_num, BOOL unified_config=FALSE);
void scroll_sec_to_line(char* section, char* slot, BOOL unified_config);
void scroll_to_line(char* crate, char* slot, int* crate_num, BOOL unified_config=FALSE);
int grab_line_number(char* str, BOOL unified_config=FALSE, char* upper=NULL, char* lower=NULL);

// Debug the Config Report dialog
int debug = 0;

#define LIC_DESCRIPTION_FILE	"user_data/license_description"

// Widgets (that need to be global and static)
static Widget text_pane;
static Widget text_scroll;
static Widget ind_label;
static Widget errlist_label;
static Widget text_label;
static Widget errlist;
static Widget config_separator;
static Widget config_form;
static Widget el_scrollbox;    
static RadioBox* details_rb;

static ButtonBox* b_box1 = 0;
static ButtonBox* b_box2 = 0;
static ButtonBox* b_box3 = 0;
static ButtonBox* b_box4 = 0;
static XmListCallbackStruct *clientDataStruct;
static char* config_buffer = NULL;
static char* sysfile_buffer = NULL;
static char* unified_buffer = NULL;
static int textbufsize = 1024*100;
static int configbufsize = 1024*100;
static int sysfilebufsize = 1024*100;
static int unifiedbufsize = 1024*100;
static int already_read_user_config = 0;
static int already_read_system_file = 0;
static int already_read_unified_file = 0;
static int num_errors = 0;
static int selected = 1;
const char* err_delim = "^";
static char *ltx_testers = (char *) ltx_transform_path("/ltx/testers"); 
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");
#define UI_UNISON_CONFIG
static char default_user_config_name[32] = "unison_config";
static char user_config_file_path[MAXPATHLEN];
static char unified_config_file_path[MAXPATHLEN];
static char SystemFile_path[MAXPATHLEN];
static char pwrup_err_file_path[MAXPATHLEN];
static BOOL config_created = FALSE;

typedef enum {
  ShowErrorDetails,
  ShowErrorSource
} DetailsMode;

static DetailsMode details_mode = ShowErrorDetails;


// Dismiss callback for any widget that wants one
static void dismiss_callback(Widget, Widget w, XtPointer)
{
    XtUnmanageChild(w);
}

// Dismiss callback for Check Config button in "About Tester" dialog
static void check_config_callback(Widget parent, XtPointer, XtPointer call_data)
{
  XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *)call_data;

  check_tester_config(parent, cbs->event);
}

typedef	struct
{
    char    crateName[16];
	int		slotNum;
	char	iuName[ 64 ];
	signed int	filePos;
}	InfoDataRecord;
// Creates and manages the "About this tester" dialog
void about_this_tester()
{
    FILE *fp = NULL;
    FILE *lic_fp = NULL;
    std::stringstream aboutTester; // // SPR 153903 aboutTester is used instead of *iu_string
    static Widget about_text;
    static Widget about_form;
    static Widget error_button;
    static Widget os_label;
    static Widget buildnum_label;
    static Widget dig_hw_label;
    char string[512];
    char iu_data_file[MAXPATHLEN];
    char lic_data_file[MAXPATHLEN];
    char *inventory[MAX_I_ENTRIES];
    static Boolean managed_config_errs = 0;
    static const char *os_string = "Tester Software Revision:";
    static const char *buildnum_string = "Build Number:";
    static const char *baseline_string = "Digital Hardware Baseline:";

    sprintf(iu_data_file, "/ltx/testers/%s/%s", selected_tester, IU_DATA_FILE);
    const char *temp1 = ltx_transform_path(iu_data_file);
    strcpy (iu_data_file, temp1);
    delete [] temp1;

    sprintf(lic_data_file, "/ltx/testers/%s/%s", selected_tester, LIC_DESCRIPTION_FILE);
    const char *temp2 = ltx_transform_path(lic_data_file);
    strcpy (lic_data_file, temp2);
    delete [] temp2;

    if (access(iu_data_file, F_OK) == -1)
    {
        errMgr->issue(ERR_ERROR,
                      "IU data file not found: %s \n\n",
                      iu_data_file);
        return;
    }

    if (access(iu_data_file, R_OK) == -1)
    {
        errMgr->issue(ERR_ERROR,
                      "No read permission for IU data file: %s \n\n",
                      iu_data_file);
        return;
    }

    if ((access(iu_data_file, F_OK) != -1) && (access(iu_data_file, R_OK) != -1))
	lic_fp = ltxhome_fopen(lic_data_file, "r");
    
    if (!about_form)
    {
      // Create the about this tester dialog and all components...

        int n = 0;
        Arg args[20];

        about_form = CreateDialogShell(uic_widget,
                                       uic_callback_struct->event,
                                       "About This Tester");
        sprintf(string, "Tester Name: %s", selected_tester);
        static Widget name_label
            = XtVaCreateManagedWidget(string,
                                      xmLabelGadgetClass, about_form,
                                      XmNtopAttachment, XmATTACH_FORM,
                                      XmNtopOffset, 5,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 5,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 5,
                                      XmNalignment, XmALIGNMENT_BEGINNING,
                                      NULL);

        os_label = XtVaCreateManagedWidget(os_string,
                                      xmLabelGadgetClass, about_form,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopWidget, name_label,
                                      XmNtopOffset, 5,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 5,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 5,
                                      XmNalignment, XmALIGNMENT_BEGINNING,
                                      NULL);

        buildnum_label = XtVaCreateManagedWidget(buildnum_string,
                                      xmLabelGadgetClass, about_form,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopWidget, os_label,
                                      XmNtopOffset, 5,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 5,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 5,
                                      XmNalignment, XmALIGNMENT_BEGINNING,
                                      NULL);

        dig_hw_label = XtVaCreateManagedWidget(baseline_string,
                                      xmLabelGadgetClass, about_form,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopWidget, buildnum_label,
                                      XmNtopOffset, 5,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 5,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 5,
                                      XmNalignment, XmALIGNMENT_BEGINNING,
                                      NULL);
        
        static Widget hw_label
            = XtVaCreateManagedWidget("Tester Hardware:",
                                      xmLabelGadgetClass, about_form,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopWidget, dig_hw_label,
                                      XmNtopOffset, 5,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 5,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 5,
                                      XmNalignment, XmALIGNMENT_BEGINNING,
                                      NULL);

        b_box1 = new ButtonBox(about_form);
        error_button = b_box1->addButton(" Check Configuration ", NULL,
                                        (XtCallbackProc)check_config_callback,
                                        (XtPointer) about_form, true);
        b_box1->addButton("Dismiss", NULL,
                         (XtCallbackProc)dismiss_callback,
                         (XtPointer) about_form);
        XtManageChild(b_box1->wBox);
        XtVaSetValues(about_form,
                      XmNdefaultButton, b_box1->defaultButton,
                      NULL);

        static Widget separator
            = XtVaCreateManagedWidget("separator",
                                      xmSeparatorGadgetClass,
                                      about_form,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNbottomAttachment, XmATTACH_WIDGET,
                                      XmNbottomWidget, b_box1->wBox,
                                      XmNbottomOffset, 10,
                                      NULL);

        XtSetArg(args[n], XmNrows, 15);
        n++;
        XtSetArg(args[n], XmNcolumns, 80);
        n++;
        XtSetArg(args[n], XmNeditable, False);
        n++;
        XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT);
        n++;
        XtSetArg(args[n], XmNcursorPositionVisible, False);
        n++;
        XtSetArg(args[n], XmNtopAttachment, XmATTACH_WIDGET);
        n++;
        XtSetArg(args[n], XmNtopWidget, hw_label);
        n++;
        XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM);
        n++;
        XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM);
        n++;
        XtSetArg(args[n], XmNbottomAttachment, XmATTACH_WIDGET);
        n++;
        XtSetArg(args[n], XmNbottomWidget, separator);
        n++;
        XtSetArg(args[n], XmNbottomOffset, 5);
        n++;
        about_text = XmCreateScrolledText(about_form, const_cast<char*>("_inventory_file"), args, n);
    }

    // Update the Software Revision and Hardware Baseline info
    // software revision
    testhead->getTesterRevision(1);
    sprintf(string, "%s %s", os_string, testhead->getTesterRevision(1));
    XmString str = XmStringCreateLocalized(string);
    XtVaSetValues (os_label, XmNlabelString, str, NULL);
    XmStringFree(str);

    // build number information
    sprintf(string, "%s %s", buildnum_string, testhead->getTesterBuildNumber());
    str = XmStringCreateLocalized(string);
    XtVaSetValues (buildnum_label, XmNlabelString, str, NULL);
    XmStringFree(str);

    // baseline information
    if (testhead->isTesterReady())
        sprintf(string, "%s %d", baseline_string, testhead->getDigitalHdwBaseline());
    else
        strcpy(string, baseline_string);    
    str = XmStringCreateLocalized(string);
    XtVaSetValues (dig_hw_label, XmNlabelString, str, NULL);
    XmStringFree(str);
    
    // Set the state of the Configuration Errors button every time
    if(do_pwrup_errors_exist())
      {
        XtVaSetValues(error_button,
                      XmNbackground, NameToPixel(b_box1->wBox, const_cast<char*>("red")),
                      NULL);
        //strtolabelw(error_button, " Config Errors Found! ");
      }
    else
      {
        XtVaSetValues(error_button,
                      XmNbackground, NameToPixel(b_box1->wBox, const_cast<char*>("green")),
                      NULL);
        //strtolabelw(error_button, " No Config Errors Found ");
      }
            
    // read iu_data file each time command is issued...
    if ((fp = ltxhome_fopen(iu_data_file, "r")))
    {
        int iu_head;
        char *token;
        int lsize, fsize, ii, ni, li;
        char header[2][MAX_INPUT];
        char line[MAX_INPUT], tline[MAX_INPUT];
		char *license_info[64];

        fsize = ii = ni = 0;
        //  NOTE : from fgets, the tailing newline char (`\n') is retained, we intentionally keep it
		//	NOTE : when line contains only one char (NL) then rest of file is crate/slot/channel information
        while ( (fgets(line, MAX_INPUT - 1, fp) != NULL) && (strlen( line ) > 1) )
        {
            if (ii <= 1)
            {
                fsize = fsize + strlen(line);
                strcpy(header[ii], line);
            }
            else if (ii > 1)
            {
				//	SPR 127768 - remove head information 
				//		- changes in inv_comm_defs.h and inv_conf_util_iu_data.c as well
#if 0
                // assume head # is always second token
                strcpy(tline, line);
                if ((token = strtok(line, " \t\n")))
                {
                    if ((token = strtok(NULL, " \t\n")))
                    {
                        sscanf(token, "%d", &iu_head);
                        if (selected_head == iu_head)
                        {
                            fsize = fsize + strlen(tline);
                            inventory[ni] = (char *) alloca(strlen(tline) + 1);
                            strcpy(inventory[ni++], tline);
                        }
                    }
                }
#else
            strcpy(tline, line);
            fsize = fsize + strlen(tline);
            inventory[ni] = (char *) alloca(strlen(tline) + 1);
            strcpy(inventory[ni++], tline);
#endif
            }
            ii++;
        }

        qsort(inventory, ni, sizeof(char *), ascii_qsort);

#if 0
	int infoPos = ftell( fp );		//	start of the crate/slot/channel section
	int	fileLength  = 0;			//	locate the end of the file
	if ( fseek( fp, 0, SEEK_END ) == 0 )
	{
		fileLength = ftell( fp );
	}

	const	int	MaxDataRecords = 4000;
	InfoDataRecord 	infoDataRec[ MaxDataRecords ];
	memset( infoDataRec, 0, sizeof( infoDataRec ) );

    char	infoHeader[2][MAX_INPUT];
	int		numRecs = 0;
	int		idx = 0;
	int		crateNum;
	int		slotNum;
    char    crName[16];
	long	filedPos = infoPos;	//	for header of crate/slot/channel data

	fseek( fp, infoPos, SEEK_SET );
    char* l;
    while ( (fgets(line, MAX_INPUT - 1, fp) != NULL) && (strlen( line ) > 1) )
    {
		if (idx <= 1)
		{
			fsize = fsize + strlen(line);
			strcpy(infoHeader[idx], line);
			filedPos = ftell( fp );
		}
		else
		{
			char	*endPtr;
            strcpy(tline, line);
            strncpy(crName, tline, 10);
            int i = 0;
            while(crName[i] == ' ' || crName[i] == '\t') i++;

			slotNum  = strtol( tline + 10, &endPtr, 10 );
			//	SPR 127768 - board name and iu were swapped
			//		- changes in inv_conf_util_iu_data.c as well
			//
            token = strtok_r( endPtr, " \t\n", &l);				//	this should be the board name
			if ( token != NULL )
			{
				endPtr = NULL;
				token = strtok_r( endPtr, " \t\n", &l);			//	this should be the iu name
			}
			strcpy(infoDataRec[ numRecs ].crateName, crName + i);
			infoDataRec[ numRecs ].slotNum  = slotNum;
			strcpy( infoDataRec[ numRecs ].iuName, token);
			infoDataRec[ numRecs ].filePos  = filedPos;
			numRecs++;

			if ( numRecs >= MaxDataRecords )		//	exceeded the alloted space
			{
				break;
			}

			filedPos = ftell( fp );
		}

		idx++;
	}
    qsort(infoDataRec, numRecs, sizeof( InfoDataRecord ), crate_name_qsort);
#else

	const	int	MaxDataRecords = 4000;
	char	*lineBuff[ MaxDataRecords ];
	int		numRecs = 0;
    while ( (fgets(line, MAX_INPUT - 1, fp) != NULL) && (strlen( line ) > 1) )
    {
        fsize = fsize + strlen(line);
		lineBuff[numRecs] = (char *) alloca(strlen(line) + 1);
		strcpy(lineBuff[numRecs], line);
		numRecs++;
	}

#endif

	lsize = 0, li = 0;
	if (lic_fp != NULL)
	{
	    while (fgets(line, MAX_INPUT - 1, lic_fp) != NULL)
	    {
		lsize = lsize + strlen(line) + 1;
		license_info[li] = (char *) alloca(strlen(line) + 1);
		strcpy(license_info[li++], line);
	    }
	}

	// Save information about tester bus.
	std::string slotTbl;
    LTXC::Cosmos::ArrayOfString cfgErrs; // SPR 153903 declaration std::string cfgErrs is changed
	LTXC::Cosmos::CapArea::Pointer cap = LTXC::Cosmos::CapArea::rootArea("TesterBus");
	if(cap)
	{
		cap->getS("DisplaySlotTable", slotTbl);
        cap->getSarray("Instrument.ConfigErrors", cfgErrs, 0,0);        
		slotTbl.erase(slotTbl.size() - 1);
	}

	//	Output the board inventory first
	//

    aboutTester << "\n";
	for (ii = 0; ii < numRecs; ii++)
        aboutTester << lineBuff[ii];
    aboutTester << "\n\n";

#if 0
	//	Output the sorted IU inventory last
	//
    strcat(iu_string, header[0]);
    strcat(iu_string, header[1]);
	for (ii = 0; ii < ni; ii++)
            strcat(iu_string, inventory[ii]);
#endif

#if 0
	//	Output a separator
	//
	strcat(iu_string, "\n\n");

	//	Output crate/slot/channel data
	//
    strcat( iu_string, infoHeader[0] );
    strcat( iu_string, infoHeader[1] );
	for ( idx = 0; idx < numRecs; idx++ )
	{
		fseek( fp, infoDataRec[ idx ].filePos, SEEK_SET );
		if ( fgets(line, MAX_INPUT - 1, fp) == NULL )
			break;		//	shouldn't happen but...
		strcat( iu_string, line );
	}
#endif

	//	Output a separator
	//
	if (li > 0)
        aboutTester << "\n\n";

	//	Output the license information
	//
	for (ii = 0; ii < li; ii++)
        aboutTester << license_info[ii];

	// Add information about tester bus.
	if(!slotTbl.empty())
	{
        aboutTester << "\n\n";
        aboutTester << slotTbl.c_str();
        aboutTester << "\n";
	}
    	
    	unsigned cfgErrSize = cfgErrs.size();
    	for (ii = 0; ii < cfgErrSize; ++ii)
    	{
    	    aboutTester << "\n";
    	    aboutTester << cfgErrs[ii].c_str();
    	}

        XmTextSetString(about_text, (char*) aboutTester.str().c_str());
        fclose(fp);
    }

    XtManageChild(about_text);
    XtManageChild(about_form);

}


void ShowHelpFile(Widget parent, const char * help_file, XEvent * event)
{
    off_t fsize;
    Arg args[20];
    ssize_t rsize;
    int fn, n = 0;
    FILE *fp = NULL;
    char *help_string = NULL;
    static Widget help_text;
    static Widget help_form;

    if (access(help_file, F_OK) == -1)
    {
        errMgr->issue(ERR_ERROR,
                      "File not found: %s \n\n",
                      help_file);
        return;
    }

    if (access(help_file, R_OK) == -1)
    {
        errMgr->issue(ERR_ERROR,
                      "No read permission for help file: %s \n\n",
                      help_file);
        return;
    }

    if (!help_form)
    {
        help_form = CreateDialogShell(parent, event, "Help");

        b_box2 = new ButtonBox(help_form);
        b_box2->addButton("Dismiss", NULL,
                         (XtCallbackProc)dismiss_callback,
                         (XtPointer) help_form);

        XtVaSetValues(help_form,
                      XmNdefaultButton,
                      b_box2->defaultButton,
                      NULL);

        Widget separator
            = XtVaCreateManagedWidget("separator",
                                      xmSeparatorGadgetClass,
                                      help_form,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNbottomAttachment, XmATTACH_WIDGET,
                                      XmNbottomWidget, b_box2->wBox,
                                      XmNbottomOffset, 10,
                                      NULL);

        XtSetArg(args[n], XmNrows, 15);
        n++;
        XtSetArg(args[n], XmNcolumns, 80);
        n++;
        XtSetArg(args[n], XmNeditable, False);
        n++;
        XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT);
        n++;
        XtSetArg(args[n], XmNcursorPositionVisible, False);
        n++;
        XtSetArg(args[n], XmNtopAttachment, XmATTACH_FORM);
        n++;
        XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM);
        n++;
        XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM);
        n++;
        XtSetArg(args[n], XmNbottomAttachment, XmATTACH_WIDGET);
        n++;
        XtSetArg(args[n], XmNbottomWidget, separator);
        n++;
        XtSetArg(args[n], XmNbottomOffset, 5);
        n++;
        help_text = XmCreateScrolledText(help_form, const_cast<char*>("_help_file"), args, n);
    }

        /* read help file */
    if ((fp = ltxhome_fopen(help_file, "r")))
    {
        fn = fileno(fp);
        fsize = lseek(fn, 0L, SEEK_END);
        if (fsize)
        {
            help_string = XtMalloc((unsigned) fsize + 1);
            if (help_string)
            {
                lseek(fn, 0L, SEEK_SET);
                rsize = read(fn, help_string, (int) fsize);
                help_string[rsize] = '\0';
                if (*help_string)
                    XmTextSetString(help_text, help_string);
                XtFree(help_string);
            }
        }
        fclose(fp);
        if (!XtIsManaged(help_text))
            XtManageChild(help_text);
    }
    if (!XtIsManaged(help_form))
        XtManageChild(help_form);
}

void release_memory_for_about_this_tester()
{
    if (b_box1) delete b_box1;
    if (b_box2) delete b_box2;
    if (b_box3) {delete b_box3; b_box3 = NULL;}
    if (b_box4) delete b_box4;
}

// Finds the full path to the user_config file and copies it to "fname"
void find_user_config(char* fname, char* tester_name)
{
    char user_config_name[MAXPATHLEN];
    strcpy(user_config_name, default_user_config_name);

  if(debug)
    fprintf(stderr, "\nfind_user_config: Reading config file...\n");

#ifndef UI_UNISON_CONFIG
  sprintf(pwrup_fname,"%s/%s/pwrup/sys_pwr_up", ltx_testers, tester_name);

  if(debug)
    fprintf(stderr, "find_user_config: bufs filled [%s] [%s]\n", pwrup_fname, user_config_name);

  // Open pwrup file
  if (!(pwrup_file = fopen ( pwrup_fname, "r" )))
    {
      //try to open the default one
      sprintf(pwrup_fname,"%s/sys/sys_pwr_up",ltx_path);
      pwrup_file = fopen ( pwrup_fname, "r");
    }  

  if (pwrup_file)
    {
      // Check the powerup file for the user_config file

      if(debug)
        fprintf(stderr, "find_user_config: pwrup_file found!\n");

      const int MAX_LINE = 256;             // size of line in file
      TEXT buffer [MAX_LINE];               // line from user_config file
      TEXT *ptr;                            // temporary text pointer
      TEXT power_up[] = "power_up";         // power_up file name
      BOOL pwrupfile_found = FALSE;         // power_up file found
      TEXT user_config_file [MAX_PNAME];    // actual user_config file name

      //  loop until the power_up file name is determined
      while (!(pwrupfile_found)
             && fgets(buffer, MAX_LINE, pwrup_file) != NULL)
        {
          ptr = buffer;
          while (*ptr == ' ')
            ptr++;//skip blank char
          if (ptr && strstr(ptr, "--") == ptr)
            continue; //comment line
          if (!pwrupfile_found)
            {
              // look for the configuration file name 
              ptr = strstr (buffer, power_up);
              if (ptr != NULL)
                {
                  ptr += strlen(power_up);
                  if (sscanf(ptr, "%s", user_config_file) > 0)
                    {
                      pwrupfile_found = TRUE;
                      strcpy(user_config_name, user_config_file);
                    }
                }
            }
        }      
      if (!pwrupfile_found)
        {
          strcpy(user_config_name, default_user_config_name);
        }      
      fclose(pwrup_file);
    }
  else
    {
      strcpy(user_config_name, default_user_config_name);
    }  
#endif // UI_UNISON_CONFIG

  sprintf(fname,"%s/%s/unison_pwrup/%s", ltx_testers, tester_name, user_config_name);

  FILE* ucf = ltxhome_fopen ( fname, "r" );

  if(!ucf)
      {
      sprintf(fname,"%s/%s/pwrup/%s", ltx_testers, tester_name, user_config_name);
      ucf = ltxhome_fopen ( fname, "r" );
      }

  if(!ucf)
  {
    strcpy(fname, "/ltx/sys/");
    strcat(fname, default_user_config_name);
  }

  if(debug)
    fprintf(stderr, "find_user_config: Final Path [%s]\n", fname);
}

// Create and initialize the Tester Configuration Error Report Dialog
void check_tester_config(Widget parent, XEvent * event)
{
  int theight=100, twidth=650;  
  char buffer[100];

  if(debug)
    fprintf(stderr, "check_tester_config: enter\n");

  if (!config_created)
    {
      // Create the config form and all widgets used...
      int n = 0;
      
      if(clientDataStruct)
        delete clientDataStruct;
      clientDataStruct = new XmListCallbackStruct;
      
      if(debug)
        fprintf(stderr, "check_tester_config: Creating dialog...\n");

      // Initialize file targets used
      find_user_config(user_config_file_path, (char*)selected_tester);
      sprintf(SystemFile_path, "%s/%s/pwrup/SystemFile", ltx_testers, selected_tester);
      sprintf(unified_config_file_path, "%s/%s/pwrup/.pmos_user_config", \
              ltx_testers, selected_tester);
      sprintf(pwrup_err_file_path, "%s/%s/%s", ltx_testers, selected_tester, PWRUP_ERR_FILE);

      if(debug)
        fprintf(stderr, "\n---CONFIGURATION---\nuser_config: %s\nSystemFile: %s\nUnifiedConfig: %s\npwrup_err_file_path: %s\n", user_config_file_path, SystemFile_path, unified_config_file_path, pwrup_err_file_path);
      
      // Create the form widget
      sprintf(buffer, "Tester Configuration Error Report   ( %s )", selected_tester);
      config_form = CreateDialogShell(parent,
                                      event,
                                      &buffer[0]);
      // Set form attributes
      XtVaSetValues(config_form,
                    //XmNwidth, total_width,
                    //XmNheight, total_height,
                    XmNmarginWidth, 3,
                    XmNmarginHeight, 10,
                    XmNnoResize, TRUE, 
                    XmNleftAttachment, XmATTACH_FORM,
                    XmNrightAttachment, XmATTACH_FORM,
                    //XmNrecomputeSize, FALSE,
                    NULL);

      // Create the bottom Dismiss/Help button box
      b_box3 = new ButtonBox(config_form);
      config_separator = XtVaCreateManagedWidget("cfseparator",
                                         xmSeparatorGadgetClass,
                                         config_form,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, b_box3->wBox,
                                         XmNbottomOffset, 10,
                                         NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created b_box3 and form\n");

      // Create Dismiss button box
      b_box3->addButton("Help", NULL, config_help_callback, config_form, true);
      b_box3->addButton("Dismiss", NULL,
                       (XtCallbackProc)dismiss_config_callback,
                       (XtPointer) config_form);

      // Set form default button
      XtVaSetValues(config_form,
                    XmNdefaultButton, b_box3->defaultButton,
                    XmNrecomputeSize, FALSE,
                    NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created dismiss\n");
      
      // Create the indicator label
      ind_label
        = XtVaCreateManagedWidget(" Checking for errors...",
                                  xmLabelGadgetClass, config_form,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNrecomputeSize, FALSE,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created indicator\n");      

      // Create error list label
      errlist_label =
        XtVaCreateManagedWidget("Error List:",
                                xmLabelGadgetClass, config_form,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, ind_label,                                  
                                XmNtopOffset, 5,
                                XmNleftAttachment, XmATTACH_FORM,
                                XmNleftOffset, 5,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNrightOffset, 5,
                                XmNalignment, XmALIGNMENT_BEGINNING,
                                XmNrecomputeSize, FALSE,
                                NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created errlistLabel\n");
      
      // Create the scrolled list box for error list
      el_scrollbox = 
        XtVaCreateManagedWidget("errorScrollbox",
                                xmScrolledWindowWidgetClass, config_form,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, errlist_label,
                                XmNtopOffset, 5,
                                XmNleftAttachment, XmATTACH_POSITION,
                                XmNleftPosition, 3,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNrightPosition, twidth - 5,
                                //XmNheight, elheight,
                                //XmNwidth, elwidth,
                                //XmNbackground, NameToPixel(config_form, "white"),
                                NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created el_scrollbox\n");

      // Create the error list
      errlist = 
        XtVaCreateManagedWidget("errors",
                                xmListWidgetClass, el_scrollbox,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, errlist_label,
                                XmNtopOffset, 5,                                  
                                //XmNbackground, NameToPixel(config_form, "light gray"),
                                XmNleftAttachment, XmATTACH_POSITION,
                                XmNleftPosition, 3,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNrightPosition, twidth - 5,
                                XmNlistSizePolicy, XmCONSTANT,
                                XmNselectionPolicy, XmBROWSE_SELECT,
      //                          XmNborderWidth, 1,
                                XmNvisibleItemCount, 5,
                                //XmNscrollBarDisplayPolicy, XmAS_NEEDED,  
                                XmNscrollBarDisplayPolicy, XmSTATIC,
                                XmNrecomputeSize, FALSE,                            
                                NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created errlist\n");

      // Add list callback (called when selecting errors)
      XtAddCallback(errlist,
                    XmNbrowseSelectionCallback,
                    select_error_callback,
                    (XtPointer)&clientDataStruct);            


      // Create the status window label
      text_label = XtVaCreateManagedWidget("Details:",
                                           xmLabelGadgetClass, config_form,
                                           XmNtopAttachment, XmATTACH_WIDGET,
                                           XmNtopWidget, errlist,
                                           XmNtopOffset, 5,
                                           XmNleftAttachment, XmATTACH_FORM,
                                           XmNleftOffset, 5,
                                           XmNrightAttachment, XmATTACH_FORM,
                                           XmNrightOffset, 5,
                                           XmNalignment, XmALIGNMENT_BEGINNING,
                                           XmNrecomputeSize, FALSE,
                                           NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created textLabel\n");

      // Create the text scrollbox
      text_scroll =  XtVaCreateManagedWidget("ctextScrollbox",
                                             xmScrolledWindowWidgetClass, config_form,
                                             XmNtopAttachment, XmATTACH_WIDGET,
                                             XmNtopWidget, text_label,
                                             XmNtopOffset, 5,
                                             XmNleftAttachment, XmATTACH_POSITION,
                                             XmNleftPosition, 3,
                                             XmNrightAttachment, XmATTACH_FORM,
                                             XmNrightPosition, twidth - 5,
                                             XmNheight, theight,
                                             XmNwidth, twidth,
                                             //XmNscrollingPolicy, XmAUTOMATIC, 
                                             //XmNscrollBarDisplayPolicy, XmAS_NEEDED,
                                             //XmNbackground, NameToPixel(config_form, "white"),
                                             NULL);

      // Create the Text Widget display
      text_pane = XtVaCreateManagedWidget("cftext_pane", 
                                          xmTextWidgetClass, text_scroll,
                                          XmNeditable, False,
                                          XmNeditMode, XmMULTI_LINE_EDIT,
                                          XmNcursorPositionVisible, False,
                                          XmNheight, theight,
                                          XmNwidth, twidth,
                                          XmNrecomputeSize, FALSE,
                                          XmNbackground, NameToPixel(config_form, "white"),
                                          XmNscrollBarDisplayPolicy, XmAS_NEEDED,
                                          NULL);

      if(debug)
        fprintf(stderr, "check_tester_config:  - Created text pane\n");

      char* mode_labels[] = {
        const_cast<char*>("Show Details"),
        const_cast<char*>("Show Error Source")
      };
      details_rb = new RadioBox(config_form, XtNumber(mode_labels), mode_labels,
                                   (int*)&details_mode, False);
      details_rb->notifyProc(details_radio_notify, (XtPointer) NULL);
      XtVaSetValues(details_rb->wRadio, 
                    XmNtopAttachment, XmATTACH_WIDGET,
                    XmNtopWidget, text_scroll,
                    XmNleftAttachment, XmATTACH_POSITION,
                    XmNleftPosition, 5,
                    XmNtopOffset, 5, 
                    XmNbottomAttachment, XmATTACH_WIDGET, 
                    XmNbottomWidget, config_separator,
                    XmNbottomOffset, 5, 
                    XmNpacking, XmPACK_TIGHT,
                    XmNmarginWidth, 0,
                    XmNmarginHeight, 0,
                    NULL);
      
      // Init the user_config buffer
      config_buffer = (char*)malloc(configbufsize);
      sysfile_buffer = (char*)malloc(sysfilebufsize);
      unified_buffer = (char*)malloc(unifiedbufsize);

      config_created = TRUE;

      check_tester_config(parent, event); 
    }
  else
    {      
      if(debug)
        fprintf(stderr, "check_tester_config: filling error list...\n");
      
      // Clear all buffers
      strcpy(config_buffer, "\0");
      strcpy(sysfile_buffer, "\0");
      strcpy(unified_buffer, "\0");
      
      // Fill the error list
      if(errlist)
        fill_error_list(errlist);
      
      if(debug)
        fprintf(stderr, "check_tester_config: managing children...\n");
      
      // Make sure we're the same size all the time...
      //XtVaSetValues(config_form,
      //              XmNwidth, total_width,
      //              XmNheight, total_height,
      //             NULL);

      // Manage all children not already managed
      if (!XtIsManaged(details_rb->wRadio))
        XtManageChild(details_rb->wRadio);
      if (!XtIsManaged(config_form))
        XtManageChild(config_form);
      
      if(debug)
        fprintf(stderr, "check_tester_config: children managed...done.\n");
    }

  // Clear the pwrup errors info message if we have no errors
  // This also clears anything that's there, but it should be ok.
  if(!do_pwrup_errors_exist())
    info_message("");
}

// Radio button callback - Calls the selected items callback
static void details_radio_notify(XtPointer)
{
  if(num_errors > 0)
    XmListSelectPos(errlist, selected, TRUE);
}

// Releases all memory allocated for the Tester Config Report dialog
void release_memory_for_check_tester_config()
{
  if(debug)
    fprintf(stderr, "release_memory_for_check_tester_config: releasing memory...!\n");

  if (b_box3) 
  {
    delete b_box3;
    b_box3 = NULL;
  }

  if(clientDataStruct) 
    delete clientDataStruct;

  // Clean the text buffers
  if(config_buffer != NULL)
    {
      free(config_buffer);
      config_buffer = NULL;
    }

  if(sysfile_buffer != NULL)
    {
      free(sysfile_buffer);
      sysfile_buffer = NULL;
    }

  if(unified_buffer != NULL)
    {
      free(unified_buffer);
      unified_buffer = NULL;
    }

  if(debug)
    fprintf(stderr, "release_memory_for_check_tester_config: memory released!\n");
}

// Changes the label string for the given label widget to "text".
void strtolabelw(Widget w, const char* text)
{
  if(debug)
    {
      fprintf(stderr, "strtolabelw: changing label!\n");
      if(text == NULL)
        fprintf(stderr, "strtolabelw: ERROR, NULL string!\n");
    }
  XmString str = XmStringCreateLocalized(const_cast<char*>(text));
  XtVaSetValues (w, XmNlabelString, str, NULL);
  XmStringFree(str);
}

// Fills the text pane with the given string
void strtotextpane(const char* string)
{
  strtotextw(text_pane, string);
}

// Loads "string" into the given text widget
void strtotextw(Widget my_text_pane, const char* string)
{
  if(debug)
    {
      fprintf(stderr, "strtotextw: filling text widget\n");
      if(string == NULL)
        fprintf(stderr, "strtotextw: ERROR, NULL string!\n");
    }

  XmTextSetString(my_text_pane, const_cast<char*>(string));
  return;
}

// Adds "string" as a list item in "myerrlist"
void strtolistw(Widget myerrlist, char* string)
{
  if(debug)
    {
      if(string != NULL)
        fprintf(stderr, "strtolistw: [%s]\n", string);
      else
        fprintf(stderr, "strtolistw: ERROR: NULL string\n");
    }
  
  XmString xmstr = XmStringCreateLocalized(string);          
  XmListAddItem(myerrlist, xmstr, 0); //add at end
  XmStringFree(xmstr); 
}

// Toggles the error state of the Config Report Dialog
void set_err_indicators(Boolean errors)
{
  if(debug)
    fprintf(stderr, "set_err_indicators: enter\n");

  if(ind_label)
    {
      if(errors)
        {
          strtolabelw(ind_label, " Configuration Errors Found!");
          XtVaSetValues(ind_label,
                        XmNbackground, NameToPixel(b_box3->wBox, "red"),
                        NULL);
        }
      else
        {
          strtolabelw(ind_label, " No Configuration Errors Found.");
          XtVaSetValues(ind_label,
                        XmNbackground, NameToPixel(b_box3->wBox, "green"),
                        NULL);
        }
    }
}

// Clears and recreates the Config Report Dialog error list whenever managed
void fill_error_list(Widget my_errlist)
{
  char* errors = NULL;
  char* p;
  num_errors = 0;
  char buffer[1024];

  if(debug)
    fprintf(stderr, "fill_error_list: enter\n");

  // Clear all items, if any
  XmListDeleteAllItems(my_errlist);

  // Read errors from .pwrup_errors file. Remember to free "errors" later.
  errors = read_pwrup_errors_file(errors, &num_errors); 

  if(debug && errors)
    fprintf(stderr, "\nfill_error_list: Errs [%s]\nfill_error_list: NumErrs[%i]\n", errors, num_errors);

  char* l;
  if((errors) && (num_errors > 0))
    {
      p = strtok_r(errors, err_delim, &l);
      while(p)
        {
          if(debug)
            fprintf(stderr, "fill_error_list: Got p\n");

          strtolistw(my_errlist, p);
          p = strtok_r(NULL, err_delim, &l);
        }

      set_err_indicators(TRUE);
      XmListSelectPos(my_errlist, 1, TRUE); // Select the first item in the list
    }
  else if(num_errors > 0)
    {
      strcpy(buffer, "ERROR: Couldn't read .pwrup_errors file!\nCheck the dataviewer for powerup error messages...");
      strtotextpane(buffer);
      set_err_indicators(TRUE);
    }
  else
    {      
      strcpy(buffer, "");
      strtotextpane(buffer);
      set_err_indicators(FALSE);
      XtUnmanageChild(details_rb->wRadio);
    }

  if(errors != NULL)
    free(errors);
}

// Find the position of the next crate entry in string "crate_pos". 
char* get_next_crate_pos(char* crate_pos)
{
  char* ptr;
  char* past_crate = crate_pos + 5;
  char* next_crate = strstr(past_crate, "CRATE ");

  BOOL next_crate_good = FALSE;

  while(next_crate && !next_crate_good)
    {
      ptr = next_crate - 1;
      if(*ptr == '_')
        {
          next_crate = strstr(next_crate + 5, "CRATE ");
          continue;
        }

      next_crate_good = TRUE;
    }

  return(next_crate);
}

// Find the slot string within the bounds of the current and next crate positions.
char* find_slot(const char* string, char* crate_pos, char* next_crate_pos, char* slot)
{
  char myslot[MAXPATHLEN+1];
  char* found_slot = NULL;

  if(string && crate_pos && slot)
    {
      // Check for slot with a trailing space...
      sprintf(myslot, "%s%s ", string, slot);
      found_slot = strstr(crate_pos, myslot);
      if(found_slot)
        {
          if(next_crate_pos && (strlen(found_slot) < strlen(next_crate_pos)))
            found_slot = NULL;
        }
      else
        {
          // Try again with a trailing ':'.
          sprintf(myslot, "%s%s:", string, slot);
          found_slot = strstr(crate_pos, myslot);

          // Don't overshoot the next crate position
          if(found_slot && next_crate_pos && (strlen(found_slot) < strlen(next_crate_pos)))
            found_slot = NULL;
        }
    }
  
  return(found_slot);
} 

char* find_slot_pos(char* crate_pos, char* next_crate_pos, char* slot)
{
  char* found_slot;

  found_slot = find_slot("P0", crate_pos, next_crate_pos, slot);
  if(!found_slot)
    found_slot = find_slot("P", crate_pos, next_crate_pos, slot);
  if(!found_slot)
    found_slot = find_slot("JA0", crate_pos, next_crate_pos, slot);
  if(!found_slot)
    found_slot = find_slot("JA", crate_pos, next_crate_pos, slot);
  if(!found_slot)
    found_slot = find_slot("J0", crate_pos, next_crate_pos, slot);
  if(!found_slot)
    found_slot = find_slot("J", crate_pos, next_crate_pos, slot);

  return(found_slot);
}

// Reads in the unified config from pwrup/.pmos_user_config and parses for the line
// number information in the SystemFile where the error is located. We can then 
// scroll to the given line number, or display any other needed messages.
void scroll_to_line(char* crate, char* slot, int* crate_num, BOOL unified_config)
{    
  XmTextPosition pos;
  int line = find_line_no(crate, slot, crate_num, unified_config);

  if(line > 0)
    {
      if(unified_config)
        strtotextpane(read_SystemFile());
      else
        strtotextpane(read_user_config_file());

      XmTextScroll(text_pane, line);
      pos = XmTextGetTopCharacter(text_pane);
      XmTextReplace(text_pane, pos, pos+2, const_cast<char*>("->"));
    }
  else
    strtotextpane("\nNo source details are available for this error.\nSee error message for more info.\n");
}

// Callback used when selecting an error item in the Config Report Dialog
void select_error_callback(Widget, XtPointer, XtPointer callData)
{
  static char section[1024+1];
  static char crate[1024+1];
  static char slot[1024+1];
  char buffer[1024] = "";
  int crate_num = 0;
  int slot_num = 0;
  BOOL SystemFileError = FALSE;

  if(debug)
    fprintf(stderr, "\nselect_error_callback: Got in calldata...\n");

  XmListCallbackStruct  *cbs = (XmListCallbackStruct *) callData;
  selected = XmListItemPos(errlist, cbs->item);
  char* choice = (char *) XmStringUnparse (cbs->item,
                                           XmFONTLIST_DEFAULT_TAG,
                                           XmCHARSET_TEXT, 
                                           XmCHARSET_TEXT,NULL, 0, 
                                           XmOUTPUT_ALL);
  if(choice != NULL)
    {
      if(debug)
        fprintf(stderr, "select_error_callback: Choice [%s]\n", choice);

      if (strcmp(default_user_config_name, "unison_config") == 0)
      {
    
          if (already_read_user_config == 0)
          {
              get_config_file(choice);
              find_user_config(user_config_file_path, (char*)selected_tester);
              if (already_read_user_config == 1)
                  already_read_user_config = 0;

              read_user_config_file();
          }
          else
              parse_section_slot(choice, &section[0], &slot[0]);
      }
      else
          // Grab crate and slot info if any 
          parse_crate_slot(choice, &crate[0], &slot[0], &crate_num, &slot_num);
      XtFree(choice);

      // Check to see if we're looking in SystemFile for errors instead of the
      // user_config file. This is currently the case when the following is true:
      //
      // 1. The crate is from 81-84
      // 2. The crate is 129 and slot is from 2001-2064
      //
      if(((crate_num >= 81) && (crate_num <= 84)) || 
         ((crate_num == 129) && ((slot_num >= 2001) && (slot_num <= 2064))))
        {
          SystemFileError = TRUE;
        }

      // Read the user config file for details on Crate errors
      bool bCrateSection;
      if (strcmp(default_user_config_name, "unison_config") == 0)
          bCrateSection = (strcmp(section, "") != 0);
      else
          bCrateSection = (strcmp(crate, "") != 0);

      if(bCrateSection)
        {
          if(debug)
            fprintf(stderr, "select_error_callback: Got a crate, read the config...\n");

          // Show the source of the error in the text details pane
          if(details_mode == ShowErrorSource)
            {
              if (strcmp(default_user_config_name, "unison_config") == 0)
                  scroll_sec_to_line(&section[0], &slot[0], SystemFileError);
              else
                  scroll_to_line(&crate[0], &slot[0], &crate_num, SystemFileError);
            }
          else // Show the details of the error in the text details pane
            { 
#ifndef UI_UNISON_CONFIG
              if (strcmp(default_user_config_name, "unison_config") == 0)
              {
                  if(crate_num)
                    sprintf(buffer, "Error %i of %i: Check for configuration errors in file:\n\n  %s\n\n(Problem found with Crate %i: '%s'", selected, num_errors, SystemFileError ? SystemFile_path : user_config_file_path, crate_num, &crate[0]); 
                  else
                    sprintf(buffer, "Error %i of %i: Check for configuration errors in file:\n\n  %s\n\n(Problem found with Crate '%s'", selected, num_errors, SystemFileError ? SystemFile_path : user_config_file_path, &crate[0]); 
                  if(strcmp(slot, "") != 0)
                    sprintf((buffer+strlen(buffer)), ", Slot %s)", &slot[0]);
              }
              else
              {
                  if(strcmp(section, "") != 0)
                  {
                    sprintf(buffer, "Error %i of %i: Check for configuration errors in file:\n\n  %s\n\n(Problem found with section '%s'", selected, num_errors, SystemFileError ? SystemFile_path : user_config_file_path, &section[0]); 
                    sprintf((buffer+strlen(buffer)), ", section %s)", &section[0]);
                  }
              }
#else
              if(strcmp(section, "") != 0)
              {
                sprintf(buffer, "Error %i of %i: Check for configuration errors in file:\n\n  %s\n\n(Problem found with section '%s'", selected, num_errors, SystemFileError ? SystemFile_path : user_config_file_path, &section[0]); 
                sprintf((buffer+strlen(buffer)), ", section %s)", &section[0]);
              }
#endif
              else 
                strcat(buffer, ")");
              strtotextpane(buffer);
            }

        }
      // No detailed listing available
      else 
        {
          if(debug)
            fprintf(stderr, "select_error_callback: No crate, show dummy message.\n");

          if(details_mode == ShowErrorSource)
            sprintf(buffer, "\nNo source details are available for this error.\nSee error message for more info.\n");
          else
            sprintf(buffer, "Error %i of %i: Check for configuration errors in file:\n\n  %s\n\n(See error message for more details.)", selected, num_errors, SystemFileError ? SystemFile_path : user_config_file_path);
          strtotextpane(buffer);
        }        
     }
  else
    {
      strcpy(buffer,  "\nERROR: Couldn't parse the error message!\n");
      strtotextpane(buffer);
    }
}

// Removes all invalid characters in string "p" during processing
void remove_bad_chars(char* p)
{
  char* buffer = (char*)malloc(strlen(p)+1);
  strcpy(buffer, p);

  char* q = buffer;  
  while(*q != '\0')
    {
      if((*q == '(') || (*q == ')') || (*q == ','))
        {
          if(*(q+1) == '\0')
            {
              *q = '\0';
            }
          else
            {
              strncpy(q, (q+1), strlen(q+1));              
              q[strlen(q+1)] = '\0';
            }
        }
      else
        q = q + 1;        
    }

  strcpy(p, buffer);
}

// Grabs the crate/slot info from string "choice" and copies it into crate/slot buffers
void parse_crate_slot(char* choice, char* crate, char* slot, int* crate_num_ptr, int* slot_num_ptr)
{
  char buf[1024+1];
  char *p;
  int crate_num = 0;
  int slot_num = 0;

  ///////////////////////////////////////////////////////////////////
  // Note: The crate/slot format in choice is defined as:
  //
  //          Crate %d (%s), Slot (%d)
  //
  //  All other formats should not be flagged as crate/slot.
  ///////////////////////////////////////////////////////////////////

  if(debug)  
    fprintf(stderr, "parse_crate_slot: enter\n");
  strcpy(crate, "");
  strcpy(slot, "");

  strcpy(buf, choice);
  char* l;
  p = strtok_r(buf, " ", &l); 
  while(p)
    {
      if(debug)
        fprintf(stderr, "parse_crate_slot: token: [%s]\n", p);

      // Look for a real crate data string in the error message
      if((strstr(p, "Crate") || strstr(p, "CRATE") || strstr(p, "crate")) &&
         (!strstr(p, "_CRATE") && !strstr(p, "CRATE_")))
        {
          if(debug)
            fprintf(stderr, "parse_crate_slot: crate token: [%s]\n", p);

          if(strcmp(crate, "") == 0)
            {
              p = strtok_r(NULL, " ", &l);
              if(p && isdigit(*p))
                {
                  crate_num = atoi(p);
                  *crate_num_ptr = crate_num;
                  if(debug)
                    fprintf(stderr, "parse_crate_slot: crate number: [%i]\n", crate_num);

                  p = strtok_r(NULL, " ", &l); // Next field has the crate          
                }

              if(p && (strlen(p) > 1)) // Don't search for single letters, won't work.
                {
                  strcpy(crate, p);
                  if(debug)
                    fprintf(stderr, "parse_crate_slot: GOT CRATE: [%s]\n", crate);
                }
            }
        }

      // Look for the slot data string in the error message
      if(p && (strstr(p, "Slot") || strstr(p, "slot") || strstr(p, "SLOT")))
        {
          if(strcmp(slot, "") == 0)
            {
              p = strtok_r(NULL, " ", &l);
              if(p)
                {
                  strcpy(slot, p);
                  if(debug)
                    fprintf(stderr, "parse_crate_slot: GOT SLOT: [%s]\n", slot);
                }
            }
        }
      
      if(p)
        p = strtok_r(NULL, " ", &l);
    }

  // Remove characters in crate string we don't want
  remove_bad_chars(crate);
  remove_bad_chars(slot);

  // Save the slot number
  p = slot;
  if(isdigit(*p))
    {
      slot_num = atoi(p);
      *slot_num_ptr = slot_num;
    }
  
  if(debug)
    {
      fprintf(stderr, "parse_crate_slot: REAL CRATE: [%s]\n", crate);
      fprintf(stderr, "parse_crate_slot: REAL SLOT:  [%s]\n", slot);
    }
}

// Grab the line number of the specified config file (unified or user_config) containing
// the string specified within the given bounds of the file.
int grab_line_number(char* str, BOOL unified_config, char* upper, char* lower)
{
  int i = 0;
  char buf[10];
  char* ptr;

  // Search for the line number of SystemFile which is at the end of the
  // line in the .pmos_user_config unified config file.
  if(unified_config)
    {
      const char* sysfilestart = "--(SystemFile:";
      char sysfileend = ')';
      ptr = strstr(str, sysfilestart);
      if(ptr)
        {
          ptr = ptr + strlen(sysfilestart);
          while(i<9 && *ptr != sysfileend)
            {
              buf[i] = *ptr;
              i++;
              ptr++;
            }
          buf[i] = '\0';
          return((atoi(&buf[0]))-1);
        }
    }
  else // Find the line in the user_config file
    {
      int line_no = 0;
      int uplen, lowlen;
      int buflen = 0;
      char* cfgbuf = config_buffer;
      char line[MAX_INPUT];
      char strbuf[1024+1];
      char filename[1024+1];

      // Grab the string to search the line number for, terminate it.
      strncpy(strbuf, str, MAX_INPUT-1);
      ptr = &strbuf[0];
      while(*ptr != '\n')
        ptr++;
      *ptr = '\0';

      // Find the lengths of the boundaries
      if(upper && lower)
        {
          uplen = strlen(upper);
          lowlen = strlen(lower);
        }

      // Search the file for this string, and return the line number
      strcpy(filename, user_config_file_path);      
      FILE* config_file = ltxhome_fopen ( filename, "r" );   
      while (fgets(line,(MAX_INPUT-1), config_file) != NULL)
        {
          line_no++;

          // Skip commented lines in search
          ptr = line;
          while (*ptr == ' ')
            ptr++;
          if (ptr && strstr(ptr, "--") == ptr)
            continue; 

          // If we find this data in this line, than this could be the line!
          if(strstr(line, strbuf))
            {
              // Make sure that we're not out of bounds before declaring victory
              if(cfgbuf && (cfgbuf = strstr(cfgbuf, line)))
                {
                  buflen = strlen(cfgbuf);
                  if(upper && lower && ((buflen > uplen) || (buflen < lowlen)))
                    {
                      cfgbuf = cfgbuf + strlen(line);
                      continue; 
                    }
                }

              // This is the line!
              return(line_no-1);
            }
        }
    }

  return(-1);
}

// Searches for the line number of the SystemFile which has an error and returns the
// line number, or "-1" to indicate error.
int find_line_no(char* crate, char* slot, int* crate_num, BOOL unified_config)
{
  char *found_crate=NULL, *found_slot=NULL, *found_next=NULL;
  char myslot[1024+1];
  char mycrate[1024+1];
  char crate_no[1024+1];
  char* buffer;

  if(unified_config)
    buffer = read_unified_config_file();
  else
    buffer = read_user_config_file();

  strcpy(mycrate, crate);
  strcpy(myslot, slot);  
  
  if(debug)
    { 
      if(*crate_num != 0)
        fprintf(stderr, "scroll_to_error: scrolling to crate %i [%s], slot [%s]\n",*crate_num, mycrate, myslot);
      else
        fprintf(stderr, "scroll_to_error: scrolling to crate [%s], slot [%s]\n",mycrate, myslot);
    }

  if(strcmp(mycrate, "") != 0)
    {
      // If we have a crate number specified, look for it first.
      if(*crate_num)
        {
          sprintf(crate_no, "CRATE %i", *crate_num);
          found_crate = strstr(buffer, crate_no); 

          if(debug)
            fprintf(stderr, "scroll_to_error: Found crate number field for %i!\n",*crate_num);
        }

      // We couldn't find the crate num, try to find the trailing crate
      if(found_crate == NULL)
        {
          found_crate = strstr(buffer, mycrate);
        }
    }
  
  if(found_crate != NULL)
    {
      if(debug)
        fprintf(stderr, "scroll_to_error: crate [%s] found...\n",mycrate);
      
      if(strcmp(myslot, "") != 0)
        {
          found_next = get_next_crate_pos(found_crate); 
          found_slot = find_slot_pos(found_crate, found_next, myslot);
        }
      
      if(found_slot)
        {          
          return(grab_line_number(found_slot, unified_config, found_crate, found_next));
        }
      else 
        {
          return(grab_line_number(found_crate, unified_config));
        }
    }

  return(-1);
}

// Loads SystemFile data into the text widget whenever we have crate info to scroll to.)
char* read_unified_config_file()
{
  char line[1024+1];
  char str[1024+1];
  char* ptr;
  
  if(already_read_unified_file)
    return(unified_buffer);

  if(unified_buffer != NULL)
    strcpy(unified_buffer, "\0");
  else
    {
      fprintf(stderr, "Optool Error (config report): couldn't allocate space to read .pmos_user_config!\n");
      return(NULL);
    }

  strcpy(line, "\0");

  strcpy(str, unified_config_file_path);

  FILE* unified_file = ltxhome_fopen ( str, "r" );
  if(unified_file)
    {      
      while (fgets(line,(MAX_INPUT-1), unified_file) != NULL)
        {
          // Skip beginning of line comments and empty lines
          ptr = strstr(line, "--");
          if((ptr && ((strlen(line) - strlen(ptr)) < 10)) || (strcmp(line, "\n") == 0))
            {
              continue;
            }
          if((strlen(unified_buffer) + strlen(line)) > unifiedbufsize)
            {
              unifiedbufsize = unifiedbufsize + 10000;
              unified_buffer = (char*)realloc(unified_buffer, unifiedbufsize);
            }
          strcat(unified_buffer, line);
        }
          
      fclose(unified_file);       
      unified_file = NULL;

      if(unified_buffer != NULL)
        {
          already_read_unified_file = 1;
          return(unified_buffer);
        }
    }

  strcpy(unified_buffer, "\n\n   Couldn't read .pmos_user_config... "); 
  return(unified_buffer);
}

// Loads SystemFile data into the text widget whenever we have crate info to scroll to.)
char* read_SystemFile()
{
  char line[1024+1];
  char str[1024+1];

  if(already_read_system_file)
    return(sysfile_buffer);

  if(sysfile_buffer != NULL)
    strcpy(sysfile_buffer, "\0");
  else
    {
      fprintf(stderr, "Optool Error (config report): couldn't allocate space to read SystemFile!\n");
      strcpy(sysfile_buffer, "\n  ERROR: Couldn't read SystemFile...not enough free memory.\n");
      return(sysfile_buffer);
    }

  if(debug)
    fprintf(stderr, "read_SystemFile: enter for new read. ucssize=%i\n", sysfilebufsize);

  strcpy(line, "\0");

  strcpy(str, SystemFile_path);

  FILE* system_file = ltxhome_fopen ( str, "r" );
  if(system_file)
    {
      while (fgets(line,(MAX_INPUT-1), system_file) != NULL)
        {
          if((strlen(sysfile_buffer) + strlen(line) + 3) > sysfilebufsize)
            {
              sysfilebufsize = sysfilebufsize + 10000;
              sysfile_buffer = (char*)realloc(sysfile_buffer, sysfilebufsize);
            }
          sprintf((sysfile_buffer+strlen(sysfile_buffer)), "   %s", line);
        }
          
      fclose(system_file);       
      system_file = NULL;

      if(sysfile_buffer != NULL)
        {
          already_read_system_file = 1;
          return(sysfile_buffer);
        }
    }

  strcpy(sysfile_buffer, "\n\n   Couldn't read SystemFile... "); 
  return(sysfile_buffer);
}

// Loads user_config data into the text widget whenever we have crate info to scroll to.
char* read_user_config_file()
{
  char line[1024+1];
  char str[1024+1];

  if(already_read_user_config)
    return(config_buffer);

  if(config_buffer != NULL)
    strcpy(config_buffer, "\0");
  else
    {
      fprintf(stderr, "Optool Error (config report): couldn't allocate space to read user_config!\n");
      strcpy(config_buffer, "\n  ERROR: Couldn't read user_config file...not enough free memory.\n");
      return(config_buffer);
    }

  if(debug)
    fprintf(stderr, "read_user_config: enter for new read. ucssize=%i\n", configbufsize);

  strcpy(line, "\0");

  strcpy(str, user_config_file_path);
  if(debug)
    fprintf(stderr, "read_user_config: crate_slot parsed. Searching for user_config:\n[%s]", str);

  FILE* user_config_file = ltxhome_fopen ( str, "r" );
  if(!user_config_file)
    {
      // Try the default user_config file if we can't open the regular one...

      strcpy(str, "/ltx/sys/");
      strcat(str, default_user_config_name);
      strcpy(user_config_file_path, str);
      user_config_file = ltxhome_fopen ( str, "r" );
    }
  if(user_config_file)
    {      
      while (fgets(line,(MAX_INPUT-1), user_config_file) != NULL)
        {
          if((strlen(config_buffer) + strlen(line) + 3) > configbufsize)
            {
              configbufsize = configbufsize + 10000;
              config_buffer = (char*)realloc(config_buffer, configbufsize);
            }
          sprintf((config_buffer+strlen(config_buffer)), "   %s", line);
        }
          
      fclose(user_config_file);       
      user_config_file = NULL;

      if(config_buffer != NULL)
        {
          already_read_user_config = 1;
          return(config_buffer);
        }
    }

  strcpy(config_buffer, "\n\n   Couldn't read user_config file... "); 
  return(config_buffer);
}

// Checks if we have a .pwrup_errors file.
Boolean do_pwrup_errors_exist()
{  
  if(strcmp(pwrup_err_file_path, "") == 0)
    sprintf(pwrup_err_file_path, "%s/%s/%s", ltx_testers, selected_tester, PWRUP_ERR_FILE);

  FILE* pwrup_errs = ltxhome_fopen(pwrup_err_file_path,"r");
  if(pwrup_errs != NULL)
    {
      fclose(pwrup_errs);
      return(TRUE);
    }
  else
    return(FALSE);
}

// Make sure the powerup error is a real error string
Boolean check_pwrup_err_string(char* str, int size)
{
  if((strcmp(str, "") == 0) || (strcmp(str, "\n") == 0))
    return(FALSE);

  // Make sure we have actual characters in the string
  char* p = str;
  for(int i=0; i<size; i++)
    {
      if(*p == '\0')
        return(FALSE);  
      if((*p!='\n') && (isalpha(*p) || (isdigit(*p))) && !(isspace(*p)))
        return(TRUE);
      p++;
    }    
  return(FALSE);
}

// Loads the list of errors into string "errors", keeping track of the number
char* read_pwrup_errors_file(char* errors, int* number_errors)
{
  if(strcmp(pwrup_err_file_path, "") == 0)
    sprintf(pwrup_err_file_path, "%s/%s/%s", ltx_testers, selected_tester, PWRUP_ERR_FILE);

  FILE* pwrup_errs = ltxhome_fopen(pwrup_err_file_path,"r");
  char line[1024+1];
  int local_num_errs = 0;;

  if(debug)
    fprintf(stderr, "\nread_pwrup_errors_file: entered function.\n");

  if(errors != NULL)
    free(errors);
  errors = (char*)malloc(1024);
  strcpy(errors, "\0");

  if(pwrup_errs)
    {
      if(debug)
        fprintf(stderr, "read_pwrup_errors_file: errors found.\n");

      while (fgets(line, MAX_INPUT-1, pwrup_errs) != NULL)
        {
          if(check_pwrup_err_string(&line[0], strlen(line)))
            {
              if(local_num_errs >= 1)
                {
                  errors = (char*)realloc(errors, ((local_num_errs) * 1024));
                  strcat(errors, err_delim);
                }
              strcat(errors, line);
              local_num_errs++;
              
              if(debug)
                fprintf(stderr, "read_pwrup_errors_file: \n[%s]\n at [%i].\n", line, local_num_errs);
            }
        }

      fclose(pwrup_errs);

      *number_errors = local_num_errs;
    }
  else
    {
      *number_errors = 0;
      free(errors);
      errors = NULL;
    }

  if(debug)
    {
      fprintf(stderr, "read_pwrup_errors_file: number errors [%i].\n", *number_errors);
      if(errors)
        fprintf(stderr, "read_pwrup_errors_file: errors\n[%s].\n", errors);
    }

  return(errors);
}  

// Callback for "help" button in Config Report Dialog
static void config_help_callback(Widget, XtPointer, XtPointer call_data)
{  
  XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *)call_data;

  const char* tmp_filename = "/tmp/ltx_help_file_garb";

  // Using this text here instead of a help file in the build, so that we can do customized
  // help files in the future when the tool is enhanced.

  const char* the_text = "\n --- Tester Configuration Error Report Help ---\n\n\n  Summary:\n\n  This tool is meant to assist in the identification and analysis of tester \n  configuration errors. If any errors were encountered during tester powerup,\n  they are included in the error list pane. Clicking on an error message\n  will find and display the source of the error in the config files. If no \n  errors were found, the error list will be empty.\n\n\n  Instructions:\n\n  1. Click on an error message in the \"Error List\" pane.\n  2. The problem corresponding the selected error will be displayed in the \n     details window.\n  3. Changing the toggle to \"Show Error Source\" will display the source of the \n     error in the offending file.\n\n";

  FILE* the_file = fopen(tmp_filename, "w");
  fprintf(the_file, "%s", the_text);
  fclose(the_file);

  ShowHelpFile(config_form, tmp_filename, cbs->event);

  system( "rm /tmp/ltx_help_file_garb" ); // run command


}

// Dismiss callback for Config Report Dialog
static void dismiss_config_callback(Widget, Widget w, XtPointer)
{
  already_read_user_config = 0;
  already_read_system_file = 0;
  already_read_unified_file = 0;
  XtUnmanageChild(w);
}

void get_config_file(char* choice)
{
    char* config_pos = strstr(choice, "ERROR - in file");
    if (!config_pos)
        return;

    char buf[1024+1];
    strcpy(buf, config_pos + 16);
    char* l;
    char* p = strtok_r(buf, " ", &l);
    if(p && (strcmp(p, "unison_config") == 0 || strcmp(p, "user_config") == 0))
    {
        if (strcmp(p, default_user_config_name) != 0)
            strcpy(default_user_config_name, p);
    }
}

void parse_section_slot(char* choice, char* section, char* slot)
{
    char buf[1024+1];
    char *p;
    
    ///////////////////////////////////////////////////////////////////
    // Note: The sectione/slot format in choice is defined as:
    //
    //          section [%s] slot (%d)
    //
    //  All other formats should not be flagged as section/slot.
    ///////////////////////////////////////////////////////////////////

    if(debug)  
        fprintf(stderr, "parse_section_slot: enter\n");
    
    strcpy(section, "");
    strcpy(slot, "");
    
    strcpy(buf, choice);
    char* l;
    p = strtok_r(buf, " ", &l); 
    while(p)
    {
        if(debug)
            fprintf(stderr, "parse_section_slot: token: [%s]\n", p);
        
        // Look for a real section data string in the error message
        if(p && strcmp(p, "section") == 0)
        {
            if(debug)
                fprintf(stderr, "parse_section_slot: section token: [%s]\n", p);
            
            if(strcmp(section, "") == 0)
            {
                p = strtok_r(NULL, " ", &l);
                if(p && (strlen(p) > 1)) // Don't search for single letters, won't work.
                {
                    strcpy(section, p);
                    if(debug)
                        fprintf(stderr, "parse_section_slot: GOT section: %s\n", section);
                }
            }
        }
        // Look for the slot data string in the error message
        if(p && (strcmp(p, "Slot") == 0 || strcmp(p, "slot") == 0 || strcmp(p, "SLOT") == 0))
        {
            if(strcmp(slot, "") == 0)
            {
                p = strtok_r(NULL, " ", &l);
                if(p)
                {
                    strcpy(slot, p);
                    if(debug)
                        fprintf(stderr, "parse_section_slot: GOT SLOT: %s\n", slot);
                }
            }
        }
        if(p)
            p = strtok_r(NULL, " ", &l);
    }
}

void scroll_sec_to_line(char* section, char* slot, BOOL unified_config)
{    
  XmTextPosition pos;
  int line = find_sec_line_no(section, slot, unified_config);

  if(line > 0)
    {
      if(unified_config)
        strtotextpane(read_SystemFile());
      else
        strtotextpane(read_user_config_file());

      XmTextScroll(text_pane, line);
      pos = XmTextGetTopCharacter(text_pane);
      XmTextReplace(text_pane, pos, pos+2, const_cast<char*>("->"));
    }
  else
    strtotextpane("\nNo source details are available for this error.\nSee error message for more info.\n");
}


int find_sec_line_no(char* section, char* slot, BOOL unified_config)
{
  char myslot[1024+1];
  char mysection[1024+1];
  char* buffer;

  if(unified_config)
    buffer = read_unified_config_file();
  else
    buffer = read_user_config_file();

  char* uc_buffer = new char[strlen(buffer)+1];
  strcpy(uc_buffer, buffer);

  strcpy(mysection, section);
  strcpy(myslot, slot);  

  int iLineNm = 0;

  char* section_pos = NULL;
  char* comment_pos = NULL;
  char* slot_pos = NULL;

  char* l;
  char* line = strtok_r(uc_buffer, "\n", &l); 

  bool bFound = false;

  while(line)
  {
      if (!section_pos)
      {
          section_pos = strstr(line, mysection);
          if (section_pos)
          {
              comment_pos = strstr(line, ";");
              if (comment_pos && comment_pos < section_pos)
              {
                  comment_pos = NULL;
                  section_pos = NULL;
              }
              else
              {
                  bFound = true;
                  comment_pos = NULL;
              }
          }
      }
      else if (section_pos && !slot_pos)
      {
          slot_pos = strstr(line, myslot);
          if (slot_pos)
          {
              comment_pos = strstr(line, ";");
              if (comment_pos && comment_pos < slot_pos)
              {
                  comment_pos = NULL;
                  slot_pos = NULL;
              }
              else
              {
                  bFound = true;
                  comment_pos = NULL;
                  break;
              }
          }
      }
      line = strtok_r(NULL, "\n", &l); 
      iLineNm ++;
  }
  delete []uc_buffer;
  if (!bFound)
      iLineNm = -1;

  return iLineNm;
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//
