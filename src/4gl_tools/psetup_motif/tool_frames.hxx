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

#ifndef _tool_frames_hxx_
#define _tool_frames_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef SYMTAB_HXX
#endif
#ifndef OBJECT_FINDER_HXX
#endif

#include "globalWid.hxx"

#ifndef TOOL_GLOBALS_HXX
#include "tool_globals.hxx"
#endif

#define EVW_MAX_TRANSITION     255 // 255  /* Keep one less than power of 2 */
#define WAV_NO_TIME         -100.0 // no time value
#define WAV_COMPUTE_TIME     -10.0 // indicator to compute time value
#define WAV_MIN_TIME           0.0 // minimum valid time value
#define WAV_MAX_TIME         10000 // maximum valid time value


#define LOW_EVENTS       0x3f
#define FIXED_SLOPE      2  // 4 
#define DATALINE         3
#define COMPARELINE      2
#define ARROW_CENTER_SHIFT (DATALINE*3)
#define GO_UP            0
#define GO_DOWN          1
#define MAX_TRANS_VALUE  (UTL_CONTINUE+1)
#define HAS_N            0
#define HAS_H            0x1
#define HAS_L            0x2
#define HAS_T            0x4


class PSetXMLEvtHandler;
#define MAX_UNDO_LABEL_LEN 25

inline int maxWidth(int a, int b) { return a >= b ? a : b; }
extern void removeWhiteSpace(char *string);
extern const char * get_value_string(Expr * ee);
extern const char * get_expr_string(Expr * ee);

//******************************************************************************
//
//     C O N T E X T   N O D E   A N D   T R E E    S T U F F       
//
//******************************************************************************
// provides means to delete the contents of the tree node
// properly DO NOT ADD TO THIS CLASS.
class context_node : public tree_node  
{             

protected:
    int m_weight;
public:
  context_node( char ntype, void* ndata, int weight = 1 ); 
  ~context_node();
  void report();

  int get_weight() {return m_weight;}
  void set_weight(int weight) {m_weight = weight;}
};

// provides means to delete the contents of the tree house
// properly DO NOT ADD TO THIS CLASS.
class context_tree_house : public tree_house 
{

    protected:
        void unravel_weighted ( tree_node *what );

    public:
      context_tree_house(){}
      ~context_tree_house(){};
      tree_node *create_node ( char ntype, void* ndata ); // creates  a folder|file and tags it with data.    
    
      /// takes care of spanned rows in the pin groups for the timeset panel
      virtual void unravel ( tree_node *what ); // walks the tree data structure and determines what is visible depending on folder states    
};


class    ViewSheetAdapter : public SheetAdapter
{
    public:
        ViewSheetAdapter();
        ~ViewSheetAdapter();
    
        virtual int SSRowToView(int ss_row)  { return ss_row;}
		virtual void ZapRow(int ss_row, int from_col, int to_col);

};


class TreeRowContext : public EW_Context
{
    protected:
        int m_main_row;
        int m_sub_row;

    public:
        TreeRowContext(const char * context_name, ev_type context_type,int editor_type, 
                       int main_row=-1, int sub_row=-1);
        virtual ~TreeRowContext();

        virtual int GetMainRow(){return m_main_row;}
        virtual int GetSubRow(){return m_sub_row;}
};

//******************************************************************************
//
//      E   D   I   T   O   R   V  I  E  W    D  A  T  A        
//
//******************************************************************************

class EditorViewData
{    
    protected: 
        PSetupToolApp * _appTool;
        Boolean m_needs_apply;

        // these settings s/b saved when the editor is closed and 
        // cleared out when a new object is viewed. 
        
        // scrollbar settings
        int m_vsb;
        int m_hsb;

        // entry cell settings
        int m_current_entry_row;
        int m_current_entry_col;

        int m_num_sheet_rows;
        int m_num_sheet_cols;

        int *m_row_heights;
        int *m_col_widths;

        /// called from ClearView to allow derived classes to clear their personal reserves
        virtual void clearView() {}
    public:
        EditorViewData(PSetupToolApp *);
        virtual ~EditorViewData();

