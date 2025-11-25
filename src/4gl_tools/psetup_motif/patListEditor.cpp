////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
#include <Xm/Xm.h>
#include <X11/Intrinsic.h>
#include <Xm/MwmUtil.h>
//
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>

#include <sys/resource.h>

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif

#include "NewPatternDialog.h" // sbadalya 151384 01-10-2014
#include <sys/types.h>
#include <sys/wait.h>

#define SELECT_SOURCE_PATH_DLG_TITLE "Select Source path"
#define SELECT_BINARY_PATH_DLG_TITLE "Select Binary path"

const int PLIST_SHEET_SIDE = 0;
const int PLIST_OUTPUT_SIDE = 1;
const int DEFAULT_PLIST_PERCENTAGE = 50;

extern void dlg_hide_cb( Widget, XtPointer client_data, XtPointer );
extern void ManageDialogCenteredOnPointer(Widget dialogChild);
extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
// // pattern list's column number defines
const char PLIST_ROW_NUMBER_COL = 0;
const char PLIST_NAME_COL = PLIST_ROW_NUMBER_COL +1;
const char PLIST_MULTI_COL = PLIST_NAME_COL+1;
const char PLIST_FILENAME_COL = PLIST_MULTI_COL+1;
const char PLIST_SRCPATH_COL = PLIST_FILENAME_COL+1;
const char PLIST_BINPATH_COL = PLIST_SRCPATH_COL+1;

const char *PATTERN_LIST_TITLE = "Pattern List";

const char PLIST_ROW_NUMBER_MENU = 0;
const char PLIST_NAME_MENU = PLIST_ROW_NUMBER_MENU+1;
const char PLIST_MULTI_MENU = PLIST_NAME_MENU+1;
const char PLIST_FILE_NAME_MENU = PLIST_MULTI_MENU+1;
const char PLIST_SRC_PATH_MENU = PLIST_FILE_NAME_MENU+1;
const char PLIST_BIN_PATH_MENU = PLIST_SRC_PATH_MENU+1;

#define SEARCH_FIND_NEXT 0
#define SEARCH_HIGHLIGHT 1
#define SEARCH_CLEAR 2

#define PAT_DEL_WARNING_STR "There is no undo for delete of pattern row(s).\nDo you want to continue?"

// PatternSetup XmTextFindString with case sensetive/insensetive option
Boolean PSTextFindString(Widget, XmTextPosition, char *, XmTextDirection, Boolean, XmTextPosition *);

//////////////////////////////////////////////////////////
/*
** AskQuestion() -- a generalized routine that asks the user a question
** and returns the OK(1)/Cancel(2) response.
*/
int AskQuestion (Widget parent, const char *question)
{
    static Widget       dialog;
    static int          answer;
    void                response(Widget, XtPointer, XtPointer);
    extern XtAppContext app;

    if (!dialog)
    {
        XmString title = XmStringCreateLocalized ((char *) "Warning");
        dialog = XmCreateQuestionDialog (parent, (char *)"dialog", NULL, 0);
        XtVaSetValues (dialog, XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL, XmNdialogTitle, title, NULL);
        //XtSetSensitive (XtNameToWidget (dialog, "Help"), False);
        XtUnmanageChild (XtNameToWidget (dialog, "Help"));
        XtAddCallback (dialog, XmNokCallback, response, (XtPointer) &answer);
        XtAddCallback (dialog, XmNcancelCallback, response, (XtPointer) &answer);
        XmStringFree (title);
    }
    answer = 0;
    XmString text = XmStringCreateLocalized ((char *) question);
    XtVaSetValues (dialog, XmNmessageString, text, NULL);
    XmStringFree (text);
    XtManageChild (dialog);
    /* while the user hasn't provided an answer, simulate main loop.
    ** The answer changes as soon as the user selects one of the
    ** buttons and the callback routine changes its value.
    */
    while (answer == 0)
        XtAppProcessEvent (app, XtIMAll);
    XtUnmanageChild (dialog);
    return answer;
}

/* response() --The user made some sort of response to the
** question posed in AskQuestion(). Set the answer (client_data)
** accordingly and destroy the dialog.
*/
void response (Widget widget, XtPointer client_data, XtPointer call_data)
{
    int *answer = (int *) client_data;
    XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *) call_data;

    switch (cbs->reason) {
        case XmCR_OK     : *answer = 1;   break;
        case XmCR_CANCEL : *answer = 2;    break;
        default          : return;
    }
}
//////////////////////////////////////////////////////////

static std::string str_menu_names[] = {
    "Cut", "Copy", "Paste", "separator", "Find...", "Clear"
};

void focus_changed_cb(Widget w, XtPointer client_data, XtPointer)
{
    PatListEditor *pEditor = (PatListEditor*)client_data;
    if(pEditor)
    {
        pEditor->SetFocusedWidget(w);
    }
}

Widget CreateFileSelectionDialog(Widget parent_widget, XtCallbackProc okCallback, XtPointer client_data)
{
    Widget dialog;

    // create selection dialog
    Cardinal ac = 0;
    Arg args[5];
    ac = 0;
    XtSetArg(args[ac], XmNfileTypeMask, XmFILE_DIRECTORY); ac++;
    XtSetArg(args[ac], XmNdialogStyle, XmDIALOG_APPLICATION_MODAL); ac++;
    dialog = XmCreateFileSelectionDialog (parent_widget, (char*)"Files", args, ac);
    XtUnmanageChild(XmSelectionBoxGetChild( dialog, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild( dialog, XmDIALOG_SELECTION_LABEL));
    XtUnmanageChild(XmSelectionBoxGetChild( dialog, XmDIALOG_TEXT));

    XtUnmanageChild(XtNameToWidget(dialog, "*Items"));
    XtUnmanageChild(XtParent(XtNameToWidget(dialog, "*ItemsList")));
    XtUnmanageChild(XtNameToWidget(dialog, "*FilterLabel"));
    XtUnmanageChild(XtNameToWidget(dialog, "*FilterText"));

    XmString lbl = XmStringCreateLocalized((char*)"Enter folder path:");
    XtVaSetValues(XtNameToWidget(dialog, "*DirL"), XmNlabelString, lbl, NULL);
    XmStringFree(lbl);

    XtAddCallback(dialog, XmNokCallback,okCallback, client_data);
    XtAddCallback(dialog, XmNcancelCallback, dlg_hide_cb, (XtPointer)dialog);

    XtUnmanageChild (dialog);

    return dialog;
}

//////////////////////////////////////////////////////////////////////
/////////////////////// Recompile Patterns //////////////////////////
LTXC::Cosmos::Mutex recompileMutex;
#define MUTEX_LOCK  LTXC::Cosmos::Mutex::Lock lock(recompileMutex)

static pid_t*   childpid = NULL;
static int      maxfd;

#define MAX_CHARS_IN_OUTPUT_TXT 500000
static std::string output_buf;

static unsigned int update_interval = 200; // update interval in millisecons

void update_output_txt_cb(XtPointer client_data, XtIntervalId *id)
{
    PatListSheet *pSheet = (PatListSheet *) client_data;
    if(pSheet == NULL) { return; }

    static std::string str_buf;

    {
        MUTEX_LOCK;
        str_buf = output_buf;
        output_buf.clear();
    }

    PatListEditor *pEditor = (PatListEditor *) pSheet->GetEditor();
    if(pEditor)
    {
        pEditor->AddMsgToOutputWindow(str_buf);
    }

    if(pSheet->IsRecompilingNow())
    {
        XtAppAddTimeOut(XtWidgetToApplicationContext(main_window), update_interval,
                        update_output_txt_cb, (XtPointer) pSheet);
    }
}

#define OPEN_MAX_GUESS   256
signed int ps_open_max(void)
{
    signed int openmax;
    struct rlimit rl;

    if ((openmax = sysconf(_SC_OPEN_MAX)) < 0 || openmax == LONG_MAX)
    {
        if (getrlimit(RLIMIT_NOFILE, &rl) < 0)
        {
            //fprintf(stderr, "can't get file limit\n");
        }
        if (rl.rlim_max == RLIM_INFINITY)
            openmax = OPEN_MAX_GUESS;
        else
            openmax = rl.rlim_max;
    }

    return(openmax);
}

FILE* ps_popen(const char *cmdstring, const char *type)
{
    int     i;
    int     pfd[2];
    pid_t   pid;
    FILE    *fp;

    // only allow "r" or "w"
    if ((type[0] != 'r' && type[0] != 'w') || type[1] != 0)
    {
        errno = EINVAL;     // required by POSIX
        return(NULL);
    }

    if (childpid == NULL)
    {
        // first time through
        // allocate zeroed out array for child pids
        maxfd = ps_open_max();
        if((childpid = (pid_t*)calloc(maxfd, sizeof(pid_t))) == NULL)
            return(NULL);
    }

    if(pipe(pfd) < 0)
        return(NULL);   // errno set by pipe()

    if((pid = fork()) < 0)
    {
        return(NULL);   // errno set by fork()
    }
    else if (pid == 0)                           // child
    {
        if(*type == 'r')
        {
            close(pfd[0]);
            if(pfd[1] != STDOUT_FILENO)
            {
                dup2(pfd[1], STDOUT_FILENO);
                dup2(pfd[1], STDERR_FILENO);
                close(pfd[1]);
            }
        }
        else
        {
            close(pfd[1]);
            if(pfd[0] != STDIN_FILENO)
            {
                dup2(pfd[0], STDIN_FILENO);
                close(pfd[0]);
            }
        }

        // close all descriptors in childpid[]
        for (i = 0; i < maxfd; i++)
        {
            if (childpid[i] > 0)
                close(i);
        }

        execl("/bin/sh", "sh", "-c", cmdstring, (char *)0);
        _exit(127);
    }

    // parent continues...
    if (*type == 'r')
    {
        close(pfd[1]);
        if((fp = fdopen(pfd[0], type)) == NULL)
            return(NULL);
    }
    else
    {
        close(pfd[0]);
        if((fp = fdopen(pfd[1], type)) == NULL)
            return(NULL);
    }

    childpid[fileno(fp)] = pid; /* remember child pid for this fd */

    return(fp);
}

int ps_pclose(FILE *fp)
{
    int     fd, stat;
    pid_t   pid;

    if(childpid == NULL)
    {
        errno = EINVAL;
        return -1;  // ps_popen() has never been called
    }

    fd = fileno(fp);
    if((pid = childpid[fd]) == 0)
    {
        errno = EINVAL;
        return -1;  // fp wasn't opened by ps_popen
    }

    childpid[fd] = 0;
    if(fclose(fp) == EOF)
    {
        return -1;
    }

    while(waitpid(pid, &stat, 0) < 0)
    {
        if(errno != EINTR)
        {
            if(errno == ECHILD)
                return -2;
            if(errno == EINVAL)
                return -3;

            return -1;  // error other than EINTR from waitpid
        }
    }

    return stat; // return child's termination status
}

void *start_recompile(void *ptr)
{
    PSThread *pThread = (PSThread *) ptr;
    if(pThread == NULL) { return NULL; }

    std::string strCmd = pThread->GetRunCommand();
    if(strCmd.empty()) { return NULL; }

    std::string str;

    // Prepare error string (just in case...)
    std::string strErr = "Error executing \"" + strCmd + "\"\n";

    // Launch new process and create a pipe for its stdout
    FILE* f_task_stream = ps_popen(strCmd.c_str(), "r");
    if (f_task_stream)
    {
        char buffer[6000];
        while (fgets(buffer, sizeof(buffer), f_task_stream) != NULL)
        {
            // See if long text should be wrapped
            char* pStart = buffer;
            char* pEnd = buffer;
            char* ptr;

            do
            {
                while(*pEnd   &&   *pEnd != '\n')
                    pEnd++;

                // While string is too long
                while(*pEnd   &&   pEnd - pStart > 500)
                {
                    // Find first delimiter next to that position
                    ptr = pStart + 500;
                    while(*ptr && isalnum(*ptr) && (ptr - pStart < 30))
                        ptr++;

                    if(*ptr)
                    {
                        str.append(pStart, ptr - pStart);
                        str += '\n';
                        pStart = ptr;
                    }
                }

                if(*pEnd == '\n')
                    pEnd++;

                str.append(pStart, pEnd - pStart);

                pStart = pEnd;

            } while(*pEnd);

            {
                MUTEX_LOCK;
                output_buf += str;
            }

            str.clear();
        }

        if(ferror(f_task_stream))
        {
            strErr += "(task output reading error)\n";
        }
        else
        {
            //EV_ASSERT0(feof(f_task_stream), "feof(f_task_stream)");

            int ipRet = ps_pclose(f_task_stream);

            if (WIFEXITED(ipRet))
            {
                ipRet = WEXITSTATUS(ipRet);

                if(ipRet < 100)
                {
                    return NULL; // success
                }

                if(ipRet == 127) // ps_popen returns 127 if execl() call returns. This happen if file not found
                {
                    strErr += "File not found\n";
                }
                else
                {
                    // unfortunatelly at this point we can't find the reason (retrieve errno from other process)
                    // why this had happenned.
                    strErr += "(Try to recompile it without PatternSetup tool to find the reason.)\n";
                }
            }
            else if(WIFSIGNALED(ipRet))
            {
                ipRet = WTERMSIG(ipRet);

                const char* szSignalName;
                switch(ipRet)
                {
                   case SIGHUP:  szSignalName = "SIGHUP";
                                 break;
                   case SIGINT:  szSignalName = "SIGINT";
                                 break;
                   case SIGQUIT: szSignalName = "SIGQUIT";
                                 break;
                   case SIGILL:  szSignalName = "SIGILL";
                                 break;
                   case SIGABRT:  szSignalName = "SIGABRT";
                                 break;
                   case SIGFPE:  szSignalName = "SIGFPE";
                                 break;
                   case SIGKILL: szSignalName = "SIGKILL";
                                 break;
                   case SIGSEGV: szSignalName = "SIGSEGV";
                                 break;
                   case SIGPIPE:  szSignalName = "SIGPIPE";
                                 break;
                   case SIGALRM: szSignalName = "SIGALRM";
                                 break;
                   case SIGTERM: szSignalName = "SIGTERM";
                                 break;
                   case SIGCHLD: szSignalName = "SIGCHLD";
                                 break;
                   case SIGCONT: szSignalName = "SIGCONT";
                                 break;
                   case SIGSTOP: szSignalName = "SIGSTOP";
                                 break;
                   case SIGTSTP: szSignalName = "SIGTSTP";
                                 break;
                   case SIGTTIN: szSignalName = "SIGTTIN";
                                 break;
                   case SIGTTOU: szSignalName = "SIGTTOU";
                                 break;
                   default:      szSignalName = "unknown";
                }

                char buf[255];
                sprintf(buf, "Recompile interrupted by a signal %d (%s)\n", ipRet, szSignalName);
                strErr += buf;
            }
            else
            {
                strErr += "(unknown reason)\n";
            }
        }
    }
    else
    {
        strErr += "(Recompile output redirection error)\n";
    }

    MUTEX_LOCK;
    output_buf += str;

    return NULL;
}

//******************************************************************************
//
//     P S T H R E A D   C L A S S
//
//******************************************************************************
PSThread::~PSThread()
{
    //TR_DEBUG0 ( PSET_TOOL, BIT_9, 0, " PSThread::~PSThread() " );
}

void PSThread::createThread()
{
    startup();
}

void PSThread::Exec()
{
    //TR_DEBUG1( PSET_TOOL, BIT_11, 0, "PSThread::::Exec() ......%s", getName().c_str());

    if(m_pthreadFunc)
        m_pthreadFunc( this );
}

/**********************************************************
* *
* *
* *       P A T L I S T   S H E E T  I N T E R F A C E
* *
* *
**********************************************************/
PatListSheet::PatListSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *g_gcm, int numRows)
:EditorSheet(ed, args, ac, sheet, g_gcm,  NULL, numRows, 3),
    m_adapter(NULL), m_inherit_pattern_finder(NULL), m_template_pattern_finder(NULL), newPatternDlg(NULL), // sbadalya 151384 01-10-2014
    m_addPatternDlg(NULL), m_pathSelectionDlg(NULL), m_bAddAsInherited(false), m_bAskForDelete(true), m_pRecompileThread(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  ViewSheetAdapter();

    // to get past the internals of the spreadsheet otherwise you'll never change the
    // column widths
    int minWidths[6] = {20, 100, 50, 100, 120, 120};
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    SetScrollRow(1);

    m_popup_menu = create_popup_menu();
}

PatListSheet::~PatListSheet()
{
    if( m_adapter )
    {
        delete m_adapter;
    }

    if(m_pRecompileThread)
    {
        delete m_pRecompileThread;
    }

    // sbadalya 151384 01-10-2014
    if (newPatternDlg)
    {
        delete newPatternDlg;
    }
}

void PatListSheet::FlushContents(Boolean suppressRedraw)
{
    // enable/disable namespace button and text box (readonly, background)
    PatListEditor *pEditor = (PatListEditor *) GetEditor();
    if(pEditor)
    {
        bool bEdit = IsNamespaceEditable();

        Widget w = pEditor->GetNamespaceTxtWidget();
        if ( w )
        {
            XtVaSetValues(w, XmNeditable, bEdit, NULL);

            if ( gcm )
            {
                XtVaSetValues ( w, XmNbackground, gcm->get_color( bEdit ? GCM_WHITE : GCM_CELL_READONLY), NULL );
            }
        }

        // sbadalya 152607 05-12-2015
        w = pEditor->GetNamespaceBtnWidget();
        if ( w )
        {
            XtVaSetValues(w, XmNsensitive, bEdit, NULL);
        }
    }

    EditorSheet::FlushContents(suppressRedraw);
}

void PatListSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL) { return; }

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if (GetCellLocation(rr, 1, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[0] = 20;
    for(int cc = 1; cc < num_cols; cc++)
    {
        // for the patternlist editor,we only have a few columns. The pins should get the bulk
        // of that space.
        int textWidth = PSET_DEFAULT_MIN_COL_WIDTH;// by default I'm not going smaller than this
        if(cc == PLIST_NAME_COL)
            textWidth = 100;
        else if(cc == PLIST_FILENAME_COL)
            textWidth = 100;
        else if(cc == PLIST_SRCPATH_COL || cc == PLIST_BINPATH_COL)
            textWidth = 120;

        Boolean last_chance = False; // in case we are spanning a row

        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will automatically set
        // everything to the default
        if(first_visible_row >= 0)
        {
            for(rr = first_visible_row; rr < num_rows; rr++)
            {
                int rowWidth = -1;
                int left= 0, top=0, right=0, bottom=0;
                if (!GetCellLocation(rr, cc, left, top, right, bottom))
                {
                    if(last_chance)
                    {
                        break; // stop when we get to non visible
                    }

                    last_chance = True;
                }

                last_chance = False;
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc,&style);

                const char* text = getCellObjectText(rr, cc, mode);
                if(text)
                {
                    rowWidth = XTextWidth(style.font, text, strlen(text));
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { rowWidth += LEVEL_QUANTA; }
                }

                textWidth = maxWidth(rowWidth,textWidth);
            }
        }
        if(cc == PLIST_NAME_COL) { textWidth += LEVEL_QUANTA; }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

void PatListSheet::MoveCursorDown()
{
    int ss_row = -1, ss_col = -1;

    // ss_row, ss_col will remain -1 if no entry cell is set
    EntryCell(ss_row, ss_col);
    if(ss_row >= 1)
    {
        int toRow = ss_row, toCol = -1, obscuringRow = -1, obscuringCol = -1;

        FetchCellOverlap(ss_row, PLIST_NAME_COL, toRow, toCol, obscuringRow, obscuringCol);
        ss_row = toRow +1;
        ChangeEntryCell( toRow +1, PLIST_NAME_COL);
        SelectCells(toRow+1, PLIST_NAME_COL, toRow+1, PLIST_NAME_COL);
    }
}

void PatListSheet::DrawCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL) return;
    PSetupEditor * ed = (PSetupEditor*)GetEditor();
    if(ed == NULL) { return; }

    Widget wid = GetWidget();
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True);

    int width = 0, height = 0;
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL) return;

    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    char node_type = getRowNodeType(ss_row);
    EW_TYPE editor_type = getRowEditorType(ss_row);
    char folder_state = getRowFolderState(ss_row);
    // since we've got a tree model, what level is this row at, but we abandon
    // the root level -- hence the -1
    int level = getRowNodeLevel(ss_row);
    level = level < 0? 0: level;

    //fprintf(stderr, "drawcell::string(%d) @ level(%d) = %s\n",
    //        ss_row,level, EV_NS(cell->FetchCellDisplayStr()));
    TR_DEBUG3 ( PSET_TOOL, BIT_6, 0,"drawcell::string(%d) @ level(%d) = %s",
                ss_row, level, EV_NS(cell->FetchCellDisplayStr()));

    // erase the current background
    Pixel bg;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,NULL);

    // set up our line drawing stuff
    XSetLineAttributes ( display, gc, 1, LineSolid, CapProjecting, JoinMiter );
    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );

    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);
    int v_center_pt = top + LEVEL_QUANTA/2;

    if(node_type == TF_TREE_FOLDER)
    {
        XDrawRectangle( display, window, gc, from_x, from_y,
                        to_x - from_x, to_y - from_y);

        if(folder_state == TF_TREE_FOLDER_OPENED)
        {
            XDrawString(display, window, gc,
                        left + 5 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "-", strlen("-"));
        }
        else if(folder_state == TF_TREE_FOLDER_CLOSED)
        {
            XDrawString(display, window, gc,
                        left + 5 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "+", strlen("+"));
        }
    }
    else if(node_type == TF_TREE_FILE && !(spare1 & PS_IS_EMPTY))
    {
        Pixmap cellpat = ed->GetPixmap(PSETUP_PATTERN_PIXMAP);
        if (getIconDimensions(cellpat, (unsigned int *)&width,
                              (unsigned int *)&height))
        {
            width = height = 16;
        }
        if (cellpat != None)
        {
            XCopyArea( display, cellpat, window,  gc, 0, 0, width, height,
                       left + ( LEVEL_QUANTA * level ), // dest x
                       top );  // do icon
        }
    }
}

