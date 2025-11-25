//////////////////////////////////////////////////////////////////////////
// Name:        CTestEditor.h
// Purpose:     Concurrent Test editor
// Author:      Mylene Marquez
// Licence:	    2011 LTX-Credence Proprietary Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef CTEST_EDITOR_H
#define CTEST_EDITOR_H  

#ifndef BASE_TEST_EDITOR_H
#include <BaseTestEditor.h>
#endif

#ifndef WXFLATNOTEBOOK_H
#include <wxFlatNotebook.h>
#endif
#include <wx/splitter.h>
#include <wx/laywin.h>
#include "4gl/privacy_wrappers/Wrap_EVO_CTest.h"

class CTestWindow;
class CTestDocument;
class CSectionTable;
class CAttributeTable;
class CExecTable;
class CDigitalTable;
class CInstrumentTable;
class CSyncRefTable;
class CExecSheet;
// 145634 vsargsya 2013_11_07
class CTestSetupSheet;

using namespace std;
#include <vector>

class UnisonRowArray
{
public:
  wxArrayString _data; // holds the strings

  UnisonRowArray();
  ~UnisonRowArray();

  static void ClearFromVector(vector<UnisonRowArray*>& data);
};

class ctestPageChangedCommand : public ewCommand
{
public:
  enum MoveAction {
          MOVE_UP,
          MOVE_DOWN,
          MOVE_BEFORE,
          MOVE_AFTER
  };
private:
  CTestDocument *m_doc;        // document it resides in 
  int m_to_page;
  int m_from_page;

public:
  ctestPageChangedCommand( CTestDocument *cdoc, int page, int oldpage );
  virtual ~ctestPageChangedCommand (void);
  bool Do(void);
  bool Undo(void);
};

class execMoveCommand : public ewCommand
{
public:
  enum MoveAction {
          MOVE_UP,
          MOVE_DOWN,
          MOVE_BEFORE,
          MOVE_AFTER
  };
private:
  CTestDocument *m_doc;        // document it resides in 
  CExecSheet * m_sheet;
  int m_startRow;
  int m_numRows;
  int m_toRow;

  MoveAction m_action; // if MOVE_UP, it is a move up record,...

public:
  execMoveCommand( CTestDocument *cdoc, CExecSheet* sheet, MoveAction action, int startrow, int numrows, int torow = -1 );
  virtual ~execMoveCommand (void);
  bool Do(void);
  bool Undo(void);
};

/** CExecSheet is the widget used to edit the execution area
 *  of the Ctest object.
 */
class CExecSheet : public UnisonSheet
{
  DECLARE_CLASS(CExecSheet)
  DECLARE_EVENT_TABLE()

  CTestWindow *parentWindow;
  /// iterates through the sheet selection and finds unique sections that
  /// are selected. returns false if error
  virtual bool GetSelectedRows(wxArrayInt& rowArray);
  virtual bool GetSelectedColumns(wxArrayInt& columnArray);
  bool m_drag_feedback;  // for pseudo DND feedback 139715, VG
  wxSheetBlock m_block;  // for pseudo DND support 139715, VG

  protected:
    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

  public:
    CExecSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("CExecSheet")); ///< constructor
    virtual ~CExecSheet(); ///< destructor
   
    ///< convenience function to get this sheet's CTestWindow.
    virtual CTestWindow * GetCTestWindow();
    ///< convenience function to get this sheet's CTestDocument.
    virtual CTestDocument * GetCDocument();
    ///< convenience function to get this sheet's GetTest_no_sem.
    PrivacyWrapper<EVO_CTest> GetCTest_no_sem();

    // event handlers
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCellLeftDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void OnFind(wxFindDialogEvent& event);
    void OnRowLabelRightDown(wxSheetEvent& ev );
    void ShowLabelContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords);

    // pseudo dnd support 139715, VG
    void mouseDown(wxMouseEvent& event); // can start row move operation
    void mouseMoved(wxMouseEvent& event);  // moving row operation
    void mouseReleased(wxMouseEvent& event);   // complete row move operation
    void DrawRowColResizingMarker( int newDragPos ); // hacked dnd feedback 139715, VG
    bool GetDragging() const { return m_drag_feedback; } // flag for our mode
    void StartDragging( const wxSheetBlock & ); // collect current selection range
    void StopDragging(); // end move operation


    // to help keep the tool robust, we only deal with the rows that are visible
    int GetColRangeBestWidth(int col, int from_row, int to_row) const;
    bool AutoSizeColRange(int col, int from_row, int to_row);
    int GetDefaultColWidth(int col); // note this doesn't replace GetDefaultColWidth()
};
class CExecSheetAdapter : public SheetAdapterWx
{
  signed int m_min_col_width;
  signed int m_max_col_width;
public:
  CExecSheetAdapter();
  ~CExecSheetAdapter();

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  void Rebuild();

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  virtual int SSRowToCache(int ss_row)       { return ss_row; }
  virtual int SSColToCache(int ss_col)       { return ss_col; }
  virtual int CacheRowToObj(int cache_row)   { return cache_row; }
  virtual int CacheColToObj(int cache_col)   { return cache_col; }
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual CTestWindow * GetCTestWindow();

