// diagnostics.cxx  -   source for Diagnostics Control Panel for Operator Tool
//
//            Copyright (unpublished) 1991-2006, LTX Corporation, Norwood, MA
//                       All rights reserved.
//
// Revision History:
//    (see tif.cxx for old revision history)
//
//    yy-mm-dd  user   comments
//
//    06-10-31  LewM   SPR110521 : Stop using "t" after XtFree(t) in setAllDiags().
//                                 Fixed a couple of compiler warnings.
//    04-02-24  phan   SPR82838  : Removed .dcv extension. All Diags will now assume .eva extensions.
//    02-08-21  ming   LTXun22988: Dimmed out power_test for VX4.
//    02-08-14  ming   LTXun22846: Added VX4 related stuff.
//    02-04-16  bji    LTXun20403: Replaced checker_result opvar with TestProgData.LastBin
//    02-02-11  ming   LTXun20017: Changed to load dig_ctmu_ck.eva instead of .dcv.
//    02-02-26  bji    LTXun19705: Added support for Quick Check
//    01-09-04  ming   LTXun17658: vx500 checkers directory changed from vx500 to vx3.
//    01-06-19  phu    LTXun15182: Tester name and head are included in diag summary.
//    01-04-13  ming   LTXun16359: "execute" state added for util checkers.
//    01-03-14  ming   LTXun15579: New IUs for VX3 added.
//    01-03-11  ming   LTXun15579: VX3 order; Digital checkers groups.
//    01-02-28  ming   LTXun15774: digital checkers re-grouping.
//    01-01-07  vas    Added EVX_VX4 digital crate type.
//    01-01-03  ming   LTXun13208: ACLK and CTMU all moved to DIGITAL.
//    00-12-18  ming   LTXun14804: setAllDiags changed to check new digital checkers.
//    00-02-16  stp    LTXun09256-Grayed th_connect_ck for HF Test head
//    98-06-22  zim    Created (ported tifDiag.cxx from tif to optool)
//

#include <values.h>

#include <cstdint>

#include <Xm/TextF.h>
#include <Xm/RowColumn.h>
#include <Xm/ScrolledW.h>
#include <Xm/MessageB.h>

#include "include/util.h"
#include "include/colormap.hxx"
#include "include/tkn.h"
#include "include/printer_chooser.hxx"
#include "include/ltxprint.hxx"

#include <diagloginfo.hxx>
#include <diagnostics.hxx>
#include <info.hxx>
#include <optool.hxx>
#include <pathname.hxx>
#include <program.hxx>
#include <streams.hxx>
#include <testhead.hxx>
#include "include/inv_comm_defs.h" //Common inventory related definition

// Supports confirmation dialog for powerup errors
#include <help.hxx>

//              external Global Data
extern EVX_DIGITAL_CRATE_TYPE digCrate;// defined in optool.cxx
extern Boolean do_pwrup_errors_exist(); // defined in help.cxx
extern Boolean diagnostics_panel; // SPR165818 sbadalya
extern bool protectedProgram;

//                  Global Data

//data structure to keep all the information about all cal/ck programs

typedef enum
{
  UNDEFINED,
  CHECKER,
  CAL,
  UTILITY,
  EXTENDED,
  USER_DEFINED
} PROG_TYPE;

typedef struct checkers {
    DIAG_LOG_INFO  *logInfo;
    PROG_TYPE      type;
    char           path[MAX_CHCKR_PATH];
    char           andList[MAX_LEN+1];
    char           orList[MAX_LEN+1];
    char           notList[MAX_LEN+1];
    char           reference[MAX_LEN+1];
    char           testerList[MAX_LEN+1];
    Boolean        enabled;
} CHECKERS_INFO;


CHECKERS_INFO  checkersInfo[MAXCHECKER];

PanelMode current_panel_mode = ProductionPanelMode;

int continueRun = False;
int stop_flag = False;
int running = False;
int index_changed = True;
int load_done = False;
int load_failed = False;
int unload_done = False;
int unload_failed = False;
int run_done = False;
int run_diags_incomplete = False;

int use_scm_chans_only = 0;     // Only true (1) if we add checkers to the queue
                                // through Quick Check or via the SCM menu
int prog_index;
int phase=0;
int checkerCount = 0;     // Total checkers found
int tmCount;              //number of TMs
int iuCount;              // number of instruments found in the iu_data file
int queue_num = 0;
int undo_num = 0;         //number of items that must be placed in the queue
int prev_queue_num = 0;
int empty_progs = 0;      //number of empty widgets that were managed
                            //to make the row column widget work right
int num_columns = 2;

int queueList[MAXCHECKER];
int undoList[MAXCHECKER];
int sumList[MAXCHECKER];

// The following is a holdover from tif (where it was called tif_debug).
// TODO: replace diag_debug messages with PrintTimeMessage statements like
// those used throughout the rest of the optool code.
int diag_debug = NO;
int scm_debug = NO;

char loaded_prog[256];

XtWorkProcId startWorkProc = 0;

typedef struct list_widget {
    Widget   textW;
    int      selected;
    char     prev_text[MAX_LEN];
    Pixel    prev_bg, prev_fg;
    Boolean  info_saved;
} LIST_WIDGET;

LIST_WIDGET  widgetList[MAXCHECKER];

Widget queueRc;

char current_col_val[MAX_LEN] = "2";

Boolean show_hidden_diags = FALSE;

char view_value[MAX_LEN] = "all";
char select_value[MAX_LEN] = "all";
char column_value[MAX_LEN] = "auto";
char run_value[MAX_LEN] = "all";
char output_value[MAX_LEN] = "fail";
char checker_value[MAX_LEN] = "complete";
char dlist_value[MAX_LEN] = "off";
char dlog_value[MAX_LEN] = "off";
char stop_fail_value[MAX_LEN] = "no";
char current_prog[NAME_LEN] = "";
char flagged_output_value[NAME_LEN] = "off";

char *iu_list[MAXTM * 2];
char *tm_list[MAXTM];

char *diagfmt = (char *) ltx_transform_path("/ltx/testers/%s/user_data/diag_%s_%d");

BOOL powerup_check = TRUE; // Determines whether or not we care about powerup errors

extern char fail_limit_value[MAX_INPUT];
extern char max_line_value[MAX_INPUT];

//               Local Function Declarations

static int     queueCmp(const void *i, const void *j);
static void    selectOne(Widget w, XEvent *,String *, Cardinal *);
static void    selectExtend(Widget w, XEvent *,String *, Cardinal *);
static void    do_add_all(Boolean do_cals);
static void    do_add_all_extended(Boolean do_cals);
static void    changeQueueContent(char *status);
static void    cleanupQueue();
static void    displayProgs();
static void    diag_summary ();
static void    diag_clrSummary ();
static void    copy_summary(char *filename);
static void    printer_for_summary(Widget w);
static void    print_summary(void *, char *printer_name);
static void    do_unload(EVXA::WAIT_MODE wait);
static void    set_program_variables();
static int     prepare_load(EVXA::WAIT_MODE unload_mode);
static Boolean run_diags(XtPointer);
static void    reset_diag_panel(Boolean full_restart);
static int     sumSort(const void *i, const void *j);
static void    get_run_info();
static int     checkLoadedprogram(EVXA::WAIT_MODE unload_mode);
static int     popupWarningDialog (const char *msg);
static void    loadWarning_CB (Widget , XtPointer client_data, XtPointer call_data);
static void    save_queue_widget_info();
static void    restore_queue_widget_info();
static void    apply_dlog_status();
static void    apply_dlist_status();
       void    set_diag_opvars();
static Boolean check_all_enabled_list(char* list);
static Boolean check_any_enabled_list(char* list);
static void    apply_checker_status();
static void    apply_single_checker_status(CHECKERS_INFO* info);
static void    add_items_to_tm_list(char* list);
static void    set_prog_type(CHECKERS_INFO* info, char* type_str, char* name);
static void    set_group_status(const char* name, Boolean status);
static void    set_IU_group_status(Boolean status);
static void    set_TM_group_status(Boolean status);
static void    show_pwrup_err_confirm_dialog();

// Debugging

//
//                          Routines
//

//-h- void show_diag_panel()
void show_diag_panel()
{
    if(current_panel_mode != DiagPanelMode)
    {
        STS sts;
        current_panel_mode = DiagPanelMode;

        // get TM configuration data and previous diagnostics results for this
        // tester and head...
        checkTMs(testhead->getName());
        getDiagLogInfo(testhead->getName(), testhead->getHead(), sts);
        if ( !sts.ok () )
            printf("Cannot initialize diagnostic log information: %s\n",
                    sts.msg());

        // disable production summary stream for optool clients...
        set_stream_for_clients(SUM, EVXA::OFF);

		const char *headType = EVXA::getHeadType(testhead->getName(), testhead->getHead());
		if (headType && (strncmp(headType, "HF",2) == 0))  // HF and HFi
		    post_new_panel("diagPanel");
		else
		{
			//change option labels: "Dlog:" to "STDF:" and "Dlist:" to "DataViewer:"
			const char *optionIdArr[2] = {"Diag_dlog","Diag_dlist"};
			const char *newLabelArr[2] = {"STDF:","DataViewer:"};
			for (unsigned int i = 0; i < 2; i++)
			{
				Widget somb = uic->getOptionId((char *)optionIdArr[i]); // get the option menu
				if (somb)
				{
					if ( XmIsRowColumn(somb) ) // check widget type == XmRowColumn
					{
						unsigned char sombt = XmWORK_AREA;
						XtVaGetValues(somb, XmNrowColumnType, &sombt, NULL);
						if (sombt == XmMENU_OPTION) // check widget type == XmMENU_OPTION.
						{
							Widget labelg = XmOptionLabelGadget ( somb ); // get the label gadget
							if (labelg)
							{
								XmString mystr = XmStringCreateSimple((char *)newLabelArr[i]); // create the new label
								XtVaSetValues( labelg, XmNlabelString, mystr, NULL); // and set it
								XmStringFree(mystr);
								XtManageChild(somb); // update the parent widget too.
							}
							if (i == 0)  //with STDF label, hide "Fails Only" entry
							{
								Widget submenu = NULL;  // widget for popup menu
                				XtVaGetValues( somb, XmNsubMenuId, &submenu, NULL ); // get popup menu from optionmenu
                				if (submenu)
                				{
                     				int hide_entry = 2;  // <--- this is the entry number you want to hide
                     				int numc = 0;  // number of children in the popup menu
                     				Widget *children = NULL;  // widgets in the popup menu
                     				XtVaGetValues ( submenu, XmNchildren, &children, XmNnumChildren, &numc, NULL );
                     				if ( children && hide_entry < numc )   // check to make sure
                     				{
                         				XtUnmanageChild (children[hide_entry]); // hide this entry
                     				}
                				}
							}
						}
					}
				}
			}
        	post_new_panel("diagPanel");
		}
        if (diagnostics_panel) // SPR165818 sbadalya
        {
            uic->unmanageButtonGroup("diag_panel_btn");
        }
        uic->manageButtonGroup("prod_panel_btn");
        uic->unmanageButtonGroup("prod_btn");
        // uic->setSensitivity("prodGroup", (Boolean) False);
        uic->setSensitivity("prod_prg_loaded", (Boolean) False);
        uic->setSensitivity("diagGroup", (Boolean) True);
        uic->setSensitivity("noDiagGroup", (Boolean) False);
        uic->setSensitivity("noprog", (Boolean) False);

        if (!running)
        {
            uic->setSensitivity("startCont", (queue_num > 0));
            uic->setSensitivity("stop", (queue_num > 0));
            uic->setSensitivity("oneProg", (queue_num == 1));
        }
    }

    short tkn_typ = tkn_get();
    if(tkn_typ != TKN_EOL)
    {
      if((strstr(tkn_cur_tok.str, "-disable_powerup_error_check")) ||
         (strstr(tkn_cur_tok.str, "-disable_pwrup_error_check")) ||
         (strstr(tkn_cur_tok.str, "-no_pwrup_check")) ||
         (strstr(tkn_cur_tok.str, "-dpec")) ||
         (strstr(tkn_cur_tok.str, "-disable_pwrup_err_chk")))
        powerup_check = FALSE;
    }
    else
      powerup_check = TRUE;

    // If powerup errors exist, display the dialog to either view them or continue.
    if(powerup_check && do_pwrup_errors_exist())
      show_pwrup_err_confirm_dialog();
}

//-h- void set_diag_panel_tester_ready()
void show_diag_panel_tester_ready()
{
    if(current_panel_mode == DiagPanelMode && !running)
    {
        uic->setSensitivity("startCont", (queue_num > 0));
    }
}

//-h- void do_view()
//
void do_view()
{
    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING, "Program run in progress. View setting may not be changed at this time.\n");
        return;
    }

    short tkn_typ = tkn_get();
    if(tkn_typ != TKN_EOL)
    {
        strcpy(view_value, tkn_cur_tok.str);
        if (diag_debug)
            errMgr->issue (ERR_INFO,
                           "In do_view with '%s' argument\n",
                           tkn_cur_tok.str);
        displayProgs();
    }
}

//-h- void do_show_hidden_diags()
//
//
void do_show_hidden_diags()
{
  char buffer[MAXPATHLEN];

  //if a program is already running and we get this command from the
  //command line, do not allow it.
  if (running)
    {
      errMgr->issue(ERR_WARNING, "Program run in progress. Show diag settings may not be changed at this time.\n");
      return;
    }

  short tkn_typ = tkn_get();
  if(tkn_typ != TKN_EOL)
    {
      strcpy(buffer, tkn_cur_tok.str);
      if (diag_debug)
        errMgr->issue (ERR_INFO,
                       "In show_diags with '%s' argument\n",
                       tkn_cur_tok.str);

      if(strcasecmp(buffer, "active") == 0)
        show_hidden_diags = FALSE;
      else
        show_hidden_diags = TRUE;

      checkTMs(testhead->getName());
    }
  else
    {
        printf("USAGE:\n show_diags <active || all> \n");
        return;
    }
}

//-h- void do_columns()
//
//
void do_columns()
{
    int   col;
    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. Column number may not be changed at this time.\n");
        return;
    }

    short tkn_typ = tkn_get();
    if(tkn_typ != TKN_EOL)
    {
        //num_columns is set in set_columns for auto value
        if (!strcmp (column_value, "auto") )
            col = num_columns;
        else
            col = atoi(column_value);
        if (diag_debug)
            errMgr->issue (ERR_INFO,
                           "In do_columns, column_value is: %s\n", column_value);

        if (!strcmp(tkn_cur_tok.str, "+"))
        {
            if (col < 6)
            {
                col++;
                sprintf(column_value, "%d", col);
            }
            else
                errMgr->issue(ERR_WARNING,
                              "Number of columns may be not be increased. The Max. number of columns is 6\n");
        }
        else
            if (!strcmp(tkn_cur_tok.str, "-"))
            {
                if (col >= 2)
                {
                    col--;
                    sprintf(column_value, "%d", col);
                }
                else
                    errMgr->issue(ERR_WARNING,
                                  "Number of columns may be not be decreased. The Min, number of columns is 1\n");
            }
            else
            {
                // if it is not auto, check to see if it is a valid number of
                // columns
                if ( strcmp (tkn_cur_tok.str, "auto") )
                {
                    col = atoi(tkn_cur_tok.str);
                    if ( col < 1 || col > 6 )
                    {
                        printf("'%s' is not a valid value for number of columns\n",
                               tkn_cur_tok.str);
                        return;
                    }
                }
                strcpy(column_value, tkn_cur_tok.str);

            }

        displayProgs();
    }
    else
        printf("USAGE:\n column <number>\n");
}

