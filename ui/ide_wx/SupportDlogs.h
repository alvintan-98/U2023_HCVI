/*
** Copyright (C) LTX 2007
**               ALL RIGHTS RESERVED
** Author: Mylene Marquez
** Module: SupportDlogs.h
** Created: Sept 4, 2008
*/

 
#ifndef SUPPORT_DLOGS_H
#define SUPPORT_DLOGS_H

#ifndef _WX_VLBOX_H_
#include <wx/vlbox.h>
#endif
#ifndef IDEFRAME_H
#include <IdeFrame.h>
#endif

#ifndef __WX__SIZERPROD__
#include "guibuilder.h"  
#endif

#ifndef BREAKPOINT_H
#endif

#include <char_pointer.hxx>
#include <PatSetup.hxx>

#ifndef UTL_UTEST_H
  #include <UTL_UTest.h>
#endif

#define LTX_DIALOG_BORDER 5
#define LTX_DIALOG_DOUBLE_BORDER (2*LTX_DIALOG_BORDER)


enum ewDLOG_SELECTOR_TYPE
{
 ewDLOG_SELECTOR_CREATE,
 ewDLOG_SELECTOR_EXISTING
};

extern void make_version_dialog(IdeFrame *parent);
extern int make_record_fff_dialog(wxWindow *parent);
/**
 * This dialog is the  same code found in wxMessageBox with the exception
 * of the immediate pop-down and hiding of the dialog. This dialog is useful
 * when you are getting input from the user that will/may cause a long
 * execution of something to occur. For example, when the user does an
 * M3->Delete, I use this dialog to ask if they really want to do that. If
 * they click OK, then we go off and delete the object(s). Depending upon
 * the object, that may be several seconds.
*/
extern int LTXMessageDialog(const wxString& message, const wxString& caption, signed int style, wxWindow *parent );

extern int LtxEditBreakpointsDialog (wxWindow *parent, const wxArrayString& choices, wxArrayInt& selected, wxString& newBP);
extern void LTXShowListDialog(wxWindow *parent, wxString& caption, wxArrayString& choices);

/// This is a port of the enVision pin finder
extern int ewPinFinder( wxWindow * parent, Expr* pin_expr_ptr, wxString& pin_expr_string);
extern int ewSpecFinder( wxWindow *parent, const wxString &expr_str, const wxString &value_str, const ExprTypeArray*, const ExprType &expr_type, wxString &paramValueStr);

extern bool pin_is_prefixed(const wxString& name);
extern void cycle_pin_name(wxString& newName, wxString& oldName);
extern void pin_get_base_name(wxString& baseName, const wxString& name);

extern void ewObjectCommentDialog(wxWindow* parent, BaseSymbol * obj);

/**
 * Displays the message dialog with a Don't Ask Again checkbox. If the user
 * clicks the OK button, then the settings value is updated.
 * 
 * @param parent  Not only is this the parent, but it is used to get the IDE
 * preference setting value
 * @param title   String hown in the dialog's title bar
 * @param msg     Message to be displayed to the user
 * @param prefTag Tag in the ide settings to locate the boolean value and to
 * update it.
 * @param defaultButton
 *                By user interface guidelines, the dialog's default button
 *                should be the least damaging button. By
 *                default, this is set to be wxID_CANCEL, but it
 *                is very message dependent.
 * 
 * @return Returns wxID_OK if user clicked ok, returns wxID_CANCEL otherwise.
 */
extern int LtxDontAskDialog ( IdeFrame *parent, const wxString& title, const wxString& msg, const wxString& prefTag,
                                   int defaultButton = wxID_CANCEL ); 

/**
// 151889 MEM 2014-03-26 in support of TPRA
 * Displays the message dialog providing a cancel & Ok button.
 * 
 * @param parent  Not only is this the parent, but it is used to get the IDE
 * preference setting value
 * @param title   String hown in the dialog's title bar
 * @param msg     Message to be displayed to the user
 * @param defaultButton
 *                By user interface guidelines, the dialog's default button
 *                should be the least damaging button. By
 *                default, this is set to be wxID_CANCEL, but it
 *                is very message dependent.
 * 
 * @return Returns wxID_OK if user clicked ok, returns wxID_CANCEL otherwise.
 */