void PatListSheet::spawnPatternTool(int ss_row, int ss_col)
{
    BaseSymbol * bs = getCellObject(ss_row, ss_col);
    EV_Comm * comm = get_ev_comm(bs);
    if (comm && bs)
    {
        comm->set_uif1(0); // if we ever want to send the segment....
        comm->set_uif2(0); // which vector?
        if ( comm->examine_object ( bs ) )
        {
            psetToolApp->SetWatchCursor(True);
            return;
        }
    }
}

void PatListSheet::AbortDialogs()
{
    if(m_inherit_pattern_finder)
    {
        m_inherit_pattern_finder->Hide();
    }

    if(m_template_pattern_finder)
    {
        m_template_pattern_finder->Hide();
    }

    // sbadalya 151384 01-10-2014
    if(newPatternDlg)
    {
        newPatternDlg->Hide();
    }

    if(m_addPatternDlg)
    {
        XtUnmanageChild(m_addPatternDlg);
    }

    if(m_pathSelectionDlg)
    {
        XtUnmanageChild(m_pathSelectionDlg);
    }
}

void PatListSheet::DisableDialogs(Boolean enable)
{
    if(m_inherit_pattern_finder)
    {
        Widget wid = m_inherit_pattern_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        wid = m_inherit_pattern_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        wid = m_inherit_pattern_finder->GetSelectionBoxChild( XmDIALOG_LIST );
        if(wid && XtIsManaged(wid))
        {
            // XtSetSensitive(wid, enable);
        }
    }

    if(m_template_pattern_finder)
    {
        Widget wid = m_template_pattern_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        wid = m_template_pattern_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }

    // sbadalya 151384 01-10-2014
    if(newPatternDlg)
    {
        newPatternDlg->Disable(enable);
    }

    if(m_addPatternDlg)
    {
        Widget wid = XmSelectionBoxGetChild ( m_addPatternDlg, XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }

    if(m_pathSelectionDlg)
    {
        Widget wid = XmSelectionBoxGetChild ( m_pathSelectionDlg, XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }
}

// tell the browser we've restructured
void PatListSheet::UpdateBrowser()
{
    PatListEditor *pEditor = (PatListEditor *) GetEditor();
    if(pEditor)
    {
        EW_Event * pEvent = new EW_Event(EW_Event::EW_REFRESH_NEEDED,
                                         EW_NULL_DATA_TYPE, NULL);
        pEditor->sendEvent(pEvent);
        delete pEvent;
    }
}

// sbadalya 151384 01-10-2014
void PatListSheet::invokeNewPatternDlg()
{
    if (newPatternDlg == NULL)
    {
        newPatternDlg = new NewPatternDialog(main_window, this, newPatternDlgOkCallback);
    }

    PatListViewData *view = getPatListViewData();
    if (view)
    {
        newPatternDlg->Show(GetPSetupObject(view->GetRootContext()));
    }
}

void PatListSheet::invokeAddPatternDlg()
{
    if ( m_addPatternDlg == NULL )
    {
        m_addPatternDlg = XmCreateFileSelectionDialog ( main_window,
                                                        (char*)"addPatternDlg",
                                                        NULL, 0 );

        XmString xmsFilter = XmStringCreateLocalized((char *) "*.uno");
        XtVaSetValues( m_addPatternDlg, XmNdirMask, xmsFilter, NULL );
        XmStringFree(xmsFilter);

        XtAddCallback ( m_addPatternDlg, XmNokCallback,
                        (XtCallbackProc)add_pattern_ok_cb, (XtPointer)this );

        XtAddCallback(m_addPatternDlg, XmNcancelCallback, dlg_hide_cb,
                      (XtPointer)m_addPatternDlg);

        XtUnmanageChild ( XmFileSelectionBoxGetChild (  m_addPatternDlg, XmDIALOG_HELP_BUTTON ));
        XmFileSelectionDoSearch( m_addPatternDlg, NULL );  /* force a rescan of the directory */

        Widget _list = XtNameToWidget( m_addPatternDlg, "*ItemsList");
        XtVaSetValues( _list, XmNselectionPolicy, XmMULTIPLE_SELECT, NULL );

        // remove double click callback
        XtRemoveAllCallbacks( _list, XmNdefaultActionCallback);

        XmString title = XmStringCreateLocalized((char*)"Add Pattern...");
        XtVaSetValues(m_addPatternDlg, XmNdialogTitle, title, NULL );
        XmStringFree(title);

        XtUnmanageChild(XmSelectionBoxGetChild(m_addPatternDlg, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(m_addPatternDlg, XmDIALOG_SELECTION_LABEL));
    }

    XtVaSetValues(m_addPatternDlg, XmNinitialFocus, XmSelectionBoxGetChild(m_addPatternDlg, XmDIALOG_CANCEL_BUTTON), (Widget)0); 
    XmListDeselectAllItems(XtNameToWidget( m_addPatternDlg, "*ItemsList"));

    XtManageChild(m_addPatternDlg);
}

void PatListSheet::invokeInheritPatternFinder()
{
    if(m_inherit_pattern_finder == NULL)
    {
        m_inherit_pattern_finder = new ev_object_finder(GetWidget());
        m_inherit_pattern_finder->SetCallback(XmNmapCallback, patternFinder_mapCB);
        m_inherit_pattern_finder->SetApplicationData(this);
        m_inherit_pattern_finder->SetSelectionPolicy(XmMULTIPLE_SELECT);

        SetPatternFinderBehavior(PLIST_INSERT_BEHAVIOR);
        m_inherit_pattern_finder->ViewChild( XmDIALOG_APPLY_BUTTON, True );
        m_inherit_pattern_finder->SetCallback(XmNapplyCallback, patternFinder_changeCB);

        m_inherit_pattern_finder->ViewChild(XmDIALOG_TEXT, False);
        m_inherit_pattern_finder->ViewChild(XmDIALOG_SELECTION_LABEL, False);
    }

    XtVaSetValues(m_inherit_pattern_finder->GetDialog(), XmNinitialFocus, m_inherit_pattern_finder->GetSelectionBoxChild(XmDIALOG_CANCEL_BUTTON), (Widget)0); // 32_to_64_porting
    m_inherit_pattern_finder->Show(EV_TI_PATTERN, patternFinder_changeCB, "Patterns", "" );
}

void PatListSheet::patternFinder_changeCB(Widget w, XtPointer client, XtPointer call )
{
    ev_object_finder *finder = (ev_object_finder*)client;
    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct*)call;
    if( finder == NULL || scb == NULL) { return; }

    if(scb->reason != XmCR_APPLY && scb->reason != XmCR_OK) { return; }

    int ss_row = 0, ss_col;
    PatListSheet * sheet = (PatListSheet*)finder->GetApplicationData();
    if(sheet == NULL) { return; }

    PatListViewData * view = sheet->getPatListViewData();
    if(view == NULL) { return; }

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    if (!sheet->EntryCell(ss_row, ss_col))
    {
        psetToolApp->AlertStatus("No cell is selected.");
        return;
    }

    ss_row = (ss_row == 0)?1:ss_row; // don't let it be the heading row.

    int /*main_row,*/ sub_row = -1;

    PatListRowContext *plistRowCxt = (PatListRowContext*)sheet->getRowContext(ss_row);
    if(plistRowCxt == NULL && ss_row != sheet->NRows() - 1) { return; }
    SharedMemory::lock shmLock;

    if(plistRowCxt)
    {
        //main_row = plistRowCxt->GetMainRow();
        sub_row = plistRowCxt->GetSubRow();
    }
    else
    {
        //main_row = psetup->GetNumPatternListRows();
    }

    if(sub_row != -1)
    {
        psetToolApp->AlertStatus("Use the Expression Based menu to add sub-row.");
        return;
    }

    psetToolApp->SetWatchCursor(True);

    // what object was selected?
    Widget selectionList = finder->GetSelectionBoxChild( XmDIALOG_LIST );
    if(selectionList && psetup)
    {
        bool bSuccess = true;
        bool bClearUndo = false;

        int groupId = -1;
        if (sheet->undoList)
        {
            groupId = sheet->undoList->GetUndoGroupID();
        }

        // get the list of selected items. Then for each item, open it....
        XmStringTable items = NULL;
        int itemCount = 0;
        XtVaGetValues(selectionList, XmNselectedItemCount, &itemCount, XmNselectedItems, &items,NULL);

        if(itemCount && items)
        {
            for(int ii = 0; ii < itemCount && bSuccess != false; ii++)
            {
                char * selectedText = NULL;
                if (XmStringGetLtoR ( items[ii], XmSTRING_DEFAULT_CHARSET, &selectedText ))
                {
                    if (!sheet->isBlankAndEditableCell(ss_row, PLIST_NAME_COL))
                    {
                        ss_row++;
                    }

                    int objRow = sheet->getMainRow(ss_row);
                    if (objRow < 0)
                    {
                        objRow = psetup->GetNumPatternListRows();
                    }

                    bool bNewRow = false;

                    if (!sheet->isBlankAndEditableCell(ss_row, PLIST_NAME_COL))
                    {
                        if(psetup->InsertPatternListRow(objRow))
                        {
                            bNewRow = true;
                        }
                        else
                        {
                            psetToolApp->AlertStatus("Can not add new row to PatternList.");
                            bSuccess = false;
                        }
                    }

                    sheet->AddAsInherited(true);
                    sheet->SetCellText(ss_row, PLIST_NAME_COL, selectedText, groupId);
                    sheet->AddAsInherited(false);

                    // we have to do our own failure checking. don't report this b/c the error tool has already done so
                    char * added_row_str = sheet->FetchCellText(ss_row, PLIST_NAME_COL, True, False);
                    if(added_row_str == NULL || *added_row_str == '\0' || strcmp(added_row_str, selectedText) != 0 )
                    {
                        // we failed to change... undo any row insertion
                        if(bNewRow && objRow >=0)
                        {
                            psetup->DeletePatternListRow(objRow);
                        }

                        EV_String msg;
                        msg.sprintf("Failed to add \"%s\" to PatternList", selectedText);
                        psetToolApp->AlertStatus(msg.getSafeString());

                        bSuccess = false;
                    }
                    else
                    {
                        sheet->ChangeEntryCell(ss_row + 1 < sheet->NRows() ? (ss_row + 1) : (sheet->NRows() - 1), PLIST_NAME_COL);
                    }

                    XtFree(selectedText);
                    selectedText = NULL;

                    if(added_row_str)
                    {
                        delete [] added_row_str;
                    }
                }
            } // for itemCount
        } // if itemCount && items

        // clear selection
        XmListDeselectAllItems( selectionList );
        Widget text = finder->GetSelectionBoxChild(XmDIALOG_TEXT);
        if (text)
        {
            XmTextSetString(text, (char *) "");
        }

        if(bClearUndo)
        {
            UndoList * ulist = sheet->getUndoList();
            if (ulist) ulist->Clear();
        }

        sheet->UpdateBrowser();
        sheet->Unselect();
        view->ReBuildViewData(psetup);
        sheet->UpdateDisplay();
        sheet->FlushContents();

        // update list
        if(scb->reason == XmCR_APPLY)
        {
            patternFinder_mapCB( w, client, call);
        }

    } // if selectionList

    psetToolApp->SetWatchCursor(False);
}

void PatListSheet::InsertPatternRows(bool bEnd)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        insertRows(fromRow, toRow, bEnd);

        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();

        Unselect();
        UpdateDisplay();
        FlushContents();
    }
}

void PatListSheet::DeletePatternRows()
{
    UpdateStatus("");

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        deleteRows(fromRow, toRow);

        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();

        UpdateBrowser();
        Unselect();
        UpdateDisplay();
        FlushContents();

        int entryRow = fromRow < NRows() ? fromRow : (NRows() - 1);
        ChangeEntryCell(entryRow, fromCol);
    }
}

void PatListSheet::patternFinder_mapCB( Widget, XtPointer client_data, XtPointer )
{
    ev_object_finder * objFinder = (ev_object_finder*)client_data;
    if(objFinder == NULL) { return; }

    PatListSheet *pSheet = (PatListSheet *) objFinder->GetApplicationData();
    if(pSheet == NULL) { return; }

    PatListViewData *pView = pSheet->getPatListViewData();
    if(pView == NULL) { return; }

    EVO_PatSetup *psetup = GetPSetupObject(pView->GetRootContext());
    if(psetup == NULL) { return; }

    Widget object_names = objFinder->GetSelectionBoxChild ( XmDIALOG_LIST );
    XmListDeleteAllItems ( object_names );

    bool b_exclude = (objFinder == pSheet->m_inherit_pattern_finder);

    SharedMemory::lock shmLock;
    std::vector<std::string> pats_array = psetup->GetNamespacePatternList(b_exclude);

    for (std::vector<std::string>::iterator it = pats_array.begin(); it != pats_array.end(); ++it)
    {
        XmListAddItem(object_names, XmStringCreateLocalized((char*)(*it).c_str()), 0);
    }

    // initialize text field widget
    Widget text = objFinder->GetSelectionBoxChild( XmDIALOG_TEXT );
    XmTextSetString( text, (char *)"" );
}

void PatListSheet::add_pattern_ok_cb( Widget w, XtPointer client_data, XtPointer)
{
    PatListSheet * sheet = (PatListSheet*)client_data;
    if ( sheet == NULL ) return;

    //if(sheet->addPattern())
    //{
    //    XtUnmanageChild(w);
    //}
    sheet->addPattern();
    XtUnmanageChild(w);
}

bool PatListSheet::addPattern()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            UpdateStatus("No cell is selected.");
            return false;
        }
        toRow = fromRow;
        toCol = fromCol;
    }

    Widget mlist = XmSelectionBoxGetChild ( m_addPatternDlg, XmDIALOG_LIST );
    XmString *str_list = NULL;
    int nsi = 0;
    XtVaGetValues( mlist, XmNselectedItems, &str_list, XmNselectedItemCount, &nsi, NULL );

    if ( nsi <= 0 ) { return false; } // no selections

    PatListViewData *pView = getPatListViewData();
    if(pView == NULL) { return false; }

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *pRootCxt = (PatListRowContext*)pView->GetRootContext();
    EVO_PatSetup *psetup = GetPSetupObject(pRootCxt);
    if(psetup == NULL) { return false; }

    psetToolApp->SetWatchCursor(True);

    char * path = (char*) XmTextGetString( XtNameToWidget( m_addPatternDlg, "*DirText" ) );

    /*int groupId = -1;
    if (undoList)
    {
        groupId = undoList->GetUndoGroupID();
    }*/

    SharedMemory::lock shmLock;

    bool bSuccess = true;
    char* text = NULL;

    int objRow = getMainRow(fromRow);
    if (objRow < 0)
    {
        objRow = psetup->GetNumPatternListRows();
        fromRow = NRows() - 1;
    }

    for ( int index = 0; index < nsi && bSuccess != false; index++)
    {
            if ( XmStringGetLtoR (str_list[index], XmSTRING_DEFAULT_CHARSET, &text) )
            {
                if(!psetup->AddPattern(objRow, path ? path : "", text))
                {
                    EV_String msg;
                    msg.sprintf("Failed to add \"%s\" to the Pattern list.", text);
                    UpdateStatus(msg.getSafeString());

                    bSuccess = false;
                    break;
                }
                else
                {
                    objRow++; fromRow++;
                    if (objRow < psetup->GetNumPatternListRows() && psetup->GetPatternListRowObjectName(objRow) == NULL)
                    {
                        // remove next row if it is blank row
                        psetup->DeletePatternListRow(objRow);
                    }
                }

                XtFree (text);
            }
    }

    if(path)
    {
        XtFree(path);
    }

    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();

    UpdateBrowser();
    Unselect();
    pView->ReBuildViewData(psetup);
    UpdateDisplay();
    FlushContents();

    ChangeEntryCell(fromRow, PLIST_NAME_COL);

    psetToolApp->SetWatchCursor(False);

    return bSuccess;
}

void PatListSheet::newPatternDlgOkCallback( Widget w, XtPointer client_data, XtPointer)
{
    PatListSheet *pSheet = (PatListSheet *) client_data;
    if(pSheet)
    {
        pSheet->createNewPattern();
    }
}

void PatListSheet::pathSelection_ok_cb(Widget widget, XtPointer client_data, XmFileSelectionBoxCallbackStruct *selection)
{
    PatListSheet *pSheet = (PatListSheet *) client_data;
    if ( pSheet == NULL ) return;

    if ( pSheet->m_pathSelectionDlg )
    {
        XtUnmanageChild ( pSheet->m_pathSelectionDlg );

        char *path = XmTextGetString(XtNameToWidget(pSheet->m_pathSelectionDlg, "*DirText"));

        if(path)
        {
            pSheet->setPatternListRowPath(path);
            XtFree(path);
        }
    }
}

void PatListSheet::setPatternListRowPath(const char *path)
{
    int row = 0, col = 0, tr=0, tc=0;
    if(!SelectedCells(row, col, tr, tc))
    {
        if(!EntryCell(row, col))
        {
            UpdateStatus("No cell is selected.");
            return;
        }
        tr = row;
        tc = col;
    }
    tr++;

    int groupId = undoList->GetUndoGroupID();
    for (int rr = row; rr < tr; rr++)
    {
        SetCellText(rr, col, path, groupId, LABEL_WITH_CONTENT ,True);
    }

    RedrawAll();
}

void PatListSheet::createNewPattern()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            UpdateStatus("No cell is selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }

    UpdateStatus("");
    // sbadalya 151384 01-10-2014
    if(newPatternDlg == NULL) { return; }

    PatListViewData *pView = getPatListViewData();
    if(pView)
    {
        EVO_PatSetup *psetup = GetPSetupObject(pView->GetRootContext());
        if(psetup)
        {
            psetToolApp->SetWatchCursor(True);

            SharedMemory::lock shmLock;

            int objRow = getMainRow(fromRow);
            if (objRow < 0)
            {
                objRow = psetup->GetNumPatternListRows();
                fromRow = NRows() - 1;
            }

            // sbadalya 151384 01-10-2014
            std::string name = newPatternDlg->GetNewPatternName().c_str(),
                patType = newPatternDlg->GetPatternType().c_str(),
                pins = newPatternDlg->GetPinList().c_str(),
                aliasMap = newPatternDlg->GetDefAliasMap().c_str(),
                digitalType = newPatternDlg->GetDigitalType().c_str(),
                templatePat = newPatternDlg->GetTemplatePatternName().c_str();

            // null AliasMap is a signal to populate it from the namespace
            const char *aliasMapPtr =  (aliasMap.empty() ? NULL : aliasMap.c_str());
            bool result = templatePat.empty() ?
                psetup->CreatePattern(objRow, name.c_str(), patType.c_str(), pins.c_str(), aliasMapPtr, digitalType.c_str()) :
                psetup->CreatePattern(objRow, name.c_str(), patType.c_str(), templatePat.c_str());

            if(!result)
            {
                EV_String msg;
                msg.sprintf("Failed to create \"%s\" Pattern", name.c_str());
                UpdateStatus(msg.getSafeString());
            }
            else
            {
                objRow++;fromRow++;
                if (objRow < psetup->GetNumPatternListRows() && psetup->GetPatternListRowObjectName(objRow) == NULL)
                {
                    // remove next row if it is blank row
                    psetup->DeletePatternListRow(objRow);
                }

                UndoList * ulist = getUndoList();
                if (ulist) ulist->Clear();

                UpdateBrowser();
                Unselect();
                pView->ReBuildViewData(psetup);
                UpdateDisplay();
                FlushContents();

                ChangeEntryCell(fromRow, PLIST_NAME_COL);
            }
        } // if(psetup)
    } // if(pView)

    psetToolApp->SetWatchCursor(False);
}


