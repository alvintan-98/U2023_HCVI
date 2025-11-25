//
// Copyright (C) Trillium A Division of LTX-credence 2014
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: sitebar.cxx
// Created: Jan 10, 2014
// Description: Complete rewrite- Encapsulates the site control and the associated dialog
//
#ifndef MOTIF_SITE_CONTROL_HXX
#include <sitebar.h>
#endif
#ifndef _motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif
#include <Xm/DrawingA.h>

static const int SITE_OFFSET = 1;
static const int MIN_DEFINED_SITES = 1;

//******************************************************************************
//******************************************************************************
//
//**********************    S I T E S    D A T A S O U R C E   *****************
//
//******************************************************************************
//******************************************************************************

// constructor for the sites data sourse  - saves the states that represnt the
// sites viewable states and the indicator states
SitesDataSource::SitesDataSource(int num_sites, ev_SiteInfo& selected, ev_SiteInfo& viewable)
{
  _selected_sites = selected;
  _viewable_sites = viewable;
  _max_sites = num_sites;

  // tell the observers update their views of the viewable sites
  StateChanged();
}

SitesDataSource::~SitesDataSource()
{
  int num_observers = _observers.size();
  for (int ii = 0; ii < num_observers; ii++)
  {
	_observers[ii] = NULL;
  }
}

// add the passed in obeserver into the list of observers
void SitesDataSource::AddObserver(SitesObserver *observer)
{
  int num_observers = _observers.size();
  for (int ii = 0; ii <= num_observers; ii++)
  {
	if (ii == num_observers)
	{
	  _observers.push_back(observer);
	  break;
	}

	if (_observers[ii] == NULL)
	{
	  _observers[ii] = observer;
	  break;
	}
  }
}

// remove the passed in observer from the lists of observers
void SitesDataSource::RemoveObserver(SitesObserver *observer)
{
  int num_observers = _observers.size();
  for (int ii = 0; ii < num_observers; ii++)
  {
	SitesObserver *ob = _observers[ii];
	if (ob == observer)
	{
	  _observers[ii] = NULL;
	  break;
	}
  }
}

// the state of one or more sites has changed. Tell the observers
// to do their thing.
void SitesDataSource::StateChanged()
{
  int num_observers = _observers.size();
  for (int ii = 0; ii < num_observers; ii++)
  {
	SitesObserver *observer = _observers[ii];
	if (observer)
	{
	  observer->StateChanged();
	}
  }
}

/**
	If all are visible, returns 0,
	If none are visible, returns -1,
	if some are visible,returns 1
	*/
int SitesDataSource::CompareSites()
{
  // if the number of viewable is 0, then return -1
  if (_viewable_sites.NumberOfSites() == 0)
  {
	return -1;
  }

  // if  all are viewable, then return 0
  if (_selected_sites.NumberOfSites() == _viewable_sites.NumberOfSites())
  {
	return 0;
  }
  // some are viewable
  return 1;
}

// Get string value for the site
const char* SitesDataSource::GetValue(int site)
{
  static char buffer[10];
  if (SiteIsDefined(site) &&  site != -1)
  {
	snprintf(buffer, sizeof(buffer), "%d", site + 1);
	return buffer;
  }
  return "";
}


// checker to see if the site is selected
bool SitesDataSource::SiteIsSelected(int site)
{
  if (site > -1)
  {
	return _selected_sites.IsSiteSet(site);
  }
  return false;
}

// checker to see if the site is viewable
bool SitesDataSource::SiteIsViewable(int site)
{
  if (site > -1)
  {
	return _viewable_sites.IsSiteSet(site);
  }
  return false;
}

// User is changing the site.
void SitesDataSource::SetSite(int site, bool setit, bool checkAllSame)
{
  SharedMemory::lock shmLock; // get semaphore
  if (checkAllSame)
  {
	// this part is used by the context menus
	for (int ii = 1; ii <= _max_sites; ii++)
	{
	  // only change the site if it is currently defined
	  if (SiteIsDefined(ii))
	  {
		if (setit && !_viewable_sites.IsSiteSet(ii))
		{
		  _viewable_sites.AddSite(ii);
		}
		else if (!setit && _viewable_sites.IsSiteSet(ii))
		{
		  _viewable_sites.RemoveSite(ii);
		}
	  }
	}
  }
  else if (SiteIsDefined(site))
  {
	if (setit && !_viewable_sites.IsSiteSet(site))
	{
	  _viewable_sites.AddSite(site);
	}
	else if (!setit && _viewable_sites.IsSiteSet(site))
	{
	  _viewable_sites.RemoveSite(site);
	}
  }

  // tell the observers and tell the system to change the viewable sites
  // if appropriate.
  StateChanged();

  // some tools change the system (GDT) and some don't (DataAnlysis)
  UpdateForSites();
}

///< returns the color associated with the state
int SitesDataSource::GetColorByState(SitesGcmColorDatabase *color_database, SITE_STATE state)
{
  switch(state)
  {
  case GDT_SITE_NOT_VIEWABLE:
	return  color_database->GetNotVisible();
	break;
  case GDT_SITE_VIEWABLE:
	return  color_database->GetVisible();
	break;
  default:
	//case GDT_SITE_NOT_DEFINED:
	return  color_database->GetNotDefined();
	break;
  }
}

///< If all are visible, returns 0, If none are visible,
///< returns -1, if some are visible, returns 1
int SitesDataSource::GetIndicatorColor(SitesGcmColorDatabase *color_database, int state)
{
  int color_index = color_database->GetNoneViewable();
  switch(state)
  {
  case 0:
	color_index =  color_database->GetAllViewable();
	break;
  case 1:
	color_index =  color_database->GetSomeViewable();
	break;
  }
  return color_index;
}

// needed for the sitessummary drag - toggle 1 site at a time
void SitesDataSource::ToggleSite(int site)
{
  // only change the site if it is currently defined and is listed in the
  // set to be changed
  if (SiteIsDefined(site))
  {
	if (!_viewable_sites.IsSiteSet(site))
	{
	  _viewable_sites.AddSite(site);
	}
	else if (_viewable_sites.IsSiteSet(site))
	{
	  _viewable_sites.RemoveSite(site);
	}
  }
  StateChanged();

  // some tools change the system (GDT) and some don't (DataAnlysis)
  UpdateForSites();
}

// used by the context menus
void SitesDataSource::ToggleSites(ev_SiteInfo& change_these_sites)
{
  for (int ii = 1; ii <= _max_sites; ii++)
  {
	// only change the site if it is currently defined and is listed in the
	// set to be changed
	if (change_these_sites.IsSiteSet(ii) && SiteIsDefined(ii))
	{
	  if (!_viewable_sites.IsSiteSet(ii))
	  {
		_viewable_sites.AddSite(ii);
	  }
	  else if (_viewable_sites.IsSiteSet(ii))
	  {
		_viewable_sites.RemoveSite(ii);
	  }
	}
  }
  // tell the observers and tell the system to change the viewable sites
  // if appropriate.
  StateChanged();

  // some tools change the system (GDT) and some don't (DataAnlysis)
  UpdateForSites();
}

void SitesDataSource::SetSites(ev_SiteInfo& change_these_sites, bool setit)
{
  for (int ii = 1; ii <= _max_sites; ii++)
  {
	// only change the site if it is currently defined and is listed in the
	// set to be changed
	if (change_these_sites.IsSiteSet(ii) && SiteIsDefined(ii))
	{
	  if (setit && !_viewable_sites.IsSiteSet(ii))
	  {
		_viewable_sites.AddSite(ii);
	  }
	  else if (!setit && _viewable_sites.IsSiteSet(ii))
	  {
		_viewable_sites.RemoveSite(ii);
	  }
	}
  }
  // tell the observers and tell the system to change the viewable sites
  // if appropriate.
  StateChanged();

  // some tools change the system (GDT) and some don't (DataAnlysis)
  UpdateForSites();
}

/** we're getting a new set of values. Check if they are what
 *  we currently have, if so, then do nothing. If something
 *  is different, then we need to update the viewable sites
 *  as to what is allowed and then push the info out to
 *  listeners */
void SitesDataSource::SyncSites(int maxsites, ev_SiteInfo& active)
{
  if (_max_sites != maxsites ||  _selected_sites != active)
  {
	_max_sites = maxsites;

	for (int ii = 1; ii <= _max_sites; ii++)
	{
	  if (active.IsSiteSet(ii) && !_selected_sites.IsSiteSet(ii))
	  {
		// verify that any previously unselected site that is now selected
		// is set to viewable.
		_viewable_sites.AddSite(ii);
	  }
	  else if (!active.IsSiteSet(ii))
	  {
		// verify that what is in Viewable is defined, if not, turn it off.
		_viewable_sites.RemoveSite(ii);
	  }
	}
	_selected_sites = active;

	// tell the observers change the viewable sites if appropriate.
	StateChanged();

	// Do NOT call UpdateForSites since this function is called because
	// of a system changed event... we don't want to cause circular events!
  }
}