extern int LtxCancelOKDialog ( wxWindow *parent, const wxString& title, const wxString& msg, int defaultButtonId ); // wxID_CANCEL or wxID_OK


// 126103 add dont save, dont tell dialog 
class ewDontAskDlog : public guibuilderDialog 
{
protected:
  wxString m_preference_tag; // used to access the Ide preferences configuration

 public:
   ewDontAskDlog( wxWindow* parent, wxWindowID id, const wxString& title, const wxString& preferenceTag,
  		const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, signed int style = wxDEFAULT_DIALOG_STYLE | wxSTAY_ON_TOP, 
  		const wxString& name = "DontAskDialog");
  
  virtual ~ewDontAskDlog();
  virtual void MapDialog();
};



class WaitForGhostDialog : public wxDialog
{
  DECLARE_CLASS(WaitForGhostDialog)
  DECLARE_EVENT_TABLE()

public:
  WaitForGhostDialog(wxWindow *parent, int theId, const wxString& title, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style);
  virtual  ~WaitForGhostDialog() {}
  virtual void OnInternalIdle();
};


/// used in conjunction with the UnisonPinFinder dialog and is not intended to be 
/// separately.
class PinFinderListCtrl : public wxVListBox
{
  DECLARE_CLASS(PinFinderListCtrl)
  DECLARE_EVENT_TABLE()

  wxArrayString _items; // this is the list's virtaul list

 protected:

 public:
  
  // ctor, dtors
  PinFinderListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,
                    const wxString& name, wxArrayString& listItems );///< constructor
  virtual ~PinFinderListCtrl(){}; ///< destructor

  /// helper functions
  
  // set the controls' current to wxNOT_FOUND. needed to get repeat selections.
  void ClearCurrent(); 

  /// replace list's internal string with a copy of listItems.
  void SetItemList(wxArrayString& listItems);

  /// replace an individual string with a copy of listItem
  void ReplaceItemString(signed int item, wxString& listItem);

  /// given a starting index, search the internal string list for itemString
  /// returns items' index if found, else wxNOT_FOUND
  int FindItem(int startRow, const wxString& itemString);

  /// given an index into the internal string list, return the string at that position.
  /// otherwise, return wxEmptyString
  wxString GetItem(int item);

  /// Draw the foreground of the item 
  virtual void OnDrawItem(wxDC&, const wxRect&, size_t) const;

  /// Draw the background of the item
  virtual void OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const;

  /// return the height of the font in the control's default visual
  virtual wxCoord OnMeasureItem(size_t) const;

  /// event handlers
  void OnContextMenu(wxContextMenuEvent& event);
};

class UnisonPinFinder : public wxDialog
{
  DECLARE_CLASS(UnisonPinFinder)
  DECLARE_EVENT_TABLE()

  char_pointer *m_pin_info_ptr; // used to determine the selection text string

  bool m_completedInit; // in the event that we attempted to initialize when not allowed, this will be false

	wxTextCtrl * m_pfSelectionText; 
  wxChoice   * m_pfAdapterBoardChoice;
	PinFinderListCtrl * m_pfGroupsList;
  PinFinderListCtrl * m_pfPinsList;

protected:
  /// get the list of pins out of the adapter board provided
  void getPinList(wxArrayString& pinList, const wxString& abname);
  /// get the list of all the pin group objects
  void getPinGroupList(wxArrayString& pinGroupList);
  /// copies this name into the appropriate position in the list
  void rename_list_item(wxString& name);

/**
 * renames a given pin or pin group to the selected value in the list
 * widgets and unhighlight this  * value then update the char_pointer
 * list by deleting this * value.  The selected pin expression in the
 * char_pointer  * list will then be displayed in the text field of the
 * dialog box.
 */ 
  void delete_pin1(wxString& name);

/**
 * renames a given pin or pin group to the selected value in the list 
 * widgets and then update the char_pointer list with this new value.  
 * The selected pin expression in the char_pointer list will then be 
 * displayed in the text field of the dialog box.
 */
  void add_pin1(wxString& name);
  /// determines the next state for this name and then calls set_pin_name
  void toggle_item(wxString& oldpinname);
  /// either adds or deletes the pin from the "selected" list depending upon its name
  void set_pin_name(wxString& newpinname);

public:
  UnisonPinFinder(wxWindow *parent,Expr *pin_expr_ptr, bool bAppend);
  virtual ~UnisonPinFinder();

