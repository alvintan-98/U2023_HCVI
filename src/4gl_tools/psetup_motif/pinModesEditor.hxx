////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2007 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _PIN_MODES_HXX_
#define _PIN_MODES_HXX_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif
#ifndef CACHE_TABLE_HXX
#include <CacheTable.hxx>
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "mtplib/ev_type.h"
#endif
#ifndef MOTIF_EDITOR_WORKS_HXX
#include <MotifEditorworks.hxx>
#include "include/primitives.h"
#include "include/evm_multimenu.hxx"
#include "include/tr_typedefs.h"
#include "include/Editorworks.hxx"
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "include/SaUi_Utility.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "mtplib/ev_type.h"
#endif
#ifndef Spreadsheet_H
#include <spreadsheet.hxx>
#endif
#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif
#ifndef _gcm_enh_hxx_
#include <gcm_enh.hxx>
#endif
#include "globalWid.hxx"

#ifndef _tool_frames_hxx_
#include "tool_frames.hxx"
#include "include/primitives.h"
#include "include/evm_messagebox.hxx"
#include "include/evm_multimenu.hxx"
#include "include/ev_object_finder.hxx"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/spreadsheet.hxx"
#include "include/common_code.hxx"
#include "include/evm_noname.hxx"
#include "include/bgo_base.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/expr.hxx"
#include "include/symtab.hxx"
#include "include/EVO_SyncReference.hxx"
#include "include/l_list.hxx"
#include "include/fm_tool_help.h"
#include "include/Spec.hxx"
#include "include/gcm_enh.hxx"
#include "4gl_tools/psetup_motif/globalWid.hxx"
#include "include/tr_typedefs.h"
#include "include/pm_cache.hxx"
#include "include/Editorworks.hxx"
#include "include/pointer_base.hxx"
#include "include/ProgRes.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/TestProg.hxx"
#include "include/SwTestObject.hxx"
#include "include/evm_dashboard.hxx"
#include "mtplib/ev_type.h"
#endif

class InstrModesDialog; // sbadalya 152478 04-03-2014
class PinModesSheet;
class PinModesXmlParser;
extern EW_Editor * pinModesBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

typedef struct  {
    char ** strings;
    int num_strings;
} PSET_CHOICE_STRING;

extern const char PMODE_PINS_COL;
//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class PinModesViewData : public TreeEditorViewData
{
    protected:
        void defolder(tree_node *parent, EVO_PatSetup *psetup);

    public:
        PinModesViewData(PSetupToolApp *);
        ~PinModesViewData();

        /// needed by MakeEditorContet to create the PinModesRowContext
        const char * GetContextName();
        const EW_Context * GetRootContext();

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        virtual void ContextChanged(const EW_Context* cxt);
        virtual EW_Context * MakeEditorContext();

        void StoreView(EW_Editor* editor);
        void ApplyView(EW_Editor* editor);

        void ReBuildViewData(EVO_PatSetup * psetup);
        void ReLoadViewData(const char * key = NULL);

};

//******************************************************************************
//
//     P  I  N  M  O  D  E  S     A  D  A  P  T  E  R
//
//******************************************************************************

class PinModesAdapter : public ViewSheetAdapter
{
    public:
        PinModesAdapter();
        ~PinModesAdapter();

        // pin modes have 2 row headings and 1 row ignore for the root
        virtual int SSRowToView(int ss_row)  { return ss_row-1;}

};

/**********************************************************
* *
* *              P I N   M O D E S   R O W   C O N T E X T
* *
**********************************************************/
class PinModesRowContext : public TreeRowContext
{
    protected:
        PinModesViewData * _sharedPinModesView;
        const char * m_pin_row_str;

    public:
        PinModesRowContext(const char * psetup_name, PinModesViewData* sharedPinModesView,
                           const char * pin_row_str = NULL, int main_row = -1, 
                           int sub_row=-1);
        ~PinModesRowContext();

        const char * GetPinRowStr(){return m_pin_row_str;}
        PinModesViewData * GetEditorView() {return _sharedPinModesView;}
};

//******************************************************************************
//
//     P  I  N  M  O  D  E  S    S   H   E   E   T
//
//******************************************************************************
const int PMODE_NUM_MENU = 0;
const int PMODE_NAME_MENU = 1;
const int PMODE_MODES_MENU = 2;
const int PMODE_DRIVE_MENU = 3; 
const int PMODE_COMPARE_MENU = 4;

const int PMODE_ALL_DRV_FORMATS_MENU = 5;
const int PMODE_ALL_CMP_FORMATS_MENU = 6;

const int PMODE_USED_CMP_FORMATS_MENU = 7; 
const int PMODE_USED_DRV_FORMATS_MENU = 8;

