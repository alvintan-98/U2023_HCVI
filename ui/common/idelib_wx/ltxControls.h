////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2008 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef LTX_CONTROLS_HXX
#define LTX_CONTROLS_HXX

#include <wx/wx.h>
#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>
#include "wx/clipbrd.h"
#include <wx/prntbase.h>

#ifndef SHEET_WORKS_HXX
#include <Sheetworks.h>
#endif

#ifndef CACHE_TABLE_HXX
#endif
#include <set>

class ewView;
class ewDocument;
class UnisonSheet;
class ewDocManager;
class wxRect;
class wxRegEx;
WX_DEFINE_ARRAY_INT(wxWindowID, IdArray);


// the wxTextDataObject returns a +1 for the length of the data.
// this gives us bad data at the end. So I've fixed this, by re
class LTXTextDataObject : public wxTextDataObject
{
public:
    // ctor: you can specify the text here or in SetText(), or override
    // GetText()
    LTXTextDataObject(const wxString& text = wxEmptyString)
        : wxTextDataObject(text){};

    virtual size_t GetTextLength() const { return GetText().Length(); }
};


/// Enable wxSheet Editor Control initialization notifications.
#define EDIT_CONTROL_NOTIFY 1
#define EDIT_CONTROL_THRESHHOLD 2
#define EDITOR_CONTROL_RESET -1
/**
 * Wrapper class for whatever we decide will be the formula bar.
 * The requirements weren't know at the time of this
 * implementation. Therefore, it is just a text widget with some
 * events. This is a very simplistic implementation and may need
 * extension/refactor when more requirements are know.
 * 
 * wxTextCtrl m_formula - text widget pointer
 * IdArray m_registered - array of window IDs that expect to
 * work with this formula bar.
 * wxWindowID m_active_id - windows that work with the formula
 * bar must set active id when gaining for focus (or equivalent)
 * bool m_is_dirty - flag to know if an actual edit took  place.
 * int m_step - way to hide the wx editor control's
 * initialization notifications.
 */
class FormulaBar : public wxPanel
{
  DECLARE_EVENT_TABLE()
private:
  wxTextCtrl * m_formula; 
  wxWindowID m_active_id;
  wxString m_startValue;

public:
  /// parent is the panel in which this will live
  FormulaBar(wxWindow* parent, wxWindowID id = wxID_ANY);
  ~FormulaBar() {}

  /////////// 
  // text control methods 
  ///////////
  
  /// return the text widget inside the object
  virtual wxTextCtrl * GetTextControl() {return m_formula;}
  /// does the textCtrl->ChangeString which doesn't send the text changed message, default is to not discard edits
  virtual void ChangeValue(const wxString& value, bool discardEdits = false);
  /// gets the string from the textCtrl
  virtual wxString GetString();
  /// clears the string in the textCtrl
  virtual void ClearString();

  /////////// 
   // registed and active windows methods 
   ///////////
  /// once registered, called when the window becomes 
  /// the active one.
  virtual void SetActiveId(wxWindowID id);
  /// return the id of the currently active id
  wxWindowID GetActiveId();

  /// complete the pending edit if force is true otherwise only if there is no sheet edit control
  void CompleteEntry(bool force = false);

   /// cancel the pending edit 
  void CancelEntry();

 /////////// 
  // events  
  ///////////

  /// called when the user presses the ENTER/RETURN key
  void OnEnterFormula(wxCommandEvent& event);
  /// called when the user types in the textCtrl
  void OnUpdatedFormula(wxCommandEvent& event);
  /// looks for the ESC key being pressed so we can 
  /// cancell the current edit 
  void OnKeyDownFormula(wxKeyEvent& event);
  void OnCut(wxCommandEvent& event);
  void OnCopy(wxCommandEvent& event);
  void OnPaste(wxCommandEvent& event);
};
#define LTX_CURSOR_HAND 0x0100
#define LTX_CURSOR_HOURGLASS 0x200

/**
 * This is a wrapper for the wxSheet. In this, we put the
 * LTX stamp on it. In particular, we hook it up to the formula
 * bar.
 * wxPoint m_context_point - point where the context menu was
 * popped.
 * wxSheetCoords m_context_coords - coords where the context
 * menu was popped.
 * FormulaBar * m_formulaBar - wrapper class for the text widget
 */
class UnisonSheet : public wxSheet
{
  DECLARE_CLASS(UnisonSheet)
  DECLARE_EVENT_TABLE()

  ewView* m_view;

protected:
  wxPoint  m_context_point; /// point where the context menu was popped.
  wxSheetCoords m_context_coords; /// coords where the context menu was popped.
  FormulaBar * m_formulaBar; /// formula bar to use

  /// determine which menu to show and show it
  virtual void ShowContextMenu(wxWindow* WXUNUSED(eventWindow), const wxPoint& WXUNUSED(pos), 
							   const wxSheetCoords& WXUNUSED(coords)) {}