//-h- void do_select()
//
void do_select()
{
    int     temp_num, i;
    int     tempList[MAXCHECKER];
    short   tkn_typ = tkn_get();

    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. Selection may not be changed at this time.\n");
        return;
    }


    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE:\n select <all | fails_only | pass_only | out_date>\n");
        return;
    }
    strcpy(select_value, tkn_cur_tok.str);
    if (diag_debug)
        errMgr->issue (ERR_INFO,
                       "In do_select, select value is: %s\n",
                       select_value);

    temp_num = queue_num;
    for (i=0; i<queue_num; i++)
        tempList[i] = queueList[i];

    queue_num = 0;

    //only put those, which have the selected result
    for (i=0; i<temp_num; i++)
        if (checkersInfo[tempList[i]].logInfo->check_select(select_value))
            queueList[queue_num++] = tempList[i];

    if (queue_num > 0)
    {
        //unset the undo list everytime the contents of the queue changes
        undo_num = 0;
        qsort((char *) queueList, queue_num, sizeof(int), queueCmp);

        uic->setSensitivity("noProg", (Boolean) True);
        uic->setSensitivity("stop", (Boolean) False);
        uic->setSensitivity("grayOnUndo", (Boolean) True);
        if (queue_num == 1)
        {
            uic->setSensitivity("oneProg",(Boolean) True );
        }
        else
        {
            uic->setSensitivity("oneProg", (Boolean) False);
        }
        displayProgs();
    }
    else
    {
        cleanupQueue();
        uic->setSensitivity("noProg", (Boolean) False);
        uic->setSensitivity("oneProg", (Boolean) False);
        uic->setSensitivity("undo", (Boolean) True);
        uic->setSensitivity("grayOnUndo", (Boolean) False);
    }
}


//-h- void do_list_selections()
void do_list_selections()
{
    printf ("Select    %s\nView      %s\nColumn    %s\n",
            select_value, view_value, column_value);
}

//-h- void setAndDisplay()
void setAndDisplay()
{
    int  i;

    if (queue_num > 0)
    {
        for (i=0; i<empty_progs; i++)
        {
            XtUnmanageChild(widgetList[prev_queue_num+i].textW);
        }
        if (queue_num == 1)
        {
            uic->setSensitivity("oneProg", (Boolean) True);
        }
        else
        {
            uic->setSensitivity("oneProg", (Boolean) False);
        }
        uic->setSensitivity("noProg", (Boolean) True);
        uic->setSensitivity("stop", (Boolean) False);
        uic->setSensitivity("undo", (Boolean) True);
        displayProgs();
    }
    else //queue_num == 0
    {
        cleanupQueue();
        uic->setSensitivity("noProg", (Boolean) False);
        uic->setSensitivity("oneProg", (Boolean) False);
        uic->setSensitivity("undo", (Boolean) True);
        uic->setSensitivity("grayOnUndo", (Boolean) False);
    }
}

//-h- do_remove()
void do_remove()
{
    int   i,j;

    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. No program may be removed\n");
        return;
    }

    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("Remove command requires a program name OR an option\n");
        return;
    }

    if (diag_debug)
        errMgr->issue (ERR_INFO,
                       "In do_remove with '%s' argument\n",
                       tkn_cur_tok.str);

    prev_queue_num = queue_num;
    //if a program name is given to be removed
    if (strstr (tkn_cur_tok.str, "_cal") || strstr (tkn_cur_tok.str, "_ck") )
    {
        j = 0;
        queue_num = 0;
        for (i=0; i<prev_queue_num; i++)
        {
            if ( checkersInfo[queueList[i]].logInfo->cmp(tkn_cur_tok.str) )
            {
                //leave it there or move it to the proper place
                //in the new queue
                if (i != j)
                    queueList[j] = queueList[i];
                queue_num++;
                j++;
            }
        }
        setAndDisplay();
    }
    else
        if (!strcmp (tkn_cur_tok.str, "undo"))
        {
            if (undo_num == 0)
            {
                errMgr->issue (ERR_WARNING,
                               "Undo command can be issued after a 'remove' command only\n");
                return;
            }

            for (i=0; i<undo_num; i++)
                queueList[i] = undoList[i];
            queue_num = undo_num;
            undo_num = 0;
            uic->setSensitivity("undo", (Boolean) False);
            uic->setSensitivity("grayOnUndo", (Boolean) True);
            if (queue_num > 0)
            {
                uic->setSensitivity("noProg", (Boolean) True);
                uic->setSensitivity("stop", (Boolean) False);

                if (queue_num == 1)
                {
                    uic->setSensitivity("oneProg", (Boolean) True);
                }
                else
                {
                    uic->setSensitivity("oneProg", (Boolean) False);
                }
                displayProgs();
            }
        } //if (!strcmp (tkn_cur_tok.str, "undo"))
        else
        {
            for (i=0; i<queue_num; i++)
                undoList[i] = queueList[i];

            undo_num = queue_num;
            if (!strcmp (tkn_cur_tok.str, "all"))
            {
                queue_num = 0;
                uic->setSensitivity("noProg", (Boolean) False);
                uic->setSensitivity("oneProg", (Boolean) False);
                cleanupQueue();
                //Ungray the undo button
                uic->setSensitivity("undo", (Boolean) True);
                //gray all other buttons in remove menu
                uic->setSensitivity("grayOnUndo",(Boolean) False );
            }
            else // all other items in the remove list
            {
                changeQueueContent(tkn_cur_tok.str);
                setAndDisplay();
            }
        }
}

//-h- do_diag_checker()
void do_diag_checker()
{
    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE:\n diag_checker <complete | functional | diagnostics>\n");
        return;
    }
    strcpy(checker_value, tkn_cur_tok.str);
    uic->setOptionHistory("diag_checker", checker_value);
}


//-h- do_diag_continue()
void do_diag_continue()
{
    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. A different program may not be selected to continue at this time.\n");
        return;
    }

    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("Continue command requires a program name\n");
        return;
    }

    PrintTimeMessage("%s: in do_diag_continue with program '%s'\n",
                     application_name, tkn_cur_tok.str);

    uic->setSensitivity("stop",  (Boolean) True);
    uic->setSensitivity("startCont", (Boolean) False);
    uic->setSensitivity("noDiagRun", (Boolean) False);
    running = True;

    for (int i=0; i<queue_num; i++)
    {
        if ( !strcmp(checkersInfo[queueList[i]].logInfo->get_name(),
                     tkn_cur_tok.str) )
        {
            phase = 0;
            prog_index = i;
            load_done = False;
            load_failed = False;
            unload_done = False;
            unload_failed = False;
            run_done = False;
            continueRun = True;
            index_changed = True;
            startWorkProc = XtAppAddWorkProc(app_context,
                                             (XtWorkProc)run_diags, NULL);
            PrintTimeMessage("%s: in do_diag_continue - added WorkProc %d\n",
                             application_name, startWorkProc);
            return;
        }
    }
}



//-h- do_diag_dlist()
void do_diag_dlist()
{
  short tkn_typ = tkn_get();
  if(tkn_typ == TKN_EOL)
    {
      printf("USAGE: \n diag_dlist <off | all | fails_only>\n");
      return;
    }
  strcpy(dlist_value, tkn_cur_tok.str);
  uic->setOptionHistory("diag_dlist", dlist_value);
}

//-h- do_diag_dlog()
void do_diag_dlog()
{
    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE: \n diag_dlog <off | all | fails_only>\n");
        return;
    }
    strcpy(dlog_value, tkn_cur_tok.str);
    uic->setOptionHistory("diag_dlog", dlog_value);
}

//-h- static void save_queue_widget_info()
// Save the text and colors of the current queue text widget so they can be
// restored later (e.g., after the program has finished loading, running, or
// unloading).
//
static void save_queue_widget_info()
{
    char *text_ptr;
    XtVaGetValues(widgetList[prog_index].textW,
                  XmNvalue, &text_ptr,
                  XmNbackground, &(widgetList[prog_index].prev_bg),
                  XmNforeground, &(widgetList[prog_index].prev_fg),
                  NULL);
    strcpy(widgetList[prog_index].prev_text, text_ptr);
    XtFree(text_ptr);
    widgetList[prog_index].info_saved = True;
}

//-h- static void restore_queue_widget_info()
// Restore the previous text and colors for the current queue text widget.
//
static void restore_queue_widget_info()
{
    if (!widgetList[prog_index].info_saved)
        return;

    XtVaSetValues(widgetList[prog_index].textW,
                  XmNvalue, widgetList[prog_index].prev_text,
                  XmNbackground, widgetList[prog_index].prev_bg,
                  XmNforeground, widgetList[prog_index].prev_fg,
                  XmNcolumns, (short) strlen(widgetList[prog_index].prev_text),
                  NULL);

    widgetList[prog_index].info_saved = False;
}


//-h- do_diag_load()
void do_diag_load()
{
    EVXAStatus  stat;
    char        text_value[MAX_LEN];

    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. Load program may not be proceeded at this time.\n");
        return;
    }

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In do_diag_load\n");

    //if there is only one program selected in the queue, do load
    if (queue_num == 1)
    {
        prog_index = 0;
        //save the widget information before changing it to "Loading ..."
        save_queue_widget_info();

        strcpy(current_prog,
               checkersInfo[queueList[prog_index]].logInfo->get_name() );
        switch (prepare_load(EVXA::WAIT))
        {
          case 0:
            //some problem occured, we are not loading
            return;
          case 1:
            //program is already loaded, nothing more to do
            return;
          case 2:
          case 3:
            sprintf(text_value, "Loading %s",current_prog);
            XtVaSetValues(widgetList[prog_index].textW,
                          XmNvalue, text_value,
                          XmNbackground,
                          NameToPixel(widgetList[prog_index].textW,
                                      "white"),
                          XmNforeground,
                          NameToPixel(widgetList[prog_index].textW, "red"),
                          XmNcolumns, (short) strlen(text_value),
                          NULL);

            PrintTimeMessage("%s: in do_diag_load - loading program %s\n",
                             application_name, current_prog);
            program->clearStatus();
            uic->setSensitivity("startCont", (Boolean) False);
            stat = program->load(checkersInfo[queueList[prog_index]].path,
                                 EVXA::NO_WAIT, EVXA::NO_DISPLAY);
            if (stat == EVXA::OK)
            {
                HString info = "Loading program ";
                info += checkersInfo[queueList[prog_index]].path;
                set_program_load_status(Requested); // internally will call turn_off_envision_tools
                update_progress_bar("Load", info);
                uic->setSensitivity("noDiagRun", (Boolean) False);
            }
            else
            {
                printf("Unsuccessful loading program %s\n",
                       checkersInfo[queueList[prog_index]].path);
                printf("Problem with program load: %s\n",
                       program->getStatusBuffer());
                program->clearStatus();
                restore_queue_widget_info();
            }
            break;
          default:
            break;
        }
    }
    else
        printf("diag_load command is not valid when there's no or more than one program selected in the queue\n");
}

//-h- do_diag_flagged_output()
void do_diag_flagged_output()
{
    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE: \n diag_flagged_output <on|off>\n");
        return;
    }
    strcpy(flagged_output_value, tkn_cur_tok.str);
    uic->setOptionHistory("diag_flagged_output", flagged_output_value);
}



//-h- do_diag_output()
void do_diag_output()
{
    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE: \n diag_output <min | all | fail>\n");
        return;
    }
    strcpy(output_value, tkn_cur_tok.str);
    uic->setOptionHistory("diag_output", output_value);
}


//-h- do_diag_run_mode()
void do_diag_run_mode()
{
    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE: \n diag_run_mode <step | all | loop <Number> >\n");
        return;
    }
    strcpy(run_value, tkn_cur_tok.str);
    uic->setOptionHistory("diag_run_mode", run_value);
}


//-h- do_diag_stop()
void do_diag_stop()
{
    uic->setSensitivity("stop",  (Boolean) False);
    running = False;
    stop_flag = True;
    errMgr->issue (ERR_INFO,"Run will stop after current program execution terminates\n");
}


//-h- do_diag_fail()
void do_diag_fail()
{
    short tkn_typ = tkn_get();
    if(tkn_typ == TKN_EOL)
    {
        printf("USAGE: \n diag_stop_on_fail <yes | no>\n");
        return;
    }
    strcpy(stop_fail_value, tkn_cur_tok.str);
    uic->setOptionHistory("diag_stop_on_fail", stop_fail_value);
}



//-h- do_diag_summary()
void do_diag_summary()
{
    Widget w = toplevel;
    short tkn_typ = tkn_get();

    if (diag_debug)
        errMgr->issue (ERR_INFO,
                       "In do-diag_summary with '%s' argument\n",
                       tkn_cur_tok.str);

    if (tkn_typ != TKN_EOL)
    {
        if (!strcmp (tkn_cur_tok.str, "optool"))
            diag_summary();
        else
            if (!strcmp (tkn_cur_tok.str, "file"))
            {
                tkn_get();
                copy_summary(tkn_cur_tok.str);
            }
            else
                if (!strcmp (tkn_cur_tok.str, "printer"))
                {
                    printer_for_summary(w);
                }
                else
                    if (!strcmp (tkn_cur_tok.str, "clear"))
                        diag_clrSummary();
                    else
                        printf("Destination '%s' is not an acceptable destination for printing summary\n", tkn_cur_tok.str);
    } //end if
    else
        printf("diag_summary command requires a destination (Operator Tool, file, or printer\n");
}


//-h- do_diag_unload()
void do_diag_unload()
{
    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. Unload program may not be proceeded at this time.\n");
        return;
    }

    //if there is only one program selected in the queue, do unload
    //no, no, no, ......... Unload should just unload the current program that loaded, so doesn't matter
    //if diagnostics or not, doesn't matter how many programs are selected, doesn't matter which program
    //is loaded - yux 07/01/2003

    if ( /*queue_num == 1
         && */program->isProgramLoaded()
              /*&& strcmp(loaded_prog, program->getProgramName()) == 0*/)
    {
        uic->setSensitivity("noDiagRun", (Boolean) False);
        uic->setSensitivity("startCont", (Boolean) False);
        do_unload(EVXA::NO_WAIT);
    }
    else
        printf("diag_unload command is valid ONLY when a program is loaded \nand there is one program selected in the queue\n");
}

//-h- void set_columns(Dimension width)
void set_columns(Dimension width)
{
    short num_rows;     //Because the widgets are placed from left to right,
    //we actually set the number of rows for XmNnumColumns
    int   curr_col;

    if (!strcmp(column_value, "auto"))
    {
        Dimension w;
        XtVaGetValues(XtParent(queueRc),
                      XmNwidth, &w,
                      NULL);

        curr_col = (int)(w / width);
    }
    else
        curr_col = atoi(column_value);

    if (curr_col == 0)
    {
        num_rows = (short)queue_num;
        num_columns = 1;
    }
    else
    {
        num_columns = curr_col;
        num_rows = (short) (queue_num / curr_col);

        int remainder = queue_num % curr_col;
        if (remainder != 0)
        {
            num_rows++;
            empty_progs = curr_col - remainder;
        }
    }
    XtVaSetValues(queueRc,
                  XmNnumColumns, num_rows,
                  NULL);
}