Boolean PatListSheet::isBlankAndEditableCell(int ss_row, int ss_col)
{
    if (m_adapter)
    {
        CacheCell *pCell = m_adapter->GetCell(ss_row, ss_col);
        if(pCell)
        {
            int spare1 = pCell->GetSpare1();
            return ( spare1 & PS_IS_EMPTY && !(spare1 & PS_IS_READ_ONLY) );
        }
    }

    return False;
}

void PatListSheet::MarkForReloadPattern(bool bAllPatterns, bool bForce)
{
    PatListViewData *pView = getPatListViewData();
    if(pView == NULL) { return; }

    int from_row = 0, from_col = 0, to_row = 0, to_col = 0;
    if(!bAllPatterns)
    {
        if(!SelectedCells(from_row, from_col, to_row, to_col))
        {
            if(!EntryCell(from_row, from_col))
            {
                AlertStatus("No rows are selected.");
                return; // we'll not do anything w/ this
            }
            to_row = from_row;
            to_col = from_col;
        }
        to_row++;
    }

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *pRootCxt = (PatListRowContext*)pView->GetRootContext();
    EVO_PatSetup *psetup = GetPSetupObject(pRootCxt);
    if(psetup == NULL) { return; }

    PatListEditor *pEditor = (PatListEditor *) GetEditor();

    SharedMemory::lock shmLock;

    //bool bSuccess = false;
    EV_String msg;

    if(bAllPatterns)
    {
        std::string outMsg;
        /*bSuccess =*/ psetup->ResyncAllPatterns(bForce, outMsg);

        if(pEditor)
        {
            pEditor->AddMsgToOutputWindow(outMsg);
        }

        //msg.sprintf( "%s for all patterns.",
        //             bSuccess ? "Marked for reload successfully" : "Failed to mark" );
        //UpdateStatus(msg.getSafeString());
    }
    else
    {
        const char *pPatternName = NULL;
        for(int ss_row = from_row; ss_row < to_row; ss_row++)
        {
            pPatternName = getCellObjectText(ss_row, PLIST_NAME_COL, ev_ShowValue, False);
            if(pPatternName == NULL || *pPatternName == '\0') // skip blank
            {
                continue;
            }

            std::string outMsg;
            int objRow = getMainRow(ss_row);
            /*bSuccess =*/ psetup->ResyncPattern(objRow, outMsg);

            if(pEditor)
            {
                pEditor->AddMsgToOutputWindow(outMsg);
            }

            //msg.sprintf( "%s for %s pattern.", bSuccess ? "Marked for reload successfully" : "Failed to mark",
            //             pPatternName ? pPatternName : "" );
            //UpdateStatus(msg.getSafeString());
        }
    }
}

void PatListSheet::RecompilePattern(bool bAllPatterns, bool bForce)
{
    PatListViewData *pView = getPatListViewData();
    if(pView == NULL) { return; }

    PatListEditor *pEditor = (PatListEditor *) GetEditor();
    if(pEditor == NULL) { return; }

    std::ostringstream extention;

    int from_row = 0, from_col = 0, to_row = 0, to_col = 0;
    if(!bAllPatterns)
    {
        if(!SelectedCells(from_row, from_col, to_row, to_col))
        {
            if(!EntryCell(from_row, from_col))
            {
                AlertStatus("No rows are selected.");
                return; // we'll not do anything w/ this
            }
            to_row = from_row;
            to_col = from_col;
        }
        to_row++;

        const char *pPatternName = NULL;
        for(int ss_row = from_row; ss_row < to_row; ss_row++)
        {
            pPatternName = getCellObjectText(ss_row, PLIST_NAME_COL, ev_ShowValue, False);
            if(pPatternName == NULL || *pPatternName == '\0') // skip blank
            {
                continue;
            }

            extention << ' ' << getMainRow(ss_row);
        }
    }

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *pRootCxt = (PatListRowContext*)pView->GetRootContext();
    EVO_PatSetup *psetup = GetPSetupObject(pRootCxt);
    if(psetup == NULL) { return; }

    SharedMemory::lock shmLock;

    static std::string str_cmd;
    str_cmd = psetup->GetPatBuilder(bForce);

    if(!bAllPatterns)
    {
        str_cmd += extention.str();
    }

    static const std::string strName = "RecompilePatternThread";

    if(m_pRecompileThread)
    {
        if(m_pRecompileThread->isRunning())
        {
            AlertStatus("Recompile is already running...");
            return;
        }

        delete m_pRecompileThread;
    }

    m_pRecompileThread = new PSThread(&start_recompile, str_cmd, strName);
    m_pRecompileThread->createThread();

    // update output text widget (XtAppLock and XtAppUnlock doesn't work)
    XtAppAddTimeOut(XtWidgetToApplicationContext(main_window), update_interval,
                    update_output_txt_cb, (XtPointer) this);
}

int PatListSheet::getMainRow(int ss_row)
{
    PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(ss_row);
    if(plRowCxt)
    {
        return plRowCxt->GetMainRow();
    }

    return -1;
}

void PatListSheet::setMainRow(int main_row)
{
    for(int ss_row = 0; ss_row < NRows()-1; ss_row++)
    {
        PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(ss_row);
        if(plRowCxt && plRowCxt->GetMainRow() == main_row)
        {
            ChangeEntryCell(ss_row, PLIST_NAME_COL);
            break;
        }
    }
}

int PatListSheet::getMaxMainRows()
{
    PatListViewData * view = getPatListViewData();
    if(view == NULL) { return 0; }

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL) { return -1; }

    SharedMemory::lock shmLock;

    // What are we operating on?
    return psetup->GetNumPatternListRows();
}

Boolean PatListSheet::getSelectRegion(int fromRow, int toRow, int &fromMainRow, int&toMainRow)
{
    // this is going to need some object info as the sub rows may not be visible
    PatListRowContext *fromRowContext = (PatListRowContext*)getRowContext(fromRow);
    if(fromRowContext == NULL) { return False; }

    PatListRowContext *toRowContext = (PatListRowContext*)getRowContext(toRow);

    fromMainRow = fromRowContext->GetMainRow();
    toMainRow = (toRowContext != NULL) ? toRowContext->GetMainRow() : GetNumMainRows()-1;

    return fromMainRow <= toMainRow;
}

void PatListSheet::DeepClear(int main_row, int groupId, const char * label)
{
    SetCellText(main_row, PLIST_NAME_COL, "", groupId, label);
}

void PatListSheet::InsertMainRow(int main_row)
{
    PatListViewData * view = getPatListViewData();
    if(view == NULL){return ;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return ;}

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "PatListSheet::InsertMainRow(%d)", main_row);

    psetup->InsertPatternListRow(main_row);

    view->ReBuildViewData(psetup);
}

PSetXMLEvtHandler * PatListSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new PatListXmlParser(this);
}

EV_String * PatListSheet::serialize(int ss_row, int main_row,int mode )
{
    EV_String *rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0){ return rtval;}

    PatListViewData * view = getPatListViewData();
    if(view == NULL){return rtval;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return rtval;}

    const char * patternString = NULL;
    const char * isa = "no";
    if (psetup->PatternListRowHasExpressions(main_row)) { isa = "yes"; }

    patternString = psetup->GetPatternListRowObjectName(main_row);

    const char *pIsInherited = "no";
    if(psetup->PatternListRowIsInherited(main_row))  { pIsInherited = "yes"; }

    output = "<MainRow>\n";
    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row);
    output += buff;
    output += "</SheetRow>\n";
    // ISA has to be first so we do the right thing when we add the pattern
    output += "<ISA>";
    output += isa;
    output += "</ISA>\n<IsInherited>";
    output += pIsInherited;
    output += "</IsInherited>\n";
    output += "<Pattern>";
    output += patternString;
    output += "</Pattern>\n";

    output += "<Toggle>";
    output += psetup->GetHardwareMultisiteFlag (main_row) ? "on" : "off";
    output += "</Toggle>\n";

    const char * fileName = psetup->GetPatternListRowSourceFile(main_row);
    if(fileName)
    {
        output += "<FileName>";
        output += fileName;
        output += "</FileName>\n";
    }

    const char * srcPath = psetup->GetPatternListRowSourcePath(main_row);
    if(srcPath)
    {
        output += "<SourcePath>";
        output += srcPath;
        output += "</SourcePath>\n";
    }

    const char * binPath = psetup->GetPatternListRowBinaryPath(main_row);
    if(binPath)
    {
        output += "<BinaryPath>";
        output += binPath;
        output += "</BinaryPath>\n";
    }

    if(psetup->PatternListRowHasExpressions(main_row))
    {
        int num_sub_rows = psetup->GetNumPatternListSubRows(main_row);

        // first sub_row should start out as -1 to catch the main row's data
        for(int sr = 0; sr < num_sub_rows; sr++)
        {
            char sub_row_string[32];
            sprintf(sub_row_string, "%d", sr);

            output += "<SubRow>\n<Index>";
            output += sub_row_string;
            output += "</Index>\n";

            const char * sub_fileName = psetup->GetPatternListRowSourceFile(main_row, sr);
            if(sub_fileName)
            {
                output += "<Sub_FileName>";
                output += sub_fileName;
                output += "</Sub_FileName>\n";
            }

            const char * sub_srcPath = psetup->GetPatternListRowSourcePath(main_row, sr);
            if(sub_srcPath)
            {
                output += "<Sub_SourcePath>";
                output += sub_srcPath;
                output += "</Sub_SourcePath>\n";
            }

            const char * sub_binPath = psetup->GetPatternListRowBinaryPath(main_row, sr);
            if(sub_binPath)
            {
                output += "<Sub_BinaryPath>";
                output += sub_binPath;
                output += "</Sub_BinaryPath>\n";
            }

            output += "</SubRow>\n";
        }
    }
    output += "</MainRow>";
    return(rtval);
}

/// this sets the main row's pins -- "" clears it. It is assumed that the undo/redo strings are
/// handled outside of the this routine.
Boolean PatListSheet::SetPattern(int ss_row, int main_row, int sub_row, const char * patternName, int groupId, const char * label)
{
    Boolean success = False;
    UpdateStatus("");
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0, "PatListSheet::SetPattern(%d, %d, %s)", main_row, sub_row, EV_NS(patternName));

    PatListViewData * view = getPatListViewData();
    if(view == NULL){return success;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return success;}

    // create our undo data
    EV_String * undoData = serialize(ss_row, main_row);
    int command = DEEP_REPLACE_COMMAND;

    SharedMemory::lock shmLock;
    if(patternName == NULL || *patternName == '\0')
    {
        success = psetup->DeletePatternListRow(main_row);
        command = DEEP_CLEAR_COMMAND;
        if (success) undoList->AddOp( new deepCommandOp(command, this, main_row, -1,
                                                        undoData, groupId, label));
    }
    else if(sub_row == -1)
    {
        //EVO_TIPattern* *ppattern = (EVO_PatSetup*)TR_FindSymbol(patternName, EV_TI_PATTERN);
        if(m_bAddAsInherited)
        {
            success = psetup->SetPatternListRow (main_row, patternName);
        }
        else
        {
            // PAR - function is invalid
//            success = psetup->SetPatternListRowObjectName (main_row, patternName);
        }

        command = DEEP_REPLACE_COMMAND;
        if (success) undoList->AddOp( new deepCommandOp(command, this, main_row, -1,
                                                        undoData, groupId, label));
    }

    if(success)
    {
        UpdateBrowser();
    }

    view->ReBuildViewData(psetup);
    zapCache();
    UpdateDisplay();

    if(!success && undoData != NULL)
    {
        delete undoData;
        undoData = NULL;
    }
    return success;
}

void PatListSheet::SetPerSite(int main_row, int sub_row, char * persite_string)
{
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0,  "PatListSheet::SetPerSite(%d, %d, %s)",
                main_row, sub_row, EV_NS(persite_string));

    PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return;}

    SharedMemory::lock shmLock;
    if(persite_string && !psetup->PatternListRowIsInherited(main_row))
    {
        psetup->SetHardwareMultisiteFlag(main_row, strcmp(persite_string, "on") == 0 );
    }
    zapCache();
}

void PatListSheet::SetFileName(int main_row, int sub_row, char * file_name)
{
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0,  "PatListSheet::SetFileName(%d, %d, %s)",
                main_row, sub_row, EV_NS(file_name));

    PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return;}

    SharedMemory::lock shmLock;
    if(file_name && !psetup->PatternListRowIsInherited(main_row))
    {
        psetup->SetPatternListRowSourceFile(main_row, sub_row, file_name );
    }
    zapCache();
}

void PatListSheet::SetSrcFilePath(int main_row, int sub_row, char * src_path)
{
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0,  "PatListSheet::SetSrcFilePath(%d, %d, %s)",
                main_row, sub_row, EV_NS(src_path));

    PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return;}

    SharedMemory::lock shmLock;
    if(src_path && !psetup->PatternListRowIsInherited(main_row))
    {
        psetup->SetPatternListRowSourcePath(main_row, sub_row, src_path );
    }
    zapCache();
}

void PatListSheet::SetBinFilePath(int main_row, int sub_row, char * bin_path)
{
    TR_DEBUG3 ( PSET_TOOL, BIT_9, 0,  "PatListSheet::SetBinFilePath(%d, %d, %s)",
                main_row, sub_row, EV_NS(bin_path));

    PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return;}

    SharedMemory::lock shmLock;
    if(bin_path && !psetup->PatternListRowIsInherited(main_row))
    {
        psetup->SetPatternListRowBinaryPath(main_row, sub_row, bin_path );
    }
    zapCache();
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so
 *              that we can do the appropriate thing for a Browser MouseEvent.
 *              That is, do we need to simply expand the tree or do we need to
 *              change editors?
 */
Boolean PatListSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) {

                    int main_row = getMainRow(ss_row);

                    int didit = toggle_folder_state ( ss_row, ss_col, event );
                    switch(didit)
                    {
                        case WAS_TOGGLED:
                            Unselect(); // clear any selection
                            // we have to dump the cache and redraw
                            UpdateDisplay(); // we want to see the new structure
                            FlushContents(); // we need new data in the cache
                            setMainRow(main_row);
                            break;
                        case WAS_DOUBLE_CLICKED:
                            // find out which pattern is listed and go to it...
                            spawnPatternTool(ss_row, ss_col);

                            break;
                        case WAS_SELECTED:
                         break;
                        default:
                            break;
                    }
                }
            }
            break;
    }
    return TRUE;
}

/// Get the applications pattern list view data
PatListViewData * PatListSheet::getPatListViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app) { return (PatListViewData * )app->GetViewData(EW_PATTERN_LIST_EDITOR, NULL); }
    return NULL;
}

/** CanAutoAddRow: virtual function that allows the concrete spreadsheet to
 * say whether or not it can automatically add a row.
 */
Boolean PatListSheet::CanAutoAddRow(int row, int )
{
    return (row == NRows()-1);
}

void PatListSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

// returns the number of rows in the object. returns 0 if no
// object found.
int PatListSheet::GetNumOfObjectRows()
{
    PatListViewData * viewData = getPatListViewData();
    if(viewData){ return viewData->GetNumVisible() - 1;}
    return(0);
}

// returns the number of main rows in the object. returns 0 if no
// object found.
int PatListSheet::GetNumMainRows()
{
    PatListViewData * viewData = getPatListViewData();
    if(viewData){ return viewData->GetNumRootRows();}
    return(0);
}

/// Adds 2 to the number of visible rows in the sheet
/// these additional rows are for the heading and for the extra/auto add row
int PatListSheet::GetNumOfDisplayRows()
{
    return(GetNumOfObjectRows()+2);
}

/// the pattern list doesn't really have columns
int PatListSheet::GetNumOfObjectCols()
{
    return(0);
}

/// we display 6 columns for each row:
/// #, Pattern Object, Reload Multisite, File Name, Src File Path, Bin File Path
int PatListSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols() + 6);
}

// how many categories do we have?
Boolean PatListSheet::calculate_internals()
{
    return True;
}

/**
*     menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmTITLE  ); // 0 Row Operations
*     menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 2 Insert
*     menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 3 Append
*     menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 4 Delete
*/
void PatListSheet::do_number_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PatListSheet *page = ( PatListSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         // sbadalya 151584 02-03-2014
         case 2: // Insert a row
             page->InsertPatternRows();
             break;
         case 3: // Append a row
             page->InsertPatternRows(true);
             break;
         case 4: // Delete a row
             if(AskQuestion(page->GetWidget(), PAT_DEL_WARNING_STR) == 1)
             {
                 page->DeletePatternRows();
             }
             break;
    }
}

/**
*
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 2 New Pattern...
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 3 Add Pattern...
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 4 Inherit Pattern...
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 5 Recompile Pattern
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 6 Mark for reload
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 7 Examine...
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 9 Insert
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 10 Append
*     menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 11 Delete
*/
void PatListSheet::do_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PatListSheet *page = ( PatListSheet *)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }

    PatListEditor *pEditor = (PatListEditor *) page->GetEditor();

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // New...
             page->invokeNewPatternDlg();
             break;
        case 3: // Add...
             page->invokeAddPatternDlg();
             break;
        case 4: // Inherit...
             page->invokeInheritPatternFinder();
             break;
        case 5: // Recompile...
             if(pEditor)
             {
                 pEditor->ShowOutputWindow();
             }
             page->RecompilePattern(false, true);
             break;
        case 6: // mark...
             if(pEditor)
             {
                 pEditor->ShowOutputWindow();
             }
             page->MarkForReloadPattern(false, true);
             break;
        case 7: // Examine...
             page->spawnPatternTool(ss_row, ss_col);
             break;

        // sbadalya 151584 02-03-2014
        case 9: // Insert a row
           page->InsertPatternRows();
           break;
       case 10: // Append a row
           page->InsertPatternRows(true);
           break;
       case 11: // Delete a row
           if(AskQuestion(page->GetWidget(), PAT_DEL_WARNING_STR) == 1)
           {
               page->DeletePatternRows();
           }
           break;
    }
}

void PatListSheet::SetSelectedReload(Boolean enable)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }

    for(int rr = fromRow; rr <= toRow; rr++)
    {
        SharedMemory::lock shmLock;
        SetCellText(rr, PLIST_MULTI_COL, enable ? "on" : "off",
                    0, enable ? "Set" : "Clear");
    }

    Unselect();
    FlushContents();//zapcache and by default, will redraw all
}

/**
*     menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // 2 Set
*     menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // 3 Clear
*/
void PatListSheet::do_multi_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PatListSheet *page = ( PatListSheet *)evm_get_info_pointer ( w );
    if (page) page->SetSelectedReload(item_no == 2);
}

/**
*
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmTITLE  ); // 0 File Name Operations
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 2 Expr..
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 6 Paste
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 8 Insert sub-row
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 9 Append sub-row
*     menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 10 Delete sub-row
*/
void PatListSheet::do_file_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PatListSheet *page = ( PatListSheet *)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Expr..
            page->spawnExprTool(ss_row, ss_col);
            break;

        case 4: // cut Entry Cell
           XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
           edit_cut_cb(NULL, NULL, NULL);
           break;

       case 5: // copy Entry Cell
           XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
           edit_copy_cb(NULL, NULL, NULL);
           break;

       case 6: // Paste into Entry Cell
           XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
           edit_paste_cb(NULL, NULL, NULL);
           break;

       case 8: // Insert sub-row
           page->InsertSubRow();
           break;

       case 9: // Append sub-row
           page->InsertSubRow(true);
           break;

       case 10: // Delete sub-row
           page->DeleteSubRows();
           break;
    }
}

/**
*
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmTITLE  ); // 0 Source File Path Operations
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 3 Expr..
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 7 Paste
*/
void PatListSheet::do_file_path_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PatListSheet *page = ( PatListSheet *)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Find (Open file selection dialog)
           page->invokeFileSelectionDialog(ss_col == PLIST_SRCPATH_COL, page->getCellObjectText(ss_row, ss_col, ev_ShowValue, False));
           break;

        case 3: // Expr...
           page->spawnExprTool(ss_row, ss_col);
           break;

        case 5: // cut Entry Cell
           XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
           edit_cut_cb(NULL, NULL, NULL);
           break;

        case 6: // copy Entry Cell
           XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
           edit_copy_cb(NULL, NULL, NULL);
           break;

        case 7: // Paste into Entry Cell
           XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
           edit_paste_cb(NULL, NULL, NULL);
           break;
    }
}

void PatListSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
        {
            *style = *cell_style;
        }
    }
}

int PatListSheet::columnToPListMenu(int ss_col)
{
    if(HasSelection() == SH_ROW_SELECTION)
    {
        return PLIST_ROW_NUMBER_MENU;
    }

    if(ss_col == PLIST_ROW_NUMBER_COL)  { return PLIST_ROW_NUMBER_MENU; }
    if(ss_col == PLIST_NAME_COL)        { return PLIST_NAME_MENU; }
    if(ss_col == PLIST_MULTI_COL)       { return PLIST_MULTI_MENU; }
    if(ss_col == PLIST_FILENAME_COL)    { return PLIST_FILE_NAME_MENU; }
    if(ss_col == PLIST_SRCPATH_COL)     { return PLIST_SRC_PATH_MENU; }
    if(ss_col == PLIST_BINPATH_COL)     { return PLIST_BIN_PATH_MENU; }

    return MULTIMENU_DEFAULT;
}

