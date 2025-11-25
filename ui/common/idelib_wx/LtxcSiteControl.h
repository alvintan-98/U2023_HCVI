////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2011 by LTX-Credence         //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef LTX_SITE_CONTROL_HXX
#define LTX_SITE_CONTROL_HXX

#include <wx/wx.h>
#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>
#include "wx/clipbrd.h"
#include <wx/prntbase.h>
#include <wx/tipwin.h>
#include <wx/button.h>

//this file is needed to make the wxArray work
#include "wx/dynarray.h"
using namespace std;


class LTXCSiteControl;
class SiteDataSource;

#include <vector>


class SiteDataSourceObserver;
class SiteDataSource;


WX_DECLARE_OBJARRAY( SiteDataSourceObserver*, SiteDataSourceObserverArray ); // use Detach NOT Remove

#define MIN_DEFINED_SITES 1

class SiteCtrlColorMap
{
vector<wxColor*> _colors;

public:
  SiteCtrlColorMap();
  virtual ~SiteCtrlColorMap() {}

  void SetReadOnly(bool use_ro_colors);

  void SetColors( const wxArrayString& colors);
  int GetCount() {return _colors.size();}
  wxColor* GetColorPtr(int index);
};


class SiteDataSource
{

public:
  enum SITE_STATE
  {
    SITE_NOT_DEFINED = -2,
    SITE_MIXED = -1,
    SITE_STATE_0 = 0,          // depending on use mode, either not active or untested 
    SITE_STATE_1 = 1,          // depending on use mode, not viewable(& !ReadOnly), not selected (& !readonly)
                               // or failed (& ReadOnly) (note it is active) 
    SITE_STATE_2 = 2           // depending on use mode, either viewable(& !ReadOnly), selected (& !readonly)or pass  
                               // (& ReadOnly) (note it is active)
  };

  enum CONTROL_USE_MODE
  {
    CONTROL_USED_FOR_STATUS = 0,
    CONTROL_USED_FOR_VIEWABLE = 1
    // CONTROL_USED_FOR_SELECT = 2 // tbd 
  };

private:
  SiteCtrlColorMap _color_map;

protected:
  int _num_sites;
  CONTROL_USE_MODE _use_mode;
  bool _read_only;
  bool _is_all_same;
  SiteDataSource::SITE_STATE _same_site_state; // for the homogenous indicator

  SiteDataSourceObserverArray _observers;

public:

#if 0 // obsolete the outside color stuff
  SiteDataSource(int num_sites,  SiteDataSource::CONTROL_USE_MODE use_mode, const wxArrayString& colors)
            : _num_sites(num_sites),_use_mode(use_mode), _is_all_same(false)
  {
    _read_only = use_mode ==SiteDataSource:: CONTROL_USED_FOR_STATUS;
    _color_map.SetReadOnly(_read_only);
    _color_map.SetColors(colors);
  }
#endif

  /** SiteDataSource -
   * 
   *  num_sites   - to deal with
   *  user_mode   - Status or Viewable
   */
  SiteDataSource(int num_sites,  SiteDataSource::CONTROL_USE_MODE use_mode)
            : _num_sites(num_sites),_use_mode(use_mode), _is_all_same(false)
  {
    _read_only = use_mode ==SiteDataSource:: CONTROL_USED_FOR_STATUS;
    _color_map.SetReadOnly(_read_only);
  }

  virtual ~SiteDataSource(){}


  virtual void SetAllSame(bool same, SiteDataSource::SITE_STATE site_state = SiteDataSource::SITE_NOT_DEFINED)
                            {_is_all_same = same; _same_site_state = site_state;}

  ///< Call all of the observer's StateChanged so that they can update it.
  void StateChanged();

  ///< Look at each site. Are they all the same (SITE_NOT_DIFINED doesn't count)
  bool CheckAllSame(bool updateObservers); 
  
  virtual wxString GetValue(int site);
  virtual int GetNumberSites() {return _num_sites;}

  virtual bool SiteIsDefined(int site) {return GetSiteState(site) != SITE_NOT_DEFINED;}
  virtual bool SiteIsActive(int site) {return SiteIsDefined(site) && GetSiteState(site) != 0 ;}
  virtual bool SiteIsViewable(int site) {return SiteIsDefined(site) && (GetSiteState(site) & SITE_STATE_2)!= 0 && !IsReadOnly();}
  virtual bool SiteIsPass(int site)  {return SiteIsDefined(site) && (GetSiteState(site) & SITE_STATE_2)!= 0 && IsReadOnly();}