const int PMODE_DIRECTION_MENU = 9; // sbadalya 151751 11-18-2014
const int PMODE_SRCSYNC_MENU = 11; // 146075 MEM 12-06-2012 Tornado support

class PinModesSheet : public EditorSheet
{
    protected:
        PinModesAdapter *m_adapter; // talks w/ our cache table       
        InstrModesDialog *instrModesDlg; // sbadalya 152478 04-03-2014

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        const char * getCellExprName( int ss_row, int );
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 

        virtual void makeCell(int ss_row, int ss_col);

        /// get our real view data
        virtual PinModesViewData * getPinModesViewData();
        /// calculate the offset where the toggle would be
        virtual void getCellToggleOffset(int ss_row, int ss_col, int& fromOffset, int& toOffset);

        /// get the view converted to TreeEditorViewData
        virtual TreeEditorViewData * getTreeViewData() {return (TreeEditorViewData*)getPinModesViewData();}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getPinModesViewData();}

        const char * getColumnHeading(int ss_row, int ss_col);

        void setupNumMenu(int ss_row, int ss_col);
        void setupNameMenu(int ss_row, int ss_col);
        void setupSrcSyncMenu(int ss_row, int ss_col);  // 146075 MEM 12-06-2012 Tornado support
        void setupModesMenu(int menu, int ss_row, int ss_col);

        int columnToPModeMenu(int ss_col);
        virtual Boolean columnToggles(int col) {return col == PMODE_PINS_COL;}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);

        /// deletes the selected rows in reverse order
        void reverseDeleteSelected();

        /// envision object access functions
        virtual evPM_pin_modes_col getPinModeColumn(int ss_col);
        virtual Boolean isStandardString(int ss_col, const char * text);

        //////////////////////////////////////////////////////
        // static pin mode string handlers
        //////////////////////////////////////////////////////

        /// creates. Only takes care of the pin Modes -- not the
        /// defaults. returns NULL if error
        PSET_CHOICE_STRING * makePinModeChoice(evPM_pin_modes_col col);
        
        /// creates if no existent. Only takes care of the pin Modes -- not the
        /// defaults. returns NULL if error
        PSET_CHOICE_STRING * getPinModeChoice(int ss_row, int ss_col);

        //////////////////////////////////////////////////////
         // pin mode string converters
         //////////////////////////////////////////////////////
        const char * getPinModePrefix(int ss_col);
        char * convertPinModeEntry(int ss_col, const char * text);
        int getMainRow(int ss_row);
        void setMainRow(int main_row);
        int getMaxMainRows();

        void insertRows(int fromRow, int toRow, Boolean atEnd=False);
        void deleteRows(int fromRow, int toRow);

        /* Convert spreadsheet row numbers to object main row numbers
        * 
        * @param fromRow   Starting spreadsheet row
        * @param toRow     Ending spreadsheet row
        * @param fromMainRow
        *                  Staring main object row
        * @param toMainRow Ending object main row.
        * 
        * @return False if an invalid row is given or if the result is non sensical.
        */
        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

        virtual EV_String* serialize(int ss_row, int main_row, int mode=0);

        void InvokeInstrModesDlg(int row, int col); // sbadalya 152478 04-03-2014

    public:
        PinModesSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~PinModesSheet();

        Boolean SetField(int ss_row, int ss_col, int index, const char * field_string);
        void ClearBlock(int main_row);
        void UpdateDisplay();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                      int &obscuringRow, int &obscuringCol);
        Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);

        virtual void DrawCell(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual Boolean CanAutoAddRow(int row, int );
        virtual Boolean DoCustomCut();
        void EntryCellChange(int ss_row, int ss_col);

        ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

        void SetBestGuessColWidths();

        /**
          * helper function to ask the sheet if the menu entry is
          * allowed
          */
        virtual Boolean IsAllowed(EW_ENTRY_ID entry_id);

        // sbadalya 152478 04-03-2014
        /// close all of the sheet's private dialogs
        virtual void AbortDialogs();
        virtual void DisableDialogs(Boolean enable);

        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfObjectRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();
        virtual int GetNumMainRows();

        virtual void InsertPinModesRows();
        virtual void ProcessInsertRows(int nRows, int atRow);
        virtual void ProcessDeleteRows(int nDeleted, int fromRow);

        virtual void AppendPinModesRows();
        virtual void DeletePinModesRows();

        virtual PSetXMLEvtHandler * GetXMLEvtHandler();
        virtual void DeepClear(int ss_row, int groupId, const char *label);
        virtual void InsertMainRow(int main_row);

        void MoveCursorDown();
        void SetToggle(Boolean toggleSet, int menu_id);

        void spawnPackageTool(int ss_row, int ss_col);
        virtual void Unhide();
        /**
         * Creates and displays the Locate Pin dialog (do not confuse
         * this with its sub Pin Finder dialog.... sheesh
         * 
         * @param seed   String to start searching for.
         */
        void invokePinSearch(const char * seed);

        void SearchPins(boolean bGoToFirst, boolean bWrapOk, boolean bGoDown, EV_Pgid pgid);

        static void do_number_menu( Widget, XtPointer, XtPointer );
        static void do_name_menu( Widget, XtPointer, XtPointer );
        static void do_pinModes_menu( Widget, XtPointer, XtPointer );
        static void do_srcsync_menu( Widget w, XtPointer client_data, XtPointer ); // 146075 12-06-2012 MEM for Tornado
        static void InstrModesDlgSelCallback( Widget, XtPointer, XtPointer); // sbadalya 152478 04-03-2014

        friend class PinModesXmlParser;
};

