////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1999 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains code for search and replace (dialog and functionality)
//

#include <sys/types.h>

#include <Xm/Form.h>

#include <Xm/Text.h>
#include <Xm/LabelG.h>
#include <Xm/PushBG.h>
#include <Xm/ToggleBG.h>
#include <Xm/DialogS.h>
#include <Xm/RowColumn.h>
#include "pt.hxx"
#include "window.hxx"
#include "patTool.hxx"
#include <regex.h>   	    // If included before window.hxx, causes trouble
    	    	     	    // with TestProg.hxx

// # of vectors worth of data to cache for vertical searches.  A large buffer
// avoids unnecessary copying of vector data, but too large and short-distance
// searches, dense multiple-replace operations and eventually virtual
// memory performance will suffer.
const int VERT_SEARCH_BUF_LENGTH = 1024;

// Maximum length allowed for a regular expression match when searching
// vertically.  Regular expressions can theoretically match a sequence much
// longer than the expression itself.  Pre-fetching the needed vectors from
// the workspace, as well as copying to maintain the extra data across
// buffer re-fills, is expensive.  If you increase this, it makes sense to
// increase VERT_SEARCH_BUF_LENGTH proportionately.
const int MAX_VERT_SEARCH_MATCH = 1024;

class vertReplaceRecord {
    int m_width;
    int *m_columns;
public:
    vertReplaceRecord();
    ~vertReplaceRecord();
    void mark(PatternData *patData, int column, int lastVector);
    int replaceAllowed(int vector, int column);
};

static void findCB(Widget w, XtPointer clientData, XtPointer callData);
static void replaceCB(Widget w, XtPointer clientData, XtPointer callData);
static void rAllCB(Widget w, XtPointer clientData, XtPointer callData);
static void findInSelCB(Widget w, XtPointer clientData, XtPointer callData);
static void rInSelCB(Widget w, XtPointer clientData, XtPointer callData);
static void cancelCB(Widget w, XtPointer clientData, XtPointer callData);
static void fieldMenuCB(Widget w, XtPointer clientData, XtPointer callData);
static inline int nextField(
			    int searchField, int startfield, int lastField);
static char *addAlternateNewlines(const char *string);
static int maxPatternWidth(PatternData *patData);

void dummy_cb (Widget w, XtPointer client_data, XtPointer call_data);

const int N_PAT_FIELD_MENU_ENTRIES  = 8;
static const char *GenericPatFieldMenuNames[N_PAT_FIELD_MENU_ENTRIES] =
  {
    "All Fields",
    "Label",
    "Vector",
    "Waveform",           // 151709 change spelling
    "Microinstruction",   // 151709
    "PIN References",     // 151709 & 155684 DSP -> PIN
    "Sync References",    // 151709
    "Comment"
  };

 static int PATFieldMenuIDs[N_PAT_FIELD_MENU_ENTRIES] = {
   PDFV_ALL_FIELDS,
   PDFV_LABEL,
   PDFV_VECTOR,
   PDFV_WFREF,
   PDFV_MICRO,
   PDFV_DSP,
   PDFV_SYNC,
   PDFV_COMMENT
 };

// tasatrya, SPR155654, 02 June 2015
extern void readCapData(PatToolApp *patApp);
static void LoadVectors(int nowVector)
{
    if ( ThePatApp->FillCheck(nowVector) )
    {
	readCapData(ThePatApp);
    }
}


//
// Constructor.  Dialog is created when needed
//
ReplaceDialog::ReplaceDialog()
{
    m_shell = NULL;
}

//
// Cancel the current find/replace dialog, and abort any modal dialogs
// it happens to be displaying.  (There should be no reason to "Abort" this
// dialog like many of the others in the tool, since it stores
// no pattern-dependent data, and does not block event processing from the
// rest of the tool)
//
void ReplaceDialog::Cancel()
{
    if (m_shell != NULL) {
	m_dialogs.AbortDialog();

  if(m_form && XtIsManaged(m_form)) //145846 2013-03-28 MEM
  {
    XtUnmanageChild(m_form);
  }
    }
}

//
// Update dimming of selection-dependent buttons (to be called on
// selection change by parent window object).
//
void ReplaceDialog::CheckButtonDimming()
{
    if (m_shell == NULL || !XtIsManaged(m_form))
	return;
    int textSelected = m_parentWindow->GetData()->HasTextSelection();
    XtSetSensitive(m_findInSelBtn, textSelected);
    XtSetSensitive(m_rInSelBtn, textSelected);
    int searchField = getSearchField();
    int canVertSearch = (searchField == m_parentWindow->GetAllFieldsId())
                        || (searchField == m_parentWindow->GetVectorId());
    XtSetSensitive(m_verticalToggle, canVertSearch);
    if (!canVertSearch)
    	XmToggleButtonGadgetSetState(m_verticalToggle, FALSE, FALSE);
}