  /// call before trying to display in case the creation wasn't successful
  bool IsReady() {return m_completedInit;}
  /// returns the text that is in the selection text field
  wxString GetSelectionText();
  /// handler for the pop-up menu
  void OnCommand ( wxCommandEvent& event);
  /// user changed the adapterboard selection
  void OnChoiceChanged(wxCommandEvent& event);
  /// user has selected something in the pin list
  void OnSelectPin(wxCommandEvent& event);
  /// user has pressed the ENTER/CR with in the text control.
  void OnTextEnter(wxCommandEvent& event);

};


class CancelDialog : public wxDialog
{
  DECLARE_CLASS(CancelDialog)
  DECLARE_EVENT_TABLE()

public:
  CancelDialog(wxWindow *parent, int theId,   const wxString& title, 
               const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style);
  virtual  ~CancelDialog() {}
};


class UnsoListCtrl : public wxListCtrl  
{
  DECLARE_CLASS(UnsoListCtrl)
  DECLARE_EVENT_TABLE()

  wxListItemAttr m_unloaded_attr; // so that we have the unloaded attr handy

  // keep cache elements in sync
  wxArrayInt m_loaded;
  wxArrayString m_paths;
  wxArrayString m_unsos;

 protected:

  /** Context menu support. The derived class 
      must provide this functionality */  
  virtual void showContextMenu(const wxPoint& WXUNUSED(pos)) {}

 public:
  
  // ctor, dtors

  UnsoListCtrl(wxWindow *parent, signed int style );///< constructor

  virtual ~UnsoListCtrl(){  }; ///< destructor

  // helper functions
    
  /** Selects or unselects all list entries, 
      @param enable true means select all, false means unselect all */
  virtual void SetSelectAll(bool enable);

  /** select all items in the given range, unselect those 
      not in the range
      @param from_item is the starting index in the list
      @param num is the number of following indexes to act upon */
  virtual void  SelectRange(int from_item, int num);

  void AddUnsoToCache(const char * unso, const char *path, SearchPathLibStatus status );
  void ResetCache();
  // only adds the loaded selected
  int GetSelections(wxArrayString& itemList);

  // return NULL for use default attr if loaded otherwise return m_unloaded_attr
  virtual wxListItemAttr *OnGetItemAttr(long item) const; ///< VIRTUAL list required 
   // return the text for the given column of the given item
  virtual wxString OnGetItemText(long item, long column) const;

  void OnSize(wxSizeEvent& event);
};


class UnisonUnsoDialog : public wxDialog
{
  DECLARE_CLASS(UnisonUnsoDialog)
  DECLARE_EVENT_TABLE()

  UnsoListCtrl * m_unsoListCtrl;


protected:

  void add_unso(wxString& unso, wxString &path, int isloaded = 1);
  void fill_list();

public:
  UnisonUnsoDialog(wxWindow *parent, const wxString& caption, const wxSize& size);
  virtual ~UnisonUnsoDialog(){};

  int GetSelections(wxArrayString& unsoArray);

  void OnDoubleClick(wxCommandEvent& event);

};

class UnisonSpecFinder : public wxDialog
{
  DECLARE_CLASS(UnisonSpecFinder)
  DECLARE_EVENT_TABLE()

  char_pointer *m_sfSpecValueTextStr; // used to determine the selection text string
  wxTextCtrl * m_sfSpecValueText;  
  wxListCtrl * m_sfSpecObjectsList;
  wxListCtrl * m_sfParamValuesList;
  wxButton   * m_sfApplyButton;
  wxStaticText *m_sfParamValueUnit;
  Expr       * m_sfSpecExpr;
  const wxString   & m_sfSpecExprStr;
  const wxString   & m_sfSpecValueStr;


  const ExprTypeArray *m_sfSpecExprTypeArray;
  const ExprType &m_sfSpecExprType;

  int          m_screeningMethod;
  bool         m_firstRound;

protected:
  void make_dialog();
    