//-h- do_quick_chk()
void do_quick_chk()
{
    int i;
    Boolean found = False;
    Boolean iu_there = False;
    Boolean use_reference = False;
    char *tm_name_ptr;
    char checker[MAXPATHLEN];
    char command_str[MAXPATHLEN] = "";
    char TMs[MAXPATHLEN];
    char info_str[MAXPATHLEN];

    // For each checker, determine which TM(s) are associated with it and whether any
    // of those TM's are supported by the scm...

    strcpy(&info_str[0], "Quick Check - Searching for SCM supported checkers...");
    info_message(&info_str[0]);

    for(i=0; i < MAXCHECKER; i++)
    {
        if((checkersInfo[i].logInfo))
        {
            // Debug
            //sprintf(&info_str[0], "Quick Check - Checking if SCM supports %s...",
            //        checkersInfo[i].logInfo->get_name()); info_message(&info_str[0]);
            if(strcmp(checkersInfo[i].reference, "") != 0)
              use_reference = True;
            else
              use_reference = False;

            if (strlen(checkersInfo[i].logInfo->get_name()))
            {
                strcpy(checker, \
                       use_reference ? checkersInfo[i].reference : checkersInfo[i].logInfo->get_name());

                // If program is a checker and enabled, add it!
                if((checkersInfo[i].type == CHECKER) && (checkersInfo[i].enabled == TRUE))
                  {
                    //Get the TM for this checker out of its name ...
                    strcpy (TMs,checker);
                    char* l;
                    tm_name_ptr = strtok_r(TMs, "_", &l);

                    // SPR 74264: Handle very special case checkers here!!!!
                    // Note - isScmSupported() currently already handles scm_ck and quick_ck.
                    if((strcmp(checker, "dig_ck") == 0)) // only enabled on VX4
                      found = True;

                    else if(testhead->isScmSupported(tm_name_ptr))
                      found = True;
                  }

                if (found)
                {
                    if ((strlen(command_str) + strlen(checker) + 2)
                        > MAXPATHLEN)
                    {
                        uic_callback( NULL, (XtPointer)command_str, NULL );
                        use_scm_chans_only = 1;
                        sprintf(command_str, "add %s", checker);
                    }
                    else if (strlen(command_str))
                    {
                        strcat(command_str, " ");
                        strcat(command_str, checker);
                    }
                    else
                    {
                        sprintf(command_str, "add %s", checker);
                    }

                    found = FALSE;
                }
            }
        }
    }

    info_message("");

    if(strlen(command_str))
    {
        uic_callback( NULL, (XtPointer)command_str, NULL );
        use_scm_chans_only = 1;
    }
    return;
}

//-h- do_add_all()
static void do_add_all(Boolean do_cals)
{
  int i;
  Boolean found = 0;
  Boolean use_reference = 0;
  char checker[MAXPATHLEN];
  char command_str[MAXPATHLEN] = "";

  // For each cal or checker, determine if the status is active. If so, add the diagnostic
  // to the queue.

  for(i=0; i < checkerCount; i++)
    {
      if((checkersInfo[i].logInfo))
        {
          if (strlen(checkersInfo[i].logInfo->get_name()))
            {
              if(strcmp(checkersInfo[i].reference, "") != 0)
                use_reference = 1;
              else
                use_reference = 0;

              strcpy(checker, use_reference ? checkersInfo[i].reference : checkersInfo[i].logInfo->get_name());

              // If program is a cal or checker and enabled, add it!
              if((checkersInfo[i].type == CHECKER) && (checkersInfo[i].enabled == TRUE))
                found = 1;
              else if(do_cals && (checkersInfo[i].type == CAL) && (checkersInfo[i].enabled == TRUE))
                found = 1;

              if (found)
                {
                  if ((strlen(command_str) + strlen(checker) + 2)
                      > MAXPATHLEN)
                    {
                      uic_callback( NULL, (XtPointer)command_str, NULL );
                      sprintf(command_str, "add %s", checker);
                    }
                  else if (strlen(command_str))
                    {
                      strcat(command_str, " ");
                      strcat(command_str, checker);
                    }
                  else
                    {
                      sprintf(command_str, "add %s", checker);
                    }

                  found = 0;
                }
            }
        }
    } //for all checkers

    if(strlen(command_str))
      {
        uic_callback( NULL, (XtPointer)command_str, NULL );
      }
    return;
}

//-h- do_add_all_cals_and_checkers()
void do_add_all_cals_and_checkers()
{
    do_add_all(True);
}
//-h- do_add_all_extended_checkers()
void do_add_all_extended_checkers()
{
    do_add_all_extended(False);
}
//-h- do_add_extended_cals_and_checkers()
void do_add_extended_cals_and_checkers()
{
   do_add_all_extended(True);
}
void do_add_all_extended(Boolean do_cals)
{
  int i;
  Boolean found = 0;
  Boolean use_reference = 0;
  char checker[MAXPATHLEN];
  char command_str[MAXPATHLEN] = "";

  // For each cal or checker, determine if the status is active. If so, add the diagnostic
  // to the queue.

  for(i=0; i < checkerCount; i++)
    {
      if((checkersInfo[i].logInfo))
        {
          if (strlen(checkersInfo[i].logInfo->get_name()))
            {
              if(strcmp(checkersInfo[i].reference, "") != 0)
                use_reference = 1;
              else
                use_reference = 0;

              strcpy(checker, use_reference ? checkersInfo[i].reference : checkersInfo[i].logInfo->get_name());

              // If program is a cal or checker and enabled, add it!
              if((checkersInfo[i].type == EXTENDED) && (checkersInfo[i].enabled == TRUE))
                found = 1;
              else if(do_cals && (checkersInfo[i].type == CAL) && (checkersInfo[i].enabled == TRUE))
                 found = 1;
              else
                 found = 0;

              if (found)
                {
                  if ((strlen(command_str) + strlen(checker) + 2)
                      > MAXPATHLEN)
                    {
                      uic_callback( NULL, (XtPointer)command_str, NULL );
                      sprintf(command_str, "add %s", checker);
                    }
                  else if (strlen(command_str))
                    {
                      strcat(command_str, " ");
                      strcat(command_str, checker);
                    }
                  else
                    {
                      sprintf(command_str, "add %s", checker);
                    }

                  found = 0;
                }
            }
        }
    } //for all checkers

    if(strlen(command_str))
      {
        uic_callback( NULL, (XtPointer)command_str, NULL );
      }
    return;
}

//-h- do_add_all_checkers()
void do_add_all_checkers()
{
    do_add_all(False);
}

//-h- do_add()
void do_add()
{
    int   found, exists, user_defined;
    int   queue_change = False;
    int   i,j;
    int   new_added = 0;
    char   dname[128];

    int using_scm_menu = 0;

    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. New program may not be added\n");
        return;
    }

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In do_add\n");

    prev_queue_num = queue_num;

    short tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL)
    {
        char ok_suffix[10];
        found = 0;
        exists = 0;
        user_defined = 0;

         PrintTimeMessage("%s: In do_add with program %s\n",
                             application_name, tkn_cur_tok.str);

        if (tkn_cur_tok.str[0] == '/')
        {
            user_defined = 1;

            //If the program is user defined program defined in optool.uic file,
            //we expect the whole pathname here.
            PrintTimeMessage("%s: in do_add with user defined program %s\n",
                             application_name, tkn_cur_tok.str);

            char *ptr = strrchr(tkn_cur_tok.str, '/');
            ptr++;
            strcpy(dname, ptr);
            strcpy(ok_suffix, ".eva");
            ptr = strstr(dname, ok_suffix);
            if (!ptr)
            {
                errMgr->issue(ERR_WARNING,
                              "The user defined program must have %s suffix, giving: %s\n",
                              ok_suffix, tkn_cur_tok.str);
                return;
            }
            *ptr = '\0';
        }
        else if (strcmp(tkn_cur_tok.str, "-scm_menu") == 0)
         {
           if(scm_debug)
             errMgr->issue (ERR_INFO,"Got -scm_menu!\n");
           using_scm_menu = 1;
           tkn_typ=tkn_get();
           continue;
         }
        else
            strcpy(dname, tkn_cur_tok.str);

        for (i=0; i<checkerCount; i++)
            //If we already have a record of the program, add the program to
            //the queue list to be displayed.
            if (! checkersInfo[i].logInfo->cmp(dname) && queue_num < MAXCHECKER)
            {
                for (j=0; j<queue_num; j++)
                    if (queueList[j] == i)
                    {
                        // printf("\n%s is already added to the queue\n",dname);
                        exists = 1;
                        break;
                    }
                //if the program is not already in the queue
                if (!exists)
                {
                    //if the program's result meets the criteria set
                    //by the 'select' option menu, add to the list
                    if (checkersInfo[i].logInfo->check_select(select_value))
                    {
                        queueList[queue_num++] = i;
                        queue_change = True;
                    }
                    else
                        errMgr->issue(ERR_WARNING,
                                      "%s program has %s and select option requires %s status\n",
                                      checkersInfo[i].logInfo->get_name(),
                                      checkersInfo[i].logInfo->get_result(),
                                      select_value);
                }
                if (user_defined)
                    strcpy(checkersInfo[i].path, tkn_cur_tok.str);

                found = 1;
                break;
            }

        //If there is no record of this program in checkersInfo
        if (!found && checkerCount < MAXCHECKER)
        {
            if (tkn_cur_tok.str[0] == '/')
            {
                //create a general diagloginfo instance with
                //expiration time of 0
                checkersInfo[checkerCount].logInfo = new DIAG_LOG_INFO(dname,
                                                                       "",
                                                                       "",
                                                                       "", 0);
                printf("A new program '%s' was added.\n",tkn_cur_tok.str);
                strcpy(checkersInfo[checkerCount].path, tkn_cur_tok.str);
                checkersInfo[checkerCount].type = USER_DEFINED;

                // This is so that the user can have these run with "All Cals and Checkers" buttons
                if(strstr(dname, "_ck"))
                  checkersInfo[checkerCount].type = CHECKER;
                if(strstr(dname, "_cal"))
                  checkersInfo[checkerCount].type = CAL;

                queueList[queue_num++] = checkerCount;
                queue_change = True;
                sumList[checkerCount] = checkerCount;
                new_added = 1;
                checkerCount++;
            }
            else
                printf("Must give the whole path for the user defined programs.\n Program %s was not added to the queue\n", tkn_cur_tok.str);
        }

        tkn_typ=tkn_get();
    } //end while tkn_typ != TKN_EOL

    //if a new program was added to our list
    //update the alphbetically orderd version of programs for summary
    if (new_added)
        qsort((void *)sumList, checkerCount, (size_t) sizeof (int), sumSort);

    //redisplay contents of the queue, only if queueList is not empty and
    //new programs has been added to the queue (do not redraw if the content
    //of the queue has not changed).
    if (queue_num > 0 && queue_change)
    {
      //unset the undo list everytime the contents of the queue changes
      undo_num = 0;
      qsort((char *) queueList, queue_num, sizeof(int), queueCmp);
      uic->setSensitivity("noProg", (Boolean) True);
      uic->setSensitivity("stop", (Boolean) False);
      uic->setSensitivity("grayOnUndo", (Boolean) True);
      if (queue_num == 1)
        {
          uic->setSensitivity("oneProg",(Boolean) True );
        }
      else
        {
          uic->setSensitivity("oneProg", (Boolean) False);
        }
      displayProgs();
    }

    // Set the scm_chans_only opvar to False
    if(using_scm_menu)
      use_scm_chans_only = 1;
    else use_scm_chans_only = 0;
}



//-h- static void changeQueueContent(char *status)
static void changeQueueContent(char *status)
{
    int  i,j;
    int  keep_it;

    queue_num =0;
    //the current index for the new queueList
    j = 0;
    for (i=0; i<prev_queue_num; i++)
    {
        keep_it = 0;
        if (!strcmp (status, "failed") || !strcmp (status, "passed") ||
            !strcmp (status, "halted") || !strcmp (status, "executed") ||
            !strcmp (status, "marginal"))
        {
            //if the result is not what we want to remove then keep it
            if ( strcmp(status,
                        checkersInfo[queueList[i]].logInfo->get_result() ))
                keep_it = 1;
        }
        else if (!strcmp (status, "out_of_date") )
        {
            if ( strcmp(status,
                        checkersInfo[queueList[i]].logInfo->get_status() ) )
                keep_it = 1;
        }
        else if (!strcmp (status, "up_to_date"))
        {
            //keep it if it is out of date
            if ( !strcmp("out_of_date",
                         checkersInfo[queueList[i]].logInfo->get_status() ))
                keep_it = 1;
        }
        else if (!strcmp (status, "nonmarginal"))
        {
            //keep it if it is marginal
            if ( !strcmp("marginal",
                         checkersInfo[queueList[i]].logInfo->get_result() ))
                keep_it = 1;
        }
        else if (!strcmp (status, "unhalted"))
        {
            //keep it if it is halted
            if ( !strcmp("halted",
                         checkersInfo[queueList[i]].logInfo->get_result() ))
                keep_it = 1;
        }
        else if (!strcmp (status, "cals"))
        {
            const char *temp = checkersInfo[queueList[i]].logInfo->get_name();
            int len = strlen(temp);

            //keep it if it doesn't end in _cal
            if (len < 4 || strcmp(temp + (len - 4), "_cal"))
                keep_it = 1;
        }
        else if (!strcmp (status, "cks"))
        {
            const char *temp = checkersInfo[queueList[i]].logInfo->get_name();
            int len = strlen(temp);

            //keep it if it doesn't end in _ck
            if (len < 3 || strcmp(temp + (len - 3), "_ck"))
                keep_it = 1;
        }
        else if (!strcmp (status, "selected"))
        {
            //if widget is not selected, keep it to be
            // displayed
            if (! widgetList[i].selected)
                keep_it = 1;
            else
                //reset the selected state of the widget
                widgetList[i].selected = 0;
        }
        else if (!strcmp (status, "unselected"))
        {
            //if the widget is selected keep it to
            // be displayed
            if (widgetList[i].selected)
                keep_it = 1;
        }

        if (keep_it)
        {
            //leave it there or move it to the proper place in the new queue
            if (i != j)
                queueList[j] = queueList[i];
            queue_num++;
            j++;
        }
    } //end of for ((i=0; i<prev_queue_num; i++)
}


//-h- static void cleanupQueue()
static void cleanupQueue()
{
    int  i;
    Pixel bg;

    XtVaGetValues(queueRc,
                  XmNbackground, &bg,
                  NULL);

    XtUnmanageChild(queueRc);


    for (i=0; i<prev_queue_num; i++)        {
        XtVaGetValues(queueRc,
                      XmNbackground, &bg,
                      NULL);

        XtVaSetValues(widgetList[i].textW,
                      XmNvalue, "",
                      XmNbackground, bg,
                      XmNforeground, NameToPixel(widgetList[prog_index].textW,
                                                 "black"),
                      XmNcolumns, 1,
                      NULL);
        //reset widget's selected state
        widgetList[i].selected = 0;
        XtUnmanageChild(widgetList[i].textW);
    }
    for (i=0; i<empty_progs; i++)
    {
        XtUnmanageChild(widgetList[prev_queue_num+i].textW);
    }

    XtManageChild(queueRc);
}

