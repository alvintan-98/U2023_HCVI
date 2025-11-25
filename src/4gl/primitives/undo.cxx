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
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//	   a capital letter
//	 * Member variables begin with m_
//	 * Local variables begin with a lowercase letter
//	 * Constants are all-caps
//
//    2) Function names
//	 * Global functions and public member functions begin with a capital
//	   letter
//	 * module-local functions and private and protected member functions
//  	   begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//	   code or complete code block below them
//	 * Floating comments (no-contiguous code) apply generally to more
//	   than the first commented code section below them
//	 * Extended comments (blank // comment lines before and after) apply
//	   to entire routine or line groups until next extended comment
//
// This file contains code for handling storage and processing for Undo and
// Redo commands.  For more information on using this code, see the file,
// USING, accompanying this source code.
//
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <malloc.h>
#include "undo.hxx"

enum undoProcStates {NOT_UNDOING, IN_UNDO, IN_REDO};

static void addToWidgetList(Widget **list, Widget widget);
static void removeFromWidgetList(Widget **list, Widget widget);
static void clearWidgetList(Widget **list);

// Used for generating numbers to be used as codes attached to undo records
// for identifying the record as part of a group (to be processed together
// with the other members of the group).
int UndoList::M_nextGroupID = 1;

UndoList::UndoList()
{
    m_undo = NULL;
    m_redo = NULL;
    m_undoOpCount = 0;
    m_undoMemUsed = 0;
    m_inUndo = NOT_UNDOING;
    m_isSavedState = True;
    m_undoMenuItems = NULL;
    m_undoButtons = NULL;
    m_redoMenuItems = NULL;
    m_redoButtons = NULL;
    m_changeProc = NULL;
}

//
// Destructor for UndoList.  Undolists which are monitoring various kinds of
// widget changes can not be safely destroyed until all of the monitored
// widgets are destroyed, since their callback lists will all have references
// to the list.
//
UndoList::~UndoList()
{
    // Remove destroy callbacks from menu items registered for diming and
    // undimming which refer to this undo list.  Unlike the user interface
    // monitoring callbacks, these are triggered on destruction, so if
    // everything is destroyed at once, the undo list may come first and would
    // otherwise leave the widgets referring to deallocated memory.
    if (m_undoButtons != NULL)
	for (Widget *u = m_undoButtons; *u != NULL; u++)
    	    XtRemoveCallback(*u,  XmNdestroyCallback, undoItemDestroyCB, this);
    if (m_redoButtons != NULL)
	for (Widget *r = m_redoButtons; *r != NULL; r++)
	    XtRemoveCallback(*r,  XmNdestroyCallback, redoItemDestroyCB, this);

    // Remove registered buttons  menu items before clearing to prevent them
    // from being updated when the list is destroyed, since undo list
    // destruction is often concurrent with widget destruction.
    clearWidgetList(&m_undoMenuItems);
    clearWidgetList(&m_redoMenuItems);
    clearWidgetList(&m_undoButtons);
    clearWidgetList(&m_redoButtons);

    // Go through the lists and free all of the UndoOperations stored there
    Clear();
}

//
// Group id numbers are non-zero values which can be attached to undo records
// for identifying the record as part of a group.  A non-zero group id requests
// that the record be processed together with the other members of the group.
//
int UndoList::GetUndoGroupID()
{
    return M_nextGroupID == INT_MAX ? 1 : M_nextGroupID++;
}

//
// Undo the last operation
//
void UndoList::Undo()
{
    // Return if nothing to undo
    if (m_undo == NULL)
    	return;

    // The UndoOperation's Apply routine is expected to eventually call. AddOp
    // directly or indirectly because the operation triggers the same undo data
    // collection routines which normally do the undo recording.  The inUndo
    // field in the undo record indicates that an undo operation is in progress
    // and AddOp should record the operation(s) on the redo list rather than
    // the undo list.
    m_inUndo = IN_UNDO;

    // For all operations in a grouped set, use the saved undo information to
    // reverse changes and record whether the undo command has restored the
    // data to its unmodified state
    int groupID = m_undo->groupID == 0 ? -1 : m_undo->groupID;
    undoApplyResult result;
    Boolean savedState = m_isSavedState;
    do {
	result = m_undo->Apply(this);
	if (result != UNDO_ABORT)
	    savedState = m_undo->restoresToSaved;
	m_undoMemUsed -= m_undo->size;
	UndoOperation *toDelete = m_undo;
	m_undo = m_undo->next;
	delete toDelete;
    } while (m_undo!=NULL && (result==UNDO_SKIP || m_undo->groupID==groupID));
    m_undoOpCount--;
    m_inUndo = NOT_UNDOING;

    // Call the "saved" state change procedure if the state changed
    if (savedState != m_isSavedState) {
	if (m_changeProc != NULL)
	    (*m_changeProc)(savedState, m_changeProcArg);
	m_isSavedState = savedState;
    }

    if (result == UNDO_ABORT)
	clearUndoList();
    updateUndoDimAndLabel();
}

