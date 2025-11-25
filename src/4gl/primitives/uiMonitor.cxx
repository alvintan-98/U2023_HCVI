////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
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
// Written by Mark Edel (MWE)
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    undo.cxx for the details.  -- Mark
//
// This file contains undo support code for attaching automatic undo
// functionality to commonly used Motif widgets.  For more information on
// using this code, see the file, USING, accompanying this source code.
//
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <X11/keysym.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/ToggleB.h>
#include <Xm/ToggleBG.h>
#include <Xm/List.h>
#include <Xm/RowColumn.h>
#include <Xm/PushB.h>
#include <Xm/PushBG.h>
#include <Xm/GadgetP.h>
#if XmVersion >= 2001
#include <Xm/ComboBox.h>
#include <Xm/DisplayP.h>
#endif
#include "undo.hxx"

// Continuable types of text replacement
enum textUndoTypes {BLOCK_REPLACE, ONE_CHAR_REPLACE, ONE_CHAR_INSERT,
	ONE_CHAR_DELETE};

// Equivalent of NO_CHECKSUM for widgetState (disables checksum checking in
// widgetUndoOp and widgetActivateUndoOp)
#define NO_WIDGET_CHECKSUM (widgetState *)1

// Character string constant declaring that the undo operation label should
// be empty (as opposed to NULL which means it should default to built-in
// widget-specific label, i.e. Undo List Selection or Undo Toggle).
#define NO_UNDO_LABEL (const char *)1

//
// Base class for widget-specific part of widget state storage (of course,
// almost everything is widget specific).  All of the functionality of the
// WidgetStates class and of the UndoList's automatic monitoring functions is
// defined here but mostly implemented in the widget-specific subclasses.
// The USING documentation describes these capabilities in general.
//
class widgetState {
protected:
    Widget widget;
    Boolean progChangesMonitored;
    char *undoLabel;
public:
    widgetState(Widget w);
    virtual ~widgetState();
    virtual void restore() = 0;
    virtual void activate() {}
    virtual void update() = 0;
    virtual int size() = 0;
    virtual widgetState *copy() = 0;
    virtual Boolean compare(widgetState *with) = 0;
    virtual Boolean compareCurrent();
    virtual void recordUndo(UndoList *undoList, int undoGroupID,
	    widgetState *checkAgainst=NULL, const char *undoLabel=NULL);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0) = 0;
    virtual unsigned short checksum(unsigned short lastSum=0) = 0;
    virtual void addProgChangeCBs(widgetState *expected) = 0;
    virtual void monitorActivate(UndoList *undoList) {monitorChanges(undoList);}
    virtual void monitorChanges(UndoList *undoList) = 0;
    virtual void monitorProgrammaticChanges(Boolean on=True);
    virtual Boolean checkForProgChanges();
    virtual const char *getUndoLabel() {return NULL;}
    void setUndoLabel(const char *label);
    static widgetState *create(Widget widget);
    Widget getWidget() {return widget;}
    const char *combineUndoLabel(const char *defaultLabel);
    friend class WidgetStates;
};

//
// Widget-specific state data and monitoring functions
//
class textWidgetState : public widgetState {
    char *text;
public:
    textWidgetState(Widget w);
    textWidgetState(textWidgetState &ws);
    virtual ~textWidgetState();
    virtual void restore();
    virtual void update();
    virtual void activate();
    virtual int size();
    virtual widgetState *copy();
    virtual Boolean compare(widgetState *with);
    virtual unsigned short checksum(unsigned short lastSum=0);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0);
    virtual void monitorChanges(UndoList *undoList);
    virtual void monitorActivate(UndoList *undoList);
    virtual void addProgChangeCBs(widgetState *expected);
    virtual const char *getUndoLabel()
	    {return combineUndoLabel("Text Field Entry");}
};

class listWidgetState : public widgetState {
    int selectedItemCount;
    int *selectedItemPositions;
    unsigned short itemChecksum;
public:
    listWidgetState(Widget w);
    listWidgetState(listWidgetState &ws);
    virtual ~listWidgetState();
    virtual void restore();
    virtual void activate();
    virtual void update();
    virtual int size();
    virtual widgetState *copy();
    virtual Boolean compare(widgetState *with);
    virtual unsigned short checksum(unsigned short lastSum=0);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0);
    virtual void monitorChanges(UndoList *undoList);
    virtual void monitorActivate(UndoList *undoList);
    virtual void addProgChangeCBs(widgetState *expected);
    virtual const char *getUndoLabel() {return combineUndoLabel("List Choice");}
};

class radioBoxWidgetState : public widgetState {
    Widget setTo;
public:
    radioBoxWidgetState(Widget w);
    radioBoxWidgetState(radioBoxWidgetState &ws);
    virtual void restore();
    virtual void update();
    virtual int size();
    virtual widgetState *copy();
    virtual Boolean compare(widgetState *with);
    virtual unsigned short checksum(unsigned short lastSum=0);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0);
    virtual void monitorChanges(UndoList *undoList);
    virtual void addProgChangeCBs(widgetState *expected);
    virtual const char *getUndoLabel()
	    {return combineUndoLabel("Button Choice");}
};

class optMenuWidgetState : public widgetState {
    Widget setTo;
public:
    optMenuWidgetState(Widget w);
    optMenuWidgetState(optMenuWidgetState &ws);
    virtual void restore();
    virtual void update();
    virtual Boolean compare(widgetState *with);
    virtual int size();
    virtual widgetState *copy();
    virtual unsigned short checksum(unsigned short lastSum=0);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0);
    virtual void monitorChanges(UndoList *undoList);
    virtual void addProgChangeCBs(widgetState *expected);
    virtual const char *getUndoLabel() {return combineUndoLabel("Menu Choice");}
};

class toggleBtnWidgetState : public widgetState {
    Boolean setTo;
public:
    toggleBtnWidgetState(Widget w);
    toggleBtnWidgetState(toggleBtnWidgetState &ws);
    virtual void restore();
    virtual void update();
    virtual int size();
    virtual widgetState *copy();
    virtual Boolean compare(widgetState *with);
    virtual unsigned short checksum(unsigned short lastSum=0);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0);
    virtual void monitorChanges(UndoList *undoList);
    virtual void addProgChangeCBs(widgetState *expected);
    static void toggleProgChangeCB(Widget, XtPointer, XtPointer);
    virtual const char *getUndoLabel() {return combineUndoLabel("Toggle");}
};

class comboBoxWidgetState : public widgetState {
    char *text;
public:
    comboBoxWidgetState(Widget w);
    comboBoxWidgetState(comboBoxWidgetState &ws);
    virtual ~comboBoxWidgetState();
    virtual void restore();
    virtual void update();
    virtual int size();
    virtual widgetState *copy();
    virtual Boolean compare(widgetState *with);
    virtual unsigned short checksum(unsigned short lastSum=0);
    virtual unsigned short checksumCurrent(unsigned short lastSum=0);
    virtual void monitorChanges(UndoList *undoList);
    virtual void addProgChangeCBs(widgetState *expected);
    virtual const char *getUndoLabel() {return combineUndoLabel("Entry");}
};

//
// Generic undo operation for resetting any supported type of widget
// to a given state.
//
class widgetUndoOp : public UndoOperation {
protected:
    unsigned short checksum;
    widgetState *toState;
    widgetState *dataState;
    virtual undoApplyResult Apply(UndoList*);
public:
    widgetUndoOp(widgetState *undoTo, unsigned short cksum,
	    widgetState *checkState, int group, const char *undoLabel);
    virtual ~widgetUndoOp();
};

//
// Generic undo operation for resetting a widget to a given state and then
// invoking its activate or default-action action.
//
class widgetActivateUndoOp : public widgetUndoOp {
    virtual undoApplyResult Apply(UndoList *undoList);
public:
    widgetActivateUndoOp(widgetState *undoTo, unsigned short cksum,
	    widgetState *update, int group, const char *undoLabel) :
	    widgetUndoOp(undoTo, cksum, update, group, undoLabel) {}
};