        virtual EW_Context * MakeEditorContext(){return NULL;}
        virtual void ContextChanged(const  EW_Context*){}
        virtual void ExpandAll(Boolean){};

        virtual void StoreView(EW_Editor*){}
        virtual void ApplyView(EW_Editor*){}
        void ClearView();

        Boolean NeedsApply() {return m_needs_apply;}
        void SetNeedsApply(Boolean value) {m_needs_apply = value;}

        virtual const EW_Context * GetRowContext(int view_row){return NULL;}
};

/// TreeEditorViewData is an abstract class. You must define what it 
/// means to make an editor context and context change
/// right now you have to do your own store and apply
class TreeEditorViewData : public EditorViewData
{    
    protected: 
        context_tree_house * m_context_datasource;
        /// called from ClearView to allow derived classes to clear their personal reserves
        virtual void clearView();

    public:
        TreeEditorViewData(PSetupToolApp *);
        ~TreeEditorViewData();

        // generally usefull when I have to set a new view. For example, when an entry
        // is added/deleted/changed, I have to re-read the object to get the proper coordinates
        //  into each node. haveing the old available, I can compare and reopen folders as possible
        context_tree_house * GetDataSource() {return m_context_datasource;}
        void SetDataSource(context_tree_house * new_ds) {m_context_datasource = new_ds;}

        virtual EW_Context * MakeEditorContext() = 0;
        virtual void ContextChanged(const  EW_Context*) = 0;
        virtual void ExpandAll(Boolean expand);

        // right now you have to do your own store and apply
        virtual void StoreView(EW_Editor* editor) = 0;
        virtual void ApplyView(EW_Editor* editor) = 0;

         /// returns the pointer in the view tree for this visible row
        virtual const EW_Context * GetRowContext(int view_row);

        /// functions dealing with the tree house
        virtual char GetRowNodeType(int view_row);
        virtual char GetRowFolderState(int view_row);
        virtual int GetRowNodeLevel(int view_row);
        virtual int GetNumVisible();

        virtual void OpenFolder(int view_row);
        virtual void CloseFolder(int view_row);

        virtual void OpenAllFolders();
        virtual void CloseAllFolders();

        virtual void SetRowFileSelectState(int view_row, char value);
        virtual char GetRowFileSelectState(int view_row);

        virtual const EW_Context * GetRootContext();
        virtual int GetNumRootRows();

};

// these are generally meant to help the application w/ proper context when the pointer might be
// grabbed, but can be used any time after makeCell has been called. These will reside in spare_1
// of the cacheCell
enum PatternSetupCellBits
{
    PS_IS_DEFAULT = 0,
    PS_IS_MAIN_ROW = (1 << 0),      // if 0, then it's a sub row unless row 0 (heading row)
    PS_IS_LABEL_ROW = (1 << 1),     // if 0, then it's data
    PS_IS_DRIVE_TYPE = (1 << 2),    // if 0, then it's a compare
    PS_IS_READ_ONLY = (1 << 3),     // if 0, then writable
    PS_IS_EMPTY = (1 << 4),
    PS_IS_HEADING = (1 << 5),       // row or column headings
    PS_IS_EXPRESSION = (1 << 6),    // if 0, then not an expression
    PS_IS_INHERITED = (1 << 7)      // if 0, then not an inherited
};

//******************************************************************************
//
//      E   D   I   T   O   R   S   H   E   E   T
//
//******************************************************************************
class EditorSheet : public SpreadsheetInterface
{
    private:    

    protected:
        int m_lastClick;
        int m_clickRow;
        int m_clickCol;
        int m_freeze_col;

        // BSB. Use this flag to allow paste for cells if needed
        Boolean m_bEnablePaste;

        evm_multimenu * m_popup_menu;
        TransCounter64  m_last_system_tc; 
        Gcm*            _gcm;
        EW_Editor*      _ew;

        // derived class can specify a special paste handler
        SHPasteHandler * m_paste_handler;