//******************************************************************************
//******************************************************************************
//
//*********   S I T E S    D A T A S O U R C E   O B S E R V E R   *************
//
//******************************************************************************
//******************************************************************************

// being a site observer allows a UI element to participate in setting/getting
// site changes. When the observer is ready, it uses ConnectToSource to be
// counted as a listener to the datasource.
SitesObserver::SitesObserver()
{
  _dataSource = NULL;
}
// disconnect from the datasource before leaving
SitesObserver::~SitesObserver()
{
  DisconnectFromSource();
}
// convenience function to see if the site is defined
bool SitesObserver::SiteIsDefined(int site)
{
  return _dataSource && _dataSource->SiteIsDefined(site);
}
// convenience function to see if the site is vieable
bool SitesObserver::SiteIsViewable(int site)
{
  return _dataSource && _dataSource->SiteIsViewable(site);
}
// convenience function to set the site
void SitesObserver::SetSite(int site, bool setit, bool checkAllSame)
{
  if (_dataSource)
  {
	_dataSource->SetSite(site, setit, checkAllSame);
  }
}

// Tell the datasource to send this observer StateChanged notifications
void SitesObserver::ConnectToSource(SitesDataSource *datasource)
{
  _dataSource = datasource;
  if (datasource == NULL)
	return;
  _dataSource->AddObserver(this);
}

// disonnect from the datasource
void SitesObserver::DisconnectFromSource()
{
  if (_dataSource == NULL)
	return;
  _dataSource->RemoveObserver(this);
  _dataSource = NULL;
}

//******************************************************************************
//******************************************************************************
//
//**************************    S I T E S    D I A L O G   *********************
//
//******************************************************************************
//******************************************************************************

// create_dlog - creates the main SitesDialog dialog
void SitesDialog::create_dlog(Widget parent, const char *title)
{
  Cardinal ac = 0;
  Arg      args[256];
  Cardinal cdc = 0;
  Boolean  argok = False;

  char *name =  new char[35];
  sprintf(name, "siteControlDialog");

  ac = 0;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNtitle, title); ac++;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;
  XtSetArg(args[ac], XmNnoResize, False); ac++;
  XtSetArg(args[ac], XmNwidth, 504); ac++;
  XtSetArg(args[ac], XmNheight, 180); ac++;
  m_main_form = XmCreateFormDialog(parent, name, args, ac);

  // make the page 0 spreadsheet assembly
  Widget scrolledWindow = XtVaCreateManagedWidget("sheetScrolledWindow",
												  xmScrolledWindowWidgetClass, m_main_form,
												  XmNscrollingPolicy, XmAPPLICATION_DEFINED,
												  XmNrefigureMode, True,
												  XmNallowResize, True,
												  XmNtopAttachment, XmATTACH_FORM,
												  XmNrightAttachment, XmATTACH_FORM,
												  XmNleftAttachment, XmATTACH_FORM,
												  XmNbottomAttachment, XmATTACH_FORM,
												  NULL);
  Widget hscrollBar = XtVaCreateManagedWidget("sheetHScroll",
											  xmScrollBarWidgetClass, scrolledWindow,
											  XmNorientation, XmHORIZONTAL,
											  XmNheight, 16,
											  NULL);
  Widget vscrollBar  = XtVaCreateManagedWidget("sheetVScroll",
											   xmScrollBarWidgetClass, scrolledWindow,
											   XmNorientation, XmVERTICAL,
											   XmNwidth, 16,
											   NULL);
  Widget spreadsheet = XtVaCreateManagedWidget("SitesDialogSheet",
											   spreadsheetWidgetClass, scrolledWindow,
											   //   XmNheight, 175,
											   NULL);
  XmScrolledWindowSetAreas(scrolledWindow, hscrollBar, vscrollBar, spreadsheet);


  m_SitesDialogSheet = new SitesDialogSheet(this, _bar_parent, spreadsheet, hscrollBar, vscrollBar);

  // heres the final bit of magic, add the resize handler so that when the
  // selectionbox gets resized, we go and adjust the inards ourselves. 95700 03-05-2005 MEM
  XtAddEventHandler(m_main_form, StructureNotifyMask, False,
					(XtEventHandler)resize_handler, (XtPointer)this);
}
/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
void SitesDialog::resize_handler(Widget, XtPointer client, XEvent *event)
{
  switch(event->type)
  {
  case ConfigureNotify :
	{
	  SitesDialog *dlog = (SitesDialog *)client;
	  if (dlog)
	  {
		dlog->Show();
	  }
	}
	break;
  default:
	break;
  }
}


// pass the parent for the dlog. Probably going to be a main_window variation
SitesDialog::SitesDialog(Widget parent, SiteBarMotif *bar_parent)
   : _bar_parent(bar_parent), m_dlog_box(NULL), m_SitesDialogSheet(NULL)
{
  // create the basic dialog
  create_dlog(parent, "Viewable Site Selector");
}

SitesDialog::~SitesDialog()
{
  if (m_SitesDialogSheet)
  {
	delete m_SitesDialogSheet;
	m_SitesDialogSheet = NULL;
  }
}
void SitesDialog::ShowWatchCursor(bool show)
{
  if (m_SitesDialogSheet)
  {
	m_SitesDialogSheet->SheetBusy(show);
  }
}

void SitesDialog::Show()
{
  // manage the dlog
  XtManageChild(m_main_form);
  m_SitesDialogSheet->Reshape();
}

void SitesDialog::Hide()
{
  // unmanage the dlog
  XtUnmanageChild(m_dlog_box);
}

//******************************************************************************
//******************************************************************************
//
//***************   S  I  T  E  S    D  I  A  L  O  G   S H E E T   ************
//
//******************************************************************************
//******************************************************************************
static const int SITE_COL_WIDTH = 34; // 158160 5/12/2015 MEM update the width of the column
static const int SITE_ROW_HEIGHT = 5;

SitesDialogSheet::SitesDialogSheet(SitesDialog *parent, SiteBarMotif *bar_parent, Widget spreadsheet,
								   Widget hscrollBar, Widget vscrollBar)
   : _bar_parent(bar_parent),  m_viewable_style(NULL), m_not_viewable_style(NULL), m_not_defined_style(NULL),
	 m_popup_menu(NULL), m_parent_dlog(parent)
{
  ConnectToSource(bar_parent->GetDataSource());

  m_viewable_style = createSHStyleData(1); // ViewableSiteColor
  m_not_viewable_style = createSHStyleData(0); // DeslectedSiteColor
  m_not_defined_style = createSHStyleData(2); //NotActiveSiteColor
  SetDimensions(1, 3);

  SetRowHeading(SH_HEADING_STRING_LIST); // give us a blank
  SetColHeading(SH_HEADING_STRING_LIST); // give us a blank
  DisableResizeDragging(True, True); // no row resize function

  SetColMinWidth(SITE_COL_WIDTH, True);
  SetRowHeight(SITE_ROW_HEIGHT, True, 0, INT_MAX, True);

  Gcm *gcm = GetGcm();
  SitesGcmColorDatabase *color_database = GetColorDatabase();
  int color_index = color_database->GetSelectionColor();

  XtVaSetValues(spreadsheet, spreadsheetNinterface, this,
				spreadsheetNhScrollBar, hscrollBar,
				spreadsheetNvScrollBar, vscrollBar,
				spreadsheetNselectColor, gcm->get_color(color_index),
				NULL);


  Reshape();
  RedrawAll();
}

SitesDialogSheet::~SitesDialogSheet()
{
  if (m_popup_menu)
  {
	delete m_popup_menu;
	m_popup_menu  = NULL;
  }

  if (m_viewable_style)
  {
	delete m_viewable_style;
	m_viewable_style = NULL;
  }
  if (m_not_viewable_style)
  {
	delete m_not_viewable_style;
	m_not_viewable_style = NULL;
  }
  if (m_not_defined_style)
  {
	delete m_not_defined_style;
	m_not_defined_style = NULL;
  }
}

// convience function to get the color database from the parent
SitesGcmColorDatabase* SitesDialogSheet::GetColorDatabase()
{
  return _bar_parent->GetColorDatabase();
}
// convience function to get the gcm from the parent
Gcm* SitesDialogSheet::GetGcm()
{
  return _bar_parent->GetGcm();
}
bool SitesDialogSheet::IsPending()
{
  return _bar_parent->IsPending();
}

void SitesDialogSheet::SetPending(bool pend)
{
  _bar_parent->SetPending(pend);
}

char* SitesDialogSheet::FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp)
{
  char *foo = new char[10];
  int site = row * NCols() + col;

  snprintf(foo, 10, "%d", site + SITE_OFFSET);
  return foo;
}