//
// Redo the last operation undone.  Nearly identical to Undo but acts on the
// redo list.
//
void UndoList::Redo()
{
    // return if nothing to redo
    if (m_redo == NULL)
    	return;

    // The UndoOperation's Apply routine is expected to eventually call. AddOp
    // directly or indirectly because the operation triggers the same undo data
    // collection routines which normally do the undo recording.  The inUndo
    // field in the undo record indicates that an undo operation is in progress
    // and AddOp should record the operation(s) on the redo list rather than
    // the undo list.
    m_inUndo = IN_REDO;

    // For all operations in a grouped set, use the saved undo information to
    // reverse changes, and record whether the undo command has restored the
    // data to its unmodified state
    int groupID = m_redo->groupID == 0 ? -1 : m_redo->groupID;
    undoApplyResult result;
    Boolean savedState = m_isSavedState;
    do {
	result = m_redo->Apply(this);
	if (result != UNDO_ABORT)
	    savedState = m_redo->restoresToSaved;
	UndoOperation *toDelete = m_redo;
	m_redo = m_redo->next;
	delete toDelete;
    } while (m_redo != NULL && m_redo->groupID == groupID);
    m_inUndo = NOT_UNDOING;

    // Call the saved state change procedure if the saved state changed
    if (savedState != m_isSavedState) {
	if (m_changeProc != NULL)
	    (*m_changeProc)(savedState, m_changeProcArg);
	m_isSavedState = savedState;
    }

    if (result == UNDO_ABORT)
	clearRedoList();
    updateRedoDimAndLabel();
}

//
// AddOp stores an UndoOperation object for possible later use by undo.  May
// store the operation either on the undo list, or on the redo list, depending
// on the context in which it is called.  If called during the execution of an
// undo operation, records on the redo list, otherwise records on the undo list.
//
// Memory management is only done on the undo list, since new operations can
// only be added there, and adding a new operation immediately results in the
// clearing of the redo list.
//
void UndoList::AddOp(UndoOperation *undoOp, Boolean affectsSavedState)
{
    // Redo operations become invalid once the user makes a change which was
    // not triggered by a redo or undo operation.
     if (m_inUndo == NOT_UNDOING && m_redo != NULL)
    	clearRedoList();

    // If whatever data this list is tracking is currently in the "saved"
    // state, mark this operation as restoring that state, and clear the flag
    // to indicate that the data is now "modified"
    undoOp->restoresToSaved = m_isSavedState;
    if (affectsSavedState && m_isSavedState) {
	if (m_changeProc != NULL)
	    (*m_changeProc)(False, m_changeProcArg);
	m_isSavedState = False;
    }

    // If AddOp was invoked in the context of an undo or redo operation,
    // override the specified group with the group from the operation
    // being undone/redone, and transfer the label if the operation has not
    // been specifically labeled
    if (m_inUndo == IN_UNDO)
	undoOp->groupID = m_undo->groupID;
    else if (m_inUndo == IN_REDO)
	undoOp->groupID = m_redo->groupID;
    if (undoOp->label == NULL) {
	if (m_inUndo == IN_UNDO && m_undo->label != NULL)
	    undoOp->label = strdup(m_undo->label);
    	else if (m_inUndo == IN_REDO && m_redo->label != NULL)
	    undoOp->label = strdup(m_redo->label);
    }

    // If AddOp was invoked in the context of an undo operation, add the
    // operation to the redo list
    if (m_inUndo == IN_UNDO) {
	undoOp->next = m_redo;
	m_redo = undoOp;
	if (undoOp->groupID == 0 || undoOp->next == NULL ||
		undoOp->groupID != undoOp->next->groupID ||
		undoOp->label != NULL)
	    updateRedoDimAndLabel();
	return;
    }

    // If this operation is labeled AND part of a group, cannonocalize and
    // save memory by stripping all other labels from the group
    if (undoOp->groupID != 0 && undoOp->label != NULL)
	for (UndoOperation *u = m_undo; u != NULL &&
		u->groupID == undoOp->groupID; u = u->next)
    	    u->SetLabel(NULL);

    // Increment the operation and memory counts
    if (undoOp->groupID == 0 || m_undo == NULL ||
	    undoOp->groupID != m_undo->groupID)
    	m_undoOpCount++;
    m_undoMemUsed += undoOp->size;

    // Add the item to the beginning of the undo list
    undoOp->next = m_undo;
    m_undo = undoOp;

    // Trim the list if it exceeds the memory or length limits
    if (m_undoOpCount > UNDO_OP_LIMIT || m_undoMemUsed > UNDO_MEM_LIMIT)
    	trimUndoList(UNDO_OP_TRIMTO, UNDO_MEM_TRIMTO);

    // Update dimming and/or menu item text.  To save processing, this is only
    // done for the first item in a group and any items which are labeled
    if (undoOp->groupID == 0 || undoOp->next == NULL || undoOp->label != NULL ||
		undoOp->groupID != undoOp->next->groupID)
    	updateUndoDimAndLabel();
}