//
// Undo operation for a button and a group of passive widgets
//
class buttonUndoOp : public UndoOperation {
protected:
    unsigned short checksum;
    Widget button;
    WidgetStates toStates;
    WidgetStates *dataStates;
    virtual undoApplyResult Apply(UndoList*);
public:
    buttonUndoOp(Widget btn, WidgetStates *undoTo, unsigned short cksum,
	    WidgetStates *dataState, const char *undoLabel);
};

//
// Undo operation for undoing a text modification.  Unlike the generic version,
// only stores text changes, and can group contiguous keystrokes.
//
class textReplaceUndoOp : public UndoOperation {
    Widget widget;
    unsigned short checksum;
    int fromPos, toPos;
    char *deletedText;

    virtual undoApplyResult Apply(UndoList*);

public:
    textReplaceUndoOp(Widget w, int pos, const char *newText,
	    const char *oldText, int group);
    virtual ~textReplaceUndoOp();
};

// Structures for passing data to widget monitoring callbacks
struct textChangeClientData {
    UndoList *undoList;
    int lastGroupID;
    int lastOpType;
    int lastFromPos;
    int lastToPos;
};
struct undoClientData {
    UndoList *undoList;
    widgetState *undoTo;
};
struct btnUndoClientData {
    UndoList *undoList;
    WidgetStates *dataState;
    char *undoLabel;
};

static Widget getRadioBoxSetWidget(Widget rowCol);
static void setOptMenuItem(Widget item);
static void simulateButtonPress(Widget widget);
static void setListSelections(Widget list, int *positions, int nPositions);
static unsigned short checksumListItems(Widget list, unsigned short lastSum=0);
static unsigned short checksumListPositions(Widget list, int *positions,
	int nPositions, unsigned short lastSum=0);
static unsigned short checksumList(Widget list, unsigned short lastSum=0);
static void progChangeCB(Widget, XtPointer, XtPointer);
static void missedEventProgChangeCB(Widget, XtPointer, XtPointer);
static void missedEventChangeCB(Widget, XtPointer, XtPointer);
static void comboBoxChangeCB(Widget, XtPointer, XtPointer);
static void progPrechangeCB(Widget, XtPointer, XtPointer);
static void progPrechangeEH(Widget, XtPointer, XEvent*, Boolean*);
static void changeCB(Widget, XtPointer, XtPointer);
static void textChangeCB(Widget, XtPointer, XtPointer);
static void activateCB(Widget, XtPointer, XtPointer);
static void progChangeDestroyCB(Widget, XtPointer, XtPointer);
static void undoDestroyCB(Widget, XtPointer, XtPointer);
static void monWigetStateDestroyCB(Widget, XtPointer, XtPointer);
static void textChangeDestroyCB(Widget, XtPointer, XtPointer);
static Boolean checkForMissedEvent(Widget w);
static void listMissedEventEH(Widget, XtPointer, XEvent*, Boolean*);
static void updateProgChangeMonitoredStates(Widget w);
static void stateListAdd(widgetState ***list, widgetState *newPtr);
static void stateListRemove(widgetState ***list, widgetState *ws);
static widgetState *stateListGet(widgetState **list, Widget w);

// Lists of expected widget states (per programmatic change monitored widget)
// and list of widget states being monitored for programmatic changes.  Both
// sets of states are logically interdependent but are not directly linked
// because their complex relationship would have made unlinking them in the
// face of simultaneous widget destruction and deletion of monitored states
// too hairy and hard to test.  Instead, I throw cpu cycles at the problem
// and scan the lists when one needs to find the other.
//
// For each monitored widget, ExpectedWidgetStates stores the last
// non-programmatic change (which is all we have access to), so programmatic
// changes show up as an unexpected change.  MonitoredWidgetStates stores a
// list of all of the widget states being monitored which is searched and
// updated by the widget programmatic change detection callbacks.
static widgetState **ExpectedWidgetStates = NULL;
static widgetState **MonitoredWidgetStates = NULL;

//
// Monitor a widget and create an undo record when the user activates it.
// See USING for more information.
//
void UndoList::MonitorActivate(Widget w, const char *undoLabel)
{
    widgetState *ws = widgetState::create(w);
    ws->monitorProgrammaticChanges();
    ws->monitorActivate(this);
    ws->setUndoLabel(undoLabel);
    XtAddCallback(w, XmNdestroyCallback, monWigetStateDestroyCB, ws);
}

//
// Constructors and destructor for WidgetStates list, widgets may be passed as
// NULL, and states may be added later with Add member function.
//
WidgetStates::WidgetStates(Widget *widgets)
{
    int nWidgets = 0;
    if (widgets != NULL)
	for (Widget *w = widgets; *w != NULL; w++)
	    nWidgets++;
    states = new widgetState* [nWidgets+1];
    for (int i = 0; i < nWidgets; i++)
	states[i] = widgetState::create(widgets[i]);
    states[nWidgets] = NULL;
}
WidgetStates::WidgetStates(WidgetStates &ws)
{
    int nWidgets = 0;
    for (widgetState **state = ws.states; *state != NULL; state++)
	nWidgets++;
    states = new widgetState* [nWidgets+1];
    for (int i = 0; i < nWidgets; i++)
	states[i] = ws.states[i]->copy();
    states[nWidgets] = NULL;
}
WidgetStates::~WidgetStates()
{
    for (widgetState **state = states; *state != NULL; state++)
	delete *state;
    delete [] states;
}


//
// Go through all of the widgetState objects in the list
// and repeat the requested operation for each one.
//
void WidgetStates::Restore()
{
    for (widgetState **state = states; *state != NULL; state++)
	(*state)->restore();
}
void WidgetStates::Update()
{
    for (widgetState **state = states; *state != NULL; state++)
	(*state)->update();
}
unsigned short WidgetStates::Checksum(unsigned short lastSum)
{
    unsigned short newSum = lastSum;
    for (widgetState **state = states; *state != NULL; state++)
	newSum = (*state)->checksum(newSum);
    return newSum;
}
int WidgetStates::Size()
{
    int size = sizeof(WidgetStates) + sizeof(widgetState*);
    for (widgetState **state = states; *state != NULL; state++)
	size += (*state)->size() + sizeof(widgetState*);
    return size;
}

widgetState::widgetState(Widget w)
{
    widget = w;
    progChangesMonitored = False;
    undoLabel = NULL;
}

//
// Destructor for widgetState.  If this state was being monitored for
// programmatic changes, removes it from the global list.  Be careful when
// making modifications, because only indication that the MonitoredWidgetStates
// list is not being cleaned up properly will be slower and slower performance
// as more widgets are created and destroyed.
//
widgetState::~widgetState()
{
    if (progChangesMonitored)
	stateListRemove(&MonitoredWidgetStates, this);
    if (undoLabel != NULL && undoLabel != NO_UNDO_LABEL)
	free(undoLabel);
}

//
// Create an appropriate widgetState object for a given widget
//
widgetState *widgetState::create(Widget widget)
{
    WidgetClass wClass = XtClass(widget);
    if (wClass == xmTextWidgetClass || wClass == xmTextFieldWidgetClass)
	return new textWidgetState(widget);
    else if (wClass == xmListWidgetClass)
	return new listWidgetState(widget);
    else if (wClass == xmToggleButtonWidgetClass ||
	    wClass == xmToggleButtonGadgetClass)
	return new toggleBtnWidgetState(widget);
#if XmVersion >= 2001
    else if (wClass == xmComboBoxWidgetClass)
	return new comboBoxWidgetState(widget);
#endif
    else if (wClass == xmRowColumnWidgetClass) {
	unsigned char type;
	Boolean isRadio;
	XtVaGetValues(widget, XmNrowColumnType, &type, XmNradioBehavior,
		&isRadio, NULL);
	if (isRadio)
	    return new radioBoxWidgetState(widget);
	else if (type == XmMENU_OPTION)
	    return new optMenuWidgetState(widget);
	else
	{
	 fprintf(stderr, "WidgetState::create: Unknown rowColumn type\n");
	 return ( widgetState *) NULL;
	 }
    } else
        {
	fprintf(stderr, "WidgetState::create:  Only the following widget types "
		"are supported: XmText, XmTextField, XmList, XmToggleButton, "
		"radio box, option menu, and XmComboBox\n");
	return ( widgetState *) NULL;
	}
}