  /// the active id indicates which of the registered id's should get updated.
  virtual void setActiveId(wxWindowID id);
  virtual wxWindowID getActiveId();

public:
  /// parent is the panel/window in which the sheet will live
  UnisonSheet(wxWindow *parent, wxWindowID id,const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("UnisonSheet"));
 
  virtual ~UnisonSheet();

  /// simple accessor
  virtual FormulaBar * GetFormulaBar() {return m_formulaBar;}
  virtual void SetFormulaBar(FormulaBar *formulaBar);

  virtual LTXSheetCacheTable * GetCacheTable();

  /// virtual functions to handle some of the events
  virtual void DoSheetColSized(int col, int new_size);

  // so we can tell the doc view system that this view is active
  virtual void SetView(ewView* view) { m_view = view;}

  /// virtual function to handle the double click events. These are sent
  /// when the user double clicks on an icon or the label
  virtual void DoSheetDoubleClickEvent(wxSheetEvent& event);
  bool virtual AdjustRightMouseSelection(const wxSheetCoords& coords);

  // specialty function: Copy the given string to all selected cells matching the
  // enum index. 
  virtual void EnumStringToSelection(int match_enum_index, const wxString& usersChoice);

  // specialty function: Copy the given string to all selected expression cells of the given fundamental type
  virtual void ExprFundStringToSelection(ExprFundementalType fundType, const wxString& usersChoice, const wxArrayInt& inttypes);

  virtual wxSheetSelection GetEffectiveSelection(bool copy_cursor = true);

  // Copy the current selection using CopyCurrentSelectionToInternalSelection then
  //  to the wxClipboard using CopyInternalSelectionToClipboard
  virtual bool DoCopyCurrentSelectionToClipboard(bool copy_cursor = true,
                                       const wxChar& colSep = wxT('\t'));
  // Copy the current selection to an internal copied selection mechanism
  //  storing both the positions and values of the selected cells, if no
  //  selection and copy_cursor then just copy the cursor value
  virtual bool DoCopyCurrentSelectionToInternalSelection(bool copy_cursor = true);
  // Copy the internal selection to the wxClipboard as both a string using
  //  colSep to separate columns and as an internal representation for
  //  pasting back into the wxSheet.
  virtual bool DoCopyInternalSelectionToClipboard(const wxChar& colSep = wxT('\t'));
  // Returns the internal selection as a suitable string to be put into the clipboard.
  //   uses colSep for cols and \n for rows, called by CopyInternalSelectionToClipboard
  virtual wxString DoCopyInternalSelectionToString(const wxChar& colSep = wxT('\t'));

  virtual  void CutCells ();
  virtual  bool CopyCells (bool pre_cut = false);
  virtual  void PasteCells (bool ignoreEmptyRows = false);

  wxSheetSelection  GetRowSelection(int row, int endColumn);
  virtual bool      CopyCellRows(int row);


  /////////////////
   // Find Support
   ////////////////
   // 
   // let derived classes have access to these values so they can build
   // custom search routines
    int seek_row, seek_col, seek_pos; //search API current locus
    int seek_top;    //search API limit range top
    int seek_bottom; //search API limit range bottom
    int seek_left;   //search API limit range left side
    int seek_right;  //search API limit range right side  

  enum {
    // for seeking to represent we've reached the end of the cell string
    SEARCH_CELL_BEGIN = 0,
    SEARCH_CELL_END = 111111
  };
  bool FindString ( const wxString& search_string, int dir, int csen, bool useValue );

  bool NextSeekPosition ( int& irow, int& icol, int& ipos, int dir );

  void ResetSeekPosition() {seek_pos = UnisonSheet::SEARCH_CELL_END;} // the first time we'll go straight to NextSeekPosition
                                                                      // so will advance to next cell which is beginning.
                                                                      // 

  //csen - (case sensitive )
  //dir - (direcion =backward|forward )
  //regex - (true|false)
  //wrap
  //whole_word   
  bool FindStringR ( const wxString& search_string, int dir, bool csen, bool wrap, 
                     bool whole_word, wxRegEx* pRe=NULL,int *found_start_pos = NULL, int *found_end_pos = NULL);

  bool NextSeekPositionWrp ( int& irow, int& icol, int& ipos, int dir, bool wrap );

#ifdef UNUSED_IDE_LIB_CODE
  //find without positions...
  bool FindStringA ( const wxString& search_string, int dir, bool csen,
                      bool wrap, bool whole_word, wxRegEx* pRe);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
  bool NextSeekPositionA ( int dir, bool wrap );
#endif // UNUSED_IDE_LIB_CODE