        int m_setRow; // last successful row sent to StoreCellText for enterUndoOperation
        int m_setCol;// last successful col sent to StoreCellText for enterUndoOperation

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) =0;
        virtual Expr * getCellExpr( int ss_row, int ss_col ) 
                            {return NULL;};

        virtual evm_multimenu * create_popup_menu() = 0;

        virtual void setMinFreezeCol(int col) {m_freeze_col = col;}

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True) =0;

        // sets the text into the object cell. returns True if successful,
        // false otherwise.
        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL)
                                        {return True;}

        // returns True if the cell has been clicked on again
        // within the double click time
        virtual Boolean is_double_click(int row, int col, Time currentTime);

        // allow derived classes to update their internal data structures based on
        // the current m_object_holder.
        // 100903 06-09-2005 MEM  added return 
        virtual Boolean calculate_internals() {return False;}; 

        // redraw a cell if it has an expression with a tc > old system tc
        virtual void RedrawCellTC ( int, int, TransCounter64 ) {};

	    // data hiding API to access the cached system TC  
        void set_system_tc (TransCounter64 value ) { m_last_system_tc = value; }
        TransCounter64 get_system_tc () { return m_last_system_tc; }

        // determines the range of visible cells
        virtual Boolean getVisibleBoundary(int &fromRow, int &fromCol, int &toRow, int &toCol,
                                           int offset_x = 0, int offset_y = 0);

        // locates the named object and checks it for use in the 
        // sheet. Sends error message to status and returns NULL if error
        virtual BaseSymbol * findProposedObject(const char * name);

        // returns bs->GetName() or cadenceptr->GetMidName()
        virtual const char * getName(BaseSymbol *bs); 

        // 100088 5-11-2005 MEM used by envision_object_list callback to enter the data
        virtual void got_object_string( int row, int col, char * object_name, 
                                        ev_type object_type);

        // 101454 06-27-2005 MEM moved from etest_frames
        virtual int getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height);
       
        // 100088 5-11-2005 MEM used by envision_object_list to pass the sheet context to
        // the function
        static void got_object_cb(Widget widget, XtPointer client, XmSelectionBoxCallbackStruct *cbs);       

        // 105401 01-12-2006 MEM define if derived needs to update columns
        // after being resized.
        virtual void adjustColumns(Boolean suppressRedraw) {}

        //  03-22-2007 MEM define if derived needs to update columns
         // after being resized.
        virtual void adjustRows(Boolean suppressRedraw) {}

        /// returns what happened in the toggle area - available on TreeEditorViewData only
        virtual int toggle_folder_state ( int row, int bgox, XEvent* event );

        /// returns true if the column answers to toggle events false otherwise
        virtual Boolean columnToggles(int /*col*/) {return False;}

        /// zap the sheet's casche table
        virtual void zapCache();

        /// if no view data, then return NULL since all viewdata should derive from this.
        virtual EditorViewData * getViewData()=0;
        /// if not a TreeEditorViewData, then return NULL
        virtual TreeEditorViewData * getTreeViewData()=0;

        /// returns the sheet's adapater.
        virtual ViewSheetAdapter * GetSheetAdapter() = 0;

        virtual const EW_Context * getRowContext(int ss_row);
        EW_TYPE getRowEditorType(int ss_row);

        /// returns tree node type - available on TreeEditorViewData only
        virtual char getRowNodeType(int ss_row);
        /// returns open/close state - available on TreeEditorViewData only
        virtual char getRowFolderState(int ss_row);

        /// returns tree node level - available on TreeEditorViewData only
        virtual int getRowNodeLevel(int ss_row);

        /// set and get the file selection state - available on TreeEditorViewData only
        virtual void setRowFileSelectState(int ss_row, char value);
        virtual char getRowFileSelectState(int ss_row);

        /// open/close the tree folder - available on TreeEditorViewData only
        virtual void closeFolder(int ss_row);
        virtual void openFolder(int ss_row);

        /// returns the pixel area for the folder's toggle area - available on TreeEditorViewData only
        virtual void getToggleArea( int ss_row, int ss_col, int& from_x,  
                                  int& from_y,  int& to_x, int& to_y );
        /// calculate the offset where the toggle would be
        virtual void getCellToggleOffset(int ss_row, int, int& fromOffset, int& toOffset);

        // returns the pixmap for the corresponding row (None)
        virtual Pixmap GetPixMap(ev_type);
        virtual Pixmap GetPixMap(ExprFundementalType);

        virtual UndoList * getUndoList();
        virtual void zap(){};
        virtual void setMainRow(int main_row) {}
        virtual int getMainRow(int ss_row) {return ss_row;}

        virtual ev_ExprDisplayMode getDisplayMode();

        /**
         * Makes an XML string representing the selected rows in serialized form.
         * Selected rows are interpreted by the derived sheet. Caller is
         * responsible for deleting the returned string.
         * 
         * @param fromRow Starting spreadsheet row
         * @param toRow   Ending spreadsheet row
         * 
         * @return allocatedString
         */
        virtual EV_String* makeDeepSelectionString( int fromRow, int toRow );

        /**
         * Serializes the nested contents of the main row pointed to by ss_row.
         * Caller is responsible for deleting returned string.
         * 
         * @param ss_row The sheet row, only needed if we're doing an
         *               undo
         * @param main_row Main row to be serialized
         * @param mode - 0 means this is an undo, 1 means it is a paste
         * 
         * @return Returns an allocated XML string representing the seraialized main
         * row of object data.If no data available will return NULL.
         * 
         */
        // virtual char * serialize(int ss_row, int main_row, int mode = 0) {ss_row; main_row; mode;return NULL;}

        virtual EV_String* serialize(int ss_row, int main_row, int mode = 0);

        /**
         * Convert spreadsheet row numbers to object main row numbers
         * 
         * @param fromRow   Starting spreadsheet row
         * @param toRow     Ending spreadsheet row
         * @param fromMainRow
         *                  Staring main object row
         * @param toMainRow Ending object main row.
         * 
         * @return False if an invalid row is given or if the result is non sensical.
         */
        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
                {return False;}

        /**
         * Provides the framework for a multiple row deep clear..
         * 
         * @param fromRow Starting spreadsheet row
         * @param toRow   Ending spreadsheet row.
         * @param label   This is the undo label
         */
        virtual void clearDeepSelection(int fromRow, int toRow, const char *);

        /**
          * For hierarchial sheets, returns the number of the object's
          * main row. Otherwise returns -1.
          * 
          * @return 
          */
        virtual int getMaxMainRows(){return -1;}

    public:
        // the xresources with the interface provides heading for column
        EditorSheet(EW_Editor* ed, Arg args[], Cardinal ac, Widget sheet, Gcm *gcm,
                    const char ** headings, int numRows, int numCols,
                    shHeadings row_heading_type = SH_NO_HEADING);
        ~EditorSheet();

        // does this editor handle this type of event?
       virtual Boolean IsMyEvent(EW_Event::EW_EVENT_ID) {return False;}

       // make sure we're on the right page
       virtual int CustomUndoPreApply(UndoOperation *uox);

       /// provide at buffSize least MAX_UNDO_LABEL_LEN + 4
       virtual void MakeLabel(const char * currentLabel, const char * newText, char * buff, int buffSize);

        /**
         * Copies the deep selection string onto the xclipboard
         * 
         * @param fromRow Starting spreadsheet row
         * @param toRow   Ending spreadsheet row.
         */
       virtual void DeepCopyToClipboard(int fromRow, int toRow);

       /**
        * First does a deep copy of the selected main rows and then clears the selected main rows by 
        * calling clearDeepSelection.
        * 
        * @param fromRow Starting spreadsheet row.
        * @param toRow   Ending spreadsheet row.
        */
       virtual void DeepCutToClipboard(int fromRow, int toRow);

       virtual void DeepPasteFromClipboard(int fromRow, int toRow);

       virtual void DeepClear(int row, int groupId, const char * label){}
       virtual PSetXMLEvtHandler * GetXMLEvtHandler(){return NULL;}
       virtual void InsertMainRow(int main_row){}
       virtual void InsertSubRow(int main_row, int sub_row){} // BSB
       virtual int GetGroupId();
        /**
         * Recalculates the dimension of the spreadsheet. No redraw is done if suppressRedraw is True
         * 
         * @param suppressRedraw
         * 
         * @return -- True if resize was performed
         */
        Boolean SetObject(int suppressRedraw=False);

        /**
         * Virtualized wrapper for SetObject.
         */
        virtual void UpdateDisplay();

        /**
         * Zap the sheet's cache and redraw if suppressRedraw is False
         * 
         * @param suppressRedraw -- if false, then redraw, else suppress
         *                       the redraw.
         */
        virtual void FlushContents(Boolean suppressRedraw = False);
                
        // returns the number of rows in the object. returns 0 if no
        // object found. 
        virtual int GetNumOfObjectRows() { return 0; }

        // returns the number of columns in the object. returns 0 if no
        // object found;
        virtual int GetNumOfObjectCols() { return 0;}

        virtual int GetNumOfDisplayRows() { return GetNumOfObjectRows();}
        virtual int GetNumOfDisplayCols() { return GetNumOfObjectCols();}

        virtual BaseSymbol * GetEnvisionObject();
        virtual void ExpandAll(Boolean expand);
        virtual void Unhide(){};

        /// seed the pin finder if appropriate and invoke it.
        virtual void invokePinFinder();

        /// close all of the sheet's private dialogs
        virtual void AbortDialogs(){}

        virtual void DisableDialogs(Boolean enable){}

        virtual void OpenAllFolders();
        virtual void CloseAllFolders();