  ///< if read only mode, then it is being used for untested/fail/pass mode
  virtual bool IsReadOnly() {return _read_only;}
  virtual SiteDataSource::CONTROL_USE_MODE GetUseMode() {return _use_mode;}
  virtual bool IsAllSame() {return _is_all_same;}
  virtual SITE_STATE GetSameSiteState() {return _same_site_state;}
  virtual bool IsChecked(int site)
  {
    return SiteIsViewable(site) && !IsReadOnly();
  }

  /***************************************** Derived class must define these ******************************/
  ///< GetSiteState gets the site's state. If site not found return SiteDataSource::SITE_NOT_DEFINED
  virtual SITE_STATE GetSiteState(int site) = 0;

  ///< SetChecked sets the site's state. if checkAllSame, then call CheckAllSame(true) to update the homogenous indicator
  virtual void SetChecked(int site, bool checkIt, bool checkAllSame) = 0; 
  /*******************************************************************************************************/

  // I didn't make this virtual so that we can stick with the same color scheme. The control holds the color scheme
  // but there are a couple of widgets that need the info.
  wxColor* GetColor(SiteDataSource::SITE_STATE state);
  wxColor* GetColor(int site);
  wxColor* GetColorPtr(int color_idx);

  int GetColorIndex(SiteDataSource::SITE_STATE state);
  void SetColors(const wxArrayString& colors) {_color_map.SetColors(colors); StateChanged();}
#ifdef UNUSED_IDE_LIB_CODE
  void GetColorString(bool readOnlyColors, wxArrayString& colors);
#endif // UNUSED_IDE_LIB_CODE

  friend class SiteDataSourceObserver;
};


// The LTXCSiteControl,  MiniSiteSheet and SitesSheet work off the same data source. This is what 
// keeps them in sync
class SiteDataSourceObserver
{
protected:
  SiteDataSource * _dataSource;

public:
  SiteDataSourceObserver() { _dataSource = NULL;}
  ~SiteDataSourceObserver();

  void ConnectToSource(SiteDataSource *);
  void DisconnectFromSource();

  wxString GetSourceValue(int site);
#ifdef UNUSED_IDE_LIB_CODE
  void SetValue(int site, const wxString& str);
#endif // UNUSED_IDE_LIB_CODE
  virtual void StateChanged(){}
  
  SiteDataSource * GetDataSource() {return  _dataSource;}
  virtual int GetNumberSites() {return GetDataSource() ? GetDataSource()->GetNumberSites() : wxNOT_FOUND;}

  virtual bool SiteIsDefined(int site);
  virtual bool SiteIsActive(int site);
  virtual bool SiteIsViewable(int site);
  virtual bool SiteIsPass(int site);

  virtual bool IsAllSame();
  virtual bool CheckAllSame(bool updateObservers);

  virtual bool IsReadOnly();  
  virtual bool IsChecked(int site);
  virtual void SetChecked(int site, bool checkIt, bool checkAllSame) ; 
  virtual void ToggleSiteS(int site, bool checkAllSame) ; 

  virtual SiteDataSource::SITE_STATE GetSameSiteState();

  virtual wxColor * GetColor(int site);
  virtual int GetColorIndex(SiteDataSource::SITE_STATE state);
  wxColor* GetColorPtr(int color_idx);

  virtual SiteDataSource::SITE_STATE GetSiteState(int site);

};

class SitesTable : public wxSheetTable
{
  int _rows;
  int _cols;

  LTXCSiteControl *getSiteControl();

public:
  SitesTable(int rows, int cols );
  virtual ~SitesTable() {}

  virtual int GetNumberRows() {return _rows;}
  virtual int GetNumberCols() {return _cols;}
  void SetNumberOfCells(int rows, int cols);

  int CoordsToSite(const wxSheetCoords& coords);

//  virtual wxString GetValue( int site );
  virtual wxString GetValue( const wxSheetCoords& coords );
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords& coords,wxSheetAttr_Type kind );
  wxSheetCellAttr GetAttr(int site );

  void SetValue( const wxSheetCoords& coords, const wxString& value );
};

#define SITE_ROW_HEADING_HEIGHT 10
#define SITE_COL_HEADING_WIDTH  10


class SitesRendererRefData : public wxSheetCellStringRendererRefData
{
  public:
 
  SitesRendererRefData();
  
  /** Draw the given cell on the provided DC inside the given
      rectangle using the style specified by the attribute and 
      the default or selected state corresponding to the
      isSelected value.
      This pure virtual function has a default implementation 
      which will prepare the DC using the given attribute: it 
      will draw the rectangle with the background colour from 
      attr and set the text colour and font. */
      