  /////////////////
  // Print Support
  ////////////////
private:
  bool CalcSheetPagination(int max_width, int max_height, std::set<int>&row_brakes, std::set<int>&col_brakes, int flags, std::vector<int> &rowsPerPage, std::vector<int> &colsPerPage);
  static void DrawTextInRectangle(wxDC& dc,wxString& str,wxRect& rect,wxFont& font,int horizAlign=wxALIGN_LEFT,int vertAlign=wxALIGN_TOP,int textOrientation=wxHORIZONTAL );
  static void DrawTextRectangle(wxDC& dc,const wxArrayString& lines,const wxRect& rect,int horizAlign=wxALIGN_LEFT,int vertAlign=wxALIGN_TOP,int textOrientation=wxHORIZONTAL );
  static void GetTextBoxSize(wxDC& dc,const wxArrayString& lines,signed int *width, signed int *height );
  static void StringToLines(const wxString& value, wxArrayString& lines );
  static wxArrayString GetTextLines(wxDC& dc,const wxString& data,wxFont& font,const wxRect& rect);

  // 130330 02-16-2011 MEM added to handle new types of editor that the default handling doesn't do so well with
  virtual bool specialHandling(wxMouseEvent& event, const wxSheetCoords& coords, bool);

public:
  enum PrintFlags
  {
      PrintRowHeader = 0x1, // Print row headers, repeat on each page
      PrintColHeader = 0x2  // Print column headers, repeat on each page
  };
  // dc = device context on which to draw page
  // drawRectangle = area of page in which we can draw the sheet. Must be the same on every page!
  // row_brakes, col_brakes = suggestions on where to advance to a new page to avoid splitting up blocks
  // page = page number to print
  // flags = see PrintFlags enum above
  bool PrintSheetPage(wxDC *dc, wxRect &drawRectangle, std::set<int>&row_brakes, std::set<int>&col_brakes, int page, int flags=0);
  bool PrintSheetPage(wxDC *dc, wxRect &drawRectangle, int page, int flags=0);
  int GetNumPages (wxRect &drawRectangle, std::set<int>&row_brakes, std::set<int>&col_brakes, int flags=0);
  int GetNumPages (wxRect &drawRectangle, int flags=0);


  // Calls DrawCursorCellHighlight if contained within this selection
  virtual void DrawCursorHighlight( wxDC& dc, const wxSheetSelection& blockSel );// 130330 02-16-2011 MEM
  virtual bool ControlNeedsHighlight();// 130330 02-16-2011 MEM
  
  /////////// 
  // events  
  ///////////

  /// called when  editing a cell and the user presses the ENTER/RETURN key.
  void OnEnterFormula(wxCommandEvent& event);


  /// called when a child of the sheet gets the foucs
  void OnChildFocus(wxChildFocusEvent& event);

  /**
   * If a cell editor is open and the focus isn't in the cell and we're doing
   * some editing in, say the formula bar, then we need to keep the 2 in 
   * sync. I tried closing the cell editor in these situations, but it does
   * a SetFocus which causes some odd behavior.
   * 
   * Under normal circumstances, you shouldn't use this.
   * 
   * @param value  String to set into the editor.
   */
  void UpdateCellEditor(wxString& value);

  /// don't let the formula bar update the toggle button real time
  bool CanUpdateFromFormula();// 130330 02-16-2011 MEM

  /// called when the user is editing a cell so that the formula bar can
  /// be updated.
  void OnUpdatedFormula(wxCommandEvent& event);
  /// called to check for ESC so we can cancel the editing
  void OnKeyDownFormula(wxKeyEvent& event);
  /// the user has clicked on a different cell so we can update the 
  /// formula bar's cached string and this is what sets the active id
  void SelectionChanged(wxSheetEvent& event);
  void DoSelectionChanged(const wxSheetCoords& coords);

  /// the user has clicked on a different cell, but the new selection
  /// has not yet been completed. You can veto this one.
  void SelectionChanging(wxSheetEvent& event);
  void DoSelectionChanging(const wxSheetCoords& coords);

  /// this is when the cell changes out of edit mode so we can disconnect the 
  /// editor from the sheet's OnCellUpdate
  void OnEditorStateChanged(wxSheetEvent& event);
  /// this is when the editor is created so we can connect the 
  /// editor to the sheet's OnCellUpdate so that the formula bar will
  /// be updated in real time
  void OnEditorCreated(wxSheetEditorCreatedEvent& event);
  /// handle key strokes when the wxCheckbox is active 
  void OnKeyCellUpdate(wxKeyEvent& event);// 130330 02-16-2011 MEM


  /// the user has changed the size of a column. call the virtual 
  /// function to do what is necessary. By default, all we do is
  /// record the change
  void OnSheetColSized(wxSheetCellSizeEvent& event);

  /// called by the cell's editor to let the formula bar know that the
  /// cell's value has changed but is not commited.
  void OnCellUpdate(wxCommandEvent& event);

