//
// Copyright (C) Trillium A Division of LTX-credence 2014
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: sitebar.cxx
// Created: Jan 28, 2014
// Description: Encapsulates the site control and the associated dialog

#ifndef MOTIF_SITE_CONTROL_HXX
#define MOTIF_SITE_CONTROL_HXX

#include <vector>
#include <Xm/DialogS.h>
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/SelectioB.h>
#include <Xm/Form.h>
#include <spreadsheet.hxx>
//#include <CacheTable.hxx>
#include <evm_multimenu.hxx>
#include <ev_motif_common.hxx>
#//include <char_list_xt.hxx>

// forward declaration
class SitesSummary;
class SitesDialog;
class SiteBarMotif;
class SitesObserver;

enum SITE_STATE
{
	// bits
	GDT_SITE_NOT_DEFINED = 1,      // Not defined - not loaded or not selected for activity
    GDT_SITE_VIEWABLE = 2,          // Viewable
    GDT_SITE_NOT_VIEWABLE = 4       // Defined but not selected for viewable
};

//******************************************************************************
//******************************************************************************
//
//*****************      S I T E  D I S P L A Y  S E T U P      ****************
//
//******************************************************************************
//******************************************************************************

// data structure that represents a reasonable arrangement of cells in the
// site summary when it gets > than 8 sites.
struct SiteDisplaySetupStruct
{
  int _min; ///< minimum number of sites this record defines
  int _max; ///< maximum number of sites this record defines
  int _num_cols; ///< number of columns for this range of sites
  int _num_rows; ///< number of rows for this range of sites

  bool _uses_grid; ///< let the summary sheet show the grid
  bool _show_font; ///< when cell gets too small, don't show font
};

// this class wraps the SiteDisplaySetupStruct because if there
// are less than 8 sites, then we need to give specific values
// back so the display is reasonable for small sites.
class SiteDisplaySetup
{
  // holds the transient settings.
  SiteDisplaySetupStruct _override_setup;

protected:

  // set the transient settings
  void setOverride(int max_sites);

public:
  // constructor
  SiteDisplaySetup();

  // destructor
  virtual ~SiteDisplaySetup() {}

  // get the settings from the class or the array of pre-defined
  // SiteDisplaySetupStructs
  const SiteDisplaySetupStruct * GetSetup(int max_sites);
};

//******************************************************************************
//******************************************************************************
//
//**************  S I T E S   G C M   C O L O R    D A T A B A S E  ************
//
//******************************************************************************
//******************************************************************************
// contains all things color including the Gcm. This object owns nothing so
// don't destroy anything.
class SitesGcmColorDatabase
{
  Gcm *_global_gcm;

  // These are the colors for the sites
  int _not_defined;
  int _not_visible;
  int _visible;

  // These are the colors for the site indicator
  int _all_viewable;
  int _none_viewable;
  int _some_viewable;

  // These are the colors for the summary/dialog grid & the dialog
  // spreadsheet selection
  int _border_color;
  int _selection_color;

public:
  // constructor takes in the gcm and all of the indices needed to get the proper colors
  SitesGcmColorDatabase(Gcm * global_gcm, int not_defined, int not_viewable, int visible, int some_viewable,
				  int all_viewable, int none_viewable, int border_color, int selection_color)
  :_global_gcm(global_gcm),_not_defined(not_defined), _not_visible(not_viewable), _visible(visible),
	_some_viewable(some_viewable), _all_viewable(all_viewable), _none_viewable(none_viewable),
	_border_color(border_color), _selection_color(selection_color){}

  virtual ~SitesGcmColorDatabase(){} // nothing to destroy
  virtual Gcm* GetGcm() {return _global_gcm;}

  virtual int GetNotDefined() {return _not_defined;}
  virtual int GetNotVisible() {return _not_visible;}
  virtual int GetVisible() {return _visible;}

  virtual int GetAllViewable() {return _all_viewable;}
  virtual int GetNoneViewable() {return _none_viewable;}
  virtual int GetSomeViewable() {return _some_viewable;}
  virtual int GetBorderColor() {return _border_color;}
  virtual int GetSelectionColor() {return _selection_color;}
};


//******************************************************************************
//******************************************************************************
//
//**********************    S I T E S    D A T A S O U R C E   *****************
//
//******************************************************************************
//******************************************************************************