//
// Start or stop monitoring of programmatic changes for this widgetState.
// Note that stopping monitoring does not stop or remove the callbacks.
// They'll go on happily monitoring with on one noticing, until the widget
// is destroyed.  They won't, however, bother this widgetState, again.
//
void widgetState::monitorProgrammaticChanges(Boolean on)
{
    // If removal is requested, do that (note that callbacks are not removed,
    // the expected state is still tracked, but no widget state is found to
    // update when unexpected changes are found)
    if (!on) {
	if (progChangesMonitored) {
    	    stateListRemove(&MonitoredWidgetStates, this);
	    progChangesMonitored = False;
	}
	return;
    }

    // Make sure it's not already being monitored
    if (progChangesMonitored)
	return;

    // Attach the widget monitoring callbacks if that hasn't alreacy been done
    if (stateListGet(ExpectedWidgetStates, widget) == NULL) {
	widgetState *expected = create(widget);
	stateListAdd(&ExpectedWidgetStates, expected);
	XtAddCallback(widget, XmNdestroyCallback, progChangeDestroyCB,expected);
	addProgChangeCBs(expected);
    }

    // Add it to the list of monitored widgets and mark it as monitored
    stateListAdd(&MonitoredWidgetStates, this);
    progChangesMonitored = True;
}

//
// Generic recordUndo used by most widgetStates.  Generates a widgetUndoOp
// UndoOperation on undoList.
//
void widgetState::recordUndo(UndoList *undoList, int undoGroupID,
	widgetState *checkAgainst, const char *useUndoLabel)
{
    checkForProgChanges();
    if (this->compareCurrent())
	return;
    const char *label = useUndoLabel == NULL ? this->getUndoLabel() :
	    (useUndoLabel[0] == '\0' ? NULL : useUndoLabel);
    undoList->AddOp(new widgetUndoOp(this, this->checksumCurrent(),
	     checkAgainst, undoGroupID, label));
}

//
// Common compareCurrent which uses the subclass's existing compare and
// state acquisition.
//
Boolean widgetState::compareCurrent()
{
    widgetState *current = create(widget);
    Boolean result = compare(current);
    delete current;
    return result;
}

//
// Look for programmatic changes since the last user-initiated change and
// update the widget state if the widget is not in the state the monitoring
// callbacks expected.  Returns true if widgetState was updated for a
// programmatic change.  monitored widgetStates provide the illusion of always
// being up to date, but actually are not until questioned.
//
Boolean widgetState::checkForProgChanges()
{
    if (!progChangesMonitored)
	return False;
    widgetState *expected = stateListGet(ExpectedWidgetStates, widget);
    if (expected == NULL) {
	fprintf(stderr, "widgetState: assert failure in checkForProgChanges\n");
	return False;
    }
    if (!expected->compareCurrent()) {
//	printf("prog change detected in checkForProgChanges for widget %x\n",
//		widget);
	update();
    }
    return True;
}

//
// Return a default label if user has not specified an undo label
//
const char *widgetState::combineUndoLabel(const char *defaultLabel)
{
    if (undoLabel == NULL)
	return defaultLabel;
    if (undoLabel == NO_UNDO_LABEL)
	return NULL;
    return undoLabel;
}

//
// Set a label to be shown on the undo command when widget undo data is
// the next item to be undone.  NULL means use default label for widget type,
// the empty string means leave blank.
//
void widgetState::setUndoLabel(const char *label)
{
    if (undoLabel && undoLabel != NO_UNDO_LABEL)
    {
        free(undoLabel);
    }
    if (label == NULL)
	undoLabel = NULL;
    else
	undoLabel = strdup(label);
}

//
// Widget-specific parts of widget state.  These fetch, copy, compare, restore
// widget data such that the program will see the changes made by the user, and
// use whatever means possible to implement the various kinds of monitoring
// that is expected of them.  More details on monitoring can be found with the
// callbacks and event handlers that do the monitoring.  Here we just attach
// them.
//
toggleBtnWidgetState::toggleBtnWidgetState(Widget w) : widgetState(w)
{
    setTo = XmToggleButtonGetState(w);
}

toggleBtnWidgetState::toggleBtnWidgetState(toggleBtnWidgetState &ws) :
	widgetState(ws.widget)
{
    setTo = ws.setTo;
}

void toggleBtnWidgetState::restore()
{
    checkForProgChanges();
    XmToggleButtonSetState(widget, setTo, True);
}

void toggleBtnWidgetState::update()
{
    setTo = XmToggleButtonGetState(widget);
}

Boolean toggleBtnWidgetState::compare(widgetState *with)
{
    checkForProgChanges();
    return ((toggleBtnWidgetState *)with)->widget == widget &&
	    ((toggleBtnWidgetState *)with)->setTo == setTo;
}

widgetState *toggleBtnWidgetState::copy()
{
    checkForProgChanges();
    return (widgetState *)new toggleBtnWidgetState(*this);
}

int toggleBtnWidgetState::size()
{
    return sizeof(toggleBtnWidgetState);
}

unsigned short toggleBtnWidgetState::checksumCurrent(unsigned short lastSum)
{
    return UndoOperation::ChecksumString(XmToggleButtonGetState(widget) ?
	    "1" : "0", lastSum);
}

unsigned short toggleBtnWidgetState::checksum(unsigned short lastSum)
{
    checkForProgChanges();
    return UndoOperation::ChecksumString(setTo ? "1" : "0", lastSum);
}

void toggleBtnWidgetState::addProgChangeCBs(widgetState *expected)
{
    XtAddCallback(widget, XmNvalueChangedCallback,
	    toggleBtnWidgetState::toggleProgChangeCB, expected);
}

void toggleBtnWidgetState::monitorChanges(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);
    XtAddCallback(widget, XmNvalueChangedCallback, changeCB, ucd);
}

textWidgetState::textWidgetState(Widget w) : widgetState(w)
{
    text = XmTextGetString(w);
}

textWidgetState::textWidgetState(textWidgetState &ws) : widgetState(ws.widget)
{
    text = XtNewString(ws.text);
}

textWidgetState::~textWidgetState()
{
    XtFree(text);
}

void textWidgetState::restore()
{
    checkForProgChanges();
    XmTextSetString(widget, text);
    XmTextSetInsertionPosition(widget, strlen(text));
}

void textWidgetState::activate()
{
    XtCallActionProc(widget, "activate", NULL, NULL, 0);
}

void textWidgetState::update()
{
    XtFree(text);
    text = XmTextGetString(widget);
}

widgetState *textWidgetState::copy()
{
    checkForProgChanges();
    return (widgetState *)new textWidgetState(*this);
}

int textWidgetState::size()
{
    checkForProgChanges();
    return sizeof(textWidgetState) + strlen(text) + 1;
}

Boolean textWidgetState::compare(widgetState *with)
{
    checkForProgChanges();
    return ((textWidgetState *)with)->widget == widget && !strcmp(text,
	    ((textWidgetState *)with)->text);
}

unsigned short textWidgetState::checksumCurrent(unsigned short lastSum)
{
    char *curText = XmTextGetString(widget);
    unsigned short cksum = UndoOperation::ChecksumString(curText, lastSum);
    XtFree(curText);
    return cksum;
}

unsigned short textWidgetState::checksum(unsigned short lastSum)
{
    checkForProgChanges();
    return UndoOperation::ChecksumString(text, lastSum);
}