  /// called by wxEVT_SHEET_LABEL_LEFT_DCLICK when the icon has been double clicked or the column heading
  void OnDoubleClick(wxSheetEvent& event);

  virtual void ProcessGridCellMouseEvent( wxMouseEvent& event );
  void SetMouseCursorMode(int mode, wxWindow *win);

  /// called with in the ProcessGridCellMouseEvent if we're moving and it means to do something with 
  /// the timer. sends in the result of GetMouseCursorMode() != WXSHEET_CURSOR_SELECT_CELL
  virtual void UpdateToolTipHandler(wxMouseEvent& , bool ) {}
};

class UnisonBarTender;
class UnisonBarPanel;


/**
 * Encapsulates the button behavior of the bar. Currently consists of
 * a space for drawing and a text widget.
 * UnisonBarPanel *m_barPanel - section to which this button
 * belongs.
 * wxStaticText   *m_text - title of the bar
 * int            m_sash_height - stored height of the sash needed for
 * sizer calculations.
 * wxBrush        m_hilightBrush - brush for drawing the arrow
 */
class UnisonBarButton : public wxPanel
{
protected:
  UnisonBarPanel *m_barPanel; /// container panel
  wxStaticText   *m_text; /// text widget for the title
  int 			     m_sash_height; /// stored sash height
  wxBrush        m_hilightBrush; /// brush to use
  bool           m_show_arrow; // do we show the arrow or not 
  wxBitmap       *m_sash_bitmap;// used if this is a UnisonBarButton

  // Default constructor
  UnisonBarButton()
  {
	  m_barPanel = NULL;
	  m_sash_height = 0;
    m_sash_bitmap = NULL;
  }

  
public:
  
  UnisonBarButton(UnisonBarPanel *parent, wxWindowID id,
           const wxString& label = wxEmptyString,
           bool showArrow = true,
           const wxPoint& pos = wxDefaultPosition,
           const wxSize& size = wxDefaultSize, signed int style = wxSIMPLE_BORDER,
           const wxString& name = wxButtonNameStr);

  virtual ~UnisonBarButton();

  /////////// 
  // accessors  
  ///////////
  
  UnisonBarPanel * GetParentBarPanel() {return m_barPanel;}
  virtual int GetSashHeight() {return m_sash_height;}

  /**
   * SetSashBitmap - The top bar should not have a sash.
   * Unfortunately, having the controling application tell us this
   * whether this is the first one.
   * 
   * @param hasSashBitmap - If true, then create the sash bitmap.
   *                      else do nothing.
   */
  virtual void SetSashBitmap(bool hasSashBitmap);
  virtual bool HasSash() { return m_sash_bitmap != NULL;}
  virtual bool HasArrow() {return m_show_arrow;}

  // override the wxPanel's set cursor so we can tell the children to follow
  virtual bool SetCursor( const wxCursor &cursor );
  virtual void ChangeLabel ( const wxString & ); // 10/14/2008 VG 
#ifdef UNUSED_IDE_LIB_CODE
  const wxString GetLabel(); // 3-10-2009 VG
#endif // UNUSED_IDE_LIB_CODE

  bool AcceptsFocus() const {return true;}

  bool ShowArrow() const {return m_show_arrow;}
  /////////// 
  // events  
  ///////////

  void OnMouseEvent(wxMouseEvent& event);
  void OnChildFocus(wxChildFocusEvent& event);
  void OnFocus(wxFocusEvent& event);

  void OnPaint(wxPaintEvent &WXUNUSED(event));

private:
  DECLARE_DYNAMIC_CLASS(UnisonBarButton)
  DECLARE_EVENT_TABLE()
  DECLARE_NO_COPY_CLASS(UnisonBarButton)
};


/**
 * This panel holds everything that makes up a bar. The title is
 * defined internally. Whatever you add, you must put it in a
 * single panel and THATs what goes into the bar panel.
 * UnisonBarTender * m_barManager - The parent manager.
 * UnisonBarButton *m_bar - the panel with the button
 * wxSizerItem* m_contents - where the contents are held
 * wxBoxSizer m_barSizer - the panel's sizer
 * bool m_expanded - true if bar is expanded.
 * bool m_locked - some panels are not allowed to move. The
 * first panel never moves
 * float m_sash_position - proportion of the window this bar
 * panel can use.
 * bool bool m_isHot - cursor is over the drawn arrow icon.
 */
class UnisonBarPanel : public wxPanel
{
  protected:
    UnisonBarTender * m_barManager;
  	UnisonBarButton   *m_bar;
	wxSizerItem*       m_contents;
	wxBoxSizer 		  *m_barSizer;
	bool 			   m_expanded;
	bool			   m_locked;
	float    		   m_sash_position;
	bool			   m_isHot;
	int				   m_prev_bar_position;