class SitesDataSource
{
protected:
  int _max_sites;

  ev_SiteInfo _viewable_sites;
  ev_SiteInfo _selected_sites;

  std::vector <SitesObserver*> _observers;

public:
  /// SitesDataSource -
  /// maxsites   - number of sites to deal with
  /// selected_sites - sites that are actively being managed.
  /// viewable_sites - sites to actual view
  SitesDataSource( int maxsites,ev_SiteInfo& selected_sites, ev_SiteInfo& viewable_sites);
  virtual ~SitesDataSource();

  // connect to this data source
  virtual void AddObserver(SitesObserver*);
  // remove from this data source
  virtual void RemoveObserver(SitesObserver*);

  // The system is indicating that the selected sites have changed.
  virtual void SyncSites(int maxsites, ev_SiteInfo& selected);

  // the derived class will define how to go update the view. For example,
  // in the case of GDT, we actually tell the system that the viewable sites
  // have changed.
  virtual void UpdateForSites() = 0;

  ///< Call all of the observer's StateChanged so that they can update it.
  void StateChanged();

  ///< If all are visible, returns 0, If none are visible, returns -1, if some are visible, returns 1
  virtual int CompareSites();

  // convenience function to get the appropriate color for the state of the indicator
  virtual int GetIndicatorColor(SitesGcmColorDatabase * color_database, int state);

  // returns the site's string value
  virtual const char * GetValue(int site);

  // returns the number of sites we are currently managing.
  virtual int GetNumberSites() {return _max_sites;}

  // returns the evSiteInfo containing the viewable sites
  virtual ev_SiteInfo& GetViewableSites() { return  _viewable_sites;}

  // returns the evSiteInfo containing the selected sites
  virtual ev_SiteInfo& GetSelectedSites() { return  _selected_sites;}

  // convenience functions to look at the site of a site
  virtual bool SiteIsViewable(int site);
  virtual bool SiteIsSelected(int site);
  virtual bool SiteIsDefined(int site)
  {return SiteIsSelected(site);}

  // if checkAllSame will set all sites to the setit value
  virtual void SetSite(int site, bool setit, bool checkAllSame = false);
  // set the contained sites to whatever setIt is.
  virtual void SetSites(ev_SiteInfo& change_these_sites, bool setIt);
  // toggle the state of an individual site
  virtual void ToggleSite(int site);
  // toggle the state of the contained sites
  virtual void ToggleSites(ev_SiteInfo& change_these_sites);

  // I didn't make this virtual so that we can stick with the same color scheme. The control holds the color scheme
  // but there are a couple of widgets that need the info.
  int GetColorByState(SitesGcmColorDatabase * color_database, SITE_STATE state);
};

//******************************************************************************
//******************************************************************************
//
//*********   S I T E S    D A T A S O U R C E   O B S E R V E R   *************
//
//******************************************************************************
//******************************************************************************

// SitesDialogSheet, SitesIndicator, and SitesSummary work off the same data source.
// This is what keeps them in sync
class SitesObserver
{
protected:
  SitesDataSource * _dataSource;

public:
  // constructor for our datasource observer
  SitesObserver();
  // destructor for the datasource observer
  virtual ~SitesObserver();

  // connect to the datasource
  void ConnectToSource(SitesDataSource *);
  // disconnect from the datasource
  void DisconnectFromSource();

  // each observer needs to decide what to do when StateChanged happens
  virtual void StateChanged() = 0;

  // return a pointer to our attached datasource
  virtual SitesDataSource * GetDataSource() {return  _dataSource;}

  // returns the number of sites the datasource is currently managing
  virtual int GetNumberSites() {return GetDataSource() ? GetDataSource()->GetNumberSites() : -1;}

  virtual bool SiteIsDefined(int site);
  virtual bool SiteIsViewable(int site);

  virtual void SetSite(int site, bool setit, bool checkAllSame = false);
};

//******************************************************************************
//******************************************************************************
//
//******************   S I T E S   D I A L O G   S H E E T  ********************
//
//******************************************************************************
//******************************************************************************

// represents the sheet in the SitesDialog - Don't like the multiple
// inheritance but this is the cleanest way to do it.
class SitesDialogSheet : public SpreadsheetInterface, public SitesObserver
{
protected:
  SHStyleData     *m_viewable_style;
  SHStyleData     *m_not_viewable_style;
  SHStyleData     *m_not_defined_style;
  SiteBarMotif    *_bar_parent;
  SitesDialog      *m_parent_dlog;
  evm_multimenu *m_popup_menu;