    /// get the list of all spec objects available to the test program
    void getSpecObjectsList(wxArrayString& specObjectsList);
    /// fill the specObjectList with retrival items
    void fillSpecObjectsList();
    /// fill the paramValuesList with the contents of the selected specObject
    void fillParamValuesList(wxString& specObjName);
    /// Check if selected spec objects has any parameter values to display
    bool specObjectHasParamValues(wxString& specObjectStr);
    void setUnitValueName(const wxString& exprTypeName, const wxArrayString& unitNames);

public:
  UnisonSpecFinder(wxWindow *parent, const wxString &spec_expr, const wxString &spec_value, const ExprTypeArray* pTypeArray, const ExprType& exprTyp);
  virtual ~UnisonSpecFinder();

  /// returns the text that is in the selection text field
  wxString GetSpecValueText();
  /// user has selected something in the list
  void OnListSelection(wxListEvent& event);
  /// user has pressed the ENTER/CR with in the text control.
  void OnButtonClick(wxCommandEvent& event);

};

class UnisonFileDialog : public wxGenericFileDialog
{
protected:
  virtual void addCustomControls(wxSizer * sizer, int& index) = 0;
  virtual void customize();
  virtual int getInsertionPoint(wxSizer * sizer);
public:

  UnisonFileDialog(wxWindow * parent,const wxString& message, const wxString& defaultDir,
                   const wxString& defaultFile = wxEmptyString,const wxString& wildCard = wxFileSelectorDefaultWildcardStr,
                    signed int style = wxFD_DEFAULT_STYLE,const wxPoint& pos = wxDefaultPosition);
  virtual ~UnisonFileDialog() {}

};

class ExternalRefFileDialog : public UnisonFileDialog
{
private:
  wxRadioButton * m_autoCompileOff;
  wxRadioButton * m_autoCompileOn;

  wxRadioButton * m_needExtRefOff;
  wxRadioButton * m_needExtRefOn;

protected:
  virtual void addCustomControls(wxSizer * sizer, int& index);
public:

  ExternalRefFileDialog(wxWindow * parent,const wxString& message, const wxString& defaultDir,
                   const wxString& defaultFile = wxEmptyString,const wxString& wildCard = wxFileSelectorDefaultWildcardStr,
                    signed int style = wxFD_DEFAULT_STYLE,const wxPoint& pos = wxDefaultPosition);
  virtual ~ExternalRefFileDialog() {}

  bool GetAutoCompile();

  bool GetNeedsExtRef();
};


class MsdiPatternFinder : public wxDialog
{
  DECLARE_CLASS(MsdiPatternFinder)
  DECLARE_EVENT_TABLE()

  wxStaticText *m_psetupNameText;
  wxTextCtrl * m_patternValueText;  
  wxListCtrl * m_patternList;
  wxListCtrl * m_labelList;
  EVO_PatSetup  * m_psetup_object;

protected:

    /// update the lists
    void mapDialog(const wxString& seed = wxT(""));

public:
  MsdiPatternFinder(wxWindow *parent, EVO_PatSetup*psetup, wxString& seed);
  virtual ~MsdiPatternFinder();

  /// helper functions to get the data from the objects into a form I can consume
  void GetPatternsFromPatSetup (const EVO_PatSetup *psetup, wxSortedArrayString& patterns);
  void GetPatternLabels(wxString& selected_pattern, wxArrayString& labels);

  /// user has selected something in the list
  void OnListSelection(wxListEvent& event);
  /// user has double clicked on an item
  void OnListActivated(wxListEvent& event);
  /// user has pressed the ENTER/CR with in the text control.
  void OnTextEnter(wxCommandEvent& event);
  /// user clicked a button

  void OnSize(wxSizeEvent& event);

};

// =================================  RF Focus Frequency Support ==================================

#define  PORT_COLUMN         0
#define  OPTPORT_COLUMN      1
#define  FREQUENCY_COLUMN    2
#define  MODE_COLUMN         3
#define  MAX_FFLIST_COLUMN   4


static int FFListSize[MAX_FFLIST_COLUMN] = { 50, 120, 200, 280 };

enum STATUS_ID {
    STATUS_RECORD_OFF = 0,
    STATUS_PREPARE_RECORD,
    STATUS_RECORD_ON,
    STATUS_RECORD_DONE,
    STATUS_SAVE
};