	// Default constructor
	UnisonBarPanel()
	{
	  m_barManager = NULL;
	  m_bar = NULL;
	  m_barSizer = NULL;
	  m_locked = true;  
	  m_sash_position = 0;
	  m_isHot = false;
	  m_prev_bar_position = 0;
	}

  public:
	enum {
	  UBP_EXPANDED = 0,
	  UBP_COLLAPSED
	};
	UnisonBarPanel(UnisonBarTender * parent, 
				   const wxString& caption = wxEmptyString, /// title of the bar
				   bool locked = true);  
	/// returns pointer to the parent manager
	UnisonBarTender * GetParentBarManager() {return m_barManager;}
	/// only lockable at creation
	virtual bool IsLocked() {return m_locked;}
	///Give the bar it's contents  
	void SetBarContents(wxPanel * panel);
	/// returns a pointer to the bar button
	UnisonBarButton * GetBarButton() {return m_bar;}

	/// sets the current cursor and the panel's children's cursors.
	virtual bool SetCursor( const wxCursor &cursor );

  // Test the barbutton whether to make the sashbitmap or not. Note that this is only
  // used if the bartender is of type UnisonMiniBarTender
  virtual void SetSashBitmap(bool hasSashBitmap);

	/// hot stuff
	virtual void SetHot(bool isHot) { m_isHot = isHot;}
	virtual bool IsHot() {return m_isHot;}
	/// expanded stuff
	virtual bool IsExpanded() { return m_expanded;}
	virtual void Expand(bool expand);
	/// get the height of the sash from the bar button
	virtual int GetSashHeight() {return m_bar->GetSashHeight();}
	/// set the sash position -- more of a hint
	virtual void SetSashPosition(float pos){m_sash_position = pos;}
	/// gets the sash position -- hint
	virtual float GetSashPosition() {return m_sash_position;}
	virtual int GetPreviousBarPosition() {return m_prev_bar_position;}
	virtual void SetPreviousBarPosition(int pos) {m_prev_bar_position = pos;}
  private:
	DECLARE_DYNAMIC_CLASS(UnisonBarPanel)
	DECLARE_EVENT_TABLE()
	DECLARE_NO_COPY_CLASS(UnisonBarPanel)
};

/**
 * The Unison Bar requires its own sizer. The CalcMin is almost
 * entirely the wxBoxSizer's CalcMin. Whereas, the RecalcSizes
 * is entirely new and does all of the lifting. It goes through
 * the contents in 2 passes. The first pass gathers the expected
 * sizes and positions. The second pass works off of the
 * expected data to make the adjusts to reality.
 */
class BarSizer: public wxBoxSizer
{
public:
    BarSizer();

	void RecalcSizes();
    wxSize CalcMin();
protected:

private:
    DECLARE_CLASS(BarSizer)
    DECLARE_NO_COPY_CLASS(BarSizer)
};


/**
 * This is the top level container in the Unison Bar system.
 * Everything fits with in it.
 * wxArrayInt  m_bar_array - array of the bars windowid. Ids are
 * expected to be derived from UnisonBarPanel
 * BarSizer m_barSize - manager's sizer
 * wxCursor m_sashCursorNS - resize cursor
 * wxCursor m_handCursor - duh hand cursor
 * wxPen       m_sashTrackerPen - pen used to draw the
 * tracker
 * wxStopWatch   m_stopWatch - times the mouse down for
 * detecting double clicks.
 * bool m_isHot - so the event system knows if the arrow button
 * is active bool m_dragMode - so the event system knows if
 * we're dragging
 * bool  m_needsErase - only erase if we've drawn something.
 * int m_oldX - have to save this to erase a previously drawn
 * tracker.
 * int m_oldY - have to save this to erase a previously drawn
 * tracker
 * int	m_startY - where the mouse when down so we know not to
 * draw the tracker during a double click.
 * int m_current_panel - so the event panel knows to which panel
 * to apply the events
 * long m_double_click - hack to save a configurable
 * milliseconds for the double click speed.
 */
class UnisonBarTender : public wxPanel
{
protected:
  wxArrayInt    m_bar_array; 
  BarSizer      *m_barSizer; 
  wxCursor      m_sashCursorNS;
  wxCursor 	    m_handCursor;
  wxPen         m_sashTrackerPen;
  wxStopWatch   m_stopWatch; 
  bool          m_show_button;
  bool		  m_isHot;
  bool 	      m_dragMode;
  bool 		  m_needsErase;

  int 		  m_oldX;
  int		  m_oldY;

  int		  m_startY;

  int 		  m_current_panel;
  signed int        m_double_click;

public: 

  enum {
	UBAR_NO_HIT = 0,
	UBAR_SASH_HIT, 
	UBAR_TWIST_HIT
  };

  // Default constructor
  UnisonBarTender()
  {
	  Init();
  }