//
// Put up the find/replace dialog (create it if it doesn't yet exist),
// and set the default button for "Find" or "Replace" depending on the
// value of "forReplace".
//
void ReplaceDialog::Show(PatternEditor *parentWindow, int forReplace)
{
    // If the dialog is already created, pop it to the top
    if (m_shell != NULL) {
	Widget defaultBtn = forReplace ? m_replaceBtn : m_findBtn;
    	XtVaSetValues(XtParent(defaultBtn), XmNdefaultButton, defaultBtn, NULL);	// 32_to_64_porting
	XtManageChild(XtParent(defaultBtn));
	CheckButtonDimming();
	XmProcessTraversal(m_findText, XmTRAVERSE_CURRENT);
	RaiseShellWindow(m_shell);
	return;
    }

    // Create the widgets
    const int MARGIN = 10;
    XmString s1=NULL;
    m_parentWindow = parentWindow;
    Arg al[20];
    int ac = 0;
    XtSetArg(al[ac], XmNtitle, "Find/Replace"); ac++;
    m_shell = XmCreateDialogShell(ThePatApp->GetShell(), (String)"replaceDialog",
	    NULL, 0);
    AddMotifCloseCallback(m_shell, cancelCB, this);
    m_dialogs.SetParent(m_shell);
    m_form = XtVaCreateWidget("replaceForm", xmFormWidgetClass,
	    m_shell, XmNautoUnmanage, FALSE, NULL);		// 32_to_64_porting
    Widget fieldMenu = XmCreatePulldownMenu(m_form, (String)"fieldMenu", NULL, 0);

    Widget fieldItems = initFieldMenu(fieldMenu, -1);

    ac = 0;
    XtSetArg(al[ac], XmNspacing, 0); ac++;
    XtSetArg(al[ac], XmNmarginWidth, 0); ac++;
    XtSetArg(al[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(al[ac], XmNtopOffset, 7); ac++;
    XtSetArg(al[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
    XtSetArg(al[ac], XmNleftPosition, 43); ac++;
    XtSetArg(al[ac], XmNsubMenuId, fieldMenu); ac++;
    XtSetArg(al[ac], XmNmenuHistory, fieldItems); ac++;
    m_fieldOptMenu = XmCreateOptionMenu(m_form, (String)"fieldOptMenu", al, ac);
    XtManageChild(m_fieldOptMenu);
    Widget fieldLabel = XtVaCreateManagedWidget("fieldLabel",
	    xmLabelGadgetClass, m_form,
            XmNlabelString, s1=XmStringCreateSimple((char*)"Search in field(s):"),
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 43,
	    XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
	    XmNtopWidget, m_fieldOptMenu,
	    XmNbottomAttachment, XmATTACH_OPPOSITE_WIDGET,
	    XmNbottomWidget, m_fieldOptMenu, NULL);	// 32_to_64_porting
    XmStringFree(s1);
    Widget findLabel = XtVaCreateManagedWidget("findLabel", xmLabelGadgetClass,
	    m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Search For:"),
	    XmNleftAttachment, XmATTACH_FORM,
	    XmNleftOffset, MARGIN,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_fieldOptMenu, NULL);	// 32_to_64_porting
    XmStringFree(s1);
    m_findText = XtVaCreateManagedWidget("findText", xmTextWidgetClass, m_form,
	    XmNleftAttachment, XmATTACH_FORM,
	    XmNleftOffset, MARGIN,
	    XmNrightAttachment, XmATTACH_FORM,
	    XmNrightOffset, MARGIN,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, findLabel, NULL);		// 32_to_64_porting
    Widget replaceLabel = XtVaCreateManagedWidget("replaceLabel",
	    xmLabelGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Replace With:"),
	    XmNleftAttachment, XmATTACH_FORM,
	    XmNleftOffset, MARGIN,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_findText,
	    XmNtopOffset, 3, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    m_replaceText = XtVaCreateManagedWidget("replaceText",
	    xmTextWidgetClass, m_form,
	    XmNleftAttachment, XmATTACH_FORM,
	    XmNleftOffset, MARGIN,
	    XmNrightAttachment, XmATTACH_FORM,
	    XmNrightOffset, MARGIN,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, replaceLabel, NULL);	// 32_to_64_porting
    m_caseSenseToggle = XtVaCreateManagedWidget("caseSenseToggle",
	    xmToggleButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Case Sensitive"),
	    XmNset, True,
	    XmNleftAttachment, XmATTACH_FORM,
	    XmNleftOffset, MARGIN,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_replaceText,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback (m_caseSenseToggle, XmNvalueChangedCallback, dummy_cb, NULL);   // for AGUT
    m_regexToggle = XtVaCreateManagedWidget("regexToggle",
	    xmToggleButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Regular Expression"),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 31,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_replaceText,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback (m_regexToggle, XmNvalueChangedCallback, dummy_cb, NULL);   // for AGUT
    m_verticalToggle = XtVaCreateManagedWidget("verticalToggle",
	    xmToggleButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Search Vertically"),
	    XmNrightAttachment, XmATTACH_FORM,
	    XmNrightOffset, MARGIN,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_replaceText,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback (m_verticalToggle, XmNvalueChangedCallback, dummy_cb, NULL);   // for AGUT
    m_findBtn = XtVaCreateManagedWidget("findBtn",
	    xmPushButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Find"),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 2,
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 12,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_caseSenseToggle,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback(m_findBtn, XmNactivateCallback, findCB, this);
    m_replaceBtn = XtVaCreateManagedWidget("replaceBtn",
	    xmPushButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Replace"),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 12,
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 27,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_caseSenseToggle,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback(m_replaceBtn, XmNactivateCallback, replaceCB, this);
    Widget rAllBtn = XtVaCreateManagedWidget("rAllBtn",
	    xmPushButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Replace All"),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 27,
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 47,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_caseSenseToggle,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback(rAllBtn, XmNactivateCallback, rAllCB, this);
    m_findInSelBtn = XtVaCreateManagedWidget("findInSelBtn",
	    xmPushButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Find in Sel."),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 47,
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 67,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_caseSenseToggle,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback(m_findInSelBtn, XmNactivateCallback, findInSelCB, this);
    m_rInSelBtn = XtVaCreateManagedWidget("rInSelBtn",
	    xmPushButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"R. in Sel."),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 67,
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 84,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_caseSenseToggle,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback(m_rInSelBtn, XmNactivateCallback, rInSelCB, this);
    Widget cancelBtn = XtVaCreateManagedWidget("cancelBtn",
	    xmPushButtonGadgetClass, m_form,
	    XmNlabelString, s1=XmStringCreateSimple((char*)"Cancel"),
	    XmNleftAttachment, XmATTACH_POSITION,
	    XmNleftPosition, 84,
	    XmNrightAttachment, XmATTACH_POSITION,
	    XmNrightPosition, 98,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_caseSenseToggle,
	    XmNtopOffset, 7, NULL);		// 32_to_64_porting
    XmStringFree(s1);
    XtAddCallback(cancelBtn, XmNactivateCallback, cancelCB, this);
    XtVaCreateManagedWidget("growForm", xmFormWidgetClass, m_form,
	    XmNtopAttachment, XmATTACH_WIDGET,
	    XmNtopWidget, m_findBtn,
	    XmNbottomAttachment, XmATTACH_FORM,
	    XmNbottomOffset, 5, NULL);		// 32_to_64_porting

    XtVaSetValues(m_form, XmNdefaultButton,
	    forReplace ? m_replaceBtn : m_findBtn, NULL);
    ManageDialogCenteredOnPointer(m_form);
    CheckButtonDimming();
    XmProcessTraversal(m_findText, XmTRAVERSE_CURRENT);
}

//
// Button callbacks which invoke the corresponding ReplaceDialog method
//
static void findCB(Widget, XtPointer clientData, XtPointer)
{
    ((ReplaceDialog *)clientData)->findBtn();
}
static void replaceCB(Widget, XtPointer clientData, XtPointer)
{
    ((ReplaceDialog *)clientData)->replaceBtn();
}
static void rAllCB(Widget, XtPointer clientData, XtPointer)
{
    ((ReplaceDialog *)clientData)->rAllBtn();
}
static void findInSelCB(Widget, XtPointer clientData, XtPointer)
{
    ((ReplaceDialog *)clientData)->findInSelBtn();
}
static void rInSelCB(Widget, XtPointer clientData, XtPointer)
{
    ((ReplaceDialog *)clientData)->rInSelBtn();
}
static void cancelCB(Widget, XtPointer clientData, XtPointer)
{
    ((ReplaceDialog *)clientData)->Cancel();
}

//
// Called when user changes the selected search field
//
static void fieldMenuCB(Widget, XtPointer clientData, XtPointer)
{
    // dim/undim vertical search button
    ((ReplaceDialog *)clientData)->CheckButtonDimming();
}

//
// Search through pattern as per current dialog entries/settings
//
void ReplaceDialog::findBtn()
{
    // Fetch the dialog entries
    char *findString = NULL;
    int searchField = 0, caseSense = 0, regex =0, vertical = 0;
    if (!getDialogData(&findString, NULL, &searchField, &caseSense,
	    &regex, &vertical))
	return;

    // Decide where to begin searching
    int startVector = 0, startField = 0, startPos = 0;
    m_parentWindow->PatternGetCursorPos(m_parentWindow->GetLastFocus(), &startVector,
	    &startField, &startPos);

    // Search the current vector, and see if the match is already selected.
    // If so, advance the start position to after the match.
    PatternData *patData = m_parentWindow->GetData();
    int vector = 0, field = 0, pos = 0, nChars = 0;
    Selection *sel = patData->GetSelection();
    if (vertical) {
	if (findInPattern(findString, searchField, startVector, startField,
		startPos, startVector+MAX_VERT_SEARCH_MATCH, startField,
		startPos+1, startPos, startPos+1, caseSense, regex, vertical,
		&vector, &field, &pos, &nChars) && vector == startVector &&
		field == startField && pos == startPos &&
		sel->Type() == RECTANGULAR_SELECTION &&
		sel->StartVector() == vector && sel->Field() == field &&
		sel->StartPos() == pos && sel->EndPos() == pos+1 &&
		sel->EndVector() == vector+nChars)
	    startPos++;
    } else {
	if (findInPattern(findString, searchField, startVector, startField,
		startPos, startVector+1, m_parentWindow->GetCommentAfterId(), INT_MAX, 0, INT_MAX,
		caseSense, regex, vertical, &vector, &field, &pos, &nChars) &&
		vector == startVector && field == startField &&
		pos == startPos && sel->Type() == CHARACTER_SELECTION &&
		sel->StartVector() == vector && sel->Field()==field &&
		sel->StartPos() == pos &&  sel->EndPos() == pos + nChars)
	    startPos = sel->EndPos();
    }

    // Search through the pattern, put up dialog and return if not found
    if (!findInPattern(findString, searchField, startVector, startField,
	    startPos, INT_MAX, m_parentWindow->GetCommentAfterId(), INT_MAX, 0, INT_MAX,
	    caseSense, regex, vertical, &vector, &field, &pos, &nChars)) {
	if (startVector == 0 && startPos == 0 &&
		(startField == searchField ||
		 (searchField == m_parentWindow->GetAllFieldsId() &&
		  startField == m_parentWindow->GetCommentBeforeId()))) {
	    m_dialogs.InfoDialog("Not found", 1, "Dismiss");
	    XtFree(findString);
	    return;
	}
	if (m_dialogs.QuestionDialog("Continue searching from\n"
		"start of pattern?", 2, "Continue", "Cancel") != 0) {
	    XtFree(findString);
	    return;
	}
	if (!findInPattern(findString, searchField, 0, m_parentWindow->GetCommentBeforeId(), 0,
		startVector+1, startField, startPos, 0, INT_MAX, caseSense,
		regex, vertical, &vector, &field, &pos, &nChars)) {
	    m_dialogs.InfoDialog("Not found", 1, "Dismiss");
	    XtFree(findString);
	    return;
	}
    }
    XtFree(findString);

    // Select the matching area of the pattern, and move cursor
    if (vertical)
	patData->RectSelect(vector, vector+nChars, field, pos, pos+1);
    else
    	patData->CharSelect(vector, field, pos, pos+nChars);

    m_parentWindow->PatternSetCursorPos(m_parentWindow->GetLastFocus(), vector, field, pos);
}

//
// Replace next occurence in pattern as per current dialog entries/settings
//
void ReplaceDialog::replaceBtn()
{
    // Fetch the dialog entries
    char *findString = NULL, *replaceString = NULL;
    int searchField=0,caseSense=0,regex=0,vertical=0;
    if (!getDialogData(&findString, &replaceString, &searchField, &caseSense,
	    &regex, &vertical))
	return;

    // Decide where to begin searching
    int startVector=0,startField=0,startPos=0;
    m_parentWindow->PatternGetCursorPos(m_parentWindow->GetLastFocus(), &startVector,
	    &startField, &startPos);

    // Search through the pattern, put up dialog and return if not found
    int vector=0,field=0,pos=0,nChars=0;
    if (!findInPattern(findString, searchField, startVector, startField,
	    startPos, INT_MAX, m_parentWindow->GetCommentAfterId(), INT_MAX, 0, INT_MAX,
	    caseSense, regex, vertical, &vector, &field, &pos, &nChars)) {
	if (startVector == 0 && startPos == 0 &&
		(startField == searchField ||
		 (searchField == m_parentWindow->GetAllFieldsId() &&
		  startField == m_parentWindow->GetCommentBeforeId()))) {
	    m_dialogs.InfoDialog("Not found", 1, "Dismiss");
	    XtFree(findString);
	    return;
	}
	if (m_dialogs.QuestionDialog("Continue searching from\n"
		"start of pattern?", 2, "Continue", "Cancel") != 0) {
	    XtFree(findString);
	    return;
	}
	if (!findInPattern(findString, searchField, 0, m_parentWindow->GetCommentBeforeId(), 0,
		startVector+1, startField, startPos, 0, INT_MAX, caseSense,
		regex, vertical, &vector, &field, &pos, &nChars)) {
	    m_dialogs.InfoDialog("Not found", 1, "Dismiss");
	    XtFree(findString);
	    return;
	}
    }
    XtFree(findString);

    // Replace the matching area of the pattern, and move cursor
    Selection sel;
    char *verticalReplaceString = NULL;
    if (vertical) {
	verticalReplaceString = addAlternateNewlines(replaceString);
	sel.RectSelect(vector, vector+nChars, field, pos, pos+1);
    } else
    	sel.CharSelect(vector, field, pos, pos+nChars);
    Boolean overstrike = FALSE;
    XtVaGetValues(m_parentWindow->GetLastFocus(), field == m_parentWindow->GetData()->GetVectorField() ?
	    patDispNvecOverstrike : patDispNoverstrike, &overstrike, NULL);	// 32_to_64_porting
    int endVector=0, endPos=0;
    m_parentWindow->GetData()->ReplaceRegion(&sel,
	    vertical ? verticalReplaceString : replaceString, PLAIN_TEXT,
	    overstrike, &endVector, &endPos);
    m_parentWindow->PatternSetCursorPos(m_parentWindow->GetLastFocus(), endVector, field,
	    endPos);
    XtFree(replaceString);
    if (vertical)
	delete verticalReplaceString;
}

//
// Replace all occurences in pattern as per current dialog entries/settings
//
void ReplaceDialog::rAllBtn()
{
    // Fetch the dialog entries
    char *findString = NULL, *replaceString = NULL;
    int searchField=0,caseSense=0,regex=0,vertical=0;
    if (!getDialogData(&findString, &replaceString, &searchField, &caseSense,
	    &regex, &vertical))
	return;

    // Determine mode for replacements
    Boolean overstrike = FALSE, vecOverstrike = FALSE;
    XtVaGetValues(m_parentWindow->GetLastFocus(), patDispNoverstrike,
	    &overstrike, patDispNvecOverstrike, &vecOverstrike, NULL);		// 32_to_64_porting

    //
    // Loop, finding matches and replacing
    //
    int startVector = 0;
    int startField = m_parentWindow->GetCommentBeforeId();
    int startPos = 0;
    int found = FALSE;
    vertReplaceRecord vertReplaces;
    int32 replaceoccurrences = 0;
    while (TRUE) {

	// Search through the pattern, exit loop if not found
	int vector=0,field=0,pos=0,nChars=0;
	if (!findInPattern(findString, searchField, startVector, startField,
		startPos, INT_MAX, m_parentWindow->GetCommentAfterId(), INT_MAX, 0, INT_MAX,
		caseSense, regex, vertical, &vector, &field, &pos, &nChars))
	    break;

	// Replace the matching area of the pattern
	Selection sel;
	if (vertical) {
    	    if (vertReplaces.replaceAllowed(vector, pos)) {
    		char *vertReplaceString = addAlternateNewlines(replaceString);
		sel.RectSelect(vector, vector+nChars, field, pos, pos+1);
		m_parentWindow->GetData()->ReplaceRegion(&sel,vertReplaceString,
			PLAIN_TEXT, vecOverstrike);
		delete vertReplaceString;
	    }
	    startPos = pos + 1;
	    startVector = vector;
	} else {
    	    sel.CharSelect(vector, field, pos, pos+nChars);
	    m_parentWindow->GetData()->ReplaceRegion(&sel, replaceString,
		    PLAIN_TEXT, field==m_parentWindow->GetData()->GetVectorField() ? vecOverstrike : overstrike,
		    &startVector, &startPos);
	}
	startField = field;
	found = TRUE;
	replaceoccurrences += 1;
    }

    // Set cursor position on last replacement done, or tell the user if
    // no matches were found
    if (found) {
      m_parentWindow->PatternSetCursorPos(m_parentWindow->GetLastFocus(), startVector, startField, startPos);
      char replace_msg[128];
      sprintf (replace_msg, "Search and Replace operation \n modified %d occurrences.", replaceoccurrences);
      m_dialogs.InfoDialog(replace_msg, 1, "Dismiss");
    }
    else
	m_dialogs.InfoDialog("Not found", 1, "Dismiss");
    XtFree(findString);
    XtFree(replaceString);
}

//
// Search through selected area in pattern as per current dialog
// entries/settings
//
void ReplaceDialog::findInSelBtn()
{
    // Fetch the dialog entries and selection information
    char *findString = NULL;
    int searchField=0,caseSense=0,regex=0,vertical=0;
    if (!getDialogData(&findString, NULL, &searchField, &caseSense,
	    &regex, &vertical))
	return;
    PatternData *patData = m_parentWindow->GetData();
    Selection *sel = patData->GetSelection();
    if (sel->Type() == NO_SELECTION || sel->Type() == HEADER_SELECTION) {
	m_dialogs.WarningDialog("Selection required", 1, "Dismiss");
	XtFree(findString);
	return;
    }
    int vectorSel = sel->Type() == VECTOR_SELECTION;
    if (!vectorSel && searchField == m_parentWindow->GetAllFieldsId())
	searchField = sel->Field();

    // Decide where to begin searching
    int cursorVector=0, cursorField=0, cursorPos=0;
    m_parentWindow->PatternGetCursorPos(m_parentWindow->GetLastFocus(), &cursorVector,
	    &cursorField, &cursorPos);
    int startVector=0,startField=0,startPos=0;
    if (cursorVector < sel->StartVector() || cursorVector >= sel->EndVector()) {
	startVector = sel->StartVector();
	startField = vectorSel ? m_parentWindow->GetCommentBeforeId() : searchField;
	startPos = 0;
    } else {
	startVector = cursorVector;
	if (!vectorSel && sel->Field() != cursorField) {
	    startField = sel->Field();
	    startPos = 0;
	} else {
	    startField = cursorField;
	    if (!vectorSel && (cursorPos < sel->StartPos() ||
		    cursorPos >= sel->EndPos()))
		startPos = sel->StartPos();
	    else
		startPos = cursorPos;
	}
    }

    // Search the current vector, and see if the match already has the
    // cursor positioned before it.
    int leftCol = vectorSel ? 0 : sel->StartPos();
    int rightCol = vectorSel ? INT_MAX : sel->EndPos();
    int vector=0,field=0,pos=0,nChars=0;

    // 120194 05-15-2008 AE begin
    if (startPos >= rightCol) {
       startPos = leftCol;
       if (++startVector >= sel->EndVector()) {
          if (m_dialogs.QuestionDialog("Continue searching from\n"
                                       "start of selection?", 2, "Continue", "Cancel") != 0) {
             XtFree(findString);
             return;
          } else {
             startVector = sel->StartVector();
          }
       }
    }
    // 120194 05-15-2008 AE end

    if (findInPattern(findString, searchField, startVector, startField,
	    startPos, startVector+1, m_parentWindow->GetCommentAfterId(), INT_MAX, leftCol,
	    rightCol, caseSense, regex, vertical, &vector, &field, &pos,
	    &nChars) && vector == cursorVector && field == cursorField &&
	    pos == cursorPos) {
	startPos++;
    }

    // 120194 05-15-2008 AE begin
    if (startPos >= rightCol) {
       startPos = leftCol;
       if (++startVector >= sel->EndVector()) {
          if (m_dialogs.QuestionDialog("Continue searching from\n"
                                       "start of selection?", 2, "Continue", "Cancel") != 0) {
             XtFree(findString);
             return;
          } else {
             startVector = sel->StartVector();
          }
       }
    }
    // 120194 05-15-2008 AE end

    // Search through the pattern, put up dialog and return if not found
    if (!findInPattern(findString, searchField, startVector, startField,
	    startPos, sel->EndVector(), m_parentWindow->GetCommentAfterId(), sel->EndPos(),
	    leftCol, rightCol, caseSense, regex, vertical, &vector, &field,
	    &pos, &nChars)) {
	if (m_dialogs.QuestionDialog("Continue searching from\n"
		"start of selection?", 2, "Continue", "Cancel") != 0) {
	    XtFree(findString);
	    return;
	}

    // 120194 05-15-2008 AE begin
    if (startPos >= rightCol) {
       startPos = leftCol;
       if (++startVector >= sel->EndVector()) {
          if (m_dialogs.QuestionDialog("Continue searching from\n"
                                       "start of selection?", 2, "Continue", "Cancel") != 0) {
             XtFree(findString);
             return;
          } else {
             startVector = sel->StartVector();
          }
       }
    }
    // 120194 05-15-2008 AE end

	if (!findInPattern(findString, searchField, sel->StartVector(),
		vectorSel ? m_parentWindow->GetCommentBeforeId() : sel->Field(),
		vectorSel ? 0 : sel->StartPos(), startVector+1, startField,
		startPos, leftCol, rightCol, caseSense, regex, vertical,
		&vector, &field, &pos, &nChars)) {
	    m_dialogs.InfoDialog("Not found", 1, "Dismiss");
	    XtFree(findString);
	    return;
	}
    }
    XtFree(findString);

    // Move cursor before match (do not select, because that will disturb
    // user's selection for subsequent searching).
    m_parentWindow->PatternSetCursorPos(m_parentWindow->GetLastFocus(), vector, field, pos);
}

//
// Replace all occurences in selected area of pattern as per current dialog
// entries/settings
//
void ReplaceDialog::rInSelBtn()
{
    // Fetch the dialog entries and selection information
    char *findString = NULL, *replaceString = NULL;
    int searchField=0,caseSense=0,regex=0,vertical=0;
    if (!getDialogData(&findString, &replaceString, &searchField, &caseSense,
	    &regex, &vertical))
	return;
    PatternData *patData = m_parentWindow->GetData();
    Selection *sel = patData->GetSelection();
    if (sel->Type() == NO_SELECTION || sel->Type() == HEADER_SELECTION) {
	m_dialogs.WarningDialog("Selection required", 1, "Dismiss");
	XtFree(findString);
	XtFree(replaceString);
	return;
    }
    int vectorSel = sel->Type() == VECTOR_SELECTION;
    if (!vectorSel && searchField == m_parentWindow->GetAllFieldsId())
	searchField = sel->Field();

    // Determine overstrike mode for replacements
    Boolean overstrike = FALSE, vecOverstrike = FALSE;
    XtVaGetValues(m_parentWindow->GetLastFocus(), patDispNoverstrike, // HAY borken
	    &overstrike, patDispNvecOverstrike, &vecOverstrike, NULL);		// 32_to_64_porting

    //
    // Loop, finding matches and replacing
    //
    int leftCol = vectorSel ? 0 : sel->StartPos();
    int rightCol = vectorSel ? INT_MAX : sel->EndPos();
    int startVector = sel->StartVector();
    int startField = vectorSel ? m_parentWindow->GetCommentBeforeId() : searchField;
    int startPos = 0;
    int found = FALSE;
    vertReplaceRecord vertReplaces = vertReplaceRecord();
    int32 replaceoccurrences = 0;
    while (TRUE) {

	// Search through the pattern, exit loop if not found
	int vector=0,field=0,pos=0,nChars=0;
	if (!findInPattern(findString, searchField, startVector, startField,
		startPos, sel->EndVector(), m_parentWindow->GetCommentAfterId(), sel->EndPos(),
	    	leftCol, rightCol, caseSense, regex, vertical, &vector, &field,
		&pos, &nChars))
	    break;

	// Replace the matching area of the pattern
	Selection rSel;
	if (vertical) {
	    if (vertReplaces.replaceAllowed(vector, pos)) {
		char *vertReplaceString = addAlternateNewlines(replaceString);
		rSel.RectSelect(vector, vector+nChars, field, pos, pos+1);
		m_parentWindow->GetData()->ReplaceRegion(&rSel,
			vertReplaceString, PLAIN_TEXT, vecOverstrike);
		vertReplaces.mark(patData, pos, vector+nChars);
		delete vertReplaceString;
	    }
	} else {
    	    rSel.CharSelect(vector, field, pos, pos+nChars);
	    m_parentWindow->GetData()->ReplaceRegion(&rSel, replaceString,
		    PLAIN_TEXT, field==m_parentWindow->GetData()->GetVectorField() ? vecOverstrike : overstrike,
		    &startVector, &startPos);
	}
    // 120194 05-15-2008 AE begin - horizontal replacement wasn't doing this
    startPos = (pos+1<rightCol) ? pos+1 : leftCol;
    startVector = (pos+1<rightCol) ? vector : vector+1;
    // 120194 05-15-2008 AE end
	startField = field;

	// Replacement in insert-mode within a character selection can
	// sometimes change the selection in which we're working
	if (sel->Type() == CHARACTER_SELECTION)
	    rightCol = sel->EndPos();

	found = TRUE;
	replaceoccurrences += 1;
    }

    // Set cursor position on last replacement done, or tell the user if
    // no matches were found
    if (found) {
	m_parentWindow->PatternSetCursorPos(m_parentWindow->GetLastFocus(), startVector,
		startField, startPos);
	char replace_msg[128];
	sprintf (replace_msg, "Search and Replace operation \n modified %d occurrences.", replaceoccurrences);
	m_dialogs.InfoDialog(replace_msg, 1, "Dismiss");
    }
    else
	m_dialogs.InfoDialog("Not found", 1, "Dismiss");
    XtFree(findString);
    XtFree(replaceString);
}

//
// Read dialog fields and check that the parameters to make sure they're
// reasonable (i.e. pre-compile find field if it is a regular expression).
// findString and replaceString must be freed by caller with XtFree.
// replaceString may be passed as NULL
//
int ReplaceDialog::getDialogData(char **findString, char **replaceString,
	int *searchField, int *caseSense, int *regex, int *vertical)
{
    // Fetch the dialog entries
    *findString = XmTextGetString(m_findText);
    if (replaceString != NULL)
    	*replaceString = XmTextGetString(m_replaceText);
    *searchField = getSearchField();
    *caseSense = XmToggleButtonGadgetGetState(m_caseSenseToggle);
    *regex = XmToggleButtonGadgetGetState(m_regexToggle);
    *vertical = XmToggleButtonGadgetGetState(m_verticalToggle);

    // Allow vertical search only in vector or "all fields" (for convenience,
    // since that's the default).  If "all fields" return PDFV_VECTOR anyhow
    if (*vertical &&   *searchField == m_parentWindow->GetAllFieldsId())
	*searchField = m_parentWindow->GetVectorId();
    if (*vertical && *searchField != m_parentWindow->GetVectorId()) {
	m_dialogs.WarningDialog("Can only search vertically in Vector field",
		1, "Dismiss");
	return FALSE;
    }

    // If the search pattern is a regular expression, verify its correctness
    // and present errors to the user
    if (*regex) {
	regex_t re;
	int err = regcomp(&re, *findString,
		(!caseSense ? REG_ICASE : 0) | REG_EXTENDED);
	if (err != 0){
	    int errBufSize = regerror(err, &re, NULL, 0);
	    char *errBuf = new char[errBufSize];
	    regerror(err, &re, errBuf, errBufSize);
	    m_dialogs.WarningDialog("%s", 1, "Dismiss", errBuf);
	    delete [] errBuf;
	    return FALSE;
	}
	regfree(&re);
    }
    return TRUE;
}

//
// Find a string "findString" in the current pattern between startVector
// startField, startPos and endVector, endField, endPos, constrained between
// columns leftCol and rightCol.  Returns true if found, with "vector",
// "field", and "pos" returning the position of the start of the match,
// and "nChars" returning the length (vertical matches, of course, extend
// vertically down from the beginning of the match).
//
// Note that endField is inclusive, unlike endVector and endPos, which are
// exclusive
//
int ReplaceDialog::findInPattern(const char *findString, int searchField,
	int startVector, int startField, int startPos, int endVector,
	int endField, int endPos, int leftCol, int rightCol, int caseSense,
	int regex, int vertical, int *vector, int *field, int *pos, int *nChars)
{
    int result = 0;
    if (vertical) {
	*field = m_parentWindow->GetData()->GetVectorField();
	if (regex)
	    result = findRegexVerticallyInPattern(findString, startVector,
		    startPos, endVector, endPos, leftCol, rightCol,
		    caseSense, vector, pos, nChars);
	else
	    result = findLiteralVerticallyInPattern(findString, startVector,
		    startPos, endVector, endPos, leftCol, rightCol,
		    caseSense, vector, pos, nChars);
    } else {
	if (regex)
	    result = findRegexInPattern(findString, searchField, startVector,
		    startField, startPos, endVector, endField, endPos, leftCol,
		    rightCol, caseSense, vector, field, pos, nChars);
	else
	    result = findLiteralInPattern(findString, searchField, startVector,
		    startField, startPos, endVector, endField, endPos, leftCol,
		    rightCol, caseSense, vector, field, pos, nChars);
    }

    // This call is necessary after accessing vector data, before returning
    // control to the user
    m_parentWindow->GetData()->VectorOperationsComplete();
    return result;

}

//
// Find a literal string in the current pattern
//
int ReplaceDialog::findLiteralInPattern(const char *findString, int searchField,
	int startVector, int startField, int startPos, int endVector,
	int endField, int endPos, int leftCol, int rightCol, int caseSense,
	int *vector, int *field, int *pos, int *nChars)
{
    // Make lower-case and upper-case versions of findString for case-
    // insensitive comparison.  For case-sensitive comparison, just copy
    // findString
    PatternData *patData = m_parentWindow->GetData();
    int findStringLen = strlen(EV_NS(findString)); // 81770 01-20-2004 MEM
    if (findStringLen == 0)
	return FALSE;
    char *lcFindString = new char[findStringLen+1];
    char *ucFindString = new char[findStringLen+1];
    for (int i=0; i<findStringLen; i++) {
	lcFindString[i] = !caseSense ? tolower(findString[i]) : findString[i];
	ucFindString[i] = !caseSense ? toupper(findString[i]) : findString[i];
    }
    lcFindString[findStringLen] = '\0';
    ucFindString[findStringLen] = '\0';

    // Fetch each vector and each field compare as fast as possible with
    // uppercase and lowercase versions of findString
    endVector = Min(endVector, patData->NVectors());
    for (int v=startVector; v<endVector; v++) {
	// tasatrya, SPR155654, 02 June 2015
	if (patData->NeedLoadVectors(v))
	{
            LoadVectors(v);
	}
	for (int f=nextField( searchField, startField, -1); f != -1;
		f=nextField( searchField, startField, f)) {
	    int startScan = Max(v==startVector && f==startField ? startPos : 0,
		    leftCol);
	    int endScan = v==endVector-1 && f==endField ? endPos : rightCol;
	    char *line = patData->GetFieldString(v, f);
	    int matchIndex = 0;
	    int matchStart = startScan;
	    int j=startScan;
	    for ( j=startScan; j<endScan; j++) {
		char lineChar = line[j];
		if (lineChar == '\0')
		    break;
		if (lineChar == lcFindString[matchIndex] ||
			lineChar == ucFindString[matchIndex]) {
		    if (matchIndex == 0)
			matchStart = j;
		    matchIndex++;
		    if (matchIndex == findStringLen) {
			*vector = v;
			*field = f;
			*pos = matchStart;
	    		delete line;
			delete [] lcFindString;
			delete [] ucFindString;
			*nChars = matchIndex;
			return TRUE;
		    }
		} else
		    matchIndex = 0;
	    }
	    delete line;
	    if (v==endVector-1 && f == endField) // don't go beyond endField
		break;
	}
	startField = m_parentWindow->GetCommentBeforeId();
    }
    delete [] lcFindString;
    delete [] ucFindString;
    return FALSE;
}

//
// Find a literal string vertically in the vector field of the current pattern
//
int ReplaceDialog::findLiteralVerticallyInPattern(const char *findString,
	int startVector, int startPos, int endVector, int , int leftCol,
	int rightCol, int caseSense, int *vector, int *pos, int *nChars)
{
    // Make lower-case and upper-case versions of findString for case-
    // insensitive comparison.  For case-sensitive comparison, just copy
    // findString
    PatternData *patData = m_parentWindow->GetData();
    int findStringLen = strlen(EV_NS(findString));// 81770 01-20-2004 MEM
    if (findStringLen == 0)
	return FALSE;
    char *lcFindString = new char[findStringLen+1];
    char *ucFindString = new char[findStringLen+1];
    for (int i=0; i<findStringLen; i++) {
	lcFindString[i] = !caseSense ? tolower(findString[i]) : findString[i];
	ucFindString[i] = !caseSense ? toupper(findString[i]) : findString[i];
    }
    lcFindString[findStringLen] = '\0';
    ucFindString[findStringLen] = '\0';

    // If startPos is beyond right edge of pattern or search area (leftCol,
    // rightCol), start the search at the next vector
    int maxPatWidth = maxPatternWidth(patData);
    if (startPos >= maxPatWidth || startPos >= rightCol) {
	startPos = leftCol;
	startVector++;
    }

    // Allocate a buffer to hold vertically organized vector alias data.
    // Use the maximum width of any header in the pattern group.
    int bufWidth = Min(maxPatWidth, rightCol - leftCol);
    endVector = Min(endVector, patData->NVectors());
    int bufLength = Min(endVector - startVector,
	    VERT_SEARCH_BUF_LENGTH + findStringLen);
    char *searchBuf = new char[bufWidth * bufLength];

    // Loop, re-filling buffer, re-using findStringLen bytes from the
    // last fill (if available), and searching
    int bufTopVector = startVector;
    int startFetchVector = startVector;
    int startCol = startPos - leftCol;
    while(TRUE) {
	int bufEndVector = Min(endVector, bufTopVector + bufLength);
	int v=startFetchVector;
	for ( v=startFetchVector; v<bufEndVector; v++) {
	    // tasatrya, SPR155654, 02 June 2015
	    if (patData->NeedLoadVectors(v))
	    {
		LoadVectors(v);
	    }
	    char *vecString = patData->GetFieldString(v, patData->GetVectorField());
	    int j=leftCol;
	    for ( j=leftCol; vecString[j] != '\0' && j<rightCol; j++)
		searchBuf[(j-leftCol)*bufLength+v-bufTopVector] = vecString[j];
	    for (; j<bufWidth; j++)
		searchBuf[(j-leftCol)*bufLength + v-bufTopVector] = '\0';
	    delete vecString;
	}

	// Search buffer for string
	int bufEndSearchVector = bufEndVector == endVector ? endVector :
		bufEndVector - findStringLen;
	int bufNVectors = bufEndVector - bufTopVector;
	for (v=0; v<bufEndSearchVector-bufTopVector; v++) {
	    for (int col=startCol; col<bufWidth; col++) {
		int k=0;
		for ( k=0; k<findStringLen && k+v<bufNVectors; k++) {
		    char c = searchBuf[col*bufLength + v+k];
		    if (c == '\0')
			break;
		    if (c != lcFindString[k] && c != ucFindString[k])
			break;
		}
		if (k == findStringLen) {
		    *vector = v+bufTopVector;
		    *pos = col+leftCol;
		    *nChars = findStringLen;
		    delete [] lcFindString;
		    delete [] ucFindString;
		    delete [] searchBuf;
		    return TRUE;
		}
	    }
	    startCol = 0;
	}
	if (bufEndSearchVector == endVector)
	    break;

	// Re-use buffer entries for vectors which are still needed
	for (v=bufEndSearchVector; v<bufEndVector; v++)
	    for (int col=0; col<bufWidth; col++)
		searchBuf[col*bufLength + v-bufEndSearchVector] =
			searchBuf[col*bufLength + v-bufTopVector];
	bufTopVector = bufEndSearchVector;
	startFetchVector = bufEndVector;
    }
    delete [] lcFindString;
    delete [] ucFindString;
    delete searchBuf;
    return FALSE;
}

//
// Find a regular expression in the current pattern
//
int ReplaceDialog::findRegexInPattern(const char *findString, int searchField,
	int startVector, int startField, int startPos, int endVector,
	int endField, int endPos, int leftCol, int rightCol, int caseSense,
	int *vector, int *field, int *pos, int *nChars)
{
    // Compile the regular expression.  If it fails, simply return as if
    // the expression was not found (errors should be pre-checked before
    // invoking this routine).
    regex_t re;
    if (regcomp(&re, findString,
	    (!caseSense ? REG_ICASE : 0) | REG_EXTENDED) != 0)
	return FALSE;

    // Fetch each vector and execute the regular expression on it
    PatternData *patData = m_parentWindow->GetData();
    endVector = Min(endVector, patData->NVectors());
    for (int v=startVector; v<endVector; v++) {
	// tasatrya, SPR155654, 02 June 2015
	if (patData->NeedLoadVectors(v))
	{
            LoadVectors(v);
	}

	for (int f=nextField( searchField, startField, -1); f != -1;
		f=nextField( searchField, startField, f)) {
	    int startScan = Max(v==startVector && f==startField ? startPos : 0,
		    leftCol);
	    int endScan = v==endVector-1 && f==endField ? endPos : rightCol;
	    char *line = patData->GetFieldString(v, f);
	    regmatch_t pmatch[1];
	    if (regexec(&re, &line[startScan], 1, pmatch, 0) == 0) {
		*vector = v;
		*field = f;
		*pos = pmatch[0].rm_so + startScan;
		*nChars = pmatch[0].rm_eo - pmatch[0].rm_so;
		delete line;
		regfree(&re);
		return TRUE;
	    }
	    delete line;
	    if (v==endVector-1 && f == endField) // don't go beyond endField
		break;
	}
	startField = m_parentWindow->GetCommentBeforeId();
    }
    regfree(&re);
    return FALSE;
}

//
// Find a regular expression vertically in the vector field of the
// current pattern
//
int ReplaceDialog::findRegexVerticallyInPattern(const char *findString,
	int startVector, int startPos, int endVector, int , int leftCol,
	int rightCol, int caseSense, int *vector, int *pos, int *nChars)
{
    // Compile the regular expression, adding a leading ^, so that the match
    // must begin at the beginning of the string.  Since we won't have the
    // whole buffer worth of data to search, searching is controlled vector
    // by vector.  If it fails, simply return as if the expression was not
    // found (errors should be pre-checked before invoking this routine).
    char *findAtStartString = new char[strlen(EV_NS(findString))+2];// 81770 01-20-2004 MEM
    findAtStartString[0] = '^';
    strcpy(&findAtStartString[1], findString);
    regex_t re;
    if (regcomp(&re, findAtStartString,
	    (!caseSense ? REG_ICASE : 0) | REG_EXTENDED) != 0) {
	delete [] findAtStartString;
	return FALSE;
    }
    delete [] findAtStartString;

    // If startPos is beyond right edge of pattern or search area (leftCol,
    // rightCol), start the search at the next vector
    PatternData *patData = m_parentWindow->GetData();
    int maxPatWidth = maxPatternWidth(patData);
    if (startPos >= maxPatWidth || startPos >= rightCol) {
	startPos = leftCol;
	startVector++;
    }

    // Allocate a buffer to hold vertically organized vector alias data.
    // Use the maximum width of any header in the pattern group, leave
    // extra vector worth of space for string terminators.
    int bufWidth = Min(maxPatWidth, rightCol - leftCol);
    endVector = Min(endVector, patData->NVectors());
    int bufLength = Min(endVector - startVector,
	    VERT_SEARCH_BUF_LENGTH + MAX_VERT_SEARCH_MATCH) + 1;
    char *searchBuf = new char[bufWidth * bufLength];

    // Loop, re-filling buffer, re-using MAX_VERT_SEARCH_MATCH bytes from the
    // last fill (if available), and searching
    int bufTopVector = startVector;
    int startFetchVector = startVector;
    int startCol = startPos - leftCol;
    while(TRUE) {
	int bufEndVector = Min(endVector, bufTopVector + bufLength-1);
	int v=startFetchVector;
	for ( v=startFetchVector; v<bufEndVector; v++) {
	    // tasatrya, SPR155654, 02 June 2015
	    if (patData->NeedLoadVectors(v))
	    {
		LoadVectors(v);
	    }
	    char *vecString = patData->GetFieldString(v, patData->GetVectorField());
	    int i=leftCol;
	    for ( i=leftCol; vecString[i] != '\0' && i<rightCol; i++)
		searchBuf[(i-leftCol)*bufLength+v-bufTopVector] = vecString[i];
	    for (; i<bufWidth+leftCol; i++)
		searchBuf[(i-leftCol)*bufLength + v-bufTopVector] = '\0';
	    delete vecString;
	}

	// Add string terminators to stop regular expression search at the
	// end of the buffer
	for (int i=0; i<bufWidth; i++)
	    searchBuf[i*bufLength + v-bufTopVector] = '\0';

	// Search buffer for string
	int bufEndSearchVector = bufEndVector == endVector ? endVector :
		bufEndVector - MAX_VERT_SEARCH_MATCH;
	int bufNVectors = bufEndVector - bufTopVector;
	for (v=0; v<bufEndSearchVector-bufTopVector; v++) {
	    for (int col=startCol; col<bufWidth; col++) {
		regmatch_t pmatch[1];
		if (regexec(&re, &searchBuf[col*bufLength+v], 1, pmatch, 0)==0){
		    *vector = v + bufTopVector;
		    *pos = col + leftCol;
		    *nChars = pmatch[0].rm_eo - pmatch[0].rm_so;
		    delete [] searchBuf;
		    regfree(&re);
		    return TRUE;
		}
	    }
	    startCol = 0;
	}
	if (bufEndSearchVector == endVector)
	    break;

	// Re-use buffer entries for vectors which are still needed
	for (v=bufEndSearchVector; v<bufEndVector; v++)
	    for (int col=0; col<bufWidth; col++)
		searchBuf[col*bufLength + v-bufEndSearchVector] =
			searchBuf[col*bufLength + v-bufTopVector];
	bufTopVector = bufEndSearchVector;
	startFetchVector = bufEndVector;
    }
    delete [] searchBuf;
    regfree(&re);
    return FALSE;
}

//
// Define search order for fields and translation between menu search
// fields and actual data fields, i.e. PDFV_ALL_FIELDS successively
// returns all fields in the order the user sees them displayed, PDFV_COMMENT
// returns all three types of comment fields, and anything else just returns
// the same field as search field.  lastField should be passed as -1 on
// the first iteration, and the function value will return -1 when all
// fields indicated in searchField have been returned.
//
static inline int nextField(
			    int searchField, int startField, int lastField)
{
        if (lastField == -1) {
    	if (searchField == PDFV_ALL_FIELDS)
    	    return startField;
    	if (searchField == PDFV_COMMENT) {
    	    if (startField == PDFV_COMMENT_BEFORE || startField == PDFV_COMMENT ||
    		    startField == PDFV_COMMENT_AFTER)
    	    	return startField;
    	    return PDFV_COMMENT;
    	}
    	return searchField;
        }
        if (searchField == PDFV_ALL_FIELDS) {
    	if (lastField == PDFV_COMMENT_BEFORE) return PDFV_LABEL;
    	if (lastField == PDFV_LABEL) return PDFV_VECTOR;
    	if (lastField == PDFV_VECTOR) return PDFV_WFREF;
    	if (lastField == PDFV_WFREF) return PDFV_MICRO;
    	if (lastField == PDFV_MICRO) return PDFV_DSP;
        if (lastField == PDFV_DSP) return PDFV_SYNC;
        if (lastField == PDFV_SYNC) return PDFV_COMMENT;
    	if (lastField == PDFV_COMMENT) return PDFV_COMMENT_AFTER;
    	return -1;
        }
        if (searchField == PDFV_COMMENT) {
    	if (lastField == PDFV_COMMENT_BEFORE) return PDFV_COMMENT;
    	if (lastField == PDFV_COMMENT) return PDFV_COMMENT_AFTER;
    	return -1;
        }
        return -1;

}

//
// Return an allocated copy of "string" with newlines inserted every other
// character.  Why, you might well ask?  To make a string for vertical
// replacement, because the routines in patDisp.c are generalized to handle
// multi-column rectangular regions, where the newlines are needed to delimit
// the lines.
//
static char *addAlternateNewlines(const char *string)
{
    char *outString = new char[strlen(EV_NS(string))*2+1];// 81770 01-20-2004 MEM
    char *outPtr = outString;
    for (const char *c=string; *c != '\0'; c++) {
	*outPtr++ = *c;
	*outPtr++ = '\n';
    }
    if (outPtr != outString)	// back off trailing newline
	outPtr--;
    *outPtr = '\0';
    return outString;
}

//
// Return the maximum width (in columns) of all headers used in the currently
// loaded pattern (... since this information will not be available until a
// future version, it currently returns the maximum width of all headers
// registered in the pattern's group).
//
static int maxPatternWidth(PatternData *patData)
{
  int maxWidth = 1;  //152746, 0 causes it to crash.
  // 152746 restore max pat width functionality.
  if( ThePatApp && patData )
    {
      HeaderDataArray *hda =ThePatApp->GetHeaderDataArray( patData->GetDomainNumber() );    // get its domain header array
      if ( hda )  // walk thru the headers and get the NDataColumns
	{
	  int nn=0;
	  for ( nn=0; nn<hda->NumHeaders(); nn++)
	    {
	      HeaderData *hdx = hda->GetHeaderByIndex(nn);
	      if ( hdx )
		{
		  maxWidth = Max(maxWidth, hdx->NDataColumns());
		}
	    }
	}
    }
  return maxWidth;
}

//
// Keep a record of vertical replacements to keep new replacements from
// overlapping.  This is necessary, because vertical search proceeds down
// all searched columns simultaneously, so unlike in a horizontal search,
// you can not avoid encountering replaced data simply by resuming the
// search after the replacement (you would miss parallel matches in other
// columns).  The record of replacements is a simple array of the last
// vector modified by a replacement in each column of the pattern (since
// the object was created).
//
vertReplaceRecord::vertReplaceRecord()
{
    m_columns = NULL;
}
vertReplaceRecord::~vertReplaceRecord()
{
    if (m_columns != NULL)
	delete [] m_columns;
}
void vertReplaceRecord::mark(PatternData *patData, int column, int lastVector)
{
    if (m_columns == NULL) {
    	m_width = maxPatternWidth(patData);
    	m_columns = new int[m_width];
    	for (int i=0; i<m_width; i++)
	    m_columns[i] = 0;
    }
    m_columns[column] = lastVector;
}
int vertReplaceRecord::replaceAllowed(int vector, int column)
{
    return m_columns == NULL || m_columns[column] <= vector;
}


MSDIReplaceDialog::MSDIReplaceDialog()
{
  memset(m_fieldItems, 0, sizeof(Widget)*N_PAT_FIELD_MENU_ENTRIES );  // 151709 was N_MSDI_FIELD_MENU_ENTRIES
}

Widget MSDIReplaceDialog::initFieldMenu(Widget fieldMenu, int pat_arch_type)
{
  for (int i=0; i<N_PAT_FIELD_MENU_ENTRIES; i++)  // 151709 was N_MSDI_FIELD_MENU_ENTRIES
    {
        XmString s1;
	const char ** MSDIFieldMenuNames = GenericPatFieldMenuNames;

    	m_fieldItems[i] = XtVaCreateManagedWidget(MSDIFieldMenuNames[i],
                                                  xmPushButtonGadgetClass, fieldMenu, XmNlabelString,
                                                  s1=XmStringCreateSimple((char*)MSDIFieldMenuNames[i]), NULL);		// 32_to_64_porting
    	XmStringFree(s1);
    	XtAddCallback(m_fieldItems[i], XmNactivateCallback, fieldMenuCB, this);
    }
    return m_fieldItems[0];
}
int MSDIReplaceDialog::getSearchField()
{
    Widget selItem=NULL;
    XtVaGetValues(m_fieldOptMenu, XmNmenuHistory, &selItem, NULL);	// 32_to_64_porting
    for (int i=0; i<N_PAT_FIELD_MENU_ENTRIES; i++)
	if (m_fieldItems[i] == selItem)
	    return PATFieldMenuIDs[i];
    return PDFV_ALL_FIELDS;
}