//******************************************************************************
//
//      P  I  N  M  O  D  E  S    E  D  I  T  O  R
//
//******************************************************************************
class PinModesEditor : public PSetupEditor
{
    protected:
        PinModesSheet * m_pin_modes_sheet;
        Widget spreadsheet;

    public:
        PinModesEditor(EW_LayoutManager * lo, Widget parent, 
                     EW_Context * context, Gcm *gcm);
        ~PinModesEditor();

        EditorSheet * GetSheet() { return m_pin_modes_sheet;}

        virtual void SetEditorMenus(EW_EntryValue * value );

        /**
          * helper function to ask the sheet if the menu entry is
          * allowed
          */
        virtual Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /**
         * returns the entry cell's string IF the entry cell is a pin cell else NULL.
         * Caller must delete returned string.
         * 
         * @return char * if success, else NULL
         */
        char * GetActivePinString();

        /**
         * Get rid of the single sheet's cache and resize the sheet to empty conditions.
         */
        virtual void FlushContents(Boolean suppressRedraw = False);
        virtual void SetContext(EW_Context* ctx);
        // sbadalya 152478 04-03-2014
        /// close all of the sheet's private dialogs
        virtual void AbortDialogs();
        virtual void DisableDialogs(Boolean enable);

};

//******************************************************************************
//
//     PinModesXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class PinModesXmlParser : public PSetXMLEvtHandler
{
 private :
     char * m_pin_string;// so we know if we have an empty pin string during undo

  protected:

 public:
  PinModesXmlParser(PinModesSheet *sheet );
  virtual ~PinModesXmlParser();
  
  /** Called when a start element is encountered. `name' contains name of
      the element, and `attrs' element's attributes. `attrs' is an array
      of strings, each a pair with the attribute name first, with its
      value in the element following.
  */
  void OnStartElement(const XML_Char* name, const XML_Char** attrs);
  
  /** Called when an end element is encountered. See above.
   */
  void OnEndElement(const XML_Char* name);
  
  /**  A block of plain text. -- note, it will need white space removed */
  void OnCharacterData(const XML_Char* data, int len);


};

// sbadalya 152478 04-03-2014
//******************************************************************************
//
//      Instrument specefic pinmode dialog
//
//******************************************************************************
class InstrModesDialog
{
private:
    EVO_PatSetup *patSetupObj;
    int mainRow;    // object main row
    int subRow;     // object sub row

    Widget selectionBox; // main widget
    Widget scrolledWindow;
    Widget rowColWidget;

    typedef struct {
        std::string instrument;
        std::string field;
        std::string value;
        std::vector <std::string> valOptions;
    } InstrMode;

    std::vector <InstrMode> modesArray;

    std::vector <Widget> combosArray;

    void CreateDialog(Widget parent);
    void MakeComboBoxes();
    void InitComboBoxes();
    void ResetDialog();

    static void SelectionChangeCB(Widget, XtPointer, XtPointer);
    static void UpdateSelectionCB(Widget, XtPointer, XtPointer);
    static void ResizeHandler(Widget, XtPointer , XEvent *event);

    void SetComboRequiredWidth();

    // return <instrument>:<field>:<value>
    // For init value valIdx == -1
    std::string GetFullStr(int modeIdx, int valIdx = -1);
    std::string GetFullStr(int modeIdx, const char *);

public:
    InstrModesDialog(Widget mainWindow, EditorSheet *sheet, XtCallbackProc selCallback);
    ~InstrModesDialog();

    void Show(EVO_PatSetup *psetup, int mRow, int sRow);
    void Hide();
    void Disable(Boolean enable);
    Boolean IsManaged();

    // return the comma separated instrument modes
    // return true if values are changed
    bool GetInstrumentModes(std::string &str);

    static Widget GetComboTxtWidget(Widget comboWidget);
};

#endif