  /// convenience funtion to return our converted sheet table
  CExecTable *GetCExecTable() {return (CExecTable *)GetSheetTable();}
  friend class CExecTable;
};

#define NON_SECTION_COLUMNS 4
#define MIN_EXEC_COLS 6  // NON_SECTION_COLUMNS + 2

class CExecTable : public BaseTestCacheTable
{
  int m_num_rows;
  int m_num_columns;
  wxArrayInt       _defaultWidths; // store our default column widths;

  void doViewRebuild();

public:
  CExecTable (CTestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~CExecTable();

  void ReloadTest(); // re-read the test

  int GetDefaultColWidth(int col);
  wxArrayInt& GetDefaultColWidths() {return _defaultWidths;}

  int GetNumberOfSections();
  void SetNumberRows(int nrows) {m_num_rows = nrows;}
  int GetNumberRows();
  void SetNumberCols(int ncols) {m_num_columns = ncols;}
  int GetNumberCols();

  void SetValue( const wxSheetCoords&, const wxString& ) {};
  void SetValue( const wxSheetBlock&, const wxArrayString & ) {};
  wxString GetValue( const wxSheetCoords& coords );

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual void UserChangedColumnWidth();
  virtual void ApplyColumnWidths();

  virtual void Rebuild(bool redrawTable = true);
  /// update the sheet's understanding of it's settings
  virtual void UpdateSettings();
  virtual CacheCellWx* makeCacheCell( int obj_row, int obj_col );
  virtual void makeAll( );
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  /// convinience function to get sheet CTestDocument
  CTestDocument* GetCTestDocument();
  /// convinience function to get this sheet's CTestWindow.
  virtual CTestWindow * GetCTestWindow();
  virtual CExecSheetAdapter *GetCExecSheetAdapter() {return (CExecSheetAdapter *)GetSheetAdapter();}
  virtual void SetCExecSheetAdapter(CExecSheetAdapter * adapter) {SetSheetAdapter(adapter);}
  friend class CExecSheetAdapter;
};



/** CDigitalSheet is the widget used to edit the
 *  waveform resource area of the Ctest object.
 */

class CDigitalSheet : public UnisonSheet
{
  DECLARE_CLASS(CDigitalSheet)
  DECLARE_EVENT_TABLE()
  protected:

    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

 public:
    CDigitalSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("CDigitalSheet")); ///< constructor
    virtual ~CDigitalSheet(); ///< destructor
   
    ///< convenience function to get this sheet's CTestWindow.
    virtual CTestWindow * GetCTestWindow();
    ///< convenience function to get this sheet's CTestDocument.
    virtual CTestDocument * GetCDocument();
    ///< convenience function to get this sheet's GetTest_no_sem.
    PrivacyWrapper<EVO_CTest> GetCTest_no_sem();

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void OnFind(wxFindDialogEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
    void OnTipTimer( wxTimerEvent& event );
};


class CDigitalSheetAdapter : public SheetAdapterWx
{
  wxSheetSelection* m_spannedCells;     // spanned blocks
  signed int m_min_col_width;
  signed int m_max_col_width;
protected:

public:
  CDigitalSheetAdapter();
  ~CDigitalSheetAdapter();

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  void Rebuild();

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  virtual int SSRowToCache(int ss_row)       { return ss_row; }
  virtual int SSColToCache(int ss_col)       { return ss_col; }
  virtual int CacheRowToObj(int cache_row)   { return cache_row; }
  virtual int CacheColToObj(int cache_col)   { return cache_col; }
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  void makeSpans();
  void applySpanning();
  virtual wxSheetSelection*  GetSpanSelection() const { return m_spannedCells;}

  // convenience function to return cTestWindow
  virtual CTestWindow * GetCTestWindow();

  /// convenience funtion to return our converted sheet table
  CDigitalTable *GetCDigitalTable() {return (CDigitalTable *)GetSheetTable();}
  friend class CDigitalTable;
};

class CDigitalTable : public BaseTestCacheTable
{
  void doViewRebuild();
protected:
  /// helper function to create a bank of cell coordinates that are relative to the block
  /// returns the height of the bank or 0 if error
  virtual void clearSpans();

public:
  CDigitalTable (CTestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~CDigitalTable();


  int GetNumberRows();
  int GetNumberCols();

  void SetValue( const wxSheetCoords&, const wxString& );
  void SetValue( const wxSheetBlock&, const wxArrayString & );
  wxString GetValue( const wxSheetCoords& coords );

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual void UserChangedColumnWidth();
  virtual void ApplyColumnWidths();
  void UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                       int &min_col_witdth, int & max_col_width, wxArrayInt &columnWidths);

  virtual void Rebuild(bool redrawTable = true);
  /// update the sheet's understanding of it's settings
  virtual void UpdateSettings();
  virtual CacheCellWx* makeCacheCell( int obj_row, int obj_col );
  virtual void makeAll( );
  virtual bool IsAExec(const wxSheetCoords& coords);
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  CTestDocument* GetCTestDocument();