//
// Returns true if the current operation can be undone (i.e. there's something
// on the undo list).
//
Boolean UndoList::UndoDataAvailable()
{
    return m_undo != NULL;
}

//
// Returns true if the last un-done operation can be re-done
//
Boolean UndoList::RedoDataAvailable()
{
    return m_redo != NULL;
}

//
// Delete all stored undo data
//
void UndoList::Clear()
{
    clearUndoList();
    clearRedoList();
}

//
// Remove all items with undo groupID matching groupID (must be non-zero) from
// the undo list.
//
Boolean UndoList::RemoveUndoItem(int groupID)
{
    if (m_undo == NULL || groupID <= 0)
	return False;

    // If the group appears at the root of the list, delete it there
    Boolean found = False;
    if (m_undo->groupID == groupID) {
	deleteUndoGroup(&m_undo);
	found = True;
    }

    // Search the rest of the list, knowing that the first item has already
    // been checked so deletion can operate on the next pointer and not
    // interfere with iteration.
    for (UndoOperation *u = m_undo; u != NULL; u = u->next) {
	if (u->next != NULL && u->next->groupID == groupID) {
	    deleteUndoGroup(&u->next);
	    found = True;
	}
    }
    // causes the buttons to be updated in the event of the item being
    // removed.
    updateUndoDimAndLabel();
    return found;
}

//
// Delete contiguous group members from list pointed to by *from (which may be
// either the root of the undo list or a next pointer somewhere within the
// list).  Updates *from to reflect removed items.
//
void UndoList::deleteUndoGroup(UndoOperation **from)
{
    int groupID = (*from)->groupID;
    while (*from != NULL && (*from)->groupID == groupID) {
	UndoOperation *toDelete = *from;
	m_undoMemUsed -= toDelete->size;
	*from = toDelete->next;
	delete toDelete;
    }
    m_undoOpCount--;
}

//
// Attach undo/redo callback to a widget and add it to a list of widgets which
// the UndoList monitors for dimming and undimming to track availability of
// undo/redo data.  Also adds a destroy callback to clean up list when the
// widget gets destroyed.
//
void UndoList::RegisterUndoButton(Widget button)
{
    addToWidgetList(&m_undoButtons, button);
    XtAddCallback(button, XmNactivateCallback, undoItemCB, this);
    XtSetSensitive(button, m_undo != NULL);
    XtAddCallback(button, XmNdestroyCallback, undoItemDestroyCB, this);
}
void UndoList::RegisterRedoButton(Widget button)
{
    addToWidgetList(&m_redoButtons, button);
    XtAddCallback(button, XmNactivateCallback, redoItemCB, this);
    XtSetSensitive(button, m_redo != NULL);
    XtAddCallback(button, XmNdestroyCallback, redoItemDestroyCB, this);
}

//
// Same as RegisterUndoButton/RegisterRedoButton, except also manages the
// widget label to show what will be undone/redone when the item is selected.
//
void UndoList::RegisterUndoMenuItem(Widget menuItem)
{
    addToWidgetList(&m_undoMenuItems, menuItem);
    RegisterUndoButton(menuItem);
}
void UndoList::RegisterRedoMenuItem(Widget menuItem)
{
    addToWidgetList(&m_redoMenuItems, menuItem);
    RegisterRedoButton(menuItem);
}