  evm_multimenu *createSheetMenu();
  virtual int getNumberOfRows(int num_cols);
  virtual SHStyleData * createSHStyleData(int which);
  virtual void siteChange(int ss_row, int ss_col);
  virtual int mouseToSite(int row, int cell);

public:

  SitesDialogSheet(SitesDialog *parent, SiteBarMotif *bar_parent, Widget spreadsheet,
				   Widget hscrollBar, Widget vscrollBar);
  ~SitesDialogSheet();

  // recalculate the entire shape of the spreadsheet - number of columns, number of rows
  virtual void Reshape();

  virtual void StateChanged(); // observer funcion

  // convert the spreadsheet range to sites
  ev_SiteInfo SSToSites(int select_row, int select_col, int to_row, int to_col);
  // can't really select a corner so we just select all rows
  virtual void SelectCorner(int row, int col);

  // convenience function to get the color database from the parent
  virtual SitesGcmColorDatabase* GetColorDatabase();
  // convenience function to get the gcm from the parent
  virtual Gcm* GetGcm();

  // convenience function to hold of sending cached changes
  virtual bool IsPending();
  virtual void SetPending(bool pend);

  // this doesn't cut/copy/paste so just return false
  virtual Boolean CanPasteClipboard() { return False;};

  // if row not provided uses EntryCell
  virtual char* FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  virtual void FetchCellStyle(int ss_row, int ss_col, SHStyleData *style);
  virtual Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent* undo=NULL);
  virtual Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);
  virtual Boolean CanClickInText(int,  int) { return True;}
  // needed for context menu
  void PostBGMenu(int, int, XEvent *event);
  static void do_SitesDialogOps( Widget w, XtPointer client_data, XmAnyCallbackStruct * );

};

//******************************************************************************
//******************************************************************************
//
//**********************   S I T E S   D I A L O G    **************************
//
//******************************************************************************
//******************************************************************************
// this is the grid dialog
class SitesDialog
{
  SiteBarMotif *  _bar_parent;
  Widget          m_dlog_box;
  Widget          m_main_form;
  SitesDialogSheet *m_SitesDialogSheet;

protected:
  void create_dlog(Widget parent, const char *title);

public:

  SitesDialog(Widget parent, SiteBarMotif *bar_parent);
  virtual ~SitesDialog();

  Widget GetDlog() { return m_dlog_box;}

  SitesDialogSheet* GetSelectionSheet() { return m_SitesDialogSheet;}
  virtual void ShowWatchCursor(bool show);

  static void resize_handler(Widget, XtPointer, XEvent *event);

  virtual void Show();
  virtual void Hide();
};

//******************************************************************************
//******************************************************************************
//
//********************   S I T E S   C E L L   I N F O   ***********************
//
//******************************************************************************
//******************************************************************************
// This class is used to hold the cell contents for the site summary
class SiteCellInfo
{
protected:
  // store what we are representing
  int _site; // site number
  int _state; // site state
  int _color; // color index
  string _site_string; // ascii version of site number

  // store the cell-ness aspects
  int _row;
  int _col;
  int _row_height;
  int _col_width;

public:
  // constructor
  SiteCellInfo(int site, int state, int row, int col, int row_height, int col_width, int color);
  virtual ~SiteCellInfo() {};

  virtual int GetSite() { return _site;}
  virtual string& GetSiteString() {return _site_string;}
  virtual string GetStateString();

  virtual int GetColor() {return _color;}
  virtual int GetTop(){ return _row * _row_height;}
  virtual int GetLeft(){ return _col * _col_width;}
  virtual int GetBottom(){ return(_row + 1) * _row_height;}
  virtual int GetRight(){ return(_col + 1) * _col_width;}

  virtual void DumpDebug();
};

//******************************************************************************
//******************************************************************************
//
//*******************   S I T E S   S U M M A R Y  H E L P  ********************
//
//******************************************************************************
//******************************************************************************

// this is modeled after fast_help. since we really don't need multiple widget
// support for that, this class is extremely simplified.
class SitesSummaryHelp
{
  SitesSummary* _sites_summary; // this is the class that takes care of the drawing widget.