void textWidgetState::addProgChangeCBs(widgetState *pc)
{
    XtAddCallback(widget, XmNmodifyVerifyCallback, progPrechangeCB, pc);
    XtAddCallback(widget, XmNvalueChangedCallback, progChangeCB, pc);
}

void textWidgetState::monitorActivate(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);
    XtAddCallback(widget, XmNactivateCallback, activateCB, ucd);
}

void textWidgetState::monitorChanges(UndoList *undoList)
{
    // Create a structure to pass arguments to the callbacks
    textChangeClientData *tcd = new textChangeClientData;
    tcd->undoList = undoList;
    tcd->lastGroupID = -1;
    tcd->lastOpType = BLOCK_REPLACE;
    tcd->lastFromPos = -1;
    tcd->lastToPos = -1;
    XtAddCallback(widget, XmNdestroyCallback, textChangeDestroyCB, tcd);

    // Attach callback for monitoring widget
    XtAddCallback(widget, XmNmodifyVerifyCallback, textChangeCB, tcd);
}

radioBoxWidgetState::radioBoxWidgetState(Widget w) : widgetState(w)
{
    setTo = getRadioBoxSetWidget(w);
}

radioBoxWidgetState::radioBoxWidgetState(radioBoxWidgetState &ws) :
	widgetState(ws.widget)
{
    setTo = ws.setTo;
}

void radioBoxWidgetState::restore()
{
    // Set the state of the widget with notify so the program will see the
    // change.  If the set widget is NULL, we don't know which one is set, so
    // search and unset whatever's set.
    checkForProgChanges();
    if (setTo == NULL) {
	Cardinal nChildren;
	WidgetList children;
	XtVaGetValues(widget, XmNnumChildren, &nChildren, XmNchildren,
		&children, NULL);
	for (int c = 0; c < nChildren; c++)
	    if ((XtClass(children[c]) == xmToggleButtonWidgetClass ||
		    XtClass(children[c]) == xmToggleButtonGadgetClass) &&
		    XmToggleButtonGetState(children[c]))
		XmToggleButtonSetState(children[c], False, True);
    } else
    	XmToggleButtonSetState(setTo, True, True);
}

void radioBoxWidgetState::update()
{
    setTo = getRadioBoxSetWidget(widget);
}

widgetState *radioBoxWidgetState::copy()
{
    checkForProgChanges();
    return (widgetState *)new radioBoxWidgetState(*this);
}

int radioBoxWidgetState::size()
{
    return sizeof(radioBoxWidgetState);
}

Boolean radioBoxWidgetState::compare(widgetState *with)
{
    checkForProgChanges();
    return ((radioBoxWidgetState *)with)->widget == widget && setTo ==
	    ((radioBoxWidgetState *)with)->setTo;
}

unsigned short radioBoxWidgetState::checksumCurrent(unsigned short lastSum)
{
    Widget current = getRadioBoxSetWidget(widget);
    return UndoOperation::ChecksumData(&current, sizeof(Widget), lastSum);
}

unsigned short radioBoxWidgetState::checksum(unsigned short lastSum)
{
    checkForProgChanges();
    return UndoOperation::ChecksumData(&setTo, sizeof(Widget), lastSum);
}

void radioBoxWidgetState::addProgChangeCBs(widgetState *pc)
{
    Cardinal nChildren;
    WidgetList children;
    XtVaGetValues(widget, XmNnumChildren, &nChildren, XmNchildren, &children,
	    NULL);
    XtInsertEventHandler(widget, ButtonPressMask | KeyPressMask, True,
	    progPrechangeEH, pc, XtListHead); // For gadgets
    for (int c = 0; c < nChildren; c++) {
	if (XtClass(children[c]) == xmToggleButtonWidgetClass ||
		XtClass(children[c]) == xmToggleButtonGadgetClass) {
	    XtAddCallback(children[c], XmNvalueChangedCallback,progChangeCB,pc);
	    if (XtClass(children[c]) == xmToggleButtonWidgetClass)
		XtInsertEventHandler(children[c], ButtonPressMask |
			KeyPressMask, True, progPrechangeEH, pc, XtListHead);
	}
    }
}

void radioBoxWidgetState::monitorChanges(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);

    // Attach change callback to the toggle buttons in the box
    Cardinal nChildren;
    WidgetList children;
    XtVaGetValues(widget, XmNnumChildren, &nChildren, XmNchildren, &children,
	    NULL);
    for (int c = 0; c < nChildren; c++)
	if (XtClass(children[c]) == xmToggleButtonWidgetClass ||
		XtClass(children[c]) == xmToggleButtonGadgetClass)
	    XtAddCallback(children[c], XmNvalueChangedCallback, changeCB, ucd);
}

optMenuWidgetState::optMenuWidgetState(Widget w) : widgetState(w)
{
    XtVaGetValues(w, XmNmenuHistory, &setTo, NULL);
}

optMenuWidgetState::optMenuWidgetState(optMenuWidgetState &ws) :
	widgetState(ws.widget)
{
    setTo = ws.setTo;
}

void optMenuWidgetState::restore()
{
    checkForProgChanges();
    Widget wasSetTo;
    XtVaGetValues(widget, XmNmenuHistory, &wasSetTo, NULL);
    if (setTo != wasSetTo)
    	setOptMenuItem(setTo);
}

void optMenuWidgetState::update()
{
    XtVaGetValues(widget, XmNmenuHistory, &setTo, NULL);
}

widgetState *optMenuWidgetState::copy()
{
    checkForProgChanges();
    return (widgetState *)new optMenuWidgetState(*this);
}

int optMenuWidgetState::size()
{
    return sizeof(optMenuWidgetState);
}

Boolean optMenuWidgetState::compare(widgetState *with)
{
    checkForProgChanges();
    return ((optMenuWidgetState *)with)->widget == widget && setTo ==
	    ((optMenuWidgetState *)with)->setTo;
}

unsigned short optMenuWidgetState::checksumCurrent(unsigned short lastSum)
{
    Widget current;
    XtVaGetValues(widget, XmNmenuHistory, &current, NULL);
    return UndoOperation::ChecksumData(&current, sizeof(Widget), lastSum);
}

unsigned short optMenuWidgetState::checksum(unsigned short lastSum)
{
    checkForProgChanges();
    return UndoOperation::ChecksumData(&setTo, sizeof(Widget), lastSum);
}

void optMenuWidgetState::addProgChangeCBs(widgetState *pc)
{
    Widget menuPane;
    XtVaGetValues(widget, XmNsubMenuId, &menuPane, NULL);
    Cardinal nChildren;
    WidgetList children;
    XtVaGetValues(menuPane, XmNnumChildren, &nChildren, XmNchildren, &children,
	    NULL);
    XtAddCallback(XtParent(menuPane), XmNpopupCallback, progPrechangeCB, pc);
    for (int c = 0; c < nChildren; c++)
	if (XtClass(children[c]) == xmPushButtonWidgetClass ||
		XtClass(children[c]) == xmPushButtonGadgetClass)
	    XtAddCallback(children[c], XmNactivateCallback, progChangeCB, pc);
}

void optMenuWidgetState::monitorChanges(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);
    Widget menuPane;
    XtVaGetValues(widget, XmNsubMenuId, &menuPane, NULL);
    Cardinal nChildren;
    WidgetList children;
    XtVaGetValues(menuPane, XmNnumChildren, &nChildren, XmNchildren, &children,
	    NULL);
    for (int c = 0; c < nChildren; c++)
	if (XtClass(children[c]) == xmPushButtonWidgetClass ||
		XtClass(children[c]) == xmPushButtonGadgetClass)
	    XtAddCallback(children[c], XmNactivateCallback, changeCB, ucd);
}

listWidgetState::listWidgetState(Widget w) : widgetState(w)
{
    selectedItemPositions = NULL;
    selectedItemCount = 0;
    XmListGetSelectedPos(w, &selectedItemPositions, &selectedItemCount);
    itemChecksum = checksumListItems(w);
}