//this is a helper function to create a style for the given type of cell.
SHStyleData* SitesDialogSheet::createSHStyleData(int which)
{
  // create it and fill it in
  SHStyleData *m_style = new SHStyleData(SH_STY_PLAIN);
  m_style->changeBaseStyle(SH_STY_MIXED);
  m_style->changeDisplayMode(SH_MIXED_MODE);

  SitesDataSource *ds = GetDataSource();
  SitesGcmColorDatabase *color_database = GetColorDatabase();
  Gcm *gcm = GetGcm();
  switch(which)
  {
  case 0: // DeslectedSiteColor
	m_style->changeBackground(gcm->get_color(color_database->GetNotVisible()));
	break;
  case 1: // ViewableSiteColor
	m_style->changeBackground(gcm->get_color(color_database->GetVisible()));
	break;
  default: //NotActiveSiteColor
	m_style->changeBackground(gcm->get_color(color_database->GetNotDefined()));
	m_style->changeForeground(gcm->get_color(GCM_WHITE));
	break;
  }
  m_style->changeTextVertAlign(SH_TOP_ALIGN);
  return m_style;
}

// Spreadsheet defined function to get the appropriate pre-created style
void SitesDialogSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
  int site = mouseToSite(ss_row, ss_col);

  SitesDataSource *ds = GetDataSource();
  if (ds && ds->SiteIsDefined(site))
  {
	if (ds->SiteIsViewable(site))
	{
	  *style = *m_viewable_style;
	  return;
	}
	*style = *m_not_viewable_style;
	return;
  }
  *style = *m_not_defined_style;
}

int SitesDialogSheet::mouseToSite(int ss_row, int ss_col)
{
  return ss_row * NCols() + ss_col + SITE_OFFSET;
}
void SitesDialogSheet::siteChange(int ss_row, int ss_col)
{
  int site = mouseToSite(ss_row, ss_col);

  SitesDataSource *ds = GetDataSource();
  if (ds && ds->SiteIsDefined(site))
  {
	bool setit = ds->SiteIsViewable(site);
	ds->SetSite(site, !setit);
	Unselect();
//	RedrawAll();
  }
}


// Returns true if the event was handled and should not be used for further actions by the spreadsheet.
//
Boolean SitesDialogSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
  static int currentSite = -1;

  switch(event->type)
  {
  case ButtonPress:
	{
	  SetPending(false);// Nothing to do on a button press
	  if (event->xbutton.button == 1)
	  {
		Unselect(); // unselect anything that is selected
		return True;
	  }
	  else if (event->xbutton.button == 3)
	  {
		return False; // this is handled elsewhere
	  }
	}
	break;
  case ButtonRelease:

	if (event->xbutton.button == 1)
	{
	  int site = mouseToSite(ss_row, ss_col);
	  SitesDataSource *ds = GetDataSource();
	  if (ds)
	  {
		if (!IsPending() && site != -1 && site != currentSite)
		{
		  ds->ToggleSite(site);
		  currentSite = site;
		}
		SetPending(false);
	  }

	  currentSite = -1;
	  return True;
	}
	break;

  case MotionNotify:

	// if we're moving with the mouse down, then we need to clear this
	// selection.
	if (HasSelection())
	{
	   return False;
	}

	if (event->xmotion.state & Button1Mask)
	{
	  SitesDataSource *ds = GetDataSource();
	  // clear anything that hasn't already been cleared. We want the selection
	  // to stay off.
	  Unselect();
	  int row = 0, col = 0;
	  if (ds && XYToCell(event->xmotion.x, event->xmotion.y, row, col))
	  {
		SetPending(true); // first motion + m1 means we need to mark this as pending
		int site = mouseToSite(row, col);
		if (site != -1 && site != currentSite)
		{
		  ds->ToggleSite(site);
		  currentSite = site;
		}

		return True;
	  }
	}
	break;
  }
  return True;
}

Boolean SitesDialogSheet::StoreCellText(int row, int col, const char *, Boolean, SHUndoEvent *)
{
  return true;
}
evm_multimenu* SitesDialogSheet::createSheetMenu()
{
  TR_DEBUG1(OPERATOR_TOOL, BIT_22, 0, "SitesDialogSheet::createSheetMenu() m_popup_menu=%X",
			m_popup_menu);

  evm_multimenu *menu_control = new evm_multimenu(GetWidget(), 1);
  menu_control->set_info_pointer((XtPointer)this);
  menu_control->add_menu(0, "SitesDialogOperations", (XtCallbackProc)SitesDialogSheet::do_SitesDialogOps);

  menu_control->add_menu_entry(0, XmTITLE, True, False, -1, 0, "Viewable Operations"); // Operations
  menu_control->add_menu_entry(0, XmSEPARATOR);
  menu_control->add_menu_entry(0, XmPUSHBUTTON, True, True, -1, 0, "Set Viewable");
  menu_control->add_menu_entry(0, XmPUSHBUTTON, True, True, -1, 0, "Unset Viewable");
  menu_control->add_menu_entry(0, XmPUSHBUTTON, True, True, -1, 0, "Toggle");
  return menu_control;
}

// given that the user has clicked on one of the menu items, do what they requested
void SitesDialogSheet::do_SitesDialogOps(Widget wid, XtPointer client_data, XmAnyCallbackStruct *)
{
  int item_no = reinterpret_cast<intptr_t>(client_data);
  SitesDialogSheet *page = (SitesDialogSheet *)evm_get_info_pointer(wid);
  int select_row = -1, select_col = -1, to_row = -1, to_col = -1;
  int nn = page->HasSelection();

  TR_DEBUG3(OPERATOR_TOOL, BIT_22, 0, "SitesDialogSheet::do_SitesDialogOps(%X,%X) item %d",
			wid, client_data, item_no);

  if (page != NULL)
  {
	SitesDataSource *ds = page->GetDataSource();
	if (ds)
	{
	  // if there are selected cells, then we'll on them.
	  if (nn != SH_NO_SELECTION)
	  {
		page->SelectedCells(select_row, select_col, to_row, to_col);
	  }
	  else
	  {
		// otherwise, we'll just work on the current cell
		page->EntryCell(select_row, select_col);
	  }

	  // convert the spreadsheet range to what sites are to change
	  ev_SiteInfo change_viewable_sites = page->SSToSites(select_row, select_col, to_row, to_col);

	  switch(item_no)
	  {
	  case 0: // "Viewable Operations" title
	  case 1: // SEPARATOR
		break;
	  case 2: // "Set Viewable"
		{
		  ds->SetSites(change_viewable_sites, true);
		}
		break;
	  case 3: // "Unset Viewable"
		{
		  ds->SetSites(change_viewable_sites, false);
		}
		break;
	  case 4: // "Toggle"
		{
		  ds->ToggleSites(change_viewable_sites);
		}
		break;
	  default:
		break;
	  }
	}
	page->Unselect();
  }
}

void SitesDialogSheet::StateChanged()
{
  Reshape(); // This is really only necessary if the number of sites have changed. However, I see no harm in doing it every time.
  RedrawAll();
}

// based on the number of rows we calculated to need in the Reshape, how many rows do we need?
int SitesDialogSheet::getNumberOfRows(int num_cols)
{
  SitesDataSource *ds = GetDataSource();
  if (ds)
  {
	int num_sites = ds->GetNumberSites() > 0 ? ds->GetNumberSites() : MIN_DEFINED_SITES;
	int max_rows = num_sites / num_cols;
	max_rows += (num_sites % num_cols) != 0 ? 1 : 0;
	return max_rows < 1 ? 1 : max_rows;
  }
  return 1;
}

// convert the spreadsheet range into the equivalent sites
ev_SiteInfo SitesDialogSheet::SSToSites(int select_row, int select_col, int to_row, int to_col)
{
  ev_SiteInfo the_sites;

  int end_row = to_row >= 0 ? to_row : select_row;
  int end_col = to_col >= 0 ? to_col : select_col;

  for (int rr = select_row; rr <= end_row; rr++)
  {
	for (int cc = select_col; cc <= end_col; cc++)
	{
	  int site = rr * NCols() + cc + SITE_OFFSET;
	  the_sites.AddSite(site);
	}
  }

  return the_sites;
}

// calculate the size and shape of the dialog's sheet
void SitesDialogSheet::Reshape()
{
  // In this case, the data source isn't changing, the user has
  // resized the window. So, now recalculate where things live.
  // There is no need to know about the scrollbar as that is already
  // taken care of.
  int sheetWidth = 0;
  Widget spreadsheet = GetWidget();
  XtVaGetValues(spreadsheet, XmNwidth, &sheetWidth, NULL);

  if (!XtIsManaged(spreadsheet))
  {
	return;
  }
  SitesDataSource *ds = GetDataSource();
  if (ds)
  {
	// Using the GetLocation, I find that the blank row heading is a non-changing 18 pixels.
	int row_heading_width = 18;
	sheetWidth -= row_heading_width;

	// the +5 per column was determined empirically by watching where the spreadsheet placed
	// each cell. There doesn't seem to be API to get at these values and they are assumed
	// to be left/right margins + grid space.
	int max_cols = sheetWidth / (SITE_COL_WIDTH + 5);
	int num_sites = ds->GetNumberSites() > 0 ? ds->GetNumberSites() : MIN_DEFINED_SITES;

	if (max_cols < 2) // if the user shrinks to 0 we'll crash due to div by 0
	{max_cols = 2;}
	max_cols = num_sites < max_cols ? num_sites : max_cols;

	int max_rows = getNumberOfRows(max_cols);

	SetDimensions(max_rows, max_cols);
	SetColMinWidth(SITE_COL_WIDTH, True);
  }
}