  /// convenience function to get this sheet's CTestWindow.
  virtual CTestWindow * GetCTestWindow();
  virtual CDigitalSheetAdapter *GetCDigitalSheetAdapter() {return (CDigitalSheetAdapter *)GetSheetAdapter();}
  virtual void SetCDigitalSheetAdapter(CDigitalSheetAdapter * adapter) {SetSheetAdapter(adapter);}
  friend class CDigitalSheetAdapter;
};




/** CInstrumentSheet is the widget used to edit the
 *  Instrument resource area of the Ctest object.
 */
class CInstrumentSheet : public UnisonSheet
{
  DECLARE_CLASS(CInstrumentSheet)
  DECLARE_EVENT_TABLE()
  protected:
    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

 public:

    CInstrumentSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("CInstrumentSheet")); ///< constructor
    virtual ~CInstrumentSheet(); ///< destructor
   
    ///< convenience function to get this sheet's CTestWindow.
    virtual CTestWindow * GetCTestWindow();
    ///< convenience function to get this sheet's CTestDocument.
    virtual CTestDocument * GetCDocument();
    ///< convenience function to get this sheet's GetTest_no_sem.
    PrivacyWrapper<EVO_CTest> GetCTest_no_sem();

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void OnFind(wxFindDialogEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
};


class CInstrumentSheetAdapter : public SheetAdapterWx
{
  signed int m_min_col_width;
  signed int m_max_col_width;
public:
  CInstrumentSheetAdapter();
  ~CInstrumentSheetAdapter();

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  void Rebuild();

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  virtual int SSRowToCache(int ss_row)       { return ss_row; }
  virtual int SSColToCache(int ss_col)       { return ss_col; }
  virtual int CacheRowToObj(int cache_row)   { return cache_row; }
  virtual int CacheColToObj(int cache_col)   { return cache_col; }
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual CTestWindow * GetCTestWindow();

  /// convenience funtion to return our converted sheet table
  CInstrumentTable *GetCInstrumentTable() {return (CInstrumentTable *)GetSheetTable();}
  friend class CInstrumentTable;
};

class CInstrumentTable : public BaseTestCacheTable
{
  void doViewRebuild();
public:
  CInstrumentTable (CTestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~CInstrumentTable();


  int GetNumberRows();
  int GetNumberCols();

  void SetValue( const wxSheetCoords&, const wxString& );
  void SetValue( const wxSheetBlock&, const wxArrayString & );
  wxString GetValue( const wxSheetCoords& coords );

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual void UserChangedColumnWidth();
  virtual void ApplyColumnWidths();
  void UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                       int &min_col_witdth, int &max_col_width, wxArrayInt &columnWidths);

  virtual void Rebuild(bool redrawTable = true);
  /// update the sheet's understanding of it's settings
  virtual void UpdateSettings();
  virtual CacheCellWx* makeCacheCell( int obj_row, int obj_col );
  virtual void makeAll( );
  virtual bool IsAExec(const wxSheetCoords& coords);
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  CTestDocument* GetCTestDocument();

  /// convenience function to get this sheet's CTestWindow.
  virtual CTestWindow * GetCTestWindow();
  virtual CInstrumentSheetAdapter *GetCInstrumentSheetAdapter() {return (CInstrumentSheetAdapter *)GetSheetAdapter();}
  virtual void SetCInstrumentSheetAdapter(CInstrumentSheetAdapter * adapter) {SetSheetAdapter(adapter);}
  friend class CInstrumentSheetAdapter;
};



/** CSyncSheet is the widget used to edit the
 *  Sync resource area of the Ctest object.
 */
class CSyncRefSheet : public UnisonSheet
{
  DECLARE_CLASS(CSyncRefSheet)
  DECLARE_EVENT_TABLE()
  protected:
    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

 public:

    CSyncRefSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("CSyncRefSheet")); ///< constructor
    virtual ~CSyncRefSheet(); ///< destructor
   
    ///< convenience function to get this sheet's CTestWindow.
    virtual CTestWindow * GetCTestWindow();
    ///< convenience function to get this sheet's CTestDocument.
    virtual CTestDocument * GetCDocument();
    ///< convenience function to get this sheet's GetTest_no_sem.
    PrivacyWrapper<EVO_CTest> GetCTest_no_sem();

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void OnFind(wxFindDialogEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
};


class CSyncRefSheetAdapter : public SheetAdapterWx
{
  signed int m_min_col_width;
  signed int m_max_col_width;
public:
  CSyncRefSheetAdapter();
  ~CSyncRefSheetAdapter();

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  void Rebuild();

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  virtual int SSRowToCache(int ss_row)       { return ss_row; }
  virtual int SSColToCache(int ss_col)       { return ss_col; }
  virtual int CacheRowToObj(int cache_row)   { return cache_row; }
  virtual int CacheColToObj(int cache_col)   { return cache_col; }
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual CTestWindow * GetCTestWindow();

  /// convenience funtion to return our converted sheet table
  CSyncRefTable *GetCSyncRefTable() {return (CSyncRefTable *)GetSheetTable();}
  friend class CSyncRefTable;
};

class CSyncRefTable : public BaseTestCacheTable
{
  void doViewRebuild();
public:
  CSyncRefTable (CTestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~CSyncRefTable();


  int GetNumberRows();
  int GetNumberCols();

  void SetValue( const wxSheetCoords&, const wxString& );
  void SetValue( const wxSheetBlock&, const wxArrayString & );
  wxString GetValue( const wxSheetCoords& coords );

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual void UserChangedColumnWidth();
  virtual void ApplyColumnWidths();
  void UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                       int &min_col_witdth, int &max_col_width, wxArrayInt &columnWidths);