  virtual void  Draw(wxSheet& grid, const wxSheetCellAttr& attr,
		     wxDC& dc, const wxRect& rect,const wxSheetCoords& coords,
		     bool isSelected);

  bool Copy(const SitesRendererRefData& other) ;

  DECLARE_SHEETOBJREFDATA_COPY_CLASS( SitesRendererRefData, wxSheetCellStringRendererRefData)
};

class SitesDialog;
class SitesSheet : public wxSheet, public SiteDataSourceObserver
{
  DECLARE_CLASS(SitesSheet)
  DECLARE_EVENT_TABLE()

  SitesDialog * _parent_dlog;
  wxSheetCoords m_lastDragCoords;

  int getDefaultColumnWrap(int num_sites);
  int getNumberOfRows(int cols);

  int getRowHeadingHeight() { return SITE_ROW_HEADING_HEIGHT;}
  int getColHeadingWidth() { return SITE_COL_HEADING_WIDTH;}

  public:
  /// parent is the panel/window in which the sheet will live
  SitesSheet(wxWindow * parent, SitesDialog *dlog, wxWindowID id, SiteDataSource * datasource, 
             const wxPoint& pos,const wxString& name = wxT("SitesSheet"));
 
  virtual ~SitesSheet(){}
  void ProcessGridCellMouseEvent( wxMouseEvent& event );

  virtual int CoordsToSite(const wxSheetCoords& coords);

  virtual void StateChanged();
  virtual void ToggleSite(const wxSheetCoords& coords, bool checkAllSame);

  void Reshape();
  wxSize GetDefaultSize();

  void OnSize(wxSizeEvent& event);
  void OnCommand(wxCommandEvent& event);
  void OnCellRightDown( wxSheetEvent& event );
  void OnLabelLeftDown( wxSheetEvent& event );
  void OnLabelRightDown( wxSheetEvent& event );

  static const signed int SITE_SET_SELECTED;
  static const signed int SITE_CLEAR_SELECTED;
  static const signed int SITE_TOGGLE_SELECTED;
  friend class LTXCSiteControl;
};


class SitesDialog : public wxDialog
{
  SitesSheet * m_sites_sheet;
  SitesDialog();

public:
  SitesDialog(LTXCSiteControl *parent, wxWindowID id, const wxString& title, SiteDataSource* data_source, 
              const wxPoint& pos = wxDefaultPosition,
              const wxSize &size = wxDefaultSize, signed int style = wxCAPTION | wxCLOSE_BOX |wxRESIZE_BORDER,
              const wxString& name = wxT("SitesDialog"));


  virtual ~SitesDialog() {}
  virtual void Reshape();

  void OnClose(wxCloseEvent& event);
  void OnShow(wxShowEvent& event);

  DECLARE_EVENT_TABLE()
  DECLARE_CLASS(SitesDialog)
};

class SummaryTable : public wxSheetTable
{
  int _rows;
  int _cols;
  int _row_pixels;
  int _col_pixels;
      
  bool _read_only;
  bool _grid_allowed;
  bool _show_font;

public:
  SummaryTable(SiteDataSource* ds);
  virtual ~SummaryTable();

  int GetRowPixels() {return _row_pixels;}
  int GetColPixels() {return _col_pixels;}
  void Finalize();

  int GetNumberRows() {return _rows;}
  int GetNumberCols(){return _cols;}
#ifdef UNUSED_IDE_LIB_CODE
  int GetNumberSites();
#endif // UNUSED_IDE_LIB_CODE

  bool GetGridAllowed() { return _grid_allowed;}
  bool GetShowFont() {return _show_font;}


  ///< Converts the sheet's coordingates to the equivalent site number
  virtual int CoordsToSite(const wxSheetCoords& coords);

  ///< Returns the string representation of the site number
  virtual wxString GetValue( const wxSheetCoords& coords );
  virtual bool IsChecked(const wxSheetCoords& coords);
  virtual void SetValue( const wxSheetCoords& coords, const wxString& value );

  ///< convenience routines that wrap the same functions in SiteDataSource
  virtual SiteDataSource::SITE_STATE GetSiteState(int site);
  virtual bool SiteIsDefined(int site);
  virtual bool SiteIsActive(int site);
  virtual bool SiteIsViewable(int site);
  virtual bool SiteIsPass(int site);
  virtual bool IsReadOnly();

  virtual wxSheetCellAttr GetAttr(const wxSheetCoords& coords, wxSheetAttr_Type kind );
  virtual wxSheetCellAttr GetAttr(int site );
};


class MiniSiteRendererRefData : public wxSheetCellStringRendererRefData
{
  public:
 
  MiniSiteRendererRefData();
  