// Selecting a corner should mean Select All
void SitesDialogSheet::SelectCorner(int row, int col)
{
  if (row == 0 && col == 0)
  {
	// we can't really select all cells. So, we're just going to select
	// all of the rows.
	SelectRows(0, NRows());
  }
}

// pop up the sheet's context menu.
void SitesDialogSheet::PostBGMenu(int ss_row, int ss_col, XEvent *event)
{
  if (ss_row > NRows() || ss_col > NCols() || ss_row < -1 || ss_col < -1)
  {
	return;
  }
  if (m_popup_menu == NULL) // build on demand, after sheet widget initialization
  {
	m_popup_menu = createSheetMenu();
  }

  m_popup_menu->popup_menu(0, (XButtonPressedEvent *)event);
}

//******************************************************************************
//******************************************************************************
//
//*****************      S I T E  D I S P L A Y  S E T U P      ****************
//
//******************************************************************************
//******************************************************************************

/// These values were empirically chosen and conform to 30 pixels by SITE_CONTROL_WIDTH pixels
/// powers of 2 to make it easier for the dialog and the summary to be laid out
/// in a matching way.
// 158160 5/12/2015 MEM updated the display struct to have entries for > 255
SiteDisplaySetupStruct SiteSetupTable[] =
{
  /// min, max,  cols, rows,  grid, font
    {    0,  10,    10,    1,    true, true },
    {    11, 16,    8,     2,    true, false },
    {    17, 20,    10,    2,    true, false },
    {    21, 36,    18,    2,    true, false },
    {    37, 40,    20,    2,    true, false },
    {    41, 50,    25,    2,    true, false },
    {    51, 60,    20,    3,    true, false },
    {    61, 75,    25,    3,    true, false },
    {    76, 100,   25,    4,    true, false },
    {    101, 125,  25,    5,    false, false },
    {    126, 150,  25,    6,    false, false },
    {    151, 160,  40,    4,    false, false },
    {    161, 200,  50,    4,    false, false },
    {    201, 250,  50,    5,    false, false },
    {    251, 300,  50,    6,    false, false },

    {    301, 400,  40,    10,   false, false },
    {    401, 450,  50,    9,    false, false },
    {    451, 500,  50,    10,   false, false },
    {    501, 600,  100,    6,   false, false },

    {    601, 900,  100,   9,   false, false },
    {    901, 1000, 100,  10,   false, false },
    {    1001, 1200, 200,  6,   false, false },
};

const int MaxNumberOfSiteSetups = sizeof(SiteSetupTable) / sizeof(SiteDisplaySetupStruct);
static SiteDisplaySetupStruct* GetSiteDisplaySetup(int site)
{
  for (int ii = 0; ii < MaxNumberOfSiteSetups; ii++)
  {
	if (site <= SiteSetupTable[ii]._max)
	{
	  return &SiteSetupTable[ii];
	}
  }
  return NULL;
}


SiteDisplaySetup::SiteDisplaySetup()
{
  setOverride(1); // just start it off
}

// if sites < 8, then we just show that many sites, otherwise, we use the pre-defined
// setups to come up with a pleasing arrangement of columns/rows
void SiteDisplaySetup::setOverride(int max_sites)
{
  _override_setup._min = 0;
  _override_setup._max = max_sites; ///< maximum number of sites this record defines
  _override_setup._num_cols = max_sites; ///< number of columns for this range of sites
  _override_setup._num_rows = 1; ///< number of rows for this range of sites

  _override_setup._uses_grid = true;; ///< let the summary sheet show the grid
  _override_setup._show_font = true;; ///< when cell gets too small, don't show font
}

const SiteDisplaySetupStruct* SiteDisplaySetup::GetSetup(int max_sites)
{
  if (max_sites <= 8)
  {
	setOverride(max_sites);
	return &_override_setup;
  }
  return GetSiteDisplaySetup(max_sites);
}


//******************************************************************************
//******************************************************************************
//
//********************   S I T E S   C E L L   I N F O   ***********************
//
//******************************************************************************
//******************************************************************************
// This class is used to hold the cell contents for the site summary
SiteCellInfo::SiteCellInfo(int site, int state, int row, int col, int row_height, int col_width, int color)
   : _site(site), _state(state), _row(row), _col(col), _row_height(row_height), _col_width(col_width), _color(color)
{
  char buffer[10];
  sprintf(buffer, "%d", _site);
  _site_string = buffer;
}

string SiteCellInfo::GetStateString()
{
  if (_state == GDT_SITE_NOT_DEFINED)
  {
	return "Not Defined";
  }
  else if (_state == GDT_SITE_VIEWABLE)
  {
	return "Viewable";
  }
  else
	return "Not Viewable";
}


void SiteCellInfo::DumpDebug()
{
  string state_string = GetStateString();
  fprintf(stderr, "Site(%d) state(%s) color: %d row: %d col: %d row_height: %d, col_width: %d\n", _site,
		  state_string.c_str(), _color, _row, _col, _row_height, _col_width);
}

//******************************************************************************
//******************************************************************************
//
//********************     S I T E S   S U M M A R Y     ***********************
//
//******************************************************************************
//******************************************************************************

// this is the constructor for the class the deal witht the summary bar. It is an
// observer of the datasource and it draws/manages/contains the drawingwidget and site
// cell cache
SitesSummary::SitesSummary(SiteBarMotif *bar_parent, Widget drawingArea)
   : _bar_parent(bar_parent), _drawingArea(drawingArea), m_sitesHelp(NULL)
{
  ConnectToSource(bar_parent->GetDataSource());

}

evm_multimenu* SitesSummary::createSiteSummaryMenu()
{
  TR_DEBUG1(OPERATOR_TOOL, BIT_22, 0, "SitesSummary::createSiteSummaryMenu() m_popup_menu=%X",
			m_popup_menu);

  evm_multimenu *menu_control = new evm_multimenu(_drawingArea, 1);
  menu_control->set_info_pointer((XtPointer)this);
  menu_control->add_menu(0, "SitesSummaryOperations", (XtCallbackProc)SitesSummary::do_SitesSummaryOps);

  menu_control->add_menu_entry(0, XmTITLE, True, False, -1, 0, "Viewable Operations"); // Operations
  menu_control->add_menu_entry(0, XmSEPARATOR);
  menu_control->add_menu_entry(0, XmPUSHBUTTON, True, True, -1, 0, "Set Viewable");
  menu_control->add_menu_entry(0, XmPUSHBUTTON, True, True, -1, 0, "Unset Viewable");
  menu_control->add_menu_entry(0, XmPUSHBUTTON, True, True, -1, 0, "Toggle");
  return menu_control;
}

void SitesSummary::do_SitesSummaryOps(Widget wid, XtPointer client_data, XmAnyCallbackStruct *)
{
  int item_no = reinterpret_cast<intptr_t>(client_data);
  SitesSummary *page = (SitesSummary *)evm_get_info_pointer(wid);

  TR_DEBUG3(OPERATOR_TOOL, BIT_22, 0, "SitesSummary::do_SitesSummaryOps(%X,%X) item %d",
			wid, client_data, item_no);

  if (page != NULL)
  {
	SitesDataSource *ds = page->GetDataSource();
	if (ds)
	{

	  switch(item_no)
	  {
	  case 0: // "Viewable Operations" title
	  case 1: // SEPARATOR
		break;
	  case 2: // "Set Viewable"
		{
		  ev_SiteInfo change_viewable_sites = ds->GetSelectedSites();
		  ds->SetSites(change_viewable_sites, true);
		}
		break;
	  case 3: // "Unset Viewable"
		{
		  ev_SiteInfo change_viewable_sites = ds->GetViewableSites();
		  ds->SetSites(change_viewable_sites, false);
		}
		break;
	  case 4: // "Toggle"
		{
		  ev_SiteInfo change_viewable_sites = ds->GetViewableSites();
		  ds->ToggleSites(change_viewable_sites);
		}
		break;
	  default:
		break;
	  }
	}
  }
}

// tip needs this to register timer events
Widget SitesSummary::GetMainAppWindow()
{
  return _bar_parent->GetMainAppWindow();
}

// get the color database
SitesGcmColorDatabase* SitesSummary::GetColorDatabase()
{
  return _bar_parent->GetColorDatabase();
}

Gcm* SitesSummary::GetGcm()
{
  return  _bar_parent->GetGcm();
}