// Clear out all of the lists
void UndoList::UnRegisterAll()// 08-26-2004 91722 MEM
{
    // Remove destroy callbacks from menu items registered for diming and
    // undimming which refer to this undo list.  Unlike the user interface
    // monitoring callbacks, these are triggered on destruction, so if
    // everything is destroyed at once, the undo list may come first and would
    // otherwise leave the widgets referring to deallocated memory.
    if (m_undoButtons != NULL)
	for (Widget *u = m_undoButtons; *u != NULL; u++)
    	    XtRemoveCallback(*u,  XmNdestroyCallback, undoItemDestroyCB, this);
    if (m_redoButtons != NULL)
	for (Widget *r = m_redoButtons; *r != NULL; r++)
	    XtRemoveCallback(*r,  XmNdestroyCallback, redoItemDestroyCB, this);

    // Remove registered buttons  menu items before clearing to prevent them
    // from being updated when the list is destroyed, since undo list
    // destruction is often concurrent with widget destruction.
    clearWidgetList(&m_undoMenuItems);
    clearWidgetList(&m_redoMenuItems);
    clearWidgetList(&m_undoButtons);
    clearWidgetList(&m_redoButtons);
}


//
// Stop dimming and label modification of widget (does not remove undo or redo
// callback, though)
//
void UndoList::unregisterUndoMenuItem(Widget widget)
{
    removeFromWidgetList(&m_undoMenuItems, widget);
    removeFromWidgetList(&m_undoButtons, widget);
}
void UndoList::unregisterRedoMenuItem(Widget widget)
{
    removeFromWidgetList(&m_redoMenuItems, widget);
    removeFromWidgetList(&m_redoButtons, widget);
}

//
// Functions for clearing all of the information off of the undo or redo lists
//
void UndoList::clearUndoList()
{
    while (m_undo != NULL) {
	UndoOperation *toDelete = m_undo;
	m_undo = m_undo->next;
	delete toDelete;
    }
    m_undoMemUsed = 0;
    m_undoOpCount = 0;
    updateUndoDimAndLabel();
}

void UndoList::clearRedoList()
{
    while (m_redo != NULL) {
    	UndoOperation *toDelete = m_redo;
	m_redo = m_redo->next;
	delete toDelete;
    }
    updateRedoDimAndLabel();
}

//
// Trim records off of the end of the undo list to reduce it to length
// maxLength and memory size memLimit
//
void UndoList::trimUndoList(int maxLength, int memLimit)
{
    if (m_undo == NULL)
    	return;

    // Find last item on the list to leave intact.  Never remove the first
    // item or group on the list
    UndoOperation *lastRec = NULL;
    int memUsed = 0;
    int opCount = 0;
    for (UndoOperation *u = m_undo; u != NULL; u = u->next) {
	int groupID = u->groupID == 0 ? -1 : u->groupID;
	for (; u->next != NULL && u->next->groupID == groupID; u = u->next)
	    memUsed += u->size;
 	opCount++;
	memUsed += u->size;
   	if (opCount > maxLength || memUsed > memLimit)
	    break;
	lastRec = u;
    }
    if (lastRec == NULL)
    	return;

    // Trim off all subsequent entries
    while (lastRec->next != NULL) {
	UndoOperation *toDelete = lastRec->next;
	lastRec->next = toDelete->next;
	if (toDelete->groupID == 0 || toDelete->next == NULL ||
	    	toDelete->groupID != toDelete->next->groupID)
    	    m_undoOpCount--;
    	m_undoMemUsed -= toDelete->size;
    	delete toDelete;
    }
}