listWidgetState::listWidgetState(listWidgetState &ws) : widgetState(ws.widget)
{
    selectedItemCount = ws.selectedItemCount;
    if (selectedItemCount != 0) {
	selectedItemPositions = (int *)XtMalloc(selectedItemCount*sizeof(int));
	memcpy(selectedItemPositions, ws.selectedItemPositions,
		selectedItemCount * sizeof(int));
    } else
	selectedItemPositions = NULL;
    itemChecksum = ws.itemChecksum;
}

listWidgetState::~listWidgetState()
{
    if (selectedItemPositions != NULL)
    	XtFree((char *)selectedItemPositions);
}

void listWidgetState::restore()
{
    checkForProgChanges();
    setListSelections(widget, selectedItemPositions, selectedItemCount);
}

void listWidgetState::activate()
{
    // Call the ListKbdActivate action to simulate Return key pressed.  This
    // has the nasty side effect of selecting the cursor item, which means that
    // it breaks down on the 0 selected item case.  It works in all the other
    // cases because XmListSelectPos, used above to make the selections, leaves
    // the cursor at the last selected position.  Given that users have to be
    // very savy at Motif to achieve an empty list with a default action in the
    // first place, and the alternative is some dangerous exploiting of Motif
    // internals, I'm just going to document it and leave it be (MWE).
    XtCallActionProc(widget, "ListKbdActivate", NULL, NULL, 0);
}

void listWidgetState::update()
{
    if (selectedItemPositions != NULL)
    	XtFree((char *)selectedItemPositions);
    if (!XmListGetSelectedPos(widget, &selectedItemPositions,
	    &selectedItemCount)) {
	selectedItemPositions = NULL;
	selectedItemCount = 0;
    }
}

widgetState *listWidgetState::copy()
{
    checkForProgChanges();
    return (widgetState *)new listWidgetState(*this);
}

int listWidgetState::size()
{
    checkForProgChanges();
    return sizeof(listWidgetState) + selectedItemCount * sizeof(int);
}

Boolean listWidgetState::compare(widgetState *with)
{
    checkForProgChanges();
    listWidgetState *withList = (listWidgetState *)with;
    if (withList->widget != widget ||
	    withList->selectedItemCount != selectedItemCount)
	return False;
    for (int i = 0; i < selectedItemCount; i++)
	if (selectedItemPositions[i] != withList->selectedItemPositions[i])
	    return False;
    return True;
}

unsigned short listWidgetState::checksumCurrent(unsigned short lastSum)
{
    return checksumList(widget, lastSum);
}

unsigned short listWidgetState::checksum(unsigned short lastSum)
{
    checkForProgChanges();
    return checksumListPositions(widget, selectedItemPositions,
	    selectedItemCount, lastSum);
}

void listWidgetState::addProgChangeCBs(widgetState *pc)
{
    XtInsertEventHandler(widget, ButtonPressMask | KeyPressMask, True,
	    progPrechangeEH, pc, XtListHead);
    XtInsertEventHandler(widget, KeyPressMask, True,
	    listMissedEventEH, NULL, XtListHead);
    XtAddCallback(widget, XmNmultipleSelectionCallback, missedEventProgChangeCB,
	    pc);
    XtAddCallback(widget, XmNbrowseSelectionCallback, missedEventProgChangeCB,
	    pc);
    XtAddCallback(widget, XmNextendedSelectionCallback, missedEventProgChangeCB,
	    pc);
}

void listWidgetState::monitorChanges(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtInsertEventHandler(widget, KeyPressMask, True,
	    listMissedEventEH, NULL, XtListHead);
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);
    XtAddCallback(widget, XmNmultipleSelectionCallback,missedEventChangeCB,ucd);
    XtAddCallback(widget, XmNbrowseSelectionCallback, missedEventChangeCB, ucd);
    XtAddCallback(widget, XmNextendedSelectionCallback,missedEventChangeCB,ucd);
}

void listWidgetState::monitorActivate(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);
    XtAddCallback(widget, XmNdefaultActionCallback, activateCB, ucd);
}

#if XmVersion >= 2001
comboBoxWidgetState::comboBoxWidgetState(Widget w) : widgetState(w)
{
    text = XmTextGetString(XtNameToWidget(w, "*Text"));
}

comboBoxWidgetState::comboBoxWidgetState(comboBoxWidgetState &ws) :
	widgetState(ws.widget)
{
    widget = ws.widget;
    progChangesMonitored = False;
    text = XtNewString(ws.text);
}

comboBoxWidgetState::~comboBoxWidgetState()
{
    XtFree(text);
}

void comboBoxWidgetState::restore()
{
    checkForProgChanges();
    Widget textW = XtNameToWidget(widget, "*Text");
    XmTextSetString(textW, text);
    XmTextSetInsertionPosition(textW, strlen(text));
    XtCallActionProc(widget, "CBActivate", NULL, NULL, 0);
}

void comboBoxWidgetState::update()
{
    XtFree(text);
    text = XmTextGetString(XtNameToWidget(widget, "*Text"));
}

widgetState *comboBoxWidgetState::copy()
{
    checkForProgChanges();
    return (widgetState *)new comboBoxWidgetState(*this);
}

int comboBoxWidgetState::size()
{
    checkForProgChanges();
    return sizeof(comboBoxWidgetState) + strlen(text) + 1;
}

Boolean comboBoxWidgetState::compare(widgetState *with)
{
    checkForProgChanges();
    return ((comboBoxWidgetState *)with)->widget == widget && !strcmp(text,
	    ((comboBoxWidgetState *)with)->text);
}

unsigned short comboBoxWidgetState::checksumCurrent(unsigned short lastSum)
{
    char *curText = XmTextGetString(XtNameToWidget(widget, "*Text"));
    unsigned short cksum = UndoOperation::ChecksumString(curText, lastSum);
    XtFree(curText);
    return cksum;
}

unsigned short comboBoxWidgetState::checksum(unsigned short lastSum)
{
    checkForProgChanges();
    return UndoOperation::ChecksumString(text, lastSum);
}

void comboBoxWidgetState::addProgChangeCBs(widgetState *pc)
{
    Widget textW = XtNameToWidget(widget, "*Text");
    XtAddCallback(textW, XmNmodifyVerifyCallback, progPrechangeCB, pc);
    XtAddCallback(textW, XmNvalueChangedCallback, progChangeCB, pc);
    XtAddCallback(widget, XmNselectionCallback, progChangeCB, pc);
}

void comboBoxWidgetState::monitorChanges(UndoList *undoList)
{
    undoClientData *ucd = new undoClientData;
    ucd->undoList = undoList;
    ucd->undoTo = this;
    XtAddCallback(widget, XmNdestroyCallback, undoDestroyCB, ucd);
    XtAddCallback(widget, XmNselectionCallback, comboBoxChangeCB, ucd);
}
#endif

//
// Constructor and destructor for widgetUndoOp
//
widgetUndoOp::widgetUndoOp(widgetState *undoTo, unsigned short cksum,
	widgetState *checkState, int group, const char *undoLabel) :
	UndoOperation(undoTo->size() + sizeof(widgetUndoOp), group, undoLabel)
{
    toState = undoTo->copy();
    checksum = cksum;
    dataState = checkState;
}
widgetUndoOp::~widgetUndoOp()
{
    delete toState;
}