void SitesSummary::SetPending(bool pend)
{
  _bar_parent->SetPending(pend);
}
// we can't get the size information until the widgets are realized. This
// call lets us pass that info in and then we go hook up all of the
// callbacks and event handlers
void SitesSummary::Finalize(int height, int width)
{
  m_siteDisplaySetups = new SiteDisplaySetup();

  // save the drawingarea geometry now that it is realized.
  _height = height;
  _width = width;

  // can't build the array until the height and width are known.
  buildArray();

  m_popup_menu = createSiteSummaryMenu();

  XtAddEventHandler(_drawingArea,  ButtonReleaseMask | ButtonPressMask | Button3MotionMask,
					False, (XtEventHandler)SitesSummary::MenuHandler, (XtPointer)this); // XtPointer client_data;

  // attach the event handlers
  XtAddEventHandler(_drawingArea,  ButtonReleaseMask | ButtonPressMask | MotionNotify | Button1MotionMask | EnterWindowMask | LeaveWindowMask | FocusChangeMask,
					False, (XtEventHandler)SitesSummary::SiteSummaryEventHandler, (XtPointer)this); // XtPointer client_data;

  XtAddCallback(_drawingArea, XmNexposeCallback, (XtCallbackProc)SitesSummary::ExposeCallback, (XtPointer)this);

  m_sitesHelp = new SitesSummaryHelp(_drawingArea, this);
}

SitesSummary::~SitesSummary()
{
  _sites.clear();
}
// helper function
void  SitesSummary::popupBackgroundMenu(XButtonPressedEvent *event)
{
  if (m_popup_menu)
  {
	m_popup_menu->popup_menu(0, (XButtonPressedEvent *)event);
  }
}

// popup the sitessummary menu
void SitesSummary::MenuHandler(Widget, XtPointer clientdata, XEvent *event)
{
  SitesSummary *siteSummary = (SitesSummary *)clientdata;
  switch(event->xany.type)
  {
  case ButtonPress:
	if (event->xbutton.button == Button3)
	  siteSummary->popupBackgroundMenu((XButtonPressedEvent *)event);
	break;
  }
}

void SitesSummary::buildArray()
{
  _sites.clear();

  SitesDataSource *ds = GetDataSource();
  int max_sites = GetNumberSites();

  SitesGcmColorDatabase *color_database = GetColorDatabase();
  const SiteDisplaySetupStruct *setup = m_siteDisplaySetups->GetSetup(max_sites);
  if (setup && ds && color_database)
  {
	int site = 1;
	int num_rows = setup->_num_rows;
	int num_cols = setup->_num_cols;

	int row_height = _height / num_rows; // widget height / number of rows
	int col_width = _width / num_cols;

	for (int row = 0; row < num_rows; row++)
	{
	  for (int col = 0; col < num_cols; col++)
	  {
		int state = !ds->SiteIsDefined(site) ? GDT_SITE_NOT_DEFINED : ds->SiteIsViewable(site) ? GDT_SITE_VIEWABLE : GDT_SITE_NOT_VIEWABLE;
		int color_index = ds->GetColorByState(color_database, (SITE_STATE)state);

		SiteCellInfo *si = new SiteCellInfo(site, state, row, col, row_height, col_width, color_index);
		_sites.push_back(si);
		site++;
	  }
	}
  }

}

// converts the x,y mouse coordinates into the corresponding site.
// It returns the site if found. -1 if not.
// the following can be optimized if necessary.this is just a very
// simplistic algorithm intended to get things working.
int SitesSummary::mouseToSite(int x, int y)
{
  int max_cells = _sites.size();

  for (int cell = 0; cell < max_cells; cell++)
  {
	SiteCellInfo *si = _sites[cell];
	if (si)
	{
	  int top = si->GetTop();
	  int left = si->GetLeft();
	  int bottom = si->GetBottom();
	  int right = si->GetRight();

	  if ((x > left && x < right)
		  && (y > top && y < bottom))
	  {
		return si->GetSite();
	  }
	}
  }
  return -1; // not found
}

// when the number of sites gets > 8, the user isn't allowed to directly change
// the state of the site just by clicking on it. Instead, we pop up the SitesDialog
// so they can see what they are clicking on
void SitesSummary::PopIt()
{
  if (_bar_parent)
  {
	// Go ahead and pop up the sites dialog regardless whether they clicked
	// on a site that is not defined.
	_bar_parent->ShowSitesDialog();
  }
}

// releasing the m1 button in drawing area this function decides whether to pop up
// the SitesDialog or to toggle the site's state.
void SitesSummary::ClickIt(XEvent *event)
{
  switch(event->type)
  {
  case ButtonRelease:
	{
	  // the site summary has 2 modes: 1) showing text and clicks on the cells directly toggle
	  // the site's setting. 2) not showing the text means that the clicks just pop up the
	  // sites dialog.

	  if (isSiteTextShown())
	  {
		// convert the where the button was released to the corresponding site
		int site = mouseToSite(event->xbutton.x, event->xbutton.y);
		if (site != -1 && SiteIsDefined(site))
		{
		  SitesDataSource *ds = GetDataSource();
		  ev_SiteInfo changed_sites;
		  changed_sites.AddSite(site);

		  ds->ToggleSites(changed_sites);
		}
	  }
	  else
	  {
		// Go ahead and pop up the sites dialog regardless whether they clicked
		// on a site that is not defined.
		PopIt();
	  }
	}
	break;
  default:
	break;
  }
}

// moving the mouse over the drawing area should display a tool tip showing
// the site number and its state Viewable, Not Viewable, or Not Defined
void SitesSummary::DragIt(XEvent *event, int& currentSite)
{
  switch(event->type)
  {
  case MotionNotify:
	{
	  if (event->xmotion.state & Button1Mask)
	  {
		SetPending(true);
		SitesDataSource *ds = GetDataSource();
		int site = mouseToSite(event->xmotion.x, event->xmotion.y);

		if (ds && site != -1 && site != currentSite)
		{
		  ds->ToggleSite(site);
		  currentSite = site;
		  break;
		}
	  }
	}
	break;
  default:
	break;
  }
}

// moving the mouse over the drawing area should display a tool tip showing
// the site number and its state Viewable, Not Viewable, or Not Defined
string SitesSummary::GetToolTip(XEvent *event)
{
  string toolTip;

  switch(event->type)
  {
  case MotionNotify:
	{
	  SitesDataSource *ds = GetDataSource();
	  int site = mouseToSite(event->xmotion.x, event->xmotion.y);

	  if (site > 0 && site <= _sites.size() && ds)
	  {
		// we have to convert the site, to the site index in order
		// to access the right SiteCellInfo with in the _sites array.
		SiteCellInfo *si = _sites[site - 1];

		char temp[25];
		sprintf(temp, "Site %d\n", site);
		toolTip = temp;
		toolTip += si->GetStateString();
		break;
	  }
	}
	break;
  default:
	break;
  }
  return toolTip;
}

// draw each cell in the sites summary
void SitesSummary::DrawIt()
{
  drawIt();
  drawgrid();
}

// draw the grid
void SitesSummary::drawgrid()
{
  Display *dpy = XtDisplay(_drawingArea);
  Drawable window = XtWindow(_drawingArea);
  XGCValues gcv;
  Pixel wfg = 1, wts = 1;
  GC gcx;

  // for this configuration, should we draw the grid? Go check
  if (!isGridShown())
  {
	return;
  }

  // setup for drawing the grid
  XtVaGetValues(_drawingArea, XmNforeground, &wfg, XmNtopShadowColor, &wts, NULL);
  gcv.foreground = wfg;
  gcx = XCreateGC(dpy, RootWindowOfScreen(XtScreen(_drawingArea)), GCForeground, &gcv);

  int max_sites = GetNumberSites();
  const SiteDisplaySetupStruct *setup = m_siteDisplaySetups->GetSetup(max_sites);

  Gcm *gcm = GetGcm();
  SitesGcmColorDatabase *color_database = GetColorDatabase();
  if (setup && gcm && color_database)
  {
	int num_rows = setup->_num_rows;
	int num_cols = setup->_num_cols;

	int row_height = _height / num_rows; // widget height / number of rows
	int col_width = _width / num_cols;

	XSetLineAttributes(dpy, gcx, 0, LineSolid, CapButt, JoinMiter);
	int color_index = color_database->GetBorderColor();
	XSetForeground(dpy, gcx, gcm->get_color(color_index));

	// draw vertical grid
	for (int col = 1; col < num_cols; col++)
	{
	  int x1 = col * col_width;
	  XDrawLine(dpy, window, gcx, x1, 0, x1, _height);
	}
	// draw horizontal grid
	for (int row = 1; row < num_rows; row++)
	{
	  int y1 = row * row_height;
	  XDrawLine(dpy, window, gcx, 0, y1, _width, y1);
	}
  }
}

// helper function to determine if configuration supports grid
bool SitesSummary::isGridShown()
{
  int max_sites = GetNumberSites();
  const SiteDisplaySetupStruct *setup = m_siteDisplaySetups->GetSetup(max_sites);
  return setup ? setup->_uses_grid : false;
}

// helper function to determine if configuration supports text
bool SitesSummary::isSiteTextShown()
{
  int max_sites = GetNumberSites();
  const SiteDisplaySetupStruct *setup = m_siteDisplaySetups->GetSetup(max_sites);
  return setup ? setup->_show_font : false;
}