//-h- static void displayProgs()
static void displayProgs()
{
    int i;
    char  text_value[2048];
    char *color;

    if (queue_num < 1)
        return;

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In displayProgs with %d programs\n",
                       queue_num);

    //clean up the queue before displaying the programs
    cleanupQueue();
    //reset the number of fake widgets (See the note below about workaround)
    empty_progs = 0;

    if (!strcmp(column_value, "auto"))
    {
        Dimension width, max_width = 0;

        for (i = 0; i < queue_num; i++)
        {
            text_value[0] = '\0';
            checkersInfo[queueList[i]].logInfo->printString(view_value,
                                                            text_value);

            XtVaSetValues(widgetList[0].textW,
                          XmNvalue, text_value,
                          XmNcolumns, (short) strlen(text_value),
                          NULL);
            XtVaGetValues(widgetList[0].textW,
                          XmNwidth, &width,
                          NULL);
            if (width > max_width)
                max_width = width;
        }

        if (max_width)
            set_columns(max_width);
    }
    else
        set_columns(0);

    for (i=0; i<queue_num; i++)
    {
        text_value[0] = '\0';
        checkersInfo[queueList[i]].logInfo->printString(view_value, text_value);

        if ( text_value[0] != '\0' )
        {
            //get_color() returns a "const char" type, where XtVaSetValues()
            // takes "char" for background. So the following line is necessary
            color = (char *) checkersInfo[queueList[i]].logInfo->get_color();
            XtVaSetValues(widgetList[i].textW,
                          XmNvalue, text_value,
                          XmNbackground,
                              NameToPixel(widgetList[i].textW, color),
                          XmNcolumns, strlen(text_value),
                          NULL);

            XmTextFieldSetHighlight(widgetList[i].textW,
                                    0,
                                    XmTextFieldGetLastPosition(
                                        widgetList[i].textW),
                                    XmHIGHLIGHT_NORMAL);
            XtManageChild(widgetList[i].textW);
        }
        else
            printf("Program %s does not have the selected status\n",
                   checkersInfo[queueList[i]].logInfo->get_name() );

    }
    //workaround to make the row column widget create the number
    // of columns that we want with the number of rows that we
    //ask for.
    if (empty_progs > 0)
        for (i=0; i<empty_progs; i++)
        {
            XtManageChild(widgetList[queue_num+i].textW);
        }

    prev_queue_num = queue_num;
}

//-h- static int queueCmp(int *i, int *j)
static int queueCmp(const void *i, const void *j)
{
    int  *first = (int *) i;
    int  *second = (int *) j;

    if (*first > *second)
        return (1);
    if (*first < *second)
        return (-1);
    return (0);
}


//-h- static void selectOne(Widget w, XEvent *,String *, Cardinal *)
//
//    Pushing M1 on a widget causes this routine to be executed. The widget
//    will be selected and other widgets that have been selected before are
//    deselected.
//
static void selectOne(Widget w, XEvent *,String *, Cardinal *)
{
    int  i,index;

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In selectOne\n");

    XtVaGetValues(w,
                  XmNuserData, &index,
                  NULL);

    if (index >= queue_num)
        return;

    //if the widget is not selected, select it and unselect the others
    if (! widgetList[index].selected)
    {
        //Unselect others
        for (i=0; i<queue_num; i++)
        {
            if (widgetList[i].selected)
            {
                widgetList[i].selected = 0;
                XmTextFieldSetHighlight(
                    widgetList[i].textW, 0,
                    XmTextFieldGetLastPosition(widgetList[i].textW),
                    XmHIGHLIGHT_NORMAL);
            }
        }
        //select the widget
        widgetList[index].selected = 1;
        XmTextFieldSetHighlight(
            widgetList[index].textW, 0,
            XmTextFieldGetLastPosition(widgetList[index].textW),
            XmHIGHLIGHT_SELECTED);
    }
    else //widget is selected, so unselect it
    {
        widgetList[index].selected = 0;
        XmTextFieldSetHighlight(
            widgetList[index].textW, 0,
            XmTextFieldGetLastPosition(widgetList[index].textW),
            XmHIGHLIGHT_NORMAL);
    }
}

//-h- static void selectExtend(Widget w, XEvent *)
static void selectExtend(Widget w, XEvent *, String *, Cardinal *)
{
    int index;

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In selectExtend\n");

    XtVaGetValues(w,
                  XmNuserData, &index,
                  NULL);

    if (! widgetList[index].selected)
    {
        XmTextFieldSetHighlight(
            widgetList[index].textW, 0,
            XmTextFieldGetLastPosition(widgetList[index].textW),
            XmHIGHLIGHT_SELECTED);
        widgetList[index].selected = 1;
    }
}

static void null_action(Widget, XEvent *,String *, Cardinal *)
{
}

//-h- void createQueue(Widget parent)
void createQueue(Widget parent)
{
    int i;

    static XtTranslations textTranslations;

    static  XtActionsRec actions[] = {
        {const_cast<char*>("selectOne"), (XtActionProc) selectOne},
        {const_cast<char*>("selectExtend"), (XtActionProc) selectExtend},
        {const_cast<char*>("optool-null"), (XtActionProc) null_action},
    };

    char translationsTable[] =
        "~Shift <Btn1Down>: selectOne() \n\
         Shift <Btn1Down>: selectExtend() \n\
         <Btn1Motion>: optool-null()";

    XtAppAddActions(XtWidgetToApplicationContext(parent),
                    actions, XtNumber(actions) );

    textTranslations = XtParseTranslationTable(translationsTable);

    queueRc =  XtVaCreateManagedWidget("queueRc",
                                       xmRowColumnWidgetClass,
                                       parent,
                                       XmNspacing, 0,
                                       XmNorientation, XmHORIZONTAL,
                                       XmNpacking, XmPACK_COLUMN,
                                       NULL );
    Pixel bg;
    XtVaGetValues(queueRc, XmNbackground, &bg, NULL);

    for (intptr_t i=0; i<MAXCHECKER; i++)
    {
        widgetList[i].textW = XtVaCreateWidget ("queue_text",
                                                xmTextFieldWidgetClass, queueRc,
                                                XmNbackground, bg,
                                                //this takes away the shadow
                                                XmNshadowThickness,0,
                                                XmNeditable, False,
                                                XmNcursorPositionVisible, False,
                                                XmNcolumns, 1,
                                                XmNuserData, reinterpret_cast<XtPointer>(i),
                                                NULL);

        XtOverrideTranslations(widgetList[i].textW, textTranslations);

        //initialize selected state
        widgetList[i].selected = 0;
    }
    // getCheckers();
}


//-h- void init_diag_panel()
void init_diag_panel()
{
    getCheckers();
    uic->setOptionHistory("Diag_columns", column_value);
    uic->setOptionHistory("Diag_output", output_value);
    uic->setOptionHistory("Diag_checker", checker_value);
    uic->setOptionHistory("Diag_dlog", dlog_value);
    uic->setOptionHistory("Diag_dlist", dlist_value);
    uic->setOptionHistory("Diag_flagged_output", flagged_output_value);
}


//-h- void do_diag_halt ()
//    diag_halt works by sending a command to halt the
//    currently running program  to the tester using tester access library
//
void do_diag_halt ()
{
    EVXAStatus stat;

    uic->setSensitivity("stop", (Boolean) False);
    running = False;
    // if the stop button was pushed before activating the halt button,
    // then we should forget about stop and do halt. So unset the flag
    // that is used in the run_diags.
    if (stop_flag)
        stop_flag = False;

    program->clearStatus();
    stat = program->halt("User requested a reset from the optool diag panel.");
    if (stat != EVXA::OK)
    {
        errMgr->issue(ERR_ERROR,"could not halt tc: %s\n",
                      program->getStatusBuffer());
        uic->setSensitivity("stop", (Boolean) True);
    }
    else
    {
        get_run_info();

        //explicitly remove the workproc so we don't
        //continue with the program run
        if (startWorkProc)
        {
            XtRemoveWorkProc(startWorkProc);
            startWorkProc = 0;
        }
        PrintTimeMessage("%s: in do_diag_halt - removed WorkProc %d\n",
                         application_name, startWorkProc);
        // make sure we don't restart the WorkProc on the next state
        // notification...
        run_diags_incomplete = False;

        uic->setSensitivity("startCont", (Boolean) True);
        uic->setSensitivity("noDiagRun", (Boolean) True);
    }
}


//-h- static void diag_summary()
//
//
static void diag_summary ()
{
    char buf[MAX_CHCKR_PATH];
    Boolean found = False;
    //LTXun15182
    testhead->writeln (DEV_STDOUT,"\n\n***** Diagnostics Summary for %s on Head %d *****\n",
                       testhead->getName(), testhead->getHead());

    if(powerup_check && do_pwrup_errors_exist())
      {
        testhead->writeln (DEV_STDOUT,"\nWARNING: Powerup errors exist. Inventory may not match tester configuration.\n");
      }

    testhead->writeln (DEV_STDOUT,
                       "\nDiagnostic            Total   Pass   Marginal   Fail   Halt   Execute\n");
    testhead->writeln (DEV_STDOUT,
                             "----------            -----   ----   --------   ----   ----   -------\n");
    for (int i=0; i<checkerCount; i++)
    {
        if (checkersInfo[sumList[i]].logInfo->get_summary(buf))
        {
            found = True;
            // Spad->opad->appendText(buf);
            testhead->writeln (DEV_STDOUT, buf);
        }
    }
    if (!found)
        testhead->writeln (DEV_STDOUT,
                                 "          <No diagnostic results found>\n");
    testhead->writeln (DEV_STDOUT, "\n");
}


//-h- static void diag_clrSummary ()
static void diag_clrSummary ()
{
    for (int i=0; i<checkerCount; i++)
        checkersInfo[i].logInfo->clear_results();
    // Spad->opad->appendText ("Diagnostics summary is cleared.\n");
    testhead->writeln (DEV_STDOUT,
                             "Diagnostics summary is cleared.\n");
}

//-h- static void copy_summary(char *filename)
static void copy_summary(char *filename)
{
    char buf[MAX_CHCKR_PATH];
    FILE    *fp;
    Boolean found = False;

    fp = ltxhome_fopen(filename, "w");
    if (fp)
    {
        //LTXun15182
        fprintf(fp,"\n\n***** Diagnostics Summary for %s on Head %d *****\n",
                       testhead->getName(), testhead->getHead());
        fprintf(fp,"\nDiagnostic            Total   Pass   Marginal   Fail   Halt   Execute\n");
        fprintf(fp,"----------            -----   ----   --------   ----   ----   -------\n");
        //fprintf(fp,"\nDiagnostic            Total   Pass   Fail   Halt\n");
        //fprintf(fp,"----------            -----   ----   ----   ----\n");

        for (int i=0; i<checkerCount; i++)
            if (checkersInfo[sumList[i]].logInfo->get_summary(buf))
            {
                found = True;
                fprintf(fp, buf);
            }
        if (!found)
            fprintf(fp, "          <No diagnostic results found>\n");
        fprintf(fp, "\n");

        // 2009-03-30 MEM 123769 moved with in the check for valid fp
        fclose(fp);
    }
    else
    {
          char szError[1024];
          printf("Could not open '%s' to write: %s\n",filename, strerror_r(errno, szError, 1024));
          char errmsg[MAX_CHCKR_PATH*2];
          sprintf (errmsg, "Could not open '%s' to write: %s\n",filename, strerror_r(errno, szError, 1024));

          errMgr->issue (ERR_ERROR,errmsg);
    }

}

//-h- static void printer_for_summary(Widget w)
static void printer_for_summary(Widget w)
{
    printer_chooser(w,
                    NULL,
                    "Print Diag Summary",
                    print_summary,
                    0);
}


//-h- static void print_summary(void *, char  *printer_name)

static void print_summary(void *, char *printer_name)
{
    char    file[NAME_LEN];
    STS     sts;

    sprintf (file, "/tmp/optool_%ld_diag_summary", (signed int) getpid());
    copy_summary(file);
    ltxprint_text(printer_name, file, sts);
}


//-h- void giveContList(PageManagerWidgetType *pmgr, STS &)

void giveContList(PageManagerWidgetType *pmgr, STS &)
{
    int   index;

    for (int i=queue_num-1; i>=0; i--)
    {
        pmgr->addPage (checkersInfo[queueList[i]].logInfo->get_name());
    }
    //highlight the next program in the list
    if (prog_index == queue_num-1)
        index = 0;
    else
        index = prog_index + 1;
    pmgr->setCurrentPage(checkersInfo[queueList[index]].logInfo->get_name());
}

static void get_run_info()
{
    signed int result;
    struct tm  *current_time;
    time_t     _time;
    size_t     time_size = 30;
    char       *time_string;
    char       log[MAX_LEN];
    char       text_value[MAX_LEN];
    char       *color;
    char       result_str[MAX_LEN];


    PrintTimeMessage("%s: in get_run_info for program %s\n",
                     application_name, current_prog);

    time_string = new char[time_size];

    //get the time
    _time = time((time_t *) NULL);
    tm t;
    current_time = localtime_r (&_time, &t);
    size_t returned_size = strftime(time_string, time_size,
                                    "%m-%d-%Y  %H:%M:%S", current_time);
    if (!returned_size)
    {
        printf("not enough space to create time string\n");
        strcpy(time_string, "");
    }

    program->clearStatus();

    // retrieve result from TestProgData.LastBin...
    strcpy(result_str,
           program->getExpression("TestProgData.LastBin", EVX_SHOW_VALUE));
    PrintTimeMessage("    ProgramControl::getExpression: TestProgData.LastBin = %s\n",
                     result_str);
    result = strtol(result_str, NULL, 10);

    if (program->getStatus() != EVXA::OK)
    {
        errMgr->issue(ERR_WARNING,
                      "can't get the result of the run for %s: %s\n",
                      current_prog,
                      program->getStatusBuffer());
        sprintf(log, "I %s", time_string);
    }
    else
        switch (result)
        {
          case CHECKER_PASS:
              sprintf(log, "P %s", time_string);
              break;

          case CHECKER_FAIL:
          case CHECKER_ALARM:
              sprintf(log, "F %s", time_string);
              break;

          case CHECKER_HALT:
              sprintf(log, "H %s", time_string);
              break;

          case CHECKER_EXEC:          // CHECKER_EXEC: util checkers only
              sprintf(log, "X %s", time_string);
              break;

          case CHECKER_MARGINAL:
              sprintf(log, "M %s", time_string);
              break;

          default:
              sprintf(log, "U %s", time_string);
              break;
        }

    //update the diag log info
    checkersInfo[queueList[prog_index]].logInfo->updateInfo(log);

    //update the display
    checkersInfo[queueList[prog_index]].logInfo->printString(view_value,
                                                             text_value);

    if ( text_value[0] != '\0' )
    {
        //get_color() returns a "const char" type, where XtVaSetValues()
        // takes "char" for background. So the following line is necessary
        color =
               (char *) checkersInfo[queueList[prog_index]].logInfo->get_color();
        XtVaSetValues(widgetList[prog_index].textW,
                      XmNvalue, text_value,
                      XmNcolumns, (short) strlen(text_value),
                      XmNforeground,
                      NameToPixel(widgetList[prog_index].textW, "black"),
                      XmNbackground,
                      NameToPixel(widgetList[prog_index].textW,color),
                      NULL);
    }
    delete [] time_string;
}


//-h- static int checkLoadedprogram(EVXA::WAIT_MODE unload_mode)

static int checkLoadedprogram(EVXA::WAIT_MODE unload_mode)
{
    EVXAStatus stat;

    // if the user answered yes to the loadWarning dialog,
    // then unload the program
    if (popupWarningDialog(
        "WARNING: A program is already loaded. Unload and Continue?"))
    {
        PrintTimeMessage("%s: in checkLoadedprogram - unloading program %s\n",
                         application_name, program->getProgramName());
        program->clearStatus();
        stat = program->unload(unload_mode);
        // do not start the program run if the loaded program
        // can not be unloaded
        if (stat != EVXA::OK)
        {
            printf("Could not unload the program: %s\n",
                   program->getStatusBuffer());
            return False;
        }
        strcpy(loaded_prog, "");
        uic->setSensitivity("prog_loaded", (Boolean) False);
        //everthing is ok. Continue with diagnostics run.
        return True;
    }
    //user didn't want to unload the program, which means the
    //diagnostics run for the programs in the queue should not be
    //started
    else
    {
        printf("Start diagnostics run is ignored. The loaded program is not unloaded as requested.\n");
        return False;
    }
}


//-h- static void do_unload(EVXA::WAIT_MODE wait)