//
// Undo Apply routine for widgetUndoOp.  Checks the stored checksum against
// the widget state holding our (or the caller's) best guess at the state of
// the data represented by the widget, and if it's ok, restores the widget
// to the state stored in the widgetUndoOp record.
//
undoApplyResult widgetUndoOp::Apply(UndoList *undoList)
{
    // Save the current widget state for producing the redo record
    widgetState *current = widgetState::create(toState->getWidget());

    // Verify that the widget state matches the expected state of the data at
    // the time of recording (for change monitoring, this could be the current
    // state, but this routine is also used for recordUndo where it will more
    // likely be used in a manner similar to activation, where the user can
    // change the widget without applying and the checksums would no longer
    // match) If the checksum doesn't match, don't apply the operation and dump
    // the remainder of the undo list because the contents can no longer be
    // trusted.
    if (dataState != NO_WIDGET_CHECKSUM && checksum != (dataState == NULL ?
	    toState->checksumCurrent() : dataState->checksum())) {
//	printf("Checksum Mismatch!\n");
	delete current;
	return UNDO_ABORT;
    }

    // Restore the widget state
    toState->restore();

    // Focus to the changed widget to highlight the change
    XmProcessTraversal(toState->getWidget(), XmTRAVERSE_CURRENT);

    // Record redo.  The undo recording callbacks are all set up to short-
    // circuit recording during undo/redo so that it can be done here where
    // it's easy to reproduce the original undo groupID
    undoList->AddOp(new widgetUndoOp(current, toState->checksum(),
	    dataState, GetGroupID(), NULL));
    delete current;

    // Update our idea of the state the data represented by the widget is in.
    if (dataState != NULL && dataState != NO_WIDGET_CHECKSUM)
	dataState->update();
    return UNDO_SUCCESS;
}

//
// Undo Apply routine for widgetActivateUndoOp.  Same as widgetUndoOp, but
// invokes the widget's activation callbacks after the widget's state is
// restored.
//
undoApplyResult widgetActivateUndoOp::Apply(UndoList *undoList)
{
    // Apply the changes  (same as widgetUndoOp::Apply, see comments there)
    widgetState *current = widgetState::create(toState->getWidget());
    if (dataState != NO_WIDGET_CHECKSUM && checksum != (dataState == NULL ?
	    toState->checksumCurrent() : dataState->checksum())) {
//	printf("Checksum Mismatch!\n");
	delete current;
	return UNDO_ABORT;
    }
    toState->restore();
    XmProcessTraversal(toState->getWidget(), XmTRAVERSE_CURRENT);
    undoList->AddOp(new widgetActivateUndoOp(current, toState->checksum(),
	    dataState, GetGroupID(), NULL));
    delete current;
    if (dataState != NULL && dataState != NO_WIDGET_CHECKSUM)
	dataState->update();

    // Invoke the widget's activation callbacks
    toState->activate();
    return UNDO_SUCCESS;
}

//
// Create a buttonUndoOp UndoOperation.  No groupID, because it's generated
// and processed internally to the undo package, and so can never be grouped.
//
buttonUndoOp::buttonUndoOp(Widget btn, WidgetStates *undoTo,
	unsigned short cksum, WidgetStates *dataState, const char *undoLabel) :
	toStates(*undoTo)
{
    SetSize(undoTo->Size() + sizeof(buttonUndoOp));

    checksum = cksum;
    dataStates = dataState;
    button = btn;

    // Label the undo operation in the menu with the name of the button
    // if the user did not provide an undo label
    if (undoLabel == NULL) {
	XmString labelString;
	XtVaGetValues(btn, XmNlabelString, &labelString, NULL);
	char *string;
	XmStringGetLtoR(labelString, XmFONTLIST_DEFAULT_TAG, &string);
	SetLabel(string);
	XtFree(string);
    } else if (undoLabel[0] == '\0')
	SetLabel(NULL);
    else
	SetLabel(undoLabel);
}

//
// Undo Apply routine for buttonUndoOp.  Checks the stored checksum against
// the modeled states of all of the listed widgets, and if the data matches,
// restores them all to the state stored in the undo record and simulates a
// button press to the monitored button.
//
undoApplyResult buttonUndoOp::Apply(UndoList *undoList)
{
    // Save the current widget states for producing the redo record
    WidgetStates current = toStates;
    current.Update();

    // Verify that the widget states match the data state at the time of
    // recording.  If they don't, don't apply the operation and dump the
    // remainder of the undo list because the contents can no longer be trusted.
    if (checksum != dataStates->Checksum()) {
//	printf("  checksum mismatch applying button undo op\n");
	return UNDO_ABORT;
    }

    // Restore the widget states
    toStates.Restore();

    // Activate the button
    simulateButtonPress(button);

    // Record redo.  The Restore call above triggers recognition as a
    // programmatic change, so buttonCB sees no change and doesn't record.
    undoList->AddOp(new buttonUndoOp(button, &current, toStates.Checksum(),
	    dataStates, ""));

    // Update our guess at the state of the underlying data
    dataStates->Update();
    return UNDO_SUCCESS;
}

//
// Modify-verify callback for recording incremental changes to text
//
void textChangeCB(Widget w, XtPointer clientData, XtPointer callData)
{
    // // Ignore programmatic changes
    XmTextVerifyPtr vp = (XmTextVerifyPtr)callData;
    if (vp->event == NULL)
	return;

    // If this is a single character insert/delete/replace, see if it continues
    // the last undo operation.  If so, put it in the same group.
    textChangeClientData *tcd = (textChangeClientData *)clientData;
    int charsDeleted = vp->endPos - vp->startPos;
    const char *newText = vp->text->ptr==NULL ? "" : vp->text->ptr;
    int charsInserted = strlen(newText);
    int newType = BLOCK_REPLACE;
    if (charsInserted == 1 && charsDeleted > 0)
	newType = ONE_CHAR_REPLACE;
    else if (charsInserted == 1 && charsDeleted == 0)
	newType = ONE_CHAR_INSERT;
    else if (charsInserted == 0 && charsDeleted == 1)
	newType = ONE_CHAR_DELETE;
    int oldType = tcd->lastOpType;
    int groupID;
    if (    // normal sequential character insertion
    	    (oldType == ONE_CHAR_INSERT || oldType == ONE_CHAR_REPLACE)
    	     && newType == ONE_CHAR_INSERT && vp->startPos == tcd->lastToPos ||
	    // overstrike mode replacement
	    oldType == ONE_CHAR_REPLACE && newType == ONE_CHAR_REPLACE &&
    	    vp->startPos == tcd->lastToPos ||
	    // forward or reverse delete
    	    oldType == ONE_CHAR_DELETE && newType == ONE_CHAR_DELETE &&
    	    (vp->startPos == tcd->lastFromPos ||
	     vp->startPos == tcd->lastFromPos-1)) {
	groupID = tcd->lastGroupID;
    } else
	groupID = newType==BLOCK_REPLACE ? 0 : tcd->undoList->GetUndoGroupID();
    tcd->lastGroupID = groupID;
    tcd->lastOpType = newType;
    tcd->lastFromPos = vp->startPos;
    tcd->lastToPos = vp->startPos + charsInserted;

    // Create a new undo record
    int oldLen = charsDeleted;
    char *oldText = new char [MB_CUR_MAX*oldLen + 1];
    XmTextGetSubstring(w, vp->startPos, oldLen, MB_CUR_MAX*oldLen+1, oldText);
    tcd->undoList->AddOp(new textReplaceUndoOp(w, vp->startPos,
	    newText, oldText, groupID));
    delete [] oldText;
}

//
// Apply method for text replacement undo operation
//
undoApplyResult textReplaceUndoOp::Apply(UndoList *undoList)
{
    // Checksum the text to be replaced and make sure it matches the text
    // this undo operation will delete.  If not, abort the undo operation
    int len = toPos - fromPos;
    char *curText = new char [MB_CUR_MAX*len + 1];
    XmTextGetSubstring(widget, fromPos, len, MB_CUR_MAX*len+1, curText);
    unsigned short cksum = ChecksumString(curText);
    if (cksum != checksum) {
	delete [] curText;
	return UNDO_ABORT;
    }

    // Replace the text in the text widget
    XmTextReplace(widget, fromPos, toPos, deletedText);
    XmTextSetInsertionPosition(widget, fromPos+strlen(deletedText));

    // Focus to the changed widget to highlight the change
    XmProcessTraversal(widget, XmTRAVERSE_CURRENT);

    // Record redo.  The undo recording callback handled this automatically
    // quite well, except very occasionally it chose to group differently, so
    // I moved redo recording here to preserve the groupID. (MWE)
    undoList->AddOp(new textReplaceUndoOp(widget, fromPos,
	    deletedText, curText, GetGroupID()));

    delete [] curText;
    return UNDO_SUCCESS;
}