// actual drawing routine for background and text
void SitesSummary::drawIt()
{
  Display *dpy = XtDisplay(_drawingArea);
  Drawable window = XtWindow(_drawingArea);
  XGCValues gcv;
  Pixel wfg = 1, wts = 1;

  XtVaGetValues(_drawingArea, XmNforeground, &wfg, XmNtopShadowColor, &wts, NULL);
  gcv.foreground = wfg;
  GC gcx = XCreateGC(dpy, RootWindowOfScreen(XtScreen(_drawingArea)), GCForeground, &gcv);

  int max_sites = GetNumberSites();
  const SiteDisplaySetupStruct *setup = m_siteDisplaySetups->GetSetup(max_sites);

  int max_cells = _sites.size();

  for (int cell = 0; cell < max_cells; cell++)
  {
	SiteCellInfo *si = _sites[cell];
	if (si)
	{
	  int top = si->GetTop();
	  int left = si->GetLeft();
	  int bottom = si->GetBottom();
	  int right = si->GetRight();

	  string site_string = si->GetSiteString();
	  Gcm *gcm = GetGcm();

	  XSetForeground(dpy, gcx, gcm->get_color(si->GetColor()));
	  XFillRectangle(dpy, window, gcx,  left, top, right, bottom);
	  XSetLineAttributes(dpy, gcx, 0, LineSolid, CapButt, JoinMiter);
	  XDrawRectangle(dpy, window, gcx, left, top, right, bottom);

	  // check to see if the current sites setup supports site text visualization
	  if (isSiteTextShown())
	  {
		int margin = 3;
		XSetForeground(dpy, gcx, gcm->get_color(GCM_BLACK));
		XFontStruct *targetFont = gcm->get_font(GCM_FONT_1);

		XSetFont(dpy, gcx, targetFont->fid);
		XDrawString(dpy, window, gcx, left + margin, top + gcm->get_font_height(GCM_FONT_1) + margin,
					site_string.c_str(), site_string.length());
	  }
	}
  }
}

// something changed in the datasource, we better rebuild and redraw the state
void SitesSummary::StateChanged()
{
  buildArray();
  DrawIt();
}

// call back on the drawingarea that calls the site summary's drawing routine
void SitesSummary::ExposeCallback(Widget widget, XtPointer clientdata, XtPointer call)
{
  XmDrawnButtonCallbackStruct *cbs = (XmDrawnButtonCallbackStruct *)call;
  if (cbs && cbs->reason == XmCR_EXPOSE)
  {
	SitesSummary *mycontrol = (SitesSummary *)clientdata;

	// clear what is there so we get a nice clean draw.
	XClearWindow(XtDisplay(widget), XtWindow(widget));

	if (mycontrol)
	{
	  // let the SitesSummary draw it.
	  mycontrol->DrawIt();
	}
  }
}

// event handler on the drawingarea that calls either the button release routine or
// calls the tool tip routine of our sites summary class.
void SitesSummary::SiteSummaryEventHandler(Widget widget, XtPointer clientdata, XEvent *event)
{
  static int currentSite = -1;

  SitesSummary *sitesSummary = (SitesSummary *)clientdata;
  if (sitesSummary == NULL)
  {
	return;
  }

  switch(event->type)
  {

  case ButtonPress:
	if (event->xbutton.button == 1)
	{
	  if (!sitesSummary->IsClickItMode())
	  {
		sitesSummary->PopIt();
		sitesSummary->SetPending(false);// Nothing to do on a button press
	  }
	}
	break;
  case ButtonRelease: // finish it
	if (event->xbutton.button == 1)
	{
	  if (currentSite == -1) // this does the same thing as checking IsPending in the dialog sheet.
	  {
		sitesSummary->ClickIt(event);
	  }
	  currentSite = -1;
	  sitesSummary->SetPending(false);// Nothing to do on a button press
	}
	return;
	break;
	//case EnterNotify:
  case LeaveNotify:
  case FocusIn:
  case FocusOut:
	// end dragging
	currentSite = -1;
	sitesSummary->SetPending(false);// Nothing to do on a button press
	break;
  case MotionNotify:   // move it -tool tip is handled by a different event handler
	sitesSummary->DragIt(event, currentSite);
	break;
  default:
	break;
  }
}

//******************************************************************************
//******************************************************************************
//
//*********************    S I T E  B A R   M O T I F    ***********************
//
//******************************************************************************
//******************************************************************************
// this is the main class for the motif site control

SiteBarMotif::SiteBarMotif(Widget parent, Widget mainwindow,
						   SitesGcmColorDatabase *color_database,
						   SitesDataSource *dataSource)
   : _parent(parent), _mainAppWindow(mainwindow), m_color_database(color_database), _sites_button(NULL),
	 _summary_drawingArea(NULL), _same_indicator(NULL), m_sites_dialog(NULL), m_sites_summary(NULL),
	 m_sites_indicator(NULL), m_data_source(dataSource), _pending(false)
{
  m_toggleFont = XLoadQueryFont(XtDisplay(parent), "variable");
  if (m_toggleFont)
  {
	m_toggleFontList = XmFontListCreate(m_toggleFont, XmSTRING_DEFAULT_CHARSET);
  }

  // add the next button
  _sites_button = add_button(_parent, "Sites:");
  if (_sites_button)
  {
	XtManageChild(_sites_button);
  }

  int num_args = 0;
  Arg wargs[24];

  XtSetArg(wargs[num_args], XmNleftAttachment, XmATTACH_WIDGET);  num_args++;
  XtSetArg(wargs[num_args], XmNleftWidget, _sites_button);  num_args++;
  XtSetArg(wargs[num_args], XmNleftOffset, 2);  num_args++;
  XtSetArg(wargs[num_args], XmNrightAttachment, XmATTACH_NONE);  num_args++;
  XtSetArg(wargs[num_args], XmNtopAttachment, XmATTACH_FORM);  num_args++;
  XtSetArg(wargs[num_args], XmNbottomAttachment, XmATTACH_FORM);  num_args++;
  XtSetArg(wargs[num_args], XmNrecomputeSize, True);  num_args++;
  XtSetArg(wargs[num_args], XmNuserData, this);  num_args++;
  XtSetArg(wargs[num_args], XmNtraversalOn, False);  num_args++;
  XtSetArg(wargs[num_args], XmNmarginWidth, 2);  num_args++;
  XtSetArg(wargs[num_args], XmNwidth, 320);  num_args++;

  _summary_drawingArea = XmCreateDrawingArea(_parent, (char *)"SummaryDrawingArea", wargs, num_args);
  XtManageChild(_summary_drawingArea);

  m_sites_summary = new SitesSummary(this, _summary_drawingArea);

  num_args = 0;

  XtSetArg(wargs[num_args], XmNleftAttachment, XmATTACH_WIDGET);  num_args++;
  XtSetArg(wargs[num_args], XmNleftWidget, _summary_drawingArea);  num_args++;
  XtSetArg(wargs[num_args], XmNleftOffset, 1);  num_args++;
  XtSetArg(wargs[num_args], XmNrightAttachment, XmATTACH_NONE);  num_args++;
  XtSetArg(wargs[num_args], XmNtopAttachment, XmATTACH_FORM);  num_args++;
  XtSetArg(wargs[num_args], XmNbottomAttachment, XmATTACH_FORM);  num_args++;
  XtSetArg(wargs[num_args], XmNrecomputeSize, True);  num_args++;
  XtSetArg(wargs[num_args], XmNuserData, this);  num_args++;
  XtSetArg(wargs[num_args], XmNtraversalOn, False);  num_args++;
  XtSetArg(wargs[num_args], XmNmarginWidth, 2);  num_args++;
  XtSetArg(wargs[num_args], XmNwidth, 16);  num_args++;

  _same_indicator = XmCreateDrawingArea(_parent, (char *)"SitesIndicatorDrawingArea", wargs, num_args);
  XtManageChild(_same_indicator);

  m_sites_indicator = new SitesIndicator(this, _same_indicator);
}

void SiteBarMotif::ShowWatchCursor()
{
  if (m_sites_dialog)
  {
	m_sites_dialog->ShowWatchCursor(true);
  }
}

void SiteBarMotif::ResetCursor()
{
  if (m_sites_dialog)
  {
	m_sites_dialog->ShowWatchCursor(false);
  }
}

// because we put the SiteBarMotif in a toolbar, we have to wait until
// the toolbar is realized, managed, and maximized before finalizing the
// SiteBarMotif
void SiteBarMotif::Finalize()
{
  int height = 0;
  int width = 0;

  // getting the height of where the site summary drawing area is installed.
  // for exampele, in GDT it is the toolbar.
  XtVaGetValues(_parent, XmNheight, &height, NULL);

  // we can get the width of the summary drawing area directly.
  XtVaGetValues(_summary_drawingArea, XmNwidth, &width, NULL);

  m_sites_summary->Finalize(height, width);

  int indicator_width = 0;
  XtVaGetValues(_same_indicator, XmNwidth, &indicator_width, NULL);
  m_sites_indicator->Finalize(height, indicator_width);
}