/**
*         used for undoing toggle state and assumes that ss_row
*         is actually a main row. if openIt is True, then we
*         want to open the folder, else close it. If the folder
*         state changes, it returns True. else False.
*/
        virtual Boolean UndoFolderState(Boolean openIt, int ss_row);

        // set the display mode so proper representation is returned
        virtual void SetDisplayMode(int suppressRedraw = False);

        void SpawnTool(int row,int col);

        // invokes the appropriate finder for the target expression
        virtual void InvokeExpr(int row, int col) {}

        // looks for double clicks and Spawns tool if found
        virtual Boolean MouseEvent (int row, int col, XEvent *event);

        virtual void EntryCellChange(int row, int col);

        // draws the object's icon
        virtual void DrawCell(int row, int col);

        // gets the string for the target cell. Caller must delete [] returned
        // string.
        virtual char *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp);

        // stores the data into the target cell
        virtual Boolean StoreCellText(int row, int col, const char *text,
                                      Boolean isCellOp, SHUndoEvent* undo=NULL);

        virtual Boolean IsCellSelectable(int row, int col);
        virtual Boolean IsCellWriteable(int row, int col);
        
        virtual void AdvanceSeekCell( int dir );
        virtual void ResetSeekPosition();

        // default doesn't expand
        virtual Boolean CanPasteClipboard();

        virtual void Freeze();
        virtual void Freeze(int ss_col);

        virtual EW_TYPE GetEditorType();
        virtual EW_Editor * GetEditor() {return _ew;}
        virtual EW_Application * GetApplication();

        // call the application defined functions:
        virtual void UpdateStatus(const char * msg);
        virtual void AlertStatus(const char * msg);

        // BSB
        virtual void EnablePaste(Boolean bEnable = True) { m_bEnablePaste = bEnable; }
        Boolean GetEnablePasteFlag() { return m_bEnablePaste; }
        virtual void SelectReallyPastedCells() {}


        friend class PSetXMLEvtHandler;
};
//******************************************************************************
//******************************************************************************