void PatListSheet::setupNumMenu(int , int )
{
    int menu = PLIST_ROW_NUMBER_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
                                               //
    // sbadalya 151584 02-03-2014
    m_popup_menu->disable_menu_entry(menu,2); // Insert
    m_popup_menu->disable_menu_entry(menu,3); // Append
    m_popup_menu->disable_menu_entry(menu,4); // Delete

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    SelectedCells(fromRow, fromCol, toRow, toCol);

    int selection_type = HasSelection();
    if(selection_type != SH_ROW_SELECTION)
    {
        // leave everything disabled.
        return;
    }

    // this means that there is a row selction. continue to add services
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep

    CacheCell * cell = m_adapter->GetCell(fromRow, fromCol);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    //#define BOOL_TO_STR(b) (b ? "True" : "False")
    //fprintf(stderr, "fromRow: %d, fromCol: %d.\nEmpty: %s, ReadOnly: %s, Inherited: %s, MainRow: %s\n\n",
    //    fromRow, fromCol, BOOL_TO_STR(bEmpty), BOOL_TO_STR(bReadOnly), BOOL_TO_STR(bInherited), BOOL_TO_STR(bMainRow));

    if(bMainRow)
    {
        if(!bEmpty)
        {
            // sbadalya 151584 02-03-2014
            m_popup_menu->enable_menu_entry(menu,2); // Insert

            // 150074 10-11-2013 BSB
            PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(fromRow);
            if(plRowCxt && plRowCxt->GetSubRow() == -1)
            {
                int main_row = plRowCxt->GetMainRow();
                if(main_row < GetNumMainRows() - 1)
                {
                    m_popup_menu->enable_menu_entry(menu,3); // Append
                }
            }
        }

        m_popup_menu->enable_menu_entry(menu,4); // Delete
    }
}

void PatListSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = PLIST_NAME_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // New Pattern...
    m_popup_menu->disable_menu_entry(menu,3); // Add Pattern...
    m_popup_menu->disable_menu_entry(menu,4); // Inherit Pattern...
    m_popup_menu->disable_menu_entry(menu,5); // Recompile Pattern
    m_popup_menu->disable_menu_entry(menu,6); // Mark for reload
    m_popup_menu->disable_menu_entry(menu,7); // Examine...
    m_popup_menu->disable_menu_entry(menu,8); // sep
    // sbadalya 151584 02-03-2014
    m_popup_menu->disable_menu_entry(menu,9); // Insert
    m_popup_menu->disable_menu_entry(menu,10); // Append
    m_popup_menu->disable_menu_entry(menu,11); // Delete

    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,8); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow; // for Append
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY | PS_IS_INHERITED;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "PatListSheet::setupNameMenu got spare1 %0X", spare1);

    if(spare1 & PS_IS_HEADING) { return; }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = spare1 & PS_IS_READ_ONLY;
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    if(bMainRow && !bEmpty && !IsRecompilingNow())
    {
        m_popup_menu->enable_menu_entry(menu,5); // Recompile Pattern
        m_popup_menu->enable_menu_entry(menu,6); // Mark for reload
    }

    if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,7); // Examine...
        }

        if(!bReadOnly && bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,2); // New Pattern...
            m_popup_menu->enable_menu_entry(menu,3); // Add Pattern...
            m_popup_menu->enable_menu_entry(menu,4); // Inherit Pattern...
        }
    }

    if(bMainRow)
    {
        if(!bEmpty)
        {
            // sbadalya 151584 02-03-2014
            m_popup_menu->enable_menu_entry(menu,9); // Insert

            // 150074 10-11-2013 BSB
            PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(ss_row);
            if(plRowCxt && plRowCxt->GetSubRow() == -1)
            {
                int main_row = plRowCxt->GetMainRow();
                if(main_row < GetNumMainRows() - 1)
                {
                    m_popup_menu->enable_menu_entry(menu,10); // Append
                }
            }
        }

        m_popup_menu->enable_menu_entry(menu,11); // Delete
    }
}

void PatListSheet::setupMultiMenu(int ss_row, int ss_col)
{
    int menu =  PLIST_MULTI_MENU;

    //CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,2); // Set
    m_popup_menu->enable_menu_entry(menu,3); // Clear

    //int selection_type = HasSelection();
    if( (spare1 & PS_IS_READ_ONLY) ||
        (HasSelection() == SH_NO_SELECTION && ss_row == 0) )
    {
        m_popup_menu->disable_menu_entry(menu,2); // Set
        m_popup_menu->disable_menu_entry(menu,3); // Clear
    }
}

void PatListSheet::setupFileNameMenu(int ss_row, int ss_col)
{
    int menu = PLIST_FILE_NAME_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Expr..
    m_popup_menu->disable_menu_entry(menu,3); // sep
    m_popup_menu->disable_menu_entry(menu,4); // Cut
    m_popup_menu->disable_menu_entry(menu,5); // Copy
    m_popup_menu->disable_menu_entry(menu,6); // Paste
    m_popup_menu->disable_menu_entry(menu,7); // sep
    m_popup_menu->disable_menu_entry(menu,8); // Insert
    m_popup_menu->disable_menu_entry(menu,9); // Append
    m_popup_menu->disable_menu_entry(menu,10); // Delete

    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,3); // sep
    m_popup_menu->enable_menu_entry(menu,7); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "PatListSheet::setupFileNameMenu got spare1 %0X", spare1);

    if(spare1 & PS_IS_HEADING) { return; }

    bool bReadOnly = spare1 & PS_IS_READ_ONLY;
    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bExpressionBased = spare1 & PS_IS_LABEL_ROW;
    bool bIsInherited = spare1 & PS_IS_INHERITED;

    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,5); // Copy
    }

    if(!bReadOnly)
    {
        m_popup_menu->enable_menu_entry(menu,6); // Paste
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,4); // Cut
        }
    }

    if(bExpressionBased && !bIsInherited)
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,8); // Insert
            m_popup_menu->enable_menu_entry(menu,9); // Append
        }

        PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(ss_row);

        if(plRowCxt)
        {
            if(plRowCxt->GetSubRow() != -1)
            {
                m_popup_menu->enable_menu_entry(menu,10); // Delete
            }
        }
    }

    if (spare1 & PS_IS_EXPRESSION &&
        (HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol)))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Expr..
    }
}

void PatListSheet::setupFilePathMenu(int ss_row, int ss_col)
{
    int menu =  ( ss_col == PLIST_SRCPATH_COL ) ?
        PLIST_SRC_PATH_MENU : PLIST_BIN_PATH_MENU;

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // Expr...
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    bool bReadOnly = spare1 & PS_IS_READ_ONLY || spare1 & PS_IS_INHERITED;
    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bExpression = spare1 & PS_IS_EXPRESSION;

    if (!bReadOnly)
    {
        if (!bEmpty)
        {
            // you can copy a read only cell, but you can't cut or Paste
            m_popup_menu->enable_menu_entry(menu,5); // Cut
        }

        if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find...
        }
        m_popup_menu->enable_menu_entry(menu,7); // Paste
    }

    if (!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,6); // Copy
    }

    if (bExpression &&
        (HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol)) )
    {
        m_popup_menu->enable_menu_entry(menu,3); // Expr...
    }
}

/// \todo PatListSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo PatListSheet::PostBGMenu for now, menus only work on individual columns
void PatListSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    int menu_to_use = MULTIMENU_DEFAULT;

    if((mouse_row != 0 || mouse_col != 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;

                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;
            if ( mouse_col == 0  )
            {
                SelectRows(mouse_row, mouse_row);
            }
        }

        // for now until we get a final answer, the column must match - exception the row column
        if(fromCol != PLIST_ROW_NUMBER_COL && fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToPListMenu(mouse_col);
        switch(menu_to_use)
        {
            case PLIST_ROW_NUMBER_MENU:
                setupNumMenu(mouse_row, mouse_col);
                break;
            case PLIST_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case PLIST_MULTI_MENU:
                setupMultiMenu(mouse_row, mouse_col);
                break;
            case PLIST_FILE_NAME_MENU:
                setupFileNameMenu(mouse_row, mouse_col);
                break;
            case PLIST_SRC_PATH_MENU:
            case PLIST_BIN_PATH_MENU:
                setupFilePathMenu(mouse_row, mouse_col);
                break;
        }
    } // check that mouse was clicked w/in range

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

BaseSymbol *PatListSheet::getCellObject(int ss_row, int ss_col)
{
    const char * string = getCellObjectText(ss_row, ss_col, ev_ShowValue,False);
    if(string == NULL) { return NULL; }
    SharedMemory::lock shmLock;
    return TR_FindSymbol(string);
}

evm_multimenu * PatListSheet::create_popup_menu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 6 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( PLIST_ROW_NUMBER_MENU, "patListNumMenu", (XtCallbackProc)PatListSheet::do_number_menu);
    menu_control->add_menu( PLIST_NAME_MENU, "patListNameMenu", (XtCallbackProc)PatListSheet::do_name_menu);
    menu_control->add_menu( PLIST_MULTI_MENU, "patListMultisiteMenu", (XtCallbackProc)PatListSheet::do_multi_menu);
    menu_control->add_menu( PLIST_FILE_NAME_MENU, "patListFileNameMenu", (XtCallbackProc)PatListSheet::do_file_name_menu);
    menu_control->add_menu( PLIST_SRC_PATH_MENU, "patListSrcFileMenu", (XtCallbackProc)PatListSheet::do_file_path_menu);
    menu_control->add_menu( PLIST_BIN_PATH_MENU, "patListBinFileMenu", (XtCallbackProc)PatListSheet::do_file_path_menu);

    menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmTITLE  ); // 0 Row Operations
    menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmSEPARATOR );
    // sbadalya 151584 02-03-2014
    menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 2 Insert
    menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 3 Append
    menu_control->add_menu_entry( PLIST_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 4 Delete

    menu_control->add_menu_entry( PLIST_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 2 New Pattern...
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 3 Add Pattern...
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 4 Inherit Pattern...
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 5 Recompile Pattern
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 6 Mark for reload
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 7 Examine...
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmSEPARATOR );
    // sbadalya 151584 02-03-2014
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 9 Insert
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 10 Append
    menu_control->add_menu_entry( PLIST_NAME_MENU, XmPUSHBUTTON ); // 11 Delete

    menu_control->add_menu_entry( PLIST_MULTI_MENU, XmTITLE  ); // 0 Per Site Operations
    menu_control->add_menu_entry( PLIST_MULTI_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_MULTI_MENU, XmPUSHBUTTON ); // 2 Set
    menu_control->add_menu_entry( PLIST_MULTI_MENU, XmPUSHBUTTON ); // 3 Clear

    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmTITLE  ); // 0 File Name Operations
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 2 Expr..
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 4 Cut
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 5 Copy
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 6 Paste
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 8 Insert sub-row
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 9 Append sub-row
    menu_control->add_menu_entry( PLIST_FILE_NAME_MENU, XmPUSHBUTTON ); // 10 Delete sub-row

    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmTITLE  ); // 0 Source File Path Operations
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 3 Expr..
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( PLIST_SRC_PATH_MENU, XmPUSHBUTTON ); // 7 Paste

    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmTITLE  ); // 0 Binary File Path Operations
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmPUSHBUTTON ); // 3 Expr..
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( PLIST_BIN_PATH_MENU, XmPUSHBUTTON ); // 7 Paste

    return menu_control;
}

const char * PatListSheet::getColumnHeading(int ss_col)
{
    switch(ss_col)
    {
        case PLIST_ROW_NUMBER_COL: return "#";
        case PLIST_NAME_COL: return "Pattern Object";
        case PLIST_MULTI_COL: return "Per Site Execute";
        case PLIST_FILENAME_COL: return "File Name";
        case PLIST_SRCPATH_COL: return "Source File Path";
        case PLIST_BINPATH_COL: return "Binary File Path";
        default:
            break;
    }

    return "Unknown editor type";
}

void PatListSheet::spawnExprTool(int ss_row, int ss_col)
{
    if(m_adapter && ss_row > 0 &&
        (ss_col == PLIST_FILENAME_COL || ss_col == PLIST_SRCPATH_COL || ss_col == PLIST_BINPATH_COL))
    {
        PatListViewData *pView = getPatListViewData();
        if(pView == NULL) { return; }

        EVO_PatSetup *psetup = GetPSetupObject(pView->GetRootContext());
        if(psetup == NULL) { return; }

        PatListRowContext *plistRowCxt = (PatListRowContext*)getRowContext(ss_row);
        if(plistRowCxt == NULL) { return; }

        int main_row = plistRowCxt->GetMainRow();
        int sub_row = plistRowCxt->GetSubRow();

        const char *expr_name = NULL;

        SharedMemory::lock shmLock;
        switch(ss_col)
        {
            case PLIST_FILENAME_COL:
                expr_name = psetup->GetPatternListRowSourceFile(main_row, sub_row, ev_ShowExprName);
                break;
            case PLIST_SRCPATH_COL:
                expr_name = psetup->GetPatternListRowSourcePath(main_row, sub_row, true, ev_ShowExprName);
                break;
            case PLIST_BINPATH_COL:
                expr_name = psetup->GetPatternListRowBinaryPath(main_row, sub_row, true, ev_ShowExprName);
                break;

            default:
                break;
        }

        if(expr_name)
        {
            if(expr_comm)
            {
                expr_comm->set_opt_uif1(expr_name);
                expr_comm->examine_object();
                psetToolApp->SetWatchCursor(True);
            }
        }
        else
        {
            EV_String evs;
            evs.sprintf("No expression name was found.");
            UpdateStatus(evs.getSafeString());
        }
    }
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void PatListSheet::makeCell(int ss_row, int ss_col)
{
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL) { return; }

    if(  m_adapter == NULL ){return;}
    PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(ss_row);
    CacheCellBuilder builder;
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    // plCxt contains the coordinates for the pattern list row
    EVO_PatSetup * psetup = GetPSetupObject(plRowCxt);

    if (ss_row == 0)
    {
        // this is a heading cell
        if(ss_col >= PLIST_ROW_NUMBER_COL && ss_col < NCols())
        {
            // display string
            const char * name = getColumnHeading(ss_col);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            spare_1 |= PS_IS_READ_ONLY | PS_IS_HEADING;

            // cell attributes
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(
               SH_TRACK_SELECTION | SH_COL_HEADING_BEHAVIOR |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_NO_TEXT_EDIT | SH_HEADING_SHADOWS));

            Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
        }

        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_BOTTOM_ALIGN));
    }
    else if (psetup != NULL)// this is a data cell
    {
        int main_row = plRowCxt->GetMainRow();
        int sub_row = plRowCxt->GetSubRow();

        spare_1 |= (sub_row == -1 && main_row > -1) ? PS_IS_MAIN_ROW : spare_1;

        if(ss_col == PLIST_ROW_NUMBER_COL)
        {
            if(sub_row == -1)
            {
                const char *name = psetup->GetPatternListRowTag(main_row);
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            }
            else
            {
                spare_1 |= PS_IS_READ_ONLY;
            }

            // cell attributes
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(
               SH_TRACK_SELECTION | SH_ROW_HEADING_BEHAVIOR |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_NO_TEXT_EDIT | SH_HEADING_SHADOWS));

            Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        }
        else if(ss_col == PLIST_NAME_COL && main_row > -1)
        {
            SharedMemory::lock shmLock;
            const char * rowName = NULL;

            if (sub_row == -1)
            {
                EV_PatListFlags cellStatus = (EV_PatListFlags) psetup->GetPatternListRowStatus(main_row);
                if( (cellStatus & EV_PL_ForceReload) || (cellStatus & EV_PL_NeedsPatternBind) )
                {
                    Pixel newColor = _gcm->get_color(GCM_CELL_ERROR);
                    builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

                    newColor = _gcm->get_color(CELL_ERROR_FG_COLOR);
                    builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
                }

                if (psetup->PatternListRowHasExpressions(main_row))
                {
                    // PS_IS_LABEL_ROW - use for identifying if main row is expression based
                    spare_1 |= PS_IS_LABEL_ROW;
                }

                rowName = psetup->GetPatternListRowObjectName(main_row);
            }
            else
            {
                spare_1 |= PS_IS_READ_ONLY;
                Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

                // we still want to be able to do the double click on the cell b/c of the
                // pattern icon. However, I have to shut off editing b/c of the undo is
                // way more complicated than ROI would dictate.
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));
            }

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(rowName)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(rowName)));

            if ((rowName && *rowName) || getRowNodeType(ss_row) == TF_TREE_FOLDER)
            {
                // by default, the ss style will be SH_STY_PLAIN. b/c this is a tree, they
                // should all be SH_STY_MIXED
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                // since we've got a tree model, what level is this row at, but we abandon
                // the root level -- hence the -1 (internal to the getRowNodeLevel
                int level = getRowNodeLevel(ss_row);
                level = level < 0? 0: level;

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA + (LEVEL_QUANTA*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
            }

            // sbadalya 156747 02-03-2015
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));
        }
        else if(ss_col == PLIST_MULTI_COL)
        {
            SharedMemory::lock shmLock;
            const char * toggleValue = "off";

            // multi site can never be enabled on a non main row
            if(sub_row >= 0)
            {
                spare_1 |= PS_IS_READ_ONLY;
                Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

                // we still want to be able to do the double click on the cell b/c of the
                // pattern icon. However, I have to shut off editing b/c of the undo is
                // way more complicated than ROI would dictate.
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
            }
            else
            {
                toggleValue = psetup->GetHardwareMultisiteFlag (main_row) ? "on" : "off";
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(toggleValue)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(toggleValue)));
                builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
            }
        }
        else
        {
            const char * display_string = NULL;
            const char * cmd_string = NULL;
            const char * val_string = NULL;

            ev_ExprDisplayMode mode = app->GetDisplayMode();

            if(ss_col == PLIST_FILENAME_COL)
            {
                SharedMemory::lock shmLock;

                display_string = psetup->GetPatternListRowSourceFile(main_row, sub_row, mode);
                if(mode != ev_ShowExpr)
                {
                    cmd_string = psetup->GetPatternListRowSourceFile(main_row, sub_row, ev_ShowExpr);
                }
                if(mode != ev_ShowValue)
                {
                    val_string = psetup->GetPatternListRowSourceFile(main_row, sub_row, ev_ShowValue);
                }

                if(psetup->PatternListRowHasExpressions(main_row))
                {
                    // PS_IS_LABEL_ROW - use for identifying if filename is expression based
                    spare_1 |= PS_IS_LABEL_ROW;
                }

                if(psetup->GetPatternListRowSourceFile(main_row, sub_row, ev_ShowExprName))
                {
                    spare_1 |= PS_IS_EXPRESSION;
                }
            }
            else if(ss_col == PLIST_SRCPATH_COL)
            {
                SharedMemory::lock shmLock;

                display_string = psetup->GetPatternListRowSourcePath(main_row, sub_row, true, mode);
                if(mode != ev_ShowExpr)
                {
                    cmd_string = psetup->GetPatternListRowSourcePath(main_row, sub_row, true, ev_ShowExpr);
                }
                if(mode != ev_ShowValue)
                {
                    val_string = psetup->GetPatternListRowSourcePath(main_row, sub_row, true, ev_ShowValue);
                }

                const char *src_path = psetup->GetPatternListRowSourcePath(main_row, sub_row, false);
                if(src_path == NULL || *src_path == '\0')
                {
                    Pixel newColor = gcm->get_color(PAT_FG_COLOR);
                    builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
                }

                if(psetup->GetPatternListRowSourcePath(main_row, sub_row, true, ev_ShowExprName))
                {
                    spare_1 |= PS_IS_EXPRESSION;
                }
            }
            else if(ss_col == PLIST_BINPATH_COL)
            {
                SharedMemory::lock shmLock;

                display_string = psetup->GetPatternListRowBinaryPath(main_row, sub_row, true, mode);
                if(mode != ev_ShowExpr)
                {
                    cmd_string = psetup->GetPatternListRowBinaryPath(main_row, sub_row, true, ev_ShowExpr);
                }
                if(mode != ev_ShowValue)
                {
                    val_string = psetup->GetPatternListRowBinaryPath(main_row, sub_row, true, ev_ShowValue);
                }

                const char *bin_path = psetup->GetPatternListRowBinaryPath(main_row, sub_row, false);
                if(bin_path == NULL || *bin_path == '\0')
                {
                    Pixel newColor = gcm->get_color(PAT_FG_COLOR);
                    builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
                }

                if(psetup->GetPatternListRowBinaryPath(main_row, sub_row, true, ev_ShowExprName))
                {
                    spare_1 |= PS_IS_EXPRESSION;
                }
            }

            if (cmd_string == NULL) { cmd_string = display_string; }
            if (val_string == NULL) { val_string = display_string; }

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));
        }

        if(psetup->PatternListRowIsInherited(main_row))
        {
            spare_1 |= ( PS_IS_READ_ONLY | PS_IS_INHERITED );
            if(ss_col != PLIST_ROW_NUMBER_COL)
            {
                Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

                // we still want to be able to do the double click on the cell b/c of the
                // pattern icon. However, I have to shut off editing b/c of the undo is
                // way more complicated than ROI would dictate.
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));
            }
        }

        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
    }

    // now look if this is the very last row in which case we need to set the Number,
    // reload, and multisite cells to readonly
    if(ss_row == NRows()-1)
    {
        spare_1 |= PS_IS_EMPTY;
        if(ss_col == PLIST_ROW_NUMBER_COL)
        {
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_ROW_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

            Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        }
        else if (ss_col != PLIST_NAME_COL)
        {
            spare_1 |= PS_IS_READ_ONLY;

            Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
        }
        else // sbadalya 156747 02-03-2015
        {
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));
        }
    }

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= PS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