  // defines the data holder and panel that holds the bar windows
  UnisonBarTender(wxWindow *parent, wxWindowID winid = wxID_ANY,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
            const wxString& name = wxT("UnisonBar") )
  {
	  Init();
	  Create(parent, winid, pos, size, style, name);
  }

  virtual ~UnisonBarTender();

  // common part of all ctors
  void Init();

  bool Create(wxWindow *parent, wxWindowID winid = wxID_ANY,const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
            const wxString& name = wxT("UnisonBar") );

  /// Adds an empty unision bar to the manager
  UnisonBarPanel* AddUnisonBarPanel(const wxString& caption = wxEmptyString, float sash_position = 0.0, bool expanded = true);

  virtual bool ShowArrow() {return true;}
  virtual void ExpandAll();
  virtual void CollapseAll();

  /** hack to have a configurable double click speed. wxSystemSettings->GetMetrics is 
   * supposed to do the job, but it doesn't even in 2.8.8. Gtk 2.6 is needed to return
   * the value from gtk so we need that.
   */
  virtual void SetDoubleClick(signed int dclick) {m_double_click = dclick;}
  virtual signed int GetDoubleClick() {return m_double_click;}

  // override the wxPanel's set cursor so we can tell the children to follow
  virtual bool SetCursor( const wxCursor &cursor );

  /// returns one of UBAR_NO_HIT, UBAR_SASH_HIT, UBAR_TWIST_HIT
  int SashHitTest(UnisonBarButton *barButton, int x, int y);
  void DrawTracker(int x, int y);

  virtual void LeftDown(UnisonBarButton *barButton, wxMouseEvent& event);
  virtual void LeftUp(UnisonBarButton *barButton, wxMouseEvent& event);
  virtual void Entering(UnisonBarButton *barButton, wxMouseEvent& event);
  virtual void Leaving(UnisonBarButton *barButton, wxMouseEvent& event);
  virtual void Dragging(UnisonBarButton *barButton, wxMouseEvent& event);
  virtual void LeftDClick(UnisonBarButton *barButton, wxMouseEvent& event);
  virtual void RightDown(UnisonBarButton *barButton, wxMouseEvent& event);

  // Paints the border and sash
  void OnPaint(wxPaintEvent& event);

  // Handles mouse events
  void OnMouseEvent(wxMouseEvent& ev);

  // In live mode, resize child windows in idle time
  void OnInternalIdle();

  // added API to talk to UnisonBarPanels 3-10-2009 VG
#ifdef UNUSED_IDE_LIB_CODE
  int NumPanels(); ///< return number of UnisonBarPanels  
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  UnisonBarPanel *GetPanel ( int ); ///< return a UnisonBarPanel
#endif // UNUSED_IDE_LIB_CODE
  void SetPanelName ( int num, const wxString& ); ///< change UnisonBarPanel name
#ifdef UNUSED_IDE_LIB_CODE
  wxString GetPanelName ( int num ); ///< return UnisonBarPanel name
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void SetPanelExpand ( int num, bool expand); ///< expand/collapse UnisonBarPanel
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  bool GetPanelExpand ( int num ); ///< return UnisonBarPanel expand state
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  UnisonBarButton *GetBar ( int ); ///< return a UnisonBarButton for a panel 
#endif // UNUSED_IDE_LIB_CODE
  void OnScroll(wxScrollEvent& ev); // 144867 vsargsya 2014_08_27

private:
  DECLARE_DYNAMIC_CLASS(UnisonBarTender)
  DECLARE_EVENT_TABLE()
  DECLARE_NO_COPY_CLASS(UnisonBarTender)
};

// No arrow open/close feature, text is reduced so it is less wide
class UnisonMiniBarTender : public UnisonBarTender
{
  // Default constructor
  UnisonMiniBarTender() : UnisonBarTender()
  {
  }

public:
  // defines the data holder and panel that holds the bar windows
  UnisonMiniBarTender(wxWindow *parent, wxWindowID winid = wxID_ANY,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
            const wxString& name = wxT("UnisonMiniBar") ) : UnisonBarTender(parent, winid, pos, size, style, name)
  {

  }

  virtual ~UnisonMiniBarTender(){}

  virtual bool ShowArrow() {return false;}

private:
  DECLARE_DYNAMIC_CLASS(UnisonMiniBarTender)

};
/// define a lookup table array for selecting icons
WX_DEFINE_ARRAY_INT( int, IconNumber );

/**
 * This is the a virtual list control, with an optional icon array.
 * ewView         *m_view;          Pointer to the view that contains it
 * wxListItemAttr m_blank_row_attr; So the last row's font color is grey
 * IconNumber     m_iconnumber;     A lookup table for icon to type conversions
 * wxImageList    *m_imagelist;     An array of icons to use in the list
 * */