struct RFFocusFreqRecord {
  unsigned short port;
  unsigned short optPort;
  double frequency;
  //double power;
  wxArrayString columnStr; // so that it can be independent from the object
};

typedef std::vector<RFFocusFreqRecord *> RFFocusFreqRecordList;

class RFFocusFreqListCtrl : public wxListCtrl
{
  DECLARE_CLASS(RFFocusFreqListCtrl)
  DECLARE_EVENT_TABLE()
  RFFocusFreqRecordList m_ffRecordList;
  wxImageList m_imageList;

  // Clean up the real data records hold by m_ffRecordList
  void ClearListData();  
  void SetColumnImage(int col, int image);
  void BuildHeader();
  void Sort(int col);
  
 protected:
  /// gets the number of focus frequency records and sets the count
  virtual void Reload();
  // clean up the display list
  virtual void ClearList();

 public:
  RFFocusFreqListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,
                      const wxSize& size,signed int style, const wxValidator &validator, const wxString &name);
  virtual ~RFFocusFreqListCtrl();
  // required virtual functions
  virtual wxString OnGetItemText(long item, long column) const;
  // handle sort for the column
  virtual void OnColumnClick(wxListEvent &event);

  /// tells the list to clean up the display list data and then calls Reload
  virtual void DoRefresh();

  // Get the current datas from object and store them in m_ffRecordList, then
  // fill these information to the multi column list
  void FillFocusFrequencyList();
  // Cleanup the real record list and clear the display list
  void Cleanup(bool resetSort=true);

 };

class RFFocusFrequencyDlg : public wxDialog
{
  DECLARE_CLASS(RFFocusFrequencyDlg)
  DECLARE_EVENT_TABLE()
  wxTextCtrl                *m_fileNameText;      // filename text
  wxStaticText              *m_statusText;
  wxStaticText              *m_suffixFileNameText;
  RFFocusFreqListCtrl       *m_ffList;            // Focus Frequency List data
  wxBitmap                  *m_recordOnBmp;
  wxBitmap                  *m_recordOffBmp;
  wxStaticBitmap            *m_recordStatus;
  wxButton                  *m_recordButton;
  wxButton                  *m_saveButton;
  wxButton                  *m_cancelButton;
  wxArrayString              m_statusMsgStr;
  void FillFocusFrequencyList();
  void BuildStatusMessages();
  void Cleanup();
  void SetStatus(STATUS_ID id);

protected:
  /// get the data of the indicated row and column from the list
  wxString& GetItemText(signed int item, signed int column);

public:
  RFFocusFrequencyDlg(wxWindow *parent);
  virtual ~RFFocusFrequencyDlg();
  /// returns the text that is in the selection text field
  wxString GetFileNameText() const;
  /// user has pressed <Record>, <Save>, or <Cancel>
  void OnSave(wxCommandEvent& event);
  void OnRecord(wxCommandEvent& event);                 
  void OnCancel(wxCommandEvent& event);
  void OnClose(wxCloseEvent& event);
  void OnSize(wxSizeEvent& event);
  void UpdateAfterTestDone();
  void UpdateStartTest();
  void OnSetFocus(wxCommandEvent &e);
  void OnKillFocus(wxCommandEvent &e);
};


// =================================  RF DSP Frequency Support ==================================
// Forward declarations
class DSPFreqListCtrl;

struct RFDspFreqRecord 
{
    bool        resync;
    wxString    measureType;
    wxString    measureSetup;
    wxString    rfFreq;
    double      converterRate;
    uint16_t    totalDecimation;
    uint16_t    adcDecimation;
    uint16_t    fpgaDecimation;
    double      sampleRate;
    uint16_t    syncGroup;
    uint16_t    slot;
    wxString    testID;
    std::string suggestionText;
};

// Forward declarations
class wxToggleButton;
class wxSplitterWindow;

class RFDspFrequencyDlg : public wxDialog
{
public:
    RFDspFrequencyDlg(wxWindow *parent);
    virtual ~RFDspFrequencyDlg();

    enum
    {
        DSP_ID_RECORD = wxID_HIGHEST + 6,
    };