void PatListSheet::EntryCellChange(int ss_row, int )
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL) { return; }

    PatListEditor * ed = (PatListEditor*)GetEditor();
    if(ed == NULL) { return; }

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager == NULL) { return; }

    EW_EntryValue value;
    memset(&value, 0, sizeof(EW_EntryValue));

    value._entry_id = COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)COPY_MENU_ID, value._sensistive, True);

    value._entry_id = CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)CUT_MENU_ID, value._sensistive, True);

    value._entry_id = PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)PASTE_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_COPY_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_CUT_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID, value._sensistive, True);

    UpdateStatus("");
    EVO_PatSetup *psetup = GetPSetupObject(getRowContext(ss_row));
    if(ss_row > 0 && psetup) // except heading
    {
        PatListRowContext *pRowContext = (PatListRowContext *) getRowContext(ss_row);
        if(pRowContext)
        {
            int objRow = pRowContext->GetMainRow();
            int sub_row = pRowContext->GetSubRow();
            if(objRow >= 0 && sub_row == -1)
            {
                EV_String msg;

                SharedMemory::lock shmLock;
                if(psetup->PatternListRowIsInherited(objRow))
                {
                    const char *parent_name = psetup->PatternListRowGetInheritedParent(objRow);

                    if(parent_name && *parent_name != '\0')
                    {
                        msg.sprintf("Inherited from \"%s\"", parent_name);
                    }
                }
                else
                {
                    std::string error_msg = psetup->GetPatternListRowStatusMessage(objRow);
                    if (!error_msg.empty())
                    {
                        msg.sprintf("%s", error_msg.c_str());
                    }
                }

                if (!msg.isNull() && !msg.isEmpty())
                {
                    UpdateStatus(msg.getSafeString());
                }
            }
        }
    }
}

Boolean PatListSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "PatListSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
         ss_row = fromRow;
         ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(selection_type == SH_NO_SELECTION ||
       (fromRow == toRow && fromCol == toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }

    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "PatListSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "PatListSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = spare1 & PS_IS_READ_ONLY || spare1 & PS_IS_INHERITED;
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    // this column is a little special
    if(ss_col == PLIST_NAME_COL || selection_type == SH_ROW_SELECTION)
    {
        // sbadalya 151584 02-03-2014
        return False;
    }

    if(!(spare1 & PS_IS_EMPTY) && entry_id == COPY_MENU_ID)
    {
        return True;
    }

    if (!bReadOnly)
    {
        if (entry_id == PASTE_MENU_ID || (entry_id == CUT_MENU_ID && !bEmpty))
        {
            return True;
        }
    }

    return False;
}


// patlist rows get squished so reverse the delete, we only
// use this for row cut NOT for cell cuts
Boolean PatListSheet::DoCustomCut()
{
    int row = 0, col = 0, tr=0, tc=0;
    if(!SelectedCells(row, col, tr, tc))
    {
        if(!EntryCell(row, col))
        {
            return False; // we'll not do anything w/ this
        }
        tr = row;
        tc = col;
    }

    // reverseDeleteSelected will recalculate the selected.
    if ( col <= PLIST_NAME_COL && tc >= PLIST_NAME_COL)
    {
        if(AskQuestion(GetWidget(), PAT_DEL_WARNING_STR) == 1)
        {
            // no asking again
            m_bAskForDelete = false;

            // because the section table squeezes, we can't use the standard cut, so
            edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb
            reverseDeleteSelected(); // deletes in reverse

            // restore flag
            m_bAskForDelete = true;
        }
        return True; // don't let it do the standard cut!!
    }
    return False; // let it do the standard cut!!
}

void PatListSheet::reverseDeleteSelected()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if (! SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
    {
        UpdateStatus("No rows are selected");
        return;
    }
        toRow = fromRow;
        toCol = fromCol;
    }

    // make inclusive
    toRow++;
    toCol++;

    if((fromCol <= PLIST_ROW_NUMBER_COL && toCol > PLIST_ROW_NUMBER_COL) || fromCol == PLIST_NAME_COL)
    {
        clearDeepSelection(fromRow, toRow-1, "Cut" );
    }
    else
    {
        int groupId = undoList->GetUndoGroupID();

        for(int rr = fromRow; rr < toRow; rr++)
        {
            for (int cc = fromCol; cc < toCol; cc++)
            {
                SetCellText(rr, cc, "", groupId, "Cut" ,True);
            }
        }
    }

    RedrawAll();
}

// does not include toRow
void PatListSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
     PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(fromRow);
    if(plRowCxt == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    // only do this on main rows
    if(plRowCxt->GetSubRow() == -1)
    {
        SharedMemory::lock shmLock;

        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;

            int row_index = fromMainRow;
            if(atEnd) row_index++;

            for(int row = fromMainRow; row < toMainRow; row++)
            {
                TR_DEBUG3( PSET_TOOL, BIT_11, 0, "PatListSheet::insertRows(%d, %d) main_row = (%d)", fromRow, toRow, fromMainRow);
                psetup->InsertPatternListRow(row_index);
            }

            view->ReBuildViewData(psetup);
        }
    }

    psetToolApp->SetWatchCursor(False);
}

// does not include toRow
void PatListSheet::deleteRows(int fromRow, int toRow)
{
     PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(fromRow);
    if(plRowCxt == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    // only do this on main rows
    if(plRowCxt->GetSubRow() == -1)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            SharedMemory::lock shmLock;
            // make sure that we get a least 1 main row
            toMainRow++;

            // we don't need to do this in reverse b/c we keep deleteing
            // the same row over and over since there is no relevant ss row data
            for(int row = fromMainRow; row < toMainRow; row++)
            {
                TR_DEBUG3( PSET_TOOL, BIT_11, 0, "PatListSheet::deleteRows(%d, %d) main_row = (%d)", fromRow, toRow, fromMainRow);
                psetup->DeletePatternListRow(fromMainRow);
            }

            view->ReBuildViewData(psetup);
        }
    }

    psetToolApp->SetWatchCursor(False);
}

void PatListSheet::InsertSubRow(bool atEnd)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow; // make it inclusive
    }
    PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;

    Boolean success = False;

    PatListRowContext *fromRowContext = (PatListRowContext*)getRowContext(fromRow);
    if(fromRowContext)
    {
        int main_row = fromRowContext->GetMainRow();
        int sub_row = fromRowContext->GetSubRow();

        if (psetup->PatternListRowHasExpressions(main_row))
        {
            if(atEnd) sub_row++;
            success |= psetup->InsertPatternListSubRow(main_row, sub_row == -1 ? 0 : sub_row);
        }
    }

    if(success)
    {
        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();
    }

    Unselect();
    view->ReBuildViewData(psetup);
    UpdateDisplay();
    FlushContents();

    psetToolApp->SetWatchCursor(False);
}

void PatListSheet::DeleteSubRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow; // make it inclusive
    }
    PatListViewData * view = getPatListViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PatListRowContext *plistRootCxt = (PatListRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(plistRootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;

    Boolean success = False;

    // do the delete backwards b/c it squishes
    for(int rr = toRow; rr >= fromRow; rr--)
    {
        PatListRowContext *fromRowContext = (PatListRowContext*)getRowContext(rr);
        if(fromRowContext)
        {
            int main_row = fromRowContext->GetMainRow();
            int sub_row = fromRowContext->GetSubRow();

            if (psetup->PatternListRowHasExpressions(main_row) && sub_row != -1)
            {
                // don't report any errors here, we did the best that we could
                success |= psetup->DeletePatternListSubRow(main_row, sub_row);
            }
        }
    }

    if(success)
    {
        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();
    }

    Unselect();
    view->ReBuildViewData(psetup);
    UpdateDisplay();
    FlushContents();

    psetToolApp->SetWatchCursor(False);
}

Boolean PatListSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                     Boolean isCellOp, SHUndoEvent * doEvent )
{
    UpdateStatus("");
    bool isSuccess = false;
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr );
    if ( got == NULL && text && strlen(text) == 0 ) // object string is NULL,
    {
        return True; // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent)
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    if(ss_col >= PLIST_NAME_COL && ss_col <= PLIST_BINPATH_COL)
    {
        int main_row, sub_row = -1;
        EVO_PatSetup * psetup = NULL;

        PatListViewData * view = getPatListViewData();
        if(view == NULL) { return True; }

        // plCxt contains the coordinates for the pattern list row which we are
        // replacing. If plRowCxt is NULL then, we're on the empty row
        PatListRowContext *plRowCxt = (PatListRowContext*)getRowContext(ss_row);
        PatListRowContext *plViewCxt = (PatListRowContext*)view->GetRootContext();
        psetup = GetPSetupObject(plViewCxt);
        if(psetup == NULL) { return True; }

        if(plRowCxt)
        {
            main_row = plRowCxt->GetMainRow();
            sub_row = plRowCxt->GetSubRow();
        }
        else
        {
            main_row = psetup->GetNumPatternListRows();
        }

        SharedMemory::lock shmLock;

        if(plRowCxt == NULL)
        {
            main_row = psetup->GetNumPatternListRows();
        }

        bool bAllowChanges = !psetup->PatternListRowIsInherited(main_row) ||
            (ss_col == PLIST_NAME_COL && (text == NULL || *text == '\0'));

        if(bAllowChanges)
        {
            if(ss_col == PLIST_NAME_COL)
            {
                Boolean structureChanged = False;
                psetToolApp->SetWatchCursor(True);

                // in order to recover, we may need to first insert a row and then use the undo data
                // we need to know in advance what it's going to be. So, figure it out here and then
                // have serialize encode it.
                Boolean bInsertToRecover = (text && *text != '\0')? False: True;
                EV_String * undoData = serialize(ss_row, main_row);

                // are we adding or changing?
                if(text && *text != '\0')
                {
                    int num_rows = psetup->GetNumPatternListRows();
                    Boolean isNewRow = (main_row >= num_rows);

                    if(isNewRow)
                    {
                        // if I use modifyData I have to use the ss tab delimit data
                        InsertRows(1, ss_row, False, -1, NULL, True);
                        insertRows(ss_row, ss_row+1);
                        psetToolApp->SetWatchCursor(True);
                    }

                    bool bResult = false;
                    //EVO_TIPattern* *ppattern = (EVO_PatSetup*)TR_FindSymbol(text, EV_TI_PATTERN);
                    if(m_bAddAsInherited)
                    {
                        bResult = psetup->SetPatternListRow (main_row, text);
                    }
                    else
                    {
                        // PAR - function is invalid
//                        bResult = psetup->SetPatternListRowObjectName (main_row, text);
                    }

                    if(!bResult)
                    {
                        // sbadalya 151085 02-19-2014
                        if(TR_FindSymbol(text, EV_TI_PATTERN) == NULL)
                        {
                            EV_String msg;
                            if (isNewRow){msg.sprintf("Failed to add \"%s\" to the pattern list.", text);}
                            else{msg.sprintf("Failed to put \"%s\" into the pattern list row.", text);}
                            EV_MessageBox(main_window, EV_MB_ERROR, EV_MB_OK_STYLE,
                                          "Error", msg.getSafeString(), NULL, NULL);
                        }

                        if(isNewRow)
                        {
                            deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data
                            psetToolApp->SetWatchCursor(True);
                            DeleteRows(1, ss_row, False, -1, NULL, True);
                        }
                    }
                    else
                    {
                        // undo owns the undoData now...
                        undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, main_row, -1, undoData, groupId, label));
                        undoData = NULL;
                        structureChanged = True;
                        view->ReBuildViewData(psetup);
                        UpdateDisplay();
                    }
                }
                // text is empty or NULL, so we're deleting this row
                else if(psetup->GetNumPatternListRows() >= main_row && sub_row <= 0)
                {
                    //bool bIsInherited = psetup->PatternListRowIsInherited(main_row);
                    bool bDelete = true;

                    if (/*!bIsInherited && */m_bAskForDelete && got && *got)
                    {
                        EV_String msg;
                        msg.sprintf("There is no undo for delete of \"%s\".\nDo you want to continue?", got);
                        bDelete = (AskQuestion(GetWidget(), msg.getSafeString()) == 1);
                    }

                    if (/*bIsInherited || */bDelete)
                    {
                        if (!psetup->DeletePatternListRow(main_row))
                        {
                            const char * name = psetup->GetPatternListRowObjectName(main_row);
                            EV_String msg;
                            msg.sprintf("Failed to delete \"%s\" from the pattern list.", name ? name : "Blank row");
                            UpdateStatus(msg.getSafeString());
                        }
                        else
                        {
                            structureChanged = True;

                            //if (bIsInherited)
                            //{
                            //    // undo owns the undoData now...
                            //    undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND,
                            //                                       this, main_row, -1, undoData, groupId, label));
                            //    undoData = NULL;
                            //}
                            //else
                            //{
                            //    // no undo/redo after deleting noninherited patterns
                                UndoList * ulist = getUndoList();
                                if (ulist) ulist->Clear();
                            //}

                            DeleteRows(1, ss_row, False, -1, NULL, True);

                            view->ReBuildViewData(psetup);
                            UpdateDisplay();
                        }
                    } // if (bIsInherited || bDelete)
                } // else if(psetup->GetNumPatternListRows() >= main_row && sub_row <= 0)

                // we didn't do anything... don't add an undo then
                if(undoData)
                {
                    delete undoData;
                    undoData = NULL;
                }

                if(structureChanged)
                {
                     UpdateBrowser();
                }

                // we should never use the default ss entry undo for pattern names.
                if (doEvent)
                {
                    doEvent->SetDone(True);
                }

                psetToolApp->SetWatchCursor(False);
            }
            else if(ss_col == PLIST_MULTI_COL)
            {
                if(sub_row == -1)
                {
                    bool multiSiteFlag = (text && strcmp(text, "on") == 0) ? true : false;
                    psetup->SetHardwareMultisiteFlag(main_row, multiSiteFlag);
                    // if a composite has the same pattern as a main row, the two rows must be kept in sync.
                    FlushContents();
                }
            }
            else if(ss_col == PLIST_FILENAME_COL)
            {
                isSuccess = psetup->SetPatternListRowSourceFile(main_row, sub_row, text);

                if(!isSuccess)
                {
                    EV_String msg;
                    msg.sprintf("Failed to set File Name to \"%s\"", text);
                    UpdateStatus(msg.getSafeString());
                }
                else
                {
                    // if a composite has the same pattern as a main row, the two rows must be kept in sync.
                    FlushContents();
                }
            }
            else if(ss_col == PLIST_SRCPATH_COL)
            {
                std::string srcPath(text);
                // convert to relative path
                if(*text == '/')
                {
                    srcPath = psetup->ConvertAbsolutePathToRelativePath(srcPath);
                }

                isSuccess = psetup->SetPatternListRowSourcePath(main_row, sub_row, srcPath.c_str());
                //isSuccess = psetup->SetPatternListRowSourcePath(main_row, sub_row, text);

                if(!isSuccess)
                {
                    EV_String msg;
                    msg.sprintf("Failed to set Source Path to \"%s\"", text);
                    UpdateStatus(msg.getSafeString());
                }
                else
                {
                    // if a composite has the same pattern as a main row, the two rows must be kept in sync.
                    FlushContents();
                }
            }
            else if(ss_col == PLIST_BINPATH_COL)
            {
                std::string binPath(text);
                // convert to relative path
                if(*text == '/')
                {
                    binPath = psetup->ConvertAbsolutePathToRelativePath(binPath);
                }

                isSuccess = psetup->SetPatternListRowBinaryPath(main_row, sub_row, binPath.c_str());
                //isSuccess = psetup->SetPatternListRowBinaryPath(main_row, sub_row, text);

                if(!isSuccess)
                {
                    EV_String msg;
                    msg.sprintf("Failed to set Binary Path to \"%s\"", text);
                    UpdateStatus(msg.getSafeString());
                }
                else
                {
                    // if a composite has the same pattern as a main row, the two rows must be kept in sync.
                    FlushContents();
                }
            }
        }
    }
    return True;
}