//
// Constructor and destructor for textReplaceUndoOp.  Constructor takes
// modification data as supplied by the text widget, and copies strings
// and generates to create the record.
//
textReplaceUndoOp::textReplaceUndoOp(Widget w, int pos, const char *newText,
	const char *oldText, int group) : UndoOperation(
	sizeof(textReplaceUndoOp) + strlen(oldText) + 1, group, "Typing")
{
    widget = w;
    checksum = ChecksumString(newText);
    fromPos = pos;
    toPos = pos + strlen(newText);
    deletedText = strdup(oldText);
}
textReplaceUndoOp::~textReplaceUndoOp()
{
    free(deletedText);
}
static void textChangeDestroyCB(Widget, XtPointer clientData, XtPointer)
{
    delete (textChangeClientData *)clientData;
}
static void undoDestroyCB(Widget, XtPointer clientData, XtPointer)
{
    delete (undoClientData *)clientData;
}
static void monWigetStateDestroyCB(Widget, XtPointer clientData, XtPointer)
{
    widgetState *monitoredState = (widgetState *)clientData;
    stateListRemove(&MonitoredWidgetStates, monitoredState);
    delete monitoredState;
}
static void progChangeDestroyCB(Widget, XtPointer clientData, XtPointer)
{
    widgetState *expected = (widgetState *)clientData;
    stateListRemove(&ExpectedWidgetStates, expected);
    delete expected;
}

//
// Generic callback for state change undo recording
//
static void changeCB(Widget, XtPointer clientData, XtPointer callData)
{
    // Ignore programmatic changes
    if (((XmAnyCallbackStruct *)callData)->event == NULL)
	return;

    // Don't record if nothing has changed
    undoClientData *ucd = (undoClientData *)clientData;
    if (ucd->undoTo->compareCurrent())
	return;

    // Create an undo record for the change which will undo and update undoTo
    ucd->undoList->AddOp(new widgetUndoOp(ucd->undoTo,
	    ucd->undoTo->checksumCurrent(), ucd->undoTo, 0,
	    ucd->undoTo->getUndoLabel()));

    // Update undoTo so the next change will undo to this state (or to the next
    // programmatic change if that's being monitored, too)
    ucd->undoTo->update();
}

//
// Generic callback routine to be hung on a callback which gets called
// before a possible user change to widget to look for possible programmatic
// changes.  If the widget state doesn't match the last one recorded in
// the last modification callback (usually progChangeCB), assumes that a
// programmatic change occured since then and updates any widgetStates which
// want updates with programmatic changes.
//
static void progPrechangeCB(Widget, XtPointer clientData, XtPointer)
{
    widgetState *expected = (widgetState *)clientData;
    if (!expected->compareCurrent()) {
	expected->update();
	updateProgChangeMonitoredStates(expected->getWidget());
    }
}

//
// Generic event handler for button and key presses in widgets monitored for
// programmatic changes.  Same as progPrechangeCB except written as an event
// handler for widgets which don't have an accessible callback which gets
// called before a change to the widget's state.  The assumption is that every
// user change begins with a button or keypress (I hope this is true).
// Compares widget state with last recorded modification (usually recorded by
// progChangeCB), and updates the monitored state if the change was not
// expected and was therefore made programmatically.
//
static void progPrechangeEH(Widget, XtPointer clientData, XEvent*, Boolean*)
{
    widgetState *expected = (widgetState *)clientData;
    if (!expected->compareCurrent()) {
	expected->update();
	updateProgChangeMonitoredStates(expected->getWidget());
    }
}

//
// Generic callback routine to be attached to valueChanged and activate type
// callbacks, for discovering programmatic changes.  Works in conjunction with
// progPrechangeCB (or widget-specific equivalent).  Records user changes in
// expectedState, so unexpected changes can be identified as programmatic.
//
static void progChangeCB(Widget, XtPointer clientData, XtPointer callData)
{
    if (((XmAnyCallbackStruct *)callData)->event != NULL)
	((widgetState *)clientData)->update();
}

//
// Callback routine attached to valueChanged callback of toggle button widgets
// for discovering programmatic changes.  Works without progPrechangeCB or EH
// because there's no appropriate CB and EH can't be attached to the toggle
// button gadget.  Since the toggle button can have only two states, though,
// it's not hard to deduce what the value was before the change.
//
void toggleBtnWidgetState::toggleProgChangeCB(Widget, XtPointer clientData,
	XtPointer callData)
{
    widgetState *expected = (widgetState *)clientData;
    if (expected->compareCurrent()) {
	// expected->update(); already there
	for (widgetState **s = MonitoredWidgetStates; *s != NULL; s++) {
	    if ((*s)->getWidget() == expected->getWidget()) {
//	    	printf("toggle button detected prog change\n");
		((toggleBtnWidgetState *)(*s))->setTo =
			!((toggleBtnWidgetState *)expected)->setTo;
	    }
	}
    } else if (((XmAnyCallbackStruct *)callData)->event != NULL)
	expected->update();
}

//
// Callback routine attached to various selection callbacks of list widgets
// for discovering programmatic changes.  Same as progChangeCB except if event
// is NULL, also looks for the last event being one of the types of events
// that Motif fails to properly pass on to its callbacks (list key selection).
//
static void missedEventProgChangeCB(Widget w, XtPointer clientData,
	XtPointer callData)
{
    widgetState *expected = (widgetState *)clientData;
    if (((XmAnyCallbackStruct *)callData)->event != NULL ||
	    checkForMissedEvent(w))
	expected->update();
}

//
// Callback routine attached to various selection callbacks of list widgets for
// change monitoring.  Same as changeCB, except if event is NULL, also looks
// for the last event being one of the types of events that Motif fails to
// properly pass on to its callbacks (list key selection).
//
static void missedEventChangeCB(Widget w, XtPointer clientData,
	XtPointer callData)
{
    undoClientData *ucd = (undoClientData *)clientData;
    if (((XmAnyCallbackStruct *)callData)->event == NULL &&
	    !checkForMissedEvent(w))
	return;
    widgetState *current = widgetState::create(ucd->undoTo->getWidget());
    if (ucd->undoTo->compare(current))
	return;
    ucd->undoList->AddOp(new widgetUndoOp(ucd->undoTo, current->checksum(),
	    ucd->undoTo, 0, ucd->undoTo->getUndoLabel()));
    delete current;
    ucd->undoTo->update();
}

//
// Callback routine attached to selection callback of combo box widgets for
// change monitoring.  Same as changeCB, except if event is NULL, looks at a
// Motif internal flag called traversal_in_progress to work around the fact
// that Motif does not pass on the triggering event to the selection callback
// when the callback is invoked via a traversal change to another widget.  This
// is an extreme hack which will fail for some future version of Motif, at
// which time, we will need to find some other workaround for this problem.
//
#if XmVersion >= 2001
static void comboBoxChangeCB(Widget w, XtPointer clientData, XtPointer callData)
{
    undoClientData *ucd = (undoClientData *)clientData;
    if (((XmAnyCallbackStruct *)callData)->event == NULL && !((XmDisplayInfo *)
	    ((XmDisplay)XmGetDisplay(w))->display.displayInfo)->
	    traversal_in_progress)
	return;
    widgetState *current = widgetState::create(ucd->undoTo->getWidget());
    if (ucd->undoTo->compare(current))
	return;
    ucd->undoList->AddOp(new widgetUndoOp(ucd->undoTo, current->checksum(),
	    ucd->undoTo, 0, ucd->undoTo->getUndoLabel()));
    delete current;
    ucd->undoTo->update();
}
#endif

