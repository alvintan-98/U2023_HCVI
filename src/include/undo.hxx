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
// Undo and Redo support.  Normally, there's not much you can centralize about
// undo processing.  The UndoList and UndoOperation classes, here, manage
// mostly storage and GUI controls.  The rest is an attempt to make
// retrofitting undo onto enVision tools easier by the unconventional approach
// of building it in to the GUI components (particularly the enVision
// spreadsheet widget, though that is not represented, here).
//
// For information on how to use the undo support code including documentation
// for all of the routines declared below, see the file USING in the undo
// source directory (...?)
//

#ifndef _undo_hxx_
#define _undo_hxx_
#include <Xm/Xm.h>

// The accumulated list of undo operations can potentially consume huge amounts
// of memory.  These tuning parameters determine how much undo information is
// retained.  Normally, the list is kept between UNDO_OP_LIMIT and
// UNDO_OP_TRIMTO in length (when the list reaches UNDO_OP_LIMIT, it is trimmed
// to UNDO_OP_TRIMTO then allowed to grow back to UNDO_OP_LIMIT). When there
// are very large amounts of saved data held in the list, UNDO_MEM_LIMIT and
// UNDO_MEM_TRIMTO take over and cause the list to be trimmed back further to
// keep its size down.  Grouped operations are counted as one operation, so the
// undo list may actually be much longer than UNDO_OP_LIMIT.
#define UNDO_MEM_LIMIT 15000000   // If undo list gets this large (in bytes),
				  //  trim it to UNDO_MEM_TRIMTO bytes
#define UNDO_MEM_TRIMTO 10000000  // Amount to trim the undo list in a purge
#define UNDO_OP_LIMIT 400	  // Max number of operations on the undo list
#define UNDO_OP_TRIMTO 350	  // Size undo list should be trimmed to
			    	  //  when it exceeds UNDO_OP_LIMIT in length

// Results returned from Apply method
enum undoApplyResult {UNDO_SUCCESS, UNDO_ABORT, UNDO_SKIP};

//
// Base class for undo list records (both undo and redo).  See USING for
// more information.
//
class UndoList;
class UndoOperation {

    UndoOperation *next;	// Pointer to next record on undo or redo list
    Boolean restoresToSaved;	// Marker for MarkSavedState
    int size;			// Approx. size of data managed by this record
    int groupID;		// Non-zero if part of a group
    char *label;    	    	// String to display on Undo & Redo menu items
    char type_tag;              // to identify custom undo classes 8-16-04 VG
    int context_info_1;         // to encode sheet context information 8-17-04 VG
    int context_info_2;         // to encode sheet context information 8-17-04 VG
    char context_info_3;        // to encode sheet context information 8-17-04 VG
    char context_info_4;        // to encode sheet context information 8-17-04 VG

    static unsigned short crcAddChar(unsigned short crc, char newChar);

protected:

    UndoOperation(int sz=sizeof(UndoOperation), int group=0,
		  const char *lbl=NULL );
    virtual ~UndoOperation();
    virtual undoApplyResult Apply(UndoList*) = 0;
    void SetSize(int newSize);
    void SetGroupID(int group) {groupID = group;}
    void SetLabel(const char *lbl);
    void SetTypeTag (char tag ) { type_tag = tag; } // to identify custom undo classes 8-16-04 VG

public:
    static unsigned short ChecksumString(const char *str,
	    unsigned short lastSum=0);
    static unsigned short ChecksumData(const void *data, int nBytes,
	    unsigned short lastSum=0);
    int GetGroupID() {return groupID;}
    const char *GetLabel() {return label;}
    int GetSize() { return size; }
    char GetTypeTag() { return type_tag; } // to identify custom undo classes 8-16-04 VG
    void SetContextInfo1 (int value) { context_info_1 = value; } // encode context 8-17-04 VG
    void SetContextInfo2 (int value) { context_info_2 = value; } // encode context 8-17-04 VG
    void SetContextInfo3 (char value) { context_info_3 = value; } // encode context 8-17-04 VG
    void SetContextInfo4 (char value) { context_info_4 = value; } // encode context 8-17-04 VG
    int GetContextInfo1() { return context_info_1; } // encode context 8-17-04 VG
    int GetContextInfo2() { return context_info_2; } // encode context 8-17-04 VG
    char GetContextInfo3() { return context_info_3; } // encode context 8-17-04 VG
    char GetContextInfo4() { return context_info_4; } // encode context 8-17-04 VG
    virtual void DebugDump(); // see whats going on... 3-19-03 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
    friend class UndoList;
};