static void do_unload(EVXA::WAIT_MODE wait)
{
    EVXAStatus stat;
    char      text_value[MAX_LEN];

    save_queue_widget_info();

    sprintf(text_value, "Unloading %s",current_prog);
    XtVaSetValues(widgetList[prog_index].textW,
                  XmNvalue, text_value,
                  XmNbackground,
                  NameToPixel(widgetList[prog_index].textW, "white"),
                  XmNforeground,
                  NameToPixel(widgetList[prog_index].textW, "red"),
                  XmNcolumns, (short) strlen(text_value),
                  NULL);

    PrintTimeMessage("%s: in do_unload - unloading program %s with %s\n",
                     application_name, program->getProgramName(),
                     (wait == EVXA::WAIT) ? "wait" : "no wait");
    program->clearStatus();
    stat = program->unload(wait);

    if (stat == EVXA::OK)
    {
        if (wait == EVXA::WAIT)
        {
            strcpy (loaded_prog, "");
            uic->setSensitivity("prog_loaded", (Boolean) False);
            restore_queue_widget_info();
        }
    }
    else
    {
        printf ("Unsucessful unloading program %s: %s\n",
                (wait == EVXA::WAIT ? "with wait" : "with no wait"),
                program->getStatusBuffer());
        restore_queue_widget_info();
    }
}


//-h- void do_start()

void do_start()
{
    EVXAStatus stat;

	set_diag_opvars();

    //start with no wait so that we can process the halt button
    PrintTimeMessage("%s: in do_start - starting program %s\n",
                     application_name, program->getProgramName());
    program->clearStatus();
    stat = program->start(EVXA::NO_WAIT);
    if(stat != EVXA::OK)
        printf("Problem starting program: %s\n",
               program->getStatusBuffer());
}


//-h- static void  set_program_variables()

static void set_program_variables()
{
  //DL_FILTER   dlog_filter;
  //DL_FILTER   dlist_filter;

    // current operator variable implementation requires that they be
    // set before they can be read, so we'll begin by setting all to their
    // default values.
    program->setExpression("output_all_results", "FALSE");
    program->setExpression("output_fail_results", "TRUE");
    program->setExpression("func_check_only", "FALSE");
    program->setExpression("diagnostic_check", "FALSE");
    program->setExpression("scm_chans_only", "FALSE");
    program->setExpression("output_flagged_result_data", "FALSE");

    PrintTimeMessage("%s: in set_program_variables with: output = %s, checker = %s, dlog = %s, and dlist = %s, flagged_data = %s\n",
                     application_name, output_value, checker_value, dlog_value, dlist_value, flagged_output_value);

    //set the output result mode vars
    if (!strcmp(output_value, "all"))
    {
        program->setExpression("output_all_results", "TRUE");
        program->setExpression("output_fail_results", "FALSE");
    }
    else
        if (!strcmp(output_value, "fail"))
        {
            program->setExpression("output_fail_results", "TRUE");
            program->setExpression("output_all_results", "FALSE");
        }
        else // output_value is 'min' so the two actual mode vars should be set
             // to false to get the minimum result
        {
            program->setExpression("output_all_results", "FALSE");
            program->setExpression("output_fail_results", "FALSE");
        }

    //set the checker mode vars
    if (!strcmp(checker_value, "functional"))
    {
        program->setExpression("func_check_only", "TRUE");
        program->setExpression("diagnostic_check", "FALSE");
    }
    else
        if (!strcmp(checker_value, "diagnostic"))
        {
            program->setExpression("diagnostic_check", "TRUE");
            program->setExpression("func_check_only", "FALSE");
        }
        else //checker_value is 'complete', so set both actual mode variables
             // to false.
        {
            program->setExpression("func_check_only", "FALSE");
            program->setExpression("diagnostic_check", "FALSE");
        }

    //set the scm_chans_only modevar
    if(use_scm_chans_only)
      program->setExpression("scm_chans_only", "TRUE");
    else
      program->setExpression("scm_chans_only", "FALSE");

    if (diag_debug || scm_debug)
    {
        printf("\nset_program_variables(): final values for Operator Variables:\n");
        printf("    output_all_results: %s\n",
               program->getExpression("output_all_results", EVX_SHOW_VALUE));
        printf("    output_fail_results: %s\n",
               program->getExpression("output_fail_results", EVX_SHOW_VALUE));
        printf("    func_check_only: %s\n",
               program->getExpression("func_check_only", EVX_SHOW_VALUE));
        printf("    diagnostic_check: %s\n",
               program->getExpression("diagnostic_check", EVX_SHOW_VALUE));
        printf("    scm_chans_only: %s\n",
               program->getExpression("scm_chans_only", EVX_SHOW_VALUE));
        printf("    output_flagged_result_data: %s\n",
               program->getExpression("output_flagged_result_data", EVX_SHOW_VALUE));
    }

    if(strcmp(flagged_output_value, "on") == 0)
      program->setExpression("output_flagged_result_data", "TRUE");
    else
      program->setExpression("output_flagged_result_data", "FALSE");

    //set dlog and dlist status
    apply_dlog_status();
    apply_dlist_status();
}


//-h- static int prepare_load()

static int prepare_load(EVXA::WAIT_MODE unload_mode)
{
    char       prog[MAX_LEN];

    //Only first time in the loop, it is important to see if things are
    //ok and whether a program is already loaded on the tester
    if (prog_index == 0 || continueRun)
    {
        continueRun = False;
        strcpy(prog, program->getProgramName());
        //if a program is already loaded
        if (strlen(prog))
        {
            //if the program is not the same as the first
            //one on the queue, then ask the user  whether it
            //should be unloaded
            if (strcmp(prog,
                       checkersInfo[queueList[prog_index]].logInfo->get_name()) )
            {
                //if user doesn't want to unload the program,
                //don't start the diagnostics run
                if (!checkLoadedprogram(unload_mode))
                {
                    return (0);
                }
                else //program is unloaded. The new program must be loaded
                    return (3);
            }
            //program is already loaded so we return
            else
            {
                strcpy(loaded_prog,current_prog);
                return (1);
            }
        } //if(prog...)
        else //no program is loaded
            return (2);
    } //if(prog_index == 0)
    else //program must be loaded now
        return (2);
}


//-h- static Boolean run_diags(XtPointer)

static Boolean run_diags (XtPointer)
{
    EVXAStatus     stat;
    static  int   already_loaded = False;
    char           text_value[MAX_LEN];


    while (prog_index < queue_num)
    {
        if (index_changed)
        {
            strcpy(current_prog,
                   checkersInfo[queueList[prog_index]].logInfo->get_name());
            save_queue_widget_info();
            index_changed = False;
        }
        if (phase == 0)
        {
            load_done = False;
            unload_done = False;
            run_done = False;
            load_failed = False;
            unload_failed = False;

            switch (prepare_load(EVXA::NO_WAIT) )
            {
              case 0:
                //end the run (by removing the work proc) if tester
                //was not ok or the user didn't want to unload the
                //loaded program, which is different from the one
                //we want to load
                uic->setSensitivity("stop", (Boolean) False);

                //ungray start and continue buttons
                uic->setSensitivity("startCont", (Boolean) True);
                uic->setSensitivity("noDiagRun", (Boolean) True);
                running = False;
                index_changed = True;
                PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                 application_name, startWorkProc);
                startWorkProc = 0;
                return True;

              case 1:
                //things are ok, do the next phase
                phase++;
                already_loaded = True;
                return False;

              case 2:
                //if we get here, then the program must be loaded.
                //while waiting for load to complete, give others
                //a chance to to do their things
                phase++;
                sprintf(text_value, "Loading %s",current_prog);
                XtVaSetValues(widgetList[prog_index].textW,
                              XmNvalue, text_value,
                              XmNbackground,
                              NameToPixel(widgetList[prog_index].textW,
                                          "white"),
                              XmNforeground,
                              NameToPixel(widgetList[prog_index].textW,
                                          "red"),
                              XmNcolumns, (short) strlen(text_value),
                              NULL);
                PrintTimeMessage("%s: in run_diags - loading program %s\n",
                                 application_name, current_prog);
                program->clearStatus();
                stat = program->load(checkersInfo[queueList[prog_index]].path,
                                     EVXA::NO_WAIT, EVXA::NO_DISPLAY);
                if (stat == EVXA::OK)
                {
                    HString info = "Loading program ";
                    info += checkersInfo[queueList[prog_index]].path;
                    set_program_load_status(Requested); // internally will call turn_off_envision_tools
                    update_progress_bar("Load", info);
                }
                else
                {
                    printf("Unsuccessful loading program %s\n",
                           checkersInfo[queueList[prog_index]].path);
                    printf("Problem with program load: %s\n",
                           program->getStatusBuffer());
                    program->clearStatus();
                    restore_queue_widget_info();
                    phase = 0;
                    prog_index++;
                    index_changed = True;
                    return False;
                }

                // return True so we'll exit the WorkProc while waiting
                // for the load_done state notification.  Set
                // run_diags_incomplete flag so we can restart the
                // WorkProc when the notification arrives...
                run_diags_incomplete = True;
                PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                 application_name, startWorkProc);
                startWorkProc = 0;
                return True;

              case 3:
                // previously loaded program has been unloaded.
                // Exit workProc to wait for "unload_done"
                // state notification.
                run_diags_incomplete = True;
                PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                 application_name, startWorkProc);
                startWorkProc = 0;
                return True;

              default:
                printf("Unrecognized return value from prepare_load, ending the program run\n");
                index_changed = True;
                PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                 application_name, startWorkProc);
                startWorkProc = 0;
                return True;
            }
        }
        else
            if (phase == 1)
            {
                if (load_done || already_loaded)
                {
                    already_loaded = False;
                    strcpy(loaded_prog,current_prog);
                    uic->setSensitivity("prog_loaded", (Boolean) True);
                    disableOverlay();
                    disableSaveAs();
                    set_program_variables();
                    phase++;
                }
                else
                    // If unload_done notification is received before load_done,
                    // then load must have failed - go to the next one on the
                    // list
                    if (unload_done || load_failed)
                    {
                        restore_queue_widget_info();

                        //go to the next one on the list, unless
                        //the stop button was pushed
                        if (!stop_flag)
                        {
                            phase = 0;
                            prog_index++;
                            index_changed = True;
                        }
                        else
                        {
                            stop_flag = False;
                            //ungray start and continue buttons now that we are
                            //stopped
                            uic->setSensitivity("startCont",(Boolean) True );
                            uic->setSensitivity("noDiagRun", (Boolean) True);
                            PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                             application_name, startWorkProc);
                            startWorkProc = 0;
                            return True;
                        }
                    }
                return False;
            }
            else
                if (phase == 2)
                {
                    sprintf(text_value, "Running %s",current_prog);
                    XtVaSetValues(widgetList[prog_index].textW,
                                  XmNvalue, text_value,
                                  XmNcolumns, (short) strlen(text_value),
                                  XmNbackground,
                                  NameToPixel(widgetList[prog_index].textW,
                                              "white"),
                                  XmNforeground,
                                  NameToPixel(widgetList[prog_index].textW,
                                              "red"),
                                  NULL);
                    do_start();
                    phase++;

                    // return True so we'll exit the WorkProc while waiting
                    // for the run_done state notification.  Set
                    // run_diags_incomplete flag so we can restart the
                    // WorkProc when the notification arrives...
                    run_diags_incomplete = True;
                    PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                     application_name, startWorkProc);
                    startWorkProc = 0;
                    return True;

                }
                else
                    if (phase == 3)
                    {
                        if (run_done)
                        {
                            //get the run information
                            get_run_info();

                            //if diagnostics run must be executed
                            //step by step then return now
                            if (!strcmp(run_value, "step"))
                            {
                                uic->setSensitivity("stop", (Boolean) False);
                                //ungray start and continue buttons
                                uic->setSensitivity("startCont",
                                                    (Boolean) True);
                                uic->setSensitivity("noDiagRun", (Boolean) True);
                                running = False;
                                index_changed = True;
                                PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                                 application_name, startWorkProc);
                                startWorkProc = 0;
                                return True;  //end the work proc
                            }

                            //if "halt on fails" is chosen, do not continue
                            if (!strcmp(stop_fail_value,"yes") )
                            {
                                if (!strcmp(checkersInfo[queueList[prog_index]].logInfo->get_result(),
                                            "halted"))
                                {
                                    printf("Run Halted: \"Stop on Fail\" selected and program %s Halted\n",
                                           current_prog);
                                    uic->setSensitivity("stop",
                                                        (Boolean) False);
                                    //ungray start and continue buttons
                                    uic->setSensitivity("startCont",
                                                        (Boolean) True);
                                    uic->setSensitivity("noDiagRun",
                                                        (Boolean) True);
                                    running = False;
                                    index_changed = True;
                                    PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                                     application_name, startWorkProc);
                                    startWorkProc = 0;
                                    return True;   //end the work proc
                                }
                                else
                                    if
                                        (!strcmp(checkersInfo[queueList[prog_index]].logInfo->get_result(),
                                                 "failed"))
                                    {
                                        printf("Run Halted: \"Stop on Fail\" selected and program %s Failed\n",
                                               current_prog);
                                        uic->setSensitivity("stop",
                                                            (Boolean) False);
                                        //ungray start and continue buttons
                                        uic->setSensitivity("startCont",
                                                            (Boolean) True);
                                        uic->setSensitivity("noDiagRun",
                                                            (Boolean) True);
                                        running = False;
                                        index_changed = True;
                                        PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                                         application_name, startWorkProc);
                                        startWorkProc = 0;
                                        return True;   //end the work proc
                                    }
                            }

                            //if we are not looping with one program in the
                            //queue or stop button is pushed, end the workproc
                            if ( (queue_num == 1 &&
                                  strcmp(run_value, "loop")) ||
                                 stop_flag)
                            {
                                uic->setSensitivity("stop", (Boolean) False);
                                //ungray start and continue buttons now that
                                //we are stopped
                                uic->setSensitivity("startCont",
                                                    (Boolean) True );
                                uic->setSensitivity("noDiagRun",
                                                    (Boolean) True);
                                running = False;
                                if (stop_flag)
                                {
                                    stop_flag = False;
                                }
                                index_changed = True;
                                PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                                 application_name, startWorkProc);
                                startWorkProc = 0;
                                return True;
                            }
                            else
                            {
                                save_queue_widget_info();

                                if (queue_num != 1 || strcmp(run_value, "loop"))
                                {
                                    do_unload(EVXA::NO_WAIT);
                                    phase++;
                                    // return True so we'll exit the WorkProc
                                    // while waiting for the unload_done state
                                    // notification.  Set run_diags_incomplete
                                    // flag so we can restart the WorkProc
                                    // when the notification arrives...
                                    run_diags_incomplete = True;
                                    PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                                        application_name, startWorkProc);
                                    startWorkProc = 0;
                                    return True;
                                }
                                else
                                    // Looping 1 program, so phase 2 does the
                                    // next iteration without unload/load
                                    phase = 2;
                            }

                        } //if(run_done)

                        return False;

                    } //phase 3
                    else
                        if (phase == 4)
                        {
                            if (unload_done)
                            {
                                strcpy(loaded_prog,"");
                                uic->setSensitivity("prog_loaded", (Boolean) False);
                                restore_queue_widget_info();

                                if (!strcmp(run_value, "loop") &&
                                    prog_index == queue_num-1)
                                {
                                    prog_index = 0;
                                    index_changed = True;
                                    phase = 0;
                                    return False;
                                }

                                phase = 0;
                                prog_index++;
                                index_changed = True;
                            }
                            else
                                if (unload_failed)
                                    //unloading was not successful, end the run
                                {
                                    restore_queue_widget_info();

                                    if (stop_flag)
                                    {
                                        stop_flag = False;
                                        //ungray start and continue buttons now
                                        //that we are stopped
                                        uic->setSensitivity("startCont",
                                                            (Boolean) True );
                                        uic->setSensitivity("noDiagRun",
                                                            (Boolean) True);
                                        return True;
                                    }

                                    if (!strcmp(run_value, "loop") &&
                                        prog_index == queue_num-1)
                                    {
                                        prog_index = 0;
                                        index_changed = True;
                                        phase = 0;
                                        return False;
                                    }

                                    phase = 0;
                                    prog_index++;
                                    index_changed = True;
                                }

                            return False;
                        }
    } //while
    uic->setSensitivity("stop",(Boolean) False );
    //ungray start and continue buttons
    uic->setSensitivity("startCont",(Boolean) True );
    uic->setSensitivity("noDiagRun", (Boolean) True);
    running = False;
    index_changed = True;

    PrintTimeMessage("%s: in run_diags - exiting WorkProc %d\n",
                     application_name, startWorkProc);
    startWorkProc = 0;
    return True;
} // end run_diags()