const char* PatListSheet::getCellObjectText(int ss_row, int ss_col,
                                            ev_ExprDisplayMode displayMode,
                                            Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

bool PatListSheet::IsRecompilingNow()
{
    bool bRetValue = false;

    if(m_pRecompileThread != NULL)
    {
        bRetValue = m_pRecompileThread->isRunning();
    }

    return bRetValue;
}

bool PatListSheet::IsNamespaceEditable()
{
    PatListViewData *pView = getPatListViewData();
    if(pView)
    {
        EVO_PatSetup *psetup = GetPSetupObject(pView->GetRootContext());
        if(psetup)
        {
            SharedMemory::lock shmLock;
            return psetup->IsNamespaceEditable();
        }
    }

    return false;
}

void PatListSheet::invokeFileSelectionDialog(bool bSource, const char *pPath)
{
    if(m_pathSelectionDlg == NULL)
    {
        m_pathSelectionDlg = CreateFileSelectionDialog(main_window, (XtCallbackProc) pathSelection_ok_cb, (XtPointer) this);
    }

    XmString title = XmStringCreateLocalized((char *) (bSource ? SELECT_SOURCE_PATH_DLG_TITLE : SELECT_BINARY_PATH_DLG_TITLE));
    if(pPath)
    {
        XmString folder = XmStringCreateLocalized((char*) pPath);
        XtVaSetValues(m_pathSelectionDlg, XmNdirectory, folder, NULL );
        XmStringFree(folder);
    }

    XtVaSetValues(m_pathSelectionDlg, XmNdialogTitle, title, NULL );
    XmListDeselectAllItems(XtNameToWidget(m_pathSelectionDlg, "*DirList"));
    XtManageChild (m_pathSelectionDlg);
    XmStringFree(title);
}

//******************************************************************************
//
//      P  A  T  L  I  S  T    E  D  I  T  O  R
//
//*****************************************************************************
void PatListEditor::txt_popup(Widget w, XtPointer client_data, XEvent *event, Boolean *continue_to_dispatch)
{
    if(client_data == NULL)
    {
        return;
    }

    Widget txt_widget = (Widget)client_data;

    XButtonPressedEvent *be = (XButtonPressedEvent *)event;
    Widget menu = NULL;

    if (be->type != ButtonPress || be->button != Button3) {
        return ;
    }

    PatListEditor *pEditor = (PatListEditor *)psetToolApp->GetActiveEditor();
    if(pEditor == NULL || pEditor->GetEditorType() != EW_PATTERN_LIST_EDITOR)
    {
        return;
    }

    if(txt_widget == pEditor->_namespace_txt)
    {
        menu = pEditor->m_namespace_popup;
    }
    else if(txt_widget == pEditor->_default_source_path_txt)
    {
        menu = pEditor->m_src_path_popup;
    }
    else if(txt_widget == pEditor->_default_binary_path_txt)
    {
        menu = pEditor->m_bin_path_popup;
    }
    else if(txt_widget == pEditor->_output_text)
    {
        menu = pEditor->m_output_txt_popup;
    }

    if(menu)
    {
        // set focus on txt widget for correct cut/copy/paste
        XmProcessTraversal(txt_widget, XmTRAVERSE_CURRENT);

        // setup menu
        std::string str = str_menu_names[0] + "_button"; // cut
        Widget cut_button = XtNameToWidget(menu, (char*) str.c_str());
        str = str_menu_names[1] + "_button"; // copy
        Widget copy_button = XtNameToWidget(menu, (char*) str.c_str());
        str = str_menu_names[2] + "_button"; // paste
        Widget paste_button = XtNameToWidget(menu, (char*) str.c_str());
        str = str_menu_names[4] + "_button"; // search
        Widget search_button = XtNameToWidget(menu, (char*) str.c_str());
        str = str_menu_names[5] + "_button"; // clear
        Widget clear_button = XtNameToWidget(menu, (char*) str.c_str());

        Boolean bSelection = False;
        Boolean bReadOnly = False;

        XtVaGetValues(txt_widget, XmNeditable, &bReadOnly, NULL);

        char *pSelection = NULL;

        if(XmIsText(txt_widget))
        {
            pSelection = XmTextGetSelection(txt_widget);
        }
        else if(XmIsTextField(txt_widget))
        {
            pSelection = XmTextFieldGetSelection(txt_widget);
        }

        bSelection = !!pSelection;

        if(cut_button) XtSetSensitive(cut_button, bSelection && bReadOnly);
        if(copy_button) XtSetSensitive(copy_button, bSelection);
        if(paste_button) XtSetSensitive(paste_button, bReadOnly);

        if(search_button || clear_button)
        {
            char *pText = XmTextGetString(txt_widget);

            Boolean bText = pText && (*pText != '\0');

            if(search_button) XtSetSensitive(search_button, bText);
            if(clear_button) XtSetSensitive(clear_button, bText);

            if(pText)
            {
                XtFree(pText);
            }
        }

        if(pSelection)
        {
            XtFree(pSelection);
        }

        XmMenuPosition (menu, be) ;
        XtManageChild (menu) ;
    }
}

void PatListEditor::PushContext(EW_Context *cxt)
{
    if(cxt )
    {
    }
}

PatListEditor::PatListEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_PATTERN_LIST_EDITOR),
    m_focused_widget(NULL),
    m_pane_manager(NULL),
    namespaceSelDlg(NULL), // sbadalya 152607 05-12-2015
    _path_selection_dialog(NULL),
    _recompile_all_dialog(NULL),
    _mark_all_dialog(NULL),
    m_namespace_popup(NULL),
    m_src_path_popup(NULL),
    m_bin_path_popup(NULL),
    m_output_txt_popup(NULL)
{
    Cardinal ac = 0;
    Arg      args[256];

    ac = 0;
    XtSetArg(args[ac], XmNx, 11); ac++;
    XtSetArg(args[ac], XmNy, 173); ac++;
    XtSetArg(args[ac], XmNwidth, 256); ac++;

    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;

    _editorWid = XmCreateForm(parent,(String)"patListForm",args, ac);
    XtManageChild(_editorWid);

    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "PatternListTitle", this);
        SetTitleString(PATTERN_LIST_TITLE);
    }

    if (!HasTitle()&& _titleBarWid)
        XtUnmanageChild(_titleBarWid);

    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    Widget formulaWidget = NULL;
    if(app)
    {
        EW_MotifForumlabarManager * formulabarManager = (EW_MotifForumlabarManager*)app->GetFormulabarManager();
        formulaWidget = formulabarManager?formulabarManager->GetFormulaWidget():NULL;
    }

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopOffset, 5); ac++;
    XtSetArg(args[ac], XmNbottomOffset,HasResize()?5:0); ac++;

    Widget paneHForm = XmCreateForm(_editorWid,(String)"paneHForm",args, ac);
    XtManageChild(paneHForm);

    m_pane_manager = new evm_pane_manager(paneHForm, EVM_PANE_HORIZONTAL);
    Widget managerHForm = m_pane_manager->get_pane(); // Is NOT the paneHForm we just gave it.

    XtVaSetValues( managerHForm,
                   XmNtopAttachment, XmATTACH_FORM,
                   XmNrightAttachment, XmATTACH_FORM,
                   XmNbottomAttachment, XmATTACH_FORM,
                   XmNleftAttachment, XmATTACH_FORM,
                   NULL);

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget sheetForm = XmCreateForm(managerHForm,(String)"sheetForm",args, ac);
    XtManageChild(sheetForm);

    const int pat_cntrl_height = 35;

    ac = 0;
    XtSetArg(args[ac], XmNheight, pat_cntrl_height); ac++;
    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;
    //XtSetArg(args[ac], XmNtopOffset, HasTitle()?TITLE_BAR_HEIGHT:0 ); ac++;

    _control_form = XmCreateForm(sheetForm,(String)"patternControlForm",args, ac);
    XtManageChild(_control_form);

    XmString tmp;

    const int x_offset = 5;
    const int y_offset = 5;
    const int nmsp_txt_right_pos = 25;
    const int def_src_path_pos = 62;
    const int elementsHeight = 32;

    // sbadalya 152607 05-12-2015
    // create Namespace button
    ac = 0;
    tmp = XmStringCreateLocalized((char*)"Namespace:" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, x_offset); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;

    namespaceButton = XmCreatePushButton(_control_form,(String)"namespaceButton",args, ac);
    XtManageChild(namespaceButton);
    XmStringFree(tmp);
    XtAddCallback(namespaceButton, XmNactivateCallback, pattern_control_cb, (XtPointer)this);

    // create Namespace txt
    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightPosition, nmsp_txt_right_pos); ac++;
    XtSetArg(args[ac], XmNleftWidget, namespaceButton); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;
    XtSetArg(args[ac], XmNcursorPositionVisible, true); ac++;
    XtSetArg(args[ac], XmNeditable, true); ac++;

    _namespace_txt = XmCreateTextField(_control_form,(String)"namespaceText",args, ac);
    XtManageChild(_namespace_txt);
    XtAddCallback(_namespace_txt, XmNactivateCallback, pattern_control_cb, (XtPointer)this);

    // create "Default Source Path:" button
    ac = 0;
    tmp = XmStringCreateLocalized((char*)"Default Source Path:" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, x_offset); ac++;
    XtSetArg(args[ac], XmNleftWidget, _namespace_txt); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;

    _default_source_path_btn = XmCreatePushButton(_control_form,(String)"defaultSourcePathButton",args, ac);
    XtManageChild(_default_source_path_btn);
    XmStringFree(tmp);
    XtAddCallback(_default_source_path_btn, XmNactivateCallback, pattern_control_cb, (XtPointer)this);

    // create default_source_path txt
    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightPosition, def_src_path_pos); ac++;
    XtSetArg(args[ac], XmNleftWidget, _default_source_path_btn); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;
    XtSetArg(args[ac], XmNcursorPositionVisible, true); ac++;
    XtSetArg(args[ac], XmNeditable, true); ac++;

    _default_source_path_txt = XmCreateTextField(_control_form,(String)"defaultSourcePathText",args, ac);
    XtManageChild(_default_source_path_txt);
    XtAddCallback(_default_source_path_txt, XmNactivateCallback, pattern_control_cb, (XtPointer)this);

    // create "Default Binary Path:" button
    ac = 0;
    tmp = XmStringCreateLocalized((char*)"Default Binary Path:" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, x_offset * 3); ac++;
    XtSetArg(args[ac], XmNleftWidget, _default_source_path_txt); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;

    _default_binary_path_btn = XmCreatePushButton(_control_form,(String)"defaultBinaryPathButton",args, ac);
    XtManageChild(_default_binary_path_btn);
    XmStringFree(tmp);
    XtAddCallback(_default_binary_path_btn, XmNactivateCallback, pattern_control_cb, (XtPointer)this);

    // create default_binary_path txt
    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftWidget, _default_binary_path_btn); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;
    XtSetArg(args[ac], XmNcursorPositionVisible, true); ac++;
    XtSetArg(args[ac], XmNeditable, true); ac++;

    _default_binary_path_txt = XmCreateTextField(_control_form,(String)"defaultBinaryPathText",args, ac);
    XtManageChild(_default_binary_path_txt);
    XtAddCallback(_default_binary_path_txt, XmNactivateCallback, pattern_control_cb, (XtPointer)this);

    ///////////////////////////////////////////////////////////////////
    ////////////// Sheet //////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopWidget, _control_form); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, x_offset); ac++;
    XtSetArg(args[ac], XmNtopOffset, y_offset); ac++;
    XtSetArg(args[ac], XmNbottomOffset, HasResize()?5:0); ac++;
    Widget scrolledWindow = XmCreateScrolledWindow(sheetForm,(String)"scrolledWindow",args, ac);
    XtManageChild(scrolledWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("spreadsheet", spreadsheetWidgetClass,
                                               scrolledWindow,args, ac);
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    Widget vscrollBar = XmCreateScrollBar(scrolledWindow,(String)"vscrollBar",args, ac);
    XtManageChild(vscrollBar);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    Widget  hscrollBar = XmCreateScrollBar(scrolledWindow,(String)"hscrollBar",args, ac);
    XtManageChild(hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledWindow, args, ac);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, hscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_pat_list_sheet = new PatListSheet(this, args, ac, spreadsheet, g_gcm, 1);

    m_pane_manager->set_pane_child(PLIST_SHEET_SIDE, sheetForm);

    //////////// Output Display ////////////////

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget outputForm = XmCreateForm(managerHForm,(String)"outputForm",args, ac);
    XtManageChild(outputForm);

    /////////////////
    // use editor _titleBarWid for output display pane
    SetTitle(1);
    SetCloseService(True);

    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(outputForm, "OutputTitle", this);
        SetTitleString("Output display");

        // we need use own event handler for closing window
        XtRemoveEventHandler( _titleBarWid, ButtonPressMask, False,
                              (XtEventHandler) EW_MotifLayout::TitleBarEvents, molo);

        XtAddEventHandler(_titleBarWid, ButtonPressMask, False, (XtEventHandler) TitleBarPressEvents, this);
    }

    /////////////////

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNeditMode, XmMULTI_LINE_EDIT); ac++;
    XtSetArg(args[ac], XmNtopOffset, HasTitle() ? TITLE_BAR_HEIGHT : 0  ); ac++;
    //XtSetArg(args[ac], XmNcursorPositionVisible, False); ac++;
    //XtSetArg(args[ac], XmNautoShowCursorPosition, False); ac++;
    //XtSetArg(args[ac], XmNtraversalOn, False); ac++;
    XtSetArg(args[ac], XmNeditable, False); ac++;
    _output_text = XmCreateScrolledText ( outputForm, (String)"output_text", args, ac );
    XtManageChild (_output_text);

    m_pane_manager->set_pane_child(PLIST_OUTPUT_SIDE, outputForm);
    m_pane_manager->set_pane_percentage(PLIST_SHEET_SIDE, DEFAULT_PLIST_PERCENTAGE);

    ShowOutputWindow(false);

    XtAddCallback ( _namespace_txt, XmNfocusCallback, (XtCallbackProc)focus_changed_cb, (XtPointer)this );
    XtAddCallback ( _default_source_path_txt, XmNfocusCallback, (XtCallbackProc)focus_changed_cb, (XtPointer)this );
    XtAddCallback ( _default_binary_path_txt, XmNfocusCallback, (XtCallbackProc)focus_changed_cb, (XtPointer)this );
    XtAddCallback ( spreadsheet, XmNfocusCallback, (XtCallbackProc)focus_changed_cb, (XtPointer)this );
    XtAddCallback ( _output_text, XmNfocusCallback, (XtCallbackProc)focus_changed_cb, (XtPointer)this );

    m_namespace_popup = createTxtWidgetsPopup(_namespace_txt, "namespacePopupMenu");
    m_src_path_popup = createTxtWidgetsPopup(_default_source_path_txt, "srcPathPopupMenu");
    m_bin_path_popup = createTxtWidgetsPopup(_default_binary_path_txt, "binPathPopupMenu");
    m_output_txt_popup = createTxtWidgetsPopup(_output_text, "outputTxtPopupMenu", true);

    XtAddEventHandler(_namespace_txt, ButtonPressMask, False, txt_popup, (XtPointer)_namespace_txt);
    XtAddEventHandler(_default_source_path_txt, ButtonPressMask, False, txt_popup, (XtPointer)_default_source_path_txt);
    XtAddEventHandler(_default_binary_path_txt, ButtonPressMask, False, txt_popup, (XtPointer)_default_binary_path_txt);
    XtAddEventHandler(_output_text, ButtonPressMask, False, txt_popup, (XtPointer)_output_text);
}

PatListEditor::~PatListEditor()
{
    if(m_pat_list_sheet)
    {
        Widget wid = m_pat_list_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_pat_list_sheet;
        m_pat_list_sheet = NULL;
    }

    delete namespaceSelDlg; // sbadalya 152607 05-12-2015

    if(_path_selection_dialog)
    {
        delete _path_selection_dialog;
        _path_selection_dialog = NULL;
    }

    if(_recompile_all_dialog)
    {
        delete _recompile_all_dialog;
        _recompile_all_dialog = NULL;
    }

    if(_mark_all_dialog)
    {
        delete _mark_all_dialog;
        _mark_all_dialog = NULL;
    }
}

void PatListEditor::TitleBarPressEvents( Widget widget, XtPointer client, XtPointer data )
{
    PatListEditor *pEditor = (PatListEditor *) client;
    XEvent *event = (XEvent *) data;

    if(pEditor == NULL || event == NULL || widget == NULL) return; // not in context

    switch( event->type )
    {
        case ButtonPress:
            if ( event->xbutton.button == 1 )
            {
                if(pEditor->HasCloseService())
                {
                    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
                    pEditor->GetCloseArea(from_x,  from_y,  to_x, to_y);
                    if(is_inside(from_x, from_y, to_x, to_y, event->xbutton.x, event->xbutton.y))
                    {
                        // fprintf( stderr, "ButtonPress inside our close box\n");
                        TR_DEBUG0(SPEC_TOOL,BIT_15 ,0, "ButtonPress inside our close box");
                        pEditor->ShowOutputWindow(false);
                    }
                }
            }
            break;

        default :
            break;
    }
}

void PatListEditor::pattern_control_cb(Widget w, XtPointer client_data, XtPointer)
{
    PatListEditor * editor = (PatListEditor*)client_data;
    if(editor)
    {
        editor->DoAction(w);
    }
}

void PatListEditor::txt_menu_cb( Widget, XtPointer client_data, XtPointer )
{
    PatListEditor *pEditor = (PatListEditor *)psetToolApp->GetActiveEditor();
    if(pEditor == NULL) { return; }

    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting

    switch(item_no)
    {
        case 0: // cut
            edit_cut_cb(NULL, NULL, NULL);
            break;
        case 1: // copy
            edit_copy_cb(NULL, NULL, NULL);
            break;
        case 2: // paste
            edit_paste_cb(NULL, NULL, NULL);
            break;
        case 4: // search
            pEditor->ShowSearchDialog();
            break;
        case 5: // clear
            XmTextSetString(pEditor->_output_text, (char*)"");
            break;
        default:
            break;
    }
}


Widget PatListEditor::createTxtWidgetsPopup(Widget parent_widget, const char *pMenuName, bool bOutput)
{
    Widget button;
    Cardinal ac = 0;
    Arg args[2];
    int size = bOutput ? 6 : 3;
    std::string str_button_name;
    XmString label;

    Widget popup_widget = XmCreatePopupMenu ( parent_widget, (String)pMenuName, NULL, 0 );

    for(int index = 0; index < size; ++index)
    {
        if(index == 3) // separator
        {
            ac = 0;
            button = XmCreateSeparator ( popup_widget, (char*)str_menu_names[index].c_str(), args, ac );
            XtManageChild (button);

            continue;
        }

        ac = 0;
        label = XmStringCreateLocalized((char*)str_menu_names[index].c_str() );
        XtSetArg(args[ac], XmNlabelString, label); ac++;
        str_button_name = str_menu_names[index] + "_button";
        button = XmCreatePushButton ( popup_widget, (char *)str_button_name.c_str(), args, ac );
        XtAddCallback(button, XmNactivateCallback, txt_menu_cb, reinterpret_cast<XtPointer>(index));
        XtManageChild (button);
        XmStringFree(label);
    }

    return popup_widget;
}

void PatListEditor::DoAction(Widget w)
{
    // sbadalya 152607 05-12-2015
    if (w == namespaceButton)
    {
        ShowNamespaceFinder();
    }
    else if (w == _namespace_txt) {
        PSetupNamespaceChange();
    }
    else if (w == _default_source_path_txt) {
        PSetupDefSourcePathChange();
    }
    else if (w == _default_binary_path_txt) {
        PSetupDefBinaryPathChange();
    }
    else if (w == _default_source_path_btn || w == _default_binary_path_btn)
    {
        if(_path_selection_dialog == NULL)
        {
            _path_selection_dialog = CreateFileSelectionDialog(_editorWid, (XtCallbackProc)paths_select_ok_cb, (XtPointer) this);
        }

        EW_Context * cxt = GetContext();
        EVO_PatSetup * psetup = NULL;

        SharedMemory::lock shmLock;
        if(cxt)
        {
            psetup = GetPSetupObject(cxt);
        }

        XmString title;
        const char *pPath = NULL;
        if(w == _default_source_path_btn)
        {
            if(psetup)
            {
                pPath = psetup->GetDefaultSourcePath();
            }

            title = XmStringCreateLocalized((char*)SELECT_SOURCE_PATH_DLG_TITLE);
        }
        else
        {
            if(psetup)
            {
                pPath = psetup->GetDefaultBinaryPath();
            }

            title = XmStringCreateLocalized((char*)SELECT_BINARY_PATH_DLG_TITLE);
        }

        if(pPath)
        {
            XmString folder = XmStringCreateLocalized((char*)pPath);
            XtVaSetValues(_path_selection_dialog, XmNdirectory, folder, NULL);
            XmStringFree(folder);
        }

        XtVaSetValues(_path_selection_dialog, XmNdialogTitle, title, NULL );
        XmListDeselectAllItems(XtNameToWidget(_path_selection_dialog, "*DirList"));
        XtManageChild (_path_selection_dialog);
        XmStringFree(title);
    }
}

// sbadalya 152607 05-12-2015
void PatListEditor::ShowNamespaceFinder()
{
    if(namespaceSelDlg == NULL)
    {
        namespaceSelDlg = new ev_object_finder(_editorWid);
        namespaceSelDlg->SetCallback(XmNmapCallback, NamespaceFinderMapCb);
        namespaceSelDlg->SetApplicationData(this);
        namespaceSelDlg->SetSelectionPolicy(XmBROWSE_SELECT);
    }

    // init value
    char *namespaceTxt = XmTextGetString(_namespace_txt);

    namespaceSelDlg->Show(EV_NOTHING, NamespaceFinderDlgCb, "Namespaces", namespaceTxt ? namespaceTxt : (char *) "");

    if(namespaceTxt)
    {
        if(*namespaceTxt) // not empty
        {
            Widget listWidget = namespaceSelDlg->GetSelectionBoxChild(XmDIALOG_LIST);
            XmString initStr = XmStringCreateLocalized(namespaceTxt);
            if(initStr)
            {
                // select init value
                XmListSelectItem(listWidget, initStr, False);
                XmStringFree(initStr);
            }
        }

        XtFree(namespaceTxt);
    }
}

// sbadalya 152607 05-12-2015
void PatListEditor::NamespaceFinderMapCb(Widget, XtPointer clientData, XtPointer)
{
    ev_object_finder *objFinder = (ev_object_finder *) clientData;
    if(objFinder == NULL) { return; }

    Widget listWidget = objFinder->GetSelectionBoxChild(XmDIALOG_LIST);
    XmListDeleteAllItems(listWidget);

    SharedMemory::lock shmLock;
    std::vector<std::string> namespaceList = EVO_PatSetup::GetNamespaceList();
    for(std::vector<std::string>::iterator it = namespaceList.begin(); it != namespaceList.end(); ++it)
    {
        XmListAddItem(listWidget, XmStringCreateLocalized((char*)(*it).c_str()), 0);
    }
}

void PatListEditor::NamespaceFinderDlgCb(Widget, XtPointer client, XtPointer)
{
    ev_object_finder *objFinder = (ev_object_finder *) client;
    if(objFinder == NULL) { return; }

    PatListEditor *editor = (PatListEditor *) objFinder->GetApplicationData();
    if(editor == NULL) { return; }

    Widget textWidget = objFinder->GetSelectionBoxChild(XmDIALOG_TEXT);
    if(textWidget)
    {
        char *text = XmTextGetString(textWidget);
        if(text)
        {
            XmTextSetString(editor->_namespace_txt, text);
            editor->PSetupNamespaceChange();

            XtFree(text);
        }
    }
}

void PatListEditor::PSetupNamespaceChange()
{
    EW_Context * cxt = GetContext();
    EVO_PatSetup * psetup = NULL;

    SharedMemory::lock shmLock;

    if(cxt)
    {
        psetup = GetPSetupObject(cxt);
    }

    if(psetup == NULL)
    {
        return;
    }

    char* namespace_str = XmTextGetString(_namespace_txt);

    if(namespace_str)
    {
        psetup->SetNamespace(namespace_str);
        XtFree(namespace_str);
    }

    namespace_str = (char*)psetup->GetNamespace();

    if(namespace_str)
    {
        XmTextSetString( _namespace_txt, (char *)namespace_str );
    }
}

void PatListEditor::PSetupDefSourcePathChange()
{
    EW_Context * cxt = GetContext();
    EVO_PatSetup * psetup = NULL;

    SharedMemory::lock shmLock;

    if(cxt)
    {
        psetup = GetPSetupObject(cxt);
    }

    if(psetup == NULL)
    {
        return;
    }

    char* text = XmTextGetString(_default_source_path_txt);

    const char *got = psetup->GetDefaultSourcePath();
    if ( got == NULL && text && strlen(text) == 0 ) { return; }

    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    {   //have contents, current and new equal contents
        if (strcmp ( got, text ) == 0 ) {
            return; // just return, there is no change, do not tell the object.
        }
    }

    if(text)
    {
        psetup->SetDefaultSourcePath(text);
        XtFree(text);
    }

    text = (char*)psetup->GetDefaultSourcePath();

    if(text)
    {
        XmTextSetString( _default_source_path_txt, (char *)text );
    }

    FlushContents();
}