//
// Go through the list of Undo/Redo buttons or menu items to dim/undim and
// set them to the correct state to reflect the presence or absence of
// items on the undo/redo list.
//
void UndoList::updateUndoDimAndLabel()
{
    // Set button sensitivity
    if (m_undoButtons != NULL)
	for (Widget *w = m_undoButtons; *w != NULL; w++)
	    XtSetSensitive(*w, m_undo != NULL);

    // Menu items, set undo command name to include label of labeled operations
    if (m_undoMenuItems == NULL)
	return;
    const char *label = NULL;
    if (m_undo != NULL) {
	label = m_undo->label;
	if (label == NULL && m_undo->groupID != 0 && m_undo->next != NULL) {
	    for (UndoOperation *u = m_undo->next;
		    u != NULL && u->groupID == m_undo->groupID; u = u->next) {
		if (u->label != NULL) {
		    label = u->label;
		    break;
		}
	    }
	}
    }
    XmString cmdXmStr;
    if (label == NULL)
	cmdXmStr = XmStringCreateSimple((char *)"Undo");
    else {
	char *command = new char [6 + strlen(label)];
	sprintf(command, "Undo %s", label);
	cmdXmStr = XmStringCreateSimple(command);
	delete [] command;
    }
    for (Widget *w = m_undoMenuItems; *w != NULL; w++)
	XtVaSetValues(*w, XmNlabelString, cmdXmStr, NULL);
    XmStringFree(cmdXmStr);

}
void UndoList::updateRedoDimAndLabel()
{
    // Set button sensitivity
    if (m_redoButtons != NULL)
	for (Widget *w = m_redoButtons; *w != NULL; w++)
	    XtSetSensitive(*w, m_redo != NULL);

    // Menu items, set command name to include label of labeled operations
    if (m_redoMenuItems == NULL)
	return;
    const char *label = NULL;
    if (m_redo != NULL) {
	label = m_redo->label;
	if (label == NULL && m_redo->groupID != 0 && m_redo->next != NULL) {
	    for (UndoOperation *u = m_redo->next;
		    u != NULL && u->groupID == m_redo->groupID; u = u->next) {
		if (u->label != NULL) {
		    label = u->label;
		    break;
		}
	    }
	}
    }
    XmString cmdXmStr;
    if (label == NULL)
	cmdXmStr = XmStringCreateSimple((char *)"Redo");
    else {
	char *command = new char [6 + strlen(label)];
	sprintf(command, "Redo %s", label);
	cmdXmStr = XmStringCreateSimple(command);
	delete [] command;
    }
    for (Widget *w = m_redoMenuItems; *w != NULL; w++)
	XtVaSetValues(*w, XmNlabelString, cmdXmStr, NULL);
    XmStringFree(cmdXmStr);
}

//
// Button activate callbacks added to undo/redo menu items registered with
// RegisterUndoMenuItem and RegisterRedoMenuItem to make them execute undo
// and redo.
//
void UndoList::undoItemCB(Widget, XtPointer clientData, XtPointer)
{
    ((UndoList *)clientData)->Undo();
}
void UndoList::redoItemCB(Widget, XtPointer clientData, XtPointer)
{
    ((UndoList *)clientData)->Redo();
}

//
// Callbacks for destruction of menu item widgets monitored for dim/undim which
// remove the widgets from the dim/undim item lists.  Note that it is important
// to remove these callbacks from widgets when the UndoList is destroyed, so
// that the widget doesn't go trying to access a missing undo list.  This can
// easily happen if a window is being destroyed and the UndoList gets deleted
// before the widgets.
//
void UndoList::redoItemDestroyCB(Widget w, XtPointer clientData, XtPointer)
{
    ((UndoList *)clientData)->unregisterRedoMenuItem(w);
}
void UndoList::undoItemDestroyCB(Widget w, XtPointer clientData, XtPointer)
{
    ((UndoList *)clientData)->unregisterUndoMenuItem(w);
}


//
// View contents of the undo list, 3-19-03 VG
//
void UndoList::DebugDump()
{
  //int nn = 0;
  fprintf ( stderr, "UndoList::DebugDump() 0x%tX\n", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "\tcount = %d, ", m_undoOpCount );
  fprintf ( stderr, "memory = %d \n", m_undoMemUsed );
  UndoOperation *do_head = m_undo;
  fprintf ( stderr, "undo list\n" );
  while ( do_head != NULL)
    {
      //fprintf ( stderr, "undo[%d] %X\n", nn++, do_head );
      ((UndoOperation*)do_head)->DebugDump();
      do_head = do_head->next;
    }

  do_head = m_redo;
  //nn = 0;
  fprintf ( stderr, "redo list\n" );
  while ( do_head != NULL)
    {
      //fprintf ( stderr, "redo[%d] %X\n", nn++, do_head);
      ((UndoOperation*)do_head)->DebugDump();
      do_head = do_head->next;
    }
  fprintf ( stderr, "\n" );
}




//
// Constructor and destructor for the base part of an UndoOperation.
//
UndoOperation::UndoOperation(int sz, int group, const char *lbl  ) :
  size(sz),
  groupID(group),
  restoresToSaved(False),
  label (NULL),
  next (NULL),
  type_tag (0),
  context_info_1(0),
  context_info_2(0),
  context_info_3(0),
  context_info_4(0)