class UnisonListCtrl : public wxListCtrl  
{
  DECLARE_CLASS(UnisonListCtrl)
    
 protected:
  ewView         *m_view;          ///< pointer to the view that contains it
  wxListItemAttr m_blank_row_attr; ///< so that the last row's font color is grey
  IconNumber     m_iconnumber;     ///< a lookup table for icon to type conversions
  wxImageList    *m_imagelist;     ///< An array of icons to use in the list


  /** Context menu support. The derived class 
      must provide this functionality */  
  virtual void showContextMenu(const wxPoint& WXUNUSED(pos)) {}

 public:
  
  // ctor, dtors

  UnisonListCtrl(wxWindow *parent, const wxWindowID id, const wxPoint& pos,
		 const wxSize& size, signed int style, ewView *view );///< constructor

  virtual ~UnisonListCtrl(){ m_view=NULL; }; ///< destructor

  virtual ewView *GetView(){ return m_view; } ///< returns the associated view
  virtual ewDocument *GetDocument();  ///< returns document thru the view 

  // helper functions
    
  /** Selects or unselects all list entries, 
      @param enable true means select all, false means unselect all */
  virtual void SetSelectAll(bool enable);

  /** select all items in the given range, unselect those 
      not in the range
      @param from_item is the starting index in the list
      @param num is the number of following indexes to act upon */
  virtual void  SelectRange(int from_item, int num);

  /** gets the number of files from the view and 
      sets the count. The derived class must provide
      this functionality  */ 
  virtual void Reload(){}

  /** tells the view to rebuild its data and then calls
      Reload. The derived class must provide this 
      functionality */   
  virtual void DoRefresh(){}

  /** clears the list of entries. The derived class 
      must provide this functionality */   
  virtual void ClearList(){}

  /** returns an array of int of the selected items indices   */
  virtual int GetSelections(wxArrayInt& arry);

};

/// for site control prototype
/// 9/13/2007 VG

/** custom toggle control for implementing block diagrams */
// the single event tag --note used to be a positive number...
#define wxEVT_COMMAND_SITE_TOGGLED ( -1 )

// the event table entry macro
#define EVT_SITE_TOGGLE(id,func) \
	EVT_CUSTOM(wxEVT_COMMAND_SITE_TOGGLED,id,func)

// constants for event handler functions to test against event.GetInt()
#define wxCUSTOM_SITE_IS_UP   	0
#define wxCUSTOM_SITE_IS_DOWN 	1

#define EW_SITE_UNKNOWN         0
#define EW_SITE_INACTIVE        1
#define EW_SITE_ACTIVE          2

#define EW_SOLO_OFF             0   // normal viewable toggle operation
#define EW_SOLO                 1   // some button has been set
#define EW_NOTSOLO              2   // all buttons that are not soloed get this state.


class siteToggle : public wxControl
{
 private:
  int m_signal;      // signal (site) state
  int m_solo;        // solo state - ine button to rule them all
  int m_down;        // viewable toggle state for the control
  int m_maxstates;   // maximum number of states (1=bool toggle)
  
  DECLARE_DYNAMIC_CLASS( siteToggle )
  DECLARE_EVENT_TABLE()
    
  void Init();		// "standard" Init() function
  
 protected:
  virtual wxSize DoGetBestSize() const; // overrided version for wxControl:DoGetBestSize()
  
 public:
  siteToggle(); // Default constructor.
#ifdef UNUSED_IDE_LIB_CODE
  siteToggle( wxWindow* parent, // Constructor, creating and showing a toggle.
		wxWindowID id,
		const wxString& label,
		const wxPoint& pos = wxDefaultPosition,
		const wxSize& size = wxDefaultSize,
		long style = 0,
		const wxValidator& val = wxDefaultValidator );
#endif // UNUSED_IDE_LIB_CODE
  ~siteToggle(); //Destructor, destroying the toggle.
#ifdef UNUSED_IDE_LIB_CODE
  bool Create( wxWindow* parent, // Creates the toggle for two-step construction.
	       wxWindowID id,
	       const wxString& label,
	       const wxPoint& pos = wxDefaultPosition,
	       const wxSize& size = wxDefaultSize,
	       long style = 0,
	       const wxValidator& val = wxDefaultValidator  );
#endif // UNUSED_IDE_LIB_CODE
  
  // for a true toggle there are only two states, but this can support
  // n states, and have a graphic per state
#ifdef UNUSED_IDE_LIB_CODE
  int GetValue() const; // Gets the state of the viewable toggle : TRUE means depressed.
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void SetValue(const int state); // Sets the toggle to the given state : TRUE means depressed.
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
  int GetSignal() const; // Gets the state of the site status.
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void SetSignal(const int state); // Sets the site to the given state 
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
  void SetSolo(int); // exclusive site setting
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  int GetSolo() const;  
#endif // UNUSED_IDE_LIB_CODE