// helper function to create sites dialog
SitesDialog* SiteBarMotif::create_sites_dialog()
{
  if (m_sites_dialog == NULL)
  {
	m_sites_dialog = new SitesDialog(_parent, this);
  }

  return m_sites_dialog;
}
// helper funcion to show the SitesDialog
void SiteBarMotif::ShowSitesDialog()
{
  if (m_sites_dialog == NULL)
  {
	m_sites_dialog = create_sites_dialog();
  }

  if (m_sites_dialog)
  {
	m_sites_dialog->Show();
  }
}
// easy check to see if a site is shown
bool SiteBarMotif::IsShown(int site)
{
  if (m_data_source)
  {
	return m_data_source->SiteIsViewable(site);
  }
  return false;
}
// helper function to get the Gcm out of the color database
Gcm* SiteBarMotif::GetGcm()
{
  return  (m_color_database) ? m_color_database->GetGcm() : NULL;
}

// call back attached to the Sites: button to pop up the SitesDialog
void SiteBarMotif::ShowSitesDialogCB(Widget wid, XtPointer call_data, XtPointer  cbs)
{
  int dir = reinterpret_cast<intptr_t>(call_data);
  if (wid)
  {
	SiteBarMotif *siteBar = NULL;
	XtVaGetValues(wid, XmNuserData, (XtPointer) & siteBar, NULL);
	if (siteBar)
	{
	  siteBar->ShowSitesDialog();
	}
  }
}

// helper function so that we can dip into the target widget's children.
static Widget GetLeftChild(Widget container)
{
  if (container)
  {
	Widget *childern = NULL;
	int nn = 0, number = 0;
	XtVaGetValues(container, XmNchildren, &childern, XmNnumChildren, &number, NULL);

	if (!childern)
	  return NULL;

	return childern[number - 1]; // get the last child
  }
  return NULL;
}

namespace
{
//Translations for new style toolbar buttons (and toggles).
// add Arm() to EnterWindow and Disarm() to LeaveWindow if you
// want the selection to follow the cursor.
static String butt_trans =
   (String)"#override \n\
<EnterWindow>: CustomShadows(on) \n\
<LeaveWindow>: CustomShadows(off)";
}
void mapAC(Widget w, XEvent *, String *, Cardinal *);

// helper function to create the button
Widget SiteBarMotif::add_button(Widget tb, const char *name)
{
  if (tb == NULL)
  {return NULL;}
  Arg wargs[24];
  int num_args = 0;

  Widget lefty = GetLeftChild(tb);
  if (lefty != NULL)
  {
	XtSetArg(wargs[num_args], XmNleftAttachment, XmATTACH_WIDGET);  num_args++;
	XtSetArg(wargs[num_args], XmNleftWidget, lefty);  num_args++;
	XtSetArg(wargs[num_args], XmNleftOffset, 3);  num_args++;
  }
  else
  {
	XtSetArg(wargs[num_args], XmNleftAttachment, XmATTACH_FORM);  num_args++;
  }

  XtSetArg(wargs[num_args], XmNrightAttachment, XmATTACH_NONE);  num_args++;
  XtSetArg(wargs[num_args], XmNtopAttachment, XmATTACH_FORM);  num_args++;
  XtSetArg(wargs[num_args], XmNbottomAttachment, XmATTACH_FORM);  num_args++;
  XtSetArg(wargs[num_args], XmNrecomputeSize, True); num_args++;
  XtSetArg(wargs[num_args], XmNuserData, this); num_args++;
  XtSetArg(wargs[num_args], XmNtraversalOn, False); num_args++; // make it ignored for cut/copy/paste
  Widget entry = XmCreatePushButton(tb, (char *)name, wargs, num_args);

  XtOverrideTranslations(entry, XtParseTranslationTable(butt_trans));
  XtAddCallback(entry, XmNactivateCallback, (XtCallbackProc)SiteBarMotif::ShowSitesDialogCB, (XtPointer)this);

  mapAC(entry, NULL, NULL, NULL);  // frickin thing wont do it automatically!!!

  return (entry);
}

//******************************************************************************
//******************************************************************************
//
//*******************   S I T E S   S U M M A R Y  H E L P  ********************
//
//******************************************************************************
//******************************************************************************

XtIntervalId SitesShowTimerdb = 0; // the delay timer
XtIntervalId SitesHideTimerdb = 0; // the duration timer

SitesSummaryHelp::SitesSummaryHelp(Widget w, SitesSummary *sites_summary, int delay, int duration)
   :  currentWid(w), pop_delay(delay), _sites_summary(sites_summary), tipLabel(NULL), pop_duration(duration)
{
  // for this purpose, creating an instance of this class is like
  // calling add_help on the fast_help class. However, here we
  // attach a motion event handler in addition to enter and leave,
  // to trigger our tool tip attach the event handlers

  if (currentWid)
  {
	XtAddEventHandler(currentWid,  MotionNotify | PointerMotionMask | EnterWindowMask | LeaveWindowMask | FocusChangeMask,
					  False, (XtEventHandler)SitesSummaryHelp::StartSiteToolTip, (XtPointer)this); // XtPointer client_data;

	Cardinal ac = 0;
	Arg      args[20];

	// create a transient window contain a label
	ac = 0;
	XtSetArg(args[ac], XmNmwmDecorations, 0); ac++;
	XtSetArg(args[ac], XmNsaveUnder, True); ac++;
	XtSetArg(args[ac], XmNinput, False); ac++;
	XtSetArg(args[ac], XmNallowShellResize, True); ac++;

	popUpShell = XtCreatePopupShell("popupShell",
									transientShellWidgetClass,
									currentWid,
									args, ac);

	ac = 0;
	XtSetArg(args[ac], XmNtraversalOn, False); ac++;
	XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
	Widget popUpForm = XtCreateManagedWidget("popUpForm",
											 xmFormWidgetClass,
											 popUpShell,
											 args, ac);

	XColor colorDef, exact;
	XAllocNamedColor(XtDisplay(w),
					 DefaultColormapOfScreen(XtScreen(currentWid)),
					 "Light Yellow", &colorDef, &exact);

	ac = 0;
	XtSetArg(args[ac], XmNbackground, colorDef.pixel); ac++;
	XtSetArg(args[ac], XmNresizeWidth, True); ac++;
	XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
	XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
	XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
	XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;

	tipLabel = XtCreateManagedWidget("tipLabel",
									 xmLabelWidgetClass,
									 popUpForm,
									 args, ac);
  }
}

// wrapper to take pop down the tool tip pop up shell
void resetSitesPopup(SitesSummaryHelp *sitesHelp)
{
  if (sitesHelp)
  {
	Widget pu = sitesHelp->get_popup_shell();
	if (pu)
	{
	  XtPopdown(pu);
	}
  }
}

// the tool tip duration timer was triggered. Close down
// the pop-up
void SitesTimedHideHelp(XtPointer cdata, XtIntervalId *)
{
  SitesSummaryHelp *sitesHelp = (SitesSummaryHelp *)cdata;
  resetSitesPopup(sitesHelp);
  SitesHideTimerdb = 0; // tell the timer were done
}

// the tool tip delay timer was triggered. Show the tool
// tip popup
void SitesTimedShowHelp(XtPointer cdata, XtIntervalId *)
{
  SitesShowTimerdb = 0; // tell the timer we're done
  SitesSummaryHelp *sitesHelp = (SitesSummaryHelp *)cdata;
  if (sitesHelp == NULL)
  {
	return;
  }
  Widget widget = sitesHelp->get_current_widget();
  if (widget == NULL)
  {
	return;
  }
  // sanity check to make sure there is a loaded string.
  string tooltip = sitesHelp->GetCurrentTipString();
  if (!tooltip.empty() && XtIsManaged(widget))
  {
	// popup the tool tip
	Widget pu = sitesHelp->get_popup_shell();
	if (pu)
	{
	  XtPopup(pu, XtGrabNone);

	  // what ever duration that we've set in the constructor, is used
	  // to set this duration time out.
	  int duration = sitesHelp->get_help_duration();
	  if (SitesHideTimerdb > 0)
		XtRemoveTimeOut(SitesHideTimerdb);
	  Widget mainappwindow = sitesHelp->GetMainAppWindow();
	  SitesHideTimerdb = XtAppAddTimeOut(XtWidgetToApplicationContext(mainappwindow),
										 duration,
										 (XtTimerCallbackProc)SitesTimedHideHelp,
										 sitesHelp);
	}
  }
}