    /// user has pressed <Record>, <Save>, or <Cancel>
    void OnSave     (wxCommandEvent &event);
    void OnRecord   (wxCommandEvent &event);                 
    void OnHelp     (wxCommandEvent &event);
    void OnQuit     (wxCommandEvent &event);
    void OnSize     (wxSizeEvent    &event);
    void OnIdle     (wxIdleEvent    &event);
    void UpdateAfterTestDone();
    void UpdateStartTest();

protected:
    /// get the data of the indicated row and column from the list
    wxString& GetItemText(int item, int column);

private:
    DECLARE_CLASS(RFDspFrequencyDlg)
    DECLARE_EVENT_TABLE()
    
    void FillDspFrequencyList();
    void BuildStatusMessages();
    void Cleanup();
    void SetStatus(STATUS_ID id);
    
    bool                       m_firstLoad;
    bool                       m_uiDrawn;
    wxTextCtrl                *m_resultsText;
    wxStaticText              *m_statusText;
    wxStaticText              *m_resyncCountText;
    DSPFreqListCtrl           *m_ffList;            // Focus Frequency List data
    wxBitmap                  *m_recordOnBmp;
    wxBitmap                  *m_recordOffBmp;
    wxStaticBitmap            *m_recordStatus;
    wxToggleButton            *m_recordButton;
    wxButton                  *m_saveButton;
    wxButton                  *m_quitButton;
    wxButton                  *m_helpButton;
    wxArrayString              m_statusMsgStr;
    wxSplitterWindow          *m_vSplitter;
};


class DSPFreqListCtrl : public wxListCtrl
{
    DECLARE_CLASS(DSPFreqListCtrl)
    DECLARE_EVENT_TABLE()

 public:
 
    enum
    {
        RESYNC_COL = 0, 
        SYNC_GROUP_COL, 
        MEAS_SETUP_COL, 
        MEAS_TYPE_COL, 
        RF_FREQ_COL, 
        CONV_RATE_COL, 
        TOTAL_DEC_COL, 
        ADC_DEC_COL, 
        FPGA_DEC_COL, 
        SAMPLE_RATE_COL, 
        SLOT_COL, 
        TEST_ID_COL 
    };

    DSPFreqListCtrl(wxWindow *parent,
                    wxWindowID id,
                    const wxPoint &pos,
                    const wxSize &size,
                    int   style, 
                    const wxValidator &validator, 
                    const wxString &name,
                    wxTextCtrl *textCtrl);
    virtual ~DSPFreqListCtrl();
    
    // required virtual functions
    virtual wxString OnGetItemText(long item, long column) const override;
    
    // Row was clicked.
    virtual void OnRowClick(wxListEvent &event);
    
    /// tells the list to clean up the display list data and then calls Reload
    virtual void DoRefresh();
    
    // Get the current datas from object and store them in m_ffRecordList, then
    // fill these information to the multi column list
    void FillDspFrequencyList();
    
    // Cleanup the real record list and clear the display list
    void Cleanup(bool resetSort=true);
    
    // Track the number of resyncs
    int GetResyncCount() const {return m_resyncCount;}
    void ResetResyncCount() {m_resyncCount = 0;}
    
    std::vector<RFDspFreqRecord*>  GetDspRecords() const {return m_ffRecordList;}

  
protected:
    /// gets the number of focus frequency records and sets the count
    virtual void Reload();

    // clean up the display list
    virtual void ClearList();
    
    virtual wxString FormatTestID(const wxString &input);

private:
    // Clean up the real data records hold by m_ffRecordList
    void ClearListData();  
    void SetColumnImage(int col, int image);
    void BuildHeader();

    std::vector<RFDspFreqRecord*>   m_ffRecordList;
    wxImageList                     m_imageList;
    wxTextCtrl                     *m_textDisplay;
    int                             m_resyncCount; 
};


class RFDspHelpDialog : public wxDialog
{
    DECLARE_CLASS(RFDspHelpDialog)
    DECLARE_EVENT_TABLE()

public:
    RFDspHelpDialog(wxWindow *parent);
    virtual ~RFDspHelpDialog();

    wxString wxFindFile(const wxString &path,  const wxString &sub_dir, const wxString &filename);