// global function to set two diagnostics opvars PrintMaxFails and MaxLineDisplayed
// SPR 125332:  this function was the location of a clearcase rebase / merge
// error.  Review carefully during future merges.
void set_diag_opvars()
{
	const char* opvarValue;

	// SPR 125007:  do not change any opvar values unless running from the
	// diag panel:  we don't want to alter the behavior of a customer program
	// that might happen to define "PrintMaxFails" or "MaxLinesDisplayed" as
	// an operator variable for customer use.
    if (current_panel_mode != DiagPanelMode) {
	   return;
	}

	// PrintMaxFails and MaxLinesDisplayed OpVars
	opvarValue = program->getFailLimitOpVar();  // get value from .eva file or opvars dialog

	// Override the opvar PrintMaxFails if it exists and its value is
	// different than the Diag Panel 'options' value.
	if ((opvarValue != NULL) && strcmp(fail_limit_value,opvarValue))
    {
	   if (strcmp(fail_limit_value,"")) // do nothing if the string is empty
	   {
	      if (strcmp(fail_limit_value,"0") == 0)
		  {
			 // If diag panel options == 0, then set opvar to MAXINT.
			 char buf[256];
			 sprintf(buf,"%d",MAXINT);
	         program->setFailLimitOpVar(buf);
		  }
		  else {
			 // Set opvar to value from diag panel options.
	         program->setFailLimitOpVar(fail_limit_value);
		  }
	   }
	}

	opvarValue = program->getMaxLineOpVar();  // get value from .eva file or opvars dialog

	// Override the opvar MaxLinesDisplayed if it exists and its value is
	// different than the Diag Panel 'options' value.
	if ((opvarValue != NULL) && strcmp(max_line_value,opvarValue))
	{
	   if (strcmp(max_line_value,""))  // do nothing if the string is empty
	   {
	      if (strcmp(max_line_value,"0") == 0)
		  {
			 // If diag panel options == 0, then set opvar to MAXINT.
			 char buf[256];
			 sprintf(buf,"%d",MAXINT);
	         program->setMaxLineOpVar(buf);
		  }
		  else {
			 // Set opvar to value from diag panel options.
	         program->setMaxLineOpVar(max_line_value);
	      }
	   }
	}
}

// global function to set appropriate local diagnostics status variable(s)
// (e.g., when state changes occur).
//-h- set_diag_status()

void set_diag_status(DiagStatus status)
{
    static Boolean restarting = False;

    if (current_panel_mode != DiagPanelMode)
        return;

    PrintTimeMessage("%s: in set_diag_status: status = %d\n",
                     application_name, (int)status);

    switch (status)
    {
      case DiagRestarting:
        displayProgs();    // clear run status info from queue display.
        uic->setSensitivity("startCont", (Boolean) False);
        uic->setSensitivity("stop", (Boolean) False);
        uic->setSensitivity("prog_loaded", (Boolean) False);
        run_diags_incomplete = False;
        restarting = True;
        break;
      case DiagRebooting:
        uic->setSensitivity("startCont", (Boolean) False);
        displayProgs();
        run_diags_incomplete = False;
        break;
      case DiagTesterReady:
        reset_diag_panel(restarting);
        restarting = False;
        displayProgs();
        break;
      case DiagLoadDone:
        load_done = True;
        if (!run_diags_incomplete)  // load was requested from program menu.
        {
          strcpy(loaded_prog, checkersInfo[queueList[prog_index]].logInfo->get_name());
            uic->setSensitivity("prog_loaded", (Boolean) True);
            // If we're not in the middle of a run, ungray start and cont
            if(!uic->getSensitivity("stop"))
              uic->setSensitivity("startCont", (Boolean) True);
            restore_queue_widget_info();
            uic->setSensitivity("noDiagRun", (Boolean) True);
            disableOverlay();
            disableSaveAs();
        }
        break;
      case DiagLoadFailed:
        load_failed = True;
        restore_queue_widget_info();
        uic->setSensitivity("noDiagRun", (Boolean) True);
        // If we're not in the middle of a run, ungray start and cont
        if(!uic->getSensitivity("stop"))
          uic->setSensitivity("startCont", (Boolean) True);
        break;
      case DiagUnloadDone:
        unload_done = True;
        restore_queue_widget_info();
        uic->setSensitivity("noDiagRun", (Boolean) True);
        // If we're not in the middle of a run, ungray start and cont
        if(!uic->getSensitivity("stop"))
          uic->setSensitivity("startCont", (Boolean) True);
        break;
      case DiagUnloadFailed:
        unload_failed = True;
        restore_queue_widget_info();
        uic->setSensitivity("noDiagRun", (Boolean) True);
        // If we're not in the middle of a run, ungray start and cont
        if(!uic->getSensitivity("stop"))
           uic->setSensitivity("startCont", (Boolean) True);
        break;
      case DiagRunDone:
      case DiagLoadAborted:
        run_done = True;
        restore_queue_widget_info();
        displayProgs();
        break;
      default:
        if (diag_debug)
            printf("set_diag_status: ERROR  invalid program status |%d|.\n",
                   (int)status);
        return;
    }

    // restart the run_diags WorkProc if necessary...
    if (run_diags_incomplete)
    {
        run_diags_incomplete = False;
        startWorkProc = XtAppAddWorkProc (app_context,
                                          (XtWorkProc)run_diags,
                                          NULL);
        PrintTimeMessage("%s: in set_diag_status - added WorkProc %d\n",
                         application_name, startWorkProc);
    }
}


//-h- static void reset_diag_panel(Boolean full_restart)
// Force a reset if the entire panel (for example, after a restart_tester) by
// reinitializing various state variables, resetting button sensitivities, etc.

static void reset_diag_panel(Boolean full_restart)
{
    if(current_panel_mode != DiagPanelMode)
        return;

    // reset variables...
    continueRun = False;
    stop_flag = False;
    running = False;
    index_changed = True;
    load_done = False;
    load_failed = False;
    unload_done = False;
    unload_failed = False;
    run_done = False;
    run_diags_incomplete = False;
    phase=0;

    if (full_restart)
        strcpy(loaded_prog, "");

    // remove the run_diags WorkProc, if it exists.
    if (startWorkProc)
    {
        XtRemoveWorkProc(startWorkProc);
        startWorkProc = 0;
    }

    // reset button sensitivities, queue display, etc.
    uic->setSensitivity("noDiagRun", (Boolean) True);
    uic->setSensitivity("stop", (Boolean) False);
    displayProgs();

    if (full_restart)
        uic->setSensitivity("prog_loaded", (Boolean) False);

    if (queue_num > 0)
        uic->setSensitivity("startCont", (Boolean) True);
    else
        uic->setSensitivity("startCont", (Boolean) False);

    // disable production summary stream for optool clients...
    if (full_restart)
        set_stream_for_clients(SUM, EVXA::OFF);

    checkTMs(testhead->getName());
}


//-h- void do_diag_start ()

void do_diag_start ()
{
    char tc_status[256];
    int is_loaded;

    memset(tc_status, '\0', sizeof(tc_status));

    //if not connected to a tester don't continue with starting diags
    if (!testhead->isTesterReady())
    {
        errMgr->issue (ERR_ERROR,
                       "Tester is not currently ready. Unable to start diagnostics.\n");
        return;
    }
    //if the diagnostics panel queue is empty, do not start program run
    if (queue_num == 0)
    {
        errMgr->issue (ERR_ERROR,
                       "At least one program should be selected, in order to start program run.\n");
        return;
    }
    //if a program is already running and we get this command from the
    //command line, do not allow it.
    if (running)
    {
        errMgr->issue(ERR_WARNING,
                      "Program run in progress. Start program run may not be proceeded at this time.\n");
        return;
    }

    //if debugging session is not in progress, then activate the "Stop" and
    // deactivate start and continue buttons
    if (load_done == False)
    {
        // LTXun15036 - The load MAY actually be done after all! Make sure...
        // This is to prevent optool from thinking we're debugging when we're not
        is_loaded = testhead->isProgramLoaded();
        if (is_loaded)
          load_done = True;
        else
          {
            strcpy(tc_status, testhead->getTcStatus());

            EVXAStatus code = testhead->getStatus();
            if (code != EVXA::OK)
              {
                PrintTimeMessage("TestheadConnection::getTcStatus() failed -\n"
                                 "    status message = \"%s\"\n    code=%d",
                                 testhead->getStatusBuffer(), code);
                errMgr->issue(ERR_ERROR,
                              "TestheadConnection::getTcStatus() failed -\n"
                              "    status message = \"%s\"\n    code=%d",
                              testhead->getStatusBuffer(), code);
                return;
              }

            PrintTimeMessage("TestheadConnection::getTcStatus() returned:\n%s",
                             tc_status);
          }
    }

    if (strstr(tc_status, "Debugging: Yes") != NULL)
    {
        errMgr->issue( /* errPopupOutput, */
            ERR_WARNING,
            "Debugging session is in progress. Program cannot be started.");
        return;
    }
    else
    {
        uic->setSensitivity("stop", (Boolean) True);
        //gray start and continue buttons
        uic->setSensitivity("startCont", (Boolean) False);
        uic->setSensitivity("noDiagRun", (Boolean) False);
        running = True;
    }

    prog_index = 0;
    phase = 0;
    load_done = False;
    load_failed = False;
    unload_done = False;
    unload_failed = False;
    run_done = False;
    index_changed = True;
    //unselect all the text widgets before starting
    for (int i = 0; i < queue_num; i++)
        XmTextFieldSetHighlight(widgetList[i].textW,0,
                                XmTextFieldGetLastPosition(widgetList[i].textW),
                                XmHIGHLIGHT_NORMAL);

    startWorkProc = XtAppAddWorkProc (app_context, (XtWorkProc)run_diags, NULL);
    PrintTimeMessage("%s: in do_diag_start - added WorkProc %d\n",
                     application_name, startWorkProc);
}


//-h-  void getDiagLogInfo (const char *tester, int head,  STS &sts)
//
//      const char *tester       - name of tester
//      int head                 - which head
//      STS &sts                 - return status
//
//  This function opens the diagnostic log file for the specified tester
//  and head and reads and parses each line in the file.  Good lines
//  (not blank and not malformed)

void getDiagLogInfo (const char *tester, int head,  STS &sts)
{
    int  i;
    int too_many_checkers = False;

    // Open the log file for the tester
    char filename[MAX_CHCKR_PATH];
    const char *temp = ltx_transform_path("/ltx/testers/%s/user_data/diag_log_%d");
    sprintf (filename, temp, tester, head);
    delete [] temp;
    FILE *fp = fopen ( filename, "r");
    if ( !fp )
    {
        if(diag_debug)
            sts.error (UNIX_STS, "Cannot open file %s", filename);
        return;
    }
    if(diag_debug)
        printf ("Diagnostics Log file is %s...\n",filename);

    const short linesize = MAX_CHCKR_PATH;
    char line[linesize];
    DIAG_LOG_INFO *diag_log_elem;

    while ( fgets ( line, linesize, fp) )
    {
        int free_elem = True;
        line[strlen(line)-1] = EOS; // Kill trailing newline

        // Clear sts in case we previously had malformed or blank lines
        sts.clear();

        // Let the DIAG_LOG_INFO constructor parse the line
        diag_log_elem = new DIAG_LOG_INFO(line, sts);
        if ( !sts.ok() )
        {
            // Delete whatever was allocated
            delete diag_log_elem;

            // only print error message if malformed line
            if ( sts.code() == DIAG_MALFORMED_LINE_ERR )
            {
                char errmsg[MAX_CHCKR_PATH];
                snprintf (errmsg, MAX_CHCKR_PATH, "Malformed diagnostics log line: '%s'", line);
                errMgr->issue (ERR_ERROR, errmsg);
            }
            continue;
        }

        for (i=0; i<checkerCount; i++)
        {
            //if the program info exists in the checkerInfo,
            //then copy the log info to the checkersInfo instance.
            if ( ! checkersInfo[i].logInfo->cmp(diag_log_elem) )
            {
                diag_log_elem->set_maxhour(checkersInfo[i].logInfo);

                // The log info object already exists for this program, so
                // we need to dereference the pointers in the assignment
                // statement below in order to invoke the overloaded =
                // operator and copy the contents of the new element.
                *checkersInfo[i].logInfo = *diag_log_elem;
                break;
            }
            else
            {
                //if this is the last time in this loop and program was not
                //in checkersInfo array, then add it (it is user_defined)
                if (i == checkerCount -1)
                {
                    if (checkerCount == MAXCHECKER)
                    {
                        too_many_checkers = True;
                        break;
                    }

                    // This is a new entry, so we want to assign the new
                    // diag_log_elem pointer rather than copy the new
                    // element's contents into an existing element...
                    checkersInfo[checkerCount].logInfo = diag_log_elem;
                    free_elem = False;
                    char *space = strchr (line, ' ');
                    *space = '\0';
                    strcpy(checkersInfo[checkerCount].path, line);
                    checkerCount++;
                }
            }
        }

        if (free_elem)
        {
            delete diag_log_elem;
            diag_log_elem = NULL;
        }
    } //end while (fgets(line, linesize, fp))

    if (too_many_checkers)
        printf ("Warning: more than %d checkers (extras ignored).\n",
                MAXCHECKER);

    // Clear sts in case we previously had malformed or blank lines
    sts.clear();

    fclose(fp);

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In getDiagLogInfo with %d checkers\n",
                       checkerCount);

    for (i = 0; i<checkerCount; i++)
        sumList[i] = i;

    qsort( (void *)sumList, checkerCount, (size_t) sizeof (int), sumSort);

    //Give permission to everyone
    if ( (ltx_chmod(filename, S_IRWXU | S_IRWXG | S_IRWXO) < 0) && diag_debug)
    {
        char szError[1024];
        printf("chmod failed for %s: %s\n",filename, strerror_r(errno, szError, 1024) );
    }

    return;
}




//void cleanupDiag()

void cleanupDiag()
{
    int i;
    for (i = 0; i < tmCount; i++)
        XtFree(tm_list[i]);
    for (i = 0; i < iuCount; i++)
        XtFree(iu_list[i]);
    for (i = 0; i < checkerCount; i++)
        delete checkersInfo[i].logInfo;

    // reset counts so we don't try to delete stuff twice...
    tmCount = 0;
    iuCount = 0;
    checkerCount = 0;
}


//-h- void setAllDiags(char diagName[], int maxHours, int priority, int len, char *tm_name)
//
// Creates an instance of diagloginfo given the program name. The program path
// is set here too. The rest of the information will be filled up in
// getDiagLofInfo() if a record for this program exists.