  virtual void Rebuild(bool redrawTable = true);
  /// update the sheet's understanding of it's settings
  virtual void UpdateSettings();
  virtual CacheCellWx* makeCacheCell( int obj_row, int obj_col );
  virtual void makeAll( );
  virtual bool IsAExec(const wxSheetCoords& coords);
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  CTestDocument* GetCTestDocument();

  /// convenience function to get this sheet's CTestWindow.
  virtual CTestWindow * GetCTestWindow();
  virtual CSyncRefSheetAdapter *GetCSyncRefSheetAdapter() {return (CSyncRefSheetAdapter *)GetSheetAdapter();}
  virtual void SetCSyncRefSheetAdapter(CSyncRefSheetAdapter * adapter) {SetSheetAdapter(adapter);}
  friend class CSyncRefSheetAdapter;
};




/** CSectionSheet is the widget used to edit the
 *  Sections area of the Ctest object.
 */
class CSectionSheet : public UnisonSheet
{
  DECLARE_CLASS(CSectionSheet)
  DECLARE_EVENT_TABLE()
  protected:
    int CopyToClipboard();
    bool PasteFromClipboard(int startItem);
    bool CutSections();
    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
  public:
    CSectionSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("CSectionSheet")); ///< constructor
    virtual ~CSectionSheet(); ///< destructor
   
    ///< convenience function to get this sheet's CTestWindow.
    virtual CTestWindow * GetCTestWindow();
    ///< convenience function to get this sheet's CTestDocument.
    virtual CTestDocument * GetCDocument();
    ///< convenience function to get this sheet's GetTest_no_sem.
    PrivacyWrapper<EVO_CTest> GetCTest_no_sem();

    void PasteCells();
    void CutCells();

    /// iterates through the sheet selection and finds unique sections that
    /// are selected. returns false if error
    virtual bool GetSelectedSections(wxArrayInt& sectionArray);

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void OnFind(wxFindDialogEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
};


class CSectionSheetAdapter : public SheetAdapterWx
{
  wxSheetSelection* m_spannedCells;     // spanned blocks
  signed int m_min_col_width;
  signed int m_max_col_width;
public:
  CSectionSheetAdapter();
  ~CSectionSheetAdapter();

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  void Rebuild();

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  virtual int SSRowToCache(int ss_row)       { return ss_row; }
  virtual int SSColToCache(int ss_col)       { return ss_col; }
  virtual int CacheRowToObj(int cache_row)   { return cache_row; }
  virtual int CacheColToObj(int cache_col)   { return cache_col; }
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual wxSheetSelection*  GetSpanSelection() const { return m_spannedCells;}
  virtual CTestWindow * GetCTestWindow();

  /// convenience funtion to return our converted sheet table
  CSectionTable *GetCSectionTable() {return (CSectionTable *)GetSheetTable();}
  void makeSpans();
  void applySpanning();
  friend class CSectionTable;
};

class CSectionTable : public BaseTestCacheTable
{
  void doViewRebuild();
protected:
  /// helper function to create a bank of cell coordinates that are relative to the block
  /// returns the height of the bank or 0 if error
  virtual void clearSpans();

public:
  CSectionTable (CTestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~CSectionTable();


  int GetNumberRows();
  int GetNumberCols();

  void SetValue( const wxSheetCoords&, const wxString& );
  void SetValue( const wxSheetBlock&, const wxArrayString & );
  // for use in cut 
  void SetValues( const wxSheetBlock&, vector<UnisonRowArray*>& clipboard_data, wxString& title );
  // for use in cut 
  void ClearValues( const wxSheetBlock&, vector<UnisonRowArray*>& clipboard_data, wxString& title );
  wxString GetValue( const wxSheetCoords& coords );

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual void UserChangedColumnWidth();
  virtual void ApplyColumnWidths();
  void UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                       int &min_col_witdth, int &max_col_width, wxArrayInt &columnWidths);

  virtual void Rebuild(bool redrawTable = true);
  /// update the sheet's understanding of it's settings
  virtual void UpdateSettings();
  virtual CacheCellWx* makeCacheCell( int obj_row, int obj_col );
  virtual void makeAll( );
  virtual bool IsAExec(const wxSheetCoords& coords);
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  CTestDocument* GetCTestDocument();

  /// convenience function to get this sheet's CTestWindow.
  virtual CTestWindow * GetCTestWindow();
  virtual CSectionSheetAdapter *GetCSectionSheetAdapter() {return (CSectionSheetAdapter *)GetSheetAdapter();}
  virtual void SetCSectionSheetAdapter(CSectionSheetAdapter * adapter) {SetSheetAdapter(adapter);}
  friend class CSectionSheetAdapter;
};

/** CAttributeSheet is the widget used to edit
 *  the Attributes area of the Ctest
 *  object.
*/
class CAttributeSheet : public UnisonSheet
{
  DECLARE_CLASS(CAttributeSheet)
  DECLARE_EVENT_TABLE()
  protected:
    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

 public:

    CAttributeSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("CAttributeSheet")); ///< constructor
    virtual ~CAttributeSheet(); ///< destructor
   