void PatListEditor::PSetupDefBinaryPathChange()
{
    EW_Context * cxt = GetContext();
    EVO_PatSetup * psetup = NULL;

    SharedMemory::lock shmLock;

    if(cxt)
    {
        psetup = GetPSetupObject(cxt);
    }

    if(psetup == NULL)
    {
        return;
    }

    char* text = XmTextGetString(_default_binary_path_txt);

    const char *got = psetup->GetDefaultBinaryPath();
    if ( got == NULL && text && strlen(text) == 0 ) { return; }

    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    {   //have contents, current and new equal contents
        if (strcmp ( got, text ) == 0 ) {
            return; // just return, there is no change, do not tell the object.
        }
    }

    if(text)
    {
        psetup->SetDefaultBinaryPath(text);
        XtFree(text);
    }

    text = (char*)psetup->GetDefaultBinaryPath();

    if(text)
    {
        XmTextSetString( _default_binary_path_txt, (char *)text );
    }

    FlushContents();
}

void PatListEditor::paths_select_ok_cb( Widget widget, XtPointer client_data,
                                        XmFileSelectionBoxCallbackStruct * selection )
{
    PatListEditor * editor = (PatListEditor*)client_data;

    if ( editor == NULL ) return;

    if ( editor->_path_selection_dialog ) {
        XtUnmanageChild ( editor->_path_selection_dialog );

        char *path = XmTextGetString(XtNameToWidget(editor->_path_selection_dialog, "*DirText"));

        if(path)
        {
            XmString title = NULL;
            XtVaGetValues ( editor->_path_selection_dialog, XmNdialogTitle, &title, NULL );
            if(title)
            {
                char *pchTitle;
                XmStringGetLtoR(title, XmSTRING_DEFAULT_CHARSET, &pchTitle);

                if(pchTitle)
                {
                    std::string str_path(path);

                    // convert to relative path
                    if(*path == '/')
                    {
                        EVO_PatSetup *psetup = GetPSetupObject(editor->GetContext());

                        if(psetup)
                        {
                            SharedMemory::lock shmLock;
                            str_path = psetup->ConvertAbsolutePathToRelativePath(str_path);
                        }
                    }

                    if(strcmp(pchTitle, SELECT_SOURCE_PATH_DLG_TITLE) == 0)
                    {
                        XmTextSetString(editor->_default_source_path_txt, (char *) str_path.c_str());
                        editor->PSetupDefSourcePathChange();
                    }
                    else
                    {
                        XmTextSetString(editor->_default_binary_path_txt, (char *) str_path.c_str());
                        editor->PSetupDefBinaryPathChange();
                    }

                    XtFree(pchTitle);
                }

                XmStringFree(title);
            }

            XtFree(path);
        }
    }
}

void PatListEditor::FlushContents(Boolean suppressRedraw)
{
    PatListSheet * sheet = (PatListSheet *)GetSheet();
    if(sheet == NULL) { return; }

    sheet->FlushContents(suppressRedraw);
}

void PatListEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);
    PatListSheet * sheet = (PatListSheet *)GetSheet();
    if(sheet == NULL) { return; }
    sheet->UpdateDisplay();
}

void PatListEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == EXPAND_ALL_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == COLLAPSE_ALL_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == RECOMPPAT_MENU_ID
            || value->_entry_id == RESYNCPAT_MENU_ID)
    {
        //value->_sensistive = True;
        PatListSheet * sheet = (PatListSheet *)GetSheet();
        if(sheet)
        {
            value->_sensistive = !sheet->IsRecompilingNow();
        }
    }
    else if(value->_entry_id == OUTPUT_DISPLAY_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == COPY_MENU_ID
            || value->_entry_id == CUT_MENU_ID
            || value->_entry_id == PASTE_MENU_ID
            || value->_entry_id == OUTLINE_COPY_MENU_ID
            || value->_entry_id == OUTLINE_CUT_MENU_ID
            || value->_entry_id == OUTLINE_PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
}

Boolean PatListEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    if(m_focused_widget)
    {
        if(m_focused_widget == spreadsheet)
        {
            PatListSheet * sheet = (PatListSheet *)GetSheet();
            if(sheet)
            {
                return sheet->IsAllowed(entry_id);
            }
        }
        else
        {
            Boolean bReadOnly = False;
            XtVaGetValues(m_focused_widget, XmNeditable, &bReadOnly, NULL);

            if(entry_id == PASTE_MENU_ID)
            {
                return bReadOnly;
            }

            char *pSelection = NULL;
            if(XmIsText(m_focused_widget))
            {
                pSelection = XmTextGetSelection(m_focused_widget);
            }
            else if(XmIsTextField(m_focused_widget))
            {
                pSelection = XmTextFieldGetSelection(m_focused_widget);
            }

            Boolean bSelection = !!pSelection;

            if(pSelection)
            {
                XtFree(pSelection);
            }

            if(entry_id == CUT_MENU_ID)
            {
                return bReadOnly && bSelection;
            }

            if(entry_id == COPY_MENU_ID)
            {
                return bSelection;
            }
        }
    }

    return False;
}

void PatListEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL) { return; }

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL) { return; }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL) { return; }

        PatListSheet * sheet = (PatListSheet *)GetSheet();
        if(sheet == NULL) { return; }

        ViewSheetAdapter * adapter = sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "PatListEditor::onToolbarSelect got event %d", entry_id);
            // fprintf(stderr, "PatListEditor::onToolbarSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;
            }
        }
    }
}

void PatListEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }

    if(namespaceSelDlg) namespaceSelDlg->Hide(); // sbadalya 152607 05-12-2015
    if(_recompile_all_dialog) XtUnmanageChild(_recompile_all_dialog);
    if(_mark_all_dialog) XtUnmanageChild(_mark_all_dialog);
    if(searchBox) XtUnmanageChild(searchBox);
}

void PatListEditor::DisableDialogs(Boolean enable)
{
    if(searchBox)
    {
        Widget wid = XmSelectionBoxGetChild ( searchBox, XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        if (highlightButton && XtIsManaged(highlightButton))
        {
            XtSetSensitive(highlightButton, enable);
        }
    }

    // sbadalya 152607 05-12-2015
    if(namespaceSelDlg)
    {
        Widget wid = namespaceSelDlg->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }

    if(_path_selection_dialog)
    {
        Widget wid = XmSelectionBoxGetChild ( _path_selection_dialog, XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }

    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }
}

void PatListEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) { return; }

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL) { return; }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL) { return; }

        PatListSheet * sheet = (PatListSheet *)GetSheet();
        if(sheet == NULL) { return; }

        ViewSheetAdapter * adapter = sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( SPEC_TOOL, BIT_10, 0, "PatListEditor::onMenuSelect got event %d", entry_id);
            //  fprintf(stderr, "PatListEditor::onMenuSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;
            }
        }
    }
}

void PatListEditor::ShowContents(Boolean suppressUpdates)
{
    PatListSheet * sheet = (PatListSheet *)GetSheet();

    if(sheet)
    {
        if(!suppressUpdates)
        {
            sheet->UpdateDisplay();
            sheet->FlushContents();
        }
    }

    EW_Context * cxt = GetContext();
    EVO_PatSetup * psetup = NULL;

    SharedMemory::lock shmLock;

    if(cxt)
    {
        psetup = GetPSetupObject(cxt);
    }

    if(psetup == NULL)
    {
        return;
    }

    const char* namespace_str = psetup->GetNamespace();
    if(_namespace_txt)
    {
        XmTextSetString(_namespace_txt,
                        namespace_str ? (char *)namespace_str : (char *)"");
    }

    const char* def_source_path = psetup->GetDefaultSourcePath();
    if(_default_source_path_txt)
    {
        XmTextSetString(_default_source_path_txt,
                        def_source_path ? (char *)def_source_path : (char *)"");
    }
    const char* def_binary_path = psetup->GetDefaultBinaryPath();
    if(_default_binary_path_txt)
    {
        XmTextSetString( _default_binary_path_txt,
                         def_binary_path ? (char *)def_binary_path : (char *)"");
    }
}

void PatListEditor::invokeRecompileDlg()
{
    if(_recompile_all_dialog == NULL)
    {
        Arg args[10];
        Cardinal ac = 0;

        XmString title_str = XmStringCreateLocalized ((char*)"Warning");
        XtSetArg(args[ac], XmNdialogTitle, title_str); ac++;

        XmString warning_str = XmStringCreateLocalized((char*)"Any incremental changes "
                                                       "made since last pattern load will be lost.\n"
                                                       "Depending on the number of Patterns "
                                                       "this operation may take some time.");
        XtSetArg(args[ac], XmNmessageString, warning_str); ac++;

        XtSetArg(args[ac], XmNautoUnmanage, FALSE); ac++;

        _recompile_all_dialog = XmCreateWarningDialog(_editorWid, (char*)"recompile_warning", args, ac);

        XmStringFree(title_str);
        XmStringFree(warning_str);

        XmString btn1 = XmStringCreateLocalized ((char*)"Force Recompile"),
                 btn2 = XmStringCreateLocalized ((char*)"Recompile As Needed"),
                 btn3 = XmStringCreateLocalized ((char*)"Cancel");

        XtVaSetValues (_recompile_all_dialog, XmNokLabelString, btn1,
                       XmNcancelLabelString, btn2, XmNhelpLabelString, btn3, NULL);
        XmStringFree(btn1); XmStringFree(btn2); XmStringFree(btn3);

        XtAddCallback(_recompile_all_dialog, XmNokCallback, force_recompile, (XtPointer)this);
        XtAddCallback(_recompile_all_dialog, XmNcancelCallback, recompile_as_needed, (XtPointer)this);
        XtAddCallback(_recompile_all_dialog, XmNhelpCallback, dlg_hide_cb, (XtPointer)_recompile_all_dialog);
    }
    XtManageChild(_recompile_all_dialog);

    ShowOutputWindow();
}

void PatListEditor::invokeMarkForReloadDlg()
{
    if(_mark_all_dialog == NULL)
    {
        Arg args[10];
        Cardinal ac = 0;

        XmString title_str = XmStringCreateLocalized ((char*)"Warning");
        XtSetArg(args[ac], XmNdialogTitle, title_str); ac++;

        XmString warning_str = XmStringCreateLocalized((char*)"Any incremental changes "
                                                       "made since last pattern load will be"
                                                       " lost.");
        XtSetArg(args[ac], XmNmessageString, warning_str); ac++;

        XtSetArg(args[ac], XmNautoUnmanage, FALSE); ac++;

        _mark_all_dialog = XmCreateWarningDialog(_editorWid, (char*)"mark_for_reload_warning", args, ac);

        XmStringFree(title_str);
        XmStringFree(warning_str);

        XmString btn1 =
                  // SPR 158743
                  //XmStringCreateLocalized ((char*)"Force Reload"),
                 //btn2 = XmStringCreateLocalized ((char*)"Reload As Needed"),
                 XmStringCreateLocalized ((char*)"Force Revert"),
                 btn2 = XmStringCreateLocalized ((char*)"Revert As Needed"),

                 btn3 = XmStringCreateLocalized ((char*)"Cancel");

        XtVaSetValues (_mark_all_dialog, XmNokLabelString, btn1,
                       XmNcancelLabelString, btn2, XmNhelpLabelString, btn3, NULL);
        XmStringFree(btn1); XmStringFree(btn2); XmStringFree(btn3);

        XtAddCallback(_mark_all_dialog, XmNokCallback, force_mark, (XtPointer)this);
        XtAddCallback(_mark_all_dialog, XmNcancelCallback, mark_as_needed, (XtPointer)this);
        XtAddCallback(_mark_all_dialog, XmNhelpCallback, dlg_hide_cb, (XtPointer)_mark_all_dialog);
    }
    XtManageChild(_mark_all_dialog);

    ShowOutputWindow();
}

void PatListEditor::force_recompile( Widget, XtPointer client_data, XtPointer )
{
    PatListEditor * editor = (PatListEditor*)client_data;

    if ( editor == NULL ) { return; }

    editor->ShowOutputWindow();

    if(editor->m_pat_list_sheet)
    {
        psetToolApp->SetWatchCursor(True);
        editor->m_pat_list_sheet->RecompilePattern(true, true);
        psetToolApp->SetWatchCursor(False);
    }

    if ( editor->_recompile_all_dialog )
    {
        XtUnmanageChild ( editor->_recompile_all_dialog );
    }
}

void PatListEditor::recompile_as_needed( Widget, XtPointer client_data, XtPointer )
{
    PatListEditor * editor = (PatListEditor*)client_data;

    if ( editor == NULL ) { return; }

    editor->ShowOutputWindow();

    if(editor->m_pat_list_sheet)
    {
        psetToolApp->SetWatchCursor(True);
        editor->m_pat_list_sheet->RecompilePattern(true);
        psetToolApp->SetWatchCursor(False);
    }

    if ( editor->_recompile_all_dialog )
    {
        XtUnmanageChild ( editor->_recompile_all_dialog );
    }
}

void PatListEditor::force_mark( Widget, XtPointer client_data, XtPointer )
{
    PatListEditor * editor = (PatListEditor*)client_data;

    if ( editor == NULL ) { return; }

    //editor->ShowOutputWindow();

    if(editor->m_pat_list_sheet)
    {
        psetToolApp->SetWatchCursor(True);
        editor->m_pat_list_sheet->MarkForReloadPattern(true, true);
        psetToolApp->SetWatchCursor(False);
    }

    if ( editor->_mark_all_dialog )
    {
        XtUnmanageChild ( editor->_mark_all_dialog );
    }
}

void PatListEditor::mark_as_needed( Widget, XtPointer client_data, XtPointer )
{
    PatListEditor * editor = (PatListEditor*)client_data;

    if ( editor == NULL ) { return; }

    //editor->ShowOutputWindow();

    if(editor->m_pat_list_sheet)
    {
        psetToolApp->SetWatchCursor(True);
        editor->m_pat_list_sheet->MarkForReloadPattern(true);
        psetToolApp->SetWatchCursor(False);
    }

    if ( editor->_mark_all_dialog )
    {
        XtUnmanageChild ( editor->_mark_all_dialog );
    }
}

void PatListEditor::ShowOutputWindow(bool bShow)
{
    if(m_pane_manager)
    {
        PSetupToolApp *pApp = (PSetupToolApp *)GetApplication();
        if(pApp)
        {
            PatListViewData *pView = (PatListViewData *)pApp->GetViewData(EW_PATTERN_LIST_EDITOR, NULL);
            if(pView)
            {
                if(!bShow)
                {
                    // save position if bShow == false
                    pView->SetSashPosition(m_pane_manager->get_pane_percentage(PLIST_SHEET_SIDE));

                    // hide search dialog
                    if(searchBox && XtIsManaged(searchBox))
                    {
                        XtUnmanageChild(searchBox);
                    }
                }

                // BSB. we can use pView->GetSashPosition() instead of DEFAULT_PLIST_PERCENTAGE (???)
                m_pane_manager->set_pane_percentage(PLIST_SHEET_SIDE, bShow ? DEFAULT_PLIST_PERCENTAGE : 100);

                PSetupToolApp *pApp = (PSetupToolApp *) GetApplication();
                if(pApp)
                {
                    EW_MotifMenubarManager *pMenubarManager =
                        (EW_MotifMenubarManager*) pApp->GetMenubarManager();
                    if(pMenubarManager)
                    {
                        pMenubarManager->SetEntry(EW_VIEW_BAR, (EW_ENTRY_ID)OUTPUT_DISPLAY_MENU_ID, True, bShow);
                    }
                }
            }
        }
    }
}

void PatListEditor::ShowSearchDialog()
{
    if(!XtIsRealized(searchBox))
    {
        if(highlightButton) XtAddCallback (highlightButton, XmNvalueChangedCallback, search_cb, (XtPointer)highlightButton);
        if(caseSensitiveButton) XtAddCallback (caseSensitiveButton, XmNvalueChangedCallback, case_sensitive_cb, (XtPointer)NULL);

        XtAddCallback (searchBox, XmNokCallback, search_cb, NULL); // find next
        XtAddCallback (searchBox, XmNcancelCallback, dlg_hide_cb, (XtPointer)searchBox);

        Widget textw = XmSelectionBoxGetChild( searchBox, XmDIALOG_TEXT);
        if ( textw )
        {
            XtAddCallback ( textw, XmNvalueChangedCallback, (XtCallbackProc)search_string_changed_cb, NULL );
        }

        //Widget parentWidget = XtParent(searchBox);
        //if (parentWidget)
        //{
        //    // only horizontal sizing with min width
        //    XtVaSetValues(parentWidget,
        //                  XmNminWidth, 282,
        //                  XmNbaseWidth, 0,
        //                  XmNminHeight, 172,
        //                  XmNmaxHeight, 172,
        //                  XmNbaseHeight, 0,
        //                  NULL);
        //}
    }

    searchBox_SetButtonsSensitive();
    XtManageChild(searchBox);
}

void PatListEditor::AddMsgToOutputWindow(const std::string &msg)
{
    if(_output_text != NULL && !msg.empty())
    {
        // XmTextGetMaxLength should be used ?
        XmTextPosition pos = XmTextGetLastPosition(_output_text);
        if((pos + msg.length()) > MAX_CHARS_IN_OUTPUT_TXT)
        {
            int remCnt = pos + msg.length() - MAX_CHARS_IN_OUTPUT_TXT;
            // we have overflow
            // cut from beginning
            XmTextReplace(_output_text, 0, remCnt, (char *) "");
            pos = XmTextGetLastPosition(_output_text);
        }

        XmTextInsert(_output_text, pos, (char *) msg.c_str());
        XmTextSetCursorPosition(_output_text, XmTextGetLastPosition(_output_text));
    }
}

// The search string in the Search dialog changed.
void PatListEditor::search_string_changed_cb(Widget, XtPointer, XtPointer)
{
    if(highlightButton && XmToggleButtonGetState(highlightButton))
    {
        XmToggleButtonSetState(highlightButton, False, True); // clear highlighted string
        XmToggleButtonSetState(highlightButton, True, True);  // highlight new sttring
    }

    searchBox_SetButtonsSensitive();
}

// check and set correct value
// if search string is empty - disable buttons, else - enable.
// 1. OK_Button
// 2. HighlightButton
void PatListEditor::searchBox_SetButtonsSensitive()
{
    if(searchBox)
    {
        Widget textw = XmSelectionBoxGetChild( searchBox, XmDIALOG_TEXT);
        if(textw)
        {
            bool bEnable = false;

            if(textw)
            {
                char *pText = XmTextFieldGetString( textw );
                if(pText)
                {
                    bEnable = (pText[0] != '\0');
                    XtFree ( pText );
                }
            }

            Widget ok_button = XmSelectionBoxGetChild( searchBox, XmDIALOG_OK_BUTTON );
            if(ok_button)
            {
                XtSetSensitive(ok_button, bEnable);
            }

            if(highlightButton)
            {
                XtSetSensitive(highlightButton, bEnable);
            }
        }
    }
}

void PatListEditor::search_cb(Widget w, XtPointer client_data, XtPointer call_data)
{
    PatListEditor *pEditor = (PatListEditor *)psetToolApp->GetActiveEditor();
    if (pEditor == NULL || searchBox == NULL) { return; }

    int reason;
    if(client_data == NULL)
    {
        reason = SEARCH_FIND_NEXT;
    }
    else
    {
        XmToggleButtonCallbackStruct *cbs = (XmToggleButtonCallbackStruct *) call_data;
        if(cbs == NULL) { return; }
        reason = cbs->set ? SEARCH_HIGHLIGHT : SEARCH_CLEAR;
    }

    XmTextPosition pos = 0;

    if (reason == SEARCH_CLEAR) {
        pos = XmTextGetLastPosition (pEditor->_output_text);
        XmTextSetHighlight (pEditor->_output_text, 0, pos, XmHIGHLIGHT_NORMAL);
        psetToolApp->UpdateStatus("");
        return;
    }

    Boolean case_sensitive = caseSensitiveButton ? XmToggleButtonGetState(caseSensitiveButton) : False;
    XmTextDirection direction = (reverseButton && XmToggleButtonGetState(reverseButton)) ? XmTEXT_BACKWARD : XmTEXT_FORWARD;

    char *pSearch = NULL;
    XmString search_str = NULL;
    XtVaGetValues(searchBox, XmNtextString, &search_str, NULL);
    if(search_str)
    {
        XmStringGetLtoR(search_str, XmSTRING_DEFAULT_CHARSET, &pSearch);
    }

    if (pSearch == NULL || *pSearch == '\0') {
        psetToolApp->AlertStatus ("Specify a search string.");
        XmStringFree (search_str);
        return;
    }

    Boolean found = False;
    int search_len = strlen (pSearch);
    int nfound = 0;

    if (reason == SEARCH_FIND_NEXT)
    {
        pos = XmTextGetCursorPosition(pEditor->_output_text) + (direction == XmTEXT_FORWARD ? 1 : -1);
        found = PSTextFindString (pEditor->_output_text, pos, pSearch, direction, case_sensitive, &pos);
        if (!found)
        {
            found = PSTextFindString(pEditor->_output_text, (direction == XmTEXT_FORWARD ? 0 : XmTextGetLastPosition(pEditor->_output_text)),
                                     pSearch, direction, case_sensitive, &pos);
        }
        if (found)
        {
            nfound++;
        }
    }
    else
    {
        // reason == SEARCH_HIGHLIGHT
        do
        {
            found = PSTextFindString (pEditor->_output_text, pos, pSearch, XmTEXT_FORWARD, case_sensitive, &pos);
            if (found)
            {
                nfound++;
                XmTextSetHighlight (pEditor->_output_text, pos, pos + search_len, XmHIGHLIGHT_SELECTED);
                pos++;
            }
        }
        while (found);
    }

    if (nfound == 0)
    {
        psetToolApp->AlertStatus ("String not found.");
    }
    else
    {
        char buf[256] = { 0 };

        switch (reason)
        {
            case SEARCH_FIND_NEXT :
                sprintf (buf, "String found at position %ld.", pos);
                XmTextSetInsertionPosition (pEditor->_output_text, pos);
                break;
            case SEARCH_HIGHLIGHT :
                sprintf (buf, "Found %d occurrences.", nfound);
                break;
        }
        psetToolApp->UpdateStatus(buf);
    }

    XmStringFree (search_str);
}