  /** Draw the given cell on the provided DC inside the given
      rectangle using the style specified by the attribute and 
      the default or selected state corresponding to the
      isSelected value.
      This pure virtual function has a default implementation 
      which will prepare the DC using the given attribute: it 
      will draw the rectangle with the background colour from 
      attr and set the text colour and font. */
      
  virtual void  Draw(wxSheet& grid, const wxSheetCellAttr& attr,
		     wxDC& dc, const wxRect& rect,const wxSheetCoords& coords,
		     bool isSelected);

  bool Copy(const MiniSiteRendererRefData& other) ;

  DECLARE_SHEETOBJREFDATA_COPY_CLASS( MiniSiteRendererRefData, wxSheetCellStringRendererRefData)
};


class MiniSiteSheet : public wxSheet, public SiteDataSourceObserver
{
  DECLARE_CLASS(MiniSiteSheet)
  DECLARE_EVENT_TABLE()

  wxTipWindow * m_tipper;
  wxTimer * m_tip_timer;
  wxString m_current_tip;
  wxRect m_current_rect;

  wxSheetCoords m_lastDragCoords;
  
  void OnCommand(wxCommandEvent& event);
  void OnCellRightDown( wxSheetEvent& event );

  void killTipTimer();
  void startTipTimer(const wxString& tip, wxRect& cellRect);

  void UpdateToolTipHandler(wxMouseEvent& event, bool killTimer);

public:

    static const signed int ID_TIP_TIMER;
    static const signed int SITE_SET_ALL;
    static const signed int SITE_CLEAR_ALL;
    static const signed int SITE_TOGGLE_ALL;

    MiniSiteSheet(wxWindow *parent, SiteDataSource * datasource, const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS);

    virtual ~MiniSiteSheet();

    virtual void Finalize(); // set the cell size etc.
    virtual void SetTableSource(SiteDataSource* datasource); /// TODO may need to add an owner flag -- see Val
    virtual void StateChanged();

    virtual void ToggleSite(const wxSheetCoords& coords, bool checkAllSame);
    virtual void ToggleBlock(const wxSheetBlock& block,  bool checkAllSame);

    virtual int CoordsToSite(const wxSheetCoords& coords);

    // convenience functions getting straight to datasource
    virtual bool GetShowFont();

    void ProcessGridCellMouseEvent( wxMouseEvent& event );
    void OnTipTimer(wxTimerEvent& event);


    friend class MiniSiteRendererRefData;
};


#define SITE_SUMMARY_WIDTH 8
#define SITE_CONTROL_HEIGHT 20
#define SITE_CONTROL_WIDTH 200
#define SITE_BUTTON_WIDTH 48

class LTXCSiteControl : public wxControl, public SiteDataSourceObserver
{
private:

  MiniSiteSheet * m_mini_sheet;
  wxTextCtrl * m_summary;

  wxButton * m_sites_button;
  SitesDialog * m_sites_dlog;

protected:

public:

  LTXCSiteControl(wxWindow *parent, wxWindowID id, SiteDataSource* data_source, 
                  const wxPoint& pos = wxDefaultPosition, signed int style = wxWANTS_CHARS,
                  const wxString& name = wxT("LTXCSiteControl"));
  LTXCSiteControl();

  virtual ~LTXCSiteControl();

  bool Create( wxWindow *parent, wxWindowID id,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = 0,
            const wxValidator& validator = wxDefaultValidator,
            const wxString& name = wxChoiceNameStr );

#ifdef UNUSED_IDE_LIB_CODE
  /** ReplaceDataSource -
   * 
   * @param data_source New data source Caller owns the
   *                    datasource, but many observers connect to
   *                    it. Before deleteing, make sure all of the
   *                    observers are disconnected.
   */
  void ReplaceDataSource(SiteDataSource *data_source);
#endif // UNUSED_IDE_LIB_CODE

  /** StateChanged -
   *
   *  Tells all of the observers to do what they need to to update
   *  their displays
   */
  virtual void StateChanged();

  /** ShowSitesDialog-
   * 
   *  Creates (if necessary) and pops up the SitesDialog.
   */
  virtual void ShowSitesDialog();

  /** CloseSiteDialog -
  *   close the site dialog. If deleteDialog is true, then will
  *   delete the dialog as well. this means that if the user
  *   opens it again, it won't be where they left it.
  */
  virtual void CloseSiteDialog(bool deleteDialog = false);


  /** OnSitesButton -
   * 
   *  Event handler for when the user clicks on the Sites button.
   */
  void  OnSitesButton(wxCommandEvent& event);

  DECLARE_DYNAMIC_CLASS(LTXCSiteControl)
};


#endif