    ///< convenience function to get this sheet's CTestWindow.
    virtual CTestWindow * GetCTestWindow();
    ///< convenience function to get this sheet's CTestDocument.
    virtual CTestDocument * GetCDocument();
    ///< convenience function to get this sheet's GetTest_no_sem.
    PrivacyWrapper<EVO_CTest> GetCTest_no_sem();

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void OnFind(wxFindDialogEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
};


class CAttributeSheetAdapter : public SheetAdapterWx
{
  signed int m_min_col_width;
  signed int m_max_col_width;
public:
  CAttributeSheetAdapter();
  ~CAttributeSheetAdapter();

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  void Rebuild();

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  virtual int SSRowToCache(int ss_row)       { return ss_row; }
  virtual int SSColToCache(int ss_col)       { return ss_col; }
  virtual int CacheRowToObj(int cache_row)   { return cache_row; }
  virtual int CacheColToObj(int cache_col)   { return cache_col; }
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual CTestWindow * GetCTestWindow();

  /// convenience funtion to return our converted sheet table
  CAttributeTable *GetCAttributeTable() {return (CAttributeTable *)GetSheetTable();}
  friend class CAttributeTable;
};

class CAttributeTable : public BaseTestCacheTable
{
  void doViewRebuild();
public:
  CAttributeTable (CTestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~CAttributeTable();


  int GetNumberRows();
  int GetNumberCols();

  void SetValue( const wxSheetCoords&, const wxString& );
  void SetValue( const wxSheetBlock&, const wxArrayString & );
  wxString GetValue( const wxSheetCoords& coords );

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual void UserChangedColumnWidth();
  virtual void ApplyColumnWidths();
  void UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                       int &min_col_witdth, int &max_col_width, wxArrayInt &columnWidths);

  virtual void Rebuild(bool redrawTable = true);
  /// update the sheet's understanding of it's settings
  virtual void UpdateSettings();
  virtual CacheCellWx* makeCacheCell( int obj_row, int obj_col );
  virtual void makeAll( );
  virtual bool IsAExec(const wxSheetCoords& coords);
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  CTestDocument* GetCTestDocument();

  /// convenience function to get this sheet's CTestWindow.
  virtual CTestWindow * GetCTestWindow();
  virtual CAttributeSheetAdapter *GetCAttributeSheetAdapter() {return (CAttributeSheetAdapter *)GetSheetAdapter();}
  virtual void SetCAttributeSheetAdapter(CAttributeSheetAdapter * adapter) {SetSheetAdapter(adapter);}
  friend class CAttributeSheetAdapter;
};
/** Unison test editor control that interfaces with the aui 
    editorfarm notebook. 
*/
class CTestWindow : public BaseTestWindow  
{ 
  DECLARE_CLASS(CTestWindow)
  DECLARE_EVENT_TABLE()
 private:
  wxFlatNotebook *m_flat_notebook;

  //execution page widgets
  CExecSheet   *m_exec_sheet;
  wxButton     *m_resync_button;
  wxButton     *m_autosort_button;
  wxStaticText * m_time_text;
  wxStaticText *m_serialLabel;
  wxStaticText *m_metricLabel;
  wxPanel      *m_serialPanel;
  wxPanel      *m_metricPanel;
  wxChoice     *m_serialChoice;
  wxChoice     *m_metricChoice;

  //resource page widgets
  CDigitalSheet  *m_digital_sheet;
  CInstrumentSheet  *m_instrument_sheet;
  CSyncRefSheet *m_syncRef_sheet;
  wxCheckBox * m_autobaseCompute;
  wxRadioButton *m_frequencyRadio;
  wxRadioButton *m_periodRadio;

  //setup page widgets
  wxSplitterWindow * m_splitter; // needed to allow finish of the initial setting
  CSectionSheet * m_section_sheet;
  CAttributeSheet * m_attribute_sheet;

  void OnSerialOptionsChanged (wxCommandEvent &event);
  void OnMetricOptionsChanged (wxCommandEvent &event);
  void OnResyncButtonClicked  (wxCommandEvent &event);         
  void OnAutoSortButtonClicked(wxCommandEvent &event);

  void OnAutoComputeChecked (wxCommandEvent &event);
  void OnDisplayModeSelected (wxCommandEvent &event);
  wxString getStateColorStr(EVCT_Status::State status);

  void adjust_ResourcePageColumnWidths(); 
#ifdef SUPPORT_ATTRIBUTES
  void adjust_SetupPageColumnWidths();
#endif
  
  wxRadioButton *GetRadioFrequency() const { return m_frequencyRadio; }
  wxRadioButton *GetRadioPeriod() const { return m_periodRadio; }

protected:


  void create_ExecPage(wxFlatNotebook*notebook);
  void create_ResourcePage(wxFlatNotebook*notebook);
  void create_SetupPage(wxFlatNotebook*notebook);
  
  void updateSetupControls();
  void updateResourceControls();
  void updateExecControls();

  void setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay);

 public:

   enum {
	   RESULT_EXPR_NULL = 0,
	   RESULT_EXPR_ACTIVE = 1,
	   RESULT_EXPR_ERROR = 2,
 	   RESULT_EXPR_NO_FLOW = 3,
       RESULT_EXPR_NOT_AVAIL = 4  // at a breakpoint
   };