/// abstract editor for the pattern setup tool
/// you must define your own get vsb and hsb and
/// GetSheet, onMenuSelect, onToolbarSelect
class PSetupEditor : public EW_MotifEditor
{
    protected:
        EditorSheet* m_last_sheet;

    public:

        PSetupEditor(EW_LayoutManager * lo, EW_Context * context, EW_TYPE editor_type);
        ~PSetupEditor(){};

        virtual EditorSheet * GetSheet()=0;
        virtual Widget GetHSB();
        virtual Widget GetVSB();

        /// set or clear the cursor on the tool, current editor, and browser if enabled.
        virtual void SetWatchCursor(Boolean setIt);

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element) = 0;
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element) = 0;

        virtual void HandleEvent(EW_Event::EW_EVENT_ID, EW_Element * from_element );
        virtual void HandleEvent(EW_Event * event, EW_Element * from_element );

        virtual void SetLastSheet(EditorSheet* sheet){m_last_sheet = sheet;}
        virtual EditorSheet* GetLastSheet() {return m_last_sheet;}

        virtual Pixmap GetPixmap(int which );
        
        /**
         * Returns the editor's widgets to pre-loaded condition. It does nothing to the view. 
         */
        virtual void ResetInternals(Boolean suppressRedraw=False);

        /// Zaps the editor's main sheet's cache. Editor's with more than 1 sheet must derive this
        virtual void FlushContents(Boolean suppressRedraw=False);

        virtual void ExpandAll(Boolean expand);
        virtual void Unhide();

        /// close all of the sheet's private dialogs
        virtual void AbortDialogs(){}
        virtual void DisableDialogs(Boolean enable){}

        /// derived editors should do what they need to b/c they are going away.
        virtual void PrepareUnmanage();
};