  Widget popUpShell;
  Widget tipLabel;
  Widget currentWid; // needed to properly display the tooltip
  int pop_delay; // delay before we show the popup
  int pop_duration; // duration for which we show the popup

public:
  SitesSummaryHelp(Widget w, SitesSummary * sites_summary, int delay = 500, int duration = 2000);
  virtual ~SitesSummaryHelp() {}

  SitesSummary* GetSitesSummary() {return _sites_summary;}
  string GetCurrentTipString();

  // tip needs this to register timer events
  virtual Widget GetMainAppWindow();
  virtual SitesGcmColorDatabase* GetColorDatabase();
  virtual Gcm* GetGcm();

  //Boolean IsPopupChild(Widget w);
  virtual void set_popup(const char *str);
  virtual Widget get_popup_shell() {return popUpShell;}
  virtual int get_popup_delay() {return pop_delay;}
  virtual int get_help_duration() {return pop_duration;}
  virtual Widget get_current_widget() { return currentWid;}

  static void StartSiteToolTip ( Widget widget, XtPointer clientdata, XEvent *event );
};

//******************************************************************************
//******************************************************************************
//
//********************     S I T E S   S U M M A R Y     ***********************
//
//******************************************************************************
//******************************************************************************
// the SitesSummary class manages the Site Summary Drawing Area and observers
// the sites data structure
class SitesSummary : public SitesObserver
{
protected:

  // class that defines how to arrange the sites
  SiteDisplaySetup *m_siteDisplaySetups;

  // vector of cells of data for each site.
  std::vector <SiteCellInfo*> _sites;
  evm_multimenu *m_popup_menu;

  // global inputs
  SiteBarMotif    *_bar_parent;
  Widget           _drawingArea;

  // this is the class that provides our tool tip site state display
  SitesSummaryHelp* m_sitesHelp;

  // geometry of the drawingArea - we need to be told since drawingArea's don't
  // provide their own geometry.
  int _width;
  int _height;

  evm_multimenu* createSiteSummaryMenu();
  void  popupBackgroundMenu(XButtonPressedEvent *event);

  // clear out existing vector and then stuff the _sites with one SiteCellInfo
  // for each possible site regardless if the site is loaded or selected
  void buildArray();
  // helper function to convert a _drawingArea relative x,y coordinate to the corresponding site.
  virtual int mouseToSite(int x, int y);
  // actual drawing routine for background and text
  virtual void drawIt();
  // draw the grid if current setup supports it, otherwise returns
  virtual void drawgrid();
  // helper function to determine if configuration supports grid
  virtual bool isGridShown();
  // helper function to determine if configuration supports text
  virtual bool isSiteTextShown();

public:
  // constructor takes the SiteBarMotif class as a parent, the global gcm,
  // and the drawingArea widget
  SitesSummary( SiteBarMotif *bar_parent, Widget drawingArea);
  virtual ~SitesSummary();

  // because we put the SitesSummar in a toolbar, we have to wait until
  // the toolbar is realized, managed, and maximized before finalizing the
  // SitesSummary
  virtual void Finalize( int height, int width);

  // tip needs this to register timer events
  virtual Widget GetMainAppWindow();
  virtual SitesGcmColorDatabase* GetColorDatabase();
  virtual Gcm* GetGcm();
  bool IsPending();
  void SetPending(bool pend);

  // abstract call needed to be an observer. This is called when the
  // sites data structure changes. This call should update the SiteSummary
  // cache and display.
  virtual void StateChanged();

  // helper function to return the tooltip string at the coordinates contained in the event
  virtual string GetToolTip(XEvent *event);

  // if site text is shown, then we can directly click the site to
  // change it.
  virtual bool IsClickItMode() { return isSiteTextShown();}
  // Entry point for popping up the dialog if we're not in direct click it mode
  virtual void PopIt();
  // Entry point for the drawing function
  virtual void DrawIt();
  // Entry point for the m1 button release
  virtual void ClickIt(XEvent *event);
  // Entry point for the pointer-button drag over the drawingarea
  virtual void DragIt(XEvent *event, int& currentSite);