void PatListEditor::case_sensitive_cb(Widget w, XtPointer client_data, XtPointer call_data)
{
    XmToggleButtonCallbackStruct *cbs = (XmToggleButtonCallbackStruct *) call_data;
    if(cbs == NULL) { return; }

    if(highlightButton && XmToggleButtonGetState(highlightButton))
    {
        XmToggleButtonSetState(highlightButton, False, True); // clear highlighted string
        XmToggleButtonSetState(highlightButton, True, True);  // highlight with case sensitive
    }
}


//******************************************************************************
//
//     P A T L I S T    B U I L D E R
//
//******************************************************************************
EW_Editor * patListBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget)toolkit_data;
    // allows the PatListEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if (parent && context && context->m_editor_type == EW_PATTERN_LIST_EDITOR && molo && gcm)
    {
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) { return NULL; }

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL) { return NULL; }

        PatListEditor * ed = new PatListEditor(molo,parent, context, gcm);
        if(ed == NULL) { return NULL; }

        PatListSheet * sheet = (PatListSheet *)ed->GetSheet();
        if(sheet == NULL) { return NULL; }

        sheet->SetUndoList(appTool->GetUndoList());
        sheet->UpdateDisplay();
        sheet->FlushContents();

        ed->ShowContents();

        menuManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)ed));

        EW_ToolbarManager * toolbarManager =appTool->GetToolbarManager();
        if(toolbarManager)
        {
            toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)ed));
        }

        return ed;
    }

    return NULL;
}

PatListViewData::PatListViewData(PSetupToolApp * app)
: TreeEditorViewData(app), m_sash_position(DEFAULT_PLIST_PERCENTAGE)
{
    ClearView();
}

PatListViewData::~PatListViewData()
{
}

void PatListViewData::clearView()
{
    m_sash_position = DEFAULT_PLIST_PERCENTAGE;
}

/// helper function to get the pattern setup name from the tree
const char * PatListViewData::GetContextName()
{
    const EW_Context* cxt = GetRootContext();
    if(cxt){return cxt->m_name;}
    return NULL;
}

EW_Context * PatListViewData::MakeEditorContext()
{
    return new PatListRowContext(GetContextName(), this);
}

void PatListViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_PATTERN_LIST_EDITOR){return;}
    PatListEditor * patListEd = (PatListEditor*)ed;

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 6;

    if(patListEd)
    {
        Widget vsb = patListEd->GetVSB();
        if(vsb)
        {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
            if(m_vsb) ++m_vsb;
        }
        Widget hsb = patListEd->GetHSB();
        if(hsb)
        {
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

        EditorSheet * sheet = patListEd->GetSheet();
        if(sheet)
        {
            sheet->EntryCell(m_current_entry_row, m_current_entry_col);
            m_num_sheet_rows = sheet->NRows();
            if(m_row_heights)
            {
                delete [] m_row_heights;
                m_row_heights = NULL;
            }
            if(m_num_sheet_rows > 0)
            {
                m_row_heights = new int[m_num_sheet_rows + 1];
                memset(m_row_heights, 0, sizeof(int)* m_num_sheet_rows);
                sheet->GetRowHeights(m_row_heights);
            }
            m_num_sheet_cols = sheet->NCols();
            if(m_col_widths)
            {
                delete [] m_col_widths;
                m_col_widths = NULL;
            }

            // we have to wait for the context to be loaded before
            // we can best guess
            if(m_num_sheet_cols > 0 && !NeedsApply())
            {
                m_col_widths = new int[m_num_sheet_cols + 1];
                memset(m_col_widths, 0, sizeof(int)* m_num_sheet_cols);
                sheet->GetColWidths(m_col_widths);
            }
        }

#if 0
        evm_pane_manager *pane = patListEd->GetPaneManager();
        if(pane) m_sash_position = pane->get_pane_percentage(PLIST_SHEET_SIDE);
#endif
    }
}

void PatListViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_PATTERN_LIST_EDITOR){return;}
    PatListEditor * patListEd = (PatListEditor*)ed;

    patListEd->ShowContents();

    PatListSheet * sheet = (PatListSheet*)patListEd->GetSheet();
    if(sheet == NULL){ return; }

    // there is a sequencing hidden in here. If you restore the scrollbars
    // before restoring the current entry cell, then you end up loosing their
    // settings when you finally do restore the current entry cell. So restore
    // the entry cell first.
    if(m_current_entry_row != -1 && m_current_entry_col != -1)
    {
        //sheet->ChangeEntryCell(m_current_entry_row, m_current_entry_col);
    }

    if(m_num_sheet_rows == sheet->NRows() && m_num_sheet_rows > 0  && m_row_heights != NULL)
    {
        sheet->SetRowHeights(m_row_heights, True, 0, m_num_sheet_rows-1, False, True);
    }

    if(!NeedsApply() && m_col_widths  && m_num_sheet_cols == sheet->NCols() && m_num_sheet_cols > 0 )
    {
        if (m_col_widths != NULL)
        {
            sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
        }
    }
    else
    {
        sheet->SetBestGuessColWidths();
        SetNeedsApply(False);

        // clear this out since we didn't use it.
        if (m_col_widths != NULL)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }
    }

    if(m_vsb >= 0)
    {
        if(m_num_sheet_rows != sheet->NRows()) m_vsb = 0; // by default
        sheet->ScrollVertically(m_vsb);
    }
    if(m_hsb >= 0)
    {
        if(m_num_sheet_cols != sheet->NCols()) m_hsb = 0; // by default
        sheet->ScrollHorizontally(m_hsb);
    }
#if 0
    evm_pane_manager *pane = patListEd->GetPaneManager();
    if (pane)
    {
        static bool first_time = true;
        if (first_time) { // 119130 05-16-2008 AE - don't reset sash after every load!
            first_time = false;
            pane->set_pane_percentage(PLIST_SHEET_SIDE, m_sash_position);
        }
    }
#endif
}

void PatListViewData::defolder(tree_node *parent, EVO_PatSetup *psetup)
{
    // PatternListContext
    if(psetup && parent && m_context_datasource)
    {
        SharedMemory::lock shmLock;

        int  num_main_rows = psetup->GetNumPatternListRows();
        for(int main_row = 0; main_row < num_main_rows; main_row++)
        {
            if (psetup->PatternListRowHasExpressions(main_row))
            {
                int num_sub_rows = psetup->GetNumPatternListSubRows(main_row);

                tree_node * main_node = m_context_datasource->create_node ( TF_TREE_FOLDER,
                                        (void*)new PatListRowContext(psetup->GetName(), this,
                                                                     psetup->GetPatternListRowObjectName(main_row),
                                                                     main_row) );
                m_context_datasource->into_folder_last( main_node, parent );

                for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
                {
                    tree_node * sub_node = m_context_datasource->create_node ( TF_TREE_FILE,
                                             (void*)new PatListRowContext(psetup->GetName(),  this,
                                                                          psetup->GetPatternListRowObjectName(main_row), // BSB. ""
                                                                          main_row, sub_row) );
                    m_context_datasource->into_folder_last( sub_node, main_node );
                }
            }
            else
            {
                tree_node * main_node = m_context_datasource->create_node ( TF_TREE_FILE,
                                         (void*)new PatListRowContext(psetup->GetName(),  this,
                                                                      psetup->GetPatternListRowObjectName(main_row),
                                                                      main_row) );

                m_context_datasource->into_folder_last( main_node, parent );
            }
        }
     }
}

const EW_Context * PatListViewData::GetRootContext()
{
    if(m_context_datasource)
    {
        // the root is create directly by the tree house so it is really a tree_node
        tree_node * cxt_node =  m_context_datasource->get_root_node();
        if(cxt_node){return (const EW_Context*)cxt_node->get_data();}
    }

    return NULL;
}

void PatListViewData::ReLoadViewData(const char *)
{
    EVO_PatSetup * psetup = NULL;
    const char * name = GetContextName();
    if(name)
    {
        psetup = (EVO_PatSetup*)TR_FindSymbol(name, EV_PAT_SETUP);
    }

    ReBuildViewData(psetup);
}

// we'll create a brand new house and load the object into that.
// when we've got the new house, we'll compare to the old house's visible list and open/close
// folders based on that.
void PatListViewData::ReBuildViewData(EVO_PatSetup * psetup)
{
    context_tree_house * new_datasource = new context_tree_house();
    new_datasource->rebuild_visible(); // unravel threads.
    new_datasource->close_all_folders();

    // replace the current tree house with a new one
    context_tree_house *  old_datasource = GetDataSource();
    SetDataSource(new_datasource);
    new_datasource->Zap();

    SharedMemory::lock shmLock;
    if(psetup)
    {
        const char * name = psetup->GetName()?psetup->GetName():"";
        tree_node * parent = new_datasource->create_root (name);

        // we need this when the list is empty... other wise we don't know what the view
        // context is.
        parent->set_data((void*)new PatListRowContext(name, this));

        if(psetup)
        {
            defolder(parent, psetup);
        }
    }
    if(old_datasource == NULL)
    {
        // this is the default
        new_datasource->close_all_folders();
        // make sure our object is opened it also does the rebuild
        OpenFolder(1);
    }
    else
    {
        // set it to s a known state
        new_datasource->close_all_folders();
        OpenFolder(1);

        int old_num = old_datasource->num_folders();
        int new_num = new_datasource->num_folders(); // how many folders are in internal cache

        if (old_num > 0 && new_num > 0)
        {
            for(int ii = 0; ii < new_num ; ii++)
            {
                tree_node * new_folder = new_datasource->get_folder_node( ii ); // returns a folder from internal cache
                if(new_folder)
                {
                    PatListRowContext * cxt = (PatListRowContext*)new_folder->get_data();
                    if(cxt  == NULL) { continue; }
                    const char * new_patRowStr = cxt->GetPatternRowStr();
                    if(new_patRowStr == NULL) { continue; }

                    for(int jj = 0; jj < old_num; jj++)
                    {
                        tree_node * old_folder = old_datasource->get_folder_node( jj ); // returns a folder from internal cache
                        if(old_folder)
                        {
                            PatListRowContext * old_cxt = (PatListRowContext*)old_folder->get_data();
                            if(old_cxt == NULL) { continue; }

                            const char * old_patRowStr = old_cxt->GetPatternRowStr();
                            if(old_patRowStr == NULL) { continue; }

                            if( strcmp(new_patRowStr,old_patRowStr) == 0)
                            {
                                new_folder->set_state(old_folder->get_state());
                                break; // done w/ this pattern row
                            }
                        }
                    }
                }
            }
        }

        new_datasource->rebuild_visible();

        delete old_datasource;
        old_datasource = NULL;
    }
}

// this is the application's browser data source. So we update the
// data and then tell the browser
void PatListViewData::ContextChanged(const EW_Context * cxt)
{
    // create a node for our top object... is it a psetup or timeset
    EVO_PatSetup * psetup = NULL;
    if(cxt){ psetup = GetPSetupObject(cxt);}
    ReBuildViewData(psetup);
}


/**********************************************************
* *
* *
* *               P A T  L I S T   R O W    C O N T E X T
* *
* *
**********************************************************/
// this designates the row context for the pattern List and provides the mapping of
// sheet rows to pattern list rows so when we toggle the tree we know.
PatListRowContext::PatListRowContext(const char * name, PatListViewData* sharedPatListView,
                                     const char * pattern_row_str, int main_row, int sub_row)
: TreeRowContext(name, EV_PAT_SETUP, EW_PATTERN_LIST_EDITOR, main_row, sub_row),
    _sharedPatListView(sharedPatListView),m_pattern_row_str(NULL)
{
    m_pattern_row_str = SHStrDup(pattern_row_str);
}

PatListRowContext::~PatListRowContext()
{
    if (m_pattern_row_str)
    {
        delete [] m_pattern_row_str;
        m_pattern_row_str = NULL;
    }
}


//******************************************************************************
//
//     PatListXmlParser
//
//******************************************************************************
PatListXmlParser::PatListXmlParser(PatListSheet *sheet )
  : PSetXMLEvtHandler(sheet),
    m_isa(False),
    m_isInherited(false),
    m_pattern_string(NULL)
{
}

PatListXmlParser::~PatListXmlParser()
{
  _sheet = NULL;
  if(m_pattern_string)
  {
      delete [] m_pattern_string;
      m_pattern_string = NULL;
  }
}

/**
    @param name  element tag name
    @param attrs  element attrbutes
*/
void PatListXmlParser::OnStartElement(const XML_Char* name, const XML_Char** )
{
    if(!m_keep_going)
    {
        return;
    }

    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }

    SetElement ( name ); // capture name


    if ( m_element.compare ( "Rows" ) ==  0 )
    {
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )
    {
        m_sub_row = -1;
        m_isa = False;
        m_isInherited = false;

        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "Pattern" ) ==  0 )
    {
        m_sub_row = -1;
        if(m_pattern_string)
        {
            delete [] m_pattern_string;
            m_pattern_string = NULL;
        }
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
        m_sub_row++;
        m_sheet_row++;
    }
    else if ( m_element.compare ( "ISA" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "IsInherited" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Field" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Toggle" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "FileName" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "SourcePath" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "BinaryPath" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
    }
    else if ( m_element.compare("Index") == 0 )
    {
    }
    else if ( m_element.compare("Sub_FileName") == 0 )
    {
    }
    else if ( m_element.compare("Sub_SourcePath") == 0 )
    {
    }
    else if ( m_element.compare("Sub_BinaryPath") == 0 )
    {
    }
}

/**
    @param name  element tag name
 */
void PatListXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;
    if(!m_keep_going)
    {
        return;
    }
    if ( m_element.compare ( "MainRow" ) ==  0 )
    {
        m_sub_row = -1;
        if (m_main_row >= 0) m_main_row++;
        nextElement = "Rows";

        // prepare for the next main row
        PatListSheet * plsheet = (PatListSheet*)_sheet;
        if (m_mode == 1) plsheet->MoveCursorDown(); // advance the selection for pastes only

    }
    else if ( m_element.compare ( "Mode" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Pattern" ) ==  0 )
    {
        nextElement = "MainRow";

        if(m_pattern_string == NULL)
        {
            // then we need to zap the row
            PatListSheet* pSheet = (PatListSheet*)_sheet;
            //pSheet->AddAsInherited(m_isInherited); // no need for delete
            m_keep_going = pSheet->SetPattern(m_sheet_row, m_main_row, m_sub_row, "", m_group_id, m_label);
        }
    }
    else if (m_element.compare("ISA") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("IsInherited") == 0)
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "Toggle" ) ==  0 )
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "FileName" ) ==  0 )
    {
         nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SourcePath" ) ==  0 )
    {
         nextElement = "MainRow";
    }
    else if ( m_element.compare ( "BinaryPath" ) ==  0 )
    {
         nextElement = "MainRow";
    }
    else if ( m_element.compare ( "Sub_FileName" ) ==  0 )
    {
        nextElement = "SubRow";
    }
    else if ( m_element.compare ( "Sub_SourcePath" ) ==  0 )
    {
        nextElement = "SubRow";
    }
    else if ( m_element.compare ( "Sub_BinaryPath" ) ==  0 )
    {
        nextElement = "SubRow";
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
        nextElement = "MainRow";
    }

    SetElement (nextElement); // clear the element name
}

/**
    @param data  element data buffer, it will be a potentially a big
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data

    And note, it will need white space removed.
*/
void PatListXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *tbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
  strncpy (tbuff, data, len); // capture the data


  removeWhiteSpace (tbuff); // remove what we dont need ...

  if (strlen (tbuff) == 0 )
  {
      delete [] tbuff;
     return;
    }

  if(!m_keep_going)
    {
      return;
  }

  // if there is anything left, process it.
   if ( m_element.compare ( "Mode" ) ==  0 )
   {
       m_mode = atoi(tbuff); // insert a row??
   }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
        m_sheet_row = atoi(tbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
    else if ( m_element.compare ( "Rows" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Pattern" ) ==  0 )
    {
        if(m_pattern_string)
        {
            delete [] m_pattern_string;
            m_pattern_string = NULL;
        }

        m_pattern_string = SHStrDup(tbuff);

        if(/*!m_isa && */_sheet)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->AddAsInherited(m_isInherited);
            // this is JUST a pattern so we can use the SetCellText
            _sheet->SetCellText(m_sheet_row, PLIST_NAME_COL, tbuff, m_group_id, m_label);
            plSheet->AddAsInherited(false);
            _sheet->ChangeEntryCell(m_sheet_row, PLIST_NAME_COL);// reset to the currently active cell

            psetToolApp->SetWatchCursor(True);
        }
    }
    else if ( m_element.compare ( "Toggle" ) ==  0 )
    {
        // No matter how much you'd like to, we just can't use the spreadsheet's setcelltext
        // as the cells may not be visible. There is no specific undo record for these entries.
       // it is inferred from the SetCellText above.
        if (m_main_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetPerSite(m_main_row, m_sub_row, tbuff);
        }
    }
    else if ( m_element.compare ( "FileName" ) ==  0 )
    {
        if (m_main_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetFileName(m_main_row, -1, tbuff);
        }
    }
    else if ( m_element.compare ( "SourcePath" ) ==  0 )
    {
        if (m_main_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetSrcFilePath(m_main_row, -1, tbuff);
        }
    }
    else if ( m_element.compare ( "BinaryPath" ) ==  0 )
    {
        if (m_main_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetBinFilePath(m_main_row, -1, tbuff);
        }
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Sub_FileName" ) ==  0 )
    {
        if (m_main_row >= 0 && m_sub_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetFileName(m_main_row, m_sub_row, tbuff);
        }
    }
    else if ( m_element.compare ( "Sub_SourcePath" ) ==  0 )
    {
        if (m_main_row >= 0 && m_sub_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetSrcFilePath(m_main_row, m_sub_row, tbuff);
        }
    }
    else if ( m_element.compare ( "Sub_BinaryPath" ) ==  0 )
    {
        if (m_main_row >= 0 && m_sub_row >= 0)
        {
            PatListSheet *plSheet = (PatListSheet*)_sheet;
            plSheet->SetBinFilePath(m_main_row, m_sub_row, tbuff);
        }
    }
    else if (m_element.compare("ISA") == 0)
    {
        if(strcasecmp(tbuff, "yes") == 0)
        {
            m_isa = True;
        }
    }
    else if (m_element.compare("IsInherited") == 0)
    {
        if(strcasecmp(tbuff, "yes") == 0)
        {
            m_isInherited = true;
        }
    }

    delete [] tbuff;
    tbuff = NULL;
}

//////////////////////////////////////////////////////////

// PatternSetup XmTextFindString with case sensetive/insensetive option
Boolean PSTextFindString(Widget w, XmTextPosition start, char *string, XmTextDirection direction,
                         Boolean case_sensitive, XmTextPosition *position)
{
    char *buf, *str;
    int len, i;

    len = XmTextGetLastPosition(w);
    if ((start < 0) || (start > len))
    {
        return False;
    }

    buf = XmTextGetString(w);

    if (direction == XmTEXT_FORWARD) {
        str = case_sensitive ? strstr(&buf[start], string) : strcasestr(&buf[start], string);
    } else if (direction == XmTEXT_BACKWARD) {
        i = start;
        str = NULL;
        len = strlen(string);
        while (i) {
            if (! (case_sensitive ? strncmp(&buf[i], string, len) : strncasecmp(&buf[i], string, len))) {
                str = &buf[i];
                break;
            }
            i--;
        }
    } else {
        str = NULL;
    }

    if (str == (char *)NULL)
    {
        XtFree(buf);
        return False;
    }

    *str = 0;
    *position = (XmTextPosition)(str-buf);
    XtFree(buf);
    return True;
}