void setAllDiags(char diagName[], int maxHours, int priority, int len,
                 char* testerList, char* andList, char* orList, char* type,
                 char* reference, char* notList)
{
    char *tester_path = get_tester_path((char *)selected_tester, is_simulator);
    char *path;
    const char *ext = "una";
    char *t;

    Boolean use_reference = FALSE;

    // If an instance already exists here, don't create it again.
    if (checkersInfo[priority-1].logInfo)
      return;

    if(strcmp(reference, "") != 0)
      use_reference = TRUE;

    //need to subtract one from priority since priority starts with 1 and
    //array index with 0.
    strcpy(checkersInfo[priority-1].testerList, testerList);
    strcpy(checkersInfo[priority-1].andList, andList);
    strcpy(checkersInfo[priority-1].orList, orList);
    set_prog_type(&checkersInfo[priority-1], type, diagName);
    strcpy(checkersInfo[priority-1].orList, orList);
    strcpy(checkersInfo[priority-1].notList, notList);
    strcpy(checkersInfo[priority-1].reference, reference);
    checkersInfo[priority-1].enabled = FALSE;
    checkersInfo[priority-1].logInfo = new DIAG_LOG_INFO(diagName,
                                                         "", "", "", maxHours);
    checkerCount++;

    std::string diagPath("");

    if ((diagName[0] == '/') || (diagName[0] == '~')) {
	t = (char*) XtNewString(use_reference ? reference : diagName);
	diagPath = t;
	XtFree(t);
    }
    else
    {   	
	EVXAStatus sts = program->findDiagPath((use_reference ? reference : diagName),  digCrate, diagPath);
    }

    // fprintf(stdout, "diagName=%s: diagPath=%s\n", diagName, diagPath.c_str());

    PATHNAME pth((TEXT*)diagPath.c_str());
    strcpy(checkersInfo[priority-1].path, pth.fullpath());
    // PrintTimeMessage("%s: in setAllDiags  diag path selected is = %s full path %s\n",
	// 	     application_name, diagPath.c_str(), pth.fullpath());
}

static  int sumSort(const void *i, const void *j)
{
  int  *first = (int *) i;
  int  *second = (int *) j;

    return strcmp( checkersInfo[*first].logInfo->get_name(),
                   checkersInfo[*second].logInfo->get_name() );
}



//-h- void getCheckers ()
//
//    getCheckers reads in and parses the all_diags file, which contains
//    all the diagnostics program names, priority, expiration time, valid
//    tester types, required TM lists, etc.
//
void getCheckers ()
{
    FILE *fp;
    const char *const spaces = " \t";
    const char *temp;

    char  errmsg[MAX_CHCKR_PATH];
    char  buf[MAX_CHCKR_PATH];
    char  numHours[MAX_LEN];
    char  andStr[MAX_LEN];
    char  orStr[MAX_LEN];
    char  notStr[MAX_LEN];
    char  testerStr[MAX_LEN];
    char  pStr[MAX_LEN];
    char  rStr[MAX_LEN];
    char  diagName[NAME_LEN];

    char  *namePtr = 0, *aPtr, *oPtr, *ePtr, *nPtr, *tPtr, *pPtr, *rPtr, *ptr;

    int   len, first, maxHours = 0, priorityNum = 0;
    int   debug_all_diags = 0;

    if (diag_debug) errMgr->issue (ERR_INFO,"In getCheckers\n");

    //default
    temp = ltx_transform_path("/ltx/diagnostics/all_diags");
    // The all_diags_cx file has been integrated into all_diags in PMOS.
    //check if CX tester
    //if (digCrate == EVX_CX)
    //    temp = ltx_transform_path("/ltx/diagnostics/all_diags_cx");
    strcpy(buf, temp);

    // Debugging - ming
    //strcpy(buf, ltx_transform_path("/vobs/ltx_ste/sys_diag/all_diags"));

    fp = ltxhome_fopen (buf, "r");

    if (!fp)
    {
        char szError[1024];
        snprintf (errmsg, MAX_CHCKR_PATH, "Can't open file %s: %s\n", buf, strerror_r(errno, szError, 1024));
        errMgr->issue (ERR_ERROR, errmsg);
        exit (1); // we exit rather then return because without this file
        // the diagnostic panel cannot be created
    }

    //Give permission to everyone

    if ( (ltx_chmod(buf,S_IRWXU | S_IRWXG | S_IRWXO) < 0) && diag_debug)
    {
        char szError[1024];
        printf("chmod failed for %s: %s\n", buf, strerror_r(errno, szError, 1024));
    }

    //  Now, reading each line, count the entries, and build
    //  an array of structures to hold the necessary information.

    checkerCount = 0;
    tmCount = 0;

    PrintTimeMessage("optool: Reading all_diags file...\n");
    char* l;
    while (fgets (buf, sizeof (buf), fp) && (checkerCount < MAXCHECKER))
    {
      // Skip blank lines
      len = strlen (buf);
      if (!len || buf[0] == '\n')
          continue;

      // Skip comments
      ptr = buf;
      while (*ptr == ' ')
        ptr++;
      if (ptr && strstr(ptr, "--") == ptr)
        continue;

      // Kill trailing newline
      buf[len-1] = EOS;

      // Handle comments at any point in the line
      if((ptr = strstr(buf, "--")) && (ptr != &buf[0]))
        *ptr = '\0';

      // set the pointers to each piece of information on the line
      ePtr = nPtr = tPtr = aPtr = pPtr = oPtr = rPtr = NULL;
      first = 1;
      ptr = strtok_r(buf, spaces, &l);
      while(ptr)
        {
          //fprintf(stderr, "\nall_diags: token: %s", ptr);
          if(first)
            {
              namePtr = ptr;
              first = 0;
            }
          else
            {
              if(strstr(ptr, "-e"))
                ePtr = strtok_r(NULL, spaces, &l);
              if(strstr(ptr, "-a"))
                aPtr = strtok_r(NULL, spaces, &l);
              if(strstr(ptr, "-p"))
                pPtr = strtok_r(NULL, spaces, &l);
              if(strstr(ptr, "-t"))
                tPtr = strtok_r(NULL, spaces, &l);
              if(strstr(ptr, "-o"))
                oPtr = strtok_r(NULL, spaces, &l);
              if(strstr(ptr, "-n"))
                nPtr = strtok_r(NULL, spaces, &l);
              if(strstr(ptr, "-r"))
                rPtr = strtok_r(NULL, spaces, &l);
            }

          ptr = strtok_r(NULL, spaces, &l);
        }


      // Debug messages
      if(debug_all_diags)
        {
          fprintf(stderr, "\n------------------------------------");
          if(namePtr != NULL)
            fprintf(stderr, "\nall_diags: namePtr: %s", namePtr);
          if(ePtr != NULL)
            fprintf(stderr, "\nall_diags: ePtr: %s", ePtr);
          if(aPtr != NULL)
            fprintf(stderr, "\nall_diags: aPtr: %s", aPtr);
          if(tPtr != NULL)
            fprintf(stderr, "\nall_diags: tPtr: %s", tPtr);
          if(oPtr != NULL)
            fprintf(stderr, "\nall_diags: oPtr: %s", oPtr);
          if(nPtr != NULL)
            fprintf(stderr, "\nall_diags: nPtr: %s", nPtr);
          if(pPtr != NULL)
            fprintf(stderr, "\nall_diags: pPtr: %s", pPtr);
          if(rPtr != NULL)
            fprintf(stderr, "\nall_diags: rPtr: %s", rPtr);
        };

      // We got something! Add this checker info to the checkerInfo List...
      if(namePtr != NULL)
        {
          strcpy(diagName, namePtr);

          // Create the diagName group and set false
          uic->setSensitivity(diagName, (Boolean) FALSE);

          // Handle the timeout hours string if any
          if(ePtr != NULL)
            {
              strcpy(numHours, ePtr + strspn(ePtr, spaces));
              maxHours = atoi(numHours);
            }
          else
            maxHours = 0;

          // Handle the add, or, tester, type, and not lists
          if(aPtr != NULL)
            {
              strcpy(andStr, aPtr);
              add_items_to_tm_list(aPtr);
            }
          else
            strcpy(andStr, "");
          if(oPtr != NULL)
            {
              strcpy(orStr, oPtr);
              add_items_to_tm_list(oPtr);
            }
          else
            strcpy(orStr, "");
          if(tPtr != NULL)
            {
              strcpy(testerStr, tPtr);
              add_items_to_tm_list(tPtr);
            }
          else
            strcpy(testerStr, "");
          if(pPtr != NULL)
            strcpy(pStr, pPtr);
          else
            strcpy(pStr, "");
          if(rPtr != NULL)
            strcpy(rStr, rPtr);
          else
            strcpy(rStr, "");
          if(nPtr != NULL)
            {
              strcpy(notStr, nPtr);
              add_items_to_tm_list(nPtr);
            }
          else
            strcpy(notStr, "");

          // Priority is auto-incremented based on the position in the file
          priorityNum++;

          setAllDiags(diagName, maxHours, priorityNum, len, \
                      testerStr, andStr, orStr, pStr, rStr, notStr);
        }
      else
        fprintf(stderr, "\nError: Couldn't parse all_diags file correctly! (ltx/optool)\n");

    }//end while
    delete [] temp;

    PrintTimeMessage("optool: ...done reading all_diags!\n");

    for (int i = 0; i<checkerCount; i++)
        sumList[i] = i;

    qsort( (void *)sumList, checkerCount, (size_t) sizeof (int), sumSort);

    if (checkerCount > MAXCHECKER)
    {
        printf ("Warning: more than %d checkers (extras ignored).\n",
                MAXCHECKER);
    }
    fclose (fp);
}


//-h-  void do_cal_interval()
//
//  Prints out the cal interval table.
//
void do_cal_interval()
{
    int  found = False;
    //extern CHECKERS_INFO  checkersInfo[MAXCHECKER];

    // Make a repository to store up the strings based on the
    // length of the first one.
    // They will all be the same length.
    int slen = strlen (checkersInfo[0].logInfo->out_of_date_text());

    // Room needed is the string, '\n' for each line and the EOS
    char *output = new char [checkerCount*slen + checkerCount + 1];
    output[0] = EOS;

    TEXTP_LIST cals;
    short tkn_typ;
    tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL)
    {
        char *str = new char [strlen(tkn_cur_tok.str)+1]; // room for EOS
        strcpy (str, tkn_cur_tok.str);
        cals.append(str);
        tkn_typ = tkn_get();
    }
    signed int requested = 0;
    requested = cals.len();

    if (requested)
    {
        // list only those requested
        for (signed int i = 0; i < requested; i++)
        {
            for (int j=0; j<checkerCount; j++)
            {
                if (! checkersInfo[j].logInfo->cmp(cals[i]))
                {
                    strcat( output,
                            (checkersInfo[j].logInfo->out_of_date_text()) );
                    strcat(output, "\n");
                    found = True;
                }
            }

            if (!found)
            {
                char buf[50];
                sprintf(buf, "%32s    not found\n",cals[i]);
                strcat(output, buf);
            }
            found = False;
        }
    }
    else
    {
        // Give everything
        for (signed int i = 0; i < checkerCount; i++)
        {
            strcat( output, (checkersInfo[i].logInfo->out_of_date_text()) );
            strcat(output, "\n");
        }
    }

    // Spad->opad->appendTextWithNewLine (output);
    testhead->writeln (DEV_STDOUT, output);
    delete [] output;
    if (requested)
    {
        while (cals.len())
        {
            char *str = cals.del(0);
            delete [] str;
        }
    }
}

// Set the status of the given interface button grouping
static void set_group_status(const char* name, Boolean status)
{
  // Creates the group if it doesn't exist
  // This is needed, otherwise managing issues a warning.
  uic->setSensitivity(name, status);

  // Manage or unmanage this group (shows or hides button)
  // This call automatically sets the state to ON... so we must force it below.
  if(status || show_hidden_diags)
    uic->manageButtonGroup(name);
  else
    uic->unmanageButtonGroup(name);

  // Force this state in interface after managing occurs
  uic->setSensitivity(name, status);
}

// Set the status of all IU list buttons
static void set_IU_group_status(Boolean status)
{
  for (int i=0; i<iuCount; i++)
    set_group_status(iu_list[i], status);
}

// Set the status of all TM list buttons
static void set_TM_group_status(Boolean status)
{
  for (int i=0; i<tmCount; i++)
    set_group_status(tm_list[i], status);
}

// -h- void checkTMs(const char *tester_name)
//
// Read the iu_data file and apply all button status updates based on the findings.
// This function hides and/or manages the button groups as needed.
//
void checkTMs(const char *tester_name)
{
  int   i, head_num;
  const char *const spaces = " \t";
  char  *tmPtr;
  char  *blankPtr;
  char  *headPtr;
  char  *prodNamePtr;
  char  line[STRING_SIZE];
  char  temp[STRING_SIZE];
  char  filename[NAME_LEN];

  FILE *fp;

  sprintf(filename, "/ltx/testers/%s/%s", tester_name, IU_DATA_FILE);
  fp = fopen (filename, "r");

  // If we can't open the iu_data file, ungray everything and exit.
  if ( !fp )
    {
      char szError[1024];
      printf("Could not open '%s': %s\n",filename, strerror_r(errno, szError, 1024));

      // Ungray everything
      set_TM_group_status(TRUE);
      set_IU_group_status(TRUE);

      return;
    }

  //gray out all the TMs
  set_TM_group_status(FALSE);

  // Clear out the iu_list, we're reading it again
  set_IU_group_status(FALSE);
  for (i=0; i<iuCount; i++)
    XtFree(iu_list[i]);
  iuCount = 0;

  // Read iu_data file and add all TM's found to the iu_list. Enable if TM is also in the tm_list.
  while ( fgets ( line, STRING_SIZE, fp) )
    {
      if (*line && (line[0] != '\n'))
        {
          if ( !strstr(line, "IU") && !strchr(line, '=') ) // skip header
            {
              if (diag_debug)
                errMgr->issue (ERR_INFO,"In checkTMs: %s\n", line);
              tmPtr = line + strspn(line, spaces);
              blankPtr = tmPtr + strcspn(tmPtr, spaces);
              headPtr = blankPtr + strspn(blankPtr, spaces);
              head_num = atoi(headPtr);
              *blankPtr = '\0';

			  //	product names might be included with the IU name now
			  //	if that is the case, remove it
			  //
			  prodNamePtr = strchr( tmPtr, '(' );
			  if ( prodNamePtr != NULL )
			  {
				  *prodNamePtr = '\0';
			  }

              // The tester inventory, which creates the
              // /ltx/testers/<testername>/user_data/iu_data file, prints the
              // tm names with lower case letters. However, the all_diags
              // file, which is the source for creating tm_list, uses upper
              // case letters for tm names. The following translates the
              // lower case names to upper case. Numbers, underscores, and
              // upper case letters are not changed.
              for (i=0; i  < (int)strlen(line); i++)
                {
                  if ( islower(line[i]) )
                    temp[i] = toupper(line[i]);
                  else
                    temp[i] = line[i];
                }
              temp[i] = '\0';

              // Add the stuff we read to the iu_list and ungray it!
              iu_list[iuCount] = (char *)XtNewString(temp);
              iuCount++;
              set_group_status(temp, TRUE);

            } //end if ( !strstr(line, "IU") && !strchr(line, '=') )
        } // end if (strlen(line) && (line[0] != '\n'))
    } //end while

  // Handle all special cases (not in iu_data file) here
  // Try to keep this type of hardcoded grouping to a minimum by adding new TM's to
  // the iu_data file (which is automatically grouped) instead of adding code here!!

  // The HSS is always physically present on X-series, but starting with
  // U5.1.X, it is not displayed in the inventory.  Since the optool diags
  // panel was written only with Xseries (and older LTX legacy testers) in
  // mind, there is no obvious way to check here for Xseries vs. DMDx vs. DMD.
  // The optool diag panel is not a customer feature for those testers (SMC+
  // is), so HSS is added here unconditionally.
  strncpy(temp, "HSS", STRING_SIZE);
  iu_list[iuCount] = (char *) XtNewString(temp);
  iuCount++;
  set_group_status(temp, TRUE);

  uic->setSensitivity("ALL", TRUE);

  // initialize all tester types here, just in case
  set_group_status("VX125", FALSE);
  set_group_status("VX250", FALSE);
  set_group_status("VX500", FALSE);
  set_group_status("VX3", FALSE);
  set_group_status("VX4", FALSE);
  set_group_status("VX5", FALSE);
  set_group_status("VX6", FALSE);
  set_group_status("CX", FALSE);
  set_group_status("FX1", FALSE);
  set_group_status("EX", FALSE);

  switch (digCrate)
    {
    case EVX_VX250:
      set_group_status("VX250", TRUE);
      break;
    case EVX_VX500:
      set_group_status("VX3", TRUE);
      set_group_status("VX500", TRUE);
      break;
    case EVX_VX4:
      set_group_status("VX4", TRUE);
      break;
    case EVX_VX5:
      set_group_status("VX5", TRUE);
      break;
    case EVX_VX6:
      set_group_status("VX6", TRUE);
      break;
    case EVX_CX:
      set_group_status("CX", TRUE);
      break;
    case EVX_FX1:
      set_group_status("CX", TRUE);  //Will need to change to just "FX1/CX" and update all_diags later
      set_group_status("VX6", TRUE);
      set_group_status("FX1", TRUE);
      break;

    default:
      // enable all but CX/FX1
      set_group_status("VX125", TRUE);
      set_group_status("VX250", TRUE);
      set_group_status("VX3", TRUE);
      set_group_status("VX500", TRUE);
      set_group_status("VX4", TRUE);
      set_group_status("VX5", TRUE);
      set_group_status("VX6", TRUE);
      set_group_status("FX1", FALSE);
      set_group_status("CX", FALSE);
      break;
    }

  fclose(fp);

  // If we have an ex_testhead IU, enable EX grouping
  if(uic->getSensitivity("EX_BACKPLANE") || (uic->getSensitivity("EX_BACKPLANE_FX1")))
    set_group_status("EX", TRUE);

  // Apply the status of all the buttons
  apply_checker_status();

  // Debugging Help
  //	dump_checker_info();
  //	dump_tm_list();
  //	dump_iu_list();
}