  // overrided standard events handled differently for this control
  virtual void OnPaint(wxPaintEvent &event);
  virtual void OnLeftClick(wxMouseEvent &event);
  
};


class ewView;  // define this class...

#define EW_SIGNAL_UNKNOWN   0
#define EW_SIGNAL_EMPTY     1
#define EW_SIGNAL_DATA      2

class svSite : public wxControl
{
 private:
  DECLARE_DYNAMIC_CLASS( svSite )
  DECLARE_EVENT_TABLE()
  int m_signal;      // signal (site) state
  int m_solo;        // solo state - ine button to rule them all
  int m_down;        // viewable toggle state for the control
  int m_maxstates;   // maximum number of states (1=bool toggle)
  ewView *m_view;    // context for button 
  wxBrush m_selectbrush; // brush to color the select area of the control 125069 

  void Init();		// "standard" Init() function
 
 protected:
  virtual wxSize DoGetBestSize() const; // overrided version for wxControl:DoGetBestSize()
  
 public:
  svSite(); // Default constructor.
  svSite( wxWindow* parent, // Constructor, creating and showing a toggle.
	  wxWindowID id,
	  const wxString& label,
	  const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,
	  signed int style = 0,
	  const wxValidator& val = wxDefaultValidator );
  ~svSite(); //Destructor, destroying the toggle.
  bool Create( wxWindow* parent, // Creates the toggle for two-step construction.
	       wxWindowID id,
	       const wxString& label,
	       const wxPoint& pos = wxDefaultPosition,
	       const wxSize& size = wxDefaultSize,
	       signed int style = 0,
	       const wxValidator& val = wxDefaultValidator  );
  // toggle "center" area of control
  int GetValue() const; // Gets the state of the viewable toggle : TRUE means depressed.
  void SetValue(const int state); // Sets the toggle to the given state : TRUE means depressed.
  void SetSelectColor (const wxString &); // Sets the color for the select area 125069
  // state area of control
  int GetSignal() const; // Gets the state of the site status.
  void SetSignal(const int state); // Sets the site to the given state 
   // settings for solo
  void SetSolo(int); // exclusive site setting
  int GetSolo() const;
  
  // overrided standard events handled differently for this control
  virtual void OnPaint(wxPaintEvent &event);
  virtual void OnLeftClick(wxMouseEvent &event);

  ewView *GetContext();
  void SetContext ( ewView *);
};


class UnisonPrintout : public wxPrintout
{
protected:
    ewDocManager *m_docMgr;
    wxFont m_font;
    wxRect m_pageRect;        // rectangle in which to draw sheet page
    wxString m_header;        // header string
    wxString m_footer;        // footer string
    int m_headerHeight;       // pixels allocated to header
    int m_footerHeight;       // pixels allocated to footer
    int m_pageNumberHeight;   // pixels allocated to page number
    wxFont m_headerFont;

public:
    UnisonPrintout(ewDocManager *docMgr, const wxString& title, wxString header, wxString footer);
    void SetFont (wxFont font) { m_font = font; }
    wxFont GetFont () {return m_font;}
    wxRect GetPageRect () { return m_pageRect; } // return drawable area of the page
    wxRect GetDrawRect ();                       // return screen area left over after headers and footers
    void PrintHeaderFooter(int page);  // print header and footer to the dc
    void SetScale();                   // Guaranteed to be before any other functions are called
};


/** UnisonSelectionDlog
 * multiple selection dialog with a cancel, none, all, ok button set.
 * parent - parent window to use
 * caption - dialog caption
 * message - dialog message
 * selected - array of ints indicating who is selected on input. on output, it
 * 				has the indices of those strings selected by the user.
 * choices - array of strings to choose from
 * size - size of the dialog
 * returns the number of indexes chosen. If cancel was clicked, returns -1.
 */
class UnisonSelectionDlog : public wxDialog
{
  DECLARE_CLASS(UnisonSelectionDlog)
  DECLARE_EVENT_TABLE()

  wxTextCtrl * m_textCtrl;
  wxListCtrl * m_choiceList;
public:

  UnisonSelectionDlog(wxWindow *parent, const wxString& caption, const wxString& message, 
                          const wxArrayString& choices,wxArrayInt& selected, wxString &newItem,
                          signed int style, const wxSize& size);
  ~UnisonSelectionDlog() {}

  wxString GetSelectionString() {return m_textCtrl->GetValue();}
  int GetSelections(wxArrayInt& aSelections);
  /** returns a string array of the selected strings */
  virtual int GetSelections(wxArrayString& aSelections);

  /// event handlers
  void OnTextEnter(wxCommandEvent& event);
  void OnDoubleClick(wxListEvent& event);
  void OnSelection(wxListEvent& event);

};
#endif // LTX_CONTROLS_HXX