    // void OnHelp					(wxCommandEvent& event);  // Future, for Unison doc link

private:
    // wxButton		   *m_helpButton;
    wxButton		   *m_closeButton;
    wxStaticBitmap     *m_helpBitmap;
};




class ChangeNameDialog : public wxDialog
{
public:
	ChangeNameDialog (wxWindow *parent, wxWindowID id, const wxString &title, const wxString &label, wxString &currName);
	wxString newName ;

private:
	wxTextCtrl *txtName;
	wxButton *m_okBtn;
	void ModifyName (wxCommandEvent &evt);
	void EnterKeyHandler (wxCommandEvent &evt);
	
};

//---------------------------------------------------------------
//       DetectExtModifDlg
//---------------------------------------------------------------

class DetectExtModifDlg : public wxDialog 
{
public:
	DetectExtModifDlg(wxWindow * pParent, wxString title, wxString message, wxString action, bool bActionDflt);

	virtual ~ DetectExtModifDlg();

//event handlers
	void OnButtonClick(wxCommandEvent & event);

private:
	wxWindow* m_pCapturedWindow;
	wxPoint m_ptMousePosition;

	DECLARE_EVENT_TABLE()
};



//---------------------------------------------------------------
// This dialog is invoked from Services->Set Default Objects...
//---------------------------------------------------------------
class LTXSetDefaultObjectsDialog : public guibuilderDialog 
{
private:
    // define controls which we need to perform actions on
    std::map <int, ev_type> buttonIdToTypeMap;        // map from the button ID to the ev_type
    std::map <ev_type, wxTextCtrl*> texts;            // map from the ev_type to the wxTextCtrl widget
    wxButton *m_dlb, *m_dbb, *m_dnb, *m_dwb, *m_dltb; // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
    wxTextCtrl *m_dlt, *m_dbt, *m_dnt, *m_dwt, *m_dltt;// 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
    IdeFrame *m_parent;

public:
    LTXSetDefaultObjectsDialog( IdeFrame* parent, 
                        wxWindowID id, 
                        const wxString& title, 
                        const wxPoint& pos = wxDefaultPosition, 
                        const wxSize& size = wxSize (500, 250), // 2013-04-02 MEM SPR 146870 since we removed the default pattern map, shrink this a little.
                        signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
                        const wxString& name = "Set Default Objects");
    ~LTXSetDefaultObjectsDialog() {};

    // dialog event handlers - event handlers are not virtual.
    void OnButtonClick(wxCommandEvent& event ); // callback for the finder buttons
    void PopulateDialog();                      // initialize the fields in the dialog with values from EV_CURTP
    void SaveWindowSettings();                  // store the window position and size for later use
    void OnOK(wxCommandEvent& event );          // OK callback, applies the fields in the dialog to EV_CURTP
    void OnCancel(wxCommandEvent& event );      // Cancel callback
};


/////////////////////////////////////////////////////////////////////////////
// Support for Program Release Association
// 151889 MEM 2014-02-20 
//---------------------------------------------------------------
// This dialog is invoked from Services->Set Qualified OS...
//---------------------------------------------------------------
class LTXSetQualifiedOSDialog : public wxDialog //guibuilderDialog 
{
private:
  // define controls which we need to perform actions on
    wxButton *m_set, *m_clear, *m_cancel;
    wxTextCtrl *m_loaded_running_os;

    IdeFrame *m_parent;

public:
    LTXSetQualifiedOSDialog( IdeFrame* parent, 
                        wxWindowID id, 
                        const wxString& title, 
                        const wxPoint& pos = wxDefaultPosition, 
                        const wxSize& size = wxSize (800, 170), 
                        signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
                        const wxString& name = "Set Qualified OS");
    ~LTXSetQualifiedOSDialog() {};

    void PopulateDialog();                      // initialize the fields in the dialog with values from EV_CURTP
    void SaveWindowSettings();                  // store the window position and size for later use
    void OnRightDown(wxMouseEvent& event);
    // dialog event handlers - event handlers are not virtual.
    void OnButtonClick(wxCommandEvent& event ); // callback for the clear and set buttons
    void OnCancel(wxCommandEvent& event );      // Cancel callback
};
#endif //SUPPORT_DLOGS_H