   // decode the update hint based upon the current state
   enum {
	 TE_DO_NOTHING = 0,
	 TE_REFRESH_PORT_INFO = 0x0001,
	 TE_REFRESH_BLOCK_INFO = 0x0002,
	 TE_REBUILD_PORT_INFO = 0x0004 | TE_REFRESH_PORT_INFO,
     TE_REBUILD_BLOCK_INFO = 0x0008 | TE_REFRESH_BLOCK_INFO,
     TE_REFRESH_SETUP_INFO = 0x0010,
     TE_REBUILD_SETUP_INFO = 0x0020 | TE_REFRESH_SETUP_INFO,
     TE_REFRESH_EXEC_INFO = 0x0040,
     TE_REBUILD_EXEC_INFO = 0x0080 | TE_REFRESH_EXEC_INFO,
     TE_REFRESH_RESOURCE_INFO = 0x0100,
     TE_REBUILD_RESOURCE_INFO = 0x0200 | TE_REFRESH_RESOURCE_INFO,
     TE_RESRESH_ALL = TE_REFRESH_PORT_INFO | TE_REFRESH_BLOCK_INFO | TE_REFRESH_SETUP_INFO | TE_REFRESH_EXEC_INFO | TE_REFRESH_RESOURCE_INFO,
	 TE_REBUILD_ALL = TE_REBUILD_PORT_INFO | TE_REBUILD_BLOCK_INFO | TE_REBUILD_SETUP_INFO | TE_REBUILD_EXEC_INFO | TE_REBUILD_RESOURCE_INFO,
     TE_UPDATE_TOOL_BAR  = 0x1000
   };
  /** CTestWindow constructor
      @param vv  is the view this controls is linked to
      @param parentw  is the aui notebook tab in the editor farm
      @param pos  is the position (aui notbook will override this)
      @param size  is the size of the control (aui notbook will override this)
      @param style  is the window styles flag
  */
   CTestWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
   virtual ~CTestWindow();

   void FinalizeWindow();
   void SetToolTipEnable(bool tooltipEnable, signed int tooltipDelay);

   /// one of our children has the focus, go tell the aui manager
   void OnChildFocus( wxChildFocusEvent& event);
                                              // 
   ewView *GetView() const { return m_view; }
   void DoRefresh(int flushWhat);  // get the sheet to redraw

   UnisonSheet *get_port_grid () { return m_port_sheet; }

   void SetDoubleClick(signed int dclick) {m_double_click = dclick;}
   signed int GetDoubleClick() {return m_double_click;}

/*    void OnGridContextMenu( wxSheetEvent& event); // void OnGridContextMenu(wxContextMenuEvent& event); */
   void OnCommand ( wxCommandEvent& event);

   void OnCTestPageChanged(wxFlatNotebookEvent& event);
   void OnSplitterEvent(wxSplitterEvent& event);

   // calls the flatnotebook's SetSelection
   void SetPageSelection(int page, bool notify = false);

   void refreshSetup(bool flushCache);
   void rebuildSetup(bool redrawTable);

   void refreshResource(bool flushCache);
   void rebuildResource(bool redrawTable);

   void refreshExec(bool flushCache);
   void rebuildExec(bool redrawTable);

   void UpdateState();
   void UpdateSetupPage();
   void UpdateResourcePage();
   void UpdateExecPage();
   void UpdatePages();

   wxFlatNotebook *getFlatNotebook() { return m_flat_notebook; }
   friend class CTestEditorView;
   friend class CTestDocument;
};


/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class CTestEditorView : public BaseTestEditorView
{
  DECLARE_DYNAMIC_CLASS(CTestEditorView)
  DECLARE_EVENT_TABLE()

private:
  bool doWhat(int bits, int what);

protected:


 public:  
  CTestEditorView();
  virtual ~CTestEditorView();
  void OnActivateView(bool WXUNUSED(activate), ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView));
  void OnChangeFilename();

  void UpdateMenus();
  void UpdateToolbars();

  exIdHandles GetMenuHandles();
   // get the view's set of toolbar handles that it can support at the moment
  exIdHandles GetToolbarHandles();

  virtual int GetLockedIcon();
  virtual int GetIcon();

  bool OnCreate(ewDocument *doc, signed int flags);
  void OnDraw(wxDC *dc);
  void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
  void OnFind(wxFindDialogEvent& event); 
  wxPrintout *OnCreatePrintout();

  void OnCommand (wxCommandEvent & );
};

class CTestDocument: public BaseTestDocument
{
  DECLARE_DYNAMIC_CLASS(CTestDocument)
 private:
    // Execution Panel
    CExecTable * m_execTable;
    // Resource Panel
    CDigitalTable * m_digitalTable;
    CInstrumentTable * m_instrumentTable;
    CSyncRefTable *m_syncRefTable;

    CSectionTable * m_section_table;
    CAttributeTable * m_attribute_table;

    void doSetTestGroup(bool isReload);
    int initTest();
    int reloadTest();
    void updateExecPage();
    void updateExecControls(); // 142001 04-05-2012 MEM access the exec controls seperately
    void updateState();
    void updatePages();
 public:
  CTestDocument();
  virtual ~CTestDocument();
  void UpdateTest(); // update the menus and toolbars

