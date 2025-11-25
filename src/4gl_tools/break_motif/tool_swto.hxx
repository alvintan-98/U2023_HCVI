////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2005


#ifndef SWTO_HXX
#define SWTO_HXX

#include <LTXSheetTestObject.hxx>


#include <evm_toolbar.hxx>

#ifndef PM_CACHE_HXX
#include <pm_cache.hxx>
#endif

#include "include/Breakpoint.h"
#include <UTL_Breakpoint.h>
#ifndef Spreadsheet_H
#endif

// this datastructure provides one stop shopping for the various
// tool bar buttons. There are several pixmaps and tips that we
// we need to track and keep in sync.
struct ToolBarConfig {
    const char * name;                  // the name that will appear
    const char **pixmap_data; // data for the embedded PIXMAP, for our button when armed
    const char * tip;                   // tip to add to our button
    int          button_type;
    int          id;                    // could be cache id or menu id
    XtCallbackProc activateCallback;    // toolbar item's callback function
};

// variables for the tool bars
extern evm_toolbar *Toolbarx;               // digital tool's toolbar
extern pm_cache *Tb_icons;               // tool bar icons...

extern ToolBarConfig Standard_tb_config[];


enum SL_COLUMN
{
 // SLC_ENABLE = 0,
  SLC_BREAKPOINT = 0,
  SLC_LAST
};


class SwBreakObject : public SwTestObject
{
protected:

public:
  // initializes our test object. top_widget is considered the
  // parent for any internal calls that require a parent.
  SwBreakObject (XtAppContext app, const char * name, Widget top_widget = NULL);

  // close down all channels and clean up
  ~SwBreakObject ();

  // derived classes can support their own minor commands by overriding
  // this funtion. This is called with the "sheet" major command
  virtual GART_ERR_CODE DoSheet ( TestData *, char **);
  virtual void InsertSheet(Widget sheetWidget, SpreadsheetInterface * sheetInterface);



};


  class DiagLoopSheet : public SpreadsheetInterface
{
    public:
        DiagLoopSheet();
        ~DiagLoopSheet(){}

        // adjusts column 0 to LoopWidth and sets column 1 to
        // ON_OFF_WIDTH
        void AdjustColumns(int LoopWidth);

        // updates the dimensions of the spreadsheet based upon number of
        // loops found in the current breakpoint.
        void UpdateListSize();

        // gets the string for the target cell. Caller must delete [] returned
        // string.
        virtual char *FetchCellText( int row, int col, Boolean, Boolean );

        // returns the style of Plain no edit for column 0 and
        // returns the style Toggle for column 1
        void FetchCellStyle( int row, int col, SHStyleData *style );

        // stores the data into the target cell - only column 1
        // accepts input - "on" or "off" and is case sensitive
        virtual Boolean StoreCellText(int row, int col, const char * text,
                                      Boolean , SHUndoEvent*);

};


class EditorSheet : public SpreadsheetInterface
{
protected:
    UTL_Breakpoint *m_BrkptObject;
    evm_multimenu *m_menu_control; // pop-up menu
    int m_totalRowCut;  // Use to monitor the undo cut and redo cut process
    int m_rowUndo;      // Use to monitor the undo cut and redo cut process

public:
    EditorSheet();
    EditorSheet(Arg args[], Cardinal ac, Widget sheet, Widget applyBut, Widget currentBut);
    ~EditorSheet();

    bool isUndoCut();  // determine whether this is undo cut or redo cut
    void ExamineObject(UTL_Breakpoint *object);
    void PostBGMenu(int row, int col, XEvent *event );

    // gets the string for the target cell. Caller must delete [] returned
    // string.
    virtual char *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp);

    // stores the data into the target cell - only column 1
    // accepts input - "on" or "off" and is case sensitive
    virtual Boolean StoreCellText(int row, int col, const char * text,
                                      Boolean , SHUndoEvent* undoEvent = NULL);
    virtual Boolean setCellText(int row, int col, const char *text);

    void setBreakpointObject(UTL_Breakpoint *brkObj) { m_BrkptObject = brkObj; }
    UTL_Breakpoint *getBreakpointObject() { return m_BrkptObject; }
    const UTL_Breakpoint *getConstBreakpointObject() { return (const UTL_Breakpoint *)m_BrkptObject; }
    void resync_size(Boolean suppressRedraw = False);
    void CutRows(int nCut, int atRow);
    int NumRows();
    evm_multimenu *createSheetMenu();
    static void do_menu1 ( Widget, XtPointer, XtPointer );
 //   friend class deleteRowUndoOp;

};


// have to do this b/c of the defaults vs FetchCellText cause the undo checksum to fail.
class deleteRowUndoOp : public UndoOperation
{
  undoApplyResult Apply(UndoList*);
protected:
  EditorSheet * m_sheet;
  int m_row;
  int m_col;
  char *m_old;
  char *m_new;

public:
  deleteRowUndoOp(EditorSheet * sheet, int ss_row, int ss_col, const char * newText,
              const char *oldText, int undoGroupID=0, const char *undoLabel=LABEL_WITH_CONTENT);

  virtual ~deleteRowUndoOp();
};





class ViewSheet : public SpreadsheetInterface
{
protected:
    UTL_BreakpointList m_brkptList;
    evm_multimenu *m_menu_control; // pop-up menu

public:

     ViewSheet();
     ~ViewSheet();

     // store and draw the data
     void ExamineObject(const UTL_BreakpointList &object);

     // gets the string for the target cell. Caller must delete [] returned
     // string.
     virtual char *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp);

     void FetchCellStyle( int row, int col, SHStyleData *style );

     void resync_size();

     int NumRows();
     void setBreakpointList(const UTL_BreakpointList &brkptLst) { m_brkptList = brkptLst; }
     UTL_BreakpointList getBreakpointList() const { return m_brkptList; }
     evm_multimenu *createSheetMenu();
     static void do_menu1 ( Widget, XtPointer, XtPointer );

     void PostBGMenu(int row, int col, XEvent *event );
};


#endif