  // event handlers and callbacks
  static void SiteSummaryEventHandler ( Widget widget, XtPointer clientdata, XEvent *event ); // calls ClickIt or HoverIt
  static void ExposeCallback( Widget wid, XtPointer call_data, XtPointer cbs ); // calls DrawIt
  // when the user selects something in the context menu, then we do_SitesSummaryOps
  static void do_SitesSummaryOps(Widget wid, XtPointer client_data, XmAnyCallbackStruct *);
  // we need to handle the xevent to popup our own context menu.
  static void MenuHandler(Widget,XtPointer clientdata, XEvent *event);
};

//******************************************************************************
//******************************************************************************
//
//*********************   S I T E S   I N D I C A T O R  ***********************
//
//******************************************************************************
//******************************************************************************

// the m_sites_indicator class manages the Site Indicator Drawing Area and observes
// the sites data structure
class SitesIndicator : public SitesObserver
{
protected:

  // global inputs
  SiteBarMotif    *_bar_parent;
  Widget           _drawingArea;

  // geometry of the drawingArea - we need to be told since drawingArea's don't
  // provide their own geometry.
  int _width;
  int _height;

  virtual void drawIt();
  virtual int getColorIndex();

public:
  // constructor takes the SiteBarMotif class as a parent, and the drawingArea widget
  SitesIndicator( SiteBarMotif *bar_parent, Widget drawingArea);
  virtual ~SitesIndicator();

  // because we put the SitesSummary in a toolbar, we have to wait until
  // the toolbar is realized, managed, and maximized before finalizing the
  // SitesSummary
  virtual void Finalize( int height, int width);

  // tip needs this to register timer events
  virtual Widget GetMainAppWindow();
  virtual SitesGcmColorDatabase* GetColorDatabase();
  virtual Gcm* GetGcm();

  // abstract call needed to be an observer. This is called when the
  // sites data structure changes. This call should update the SiteSummary
  // cache and display.
  virtual void StateChanged();

  // event handlers and callbacks
  static void ExposeCallback( Widget wid, XtPointer call_data, XtPointer cbs ); // calls DrawIt
};

//******************************************************************************
//******************************************************************************
//
//*********************    S I T E  B A R   M O T I F    ***********************
//
//******************************************************************************
//******************************************************************************
// this is the main class for the motif site control
class SiteBarMotif {
  Widget _parent;
  Widget _mainAppWindow;

  bool _pending; // the contents of the cache are in the process of being changed.

  SitesDataSource * m_data_source;
  SitesGcmColorDatabase * m_color_database;

  XFontStruct * m_toggleFont; // so we can have bolder font
  XmFontList m_toggleFontList;  // so we can have bolder font

  Widget _sites_button;
  Widget _summary_drawingArea;
  Widget _same_indicator;

  SitesSummary * m_sites_summary;
  SitesDialog * m_sites_dialog;
  SitesIndicator *m_sites_indicator;

  // helper function to create the button
  Widget add_button(Widget tb, const char * name);
  // helper function to create the SitesDialog
  SitesDialog * create_sites_dialog();
public:
  SiteBarMotif(Widget parent, Widget mainAppWindow, SitesGcmColorDatabase* color_database, SitesDataSource* dataSource);
  ~SiteBarMotif(){}

  // because we put the SiteBarMotif in a toolbar, we have to wait until
  // the toolbar is realized, managed, and maximized before finalizing the
  // SiteBarMotif
  virtual void Finalize();

  /// Accessors
  SitesDataSource * GetDataSource() {return m_data_source;}
  // the tool tip needs this to register timer events
  virtual Widget GetMainAppWindow() {return _mainAppWindow;}
  //helper function to get at the color database
  virtual SitesGcmColorDatabase* GetColorDatabase() {return m_color_database;}

  // if _pending is true, changes in the data source cache should not be acted upon
  virtual bool IsPending() { return _pending;}
  virtual void SetPending(bool pend) { _pending = pend;}

  virtual void ShowWatchCursor();
  virtual void ResetCursor();

  // helper function to get at the gcm
  virtual Gcm* GetGcm();
  // easy check to see if a site is shown
  virtual bool IsShown(int site);
  // display the sites dialog
  virtual void ShowSitesDialog();
  // call back on the Sites: button, it calls ShowSitesDialog
  static void ShowSitesDialogCB(Widget wid , XtPointer call_data , XtPointer  cbs);
};

#endif // MOTIF_SITE_CONTROL_HXX