#include "expat.h"

/**
 * Base class for event handlers.
 */
class XMLEvtHandler
{
public:

	XMLEvtHandler();
	virtual ~XMLEvtHandler() {}

	virtual void OnPostCreate(void);
	virtual void OnStartElement(const XML_Char* name, const XML_Char** attrs);
	virtual void OnEndElement(const XML_Char* name);
	virtual void OnCharacterData(const XML_Char* data, int len);
	virtual void OnProcessingInstruction(const XML_Char* target, const XML_Char* data);
	virtual void OnComment(const XML_Char* data);
	virtual void OnStartCdataSection(void);
	virtual void OnEndCdataSection(void);
	virtual void OnDefault(const XML_Char* data, int len);
	virtual bool OnUnknownEncoding(const XML_Char* name, XML_Encoding* pInfo);
	virtual void OnStartNamespaceDecl(const XML_Char* prefix, const XML_Char* uri);
	virtual void OnEndNamespaceDecl(const XML_Char* prefix);
	virtual void OnXmlDecl(const XML_Char* version, const XML_Char* encoding, bool isStandalone);
	virtual void OnStartDoctypeDecl(const XML_Char* doctype, const XML_Char* sysId, const XML_Char* pubId, bool hasInternalSubset);
	virtual void OnEndDoctypeDecl(void);
};

class XMLParser
{
private:

	XML_Parser     m_parser;
	XMLEvtHandler* m_pHandler;

public:

	XMLParser(XMLEvtHandler* pHandler);

	~XMLParser();

	/**
	 * Create a new parser.
	 */
	bool Create(const XML_Char* encoding = NULL, const XML_Char* sep = NULL);

	/**
	 * Destroy the current parser, if any.
	 */
	void Destroy(void);

	/**
	 * Parse the data pointed to by buf.
	 */
	bool Parse(const char* buf, size_t len, bool isFinal = true);

	/**************************** Parser callback enable/disable methods **/

	/**
	 * Enable/Disable the start element handler.
	 */
	void EnableStartElementHandler(bool enable = true);

	/**
	 * Enable/Disable the end element handler.
	 */
	void EnableEndElementHandler(bool enable = true);

	/**
	 * Enable/Disable the element handlers.
	 */
	void EnableElementHandler(bool enable = true);

	/**
	 * Enable/Disable the character data handler.
	 */
	void EnableCharacterDataHandler(bool enable = true);

};

class PSetXMLEvtHandler : public XMLEvtHandler
{
protected:
    EditorSheet * _sheet;

    EV_String m_element;
    int m_main_row;
    int m_sub_row;
    int  m_sheet_row;
    int  m_mode;
    char * m_label;
    int m_group_id;
    Boolean m_keep_going;

    virtual int getSelectionRow(int& ss_row);
    virtual int getSelectionRow();
    virtual int getMainRow(int ss_row);

public:

	PSetXMLEvtHandler(EditorSheet * sheet);
    ~PSetXMLEvtHandler();
    virtual void SetLabel(const char * label);
    virtual void SetGroupId(int groupId){m_group_id = groupId;}
    virtual int GetGroupID(){return m_group_id;}
    virtual const char * GetLabel(){return m_label;}
    
    /** retrieve the name of the current element name */
    void SetElement( const char * );
};
#endif