{
    label = lbl == NULL ? NULL : strdup(lbl);
    CustomCtor();
}

UndoOperation::~UndoOperation()
{
    if (label != NULL)
	free(label);
}

//
// Functions for setting the operation label and size (groupID is inline)
//
void UndoOperation::SetLabel(const char *lbl)
{
    if (label != NULL) {
	size -= strlen(label)+1;
	free(label);
    }
    if (lbl == NULL)
	label = NULL;
    else {
	label = strdup(lbl);
	size += strlen(lbl)+1;
    }
}

void UndoOperation::SetSize(int sz)
{
    size = sz + (label == NULL ? 0 : strlen(label+1));
}

//
// Calculate checksums for a nul-terminated string (ChecksumString), or for a
// buffer full of data which may not end in a nul (ChecksumData).  The
// optional parameter lastSum can be used to combine the checksums of multiple
// objects by passing the returned checksum from a previous call.
//
// These generate the CCITT-16-CRC checksum, which is commonly used in
// communications and storage devices. A simple XOR of the characters probably
// would have sufficed since the worst that will happen if we mess up is a bad
// undo operation, but this is easy, free, and statistically sound.
//
unsigned short UndoOperation::ChecksumString(const char *str,
    	unsigned short lastSum)
{
    unsigned short crc = lastSum;
    for (const char *c = str; *c != '\0'; c++)
      	crc = crcAddChar(crc, *c);
    return crcAddChar(crcAddChar(crc, '\0'), '\0');
}

unsigned short UndoOperation::ChecksumData(const void *data, int nBytes,
	unsigned short lastSum)
{
    unsigned short crc = lastSum;
    for (int i = 0; i < nBytes; i++)
      	crc = crcAddChar(crc, ((char *)data)[i]);
    return crcAddChar(crcAddChar(crc, '\0'), '\0');
}

unsigned short UndoOperation::crcAddChar(unsigned short crc, char newChar)
{
    unsigned int sum = (crc << 8) + newChar;
    for(int i = 0; i < 8; i++) {
	sum = sum << 1;
	if (sum & 0x01000000)
	    sum = sum ^ 0x01102100;
    }
    return (sum & 0x00ffff00) >> 8;
}

// view undoOp information
void UndoOperation::DebugDump ()
{
  fprintf ( stderr, "UndoOperation 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "sz=%d, ", size );
  fprintf ( stderr, "id=%d, ", groupID );
  fprintf ( stderr, "ty=%d, ", type_tag );
  fprintf ( stderr, "lb=%s, ", label ? label : "NULL" );
  fprintf ( stderr, "cx=%d,%d,%d,%d ", context_info_1,context_info_2,(int)context_info_3,(int)context_info_4 );
  fprintf ( stderr, "nx=0x%tX\n", (uintptr_t)next ); // 32_to_64_porting
}


// Methods to link undo operations into the application
// and spreadsheets to help aliviate the need for
// custom undo classes or make the custom classes
// manageable. 8-18-04 VG

// called at the end of the constructor 8-18-04 VG
void UndoOperation::CustomCtor()
{
}

// called at the beginning of Apply method
int UndoOperation::CustomPreApply()
{
  return 0;
}

 // called at the end of the Apply method
void UndoOperation::CustomPostApply()
{
}




//
// Generic list management routines for a null terminated list of widgets.
//
static void addToWidgetList(Widget **list, Widget widget)
{
    int nWidgets = 0;
    if (*list != NULL)
	for (Widget *w = *list; *w != NULL; w++)
	    nWidgets++;
    Widget *newList = new Widget[nWidgets+2];
    for (int i = 0; i < nWidgets; i++)
	newList[i] = (*list)[i];
    if (*list != NULL)
    	delete [] *list;
    *list = newList;
    (*list)[nWidgets] = widget;
    (*list)[nWidgets+1] = NULL;
}
static void removeFromWidgetList(Widget **list, Widget widget)
{
    if (*list == NULL)
	return;
    int nWidgets = 0;
    for (Widget *w = *list; *w != NULL; w++)
	if (*w != widget)
	    (*list)[nWidgets++] = *w;
    (*list)[nWidgets] = NULL;
}
static void clearWidgetList(Widget **list)
{
    if (*list != NULL)
	delete [] *list;
    *list = NULL;
}