//
// Attached to activate (i.e. user pressed return in text widget or
// return or double click in list) callbacks to record the operation for undo
//
static void activateCB(Widget, XtPointer clientData, XtPointer callData)
{
    // Ignore programmatic changes
    if (((XmAnyCallbackStruct *)callData)->event == NULL)
	return;

    // Create an undo record for the change which will undo and update undoTo.
    // (note that unlike change monitoring, the undo record is created even if
    // the widget contents have not changed)
    undoClientData *ucd = (undoClientData *)clientData;
    ucd->undoList->AddOp(new widgetActivateUndoOp(ucd->undoTo,
	    ucd->undoTo->checksumCurrent(), ucd->undoTo, 0,
	    ucd->undoTo->getUndoLabel()));

    // Update undoTo so the next change will undo to this state (or to the next
    // programmatic change if that's being monitored, too)
    ucd->undoTo->update();
}

//
// Return the widget currently selected in a radio box.  Radio boxes should
// have only widget selected at a time, but I do have some misgivings about
// relying upon this, since it depends on the programmer enforcing this.
//
static Widget getRadioBoxSetWidget(Widget rowCol)
{
    Cardinal nChildren;
    WidgetList children;
    XtVaGetValues(rowCol, XmNnumChildren, &nChildren, XmNchildren, &children,
	    NULL);
    for (int c = 0; c < nChildren; c++) {
	if (XtClass(children[c]) == xmToggleButtonWidgetClass ||
		XtClass(children[c]) == xmToggleButtonGadgetClass) {
	    if (XmToggleButtonGetState(children[c]))
		return children[c];
	}
    }
    return NULL;
}

//
// Set an item in an option menu by simulating a menu choice.  Normally this
// would be done by setting the menuHistory resource, but for undo we want to
// trigger all of the programs callbacks.
//
// For push button widgets, this is pretty straightforward, but for push
// button gadgets, it's kind of sick.  For both I'm emulating activation via
// an accelerator key.  For widgets, I can simply call the ArmAndActivate
// action.  For gadgets, there's no translation table and calling
// ManagerGadgetSelect, as in simulateButtonPress, below doesn't work, either.
// Instead, I'm peering at the gadget's private parts and calling the gadget's
// arm_and_activate proc.  This is not documented, and probably not very safe.
//
static void setOptMenuItem(Widget item)
{
    if (XtClass(item) == xmPushButtonWidgetClass)
	XtCallActionProc(item, "ArmAndActivate", NULL, NULL, 0);
    else if (XtClass(item) == xmPushButtonGadgetClass) {
         XmGadgetClassRec *gadget = (XmGadgetClassRec *)XtClass(item);
         (*gadget->gadget_class.arm_and_activate)(item, NULL, NULL, NULL);
    }
}

//
// Simulate a button press with some feedback to the user, and more importantly,
// call all of the widget callbacks as if the button were pushed by the user.
//
static void simulateButtonPress(Widget widget)
{
    if (XtIsSubclass(widget, xmGadgetClass))
        XtCallActionProc(XtParent(widget), "ManagerGadgetSelect", NULL, NULL,0);
    else
        XtCallActionProc(widget, "ArmAndActivate", NULL, NULL, 0);
}

//
// Select items in a list by position, making sure that attached callbacks
// get called and making sure the change is visible.
//
static void setListSelections(Widget list, int *positions, int nPositions)
{
    // Restore the widget selections with notify turned on so user selection
    // callbacks will get called
    XmListDeselectAllItems(list);
    for (int i = 0; i < nPositions; i++) {
	int pos = positions[i];
	XmListSelectPos(list, pos, True);
    }

    // Scroll the list, if necessary, to make the change visible
    if (nPositions > 0) {
	int topPos, nVis;
	XtVaGetValues(list, XmNtopItemPosition, &topPos,
		XmNvisibleItemCount, &nVis, NULL);
	if (positions[0] < topPos)
	    XmListSetPos(list, positions[0]);
	else if (positions[nPositions-1] >= topPos + nVis)
	    XmListSetPos(list, positions[nPositions-1] - nVis + 1);
    }
}

//
// Return a checksum value that uniquely represents both the listed positions
// and the current contents of the list.
//
static unsigned short checksumListPositions(Widget list, int *positions,
	int nPositions, unsigned short lastSum)
{
    unsigned short cksum = checksumListItems(list, lastSum);
    return UndoOperation::ChecksumData(positions, nPositions * sizeof(int),
	    cksum);
}

//
// Return a checksum value that uniquely represents the content of a list
// widget, ignoring selections.
//
static unsigned short checksumListItems(Widget list, unsigned short lastSum)
{
    XmStringTable items;
    int nItems;
    XtVaGetValues(list, XmNitemCount, &nItems, XmNitems, &items, NULL);
    unsigned short cksum = lastSum;
    for (int i = 0; i < nItems; i++) {
	char *string;
	XmStringGetLtoR(items[i], XmFONTLIST_DEFAULT_TAG, &string);
	cksum = UndoOperation::ChecksumString(string, cksum);
	XtFree(string);
    }
    return cksum;
}

//
// Return a checksum value that uniquely represents the content and selections
// in a list widget.  Returns a value equivalent to combined checksums of
// the list contents followed by the selected positions.
//
static unsigned short checksumList(Widget list, unsigned short lastSum)
{
    int *itemPositions = NULL, itemCount = 0;
    XmListGetSelectedPos(list, &itemPositions, &itemCount);
    unsigned short cksum = checksumListPositions(list, itemPositions,
	    itemCount, lastSum);
    if (itemPositions != NULL)
	XtFree((char *)itemPositions);
    return cksum;
}

//
// Massive hack to work around Motif's failure to pass key events on to XmList
// selection callbacks.
//
static Time MissedEventTimestamp = 0;
static Widget MissedEventWidget = NULL;
static Boolean checkForMissedEvent(Widget w)
{
    return w == MissedEventWidget && MissedEventTimestamp ==
    	    XtLastTimestampProcessed(XtDisplay(w));
}
static void listMissedEventEH(Widget w, XtPointer, XEvent* event, Boolean*)
{
    KeySym keysym = XLookupKeysym((XKeyEvent *)event, 0);
    if (keysym==XK_Up || keysym==XK_Down || keysym==' ' || keysym=='\n') {
	MissedEventTimestamp = ((XKeyEvent *)event)->time;
	MissedEventWidget = w;
    } else
	MissedEventWidget = NULL;
}

//
// Update all of the widget states registered for monitoring of programmatic
// changes (the states on the MonitoredWidgetStates list) which match widget,
// w, with the current state of the widget. This is intended to be called from
// pre-state-change callbacks when the widget state is not what was expected.
// Note that for any other method of detection the current state might not be
// the correct one with which to update the monitored state.
//
static void updateProgChangeMonitoredStates(Widget w)
{
//    printf("programmatic change detected for widget %x\n", w);
    for (widgetState **s = MonitoredWidgetStates; *s != NULL; s++)
	if ((*s)->getWidget() == w)
	    (*s)->update();
}

//
// Generic list management routines for a null terminated list of widgetStates.
//
static void stateListAdd(widgetState ***list, widgetState *newState)
{
    int nStates = 0;
    if (*list != NULL)
	for (widgetState **p = *list; *p != NULL; p++)
	    nStates++;
    widgetState **newList = new widgetState* [nStates+2];
    for (int i = 0; i < nStates; i++)
	newList[i] = (*list)[i];
    if (*list != NULL)
    	delete [] *list;
    *list = newList;
    (*list)[nStates] = newState;
    (*list)[nStates+1] = NULL;
}
static void stateListRemove(widgetState ***list, widgetState *ws)
{
    if (*list == NULL)
	return;
    int nStates = 0;
    for (widgetState **s = *list; *s != NULL; s++)
	if (*s != ws)
	    (*list)[nStates++] = *s;
    (*list)[nStates] = NULL;
}
static widgetState *stateListGet(widgetState **list, Widget w)
{
    if (list == NULL)
	return NULL;
    for (widgetState **s = list; *s != NULL; s++)
	if ((*s)->getWidget() == w)
	    return *s;
    return NULL;
}