//
// Class for holding, fetching and restoring widget settings.  See USING for
// more information.
//
class widgetState;
class WidgetStates {
    widgetState **states;
public:
    WidgetStates(Widget *widgets=NULL);
    WidgetStates(WidgetStates &ws);
    ~WidgetStates();
    void Restore();
    void Update();
    unsigned short Checksum(unsigned short lastSum=0);
    int Size();
};

// Value for RecordUndo checkAgainst parameter to skip checksumming.
#define NO_CHECKSUM (WidgetStates *)1

// Procedure called when the UndoList's "saved" state changes
typedef void (*SavedStateChangeProc)(Boolean saved, void *arg);

//
// Holds lists of undo and redo operations and executes undo and redo
// operations.  See USING for more information.
//
class UndoList {
    UndoOperation *m_undo;	// The undo record list
    UndoOperation *m_redo;	// The redo record list
    int m_undoOpCount;		// Count of stored undo operations
    int m_undoMemUsed;		// Memory (in bytes) dedicated to the undo list
    char m_inUndo;		// Marker used for preventing undo and redo from
 				//   being triggered by their own playback
    Boolean m_isSavedState;	// Set by MarkSavedState or by restoring an undo
 				//   op recorded when m_isSavedState was True;
    Widget *m_undoButtons;	// List of undo menu item widgets for dimming
    Widget *m_redoButtons;	// List of redo menu item widgets for dimming
    Widget *m_undoMenuItems;	// Undo menu item widgets for label changes
    Widget *m_redoMenuItems;	// Redo menu item widgets for label changes
    SavedStateChangeProc m_changeProc;
    void *m_changeProcArg;    	// Saved argument for changeProc

    static int M_nextGroupID;	// For generating undo group ids

    // undo.cxx
    void trimUndoList(int maxLength, int memLimit);
    void clearUndoList();
    void clearRedoList();
    void updateUndoDimAndLabel();
    void updateRedoDimAndLabel();
    void unregisterUndoMenuItem(Widget menuItem);
    void unregisterRedoMenuItem(Widget menuItem);
    void deleteUndoGroup(UndoOperation **from);
    static void undoItemCB(Widget, XtPointer, XtPointer);
    static void redoItemCB(Widget, XtPointer, XtPointer);
    static void undoItemDestroyCB(Widget, XtPointer, XtPointer);
    static void redoItemDestroyCB(Widget, XtPointer, XtPointer);

public:

    // undo.cxx
    UndoList();
    virtual ~UndoList();
    void Undo();
    void Redo();
    void Clear();
    void AddOp(UndoOperation *undoOp, Boolean affectsSavedState=True);
    Boolean RemoveUndoItem(int groupID);
    Boolean UndoDataAvailable();
    Boolean RedoDataAvailable();
    Boolean IsSavedState() {return m_isSavedState;}
    void SetSavedStateChangedProc(SavedStateChangeProc proc=NULL,
	    void *arg=NULL) {m_changeProc = proc; m_changeProcArg = arg;}
    void RegisterUndoMenuItem(Widget menuItem);
    void RegisterRedoMenuItem(Widget menuItem);
    void RegisterUndoButton(Widget button);
    void RegisterRedoButton(Widget button);
    static int GetUndoGroupID();
    void UnRegisterAll();// 08-26-2004 91722 MEM

    // uiMonitor.cxx
    void MonitorActivate(Widget w, const char *undoLabel=NULL);
    virtual void DebugDump(); // 3-19-03 VG
};

#endif