// event handler on the drawingarea that calls the tool tip routine of our sites summary class.
void SitesSummaryHelp::StartSiteToolTip(Widget widget, XtPointer clientdata, XEvent *event)
{
  SitesSummaryHelp *sitesHelp = (SitesSummaryHelp *)clientdata;
  if (sitesHelp && event && widget)
  {
	switch(event->type)
	{
	case EnterNotify:
	  // entering or leaving, the previous display is history
	  if (SitesHideTimerdb > 0)
		XtRemoveTimeOut(SitesHideTimerdb);
	  SitesHideTimerdb = 0; // tell the timer we're done

	  // take down the popup if it's up
	  resetSitesPopup(sitesHelp);
	  break;

	case LeaveNotify:
	case FocusIn:
	case FocusOut:
	  // turn off both timers if we've changed focus or are leaving

	  if (SitesShowTimerdb > 0)
		XtRemoveTimeOut(SitesShowTimerdb);
	  SitesShowTimerdb = 0; // tell the timer were done

	  // entering or leaving, the previous display is history
	  if (SitesHideTimerdb > 0)
		XtRemoveTimeOut(SitesHideTimerdb);
	  SitesHideTimerdb = 0; // tell the timer we're done

	  // take down the popup if it's up
	  resetSitesPopup(sitesHelp);
	  return;
	  break;

	case MotionNotify:
	  // if the button is pressed, then we're dragging so, stop the
	  // tool tip display
	  if (event->xmotion.state & (Button1Mask || Button3Mask))
	  {
		if (SitesShowTimerdb > 0)
		  XtRemoveTimeOut(SitesShowTimerdb);
		SitesShowTimerdb = 0; // tell the timer were done

		// entering or leaving, the previous display is history
		if (SitesHideTimerdb > 0)
		  XtRemoveTimeOut(SitesHideTimerdb);
		SitesHideTimerdb = 0; // tell the timer we're done

		// take down the popup if it's up
		resetSitesPopup(sitesHelp);
		return;
	  }
	  break;
	}

	// we need to update the popup and set the delay time out
	SitesSummary *sitesSummary = sitesHelp->GetSitesSummary();
	if (sitesSummary != NULL)
	{
	  // determines the tool tip from the contents of the event.
	  // based on where the mouse is, we determine what site is
	  // under the mouse.
	  string tooltip = sitesSummary->GetToolTip(event);
	  if (!tooltip.empty())
	  {
		sitesHelp->set_popup(tooltip.c_str());
		Widget pu = sitesHelp->get_popup_shell();

		if ((event->type == EnterNotify || event->type == MotionNotify) && pu)
		{
		  Widget mainappwindow = sitesHelp->GetMainAppWindow();
		  Window focus_return;
		  int revert_to_return;
		  XGetInputFocus(XtDisplay(mainappwindow), &focus_return, &revert_to_return);

		  if (focus_return !=  XtWindow(XtParent(mainappwindow)))
		  {
			return;
		  }
		  const char *str = tooltip.c_str();
		  if (str && *str && SitesShowTimerdb == 0)
		  {
			int duration = sitesHelp->get_popup_delay();
			SitesShowTimerdb = XtAppAddTimeOut(XtWidgetToApplicationContext(mainappwindow),
											   duration,
											   (XtTimerCallbackProc)SitesTimedShowHelp,
											   sitesHelp);
		  }
		}
	  }
	}
  }
}

// tip needs this to register timer events and need the
// mainwindow
Widget SitesSummaryHelp::GetMainAppWindow()
{
  return _sites_summary->GetMainAppWindow();
}

// get the color database
SitesGcmColorDatabase* SitesSummaryHelp::GetColorDatabase()
{
  return _sites_summary->GetColorDatabase();
}
// get the gcm
Gcm* SitesSummaryHelp::GetGcm()
{
  return  _sites_summary->GetGcm();
}

// helper function to dip into the popup and pull out the
// currently loaded tool tip.
string SitesSummaryHelp::GetCurrentTipString()
{
  string tipString;
  if (tipLabel)
  {
	XmString tip;
	XtVaGetValues(tipLabel, XmNlabelString, &tip, NULL);

	char *tipChar = NULL;

	if (XmStringGetLtoR(tip, XmSTRING_DEFAULT_CHARSET, &tipChar))
	{
	  tipString = tipChar;
	  XtFree(tipChar);
	}
	XmStringFree(tip);
  }
  return tipString;
}

// load the string into the popup
void SitesSummaryHelp::set_popup(const char *message)
{
  if (tipLabel && message && *message)
  {
	static XmFontList font_list = NULL;

	XmString tip = XmStringCreateLtoR((char *)message, XmSTRING_DEFAULT_CHARSET);

	if (font_list == NULL)
	{
	  XtVaGetValues(tipLabel, XmNfontList, &font_list, NULL);
	}

	Dimension str_height = 0, str_width = 0;
	XmStringExtent(font_list, tip, &str_width, &str_height);

	XtVaSetValues(tipLabel, XmNlabelString, tip,
				  XmNalignment, XmALIGNMENT_BEGINNING,
				  XmNwidth, str_width + 6,
				  XmNheight, str_height + 4,
				  NULL);

	XmStringFree(tip);

	if (currentWid)
	{
	  // Get the pointer position (x, y)
	  Window root, child;
	  int root_x, root_y, widX, widY;
	  unsigned int mask;
	  Position wid_width = 0, wid_height = 0, global_x = 0, global_y = 0;

	  XtVaGetValues(currentWid, XmNwidth, &wid_width,
					XmNheight, &wid_height, NULL);
	  // offset from the widget itself... doesn't work well for large widgets.
	  // so determine if we're at a large widget.... sort of arbitrary
	  if (wid_width < 100 && wid_height < 10)
	  {
		XtTranslateCoords(currentWid, wid_width / 2, wid_height + 2,
						  &global_x, &global_y);
		XtVaSetValues(popUpShell, XmNx, global_x, XmNy, global_y, NULL);
	  }
	  else
	  {
		XQueryPointer(XtDisplay(currentWid), XtWindow(currentWid), &root, &child,
					  &root_x, &root_y, &widX, &widY, &mask);
		XtVaSetValues(popUpShell, XmNx, root_x + 8, XmNy, root_y + 5, NULL);
	  }
	}
  }
}

//******************************************************************************
//******************************************************************************
//
//*********************   S I T E S   I N D I C A T O R  ***********************
//
//******************************************************************************
//******************************************************************************

// this is the constructor for the class the deal witt the sites indicator. It is an
// observer of the datasource and it draws/manages/contains the drawingwidget
SitesIndicator::SitesIndicator(SiteBarMotif *bar_parent, Widget drawingArea)
   : _bar_parent(bar_parent), _drawingArea(drawingArea)
{
  ConnectToSource(bar_parent->GetDataSource());
}
// tip needs this to register timer events
Widget SitesIndicator::GetMainAppWindow()
{
  return _bar_parent->GetMainAppWindow();
}

// get the color database
SitesGcmColorDatabase* SitesIndicator::GetColorDatabase()
{
  return _bar_parent->GetColorDatabase();
}
Gcm* SitesIndicator::GetGcm()
{
  return  _bar_parent->GetGcm();
}

void SitesIndicator::Finalize(int height, int width)
{
  // save the drawingarea geometry now that it is realized.
  _height = height;
  _width = width;

  // attach the event handlers
  XtAddCallback(_drawingArea, XmNexposeCallback,
				(XtCallbackProc)SitesIndicator::ExposeCallback, (XtPointer)this);
}

SitesIndicator::~SitesIndicator()
{
}

void SitesIndicator::StateChanged()
{
  drawIt();
}

int SitesIndicator::getColorIndex()
{
  SitesDataSource *ds = GetDataSource();
  SitesGcmColorDatabase *color_database = GetColorDatabase();

  if (ds && color_database)
  {
	int compare_result = ds->CompareSites();
	return ds->GetIndicatorColor(color_database, compare_result);
  }
  return 0;
}
void SitesIndicator::drawIt()
{
  Display *dpy = XtDisplay(_drawingArea);
  Drawable window = XtWindow(_drawingArea);
  XGCValues gcv;
  Pixel wfg = 1, wts = 1;

  XtVaGetValues(_drawingArea, XmNforeground, &wfg, XmNtopShadowColor, &wts, NULL);
  gcv.foreground = wfg;
  GC gcx = XCreateGC(dpy, RootWindowOfScreen(XtScreen(_drawingArea)), GCForeground, &gcv);

  int color_index = getColorIndex();
  Gcm *gcm = GetGcm();

  XSetForeground(dpy, gcx, gcm->get_color(color_index));
  XFillRectangle(dpy, window, gcx,  0, 0, _width, _height);
  XSetLineAttributes(dpy, gcx, 0, LineSolid, CapButt, JoinMiter);
  XDrawRectangle(dpy, window, gcx, 0, 0, _width, _height);
}

// call back on the drawingarea that calls the site summary's drawing routine
void SitesIndicator::ExposeCallback(Widget widget, XtPointer clientdata, XtPointer call)
{
  XmDrawnButtonCallbackStruct *cbs = (XmDrawnButtonCallbackStruct *)call;
  if (cbs && cbs->reason == XmCR_EXPOSE)
  {
	SitesIndicator *mycontrol = (SitesIndicator *)clientdata;

	// clear what is there so we get a nice clean draw.
	XClearWindow(XtDisplay(widget), XtWindow(widget));

	if (mycontrol)
	{
	  // let the SitesIndicator draw it.
	  mycontrol->drawIt();
	}
  }
}