// added from old tif.cxx...
//-h- void popupWarningDialog (char *msg)
//
// This dialog is used by the diagnostics panel to give the user a warning.
// The warning message is sent through "msg". Currently, it is used to tell
// the user that a program is already loaded or that the debugging session
// is in progress. The question (msg) should be written in such a way, that
// takes yes or no as the only choices.
// the routine simulates the X main loop in order to wait for the user's
// response.
// It returns the answer, which can be 1 or 0. 1 indicates yes and 0, no.
//
static int popupWarningDialog (const char *msg)
{
    static int  answer;
    static Widget      loadWarning;
    XmString    question, yes, no;

    if (diag_debug)
        errMgr->issue (ERR_INFO,"In popupWarningDialog with message: %s\n", msg);

    if (!loadWarning)
    {
        loadWarning = XmCreateWarningDialog(toplevel,
                                            const_cast<char*>("Operator Tool Warning Dialog"),
                                            NULL, 0);
        question = XmStringCreateLocalized(const_cast<char*>(msg));
        yes =  XmStringCreateLocalized(const_cast<char*>("YES"));
        no =  XmStringCreateLocalized(const_cast<char*>("NO"));
        XtVaSetValues(loadWarning,
                      XmNmessageString, question,
                      XmNokLabelString, yes,
                      XmNcancelLabelString, no,
                      XmNdefaultButtonType, XmDIALOG_CANCEL_BUTTON,
                      XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
                      NULL);

        XmStringFree(question);
        XmStringFree(yes);
        XmStringFree(no);
        // don't want a help button yet
        XtUnmanageChild(XmMessageBoxGetChild(loadWarning,
                                             XmDIALOG_HELP_BUTTON));

        XtAddCallback(loadWarning, XmNokCallback, loadWarning_CB,
                      (XtPointer) &answer);
        XtAddCallback(loadWarning, XmNcancelCallback, loadWarning_CB,
                      (XtPointer) &answer);
    }
    answer = 2;
    XtManageChild(loadWarning);
    XtPopup(XtParent(loadWarning), XtGrabNone);

    //while the user hasn't given an answer, simulate the main loop.
    while (answer == 2)
        XtAppProcessEvent (app_context, XtIMAll);

    XtPopdown (XtParent (loadWarning));
    return answer;
}


//-h- static void loadWarning_CB (Widget,)
//  This callback is invoked when the user is asked if they
//  want to unload a program to run diagnostics
//
static void loadWarning_CB (Widget , XtPointer client_data, XtPointer call_data)
{
    int *answer = (int *) client_data;
    XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *) call_data;

    switch (cbs->reason)
    {
      case XmCR_OK:
        *answer = True;
        break;
      case XmCR_CANCEL:
        *answer = False;
        break;
      default:
        return;
    }
}


//-h- static void do_popup_ts_dialog()
//    pops up the troubleShooting dialog.
//
void do_popup_ts_dialog()
{
    char dialog_name[128];
    char prog_name[128];

    strcpy(prog_name, program->getProgramName());

    if (program->getStatus() == EVXA::OK)
    {
        if (strlen(prog_name))
        {
            sprintf(dialog_name, "%sDialog",prog_name);
            if (diag_debug)
                errMgr->issue (ERR_INFO,"In do_popup_ts_dialog for '%s' program\n", dialog_name);
            uic->post (dialog_name, (char **)NULL, 0, NULL,NULL);
        }
        else
        {
            errMgr->issue (ERR_WARNING, "Can not query mode variables. No program is loaded.\n");
        }
    }
    else
        errMgr->issue (ERR_ERROR,"Problem with tester: %s\n",
                       program->getStatusBuffer());
}


//-h- int makeSubPanel(char *sub_panel_name, Widget parent)
int makeSubPanel(char *sub_panel_name, Widget parent)
{
    Widget diagQueue;

    if(!strcmp(sub_panel_name, "Queue"))
    {
        diagQueue = XtVaCreateManagedWidget( "diagQueue",
                                             xmScrolledWindowWidgetClass,
                                             parent,
                                             XmNscrollingPolicy, XmAUTOMATIC,
                                             XmNheight, 200,
                                             XmNpaneMinimum, 200,
                                             XmNpaneMaximum, 200,
                                             XmNscrollBarDisplayPolicy, XmAS_NEEDED,
                                             XmNvisualPolicy, XmCONSTANT,
                                             NULL );
        createQueue(diagQueue);
        return True;
    }
    else
    {
        errMgr->issue (ERR_ERROR,"Sub panel %s is not defined in Operator Tool\n",
                       sub_panel_name);
        return False;
    }

}

//-h-   void popup_error_function (message, popup)
//      char *message    -- the error message
//      Popup *popup     -- object sending message
//
//  The PopupErrorFunction for debugger dynamic popups.
//
void popup_error_function (char *message, Popup *popup)
{
    popup->dismissDialog();
    errMgr->issue (ERR_ERROR,"%s\n",message);
}


// -h- void apply_dlist_status() - This function will apply the current state of the
//                                    "Dlist" Menu option in the diag panel to the
//                                    settings in the Dlog Setup menu.
static void apply_dlist_status()
{
  const char* enable_expr;
  int index;

  // Set the appropriate enable expression for this index
  if(strcmp(dlist_value, "all") == 0)
    {
      enable_expr = "Dlog:FilterOn";
      setDatalogOn();
    }
  else if(strcmp(dlist_value, "fails_only") == 0)
    {
      enable_expr = "Dlog:FailOnly";
      setDatalogFail();
    }
  else
    {
      enable_expr = "Dlog:FilterOff";
      setDatalogOff();
    }

  // Find the dlog index for the ascii output...
  index = program->findDlogMethod("enVision_AsciiDL");

  // If the dlog method is set up in this program, apply the change.
  if(index >= 0)
    {
      // Apply the changes
      program->setDatalogString(index, 0, enable_expr);
      program->setDatalogString( -1, -1,  "EXEC_OUTPUT_CHANGE");
    }

}

// -h- Boolean apply_dlog_status() - This function will apply the current state of the
//                                   "Dlog" Menu option in the diag panel to the
//                                   settings in the Dlog Setup menu.
static void apply_dlog_status()
{
  const char* enable_expr;
  int index;

  // Set the appropriate enable expression for this index
  if(strcmp(dlog_value, "all") == 0)
  {
     enable_expr = "Dlog:FilterOn";
  }
  else if(strcmp(dlog_value, "fails_only") == 0)
  {
     enable_expr = "Dlog:FailOnly";
  }
  else
  {
     enable_expr = "Dlog:FilterOff";
  }
  // Find the dlog index for the ascii output...
  const char *apply_dlogs[] = { "STDFV4_BinaryDL", "DCV_STDFV4"};
  for (int ii=0; ii < 2; ii++)
  {
     index = program->findDlogMethod(apply_dlogs[ii]);

     // If the dlog method is set up in this program, apply the change.
     if(index >= 0)
     {
	// Apply the changes
	program->setDatalogString(index, 0, enable_expr);
	program->setDatalogString( -1, -1,  "EXEC_OUTPUT_CHANGE");
     }
  }
}



// Sets the status of all checker buttons
static void apply_checker_status()
{
  for(int i = 0 ; i < checkerCount ; i++)
    {
      apply_single_checker_status(&checkersInfo[i]);
    }
}

static VOID set_prog_type(CHECKERS_INFO* info, char* type_str, char* name)
{
  if(strcmp(type_str, "") == 0)
    {
      // No type specified, try and figure it out from the name.
      if(strstr(name, "_ck"))
        info->type = CHECKER;
      else if(strstr(name, "_cal"))
        info->type = CAL;
      else
        info->type = UTILITY;
    }
  else if(strstr(type_str, "CHECK") || strstr(type_str, "CHK"))
    info->type = CHECKER;
  else if(strstr(type_str, "CAL"))
    info->type = CAL;
  else if(strstr(type_str, "UTIL"))
    info->type = UTILITY;
  else if(strstr(type_str, "EXT"))
    info->type = EXTENDED;
  else
    info->type = UNDEFINED;
}

// Sets the status of a single checker button
static void apply_single_checker_status(CHECKERS_INFO* info)
{
  Boolean testersFlg, andFlg, orFlg, notFlg;
  char* name = (char*)info->logInfo->get_name();

  // Check if we're using one of the tester types given
  if(strcmp(info->testerList, "") != 0)
    testersFlg = check_any_enabled_list(info->testerList);
  else
    testersFlg = TRUE;

  // Check if all the AND'd items are enabled
  if(strcmp(info->andList, "") != 0)
    andFlg = check_all_enabled_list(info->andList);
  else andFlg = TRUE;

  // Check if any of the OR'd items are enabled
  if(strcmp(info->orList, "") != 0)
    orFlg = check_any_enabled_list(info->orList);
  else
    orFlg = TRUE;

  // Check if any of the NOT items are enabled
  if(strcmp(info->notList, "") != 0)
    notFlg = check_any_enabled_list(info->notList);
  else
    notFlg = FALSE;

  if(testersFlg && andFlg && orFlg && !notFlg)
    info->enabled = TRUE;
  else
    info->enabled = FALSE;

  // Set the status of this group/button
  set_group_status(name, info->enabled);
}

// Returns TRUE if any of the list items are enabled
static Boolean check_any_enabled_list(char* list)
{
  char buffer[MAX_LEN+2];
  char* temp = &buffer[0];
  strcpy(buffer, list);
  char* l;
  if(strchr(buffer, ','))
    {
      temp = strtok_r(buffer, ",", &l);
      while(temp)
        {
          if(strcmp(temp, "ALL") == 0)
            return(TRUE);
          if(uic->getSensitivity(temp))
            return(TRUE);
          temp = strtok_r(NULL, ",", &l);
        }
    }
  else
    {
      if(strcmp(temp, "ALL") == 0)
        return(TRUE);
      if(uic->getSensitivity(temp) == TRUE)
        return(TRUE);
    }

  return(FALSE);
}

// Returns TRUE if all of the list items are enabled
static Boolean check_all_enabled_list(char* list)
{
  char buffer[MAX_LEN+2];
  char* temp = &buffer[0];
  strcpy(buffer, list);
  char* l;
  if (strchr(buffer, ','))
    {
      temp = strtok_r(buffer, ",", &l);
      while(temp)
        {
          if(!uic->getSensitivity(temp))
            return(FALSE);

          temp = strtok_r(NULL, ",", &l);
        }
    }
  else
    {
      if(!uic->getSensitivity(temp))
        return(FALSE);
    }

  return(TRUE);
}

static VOID add_items_to_tm_list(char* list)
{
  int i, found = 0;
  char buffer[MAX_LEN+2];
  char* temp = &buffer[0];
  strcpy(buffer, list);
  char* l;
  if (strchr(buffer, ','))
    {
      temp = strtok_r(buffer, ",", &l);
      while(temp)
        {
          // Add to list
          for(i=0 ; i < tmCount ; i++)
            {
              if(strcmp(tm_list[i], temp) == 0)
                found = 1;
            }
          if(!found)
            {
              tm_list[tmCount] = (char *)XtNewString(temp);
              tmCount++;
            }
          found = 0;
          temp = strtok_r(NULL, ",", &l);
        }
    }
  else
    {
      // Add to list
      for(i=0 ; i < tmCount ; i++)
        {
          if(strcmp(tm_list[i], temp) == 0)
            found = 1;
        }
      if(!found)
        {
          tm_list[tmCount] = (char *)XtNewString(temp);
          tmCount++;
        }
    }
}



static void show_pwrup_err_confirm_dialog ()
{
    const char* msg = "WARNING: powerup errors exist!\n\nActual inventory may not match the tester\nconfiguration.\n\nPlease investigate and correct these errors\nbefore running diagnostics.";
    static int  answer;
    static Widget      loadWarning;
    XmString    question, yes, no, title;

    if (!loadWarning)
    {
        loadWarning = XmCreateWarningDialog(toplevel,
                                            const_cast<char*>("Diagnostics Panel Warning"),
                                            NULL, 0);
        question = XmStringCreateLocalized(const_cast<char*>(msg));
        yes =  XmStringCreateLocalized(const_cast<char*>("View Errors"));
        no =  XmStringCreateLocalized(const_cast<char*>("Ignore and Continue"));
        title = XmStringCreateLocalized(const_cast<char*>("Diagnostics Panel Warning"));
        XtVaSetValues(loadWarning,
                      XmNmessageString, question,
                      XmNokLabelString, yes,
                      XmNcancelLabelString, no,
                      XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
                      XmNdialogTitle, title,
                      NULL);

        XmStringFree(question);
        XmStringFree(yes);
        XmStringFree(no);
        XmStringFree(title);
        // don't want a help button yet
        XtUnmanageChild(XmMessageBoxGetChild(loadWarning,
                                             XmDIALOG_HELP_BUTTON));

        XtAddCallback(loadWarning, XmNokCallback, loadWarning_CB,
                      (XtPointer) &answer);
        XtAddCallback(loadWarning, XmNcancelCallback, loadWarning_CB,
                      (XtPointer) &answer);
    }
    answer = 2;
    XtManageChild(loadWarning);
    XtPopup(XtParent(loadWarning), XtGrabNone);

    //while the user hasn't given an answer, simulate the main loop.
    while (answer == 2)
        XtAppProcessEvent (app_context, XtIMAll);

    XtPopdown (XtParent (loadWarning));

    // Display the powerup errors dialog
    if(answer == 1)
      check_tester_config(uic_widget, uic_callback_struct->event);
}

// end of file