  // 145634 vsargsya 2013_11_07
  void updateSetupPage();
  void updateResourcePage();
  
  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);
  virtual bool OnSaveDocument(const wxString& filename);
  bool OnOpenDocument(const wxString& filename);  // 143919 MEM 2012-08-08

  virtual void DisplayFreeze(); ///< helper to deal with freezing/unfreezing widgets

  /// Get the list to document adapter object
  virtual SetupListData *GetSetupData(setup_object_type which);
  /// Get the allowed setup types from the test object.
  virtual void GetAllowedSetupTypes(setup_object_type which, wxArrayString& allowedTypesArray);

  // Test Object  Handling - goes to the actual object
  virtual bool UsesGlobalResult();
  virtual void ChangeGlobalResultExpr(const wxString& exprString);
  virtual void UpdateGlobalResultDisplay() {/* do nothing */}

  // Test Object  Handling - goes to the actual object Note: 2 versions so call the one you need.
  virtual PrivacyWrapper<EVO_CTest> GetCTest_no_sem(); // does not get the semaphore
  virtual PrivacyWrapper<EVO_CTest> GetCTest_sem(); // gets the semaphore

  virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored names

  virtual PortTable * GetPortTable() { return m_portTable;}
  virtual CExecTable * GetExecTable() { return m_execTable;}
  virtual CDigitalTable * GetDigitalTable() { return m_digitalTable;}
  virtual CInstrumentTable * GetInstrumentTable() {return m_instrumentTable;}
  virtual CSyncRefTable * GetSyncRefTable() { return m_syncRefTable; }
  virtual CSectionTable * GetSectionTable() { return m_section_table;}
  virtual CAttributeTable * GetAttributeTable() { return m_attribute_table;}
          
  virtual bool OnNewDocument(); // 116488 needed to add new object naming
  virtual void DebugDump ();

  // default for handling a client message is to do nothing and return false
  bool OnClientMessage( void* client_obj_ptr, int16 message1, 
					    int16 message2,int16 message3, int16 message4, int16 message5 );

  void RenameObject(BaseSymbol*bs); //Rename m_test_group_name variable  SPR155341 31.10.2014 Lidia
};


// wxCommand is a base class for modelling an application command,
// which is an action usually performed by selecting a menu item,
// pressing a toolbar button or any other means provided by the
// application to change the data or view.

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)

class execActionCommand : public ewCommand
{
public:
  enum Action {
          METRIC_OFF,
          METRIC_ON,
          METRIC_AVERAGE,
          SERIAL_ON,
          SERIAL_OFF,
          SECTION_ENABLE,
          SECTION_DISABLE
  };
private:
  CTestDocument *m_doc;        // document it resides in 
  Action m_oldAction;
  Action m_newAction;
  wxArrayInt m_colArray;  // usable for section enable/disable; else it is bogus
public:
  execActionCommand( CTestDocument *cdoc, Action newAct, wxArrayInt &colArray);
  virtual ~execActionCommand (void);
  bool Do(void);
  bool Undo(void);

};


/**
 * SectionsRemoveTestGroupCommand is the Undo/Redo command
 * record for removing the test groups from the section
 *  */
class SectionsRemoveTestGroupCommand : public ewCommand
{
public:
private:
  CTestDocument *m_doc;        // document it resides in 
  wxSheetSelection m_rowColSelection;
  vector<UnisonRowArray*> m_oldNames;
public:
  SectionsRemoveTestGroupCommand(CTestDocument *cdoc, wxSheetSelection& rowColArray);
  virtual ~SectionsRemoveTestGroupCommand (void);
  bool Do(void);
  bool Undo(void);
};

/**
 * cSectionsInsertTestGroupCommand is the Undo/Redo command
 * record for inserting the test groups from the section
 * Note that we only support insert on a single column.
 * There is no replacement, just an insert so this is a
 * simple command.
 *  */
class cSectionsInsertTestGroupCommand : public ewCommand
{
public:
private:
  CTestDocument *m_doc;        // document it resides in 
  wxSheetCoords m_cell;
  wxArrayString m_newNames;
public:
  cSectionsInsertTestGroupCommand(CTestDocument *cdoc, wxSheetCoords& cell, wxArrayString& rowColArray);
  virtual ~cSectionsInsertTestGroupCommand (void);
  bool Do(void);
  bool Undo(void);
};


class csectionEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_multicellEnter;         // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_block;          // block description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of entered objects for multicell
                                 
 public:
  csectionEnterCommand( CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  csectionEnterCommand( CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~csectionEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

class cSectionPasteCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  wxSheetBlock m_block;          // block description (rows/cols for multicell enter)
  vector<UnisonRowArray*> m_newNames;
  vector<UnisonRowArray*> m_oldNames;
                                 
 public:
  cSectionPasteCommand( CTestDocument *ddoc, const wxSheetBlock& selection, vector<UnisonRowArray*>& clipboard_data, wxString& title );
  ~cSectionPasteCommand(void);
  bool Do(void);
  bool Undo(void);
};
class cSectionCutCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  wxSheetBlock m_block;          // block description (rows/cols for multicell enter)
  vector<UnisonRowArray*> m_newNames;
  vector<UnisonRowArray*> m_oldNames;
                                 
 public:
  cSectionCutCommand( CTestDocument *ddoc, const wxSheetBlock& selection, vector<UnisonRowArray*>& clipboard_data, wxString& title );
  ~cSectionCutCommand(void);
  bool Do(void);
  bool Undo(void);
};

class cAttributeEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_multicellEnter;         // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  cAttributeEnterCommand( CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  cAttributeEnterCommand( CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~cAttributeEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

// wxCommand is a base class for modelling an application command,
// which is an action usually performed by selecting a menu item,
// pressing a toolbar button or any other means provided by the
// application to change the data or view.

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class cDigitalEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_multicellEnter;         // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  cDigitalEnterCommand( CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  cDigitalEnterCommand( CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~cDigitalEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};



class cInstrumentEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_multicellEnter;         // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  cInstrumentEnterCommand( CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  cInstrumentEnterCommand( CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~cInstrumentEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};


class cSyncRefEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_multicellEnter;         // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  cSyncRefEnterCommand( CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  cSyncRefEnterCommand( CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~cSyncRefEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};


class cCheckEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_newstate;               // new state for checkbox
  bool m_oldstate;               // old state for checkbox 

 public:
  cCheckEnterCommand( CTestDocument *, const bool );
  ~cCheckEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

class cRadioEnterCommand : public ewCommand
{
 protected:
  CTestDocument *m_doc;          // document it resides in 
  bool m_newstate;               // new state for collection
  bool m_oldstate;               // old state for collection 

 public:
  cRadioEnterCommand( CTestDocument *, const bool );
  ~cRadioEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

//--------------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
enum CTEST_SETUP_COLUMN
{
  CTEST_SETUP_ENTRY_OBJECT,
  CTEST_SETUP_EXIT_OBJECT,
  CTEST_SETUP_COLUMN_MAX,
}; 

// 145634 vsargsya 2013_11_07
class CTestSetupSheet : public BaseSetupSheet
{
  DECLARE_CLASS(CTestSetupSheet)
  DECLARE_EVENT_TABLE()

protected:

  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
  virtual BaseSetupEnterCommand* CreateSetupEnterCommand(BaseTestDocument *doc, const wxSheetBlock& selection, const wxArrayString& objname);

public:

  CTestSetupSheet(wxWindow *parent, wxWindowID id,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = wxWANTS_CHARS,
            const wxString& name = wxT("CTestSetupSheet")); 
  virtual ~CTestSetupSheet(); 

  // event handlers
  void OnCommand ( wxCommandEvent& event);
  void DoSheetDoubleClickEvent(wxSheetEvent& event);

  void RangeSelected(wxSheetRangeSelectEvent &evt);
  void RangeSelecting(wxSheetRangeSelectEvent &evt);

  virtual bool ClearSelection(bool send_event = false);


  virtual void DeleteCellsImpl(int col, int startRow, int delCount, bool bCut);
};

//------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07
class CTestSetupSheetAdapter : public BaseSetupSheetAdapter
{
public:
	CTestSetupSheetAdapter(){}
	virtual ~CTestSetupSheetAdapter(){}

	virtual int ObjToCol(setup_object_type type);
};

//------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07
class CTestSetupSheetTable : public BaseSetupSheetTable
{
	enum ESetupListData
	{
		SLD_ENTRY_OBJ,
		SLD_EXIT_OBJ,
	};

protected:

    int GetNumberOfObjs(ESetupListData eSetupListData) {return m_setupArray[eSetupListData]->GetNumOfObjectRows();};

public:

    CTestSetupSheetTable (BaseTestDocument *parent, LTXConfigAccess *access, SetupListDataArray& setupArray);
    virtual ~CTestSetupSheetTable();

    const SetupListDataArray& GetSetupData() const { return m_setupArray; };

    int GetNumberRows();
    int GetNumberCols();

    void SetValue( const wxSheetCoords&, const wxString& ); 

    void SetValue( const wxSheetBlock&, const wxArrayString & );

    wxString GetValue( const wxSheetCoords& coords );

    virtual CacheCellWx* makeCacheCell( int grid_row, int grid_col, bool readOnlyRow = false);

    virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );

    wxArrayInt & GetColumnWidthsArray() { return(_ColumnWidths); }

    virtual wxString GetString(const wxSheetCoords &coords ) ;

    virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);

    virtual void ResetString();
	
    virtual CTestSetupSheetAdapter* GetSetupSheetAdapter() { return (CTestSetupSheetAdapter*)BaseSetupSheetTable::GetSheetAdapter();}

    friend class CTestSetupSheetAdapter;
};

//--------------------------------------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class CTestSetupEnterCommand : public BaseSetupEnterCommand
{
public:
    CTestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname);
    CTestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname);

    virtual ~CTestSetupEnterCommand(void);

protected:
	  bool DoImpl(int cache_row, int cache_col, const wxString& newname, wxString& oldname, bool first=true);
}; 

//------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class CTestSetupDelCommand : public BaseSetupDelCommand
{
public:
    CTestSetupDelCommand(BaseTestDocument *ddoc, int col, int startRow, int delCount, bool bCut=false);

    virtual ~CTestSetupDelCommand(void);

protected:
    virtual bool DoImpl(int cache_row, int cache_col, wxString& oldname, bool first=true);
	virtual bool UnDoImpl(int cache_row, int cache_col, const wxString& oldname);
}; 

#endif


