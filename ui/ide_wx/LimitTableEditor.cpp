/////////////////////////////////////////////////////////////////////////////      
// Name:       LimitTbleEditor.cpp
// Purpose:     LimitTable editor
// Author:      Mahesh Seetharaman
// Licence:	  LTX-Credence Propretiory Licence 
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef TESTEDITOR_H
#include "TestEditor.h"
#endif
#ifndef BINEDITOR_H
#include "BinEditor.h"
#endif
#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif
#include <wx/event.h> 

#include <wx/sheet/sheetspt.h>
#include <wx/sheet/sheetatr.h>
#include <wx/toolbar.h>
#include <wx/choicdlg.h>
#include <wx/clipbrd.h>
#include <wx/tokenzr.h>
#include <wx/statline.h>
#include <wx/html/htmlwin.h>
#include <EVSODescription.hxx>
#include <UTL_BaseMid.h>
#include <wx/gdicmn.h>

#ifndef MULTILINETEXTDIALOG_H
#include <MultilineTextDialog.h>
#endif

#include <FindHelper.h>//AA.


#include <wx/dataobj.h>

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
#include <wx/dynarray.h>
#include "LimitTableEditor.h"

#include "4gl/privacy_wrappers/Wrap_UTL_LimitStruct.h"

const wxString constLT_EXPORT_FILE_EXT = ".csv";
static const int TIPS_TIMER_TICKS = 5000; // minimum find wait time in ms
static const wxString constNoCSV = "<No external csv linked>";
static bool bReloading  = false; 	// use this to avoid updates to the screen until the reload is finished
									// this has to be global static at the file level because the udpates (doc Clientmessag) are filtered basd on whether
									// the User has pressed the Relod button or not (window button)
WX_DEFINE_OBJARRAY(LTDisplayGroupArray);

IMPLEMENT_DYNAMIC_CLASS(LimitTableDocument, ewDocument)
extern int resultToColor( const char *cell_value, const char *cell_expr ) ;

int getMarkerEdges(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  int marker_flags = 0;
  if(cellAttr & UTL_ToolCellInfo::HAS_BOTTOM_EDGE)
  {
    marker_flags |= WX_MK2_BOTBAR;
  }
  if(cellAttr & UTL_ToolCellInfo::HAS_TOP_EDGE)
  {
    marker_flags |= WX_MK2_TOPBAR;
  }
  if(cellAttr & UTL_ToolCellInfo::HAS_LEFT_EDGE)
  {
    marker_flags |= WX_MK2_LCHBAR;
  }
  if(cellAttr & UTL_ToolCellInfo::HAS_RIGHT_EDGE)
  {
    marker_flags |= WX_MK2_RCHBAR;
  }
  return(marker_flags);
}
void LimitTableWindow::IgnoreRightClick(wxMouseEvent& event)
{
  if(event.ButtonDown(wxMOUSE_BTN_RIGHT))
  {
    event.Skip(false);
    event.StopPropagation();
  }
}

// temporarily turning off the default context menu since this behavior is not yet defined.
void LimitTableWindow::disableRightClick(wxWindow * control)
{
  if(control)
  {
    control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler(LimitTableWindow::IgnoreRightClick), NULL,this);
  }
}
LimitTableDocument::LimitTableDocument():
    m_defaultsView (NULL)
, has_qa(false)
, has_skipping(false)
, has_sampling(false)
, m_lim_table_obj(NULL)
, m_table(NULL)
, m_defaultsTable(NULL)
{
	IdeConfigAccess * access = NULL;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if(frame)
	{
		access = frame->GetConfigAccess();
	}
	m_table = new LimitSheetTable(this, access);
}
LimitTableDocument::~LimitTableDocument()
{
}

void LimitTableDocument::UpdateRow (ewView *sender, wxObject *hint, int grp, int row)
{
	if(grp < 0)
	{
		// defaults are being updated
		if(m_defaultsView != NULL)
		{
			m_defaultsView->OnUpdate(sender,hint);
			return;
		}
		
	}
	if (m_lim_table_obj == NULL) {
		return; // bad ptr
	}
	int numCols = m_lim_table_obj->GetMaxNumCellCols();
	for (int col = 0; col < numCols; col ++) 
	{
		UpdateCell (sender, hint, grp, row, col);
	}
}
/**
 * UpdateState updates the state of the target group. It does
 * NOT change the state.
 * 
 * @param state 0=close, 1=open
 * @param grp
 */
void LimitTableDocument::UpdateState (int state, int grp)
{
  LimitSheetTable* ltxTable = GetLimitSheetTable();
  if(ltxTable == NULL){
    return;
  }

  LimitTableSheet *sheet = (LimitTableSheet *)(ltxTable->GetView());
  if (sheet)sheet->UpdateState(state, grp);
}

bool LimitTableDocument::SelectCell (wxString str)
{
    long testnumber = -1;
    LimitSheetTable* lt_table = GetLimitSheetTable();
    if(lt_table == NULL){
       return false;
    }

    LimitTableSheet *sheet = (LimitTableSheet *)(lt_table->GetView());
    if(sheet)
    {
      wxSheetCoords coords = wxNullSheetCoords;
      if(str.substr(0,1) == wxString("@"))
      {
        str = str.SubString(1,str.Length()); // trim the leading '@'
        str.ToLong(&testnumber);
        coords = GetLimitByTestNumber(str);
        sheet->AdjustRightMouseSelection(coords);
        //strMode = "Test Number:";
      }
      else
      {
        coords = GetLimitByName(str);
        sheet->AdjustRightMouseSelection(coords);
        //strMode = Name
      }

      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

      // because of the lazy fill, the cell may not be there yet, so try using the object itself. 
      if(((coords == wxNullSheetCoords)||(coords == InvalidLTCoords)) && m_lim_table_obj && tryShmLock)
      {
         LimitTableSheetAdapter * adapter = lt_table->GetLimitTableSheetAdapter();
         int groupIdx = -1;
         int row = -1;
         if(testnumber > -1)
         {
           m_lim_table_obj->GetCellRow((int)testnumber, groupIdx, row);
         }
         else if(!str.IsEmpty())
         {
           m_lim_table_obj->GetCellRow(str.c_str(), groupIdx, row);
         }
         if(adapter && groupIdx != -1 && row != -1)
         {
           LTLandmarks * landmarks = adapter->GetLandmarks();
           if(landmarks)
           {
             if(!m_lim_table_obj->IsOpen(groupIdx))
             {
               m_lim_table_obj->Open(groupIdx);
               UpdateState(1, groupIdx);
             }

             int ss_row = -1;
             if(landmarks->CacheCoordsToSSCoords(groupIdx, row, ss_row))
             {
               coords.Set(ss_row, 0);
               sheet->AdjustRightMouseSelection(coords);
             }
           }
         }
      }
      if((coords == wxNullSheetCoords)||(coords == InvalidLTCoords))
      {
        wxString strNotFound = "Item (" + str +") ";
        wxMessageBox (strNotFound + wxString("not found in Active Limit Table"));
        return false;
      }
    }
    return true;
}

void LimitTableDocument::UpdateCell (ewView *sender, wxObject *hint, int grp, int row, int col)
{

	// VALUE_CHANGED provides us with Group, Row, 
	// we update each cell in the row,
	// 1. Extract the coords from Grp/Row/Cell combo to 
	//    a. CacheCell index (cache_row, cache_col)
	// 	  b. Absolute Row/col index (ssAbsRowNum)

	int cache_row = -1;
	int cache_col = -1;
	// CacheCellWx *cell = makeCacheCell (grp, row, col, grp, ssAbsRowNum);
	// cacheTable->SetCell(cell, cache_row, cache_col);
	LimitSheetTable *lt_table = GetLimitSheetTable();
	CacheTableWx * cacheTable = lt_table->GetCacheTablePtr();
	if (lt_table == NULL) {
		return;
	}

	int ssAbsRowNum = lt_table->ObjRowToSS(grp, row);
	CacheCellWx *cell = lt_table->makeCacheCell(grp, row, col, ssAbsRowNum);//, flownode);
//	cacheTable->SetCell(cell, cache_row, cache_col);
	cacheTable->SetCell(cell, row, col);

#if 0
//  	int ssAbsRowNum = -1; // get absolute Row Number
// // 	CacheCellWx *cell = makeCacheCell(grp, row, col, grp,ssAbsRowNum);//, flownode);
// // 	cacheTable->SetCell(cell, cache_row, cache_col);

// 	CacheTableWx * cacheTable = lt_table->GetCacheTablePtr();
// 	if (cacheTable == NULL)
// 		return;
// 	CacheCellWx *cell = lt_table->makeCacheCell(grp, row, col, grp, ssAbsRowNum);
// 	cacheTable->SetCell(cell, cache_row, cache_col);
// 	m_table->UpdateSheetRowsCols(wxSHEET_UpdateAll);
// 
// 

	 
  

  if( !m_table ) return(false);

  LimitTableSheetAdapter * adapter = m_table->GetLimitTableSheetAdapter();
  CacheTableWx * cacheTable = m_table->GetCacheTablePtr();
#endif
}

void LimitTableDocument::UpdateAllViews(ewView *sender, wxObject *hint)
{
	if (m_defaultsView != NULL)
		m_defaultsView->OnUpdate(sender,hint);

	if(bReloading == true)
		return;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(tryShmLock ) // is the semaphore avaliable?
	{
        ewDocument::UpdateAllViews(sender, hint);
		if (m_defaultsView != NULL)
			m_defaultsView->OnUpdate(sender,hint);
	}
}
void LimitTableDocument::DeleteDefaultsView() 
{// defaults																					// 
	if(m_defaultsView)
		delete m_defaultsView;
	m_defaultsView = NULL; 
}	

bool LimitTableDocument::OnSaveDocument(const wxString& filename)
{
	return(true);
}

bool LimitTableDocument::RefreshContext(const wxString& filename)
{
  if( !UnisonCanAccessSharedMemory())
	{
    return(false);
	}

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(tryShmLock ) // is the semaphore avaliable?
	{
		PrivacyWrapper<UTL_LimitTable> xLT = NULL;
		xLT = (UTL_LimitTable*) TR_FindSymbol ( filename.c_str() );
		
		if( xLT == NULL )	 // if it still fails, return false
		{
			SetFilename( "", true); //???copied from TestEditor and left in during editing
			return(false);
		}
		m_lim_table_obj = xLT;
		SetObject (m_lim_table_obj);
		SetFilename (filename, true);
		xLT->Register();

		UpdateAllViews();
		return(true);

	}
  return(false);
}
bool LimitTableDocument::OnOpenDocument(const wxString& filename)
{
	 // RefreshContext checks for shmem
  bool success = RefreshContext(filename);
  //UpdateGlobalResultDisplay(); 
  return(success);
}
bool LimitTableDocument::IsModified(void) const
{
	return false;
}
/** You may need to override this if your document view maintains its
		own record of being modified (for example if using wxTextWindow to
		view and edit the document).
		@param mod  Call with true to mark the document as modified
		since the last save, false otherwise. 
*/
void LimitTableDocument::Modify(bool mod)
{
	ewDocument::Modify(mod);

}


PrivacyWrapper<UTL_LimitTable> LimitTableDocument::GetObject()
{
	return m_lim_table_obj;
}
int LimitTableDocument::SetObject( PrivacyWrapper<UTL_LimitTable> limTab)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	if(UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
  if(m_lim_table_obj != NULL && m_lim_table_obj != limTab && WindowID != 0 && m_lim_table_obj->AmIRegistered())
  {
    m_lim_table_obj->UnRegister(WindowID);
  }

  m_lim_table_obj = limTab;
  m_table->SetObject( limTab );
 
  RegisterObjects();
  }
  return 0;
}
bool LimitTableDocument::OnNewDocument()
{
	if( !UnisonCanAccessSharedMemory() )
	{
    return(false);
	}
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	// fix the tab, both the filename and (document)title are valid
	if(tryShmLock ) // is the semaphore avaliable?
	{
		if(GetFirstView())
			((LimitTableView*)GetFirstView())->ChangeAuiTitle ( GetFilename() ); // dynamic_cast<LimitTableView>??

    EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// MEM 146032 04-15-2013
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
    XFlush(DisplayP);// MEM 146032 04-15-2013

		PrivacyWrapper<UTL_LimitTable> limTab= (UTL_LimitTable *)new(BASE_SHMINFO) UTL_LimitTable ( GetFilename().c_str() ); 
	
    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
     EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
     XFlush(DisplayP);    
	
		// add some blocks ???
		if(limTab)
		{
// 			int grpId = limTab->AppendGroup("Group 1");
// 			limTab->AddLimit(grpId);

			// 	if it loaded, continue.
			SetObject( limTab );
			
		}
		return(true);
  }
  return(false);
}
void LimitTableDocument::DebugDump ()
{
}


// default for handling a client message is to do nothing and return false
bool LimitTableDocument::OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
                                          int16 message3, int16 message4, int16 message5 )
{
  static int mypid = getpid();
  BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
  wxString localDocumentName = GetFilename().IsEmpty()? wxT("LimitTableDocument") : GetFilename().c_str();
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

  ewDocManager * docManager = GetDocumentManager();
  if(docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("%s::OnClientMessage() message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"),
                 localDocumentName.c_str(),
                 message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if( !UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    return(false);
  }

  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  {
    switch(message1)
    {
      case EV_DISPLAY_SITE_CHANGE : // multisite work
           UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
       break;

      case EV_GLOBAL_REFRESH:
        {
          wxString current_name = GetFilename();
          RefreshContext(current_name);
        }

        break;
        //originally fallthru
      case EV_QUEUED_EVENTS:
        //wxMessageBox ("Queued Events");
        //UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
        break;
      case EV_TEST_PROG:
        if(message2 == EV_TP_NT_ENDBATCH) // MEM 146032 04-15-2013
        {
          UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_GLOBAL_REFRESH);
        }
        break;
      case EV_INTERTOOL:
        if(objPtr != GetObject())
          break;
        switch( message2)
        {
          case UTL_LimitTable::STRUCTURE_CHANGED:
            {
              UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
            }
            break;
          case UTL_LimitTable::TABLE_VALUE_CHANGED:
              if(bReloading == false && mypid != message5)
              {
    //            UpdateRow (NULL, (wxObject*)exVIEW_REASON_TEST_DATA, (int)message3, (int)message4  );
                UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
              }
              break;
          case UTL_LimitTable::OPEN_STATE_CHANGED:
            if(bReloading == false && mypid != message5)
            {
              UpdateState((int)message3, (int)message4);
            }
            break;
          case UTL_LimitTable::VALUE_CHANGED:
            {
              if(bReloading == false)

              {
                //	UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
              }
              break;
            }

          case UTL_LimitTable::RELOAD_STARTED:
            {
              if(frame != NULL)
              {
                frame->startPulseTimer();
              }
              bReloading = true;
              LimitTableWindow *ltWindow = (LimitTableWindow *)(GetFirstView()->GetWindow());
              if(ltWindow != NULL)
              {
                ltWindow->EnableReload(false);

              }
            }

            break;
          case UTL_LimitTable::RELOAD_PROGRESS:
            {
// 						IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
// 						if (sob != NULL) {
// 							sob->SetValue(PULSE_STATUS);
//
// 						}
// 
              LimitTableWindow *ltWindow = (LimitTableWindow *)(GetFirstView()->GetWindow());
              if(ltWindow != NULL) {
                ltWindow->UpdateReloadProgress((int)message3);
              }

            }
            break;
          case  UTL_LimitTable::RELOAD_COMPLETED :
            {
              bReloading = false;
              LimitTableWindow *ltWindow = (LimitTableWindow *)(GetFirstView()->GetWindow());
              if(ltWindow != NULL)
              {
                ltWindow->EnableReload(true);
              }

              frame->SetStatusText("Updating Display ...");

              UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
              if(frame != NULL)
              {
                frame->stopPulseTimer();
                frame->SetStatusText("");
              }
              if(sob != NULL) {
                sob->SetValue(0);
              }
            }
            break;

        }
// 					break;
    }

  }
  return true;
}
void LimitTableDocument::RegisterObjects()
{
}
void LimitTableDocument::UnregisterObjects()
{
}


IMPLEMENT_DYNAMIC_CLASS(LimitTableView, ewView)
BEGIN_EVENT_TABLE( LimitTableView, ewView)
  EVT_MENU_RANGE( EXPAND_ALL_ID, COLLAPSE_ALL_ID, LimitTableView::OnCommand)
  EVT_MENU(COMMENTS_MENU_ID, LimitTableView::OnCommand)
  EVT_MENU (COPY_MENU_ID,LimitTableView::OnCommand)
  EVT_MENU (PASTE_MENU_ID,LimitTableView::OnCommand)
  EVT_MENU (CUT_MENU_ID,LimitTableView::OnCommand)
END_EVENT_TABLE ()


/// @warn REQUIRED to establish the focus control
//IMPLEMENT_DYNAMIC_CLASS(LimitTableWindow, UnisonPanel)
/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( LimitTableWindow, UnisonPanel )
	EVT_CHOICE(ID_CHOICE,LimitTableWindow::OnGBOptionsChanged)
	EVT_CHAR (LimitTableWindow::KeyPressed)
	//EVT_KEY_UP (LimitTableWindow::KeyPressed)
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( UnisonChoice, wxChoice)
	EVT_CHOICE(wxID_ANY, UnisonChoice::OnChoiceEvent)
END_EVENT_TABLE ()

const signed int LimitTableWindow::ID_FORMULA_BAR = wxNewId();
const signed int LimitTableWindow::ID_NAME_TEXT = wxNewId();
const signed int LimitTableWindow::ID_ASCII_LIMIT_FILES = wxNewId();
const signed int LimitTableWindow::ID_GUARD_BAND_TEXT = wxNewId();
const signed int LimitTableWindow::ID_GUARD_BAND_APPLY_BTN = wxNewId();
const signed int LimitTableWindow::ID_RELOAD_BTN = wxNewId();
const signed int LimitTableWindow::ID_HEADER_BTN = wxNewId();
const signed int LimitTableWindow::ID_FLAGS_BTN = wxNewId();
const signed int LimitTableWindow::ID_CHOICE = wxNewId();
const signed int LimitTableWindow::ID_CSV_FILEBUTTON= wxNewId();
const signed int LimitTableWindow::ID_DEFAULTS_BTN= wxNewId();
const signed int LimitTableWindow::ID_DEFAULTSDIALOG= wxNewId();
const signed int LimitTableWindow::ID_POPUPMSG_TXT=wxNewId();
const signed int FinderDlg::RESULTS_LBOX_ID= wxNewId();
const signed int FinderDlg::SRCH_COMBOBOX_ID= wxNewId();
const signed int SingleLinePopup::ID_POPUPMSG_TXT=wxNewId();
const signed int  SingleLinePopup::ID_HIDE_TXT=wxNewId();
wxColour LimitTableWindow::defaColor = wxColor("WHITE") ; // saved bkColor

void ReduceFontSize (wxWindow *win)
{
	wxFont winFont = win->GetFont();
	int currSize = winFont.GetPointSize();
	winFont.SetPointSize(currSize -2);
	win->SetFont(winFont);
}

LimitTableWindow::LimitTableWindow( ewView *vv, wxWindow *parent, wxWindowID id,
               const wxPoint& pos ,
               const wxSize& size,
               signed int style ,
               const wxString& name ):UnisonPanel(vv,parent,id,pos,size,style,name),m_duplicates(NULL)
{
	m_view = vv;

	LimitTableDocument *tdoc;
	ConstCharPtrArray gbOpts;
	int numGBOpts;
	wxString *gbChoices; 
	if(m_view)
	{
		tdoc = (LimitTableDocument *) (m_view->GetDocument());
		tdoc->GetObject()->GetGuardBandOptions(gbOpts);
		numGBOpts = gbOpts.LargestDefined()+1;
		gbChoices = new wxString [numGBOpts];
		for (int n = 0; n< numGBOpts; n++) {
			gbChoices[n] = (wxString)(gbOpts[n]);
		}
	}
  // Creat spreadsheet
  wxBoxSizer* mainSizer;
  wxBoxSizer* dbSizer;

  mainSizer = new wxBoxSizer(wxVERTICAL);

  wxBoxSizer *formulaSizer = new wxBoxSizer( wxHORIZONTAL );
  m_command_text = new FormulaBar(this, ID_FORMULA_BAR);// wxEmptyString, wxDefaultPosition, wxSize(658,25), 0, wxDefaultValidator, _T("ID_TEXTCTRL1"));
  disableRightClick( m_command_text);
  formulaSizer->Add( m_command_text, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand() ); 
  mainSizer->Add(formulaSizer, 0, wxEXPAND );

  wxPanel * dashboard = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxDefaultSize);
  dbSizer = new wxBoxSizer(wxHORIZONTAL);

	FileDlgBtn = new wxButton(dashboard, ID_CSV_FILEBUTTON, _T("Link to File ..."), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_CSV_FILEBUTTON"));
	::ReduceFontSize(FileDlgBtn);
  disableRightClick( FileDlgBtn);
  dbSizer->Add(FileDlgBtn, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

	AsciiLimitsFileTxt = new wxTextCtrl(dashboard, ID_ASCII_LIMIT_FILES, _(""), wxDefaultPosition, wxSize(200,25), wxTE_READONLY|wxHSCROLL|wxTE_DONTWRAP, wxDefaultValidator, _T("ID_BUTTON1"));//wxSize(200,25)
	::ReduceFontSize(AsciiLimitsFileTxt );
  disableRightClick( AsciiLimitsFileTxt);
  dbSizer->Add(AsciiLimitsFileTxt, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

  wxSize vsz = FileDlgBtn->GetSize();
	wxStaticLine *vLine= new wxStaticLine(dashboard,wxID_ANY,wxDefaultPosition,wxSize(3,vsz.GetHeight() + 10),wxLI_VERTICAL);
  dbSizer->Add(vLine, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  disableRightClick( vLine);
  dbSizer->AddSpacer(5);

  ReloadBtn = new wxButton(dashboard, ID_RELOAD_BTN, _("Reload"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON3"));
	::ReduceFontSize(ReloadBtn);
  disableRightClick( ReloadBtn);
  dbSizer->Add(ReloadBtn, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

	exportBtn = new wxButton(dashboard, ID_CSV_FILEBUTTON, _T("Export..."), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_CSV_FILEBUTTON"));
	::ReduceFontSize(exportBtn);
  disableRightClick( exportBtn);
  dbSizer->Add(exportBtn, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

  wxStaticLine *line = new wxStaticLine(dashboard,wxID_ANY,wxDefaultPosition,wxSize(3,vsz.GetHeight()+10),wxLI_VERTICAL);
  dbSizer->Add(line, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  disableRightClick( line);
  dbSizer->AddSpacer(5);

	GuardBandTxt = new wxStaticText(dashboard, ID_GUARD_BAND_TEXT, _("Guard Band:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT2"));
	ReduceFontSize(GuardBandTxt);
  disableRightClick( GuardBandTxt);
  dbSizer->Add(GuardBandTxt, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

  // reduced the width of the option menu from 120 to 90
	m_choice = new UnisonChoice( dashboard, ID_CHOICE, wxPoint(0,0), wxSize(90,wxDefaultCoord), 3, gbChoices);//gbChoices );
	ReduceFontSize(m_choice);
  disableRightClick( m_choice);
  dbSizer->Add(m_choice, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

	//------------------------------------
	//========================================

  HeaderBtn = new wxButton(dashboard, ID_HEADER_BTN, _("Header..."), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON4"));
	ReduceFontSize(HeaderBtn);
  disableRightClick( HeaderBtn);
  dbSizer->Add(HeaderBtn, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

	DefaultsBtn = new wxButton(dashboard, ID_DEFAULTS_BTN, _("Defaults"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON6"));
	ReduceFontSize(DefaultsBtn );
  disableRightClick( DefaultsBtn);
  dbSizer->Add(DefaultsBtn, wxSizerFlags(0).Align(wxALIGN_CENTER_VERTICAL));
  dbSizer->AddSpacer(5);

  dashboard->SetSizer(dbSizer); // put this level of size in the panel
  mainSizer->Add( dashboard, wxSizerFlags(0) ); 

	m_table = new LimitTableSheet(this, wxID_ANY);
  mainSizer->Add( m_table, 1, wxEXPAND|wxFIXED_MINSIZE ); 

 // SetSizer(LimitTableWindowSizer);
  SetSizerAndFit(mainSizer); // put this level of sizer in the panel
  SetMinSize(wxDefaultSize);

//  LimitTableWindowSizer->Fit(this);
//  LimitTableWindowSizer->SetSizeHints(this);
  
  AsciiLimitsFileTxt->SetBackgroundColour (GetBackgroundColour());
  m_choice->Connect(m_choice->GetId(),wxEVT_COMMAND_CHOICE_SELECTED,wxCommandEventHandler(LimitTableWindow::OnGBOptionsChanged),(wxObject *)NULL,this);
  ReloadBtn->Connect(ReloadBtn->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(LimitTableWindow::OnReloadButtonClicked),(wxObject *)NULL,this);
  HeaderBtn ->Connect(HeaderBtn ->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(LimitTableWindow::OnHeaderButtonClicked),(wxObject *)NULL,this);
  FileDlgBtn->Connect(FileDlgBtn ->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(LimitTableWindow::OnExternalFileButtonClicked),(wxObject *)NULL,this);
  exportBtn->Connect(exportBtn->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(LimitTableWindow::OnExportButtonClicked),(wxObject *)NULL,this);
  DefaultsBtn->Connect(DefaultsBtn->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(LimitTableWindow::OnDefaultsButtonClicked),(wxObject *)NULL,this);

	// attach the sheet to its data provider
	// Set the height of a row or width of a col, -1 notation for labels
	//  use height/width = -1 to autosize from the row/col labels
	//  if ignore_min_size then set the value as is 
	m_table->SetColWidth( -1, 1 );
	m_table->SetRowHeight( -1, 0 );
	m_table->SetDefaultRowHeight ( 20 );
	m_table->SetRowLabelWidth(20);
	m_table->SetFormulaBar(m_command_text);
	m_table->SetView(m_view);
	m_command_text->SetActiveId(m_table->GetId());

	if(tdoc)
	{ 
	m_table->SetTable( tdoc->GetLimitSheetTable(), false);  
	}

	//DuplicatesTxt->Show(false);
	defaColor = AsciiLimitsFileTxt->GetForegroundColour();
}

void LimitTableWindow::EnableReload (bool bEnable)
{
	bReloading = !bEnable; // prevent updates to the display until reload is done
	static wxCursor cursor(*wxSTANDARD_CURSOR);
	if(ReloadBtn != NULL)
		ReloadBtn->Enable(bEnable);
	if (bEnable == true)
	{
		m_table->EndReloading();
		if (cursor.IsOk()) {

			SetCursor(cursor);

			
		}
		
	}
	else
	{
		cursor = GetCursor();
		SetCursor(*wxHOURGLASS_CURSOR);
		m_table->BeginReloading();
	}
}
void LimitTableWindow::KeyPressed(wxKeyEvent &keyEvt)
{
	m_table->OnKeyCellUpdate(keyEvt);
// 	wxCommandEvent evt (wxEVT_COMMAND_TEXT_UPDATED);
// 	wxChar nKey = keyEvt.GetUnicodeKey();
// 	if (nKey != wxK_NONE) {
// 		evt.SetString(wxString(nKey));
// 	}
//
// 	wxPostEvent(m_command_text,evt);
}
LimitTableWindow::~LimitTableWindow()
{

}

void LimitTableWindow:: OnDefaultsButtonClicked(wxCommandEvent &event)
{
	DefaultsDialog dlg ((LimitTableDocument *) m_view->GetDocument(),this, ID_DEFAULTSDIALOG, "Defaults", ((LimitTableDocument*)m_view->GetDocument())->GetObject());

  SharedMemory::reverse_lock reverseShmLock;
	dlg.ShowModal();
	return;
}
void LimitTableWindow:: OnExportButtonClicked(wxCommandEvent &event)
{
	// Show file dialog here
	IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
	wxString currpath = ".";
	if (frame != NULL) {
		currpath = frame->GetLastDirectory();
	}
	wxGenericFileDialog fileDlg (this,"Select  CSV to Export To File",currpath,wxEmptyString,"*.csv");
	wxString pathTmp;

  {
    SharedMemory::reverse_lock reverseShmLock;
  	if(fileDlg.ShowModal() == wxID_OK)
      {
  	  pathTmp = fileDlg.GetPath();
  	  // case insensitive comparison
  	  if (pathTmp.Lower().EndsWith(constLT_EXPORT_FILE_EXT) == false) 
  	  {
  		  pathTmp += constLT_EXPORT_FILE_EXT;
  	  }
      }
  }

	if ( !pathTmp.IsEmpty()) 
	{
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

		if(tryShmLock ) // is the semaphore avaliable?
		{
			LimitTableDocument *tdoc = (LimitTableDocument *)m_view->GetDocument();
			if (tdoc != NULL)
			{
				PrivacyWrapper<UTL_LimitTable> limTab = tdoc->GetObject();
				if(limTab != NULL)
				{
					limTab->SaveCSVFile(pathTmp);
				}
			}
		}
	}
}
void LimitTableWindow:: OnExternalFileButtonClicked(wxCommandEvent &event)
{
	IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
	wxString currpath = ".";
	if (frame != NULL) {
		currpath = frame->GetLastDirectory();
	}
	wxGenericFileDialog fileDlg (this,"Select External CSV File",currpath,wxEmptyString,"*.csv");
	wxString pathTmp;

  SharedMemory::reverse_lock reverseShmLock;
	if(fileDlg.ShowModal() == wxID_OK)
    {
	  pathTmp = fileDlg.GetPath();
    }

	if ( !pathTmp.IsEmpty()) 
	{
		SetupCSVFileNameDisplay(pathTmp);
		OnReloadButtonClicked(event);
	}
	
}
void LimitTableWindow:: OnHeaderButtonClicked(wxCommandEvent &event)
{
	UTL_LimitTable::FileHeaderValues fhv;
    wxArrayString failBinsArray;
    wxArrayString passBinsArray;

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  PrivacyWrapper<UTL_LimitTable> limTab = nullptr;
	if(tryShmLock ) // is the semaphore avaliable?
	{
		LimitTableDocument *tdoc = (LimitTableDocument *)m_view->GetDocument();
		if (tdoc != NULL)
		{
			limTab = tdoc->GetObject();
			if(limTab != NULL && limTab->IsDisplayAccessAllowed())
			{
					limTab->GetFileHeader (fhv);
                if (m_BinPriorities.GetCount() < 1)
                {
                    UTL_LimitTable::BinPriorities priorities = limTab->GetBinPriorities(); 
                    for (UTL_LimitTable::BinPriorities::iterator itr = priorities.begin(); itr != priorities.end(); ++itr)
                    {
                        m_BinPriorities.Add(*itr);
                    }
                }

                // fill in pass and fail bins

                UTL_LimitTable::Bins failBins = limTab->GetBins(false);
                for (int ii = 0; ii < failBins.size(); ii++)
                {
                    failBinsArray.Add(failBins[ii]);
                }
                UTL_LimitTable::Bins passBins = limTab->GetBins(true);
                for (int ii = 0; ii < passBins.size(); ii++)
                {
                    passBinsArray.Add(passBins[ii]);
                }
         }
		}
	}

  SharedMemory::reverse_lock reverseShmLock;
  if (limTab != NULL && limTab->IsDisplayAccessAllowed())
  {
      HeaderDialog dlg (this, wxID_ANY, "Header Editor",fhv, m_BinPriorities, failBinsArray, passBinsArray);
      if (dlg.ShowModal() == wxID_OK)
      {
          SharedMemory::lock shmLock;
          limTab->SetFileHeader(dlg.fileHeaderVals);
      }
  }
}
// This method is called RELOAD_PROGRESS message is received from the object.
void LimitTableWindow ::UpdateReloadProgress(int percent)
{
	if ((percent <0)||(percent > 100)) {
		return;
	}
	wxString strFileName = AsciiLimitsFileTxt->GetLineText(0); 
	IdeFrame* frame = (IdeFrame*) wxWindow::FindWindowById(IDE_IDEFRAME );
	if (frame!=NULL) {
		wxString strMsg = "Reading "+ strFileName;
		strMsg+= wxString::Format (" :%d %% complete", percent);
		frame->SetStatusText(strMsg);
		
	}


}
void LimitTableWindow::OnReloadButtonClicked(wxCommandEvent &event)
{
	wxString strFileName = AsciiLimitsFileTxt->GetLineText(0); 
    if ((strFileName.Len() == 0) || (strFileName == constNoCSV)) {
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame != NULL)
            frame->SetStatusText(wxString("Invalid CSV file name, Reload will be ignored.") );
        return; // not a valid file name
    }

	EnableReload(false); // this will be enabled when we get RELOAD_COMPLETED message 
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(tryShmLock ) // is the semaphore avaliable?
	{
		LimitTableDocument *tdoc = (LimitTableDocument *)m_view->GetDocument();
		if (tdoc != NULL)
		{
			PrivacyWrapper<UTL_LimitTable> limTab = tdoc->GetObject();
			if(limTab != NULL)
			{
				IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
				if (frame != NULL) 
				{
					frame->SetStatusText(wxString("Reading File " + strFileName) );
				}
				wxString oldStrFileName = limTab->GetCSVFileName();
				limTab->SetCSVFile(strFileName);
				if (limTab->LoadCSVFile() == false)
				{
				// 137151: Error in reading file reverts to old file name - not needed.
				//	AsciiLimitsFileTxt->ChangeValue(oldStrFileName);
				//	limTab->SetCSVFile(oldStrFileName);
					if (frame != NULL) 
					{
						frame->SetStatusText(wxString("Error loading File " + strFileName) );
					}

				}

			}
		}
	}
}
void LimitTableWindow::OnGBOptionsChanged(wxCommandEvent &event)
{
	int sel = m_choice->GetCurrentSelection();

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(tryShmLock ) // is the semaphore avaliable?
	{
		LimitTableDocument *tdoc = (LimitTableDocument *)m_view->GetDocument();
		if (tdoc != NULL)
		{
			PrivacyWrapper<UTL_LimitTable> limTab = tdoc->GetObject();
			if(limTab != NULL)
			{
        limTab->SetGuardBandOption(sel);
        LimitSheetTable *limitSheetTable = tdoc->GetLimitSheetTable();// 142887
        if(limitSheetTable)
        {
          limitSheetTable->FlushCache();// 142887
          Refresh();// 14288
        }
      }
		}
	}
}
void LimitTableWindow::SetupGBOptionsDisplay(UTL_LimitTable::GuardBandOption gbOpt)
{
	m_choice->SetSelection( (int)gbOpt);
	return;
}
void LimitTableWindow::SetupCSVFileNameDisplay(wxString strCSVName)
{
	if (strCSVName.IsEmpty()) {
		strCSVName = constNoCSV;
	}
	AsciiLimitsFileTxt->ChangeValue(strCSVName);
	if (strCSVName != constNoCSV) 
	{
		// we dont need to set the tooltip if the file name is 
		AsciiLimitsFileTxt->SetToolTip (strCSVName);
	}
	else
		AsciiLimitsFileTxt->UnsetToolTip ();

	AsciiLimitsFileTxt->SetInsertionPointEnd();
    // Disable the reload button if we aren't linked to an external CSV file
	if(ReloadBtn != NULL)
		ReloadBtn->Enable(strCSVName != constNoCSV);
}

void LimitTableWindow::DoRefresh() 
{ 
	ewView *viewx = m_view;

  if(viewx && viewx->GetDocument())  
  {
    LimitTableDocument *tdoc = (LimitTableDocument *)viewx->GetDocument();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(tdoc && UnisonCanAccessSharedMemory() && tryShmLock )
    {
			PrivacyWrapper<UTL_LimitTable> limTab = tdoc->GetObject();
			if (limTab != NULL) 
			{
				SetupGBOptionsDisplay(limTab->GetGuardBandOption());
				SetupCSVFileNameDisplay (limTab->GetCSVFileName());
			}
		}
	
  	Layout();
  }
}
 
//////////////////////////////////////
// LimitTableView::
// ///////////////////////////////////
// 

LimitTableView::LimitTableView(): ewView(),
m_parent(NULL),
m_panel(NULL)
{
	Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( LimitTableView::OnFind));
	Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( LimitTableView::OnFind));

    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler( LimitTableView::OnFind));//AA.
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler( LimitTableView::OnFind));//AA.
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler( LimitTableView::OnFind));//AA.

}
LimitTableView::~LimitTableView()
{
}
void LimitTableView::OnActivateView(bool WXUNUSED(activate), ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView))
{
}
void LimitTableView::OnChangeFilename()
{
}

void LimitTableView::UpdateMenus()
{
	IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  LimitTableDocument * tdoc = (LimitTableDocument *)GetDocument();

  if(mainFrame && mainFrame->GetDocManager() && tdoc)
  {
    ex_menubar_manager * menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
    if(menu_bar_manager)
    {
		  bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();
	
		  // add the test execution menus as appropriate
	
		  exIdHandles viewMenuHandles;
		  viewMenuHandles.Add(TEST_INITIALIZE_ID);
		if(amCurrentView)
		  {
			viewMenuHandles.Add(wxID_PRINT_SETUP);
			viewMenuHandles.Add(wxID_PREVIEW);
			viewMenuHandles.Add(wxID_PRINT);

			// if we've got a flow node and it's not at a source breakpoing 
			if(UnisonCanExecGhost() && !UnisonCompileInProcess())
			{
			  menu_bar_manager->enable_on(viewMenuHandles);
			}
			else
			{
			  menu_bar_manager->enable_off(viewMenuHandles);
			}
			
		}
	}
  }
}

BaseSymbol * LimitTableView::GetBaseSymbol() //SPR 147304
{
  LimitTableDocument * fdoc = (LimitTableDocument*)GetDocument();
  return(fdoc != NULL)? fdoc->GetObject().GetBasePointer(): NULL;
}

void LimitTableView::UpdateToolbars()
{
	IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
	LimitTableDocument * tdoc = (LimitTableDocument *)GetDocument();

  if(mainFrame && mainFrame->GetDocManager() && tdoc)
  {
    ex_toolbar_manager * tool_bar_manager = mainFrame->GetDocManager()->GetToolbarManager();
    if(tool_bar_manager)
    {
      bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();

      // add the test execution menus as appropriate
   
      exIdHandles viewMenuHandles;
      viewMenuHandles.Add(COPY_MENU_ID);

      // if we're not the current view, then we're not responsible for keeping these up to date
      if(amCurrentView)
      {

		  viewMenuHandles.Add(wxID_PRINT_SETUP);
		  viewMenuHandles.Add(wxID_PREVIEW);
		  viewMenuHandles.Add(wxID_PRINT);

        if(UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          tool_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewMenuHandles);
        }
        tool_bar_manager->update_manager(true);
      }
    }
  }
}

exIdHandles LimitTableView::GetMenuHandles()
{
	exIdHandles viewMenuHandles;
  LimitTableDocument* adoc = (LimitTableDocument*)GetDocument();
  bool amCurrentView = adoc == GetDocumentManager()->GetCurrentDocument();

  
  if (amCurrentView )
  {
	  viewMenuHandles.Add(wxID_PRINT_SETUP);
	  viewMenuHandles.Add(wxID_PREVIEW);
	  viewMenuHandles.Add(wxID_PRINT);

//	viewMenuHandles.Add(CLONE_MENU_ID); 127373 MEM 12/4/2009 
	  viewMenuHandles.Add(EXPAND_ALL_ID);
	  viewMenuHandles.Add(COLLAPSE_ALL_ID);

	viewMenuHandles.Add(DELETE_MENU_ID);
	viewMenuHandles.Add(COMMENTS_MENU_ID);

    viewMenuHandles.Add(REPLACE_MENU_ID);//AA.
  }

  viewMenuHandles.Add(CLOSE_MENU_ID);
  viewMenuHandles.Add(CLOSE_ALL_MENU_ID);

  return viewMenuHandles;
}
// get the view's set of toolbar handles that it can support at the moment
exIdHandles LimitTableView::GetToolbarHandles()
{ 
	exIdHandles viewMenuHandles;
	LimitTableDocument* adoc = (LimitTableDocument*)GetDocument();
	bool amCurrentView = adoc == GetDocumentManager()->GetCurrentDocument();

  
	if (amCurrentView )
	{
		//	viewMenuHandles.Add(CLONE_MENU_ID); 127373 MEM 12/4/2009 
		viewMenuHandles.Add(wxID_PRINT);
		viewMenuHandles.Add(DELETE_MENU_ID);
        viewMenuHandles.Add(REPLACE_MENU_ID);//AA.
	}
	return viewMenuHandles;
}

bool LimitTableView::OnCreate(ewDocument *doc, signed int flags)
{
	bool addpageselect = false;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if(frame && frame->GetSettings())
		addpageselect = true;//frame->GetSettings()->GetBool("/Aui/AddPageSelect");

	wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
	if(editorfarm && doc )
	{
		m_panel = new LimitTableWindow (this, editorfarm, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL|wxVSCROLL );	// m_parent
		if(m_panel)
		{
		  SetWindow(m_panel);
		  wxString title;
		  doc->GetPrintableName(title);
		  editorfarm->AddPage( m_panel, title, addpageselect ); 
		  ChangeAuiBitmap(  EwIconObject );

		  return(true);	// success
		}
	}
  return(false); // didnt work
}
void LimitTableView::OnDraw(wxDC *dc)
{
}
void LimitTableView::OnUpdate( ewView *sender, wxObject *hint)
{
  UpdateMenus();
  UpdateToolbars();
  ChangeAuiBitmap( EwIconObject );  ///< for aui gui changes
  if( !UnisonCanAccessSharedMemory())
  {
    return;
  }
  LimitTableDocument * tdoc = (LimitTableDocument*)GetDocument();
  LimitTableWindow* ltWin = (LimitTableWindow*)GetEditor();
  LimitSheetTable * table = tdoc->GetLimitSheetTable();
  LimitTableSheet * sheet = (LimitTableSheet *)table->GetView();

  std::intptr_t castHint = reinterpret_cast<std::intptr_t>(hint);

  if(castHint == exVIEW_REASON_CONFIG_ANY || castHint == exVIEW_REASON_TEST_STRUCT || castHint == exVIEW_REASON_GLOBAL_REFRESH)
  {
      time_t current_time = time(NULL);
      bool skip_rebuild = (difftime(current_time, m_last_rebuild) < REBUILD_FREQUENCY);

      if (skip_rebuild)
      {
          // skip rebuilding if we just rebuilt
          return;
      }
      // go ahead and rebuild
    table->Rebuild();
      m_last_rebuild = time(NULL); // do it again to get the freshest time
  }
  else if(castHint == exVIEW_REASON_TEST_DATA || castHint == exVIEW_REASON_DISPLAY_MODE)
  {
    table->FlushCache(); // just clear it out so we can redraw what we need to
  }

  if (ltWin)
  {
    ltWin->DoRefresh();
  }
  sheet->AdjustScrollbars();
  sheet->Refresh();
  sheet->Update();
}
bool LimitTableView::OnClose(bool deleteWindow)
{
	  if(!GetDocument()->Close())
		return(false);

	Activate(false);

	LimitTableDocument * doc = (LimitTableDocument*)GetDocument();
	doc->UnregisterObjects();

	if(deleteWindow)
	{
		// tell the aui to remove the page this view occupies
		wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
		if(ctrl && GetWindow() != NULL)
		{
			int page = ctrl->GetPageIndex(m_panel);
			if( page >= 0 )
			{
				ctrl->DeletePage(page);
				SetWindow(NULL);
				return(true);
			}
		}
		//     delete m_parent;
		//     return true;
	}
	return(true);
}
void LimitTableView::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  LimitTableWindow *ltWin = (LimitTableWindow *)GetWindow();
  if(ltWin == NULL)
  {
    return;
  }
  LimitTableSheet * sheet = (LimitTableSheet*)(ltWin->GetSheet());
  if(sheet == NULL)
   {
     return;
   }

  sheet->OnFind(event);
}

void LimitTableView::OnCommand (wxCommandEvent &event )
{
	if( !UnisonCanAccessSharedMemory() )
    {
        return;
    }


  // wxLogMessage( wxT("TestEditorView::OnCommand() id = %d"),  event.GetId() );
  LimitTableDocument * tdoc = (LimitTableDocument*)(GetDocument());
  if(tdoc == NULL || m_panel == NULL){
    return;
  }

  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();
  PrivacyWrapper<UTL_LimitTable> tobj = tdoc->GetObject();
  //EVO_FlowNode *flow = tdoc->GetFlowNode();
  LimitSheetTable *lt_table = tdoc->GetLimitSheetTable();

	if(amCurrentView && tobj)
	{
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

		if(lt_table && event.GetId() >= EXPAND_ALL_ID && event.GetId() <= COLLAPSE_ALL_ID && tryShmLock ) // is the semaphore avaliable?
		{
       LimitTableSheet *sheet = (LimitTableSheet*)(lt_table->GetView());
      if(sheet)
      {
        sheet->ChangeGroupState(-1, event.GetId() == EXPAND_ALL_ID ? LimitTableSheet::LT_STATE_OPEN : LimitTableSheet::LT_STATE_CLOSE);
      }
		}
		else if(event.GetId() == COMMENTS_MENU_ID)
		{
            SharedMemory::reverse_lock reverseShmLock;
			ewObjectCommentDialog(GetEditor(), tobj.GetBasePointer());
			
			// instruct event processing that we have dealt with this event 
			// and to go away and never darken our doors again.
			event.Skip(false);
		}
		else
		{
		  event.Skip();   // let the docmanager handle this event or keep fishing
		}
	}
	else
	{
	  event.Skip();   // let the docmanager handle this event or keep fishing
	}
}
void LimitTableView::ChangeAuiTitle( const wxString & ) ///< for aui gui changes
{
}
void LimitTableView::ChangeAuiBitmap( ewViewIcons ) ///< for aui gui changes
{
	wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
	if(ctrl && GetWindow() != NULL )
	{
		int page = ctrl->GetPageIndex(m_panel);
		if( page >= 0 )
		{
      stgcore::Privacy priv = stgcore::Privacy::Public;
      SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
      if (tryShmLock) 
      {
        BaseSymbol * bs = GetBaseSymbol();
        if (bs)
        {
          priv = bs->GetDerivedPrivacy();
        }
      }
      int icon = (priv == stgcore::Privacy::Private) ? MINI_16x16_LOCK : MINI_LIMITTABLE;
			wxBitmap m_bitmap = wxBitmap( mini2xpm(icon) );	
			if( !m_bitmap.IsOk() )
			{
				m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
			}
			ctrl->SetPageBitmap  ( page, m_bitmap );
		}
	}
}

wxString LimitTableView::GetSelection()//AA.
{
  wxString value= "";

  LimitTableWindow *ltWindow = (LimitTableWindow *)GetWindow();
  if(ltWindow == NULL)  
    return "";
  
  LimitTableSheet* sheet = (LimitTableSheet*)ltWindow->GetSheet();
  wxSheetCoords coords = sheet->GetGridCursorCell();
  
  LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();

  if(table)
  {
    value = table->GetString(coords);
  }

  return value;
}

//////////////////////////////////////////////////////
// LimitTableSheetAdapter::
// 
// ///////////////////////////////////////////////////

LimitTableSheetAdapter::LimitTableSheetAdapter():
 m_spannedCells(NULL),  m_min_col_width(30),m_max_col_width(100),    
m_lt_landmarks(NULL), m_max_columns(MAX_LT_NUM_COLS)
{
}

LimitTableSheetAdapter::~LimitTableSheetAdapter()
{
	 if(m_spannedCells) delete m_spannedCells;
  m_spannedCells = NULL;
  if(m_lt_landmarks)
  {
    delete m_lt_landmarks;
    m_lt_landmarks = NULL;
  }
}

int LimitSheetTable::ObjRowToSS(int grpNum, int obj_row)
{

	if (grpNum < -1) {
		return -2;// since -1 group number implies defaults
	}
	// Do we need to do a sem lock here ???
  if (obj_row< 0 || obj_row >= m_limitTable->GetNumLimits())
    return -2;// since -1 group number implies defaults

  // find index as defined in groups
  int index     = 0;
  int numGroups = m_limitTable->GetNumGroups();
  for (int grp = 0; grp < grpNum; ++grp) 
  {
    int numLimits = m_limitTable->GetNumLimits(grp);
	index += (numLimits +2); // Add one row for column headers that occurs just below the group and 1 for the group name itself
  }
  // Done with the groups ahead of this group on display. now just add the row number within the group
  // to get the absolute row idx (make sure to add 1 for the title row and 1 for the group name)
  if (index > -1) {
	  // if there are no groups then this may be an invlid grp/row number - ignore
  index += obj_row + 2;
  }
  else
	  return -2 ; // since -1 group number implies defaults

  return index;
}

void LimitTableSheetAdapter::applySpanning()
{
  	wxSheetSelection* sel = GetSpanSelection();
	LimitSheetTable * sheetTable = (LimitSheetTable * )GetSheetTable();

	if(sheetTable && sheetTable->HasSpannedCells())
	{
	  sheetTable->clearSpans();
	}
	if(sel && sheetTable)
	{
	  sheetTable->GetView()->SetDefaultColWidth(m_max_col_width);
	  int max_sel = sel->GetCount();
	  for(int index = 0; index < max_sel; index++)
	  {
		const wxSheetBlock& grp = sel->GetBlock(index);
		sheetTable->SetCellSpan(grp);
	  }
	}
}

/// <summary>
/// Based upon the contents of the tree and wrapper, create the spanned blocks for
/// the sheet
/// </summary>
void LimitTableSheetAdapter::makeSpans()
{
  if(m_spannedCells != NULL)
  {
	  delete m_spannedCells;
	  m_spannedCells = NULL;
  }
  if(m_lt_landmarks == NULL){
    return;
  }

  int sheet_row = 0;
  int num_display_rows = GetNumberRows();
  int num_display_cols = GetNumberCols();
  int num_groups = m_lt_landmarks->GetNumGroups();
  if(num_display_rows > 0 && num_groups > 0)
  {
    for(int group = 0; group < num_groups; group++)
    {
      LTDisplayGroup * displayGroupPtr = m_lt_landmarks->GetDisplayGroup(group);
      if(displayGroupPtr)
      {
        int num_rows = displayGroupPtr->GetDisplayRowCount();
        bool isOpen = displayGroupPtr->IsOpen();
        if(m_spannedCells == NULL) m_spannedCells = new wxSheetSelection();
          //-----------------------------          start_row, start_column, row count, column count
        m_spannedCells->SelectBlock(wxSheetBlock(sheet_row, 0, 1, m_max_columns), false );//m_lt_landmarks->GetNumDisplayCols()), false);
        sheet_row += isOpen ? num_rows : 1;
		
      }
    }
  }
}


int LimitTableSheetAdapter::GetNumberRows()
{
  if(m_lt_landmarks)
  {
    return m_lt_landmarks->GetNumVisible();
  }
  return(0);
}
int LimitTableSheetAdapter::GetNumberCols()
{
  return(m_max_columns);
}
LTLandmarks * LimitTableSheetAdapter::ResetLandmarks()
{
  if(m_lt_landmarks)
  {
    delete m_lt_landmarks;
    m_lt_landmarks = NULL;
  }
  m_lt_landmarks = new LTLandmarks();
  return(m_lt_landmarks);
}

// converts both the spreadsheet row and column to the appropriate cache row and column
// return true if both cache_row and cache_col are NOT -1. Returns false otherwise.
bool LimitTableSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
	return m_lt_landmarks? m_lt_landmarks->SSCoordsToCacheCoords(ss_row, ss_col, cache_row, cache_col) : false;
}

///////////////////////////////////////////////////////////////////////////////////////
// LimitSheetTable
///////////////////////////////////////////////////////////////////////////////////////
/****************************************************************************************************************
*            															LIMIT TABLE   S H E E T
****************************************************************************************************************/

BEGIN_EVENT_TABLE ( LimitTableSheet, UnisonSheet )
EVT_SHEET_CELL_LEFT_UP(-1, LimitTableSheet::OnCellLeftUp)
//EVT_SHEET_CELL_LEFT_DOWN (-1, LimitTableSheet::OnCellLeftDown)
//EVT_SHEET_CELL_LEFT_DCLICK(-1, LimitTableSheet::OnCellLeftDClick)
EVT_SHEET_CELL_RIGHT_DOWN( -1, LimitTableSheet::OnCellRightDown )
EVT_SHEET_LABEL_RIGHT_DOWN(-1, LimitTableSheet::OnRowLabelRightDown)
EVT_SHEET_LABEL_LEFT_DOWN (-1, LimitTableSheet::OnRowLabelLeftDown)
EVT_SHEET_RANGE_SELECTED(-1,LimitTableSheet::RangeSelected)
EVT_SHEET_RANGE_SELECTING(-1,LimitTableSheet::RangeSelecting)
EVT_SHEET_CELL_VALUE_CHANGED(-1,LimitTableSheet::ValueChanged)
EVT_MENU_RANGE (IDE_LT_FIRST, IDE_LT_LAST, LimitTableSheet::OnCommand )
EVT_MENU_RANGE(   EXPAND_ALL_ID, COLLAPSE_ALL_ID, LimitTableSheet::OnCommand)
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, LimitTableSheet::OnCommand)
EVT_MENU_RANGE(   IDE_UTEST_EXAMINE,IDE_UTEST_FIND,LimitTableSheet::OnCommand)
EVT_MENU (IDE_UTEST_EXPR,LimitTableSheet::OnCommand)
  EVT_MENU (COPY_MENU_ID,LimitTableSheet::OnCommand)  
  EVT_FIND( wxID_ANY, LimitTableSheet::OnFind)
  EVT_FIND_NEXT( wxID_ANY, LimitTableSheet::OnFind)
  EVT_FIND_CLOSE(wxID_ANY, LimitTableSheet::OnFind)

END_EVENT_TABLE ()


IMPLEMENT_CLASS( LimitTableSheet, UnisonSheet )
LimitTableSheet::LimitTableSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
					const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name ),parentWindow(NULL),bSelectingRows(false),m_PopupMsg(NULL),m_tmr(NULL)
{
	parentWindow = (LimitTableWindow *)parent;
}
LimitTableSheet::~LimitTableSheet() 
{
	if(m_PopupMsg != NULL)
		delete m_PopupMsg;
	m_PopupMsg = NULL;
}
void LimitTableSheet::ProcessGridCellMouseEvent( wxMouseEvent& event )
{
	UnisonSheet::ProcessGridCellMouseEvent(  event );
	
}

void LimitTableSheet::ProcessRowLabelMouseEvent( wxMouseEvent& event )
{
    int x, y;
    m_mousePos = event.GetPosition();
    CalcUnscrolledPosition( m_mousePos.x, m_mousePos.y, &x, &y );
    wxSheetCoords coords(YToGridRow(y), -1);
	int row_num = coords.GetRow();

    if ( event.Entering() || event.Leaving() )
    {
        if (!event.Dragging() && !m_isDragging)
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_rowLabelWin);

        return;
    }

    if ( event.Dragging() && event.LeftIsDown() )
    {
        if (!m_isDragging)
        {
            m_isDragging = true;
            SetCaptureWindow(m_rowLabelWin);
        }

        if ( event.LeftIsDown() )
        {
            bool can_scroll = true;

            switch ( GetMouseCursorMode() )
            {
                case WXSHEET_CURSOR_RESIZE_ROW:
                {
                    int row_top    = GetRowTop(m_dragRowOrCol);
                    int min_height = GetMinimalRowHeight(m_dragRowOrCol);
                    y = wxMax( y, row_top + min_height );
                    can_scroll = false; // y != m_dragLastPos;

                    if (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZING, wxSheetCoords(m_dragRowOrCol, -1),
                                          y-row_top, &event) != EVT_VETOED)
                    {
                        DrawRowColResizingMarker( y );
                    }

                    break;
                }
                case WXSHEET_CURSOR_SELECT_ROW:
                {
                    if (HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectCols|wxSHEET_SelectSingle))
                        break;

					int row_num = coords.GetRow();
					if (RowHasA(row_num,LimitSheetTable::COLLAPSIBLE)||RowHasA(row_num,LimitSheetTable::GROUP_HEADING_ROW) )
					{
						SetMouseCursorMode (0,m_rowLabelWin);// reset all modes
						return;
					}
					// check for clearing here since we didn't if editing allowed
                    bool add = event.ShiftDown() || event.ControlDown();
                    if (HasSelection(false) && !add)
                        ClearSelection(true);

                    if (ContainsGridCell(GetSelectingAnchor()) && ContainsRowLabelCell(coords))
                    {
					   if (false ==RowHasA(row_num,LimitSheetTable::COLLAPSIBLE|LimitSheetTable::GROUP_HEADING_ROW) )
						   HighlightSelectingBlock(GetSelectingAnchor(),
                                                wxSheetCoords(coords.m_row, GetNumberCols()+1));
                    }
					bSelectingRows = true;
                    break;
                }
                default:
                    break;
            }

            if (can_scroll &&
                ((m_mousePos.y < 0) || (m_mousePos.y > m_rowLabelWin->GetClientSize().GetHeight())))
            {
                if (!m_mouseTimer)
                    StartMouseTimer();
            }
            else
                StopMouseTimer();
        }
        return;
    }

    StopMouseTimer();
    SetCaptureWindow(NULL);
    m_isDragging = false;

    if ( event.LeftDown() )
    {
        if (IsCellEditControlShown())
            DisableCellEditControl(true);

        m_dragRowOrCol = YToEdgeOfGridRow(y);

        if ( m_dragRowOrCol >= 0 )
        {
            // starting to drag-resize a row
            if ( CanDragRowSize()  &&
                 (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZING, wxSheetCoords(m_dragRowOrCol, -1),
                                    GetRowHeight(m_dragRowOrCol), &event) != EVT_VETOED) )
            {
                SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW, m_rowLabelWin);
                SetCaptureWindow(m_rowLabelWin);
            }
            else
                m_dragRowOrCol = -1; // maybe they want to select cells instead
        }

        // don't send a label click event for a hit on the edge of the row label
        // this is probably the user wanting to resize the row
        if ( m_dragRowOrCol < 0 ) //YToEdgeOfGridRow(y) < 0 )
        {
            if ( ContainsRowLabelCell(coords)  &&
                 (SendEvent(wxEVT_SHEET_LABEL_LEFT_DOWN, coords, &event) == EVT_SKIPPED) &&
                 !HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectCols|wxSHEET_SelectSingle) )
            {
                bool add = event.ShiftDown() || event.ControlDown();
                wxSheetBlock block;

                if ( event.ShiftDown() )
                {
                    SetSelectingAnchor(wxSheetCoords(GetGridCursorRow(), 0));
                    block = wxSheetBlock(GetSelectingAnchor(),
                                         wxSheetCoords(coords.m_row, GetNumberCols()+1));
                }
                else
                {
                    SetSelectingAnchor(wxSheetCoords(coords.m_row, 0));
                    block = wxSheetBlock(GetSelectingAnchor(), 1, GetNumberCols()+1);
                }

                // if you can edit the row label then don't select row until drag
                bool can_edit = CanEnableCellControl(coords);
                if (!add && HasSelection() &&
                    (SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                          block, false, false, &event) != EVT_VETOED))
                {
                    ClearSelection(true);
                }

                if (!can_edit)
                    HighlightSelectingBlock(block);

                SetMouseCursorMode(WXSHEET_CURSOR_SELECT_ROW, m_rowLabelWin);
            }
        }
    }
    else if ( event.LeftDClick() )
    {
        int row = YToEdgeOfGridRow(y);
        if ( row < 0 )
        {
            if ( ContainsRowLabelCell(coords) &&
                 (SendEvent(wxEVT_SHEET_LABEL_LEFT_DCLICK, coords, &event) == EVT_SKIPPED))
            {
                if (CanEnableCellControl(coords))
                {
                    m_waitForSlowClick = false;
                    ClearSelection(true);
                    EnableCellEditControl(coords);
                    if ( IsCellEditControlCreated() )
                        GetSheetRefData()->m_cellEditor.StartingClick(event);
                }
            }
        }
        else
        {
            // adjust row height depending on label text
            if (CanDragRowSize())
                AutoSizeRowLabelHeight( row );

            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_colLabelWin);
            m_dragLastPos  = -1;
        }
    }
    else if ( event.LeftUp() )
    {
        StopMouseTimer();
        SetCaptureWindow(NULL);

        if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
        {
            // Note: send event *after* doing default processing in this case
            if (DoEndDragResizeRowCol())
                SendCellSizeEvent( wxEVT_SHEET_ROW_SIZED, wxSheetCoords(m_dragRowOrCol, -1),
                                   GetRowHeight(m_dragRowOrCol), &event );
        }
        else if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_ROW) )
        {
            if (!GetSelectingBlock().IsEmpty())
            {
                bool add = event.ShiftDown();// || event.ControlDown();

                if (SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                         GetSelectingBlock(), true, add, &event) != EVT_VETOED)
                {
                    SelectRows(GetSelectingBlock().GetTop(), GetSelectingBlock().GetBottom(), add, true);
                    //tag-mks SetSelectingBlock(wxNullSheetBlock);
                }
            }
        }

        SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_rowLabelWin);
        m_dragLastPos  = -1;
        if (!m_keySelecting)
            SetSelectingAnchor(wxNullSheetCoords);

        // send after default processing, they can use own evt handler
        SendEvent(wxEVT_SHEET_LABEL_LEFT_UP, coords, &event);
    }
    else if ( event.RightDown() )
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);

        if ( ContainsRowLabelCell(coords) &&
	        (SendEvent(wxEVT_SHEET_LABEL_RIGHT_DOWN, coords, &event) == EVT_SKIPPED))
        {
            // no default action at the moment
        }
    }
    else if ( event.RightDClick() )
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);

        if ( ContainsRowLabelCell(coords) &&
	        (SendEvent(wxEVT_SHEET_LABEL_RIGHT_DCLICK, coords, &event) == EVT_SKIPPED))
        {
            // no default action at the moment
        }
    }
    else if ( event.RightUp() )
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);

        if ( ContainsRowLabelCell(coords) &&
	        (SendEvent(wxEVT_SHEET_LABEL_RIGHT_UP, coords, &event) == EVT_SKIPPED))
        {
            // no default action at the moment
        }
    }
    else if ( event.Moving() )
    {
        m_dragRowOrCol = YToEdgeOfGridRow( y );
        if ( m_dragRowOrCol >= 0 )
        {
            if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
            {
                // don't capture the mouse yet
                if ( CanDragRowSize()  &&
                    (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZE, wxSheetCoords(m_dragRowOrCol, -1),
                                       GetRowHeight(m_dragRowOrCol), &event) != EVT_VETOED) )
                {
                    SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW, m_rowLabelWin);
                }
            }
        }
        else if ( !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
        {
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_rowLabelWin);
        }
    }
}
void LimitTableSheet::RangeSelecting(wxSheetRangeSelectEvent &evt)
{
	if (bSelectingRows) 
		evt.Veto();
	
}

/** GetColRangeBestWidth
 *  returns the best column width for the designated rows
 *  (to_row is inclusive)
 *  we ignore the group rows, so pass back 0 if this is a
 *  group row we will replace with the default value
*/
int LimitTableSheet::GetColRangeBestWidth(int col, int from_row, int to_row) const
{
    LimitSheetTable* table = (LimitSheetTable*)GetTable();
    if(table == NULL)
    {
      return 0;
    }
    wxClientDC dc(m_gridWin);
    int bestWidth = 0;
    const int numRows = GetNumberRows();
    wxSheetCoords coords(from_row, col);
    for ( coords.m_row = from_row; coords.m_row <= to_row && coords.m_row < numRows; coords.m_row++ )
    {
      // ignore the group rows, we'll use default values over columns widths calculated from
      // group row headings
      if (table->GetSpannedBlocks() != NULL && table->GetSpannedBlocks()->Index(coords) !=  wxNOT_FOUND )
      {
        continue; // see if the next row has something
      }
      int width = GetCellBestSize(coords, &dc).GetWidth();

      if ( width > bestWidth )
          bestWidth = width;
    }
    return bestWidth;
}


/** AutoSizeColRange
 * Sizes the column based upon the best column width for
 * the designated rows.(to_row is inclusive)
 * 
 *  @returns the true if the column was resized
*/

bool LimitTableSheet::AutoSizeColRange(int col, int from_row, int to_row)
{
    bool uses_bestWidth = false;
    int bestWidth = GetColRangeBestWidth(col, from_row, to_row);

    if ( bestWidth == 0 )
    {
      // replace with the default value
      LimitSheetTable* table = (LimitSheetTable*)GetTable();
      if(table)
      {
        bestWidth = table->GetDefaultColWidth(col);
        if(bestWidth < 0)
        {
          bestWidth = wxSheet::GetDefaultColWidth();
        }
      }
    }
    else
    {
       bestWidth += 10; // leave some space around text
    }

    bestWidth = (bestWidth > 200) ? 200 : bestWidth;

    if (GetColWidth(col) != bestWidth)
    {
      SetColWidth(col, bestWidth);
    }
    return uses_bestWidth;
}


void LimitTableSheet::ValueChanged(wxSheetEvent &evt)
{
	wxMouseEvent event;
	event.SetEventObject(evt.GetEventObject());

	wxSheetCoords  coords = evt.GetCoords();
	bool force = true;
	//bool bhandled = false;
  // to keep the editor behavior more consistent with the LTX spreadsheet widget,
  // we do a little fiddling with the set-up here.
  LTXSheetCacheTable* table = (LTXSheetCacheTable*)GetTable();
  if(table)
  {
    wxSheetCellAttr attr = table->GetAttr(coords,wxSHEET_AttrAny);
    if(attr != wxNullSheetCellAttr && attr.HasRenderer())
    {
      wxSheetCellRenderer ren = attr.GetRenderer(this, coords);
      wxSheetCellRendererRefData* renRef = (wxSheetCellRendererRefData *)ren.GetRefData();

      // the first click once and active editor we have is the toggle (wxChoice) See if
      // that is the renderer that we have.
      if(renRef && renRef->IsKindOf(CLASSINFO(LtxSheetBoolRendererRefData)))
      {
        //bhandled = true; // for our purposes, this was handled.
        LtxSheetBoolRendererRefData* renderer = (LtxSheetBoolRendererRefData *)renRef;

        // if it's up to the mouse click to determine if the editor is created,
        // check it here
        if(!force)
        {
          wxRect cellRect = CellToRect(coords); //logical rectangle

          // if the renderer's rect doesn't contain the mouse click, then get out
          if(!renderer->HitTest(attr,cellRect, event.m_x, event.m_y))
            return ; // we handle anything that is a LtxSheetBoolRendererRefData
        }

        /// I'm trying to get to what is the hotspot and if mouse clicked then
        // activate cell's editor
        if(!IsCellEditControlCreated() )
        {
          // Enable the editor
          EnableCellEditControl(GetGridCursorCell());
          if( IsCellEditControlCreated() )
          {
            wxWindow * controlWindow = GetSheetRefData()->m_cellEditor.GetControl();
            if(controlWindow && controlWindow->IsKindOf(CLASSINFO(wxCheckBox)))
            {
              wxCheckBox * checkbox = (wxCheckBox*)controlWindow;
              wxRect rect = controlWindow->GetRect();

              // was the click with in the toggle button or some where else in the cell?
              if(rect.Contains(event.m_x, event.m_y))
              {

                bool value = checkbox->IsChecked();
                wxString strValue =  value  ? wxT("on") : wxT("off");

                if (SendEvent(wxEVT_SHEET_CELL_VALUE_CHANGING, coords, NULL, strValue, value ? 1 : 0) != wxSheet::EVT_VETOED)
                {
                  wxSheetTable *table = GetTable();
                  if (table && table->CanSetValueAs(coords, wxSHEET_VALUE_BOOL))
                      table->SetValueAsBool(coords, value);
                  else
                    table->SetValue( coords, strValue );

                  // send the click event into the editor
                  GetSheetRefData()->m_cellEditor.StartingClick(event);
                }
              }
            }
          }
        }
      }
    } // end LtxSheetBoolRendererRefData
  }
  return ;
}
void LimitTableSheet::RangeSelected(wxSheetRangeSelectEvent &evt)
{

	wxSheetRangeSelectEvent event = evt;
	
}

void LimitTableSheet::OnFind(wxFindDialogEvent& event) // find event handlers
{
  event.Skip();
    
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();

  wxString strInfo = "";
  bool bGoodInfo = FindHelper::OnFindReplaceInSheet(event, this, strInfo );
  if( frame )frame->UnisonStatusText(strInfo);

  if(!bGoodInfo)
  {
    dlg->SetInfoString(strInfo);
  } 
}


void LimitTableSheet::OnRowLabelLeftDown( wxSheetEvent& ev )
{
 	wxPoint point = ev.GetPosition();
 	// If from keyboard
 	if(point.x == -1 && point.y == -1) {
 		wxSize size = GetSize();
 		point.x = size.x / 2;
 		point.y = size.y / 2;
 	}
 	else {
 		point = ScreenToClient(point);
 	}
	


//	ShowLabelContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
	if (HasSelection() && bSelectingRows == false) {
		ClearSelection();
		bSelectingRows = true;
	}
	int row_num =  ev.GetCoords().GetRow();
	if (RowHasA(row_num,LimitSheetTable::COLLAPSIBLE) )
	{
			// Select the entire group.
		SelectAllRowsInGroup (row_num);
		bSelectingRows = true;

	}
	else
	{
		//if (HasSelection()==false) 
		if ((RowHasA(row_num,LimitSheetTable::COLLAPSIBLE) == false)||(RowHasA(row_num,LimitSheetTable::GROUP_HEADING_ROW) == false))
		{
		SelectRow (row_num, true, true);
		SetGridCursorCell (wxSheetCoords(row_num, 0));
		bSelectingRows = true;

		}
		ev.Skip(true);
	}
	bSelectingRows = true;

}


int LimitTableSheet::SelectAllRowsInGroup (int row_num)
{
	LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
  if(ltxTable == NULL){
    return 0;
  }

  PrivacyWrapper<UTL_LimitTable> tobj = ltxTable->GetObject();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  LimitTableSheetAdapter * adapter = (LimitTableSheetAdapter *)ltxTable->GetSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ||tobj == NULL){
    return 0;
  }
  LimitTableWindow* twin =GetLimitTableWindow();
  int cache_row = 0, cache_col = 0;
    if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }
  if(!adapter->SSCoordsToCacheCoords(row_num, 1, cache_row, cache_col))
    {
      return 0;
    }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col+1);
  if(cell == NULL){
	return 0;
  }
  int grp = cell->GetGroupId();


  int nrows = 0;
  bool isOpen = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if( tryShmLock ) // is the semaphore avaliable?
  {
		  nrows = tobj->GetNumCellRows(grp);
          isOpen = tobj->IsOpen(grp);
  }
  

  if (HasSelection() == true) {
	  ClearSelection();
	  return 0;
  }
  
  //int totRows = row_num+2 + nrows ; // skip the title bar
  
  if (isOpen == true) 
	  SelectRows(row_num, cache_row+nrows-1 , true,true); // skip group name and titlebar
  else
	  SelectRow(row_num); //just the group name
  
  return nrows;
}

void LimitTableSheet::OnRowLabelRightDown( wxSheetEvent& ev )
{
 	wxPoint point = ev.GetPosition();
 	// If from keyboard
 	if(point.x == -1 && point.y == -1) {
 		wxSize size = GetSize();
 		point.x = size.x / 2;
 		point.y = size.y / 2;
 	}
 	else {
 		point = ScreenToClient(point);
 	}
	


	ShowLabelContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}


/** ChangeState_no_sem - sets the particular group to the
 *  desited state and updates the landmarks and the
 *  limittable object
 * 
 *  @return group row's cache_row, -1 if error */
int LimitTableSheetAdapter::ChangeState_no_sem(PrivacyWrapper<UTL_LimitTable> lobj,int grp, int state)
{
  int cache_row = -1;
  LTLandmarks* landmarks = GetDisplayWrapper();
  if(lobj && landmarks)
  {
    if(state && !lobj->IsOpen(grp))
    {
      lobj->Open(grp);
    }
    else if (!state && lobj->IsOpen(grp))
    {
      lobj->Close(grp);        
    }
    else
    {
      LTDisplayGroup* groupPtr = landmarks->GetDisplayGroup(grp);
      if(groupPtr == NULL){return cache_row;}
      return groupPtr->GetCacheRow();
    }
    cache_row = landmarks->SetState(grp, state);
  }
  return cache_row;
}

/** UpdateState - refreshes the table's view of the
 *  open/closed state of the groups
 * 
 *  @param state 0=close, 1=open 0=closed
 *  @param grp that target group to start at.
 */
void LimitTableSheet::UpdateState(int state, int grp)
{
  LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }
  PrivacyWrapper<UTL_LimitTable> lobj = ltxTable->GetObject();
  LimitTableSheetAdapter * adapter = ltxTable->GetLimitTableSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();

  if(adapter == NULL || cacheTable == NULL || lobj == NULL || adapter->GetLandmarks() == NULL) {
    return;
  }

  LTLandmarks * landmarks = adapter->GetLandmarks();

  // if boolean expression then check the string and toggle if no user setting
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock )
  {
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
 
  bool change_state = lobj->IsOpen(grp);
  int cache_row = landmarks->SetState(grp, change_state);
  if(cache_row >= 0)
  {
    // really, all I need to do is change the icon of the changed group
    cacheTable->ZapCell(cache_row, 0);
  }

  // rows have changed, so the spanning changes.
  adapter->makeSpans();
  adapter->applySpanning();

  // the sheet cache attributes. since things have moved around, get
  // rid of them.
  ClearAttrCache();

  // update the number of rows (and columns)
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);

  if(state)
  {
     // apply the column widths based on what we see now
    ltxTable->ApplyColumnWidths();
  }
  // adjust the scroll bars in case we've added more sheet rows
  AdjustScrollbars();

  // If you use Refresh() here, for some reason not all of the cells are redraw/created.
  // when you have multiple tools up ???
  Update();
}

/** ChangeGroupState either toggles the state of the row
 *  denoted by ss_row if ss_row != -1 otherwise it
 *  either closes all or opens all of the groups */
void LimitTableSheet::ChangeGroupState(int ss_row, LT_STATE_CHANGE state)
{
  LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
  if(ltxTable == NULL){return;}

  // get the cell and see what's in it
  PrivacyWrapper<UTL_LimitTable> lobj = ltxTable->GetObject();
  LimitTableSheetAdapter * adapter = ltxTable->GetLimitTableSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();

  if(adapter == NULL || cacheTable == NULL || lobj == NULL || adapter->GetLandmarks() == NULL) {
    return;
  }

  LTLandmarks * landmarks = adapter->GetLandmarks();

  // if boolean expression then check the string and toggle if no user setting
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock )
  {
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
 
  int start_group = 0;
  int num_groups_to_do = landmarks->GetNumGroups();
  if(ss_row != -1)
  {
    start_group = landmarks->FindDisplayGroupIndex(ss_row);
    if(start_group < 0)
    {
      // this would be a programming error, but it did happen so protect from crashing.
      return;
    }
    num_groups_to_do = start_group + 1;
  }

  bool needs_col_width_update = false;
  for(int grp = start_group; grp < num_groups_to_do; grp++)
  {
    bool change_state = state == LT_STATE_TOGGLE ? !lobj->IsOpen(grp) : state == LT_STATE_OPEN ? true : false;
    if(change_state)
    {
      needs_col_width_update = true;
    }
    int cache_row = adapter->ChangeState_no_sem(lobj,grp, change_state);
    if(cache_row >= 0)
    {
      // really, all I need to do is change the icon of the changed group
      cacheTable->ZapCell(cache_row, 0);
    }
  }

  // rows have changed, so the spanning changes.
  adapter->makeSpans();
  adapter->applySpanning();

  // the sheet cache attributes. since things have moved around, get
  // rid of them.
  ClearAttrCache();

  // update the number of rows (and columns)
  if (ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll))
  if(needs_col_width_update )
  {
    ltxTable->ApplyColumnWidths();
  }

  // adjust the scroll bars in case we've added more sheet rows
  AdjustScrollbars();

  // If you use Refresh() here, for some reason not all of the cells are redraw/created.
  // when you have multiple tools up ???
  Update();
}


static bool bShowingHypTip = false;
static bool bDismissHypTip = false;
void LimitTableSheet::OnCellLeftUp( wxSheetEvent& event )
{
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }

  // you need this check or the double click to the bin icon will try to 
  // toggle the group
  if(isGroupRow(event.GetCoords().GetRow()))
  {
    ChangeGroupState(event.GetCoords().GetRow(), LT_STATE_TOGGLE);
  }
}

bool LimitTableSheet::isGroupRow(int ss_row)
{
  LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
  if(ss_row >= 0 && ltxTable && ltxTable->GetLimitTableSheetAdapter())
  {
    // get the cell and see what's in it
    LimitTableSheetAdapter * adapter = ltxTable->GetLimitTableSheetAdapter();
    LTLandmarks * landmarks = adapter->GetLandmarks();
    if(landmarks)
    {
      // if the ss_row exactly matches a group's start_ss_row, then the
      // group index will not be wxNOT_FOUND
      return (landmarks->FindDisplayGroupIndex(ss_row) != wxNOT_FOUND);
    }
  }
  return false;
}

void LimitTableSheet::OnCellLeftDClick ( wxSheetEvent& ev )
{
	if((m_tmr!= NULL)&& m_tmr->IsRunning())
	{
    m_tmr->Stop();
	}
	bSelectingRows = false;
	//SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
	ev.Skip(false);
	//ev.Skip (true);
}

void LimitTableSheet::OnCellRightDown( wxSheetEvent& ev )
{
	wxPoint point = ev.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

	ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}



bool LimitTableSheet::RowHasA (int row, int flags)
{
	LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
	if(ltxTable == NULL )
		return false;
	
	int numCells = ltxTable->GetObject()->GetMaxNumCellCols();
	CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
	LimitTableSheetAdapter * adapter = (LimitTableSheetAdapter*)ltxTable->GetSheetAdapter();
	
	if(cacheTable == NULL || adapter == NULL)
		return false;
	int cache_row = 0, cache_col = 0;
	for (int col = 0; col < numCells; col++) 
	{
		if(true ==adapter->SSCoordsToCacheCoords(row, col, cache_row, cache_col))
		{
			CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
			if(ltxTable->HasA(cell,(LimitSheetTable::SpecialCellAttributes)flags)== true)
				return true;
		}
	}
	return false;
}
void LimitTableSheet::ShowLabelContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
	LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
	if(ltxTable == NULL || eventWindow == NULL ){
	  return;
	}

	CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
	LimitTableSheetAdapter * adapter = (LimitTableSheetAdapter*)ltxTable->GetSheetAdapter();

	if(cacheTable == NULL || adapter == NULL){
		if (!IsRowLabelCell(coords))
			return;
	}

	int cache_row = 0, cache_col = 0;
	if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
		if (!IsRowLabelCell(coords)) 
			return;
	}
	CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
	CacheCellWx *cellForEntireRow = cacheTable->GetCell(cache_row,0);

	if(cell == NULL){
		if (!IsRowLabelCell(coords)) 
			return;
	}

	
	//LimitTableDocument *tdoc = NULL;
	LimitTableWindow   *twin = GetLimitTableWindow();
	if(twin)
	{
	  LimitTableView *view = (LimitTableView*)twin->GetView();
	  /*if(view)
	  {
		tdoc = (LimitTableDocument *)view->GetDocument();
	  }*/
	}

	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
	bool canExecGhost = UnisonCanExecGhost();   // must be READY
	bool compileInProgress = UnisonCompileInProcess();

	bool isLast = ltxTable->HasA(cell, LimitSheetTable::FAKE_LAST_ROW);

	// set up the sheet context prior to causing the menu event
	m_context_point = pos; // point where the context menu was popped.
	m_context_coords = coords; // coords where the context menu was popped.

	//bool isSelecting = AdjustRightMouseSelection(m_context_coords);
	bool bMultiRowSel = false;
	// we need to disable certain menu items if multiple rows are selected
	// how dowe findout if multiple rows are selected ?
	// 
	// 
	{
		bool isSelecting = false;
		
		wxSheetSelection * sel = GetSelection();
		if(sel && sel->HasSelection())
		{
			wxSheetBlock block = sel->GetBoundingBlock() ;
			int ht = block.GetHeight();
			if (ht > 1) {
				bMultiRowSel = true;
			}

			
		}
	}
	
   if (IsRowLabelCell(coords))
  {

	  int row_num = coords.GetRow();
	  if (RowHasA(row_num,LimitSheetTable::COLLAPSIBLE|LimitSheetTable::GROUP_HEADING_ROW) )
	  {
		wxMenu menu;
		menu.SetTitle (_T("Row Label Operations"));
		
		wxMenuItem* item ;

 		item = menu.Append( IDE_LT_GROUP_CUT,  _T("Cut Group"));
 		menu.Enable(item->GetId(),  canAccessSharedMemory );

		item = menu.Append( IDE_LT_GROUP_COPY, _T("Copy Group"));
		menu.Enable(item->GetId(), canAccessSharedMemory );

		item = menu.Append( IDE_LT_GROUP_PASTE, _T("Paste Group"));
		menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));

		eventWindow->PopupMenu(&menu, pos.x, pos.y);
		return;
	  }
 	  wxMenu menu;
	  wxMenuItem* item ;
	  menu.SetTitle (_T("Row Label Operations"));

	  item = menu.Append( IDE_LT_GROUP_START, _T("Group Start"));
	  menu.AppendSeparator();

	  item = menu.Append( IDE_LT_ROW_CUT,  "Cut Row(s)");
	  menu.Enable(item->GetId(),  canAccessSharedMemory );
	  item = menu.Append( IDE_LT_ROW_COPY, _T("Copy Row(s)"));
	  menu.Enable(item->GetId(), canAccessSharedMemory );
	  item = menu.Append( IDE_LT_ROW_PASTE, _T("Paste Row(s)"));
	  menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));
	  item = menu.Append( IDE_LT_INSERT_COPIED_CELLS, _T("Insert Copied Row(s)"));
	  menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));
	  menu.AppendSeparator();

	  if (bMultiRowSel == false) 
	  {
		  item = menu.Append( IDE_LT_ROW_INSERT, _T("Insert Before"));
		  menu.Enable(item->GetId(), canExecGhost && !compileInProgress );
		  item = menu.Append( IDE_LT_ROW_APPEND, _T("Insert After"));
		  menu.Enable(item->GetId(), canExecGhost && !compileInProgress );
	  }

	  item = menu.Append( IDE_LT_ROW_DELETE, _T("Delete Row(s)"));
	  menu.Enable(item->GetId(), canExecGhost );

	  eventWindow->PopupMenu(&menu, pos.x, pos.y);
	  return;
   }

}
void LimitTableSheet::AddDefaultMenuItems(LimitTableDocument* doc, wxMenu *menu, bool bSpecialFlag)
{
	wxMenuItem *item ;
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
	bool canExecGhost = UnisonCanExecGhost();   // must be READY
	bool compileInProgress = UnisonCompileInProcess();
	// to cut or copy, you must have something there.
// 	item = menu->Append( IDE_UTEST_CUT, _T("Cut"));
// 	menu->Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && bSpecialFlag);

	item = menu->Append( IDE_LT_GROUP_START, _T("Group Start"));
	menu->AppendSeparator();
	
	item = menu->Append( IDE_LT_ROW_INSERT, _T("Insert LimitStruct"));
	menu->Enable(item->GetId(), canExecGhost && !compileInProgress );
	item = menu->Append( IDE_LT_ROW_APPEND, _T("Append LimitStruct"));
	menu->Enable(item->GetId(), canExecGhost && !compileInProgress );
	item = menu->Append( IDE_LT_ROW_DELETE, _T("Delete LimitStruct"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress );
    menu->AppendSeparator();

    // this is where the Limitable Extensions go
    item = menu->Append( IDE_LT_INSERT_QA_LIMIT_COLUMNS, _T("Insert QA Limits"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress && doc && !doc->HasQALimitSet());
    item = menu->Append( IDE_LT_MORE_LIMIT_COLUMNS, _T("Add More Limits"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress );

    item = menu->Append( IDE_LT_INSERT_SKIPPING_COLUMN, _T("Insert Skipping Column"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress && doc && !doc->HasSkippingCol());
    item = menu->Append( IDE_LT_INSERT_SAMPLING_COLUMNS, _T("Insert Sampling Columns"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress && doc && !doc->HasSamplingCols());

	menu->AppendSeparator();

	item = menu->Append( CUT_MENU_ID, _T("Cut"));
	menu->Enable(item->GetId(), canAccessSharedMemory && bSpecialFlag);
	item = menu->Append( COPY_MENU_ID, _T("Copy"));
	menu->Enable(item->GetId(), canAccessSharedMemory && bSpecialFlag);
	item = menu->Append( PASTE_MENU_ID, _T("Paste"));
	menu->Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));
	
}
void LimitTableSheet::EndShowingHyperlinkTips(wxPoint pt,wxString strDups)
{
	wxColour purple;
	purple.Set(225,225,255);
	 if(m_PopupMsg == NULL)
		 m_PopupMsg = new SingleLinePopup (this, wxDefaultPosition, wxColour("BLUE"),purple);//wxColour("PALE GREEN"));
	 m_PopupMsg->SetCellLocation(m_context_coords,m_context_point);
	 //m_PopupMsg->Move(pos.x,pos.y,wxSIZE_USE_EXISTING);

	 m_PopupMsg->Move(pt.x,pt.y,wxSIZE_USE_EXISTING);
	 m_PopupMsg->SetString (strDups);
	 m_PopupMsg->SetCallback(HyperLinkCB);

	 //m_PopupMsg->Popup(pos, this);
	 m_PopupMsg->Show(true);
	 m_PopupMsg->Refresh();

}
void LimitTableSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{

	  LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
	  if(ltxTable == NULL || eventWindow == NULL ){
		return;
	  }
	
	  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
	  LimitTableSheetAdapter * adapter = (LimitTableSheetAdapter*)ltxTable->GetSheetAdapter();
	
	  if(cacheTable == NULL || adapter == NULL){
 		  if (!IsRowLabelCell(coords))
 			  return;
	  }
	
	  int cache_row = 0, cache_col = 0;
	  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	  {
		  if (!IsRowLabelCell(coords)) 
			  return;
	  }
	  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
	  CacheCellWx *cellForEntireRow = cacheTable->GetCell(cache_row,0);
	   
	  if(cell == NULL){
		  if (!IsRowLabelCell(coords)) 
			  return;
	  }
	
	  LimitTableDocument *tdoc = NULL;
	  LimitTableWindow   *twin = GetLimitTableWindow();
	  if(twin)
	  {
		LimitTableView *view = (LimitTableView*)twin->GetView();
		if(view)
		{
		  tdoc = (LimitTableDocument *)view->GetDocument();
		}
	  }
	
	  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
	  bool canExecGhost = UnisonCanExecGhost();   // must be READY
	  bool compileInProgress = UnisonCompileInProcess();
	
	  bool isLast = ltxTable->HasA(cell, LimitSheetTable::FAKE_LAST_ROW);
	
	  // set up the sheet context prior to causing the menu event
	  m_context_point = pos; // point where the context menu was popped.
	  m_context_coords = coords; // coords where the context menu was popped.
	
	  bool isSelecting = AdjustRightMouseSelection(m_context_coords);
	   
	 if (IsRowLabelCell(coords))
	{

		int row_num = coords.GetRow();
		if (RowHasA(row_num,LimitSheetTable::COLLAPSIBLE|LimitSheetTable::GROUP_HEADING_ROW) )
		{
	 // 01-03-2012 MEM talked with Ian and there was no immediate need for this. Since the object doesn't 
      // support Cut Group, Copy Group, Paste Group, we're removing for now.

		 return;
		}
		wxMenu menu;
		menu.SetTitle (_T("Row Label Operations"));

		wxMenuItem* item = menu.Append( IDE_LT_GROUP_START, _T("Group Start"));
		menu.AppendSeparator();
		wxString str = wxString::Format("Cut Row(%d)",coords.GetRow());
		item = menu.Append( IDE_LT_ROW_CUT,  str);
		menu.Enable(item->GetId(),  canAccessSharedMemory );
		item = menu.Append( IDE_LT_ROW_COPY, _T("Copy Row(s)"));
		menu.Enable(item->GetId(), canAccessSharedMemory );
		item = menu.Append( IDE_LT_ROW_PASTE, _T("Paste Row(s)"));
		menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));
		item = menu.Append( IDE_LT_INSERT_COPIED_CELLS, _T("Insert Copied Row(s)"));
		menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));

		menu.AppendSeparator();

		AddDefaultMenuItems (tdoc, &menu);
		eventWindow->PopupMenu(&menu, pos.x, pos.y);
		return;
     }

	else 
	  if(
		 (ltxTable->HasA(cell, LimitSheetTable::COLLAPSIBLE))||
		 ((cellForEntireRow != NULL)&&(ltxTable->HasA(cellForEntireRow,LimitSheetTable::COLLAPSIBLE)))
		)
	  {
		  wxMenu menu;
		  menu.SetTitle (_T("Group Operations"));
		  wxMenuItem* item = menu.Append( IDE_LT_GROUP_CHANGE_NAME, _T("Change Name..."));
		menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isSelecting);
	
		item = menu.Append( IDE_LT_GROUP_DELETE, _T("Delete Group..."));
		menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isSelecting);
		menu.AppendSeparator();
	
		item = menu.Append( IDE_LT_ROW_INSERT, _T("Insert LimitStruct Before"));
		menu.Enable(item->GetId(), canExecGhost && !compileInProgress );
	
		item = menu.Append( IDE_LT_ROW_APPEND, _T("Append LimitStruct"));// used append instead of insert after - more obvious
		menu.Enable(item->GetId(), canExecGhost && !compileInProgress );
	
	
		//bool hasTestClipboard = false;
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

		/*if(tryShmLock)// is the semaphore avaliable?)
		{
		  hasTestClipboard = !UTL_UTestBlockClipboard::IsEmpty();
		}*/
		eventWindow->PopupMenu(&menu, pos.x, pos.y);
	  }
	  else if(cell->FetchCellCacheType() == WX_EXPR_CELL)
	  {
		  ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
		  wxMenu menu;
		  menu.SetTitle (_T("Block Expression")); 
		wxMenuItem* item = NULL;
	
		if(exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
		{
		  item = menu.Append( IDE_UTEST_EXAMINE, _T("Examine..."));
		  menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists()&& !isSelecting);
		}
	
	
		item = menu.Append( IDE_UTEST_FIND, _T("Find..."));
		menu.Enable(item->GetId(), canAccessSharedMemory &&  !isSelecting);
	
	
		  item = menu.Append( IDE_UTEST_EXPR, _T("Expr..."));
		menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists() && !isSelecting);
		menu.AppendSeparator();
	
// 		// to cut or copy, you must have something there.
// 		item = menu.Append( IDE_UTEST_CUT, _T("Cut"));
// 		menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && exprCell->FetchCellExprExists());
// 		item = menu.Append( IDE_UTEST_COPY, _T("Copy"));
// 		menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists());
// 		item = menu.Append( IDE_UTEST_PASTE, _T("Paste"));
// 		menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));
		AddDefaultMenuItems (tdoc, &menu, exprCell->FetchCellExprExists());
// 		if(ltxTable->HasA(cell, LimitSheetTable::ARRAY_OF_GROUP))
// 		{
// 		  menu.AppendSeparator();
//
// 		  item = menu.Append( IDE_LT_ROW_INSERT, _T("Insert Row"));
// 		  menu.Enable(item->GetId(), canExecGhost && !compileInProgress );
// 		  item = menu.Append( IDE_LT_ROW_APPEND, _T("Append Row"));
// 		  menu.Enable(item->GetId(), canExecGhost && !compileInProgress );
// 		  item = menu.Append( IDE_LT_ROW_DELETE, _T("Delete Row"));
// 		  bool lastRow = ltxTable->HasA(cell, LimitSheetTable::FAKE_LAST_ROW);
// 		  menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !lastRow );
// 		}
		eventWindow->PopupMenu(&menu, pos.x, pos.y);
	  }
	  else if( ltxTable->HasA(cell, LimitSheetTable::ARRAY_OF_GROUP)
			&& ltxTable->HasA(cell, LimitSheetTable::VALUE_STRING) )
	  {
		 wxMenu menu;
	wxMenuItem* item = NULL;
	
		if(((ltxTable->HasA(cell, LimitSheetTable::ARRAY_OF_GROUP))
			&& (cache_col == 0)))
		 {
	
			menu.SetTitle (_T("Row Operations")); 
			AddDefaultMenuItems(tdoc, &menu, strlen(cell->FetchCellDisplayStr()));
		 }
		else
		{
			menu.SetTitle (_T("Cell operations")); 
			AddDefaultMenuItems(tdoc, &menu, strlen(cell->FetchCellDisplayStr()));
		}
		eventWindow->PopupMenu(&menu, pos.x, pos.y);
	  }
	  else if(cell->FetchCellCacheType() == WX_OBJECT_CELL
				&& ltxTable->HasA(cell, LimitSheetTable::PARAM_VALUE_ROW)) 
	  {
		wxMenu menu;
		wxMenuItem* item = NULL;
		menu.SetTitle (_T("Object Entry")); 
		item = menu.Append( IDE_UTEST_EXAMINE, _T("Examine..."));
		menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting);
		item = menu.Append( IDE_UTEST_FIND, _T("Find..."));
		menu.Enable(item->GetId(), canAccessSharedMemory &&  !isSelecting);
		menu.AppendSeparator();
		
		AddDefaultMenuItems(tdoc, &menu);
		eventWindow->PopupMenu(&menu, pos.x, pos.y);
		
	  }
      else if (ltxTable->HasA(cell, LimitSheetTable::GROUP_HEADING_ROW))
      {
        wxMenu menu;
    	wxMenuItem *item ;
    	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    	bool canExecGhost = UnisonCanExecGhost();   // must be READY
    	bool compileInProgress = UnisonCompileInProcess();

        menu.SetTitle (_T("LimitTable Extensions")); 

        // this is where the Limitable Extensions go
        item = menu.Append( IDE_LT_INSERT_QA_LIMIT_COLUMNS, _T("Insert QA Limits"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && tdoc && !tdoc->HasQALimitSet());
        item = menu.Append( IDE_LT_MORE_LIMIT_COLUMNS, _T("Add More Limits"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress );

        item = menu.Append( IDE_LT_INSERT_SKIPPING_COLUMN, _T("Insert Skipping Column"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && tdoc && !tdoc->HasSkippingCol());
        item = menu.Append( IDE_LT_INSERT_SAMPLING_COLUMNS, _T("Insert Sampling Columns"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && tdoc && !tdoc->HasSamplingCols());

        eventWindow->PopupMenu(&menu, pos.x, pos.y);
	  }
	
  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}



bool LimitTableSheet::DeleteSelectedRows(PrivacyWrapper<UTL_LimitTable> tobj)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	if( tryShmLock ) // is the semaphore avaliable?
	{
		list<GRP_ROW> rowsToDel;
		
		LTXSheetCacheTable* ltxCacheTable = GetCacheTable();
		if ( ltxCacheTable == NULL){return false;}
		LimitSheetTable *ltxTable = (LimitSheetTable*)GetTable();
		SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
		CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
    
		wxSheetSelection sel;
		if (GetSelection())
		sel = *GetSelection();
		wxSheetCoords cell;
		wxString strCells;
		int lastDeletedRow = -1;
		int nCount = sel.GetCount();
		
		if (nCount < 1) 
		{
			// 	contiguous block selection 
			// so we have to find out the first and last rows of the block
			// and delete each row in reverse order.
			// 
			sel = GetEffectiveSelection();
			nCount = sel.GetCount();
		}
		
		wxSheetSelectionIterator selIter(sel,wxSHEET_SELITER_REVERSE);
		int grp ;
		int spare3;// = cell->GetSpare3();
		int arow;
		
		while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
		{
			
			if ((adapter == NULL)) {
				return false;
			}
			int cache_row = 0, cache_col = 0;
			int row = cell.m_row ;
			int col = cell.m_col;
			if(!adapter->SSCoordsToCacheCoords(row, cell.m_col, cache_row, cache_col))
			{
				// continue to the rest of ze cells. 
				continue;
			}
		
			// get the cell and see what's in it
			CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
			if(cell == NULL){
				continue;
			}
			grp = cell->GetGroupId(); // grp =group id.
            arow = EXTRACT_ROW(cell);

			if (arow != lastDeletedRow) 
			{
				rowsToDel.push_back(GRP_ROW(grp,arow));
				lastDeletedRow = arow;
				
			}
		}
		while (rowsToDel.size ()> 0)
		{
			{
				GRP_ROW rec = rowsToDel.front();
				tobj->DeleteCellRow(rec.grp,rec.row);
			}
			rowsToDel.pop_front();		
		}

    // this is just so we can get the cursor in the right place.
    selIter.Reset(wxSHEET_SELITER_FORWARD);
    wxSheetCoords from;
		if(selIter.GetNext(from) == wxSHEET_SELITER_GET_LEFTTOP)
      DeleteRows(from.GetRow(), nCount);

	}
	return true;
}
bool LimitTableSheet::CutRows2( PrivacyWrapper<UTL_LimitTable> tobj )
{
	bool bRet = false;
	// copy row contents
	bRet = CopyRows2(false);

	// delete selected rows 
	bRet = DeleteSelectedRows(tobj);
	return bRet;
	
}
bool LimitTableSheet::CopyRows2(bool pre_cut)
{
	LTXSheetCacheTable* ltxTable = GetCacheTable();
	 if ( ltxTable == NULL){return false;}
	 wxPairArrayIntPairArraySheetString &copiedData = GetSheetRefData()->m_copiedData.GetData();
	 copiedData.Clear();

	 bool copy_success = true;
	 ltxTable->BeginCopy(); // make sure you don't return from here unless we EndCopy

	 wxSheetSelection sel;
	 if (GetSelection())
	   sel = *GetSelection();
 	int n= sel.GetCount();
	if (n < 1) {
		sel = GetEffectiveSelection(true, true);
	}

	 wxSheetSelectionIterator selIter(sel);
    wxSheetCoords cell;
	wxString strCells;
    while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
	{
		copiedData.GetOrCreateValue(cell.m_row).Add(cell.m_col, GetCellValue(cell));
	}
	copy_success = DoCopyInternalSelectionToClipboard();

	 ltxTable->EndCopy();
	 return copy_success;
}
//global???
void LimitTableSheet::ChangeGroupName(wxString &currName)
{

	ChangeNameDialog dlg (this, wxID_ANY, "Change Group Name", "Enter Group Name", currName);
  SharedMemory::reverse_lock reverseShmLock;
	if (dlg.ShowModal()== wxID_OK)
	{
		currName = dlg.newName;
		
	}
	
}
bool LimitTableSheet::DoCopyCurrentSelectionToClipboard(bool copy_cursor, const wxChar& colSep)
{
    if (DoCopyCurrentSelectionToInternalSelection(copy_cursor))
    return DoCopyInternalSelectionToClipboard(colSep);
    return false;
}
bool LimitTableSheet::DoCopyCurrentSelectionToInternalSelection(bool copy_cursor)
{
    wxPairArrayIntPairArraySheetString &copiedData = GetSheetRefData()->m_copiedData.GetData();
    copiedData.Clear();

    wxSheetSelection sel = GetEffectiveSelection(copy_cursor, false);
	int n= sel.GetCount();

	if(sel.GetCount() != 1)
    {
      return false;
    }

    wxSheetSelectionIterator selIter(sel);
    wxSheetCoords cell;
	wxString strCells;
    while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
	{
		copiedData.GetOrCreateValue(cell.m_row).Add(cell.m_col, GetCellValue(cell));
	}
	
    return copiedData.GetCount() > 0;
}

wxSheetSelection LimitTableSheet::GetEffectiveSelection(bool copy_cursor,bool bEntireRow /* - false*/)
{
  wxSheetSelection sel;
  if (GetSelection())
    sel = *GetSelection();
  
  if (!GetSelectingBlock().IsEmpty())
    sel.SelectBlock(GetSelectingBlock());
  
  // regardless whether it has a selection, add the gridcursor cell to the selection.
  // if not already there
  if (copy_cursor && ContainsGridCell(GetGridCursorCell()))
  {
    if (!sel.Contains(GetGridCursorCell()))
	{
		if (bEntireRow == false) {
			sel.SelectBlock(wxSheetBlock(GetGridCursorCell(), 1, 1));
		}
		else
			sel.SelectBlock(wxSheetBlock(GetGridCursorCell(), 1, GetNumberCols()));
	}
  }
  sel.SetBoundingBlock(wxSheetBlock(0, 0, GetNumberRows(), GetNumberCols()));
  return sel;
}
void LimitTableSheet::InsertCopiedCells(int grp, int row)
{
	  LimitSheetTable* ltxSheetTable = (LimitSheetTable*)GetTable();
	  if(ltxSheetTable == NULL){
		return;
	  }
	
	  PrivacyWrapper<UTL_LimitTable> tobj = ltxSheetTable->GetObject();
	  if(tobj == NULL){
		return;
	  }
	  LTXSheetCacheTable* ltxCacheTable = GetCacheTable();
	  if ( ltxCacheTable == NULL ){
		return;
	  }

      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	// make sure data on the clipboard is text data
	if ( wxTheClipboard->Open() && tryShmLock)
	{
		wxSheetSelection sel;
		if (GetSelection())
		  sel = *GetSelection();


	  if ( wxTheClipboard->IsSupported( wxDF_TEXT ))
	  {
		// send command to paste data into cell, use the command processor for undo capability
		LTXTextDataObject clipData;
		if ( wxTheClipboard->GetData (clipData) )
		{
		  int nRows = 0, nCols = 0;
		  wxArrayString cellValues;
		  wxString clipString = clipData.GetText(); 	  
		  wxStringTokenizer clipRowTokenizer (clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
 
			while ( clipRowTokenizer.HasMoreTokens() )
			{
				nCols = 0;
				wxStringTokenizer clipCellTokenizer (clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
				while ( clipCellTokenizer.HasMoreTokens() )
				{

				  int idx = cellValues.Add ( clipCellTokenizer.GetNextToken() );
				  nCols++;
				}
				if (nCols > 0) {
					nRows++;
				}
			}

			// why does this help ???
			if (row > 0) 
				row -= 1;
			

			for (int i = 0; i < nRows; i++) 
			{
				if (tobj != NULL) 
				{
					tobj->AddLimit(grp,row );
					
				}
            }

 			wxSheetSelection sel;
			wxSheetBlock block = wxSheetBlock(GetGridCursorRow()+1, 0, nRows, nCols);
			sel.SelectBlock(block);
			if (tobj != NULL) 
			{
				ltxCacheTable->SetValue(block,cellValues);
				
			}

		}
	  }
	  wxTheClipboard->Close();
	}
  ltxSheetTable->Rebuild(true);
//  GetLimitTableWindow()->DoRefresh(0);
}
void LimitTableSheet::PasteRow()
{
  LTXSheetCacheTable* ltxTable = GetCacheTable();
  if ( ltxTable == NULL ){
    return;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  // make sure data on the clipboard is text data
  if ( wxTheClipboard->Open()&& tryShmLock)
  {
    if ( wxTheClipboard->IsSupported( wxDF_TEXT ))
    {
      // send command to paste data into cell, use the command processor for undo capability
      LTXTextDataObject clipData;
      if ( wxTheClipboard->GetData (clipData) )
      {
        int nRows = 0, nCols = 0;
        wxArrayString cellValues;
        wxString clipString = clipData.GetText();
        wxStringTokenizer clipRowTokenizer (clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
        while ( clipRowTokenizer.HasMoreTokens() )
        {
          nCols = 0;
          wxStringTokenizer clipCellTokenizer (clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
          while ( clipCellTokenizer.HasMoreTokens() )
          {
            cellValues.Add ( clipCellTokenizer.GetNextToken() );
            nCols++;
          }
          nRows++;
        }
  
        wxSheetSelection sel = GetEffectiveSelection(true,true);
        wxSheetBlock grp = sel.GetBlock(0);
		int n = sel.GetCount();
        if(sel.GetCount() == 1 && nRows == grp.GetHeight() )//&& nCols == grp.GetWidth())
        {
          ltxTable->SetValue (grp, cellValues);
        }
        else
        {
           UnisonSetStatusText(wxString::Format ( "Selected region of %d rows and %d cols did not match clipboard data with %d rows and %d cols", 
                                                       grp.GetHeight(), grp.GetWidth(), nRows, nCols));
        }
      }
    }
    else
    {
      UnisonSetStatusText(wxString::Format ("There is no text on the clipboard to paste."));
    }
    wxTheClipboard->Close();
  }
}

void LimitTableSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
 	  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
 	  {
 		event.Skip(true);
 		return;
 	  }
	  LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
	  if(ltxTable == NULL){
		return;
	  }
	
	  PrivacyWrapper<UTL_LimitTable> tobj = ltxTable->GetObject();
	  if(tobj == NULL){
		return;
	  }
	
	  // get the cell and see what's in it
	  SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
	  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
	
	  if ((adapter == NULL)) {
		  return;
	  }
	  int cache_row = 0, cache_col = 0;
	  if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
	  {
		return;
	  }
	 
	  // get the cell and see what's in it
	  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
	  if(cell == NULL){
		return;
	  }
	  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	
	  if( !UnisonCanAccessSharedMemory() )
	  {
		if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
		wxLogMessage(wxT("Cannot access object while system is busy."));
		return;
	  }
	// now, figure out what's in the cell to look at
	  const BaseSymbol *what = NULL;
	  //ev_type what_type = EV_NOTHING;
	  const char * cell_value = cell->FetchCellString(ev_ShowValue);
	  const char * cell_expr = cell->FetchCellString(ev_ShowExpr);
      Expr * ee = NULL;
        int grp = cell->GetGroupId(); // grp =group id.
        int row = EXTRACT_ROW(cell);
        int col = EXTRACT_COL(cell);

      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	  // why is the semaphore handling so complex in this function? b/c we must not
	  // keep the semaphore while we have a dialog up!
	  if(tryShmLock ) // is the semaphore avaliable?
	  {
        UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );
        ee = foo.GetExpr();

		what = TR_FindSymbol( cell_value );
		/*if(what)
		{
		  what_type = what->GetType();
		}*/

    	  UTL_ToolCellData cellData = tobj->GetCellData( grp, row , col );
    	  UTL_ToolCellInfo::CellType celltype = cellData.GetCellType();

    	  // if boolean expression then check the string and toggle if no user setting
    	  ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
    	  if(cell->FetchCellCacheType() == WX_EXPR_CELL 
    		 && exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
    	  {
    	
    		if(UnisonCompileInProcess())
    		{
    		  UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
    		  return;
    		}
    	
    		const char * expr_str = (cell_expr && *cell_expr) ? cell_expr : cell_value;
    	      if( expr_str )
              {
                // if there is an existing expression
                if (ee) 
                {
                  //  if the expression is an output expression
                  if (ee->IsStatusFlagSet(OUTPUT_EXPR))
                  {
                    if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that defined as output expression.")); 
                  }
                  else 
                  {
                    if ( (strcmp(expr_str, "")  == 0) || (strcasecmp(expr_str, "FALSE") == 0) ) 
                    { // if empty or false then set it to true
                      ltxTable->SetValue(event.GetCoords(), "TRUE");
                    }
                    else if ( strcasecmp(expr_str, "TRUE") == 0 )
                    {  // if currently True then set to False
                      ltxTable->SetValue(event.GetCoords(), "FALSE");
                    }
                    else
                    {
                      if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that have user changes."));
                    }
                  }
                }                
                else
                {
                  // no expression defined yet, default it to TRUE
                  ltxTable->SetValue(event.GetCoords(), "TRUE");
                }
              }
    		  else
    		  {
    		    if(frame)frame->UnisonStatusText(wxT("Cannot toggle empty boolean expressions."));
    		  }
    	    }
    	  // did not copy cell->FetchCellCacheType() == WX_META_CELL  condition
    	  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
    		 && exprCell->FetchCellExprFund() == EXPR_ENUM)
    	  {
    		Expr * ee = NULL;
    		wxArrayString EnumItems;
    		int enum_index = -1;
    		int seed = 0;
    		wxString seedString = exprCell->FetchCellDisplayStr();
    	    	
    		  if(UnisonCompileInProcess())
    		  {
    			UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
    			return;
    		  }
    	
    		  UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );      
    		  ee = foo.GetExpr();
    		  if(ee == NULL)
    		  {
    			return;
    		  }
    		  const ExprType &etype = ee->GetExprType();
    		  // if this is an enum, show the single selection finder 
    		  enum_index = etype.GetEnumIndex();
    		  int num_enums = 0;
    			num_enums = ev_EnumNumberOfElements(enum_index);
    		  if(num_enums < 1){
    			return;
    		  }
    		  for(int ii = 0; ii < num_enums; ii++)
    		  {
    			const char *str = ev_EnumGetFullElement(enum_index, ii);
    			if( str && *str )
    			{
    			  EnumItems.Add(str);
    			  if(!seedString.IsEmpty() && seedString.IsSameAs(str))
    			  {
    				seed = ii;
    			  }
    			}
    		  }
              wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Argument Enumeration"), EnumItems);
              dlog.SetSelection(seed);
              SharedMemory::reverse_lock reverseShmLock;
              if (dlog.ShowModal() == wxID_OK) // is the semaphore avaliable?
    		  {
                SharedMemory::lock shmLock;
    			wxString usersChoice = dlog.GetStringSelection();
    			EnumStringToSelection(enum_index, usersChoice);
    		  }
    	   }
    	  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
    			  && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || 
    				  exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)  ) 
    	  {
    		UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );	
    		Expr * ee = foo.GetExpr();
    		if(ee)
    		{
    		  BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
    		  what = bs.dref();
    		  ExamineObject ( what, NULL );
    		}
    	  }
    	  else if(ltxTable->HasA(cell, LimitSheetTable::INCR_TEST_TYPE))
    	  {
    		  wxString seedStr ;
    		  seedStr = cell->FetchCellDisplayStr();
    	
    		  wxString selection = ShowIncrTypeSelector(tobj, seedStr);
    		  if(!selection.IsEmpty())
    		  {
    			  ltxTable->SetValue(event.GetCoords(),selection);
    		  }
    	
    	  }
    	  else
    	  {
    		  Examine();
    		  //event.Skip(true);
    	  }
      }
}


void LimitTableSheet::OnCommand ( wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }

  PrivacyWrapper<UTL_LimitTable> tobj = ltxTable->GetObject();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  LimitTableSheetAdapter * adapter = (LimitTableSheetAdapter *)ltxTable->GetSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ||tobj == NULL){
    return;
  }

  // which group of events does this event belong to?
  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_MENU_ID) || (event.GetId() == PASTE_MENU_ID);
  bool editPopupEvent = (event.GetId() == IDE_UTEST_CUT  ) || (event.GetId() == IDE_UTEST_COPY  ) || (event.GetId() == IDE_UTEST_PASTE);

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }
  LimitTableWindow* twin =GetLimitTableWindow();
  int cache_row = 0;
  int cache_col = 0;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if(!editMenuEvent && !editPopupEvent)
  {
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      if(!IsRowLabelCell(m_context_coords))
        return;
      else
        if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), 0, cache_row, cache_col))
        return;
    }
    ewDocManager * docmanager = NULL;
    LimitTableDocument * tdoc = NULL;
    if(twin)
    {
      LimitTableView *view = (LimitTableView*)twin->GetView();
      if(view && view->GetDocument())
      {
        tdoc = (LimitTableDocument*)view->GetDocument();
        docmanager = tdoc->GetDocumentManager();
        if(docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
        {
          wxLogMessage(wxT("LimitTableSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                       m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
        }
      }
    }

    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }
    CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }
    int grp = cell->GetGroupId();
    int row = EXTRACT_ROW(cell);
    int col = EXTRACT_COL(cell);

    wxString grpName = tobj->GetGroupName(grp);
    int id =event.GetId() ; 

    switch( id )
    {
      case EXPAND_ALL_ID:
      case COLLAPSE_ALL_ID:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
            ChangeGroupState(-1, id == EXPAND_ALL_ID ? LT_STATE_OPEN : LT_STATE_CLOSE);
        }
        break;

        // NOTE: There doesn't seem to be a memu for this behavior. Not sure what happend to it.MEM 2011-12-15
      case IDE_LT_GROUP_INSERT:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          grpName += "_new";
          tobj->InsertGroup(grp, grpName);
          tobj->InsertCellRow(grp,tobj->GetNumCellRows(grp));

          ltxTable->Rebuild();
          Update();

        }
        break;
        // NOTE: There doesn't seem to be a memu for this behavior. Not sure what happend to it.MEM 2011-12-15
      case IDE_LT_GROUP_APPEND:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          grpName.Printf( "Group_%d" , (tobj->GetNumGroups()+2));
          tobj->AppendGroup( grpName);
          int newGrpId = tobj->GetNumGroups();
          tobj->AppendCellRow(newGrpId);

          // if this function gets implemented, then some one needs to figure out a good place to put the cursor.
          ltxTable->Rebuild();
          Update();
        }
        break;
      case IDE_LT_GROUP_DELETE:
        // Really, all we're doing is deleting a group start. NOT all of the rows in a
        // group. So, the start goes away and all of the rows are transferred up to the
        // anonymous group.
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          tobj->DeleteGroup(grp);
          ltxTable->Rebuild();

          // now that it is rebuilt, see if we can find a reasonable 
          // place to view.
          LTDisplayGroup* groupPtr = adapter->GetDisplayGroup(grp-1);
          int ss_row = groupPtr ? groupPtr->GetSSRow() : 0;
          ltxTable->Rebuild();
           Update();
           SetGridCursorCell(wxSheetCoords(ss_row, cache_col));
        }
        break;
      case IDE_LT_ROW_CUT:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          CutRows2(tobj);
          ltxTable->Rebuild();
          Update();
        }
        break;
      case IDE_LT_ROW_COPY:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          CopyRows2(false);
        }
        break;
      case IDE_LT_ROW_PASTE:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          PasteRow();
          ltxTable->Rebuild();
          Update();
        }
        break;
      case IDE_LT_INSERT_COPIED_CELLS:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          // Begin Insert (hold display update)
          // Create New rows based on # to copy
          // Copy Cell info from SheetSelection to newly created rows. 
          InsertCopiedCells(grp,row);
          ltxTable->Rebuild();
          Update();
        }
        break;
      case IDE_LT_GROUP_START:
        {
          wxString newGrpName;
          ChangeGroupName(newGrpName);
          if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
          {
            tobj->StartNewGroup(grp,row,newGrpName);// this should be GroupStart
            ltxTable->Rebuild();
            Update();
          }
        }
        break;

      case IDE_UTEST_EXPR:
        if( tryShmLock ) // is the semaphore avaliable?
        {
          Expr * ee = NULL;
          UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );      
          ee = foo.GetExpr();
          ExamineExpr(ee);
        }
        break;
      case IDE_LT_ROW_INSERT:
        if( UnisonCanExecGhost() && tryShmLock ) // is the semaphore avaliable?
        {
          // Insert a new LimitStruct entry into the current group
          tobj->InsertCellRow(grp,row);
          ltxTable->Rebuild();
          Update();
        }
        break;
      case IDE_LT_ROW_APPEND:
        // Here we should append a new LimitStruct entry into the current group...
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          tobj->AppendCellRow(grp);
          ltxTable->Rebuild();

          // now that it is rebuilt, see if we can find a reasonable 
          // place to set the cursor and view.
          LTDisplayGroup* groupPtr = adapter->GetDisplayGroup(grp);
          int ss_row = groupPtr ? groupPtr->GetSSRow() : 0;
          if(groupPtr && groupPtr->IsOpen())
          {
            ss_row += groupPtr->GetDisplayRowCount()-1;
          }
          ltxTable->Rebuild();
          SetGridCursorCell(wxSheetCoords(ss_row, cache_col));
          Update();
        }
        break;
      case IDE_LT_ROW_DELETE:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          DeleteSelectedRows(tobj);
          ltxTable->Rebuild();
          Update();

        }
        break;
    case IDE_LT_INSERT_QA_LIMIT_COLUMNS:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        // call the Limit table and tell it to add qa limits. 
        // we will need to rebuild everything after it's done
        tobj->AddQALimitSet();
        ltxTable->Rebuild();
        Update();
      }
      break;

      case IDE_LT_MORE_LIMIT_COLUMNS:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          // call the Limit table and tell it to add more limit columns. 
          // we will need to rebuild everything after it's done
          tobj->AddLimitSet();
          ltxTable->Rebuild();
          Update();
        }
        break;

    case IDE_LT_INSERT_SKIPPING_COLUMN:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        // call the Limit table and tell it to Insert Skipping column. 
        // we will need to rebuild everything after it's done
        tobj->AddSkippingCol();
        ltxTable->Rebuild();
        Update();
      }
      break;

    case IDE_LT_INSERT_SAMPLING_COLUMNS:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        // call the Limit table and tell it to Insert Sampling columns. 
        // we will need to rebuild everything after it's done
        tobj->AddSamplingCols();
        ltxTable->Rebuild();
        Update();
      }
      break;

      case IDE_UTEST_EXAMINE:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          Examine();
        }
        break;

      case IDE_LT_GROUP_CHANGE_NAME:

        ChangeGroupName(grpName);
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          //tobj->SetCellValue(grp,cache_row,cache_col,grpName);
          // For each group, the 1st row is always row 0 and the
          // name is stored in its 1st cell (cell 0). hence
          // we pass 0,0 for row and column in set value. 
          tobj->SetCellValue(grp,0,0,grpName);
          cacheTable->ZapRows(cache_row, cache_row+1);
          Update();
        }
        break;
      case IDE_UTEST_FIND:
        {
          ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
          if( cell->FetchCellCacheType() == WX_EXPR_CELL 
              && (exprCell->FetchCellExprFund() != EXPR_OBJECT_REF &&
                  exprCell->FetchCellExprFund() != EXPR_ANY_OBJECT_REF) && tryShmLock)
          {
            if( exprCell->FetchCellExprFund() == EXPR_ENUM )
            {
              wxArrayString EnumItems;
              int enum_index = -1;
              int seed = 0;
              wxString seedString = exprCell->FetchCellDisplayStr();
              if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
              {
                UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );      
                Expr * ee = foo.GetExpr();
                ExprType etype = (ee) ? ee->GetExprType() : foo.GetExprType();

                // if this is an enum, show the single selection finder 
                enum_index = etype.GetEnumIndex();
                int num_enums = ev_EnumNumberOfElements(enum_index);
                if( num_enums < 1 ){
                  return;
                }

                for( int ii = 0; ii < num_enums; ii++ )
                {
                  const char *str = ev_EnumGetFullElement(enum_index, ii);
                  if( str && *str )
                  {
                    EnumItems.Add(str);
                    if(!seedString.IsEmpty() && seedString.IsSameAs(str))
                    {
                      seed = ii;
                    }
                  }
                }
              }
              wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
              dlog.SetSelection(seed);
              SharedMemory::reverse_lock reverseShmLock;
              if( dlog.ShowModal() == wxID_OK 
                  && UnisonCanAccessSharedMemory())
              {
                SharedMemory::lock shmLock;
                wxString usersChoice = dlog.GetStringSelection();
                EnumStringToSelection(enum_index, usersChoice);
                ltxTable->Rebuild();
                Update();
              }
            }
            else if( exprCell->FetchCellExprFund() == EXPR_BOOLEAN )
            {
              // bool will need to be updated appropriately (TRUE, FALSE)
              wxArrayString EnumItems;
              EnumItems.Add("TRUE");
              EnumItems.Add("FALSE");
              wxString seedString = exprCell->FetchCellDisplayStr();
              int seed = seedString.IsEmpty() || seedString.IsSameAs(wxT("TRUE"), false) ? 0 : 1;

              wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
              dlog.SetSelection(seed);
              SharedMemory::reverse_lock reverseShmLock;
              if( dlog.ShowModal() == wxID_OK  
                  && UnisonCanAccessSharedMemory())
              {
                  SharedMemory::lock shmLock;
                wxArrayInt    inttypes;
                wxString usersChoice = dlog.GetStringSelection();
                ExprFundStringToSelection(EXPR_BOOLEAN, usersChoice, inttypes);
                ltxTable->Rebuild();
                Update();
              }
            }
            else if( exprCell->FetchCellExprFund() == EXPR_PIN )
            {
              Expr * ee = NULL;
              if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
              {
                UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );     
                ee = foo.GetExpr();
              }

              wxString pin_expr_string;

              SharedMemory::reverse_lock reverseShmLock;
              // create the dialog from UnisonPinFinder subclass
              if( ewPinFinder( this, ee, pin_expr_string) == wxID_OK  
                  && UnisonCanAccessSharedMemory())
              {
                  SharedMemory::reverse_lock reverseShmLock;
                wxArrayInt    inttypes;
                ExprFundStringToSelection(EXPR_PIN, pin_expr_string, inttypes);
                ltxTable->Rebuild();
                Update();
              }
            }
            else {  // find spec expr
              Expr * ee = NULL;
              ExprType expr_type;

              if( !UnisonCanAccessSharedMemory() 
                  || !tryShmLock ) // is the semaphore avaliable?
              {
                return;
              }

			  // 144729 vsargsya 2013_04_25
			  wxString expr_str;
			  wxString value_str;
              // scope this 
              {
                UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );          
                ee = foo.GetExpr();
                // get the exprType from the cell, not from the expression in the cell
                expr_type = foo.GetExprType();

				// 144729 vsargsya 2013_04_25
				expr_str = (ee) ? ee->DisplayCell(ev_ShowExpr) : "";
				value_str = (ee) ? ee->DisplayCell(ev_ShowValue) : "";
              }
              wxString paramValueStr;
              // Create dialog from UnisonSpecFinder class - to select a spec parameter
              SharedMemory::reverse_lock reverseShmLock;
              int answer = ewSpecFinder(this, expr_str, value_str,NULL, expr_type, paramValueStr);
              if( (answer == wxID_OK) || (answer == wxID_APPLY)  
                  && UnisonCanAccessSharedMemory() ) {

                  SharedMemory::lock shmLock;
                wxArrayInt    inttypes;
                ExprFundStringToSelection(exprCell->FetchCellExprFund(), paramValueStr, inttypes);
                ltxTable->Rebuild();
                Update();
              }
            }
          }
          else if( cell->FetchCellCacheType() == WX_OBJECT_CELL
                   || ( cell->FetchCellCacheType() == WX_EXPR_CELL 
                        && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF ||
                            exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)) )
          {
            wxArrayString arrytypes;
            wxArrayInt    inttypes;
            wxString seed = wxEmptyString;

            ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
            bool needsAmperstand = false;

            if( cell->FetchCellCacheType() == WX_OBJECT_CELL
                && ltxTable->HasA(cell, LimitSheetTable::PARAM_VALUE_ROW)
              )
            {
              if( !UnisonCanExecGhost() ) // must be READY to set a test method
              {
                wxLogMessage(wxT("Changing test values while at %s is not allowed."),
                             AtBreakpoint()? wxT("a source breakpoint") : wxT("in this state"));
                return;
              }

              // if this is the exec cell, show the Object Finder w/ func descriptors and Methods
              arrytypes.Add("Bin"); // updated names 2008-09-25 MEM
              seed = cell->FetchCellDisplayStr();
            }
            else if( cell->FetchCellCacheType() == WX_OBJECT_CELL )
            {
              ev_type eType = (ev_type)objCell->FetchEvObjType();
              wxString eTypeName = ewObjectTypeName(eType);
              arrytypes.Add(eTypeName);
              seed = cell->FetchCellDisplayStr();
            }
            else if( cell->FetchCellCacheType() == WX_EXPR_CELL 
                     && UnisonCanAccessSharedMemory() 
                     && tryShmLock ) // is the semaphore avaliable?)
            {
              ev_type eType = (ev_type)exprCell->FetchEvObjType();
              needsAmperstand = true;

              // scope the sem lock
              {
                // get the list of types that it can be
                const ev_type * allowedTypes = BaseSymbol::GetAllowedObjectTypes(exprCell->FetchCellExprFund(), eType);
                while(allowedTypes && *allowedTypes != EV_NOTHING)
                {
                  if(ewIsEvtypeSupported(*allowedTypes))
                  {
                    inttypes.Add(*allowedTypes);
                    wxString eTypeName = ewObjectTypeName(*allowedTypes);
                    arrytypes.Add(eTypeName);
                  }

                  allowedTypes++;
                }

                // get the current value so we can seed the dialog.
                UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );      
                Expr * ee = foo.GetExpr();
                if( ee )
                {
                  BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
                  const BaseSymbol * what = bs.dref();
                  if( what )
                  {
                    seed = what->GetName();
                  }
                }
              }  // done with sem lock
            }
            wxArrayString objectList;

            SharedMemory::reverse_lock reverseShmLock;

            // invoke the object finder in single selection and non creation modes
            if( ewFindObjectName2( this, arrytypes, objectList, seed, true, false) > 0 
                && UnisonCanAccessSharedMemory())
            {
                SharedMemory::lock shmLock;
              wxString objectName = objectList[0];
              // @prefix is reserved for limitStructs - no need to add & before these
              if(objectName.Mid(0,1).Contains("@"))
                needsAmperstand = false;

              if( needsAmperstand && !objectName.IsEmpty())
              {
                objectName.sprintf(wxT("&%s"),objectList[0].c_str()); 
                ExprFundStringToSelection(exprCell->FetchCellExprFund(), objectName, inttypes);
                ltxTable->Rebuild();
                Update();
              }
              else
              {
                ltxTable->SetValue(m_context_coords, objectName );
                ltxTable->Rebuild();
                Update();
              }
              // massive changes. should cause a message to go round
            }
          }
        }
        break;
    }
  }
  else if( UnisonCanAccessSharedMemory() && tryShmLock)
  {
    
    int num_rows_before = GetNumberRows();
    switch(event.GetId())
    {
      case CUT_MENU_ID:
        CutCells();
        break;
      case COPY_MENU_ID:
        CopyCells();
        break;
      case PASTE_MENU_ID:
        PasteCells();
        break;
    }
    int num_rows_after = GetNumberRows();

    if(num_rows_after != num_rows_before)
    {
      ltxTable->Rebuild();
    }
    Update();
  }
}

void LimitTableSheet::Examine()
{

	int cache_row = 0;
	 int cache_col = 0;
	 LimitTableWindow* twin =GetLimitTableWindow();
	 LimitTableView *view = (LimitTableView*)twin->GetView();

	LimitTableDocument * tdoc = (LimitTableDocument*)view->GetDocument();
    ewDocManager * docManager = tdoc->GetDocumentManager();
	
	LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }
//  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
	m_context_coords = GetGridCursorCell();
  }

  PrivacyWrapper<UTL_LimitTable> tobj = ltxTable->GetObject();

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  LimitTableSheetAdapter * adapter = (LimitTableSheetAdapter *)ltxTable->GetSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ||tobj == NULL){
	return;
  }

  if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
  {
	  if (!IsRowLabelCell(m_context_coords))
		  return;
	  else 
		  if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), 0, cache_row, cache_col))
		  return;


   //return;
  }
 CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
	return;
  }
    int grp = cell->GetGroupId();
    int row = EXTRACT_ROW(cell);
    int col = EXTRACT_COL(cell);

  const char * name = cell->FetchCellString(ev_ShowValue);
  ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell; // may not be valid so check it first
  if( name == NULL ){
	return;
  }

  const BaseSymbol *what = NULL;
  ev_type what_type = EV_NOTHING;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
	what = TR_FindSymbol( name );
	if( what )
	{
	  what_type = what->GetType();
	}
  }


	  if( cell->FetchCellCacheType() == WX_OBJECT_CELL
	  && what != NULL
	  && (what_type == EV_BIN) )
  {
	 
	  if(tryShmLock ) // is the semaphore avaliable?
	  {
		  // launch bin Editor here
		  BinDocument *binDoc = (BinDocument *)docManager->FindDocument("Bin List", ewDOCVIEW_SERVICE );

		  if(binDoc == NULL) // create and initialize the service
			  binDoc = (BinDocument *) docManager->CreateService( "Bin List", wxDOC_SILENT, 0 );

// 		  if(binDoc == NULL)
// 			  ExamineObject(what,binDoc->GetContext());
//  		  else

		  if(binDoc!= NULL)
		  {
			   ExamineObject(what, binDoc->GetContext());
			  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME);
			  if(frame != NULL)
			  {
				  frame->ActivatePage(binDoc->GetFirstView()->GetWindow());
			  }
 			 
 		  }

// 		  if(binDoc == NULL) // create and initialize the service
// 			  binDoc = (BinDocument *) docManager->CreateService( "Bin List", wxDOC_SILENT, 0 );
// 		  if (binDoc)
// 		  {
// 			  binDoc->SelectBin( name,true);
// 		  }
	  }
  }
 
  else if( cell->FetchCellCacheType() == WX_EXPR_CELL 
		   && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF ||
			   exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF) 
		   && UnisonCanAccessSharedMemory()
		   && tryShmLock ) // is the semaphore avaliable?
  {
	// need to get the object's name from the expresion, then get the object
	UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );  
	Expr * ee = foo.GetExpr();
	if( ee )
	{
	  BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
	  what = bs.dref();
	  ExamineObject ( what, NULL );
	}
  }
}
//////////////////////////////////////////////////////////////////////////////////////////
// LimitSheetTable 
// ///////////////////////////////////////////////////////////////////////////////////////


//int gDefaults[MAX_LT_NUM_COLS] = { 75,75,75,42,60, 115, 55, 75, 115, 75};

LimitSheetTable::LimitSheetTable (LimitTableDocument * doc, IdeConfigAccess * access ) 
: LTXSheetCacheTable(), m_limitTable(NULL), _limit_document(doc), m_formula_string(wxEmptyString)
{
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
  LTCacheTable *cacheTable = new LTCacheTable();
  SetCacheTablePtr (cacheTable);


  SetConfigAccess(access);
  LimitTableSheetAdapter *adapter = new LimitTableSheetAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);


  // make this so it is always wide enough and initialize all elements to -1 so
  // we know that the column width has not been calculated
  for(int col = 0 ; col < adapter->GetNumberCols(); col++)
  {
    SetUserColumnWidth(col, -1);
    AddDefaultColumnWidth(80);
  }

  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  AddSearchableColumn ((int)UTL_LimitStruct ::TestNum);
  AddSearchableColumn ((int)UTL_LimitStruct ::Name);

}

LimitSheetTable::~LimitSheetTable()
{
  freeDefaultCell(0);
  freeDefaultCell(1);
}

void LimitSheetTable::AddDefaultColumnWidth(int width)
{
  // this will need to be redone when we start having disappearing columns 
  // but, for now we'll just hard code this in since I have no way to test
  // disappearing columns.

  // assumes the array is filled in order
  _defaultWidths.Add(width);

}
int LimitSheetTable::GetDefaultColWidth(int col)
{
  if(col >= 0 && col < _defaultWidths.GetCount())
  {
    return _defaultWidths[col];
  }
  return -1;
}

// find the best column width for the columns currently visible on screen.
void LimitSheetTable::ApplyColumnWidths()
{
  int num_cols = GetNumberCols();
  LimitTableSheet *sheet = (LimitTableSheet*)(GetView());
  LimitTableSheetAdapter* adapter = (LimitTableSheetAdapter*)GetSheetAdapter();

  if(sheet && adapter)
  {
    wxSheetBlock visible_block = sheet->GetVisibleGridCellsBlock(false);
    sheet->BeginBatch();

    wxArrayInt& colWidths = GetUserColumnWidths();
    
    // we only autosize what is visible on the screen
    for(int col = 0 ; col < adapter->GetNumberCols(); col++)
    {
      // now figure out what to do about it.
      if(colWidths[col] > 0) 
        sheet->SetColWidth(col, colWidths[col]);
      else 
      {
        sheet->AutoSizeColRange(col, visible_block.GetTop(), visible_block.GetBottom());
        // makes things not jump around so much. Has side effect of causing things not to be recalulated
        SetUserColumnWidth(col, sheet->GetColWidth(col));
      }
    }
    sheet->EndBatch();
  }
}

void LimitSheetTable::SetObject ( PrivacyWrapper<UTL_LimitTable> inLT )
{
  m_limitTable  = inLT;
  Rebuild();
  ApplyColumnWidths();
}

void LimitSheetTable::Rebuild(bool redrawTable)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    return;
  }

  FlushCache();

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);

  LimitTableSheetAdapter* adapter = (LimitTableSheetAdapter*)GetSheetAdapter();  
  if (adapter && m_limitTable)
  {
      adapter->SetNumberCols(m_limitTable->GetMaxNumCellCols());
      ResizeUserColumnWidths(adapter->GetNumberCols());
  }

  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  makeAll();
  
}

void LimitSheetTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
  {
    cacheTable->Zap();
	}
}


int LimitSheetTable::GetNumberRows() 
{ 
 LimitTableSheetAdapter* adapter = (LimitTableSheetAdapter*)GetSheetAdapter();
  if(adapter)
  {
    return(adapter->GetNumberRows());
  }
  return(1);
}

int LimitSheetTable::GetNumberCols() 
{
  LimitTableSheetAdapter* adapter = (LimitTableSheetAdapter*)GetSheetAdapter();
  if(adapter)
  {
    return(adapter->GetNumberCols());
  }
  return(BLOCK_HEADING_WIDTH);
}

void LimitSheetTable::SetValue( const wxSheetCoords& coords, const wxString& mystr) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if( UnisonCompileInProcess() || ( !tryShmLock))
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

    wxString msg = wxT("Cannot change values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  UnisonSheet *sheet = (UnisonSheet*)GetView();
  if (sheet == NULL) {
	  return;
  }
  if( wxSheet::IsGridCell(coords) )
  {
    LimitTableWindow *parent = ((LimitTableSheet*)sheet)->GetLimitTableWindow(); // get its parent (x2)
    if( parent )
    { 
      LimitTableView *view = (LimitTableView *) parent->GetView(); // get view from parent
      if( view )
      {
        LimitTableDocument *tdoc = (LimitTableDocument *)view->GetDocument();
        if( tdoc && tdoc->GetCommandProcessor() )//&& tdoc->GetTest() )
        {
          tdoc->GetCommandProcessor()->Submit( new L_T_SheetEnterCommand( tdoc, coords, mystr ) );
        }
      }
    }
  }
  ResetString ();
  SetString(coords, mystr);
}


void LimitSheetTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

// if this isn't the edit coordinates, then we want the cached data. 
// if we're in the cell under edit, then we want the saved formula string
wxString LimitSheetTable::GetString(const wxSheetCoords &coords )  
{
   if(m_formula_string.IsEmpty() || !IsEditMode(coords))
   { 
	SheetAdapterWx * adapter = GetSheetAdapter();
     CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return(buffer);
  }
  return(m_formula_string);
}

/// So, we have to save the temp string in our formula buffer as we don't
// send it to the object until there is an actual enter
void LimitSheetTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  //GetView()->GetDocument()->UpdateAllViews();
  SetEditMode(coords);
}


wxString LimitSheetTable::GetValue( const wxSheetCoords& coords ) 
{
  LimitTableSheetAdapter * adapter = GetLimitTableSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  ev_ExprDisplayMode  mode = getDisplayMode();

  wxSheet * sheet = GetView();

  // if we are in edit mode and this is the cell that is edit mode, then return the string
  if(IsEditMode(coords))
    return(GetString(coords));

  // MEM 2009-03-17 Fixed the logic here
  if(cacheTable && (wxSheet::IsGridCell(coords) || wxSheet::IsColLabelCell(coords)))
  {
	int cache_row = 0;
	int cache_col = coords.GetCol();

  LTLandmarks * landmarks = adapter->GetLandmarks();

	if(adapter)
	{
	  if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
          SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

      CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
      if(cell == NULL && landmarks != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
      {
        int group = -1; 
        int end_cache_row = 0;
        int group_row = 0;

        // we need to read the group regardless whether it is collapsed or not
        if(landmarks->readGroupRow(cache_row, group, end_cache_row, group_row))
        {
          cell = makeCacheCell(group, group_row, cache_col, coords.GetRow());
          cacheTable->SetCell(cell, cache_row, cache_col);
        }
      }

      if(InCopyMode())
      {
        mode = ev_ShowExpr; // override this
      }
      if(cell)
      {
        return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
      }
    }
  }
  }
	return("");
}

wxSheetCellAttr LimitSheetTable::GetAttr( const wxSheetCoords& coords,wxSheetAttr_Type kind ) 
{
  LimitTableSheetAdapter * adapter =  GetLimitTableSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(cacheTable && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0;
    int cache_col = coords.GetCol();
    CacheCellWx * cell = NULL;
    LTLandmarks * landmarks = adapter->GetLandmarks();

    if(adapter)
    {
      if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        cell = cacheTable->GetCell( cache_row, cache_col );
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if(cell == NULL && landmarks != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
        {
          int group = -1; 
          int end_cache_row = 0;
          int group_row = 0;

          // we need to read the group regardless whether it is collapsed or not
          if(landmarks->readGroupRow(cache_row, group, end_cache_row, group_row))
          {
            cell = makeCacheCell(group, group_row, cache_col, coords.GetRow());
            cacheTable->SetCell(cell, cache_row, cache_col);
          }
        }
      }
    }


    if(cell) // is this needed? && UnisonCanAccessSharedMemory())
	{
	  SheetTechCell *techHandler = cell->GetSheetTechHandler();
	  if(techHandler)
	  {
		  wxSheetCellAttr attr = techHandler->FetchCellAttr();
		  attr.SetOverflow(false);

		  // you need this to fill in the missing attrs, unless attr gets more initialized.
		  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
		  return(attr);
		}
	  }
	else {
      CacheCellWx * defaultCell = getDefaultCell(false); // this this needed? !UnisonCanAccessSharedMemory());
	  if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
	  {
		wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
		attr.SetOverflow(false);

		// you need this to fill in the missing attrs, unless attr gets more initialized.
		attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
		return(attr);
	  }
	}
  }
  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


CacheCellWx * LimitSheetTable::getDefaultCell(bool useInsensitiveDefault) 
{
  if(!useInsensitiveDefault) return(m_default_cell);
  return(m_insensitive_default_cell);
}
void LimitSheetTable::freeDefaultCell(int which )
{
  if(which == 1 && m_insensitive_default_cell != NULL)
  {
	delete m_insensitive_default_cell;
	m_insensitive_default_cell = NULL;
  }
  else if(which == 0 && m_default_cell != NULL)
  {
    delete m_default_cell;
    m_default_cell = NULL;
  }
}

CacheCellWx * LimitSheetTable::makeDefaultCell(int which )
{
    wxSheetCellBuilder builder(GetConfigAccess());
	int l_t_CellAttribute = LimitSheetTable::NO_CELL; // start with no

	builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
	builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
	builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("string")));
	builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("string")));
	builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY //EX_READ_ONLY_COLOR
	builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
	builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 

  if(which == 1)
	{
	  // doing the insensitive default cell
	  //l_t_CellAttribute |= LimitSheetTable::BLOCK_DISABLED;
	  builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
	}

   	builder.SetAttribute(ATTR_SPARE_1, new IntAData(l_t_CellAttribute));

	CacheCellWx * cell = builder.MakeCacheCell();
  return(cell);
}

// 
/// The UTL_ToolCellInfo::CellAttribute have grown beyond their original size. Am decoupling the
/// two enum sets so that the tool and object both have the freedom to do what they need
unsigned int LimitSheetTable::UTLCellAttrToTest(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  unsigned int testCellAttr = LimitSheetTable::NO_ATTRIBUTES;

  testCellAttr |= (cellAttr & UTL_ToolCellInfo::INPUT_VALUE)? LimitSheetTable::INPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE)? LimitSheetTable::OUTPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::PARAM_GROUP_LABEL)? LimitSheetTable::PARAM_GROUP_LABEL : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::COLLAPSIBLE)? LimitSheetTable::COLLAPSIBLE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::REDUNDANT_DATA)? LimitSheetTable::REDUNDANT_DATA : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE)? LimitSheetTable::NOT_EDITABLE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::NO_UNITS)? LimitSheetTable::NO_UNITS : testCellAttr;
  return(testCellAttr);
}

bool LimitSheetTable::HasA(CacheCellWx * cell, SpecialCellAttributes attr)
{
  if(cell)
  {
	int spare1 = cell->GetSpare1();
    return(spare1 & attr);
  }
  return(false);
}



void LimitSheetTable::clearSpans()
{
	// clear selection
  if(m_spannedCells)
	{
	  m_spannedCells->Clear();
    }
}


// does everything builder.FishExpr does but not the display, cmd, or value strings
void LimitSheetTable::localFishExpr(wxSheetCellBuilder& builder, Expr * ee, const ExprType &etype, ev_ExprDisplayMode mode, ev_SiteNumber siteNumber)
{
  builder.SetAttribute(ATTR_EXPR_EXISTS, new BoolAData((ee) ? True : False));

		// Get the int64 version of the transaction count to pass to the
		// cache. The cache will then know to translate it into it's own
		// TransCounter64. Don't hate me. I'm trying not to have to have 
		// an AData type for each enVision type. Rather, just primitives.
  if (ee)
  {
    TransCounter64 tc = ee->GetTransactionCount();
    builder.SetAttribute(ATTR_EXPR_TC, new Int64AData(tc.GetInt64()));  
    builder.SetAttribute(ATTR_EXPR_ATT_SET, new BoolAData(ee->IsAttributeSet()));
  }
  builder.SetAttribute(ATTR_EXPR_FUND, new IntAData(etype.GetType()));
  
  if (etype.GetType() == EXPR_ENUM)
  {
    int enum_index = etype.GetEnumIndex();
    builder.SetAttribute(ATTR_ENUM_INDEX, new IntAData(enum_index));
  }
}

int evm_is_spec_param( const char *param_name ); // returns true is param is known.

CacheCellWx * LimitSheetTable::makeCacheCell(int grp, int obj_row, int obj_col, int ssRowNum)
{
  CacheCellWx *cell = NULL;
  wxSheet *sheet = GetView();
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int l_t_CellAttribute = LimitSheetTable::NO_ATTRIBUTES; // start with no
  bool bNeedsDisplayCell = true;
  bool bHyperLink  = false;
  if( m_limitTable == NULL || sheet == NULL || !UnisonCanAccessSharedMemory()  )
  {
    // don't need a message here.
    return(NULL);
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if(tryShmLock ) // is the semaphore avaliable?
  {
    wxSheetCellBuilder builder(GetConfigAccess());

    // Set the default settings for the cell. If we actually find something later,
    // we'll override these w/ appropriate values.

#if 0 // should get everything from the object ???
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
#endif

    int style_flags = WX_STY_PLAIN;

    UTL_ToolCellData foo = m_limitTable->GetCellData( grp, obj_row, obj_col );
    UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
    UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();

    // start filling up the test cell attribute
    l_t_CellAttribute = UTLCellAttrToTest(cellAttr); // MEM 2009-03-24 124325 convert cellattr to test attr

    if (l_t_CellAttribute & LimitSheetTable::NOT_EDITABLE)
    {
        style_flags |= WX_READ_ONLY;
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); // 22 GREY //EX_READ_ONLY_COLOR
        builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
    }
    switch( celltype )
    {
      case UTL_ToolCellInfo::ENUM:
        {
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);  

          builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(style_flags), true);
          builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(wxALIGN_CENTER), true);
          l_t_CellAttribute |= LimitSheetTable::INCR_TEST_TYPE;
          ev_type obj_type ;
          builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type), true);
          bitmap = LTXGetExprBitmapData(EXPR_ENUM); // we need the enum icon here.even if the object is not an EXPR_ENUM
        }
        break;
      case UTL_ToolCellInfo::BOOL:
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);  

        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_TOGGLE_BUTTON), true);
        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(wxALIGN_CENTER), true);
        break;
      case UTL_ToolCellInfo::NO_CELL: // this must never happen. MEM can't figure out why this is coded this way 12-05-2011
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);  

        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); // 22 GREY //EX_READ_ONLY_COLOR
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY), true);
        builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(style_flags), true); 
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")), true);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")), true);

        l_t_CellAttribute |=  LimitSheetTable::NO_CELL;
        break;
      case UTL_ToolCellInfo::LABEL:
        {
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);  

        if(obj_row == 0)
          {
            if(m_limitTable->GetNumCellRows(grp) == 1)
            {
              // if this is the last grp heading, then mark it as fake. The 
              // context menu will want to know this to shut off capability
              l_t_CellAttribute |= LimitSheetTable::FAKE_LAST_ROW;
            }
            if(cellAttr & UTL_ToolCellInfo::COLLAPSIBLE)
            {
              if(obj_col == 0)
              {
                builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);
                bitmap = m_limitTable->IsOpen(grp)?sheet_tree_open:sheet_tree_close;
              }

              l_t_CellAttribute |= LimitSheetTable::COLLAPSIBLE;
            }
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR), true);   
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(ATTR_BASE_STYLE |WX_MARKER_2 | WX_READ_ONLY), true); // no idea why this is RO MEM 12-05-2011

            builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR), true);
            builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK), true);

            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(2), true);//2 = center_aligned (vert)
            builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(2), true);//2 = center_alinged (horz)
          }
          else if(obj_row == 1) {
            l_t_CellAttribute |= LimitSheetTable::GROUP_HEADING_ROW;
            builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(style_flags), true); 
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_PARAMETER_DARK_COLOR), true);   
          }
        }
        break;
      case UTL_ToolCellInfo::STRING:
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER), true);
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL), true);  

        l_t_CellAttribute |= LimitSheetTable::VALUE_STRING;
        {
          int marker_flags = getMarkerEdges(cellAttr);
          l_t_CellAttribute |= LimitSheetTable::ARRAY_OF_GROUP;

          if(marker_flags & WX_MK2_BOTBAR ) l_t_CellAttribute |= LimitSheetTable::FAKE_LAST_ROW;

          builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(style_flags), true); 
          builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_MARKER_2), true);
          builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(marker_flags), true);
          builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR), true);
        }
        {
          int spareInt;
          UTL_LimitStruct::ColumnType colType =  m_limitTable->GetCellColType(obj_col, spareInt);
          if (colType == UTL_LimitStruct::ColumnType::TestNum)
          {
            const char * testNumStr = foo.GetDisplayString(ev_ShowValue);
            if (testNumStr && (strlen(testNumStr) > 0)) 
            {
              spareInt = atoi(testNumStr);
              PrivacyWrapper<UTL_LimitStruct> ls = m_limitTable->GetLimit(spareInt);
              // Only display icon if Private since we didn't show anything previously
              if (ls && (ls->GetDerivedPrivacy() == stgcore::Privacy::Private))
              {
                bitmap = LTXGetObjectBitmapData(EV_LIMIT_STRUCT, stgcore::Privacy::Private);
              }
            }
          }
        }

        break;
      case UTL_ToolCellInfo::EXPR:
        {
          builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER), true);
          builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL), true);  
          builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);
          builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(style_flags), true); 

          l_t_CellAttribute |=  LimitSheetTable::PARAM_VALUE_ROW;

          // we need to strip the units from the value if this is a low,high,sim cell
          bNeedsDisplayCell = (l_t_CellAttribute | LimitSheetTable::NO_UNITS) ? true : false; // We need to strip the units from the value

          int style_flags = 0;
          Expr * ee = foo.GetExpr(); // expression won't always be there (like last row of arrays)
          // if the expression is filled in get exprType of the expression, else
          // get it from the field's exprType
          const ExprType &etype = (ee) ? ee->GetExprType() : foo.GetExprType();
          int fund_type = -1;
          if (!bNeedsDisplayCell) builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
          else
          {
            localFishExpr(builder, ee, etype, getDisplayMode(), getSiteNumber());
          }

          builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
          builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);

          // save this now in case we over write it with the pretty enum
          const char * orig_string = NULL;
          wxString valueString = wxEmptyString;
          if( builder.GetStringAttribute( ATTR_VALUE_STRING, &orig_string))
          {
            valueString = orig_string;
          }
          if(fund_type == EXPR_OBJECT_REF || fund_type == EXPR_ANY_OBJECT_REF)
          {
            ev_type obj_type = etype.GetObjectGroupType();  

            // check if there is something there first.If there is, then
            // figure it out so we can put the icon. This will override the 
            // group
            BaseSymbol *what = NULL;
            if(ee)
            {
              BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
              what = bs.dref();
              if(what)
                obj_type = what->GetType();
            }
            builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type), true);
            if (what)
              bitmap = LTXGetObjectBitmapData(obj_type, what->GetDerivedPrivacy());
            else
              bitmap = LTXGetObjectBitmapData(obj_type);
          }
          else
          {
            bitmap = LTXGetExprBitmapData((ExprFundementalType)fund_type);
          }

          if(ee && fund_type == EXPR_ENUM)
          {
            // For expr which are EXPR_ENUM, returns a string containing only the value 
            // portion of the enum, e.g. if the enum value is tm_rslt:PASS, returns "PASS"
            // For a multi-site display, pass in ev_AllSites.
            // If expr is not an EXPR_ENUM, return NULL.             
            const char*prettyValue = ee->GetEnumValueOnly(getSiteNumber());
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)), true);
          }

          builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(1), true);//2 = center_alinged (horz)
        }
        break;
      case UTL_ToolCellInfo::OBJECT:
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER), true);
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL), true);  
        builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(style_flags), true); 

        l_t_CellAttribute |=  LimitSheetTable::PARAM_VALUE_ROW;
        builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);
        ev_type obj_type = foo.GetObjectType();
        const BaseSymbol* bs = foo.GetObject();
        builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL), true);
        builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type), true);  

        if (bs)
          bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
        else
          bitmap = LTXGetObjectBitmapData(obj_type);
        if(bitmap == NULL) bitmap = sheet_object;
        const char *dstr = foo.GetDisplayString();
        if((dstr == NULL)||(strlen(dstr) == 0)) {
          break;
        }
        break;
    }

    if(cellAttr & UTL_ToolCellInfo::REDUNDANT_DATA) {
      // set the bkgrnd color of this cell to yellow
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(66 )); //66 YELLOW
    }

    const char *displayString = NULL;
    if(bNeedsDisplayCell)
    {
      // then we need to fill it create the cell contents based on this spec.  
      displayString = foo.GetDisplayString(getDisplayMode());
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(displayString)), true);

      const char *cmd_string = foo.GetDisplayString(ev_ShowExpr);
      builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)), true);

      if( celltype == UTL_ToolCellInfo::EXPR && cmd_string != NULL && evm_is_spec_param(cmd_string) )
      {
        builder.SetAttribute(ATTR_IS_PARAM, new BoolAData(True));
      }
    }

    if(searchableColumns.find(obj_col) != searchableColumns.end())
    {
      if(searchableColumns[obj_col] != NULL) {
        (*searchableColumns[obj_col])[displayString]= wxSheetCoords(ssRowNum,obj_col);
      }
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(l_t_CellAttribute), true);
    builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)), true);
    builder.SetAttribute(ATTR_SPARE_4, new IntAData(grp), true);


    cell = builder.MakeCacheCell();

    if(cell != NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech == NULL){
        return(cell); /*we're done here*/
      }

      wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();

      if(attr == NULL || !attr->HasRenderer()){
        return(cell); /*we're done here*/
      }

      if(celltype != UTL_ToolCellInfo::BOOL) // we use the default renderer for the toggle btn
      {
        LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
        if(renderer)
        {
          if(bitmap != NULL)
          {
            renderer->set_bitmap(bitmap);
            renderer->set_offset(20);
          }
          attr->SetRenderer( renderer);
        }
      }

    }
  }

  return(cell);
}

LTLandmarks * LimitSheetTable::makeLandmarks(int& total_num_rows)
{
  LimitTableSheetAdapter* adapter = (LimitTableSheetAdapter*)GetSheetAdapter();
  if(adapter == NULL || m_limitTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return NULL;
  }

  total_num_rows = 0;
  int num_visible_rows = 0;
  int ss_row_start = 0;
  LTLandmarks * wrapper = adapter->ResetLandmarks();
  int num_groups = m_limitTable->GetNumGroups();
  for(int ii=0; ii < num_groups; ii++)
  {
    int num_rows = m_limitTable->GetNumCellRows(ii);
    bool isOpen = m_limitTable->IsOpen(ii);

    // start each grp with a display group
    LTDisplayGroup *pg = new LTDisplayGroup(ii, isOpen, total_num_rows, num_rows, ss_row_start);

    total_num_rows = total_num_rows + num_rows; // total number of rows for the spreadsheet
    ss_row_start += isOpen? num_rows : 1; 
    num_visible_rows = ss_row_start;
    wrapper->AddGroup(pg);
    wrapper->SetNumVisible(num_visible_rows);
  }

  return wrapper;
}

/**
* SetCell overrides the cachetable's function so that we can
* grow the size once. Otherwise, it's the same funtion.
*/
void LTCacheTable::SetCell(CacheCellWx * cell, int ss_row, int ss_col)
{
	int item = SSToItem(ss_row, ss_col);
	int element = SSToElement(ss_row, ss_col);

	wxCacheItem * it = get_item(item);
	if(it == NULL && cell)
	{
		// create the new row/column here
		set_index( item, (void*)new wxCacheItem() );
		it = get_item(item);
    if(it)
    {
      it->set_grow_size(MAX_LT_NUM_COLS);
    }
	}
	// now set the cell into the item
	if(it)
	{
		it->SetCell(cell, element);
	}
}

// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int LTCacheTable::SSToItem(int ss_row, int ss_col)
{
	if(GetOrientation() == WX_ROW_ORIENTATION)	return(ss_row);
	return(ss_col);
}

// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int LTCacheTable::SSToElement(int ss_row, int ss_col)
{
	if(GetOrientation() == WX_ROW_ORIENTATION)	return(ss_col);
	return(ss_row);
}


// wrapper for the pointer_base get_index for maintainability
wxCacheItem * LTCacheTable::get_item(int item)
{
	return(wxCacheItem*)get_index(item);
}

void LimitSheetTable::makeAll()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    return;
  }
  ClearSearchableColumnsList();

  LimitTableSheetAdapter* adapter = (LimitTableSheetAdapter*)GetSheetAdapter();
  if(adapter == NULL || m_limitTable == NULL )
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  LimitTableDocument * doc = _limit_document;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  // collect limittable qa/skipping/sampling states for use when the user does an M3
  doc->SetQALimitSet(m_limitTable->HasQALimitSet());
  doc->SetSkippingCol(m_limitTable->HasSkippingCol());
  doc->SetSamplingCols(m_limitTable->HasSamplingCols());

  // collect the geometry
  int num_cache_rows = 0;
  LTLandmarks * wrapper = makeLandmarks(num_cache_rows); // now we have the landmarks
  if(wrapper == NULL)
  {
    return;
  }

  LTCacheTable * cacheTable = (LTCacheTable*)GetCacheTablePtr();
  cacheTable->set_grow_size(num_cache_rows); // now that we know how many rows there are.

  // make the sheet par
  adapter->makeSpans();
  adapter->applySpanning();
  UpdateSheetRowsCols(wxSHEET_UpdateAll);
}

//   ####    ####   #    #  #    #    ##    #    #  #####    ####
//  #    #  #    #  ##  ##  ##  ##   #  #   ##   #  #    #  #
//  #       #    #  # ## #  # ## #  #    #  # #  #  #    #   ####
//  #       #    #  #    #  #    #  ######  #  # #  #    #       #
//  #    #  #    #  #    #  #    #  #    #  #   ##  #    #  #    #
//   ####    ####   #    #  #    #  #    #  #    #  #####    ####
/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)



//   LimitTableDocument *m_doc;        // document it resides in 
//   int m_col;                  // abs column in sheet
//   int m_row;                  // abs row in sheet 
//   wxString m_newname;         // name of entered object
//   wxString m_oldname;         // save old object name

L_T_SheetEnterCommand::L_T_SheetEnterCommand(LimitTableDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Edit Text" ),
m_multicellEnter(true),
m_doc(ddoc),
m_coords(),
m_selection(selection),
m_newname_array(objname),
m_oldname_array(),
m_newname(),
m_oldname()
{
}

L_T_SheetEnterCommand::L_T_SheetEnterCommand(LimitTableDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Edit Text" ),
m_multicellEnter(false),
m_doc(ddoc),
m_coords(coords),
m_selection(),
m_newname_array(),
m_oldname_array(),
m_newname(objname),
m_oldname()
{
}

L_T_SheetEnterCommand::~L_T_SheetEnterCommand()
{
}

bool L_T_SheetEnterCommand::Do()
{
  bool success = true;
  bool update_all_struct = false;

  if( !m_doc ) return(false);



  PrivacyWrapper<UTL_LimitTable> limTab = m_doc->GetObject();
  LimitSheetTable * table = m_doc->GetLimitSheetTable();

  if( !table ) return(false);

  LimitTableSheetAdapter * adapter = table->GetLimitTableSheetAdapter();
  CacheTableWx * cacheTable = table->GetCacheTablePtr();

  if( !limTab || !adapter || !cacheTable)// || !UnisonCanExecGhost() )
    return(false);

  // wxLogMessage( wxT("L_T_SheetEnterCommand::Do() %d:%d:%d:%s "), 
  // m_block, m_row, m_col, m_newname.c_str() ); 
  // is the semaphore avaliable?
  {
    SharedMemory::lock shmLock;

    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int grp = cell->GetGroupId();
            int row = EXTRACT_ROW(cell);
            int col = EXTRACT_COL(cell);

            int num_rows_before = limTab->GetNumCellRows(grp);
            int num_cols_before = limTab->GetMaxNumCellCols();

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= limTab->SetCellValue(grp, row, col, m_newname.c_str());//, m_doc->GetFlowNode() );

            int num_rows_after = limTab->GetNumCellRows(grp);
            int num_cols_after = limTab->GetMaxNumCellCols();

            CacheCellWx *cell2 = table->makeCacheCell (grp, row, col, m_coords.GetRow());
            cacheTable->SetCell(cell2, cache_row, cache_col);

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after || cache_col == 0)
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
        return(false);

      m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
      for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                /// for now, the addressing has been encoded in spare3 and spare4
                int grp = cell->GetGroupId();
                int row = EXTRACT_ROW(cell);
                int col = EXTRACT_COL(cell);

                int num_rows_before = limTab->GetNumCellRows(grp);
                int num_cols_before = limTab->GetMaxNumCellCols();

                UTL_ToolCellData now = limTab->GetCellData(grp, row, col );
                wxString oldString = now.GetDisplayString();

                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if( oldString.Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= limTab->SetCellValue(grp, row, col, m_newname_array[idx].c_str());//, 
                                                 //m_doc->GetFlowNode() );
                  int num_rows_after = limTab->GetNumCellRows(grp);
                  int num_cols_after = limTab->GetMaxNumCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

//       if(m_doc && m_doc->GetDocumentManager() && m_doc->GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_02)
//       {
//         wxLogMessage(wxT("L_T_SheetEnterCommand::Do about to SetCellValue(%d, %d, %d) = %s"),
//                      m_block, m_row, m_col, m_newname.IsEmpty()? "" : m_newname.c_str());
//       }
// 		  // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
//     else
//     {
//       //m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
// 	//m_doc->UpdateCell(NULL,(wxObject*)exVIEW_REASON_TEST_DATA,0,0,0 );
//
//     }
    return(success);
  } // if(tryShmLock )
  return(false);
}

bool L_T_SheetEnterCommand::Undo() 
{
	//wxLogMessage( wxT("L_T_SheetEnterCommand::Undo() like mike carney...  ") );
	return(false);
}
static signed int ID_1 = wxNewId();
static signed int ID_2 = wxNewId();
static signed int ID_3 = wxNewId();
static signed int ID_4 = wxNewId();
static signed int ID_5 = wxNewId();
wxCheckBox *cbox1, *cbox2;
wxRadioButton *rb1, *rb2;

// void ChangeNameDialog::OnEnterKey(wxCommandEvent& event)
// {
// //
// // 	if (event.GetUnicodeKey() == WXK_NONE) {
// // 	}
// // else
//
// 	ModifyGrpName(event);
//
// }

//////////////////////
// Header Editor
// ///////////////////
#include "wx/gbsizer.h"
HeaderDialog::HeaderDialog (wxWindow *parent, wxWindowID id, const wxString &title, UTL_LimitTable::FileHeaderValues &fhv,
                            wxArrayString& binPriorities, wxArrayString& failBinsArray, wxArrayString& passBinsArray)
: wxDialog(parent,id,title,wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxID_RESIZE_FRAME),
    m_failBins(failBinsArray), m_passBins(passBinsArray)
{
	fileHeaderVals = fhv;

    // all of the widgets go in here
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    
    // top widgets go in here
    wxBoxSizer* contentSizer = new wxBoxSizer(wxHORIZONTAL);

    // This is the left side of the dialog. It is a 2 column sizer.
    // wxGridBagSizer derives from wxFlexGridSizer
    //  int vgap, int hgap
    wxGridBagSizer * leftSizer = new wxGridBagSizer(3,2); // 159314  8/20/2015 switched to wxGridBagSizer because Comment needed to
                                                          // be different size than the other fields.
    leftSizer->AddGrowableCol(1, 1); // we still want the second column to expand

    wxStaticText * label = new wxStaticText(this, wxID_ANY, wxT("Name:"), wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT);
    wxGBPosition pos;
    int row = 0;
    pos.SetRow(row);
    pos.SetCol(0);
    leftSizer->Add( label, pos, wxDefaultSpan,wxALIGN_RIGHT);

	nameTxt = new wxTextCtrl(this, wxID_ANY);
    pos.SetCol(1);
    leftSizer->Add( nameTxt, pos, wxDefaultSpan, +wxEXPAND|wxALIGN_LEFT);

    row++;
    pos.SetRow(row);
    pos.SetCol(0);
    label = new wxStaticText(this, wxID_ANY, wxT("File Type:"));
    leftSizer->Add( label, pos, wxDefaultSpan,wxALIGN_RIGHT);

    fileTypeTxt = new wxTextCtrl(this, wxID_ANY);
    pos.SetCol(1);
    leftSizer->Add( fileTypeTxt, pos, wxDefaultSpan, +wxEXPAND|wxALIGN_LEFT);

    row++;
    pos.SetRow(row);
    pos.SetCol(0);
    label = new wxStaticText(this, wxID_ANY, wxT("Revision:"));
    leftSizer->Add( label, pos, wxDefaultSpan,wxALIGN_RIGHT);

    pos.SetCol(1);
    revTxt = new wxTextCtrl(this, wxID_ANY);
    leftSizer->Add( revTxt, pos, wxDefaultSpan, +wxEXPAND|wxALIGN_LEFT);

    row++;
    pos.SetRow(row);
    pos.SetCol(0);
    label = new wxStaticText(this, wxID_ANY, wxT("Date:"));
    leftSizer->Add( label, pos, wxDefaultSpan,wxALIGN_RIGHT);

    pos.SetCol(1);
    dateTxt = new wxTextCtrl(this, wxID_ANY);
    leftSizer->Add( dateTxt, pos, wxDefaultSpan, +wxEXPAND|wxALIGN_LEFT);

    row++;
    leftSizer->AddGrowableRow(row, 4); // make this last row growable

    pos.SetRow(row);
    pos.SetCol(0);
    label = new wxStaticText(this, wxID_ANY, wxT("Comment:"));
    leftSizer->Add( label, pos, wxDefaultSpan,wxALIGN_RIGHT);

    pos.SetCol(1);
    commentTxt = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE|wxTE_WORDWRAP);
    // int rowspan, int colspan
    wxGBSpan span(3,1);
    leftSizer->Add(commentTxt, pos, span,+wxEXPAND|wxALIGN_RIGHT);

    //  Right hand side of the dialog is here. It's a bit more complex.
    // Everything is laid out in a 3 column flex grid size where the 
    // middle column is the one that grows
    wxFlexGridSizer * rightSizer = new wxFlexGridSizer(3,2);
    rightSizer->AddGrowableCol(1, 1);
 
    // Row 1. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkInlineQA = new wxCheckBox(this, wxID_ANY, wxT("Enable Inline QA"));
    rightSizer->Add(checkInlineQA,wxSizerFlags(0).Align(wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 2. Label + text + button where the text is shown in the middle column 
    label = new wxStaticText(this, wxID_ANY, wxT("QA SubFlow:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaSubFlowText = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaSubFlowText, wxSizerFlags(1).Expand());

    wxButton* qaSubFlowButton = new wxButton(this, wxID_ANY, wxT("..."),wxDefaultPosition,wxSize(30,25));
    rightSizer->Add(qaSubFlowButton);

    // Row 3. Label + text + button where the text is shown in the middle column 
    label = new wxStaticText(this, wxID_ANY, wxT("QA Default Bin:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaDefaultBin = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaDefaultBin, wxSizerFlags(1).Expand());

    wxButton* qaBinButton = new wxButton(this, wxID_ANY, wxT("..."),wxDefaultPosition, wxSize(30,25));
    rightSizer->Add(qaBinButton);

    // Row 4. Label + text + button where the text is shown in the middle column 
    label = new wxStaticText(this, wxID_ANY, wxT("QA Sample Bin:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaSampleBin = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaSampleBin, wxSizerFlags(1).Expand());

    wxButton* qaSampleBinButton = new wxButton(this, wxID_ANY, wxT("..."),wxDefaultPosition, wxSize(30,25));
    rightSizer->Add(qaSampleBinButton);

    // Row 5. Label + text where the text is shown in the middle column so we add a 30 pixel spacer at the end.
    label = new wxStaticText(this, wxID_ANY, wxT("QA Start After:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaStartAfter = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaStartAfter,wxSizerFlags(1).Expand());

    rightSizer->AddSpacer(30);

    // Row 6. Label + text where the text is shown in the middle column so we add a 30 pixel spacer at the end.
    label = new wxStaticText(this, wxID_ANY, wxT("QA Interval:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaInterval = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaInterval,wxSizerFlags(1).Expand());

    rightSizer->AddSpacer(30);

    // Row 7. Label + text where the text is shown in the middle column so we add a 30 pixel spacer at the end.
    label = new wxStaticText(this, wxID_ANY, wxT("QA Stop After:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaStopAfter = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaStopAfter,wxSizerFlags(1).Expand());
    rightSizer->AddSpacer(30);

    // Row 8. Label + text where the text is shown in the middle column so we add a 30 pixel spacer at the end.
    label = new wxStaticText(this, wxID_ANY, wxT("QA Retest Count:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    qaRetestCount = new wxTextCtrl(this, wxID_ANY);
    rightSizer->Add(qaRetestCount,wxSizerFlags(1).Expand());
    rightSizer->AddSpacer(30);

    // Row 9. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkQASampleAllSites = new wxCheckBox(this, wxID_ANY, wxT("QA Sample All Sites"));
    rightSizer->Add(checkQASampleAllSites, wxSizerFlags(0).Align(wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 10. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkKeepProdPassBin = new wxCheckBox(this, wxID_ANY, wxT("QA Keep Production Pass Bin"));
    rightSizer->Add(checkKeepProdPassBin, wxSizerFlags(0).Align(wxALIGN_LEFT|wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 11. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkQALimitsRequired = new wxCheckBox(this, wxID_ANY, wxT("QA Limits Required"));
    rightSizer->Add(checkQALimitsRequired,wxSizerFlags(0).Align(wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 12. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkDowngrading = new wxCheckBox(this, wxID_ANY, wxT("Enable Downgrading"));
    rightSizer->Add(checkDowngrading, wxSizerFlags(0).Align(wxALIGN_LEFT|wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 13. Label + combo box so we add a 30 pixel spacer makes up the row.
    label = new wxStaticText(this, wxID_ANY, wxT("Bin Priority:"));
    rightSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_RIGHT|wxALIGN_CENTRE_VERTICAL));

    comboBinPriority  = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, binPriorities, 
                                          0, wxDefaultValidator, wxT("comboBinPriority"));
    rightSizer->Add(comboBinPriority,wxSizerFlags(1).Expand());
    rightSizer->AddSpacer(30);

    // Row 14. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkSampling = new wxCheckBox(this, wxID_ANY, wxT("Enable Sampling"));
    rightSizer->Add(checkSampling, wxSizerFlags(0).Align(wxALIGN_LEFT|wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 15. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    checkSkipping = new wxCheckBox(this, wxID_ANY, wxT("Enable Skipping"));
    rightSizer->Add(checkSkipping, wxSizerFlags(0).Align(wxALIGN_LEFT|wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    // Row 16. Check box is shown in the middle column so, 
    // Stretch spacer, checkbox, 30 pixel spacer makes up the row.
    rightSizer->AddStretchSpacer();

    improvedScaling = new wxCheckBox(this, wxID_ANY, wxT("Improved Unit Scaling"));
    rightSizer->Add(improvedScaling, wxSizerFlags(0).Align(wxALIGN_LEFT|wxALIGN_CENTRE_VERTICAL));
    rightSizer->AddSpacer(30);

    //////////////////// Putting the pieces together here ////////////////////////////////
    
    // add the leftsizer to the contentsizer
    contentSizer->Add(leftSizer, wxSizerFlags(3).Align(wxALIGN_LEFT).Expand().Border(wxALL, 10));

    // add a vertical sizer so we can get that line to so can see it and it will stretch the height of 
    // the contents sizer.
    wxBoxSizer *tmpVSizer = new wxBoxSizer(wxVERTICAL);
    wxStaticLine *vLine= new wxStaticLine(this,wxID_ANY,wxDefaultPosition,wxSize(2,-1),wxLI_VERTICAL);
    tmpVSizer->Add(vLine, wxSizerFlags(1).Border(5).Expand());
    contentSizer->Add(tmpVSizer, 0, +wxALL|wxGROW, 5);

    // add the rightsizer to the contentsizer
    contentSizer->Add(rightSizer, wxSizerFlags(3).Align(wxALIGN_RIGHT).Expand().Border(wxALL, 10)); // 159314  8/20/2015 switched to be
                                                                                                    // same proportion as the left side.

    // now add the contentsizer to our mainsizer
    mainSizer->Add(contentSizer, wxSizerFlags(2).Expand().Border(10, wxALL));

    // add the horizontal line that separates the buttons from the rest of the widgets.
    wxStaticLine *hLine= new wxStaticLine(this,wxID_ANY,wxDefaultPosition,wxDefaultSize,wxLI_HORIZONTAL);
    mainSizer->Add(hLine, 0, +wxALL|wxGROW, 5);

    wxSizer* bottomSizer = CreateButtonSizer(wxOK | wxCANCEL);
    mainSizer->Add(bottomSizer, wxSizerFlags(0).Align(wxALIGN_CENTER).Border(wxALL, 10));
    
    // add the whole thing to the outer dialogsizer
    //dialogSizer->Add(mainSizer, wxSizerFlags(0).Align(wxALIGN_CENTER).Border(wxALL, 10));
    SetSizerAndFit(mainSizer); 

		nameTxt->SetFocus();

    Centre(); // centers the dialog box on the screen.

    // set the widgets to the following values.
    for (UTL_LimitTable::FileHeaderValues::iterator itr = fileHeaderVals.begin(); itr != fileHeaderVals.end(); ++itr)
    {
      if (strcmp((*itr).first, "Name") == 0)
          nameTxt->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "FileType") == 0)
          fileTypeTxt->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "Revision") == 0)
          revTxt->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "Date") == 0)
          dateTxt->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "Comment") == 0)
          commentTxt->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QASubFlow") == 0)
          qaSubFlowText->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QADefaultBin") == 0)
          qaDefaultBin->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QASampleBin") == 0)
          qaSampleBin->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QAStartAfter") == 0)
          qaStartAfter->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QAInterval") == 0)
          qaInterval->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QAStopAfter") == 0)
          qaStopAfter->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QARetestCount") == 0)
          qaRetestCount->ChangeValue((*itr).second.c_str());
      else if (strcmp((*itr).first, "QAKeepProductionPassBin") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          checkKeepProdPassBin->SetValue(tmp.compare("true") == 0);
      }
      else if (strcmp((*itr).first, "InlineQAEnable") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          checkInlineQA->SetValue(tmp.compare("true") == 0);
      }
      else if (strcmp((*itr).first, "QALimitsRequired") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          checkQALimitsRequired->SetValue(tmp.compare("true") == 0);
      }
      else if (strcmp(itr->first, "QASampleAllSites") == 0)
          checkQASampleAllSites->SetValue(itr->second == "true");
      else if (strcmp((*itr).first, "DowngradingEnable") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          checkDowngrading->SetValue(tmp.compare("true") == 0);
      }
      else if (strcmp((*itr).first, "SkippingEnable") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          checkSkipping->SetValue(tmp.compare("true") == 0);
      }
      else if (strcmp((*itr).first, "SamplingEnable") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          checkSampling->SetValue(tmp.compare("true") == 0);
      }
      else if (strcmp((*itr).first, "BinPriority") == 0)
      {
          wxString tmp = (*itr).second.c_str();
          comboBinPriority->SetStringSelection(tmp);
      }
      else if (strcmp((*itr).first, "ImprovedScaling") == 0)
      {
          std::string tmp = (*itr).second.c_str();
          improvedScaling->SetValue(tmp.compare("true") == 0);
      }
    }

    // connect the buttons to the appropriate handlers.
    Connect(qaSubFlowButton->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(HeaderDialog::FindQASubFlow));
    Connect(qaBinButton->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(HeaderDialog::FindQADefaultBin));
    Connect(qaSampleBinButton->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(HeaderDialog::FindQASampleBin));
    Connect(wxID_OK, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(HeaderDialog::ModifyHeader));
}

void HeaderDialog::FindQASubFlow(wxCommandEvent &evt)
{
    wxArrayString objectList; // user's selection goes in here
    wxArrayString arrytypes; // what ev_type we're looking for
    arrytypes.Add(ewObjectTypeName(EV_SHARED_SUBFLOW)); // initalize array types to the object type

    // invoke the object finder in single selection and non creation modes
    if( ewFindObjectName2( this, arrytypes, objectList, qaSubFlowText->GetLineText(0), false, false) > 0 
        && UnisonCanAccessSharedMemory())
    {
        SharedMemory::lock shmLock;
      qaSubFlowText->ChangeValue(objectList[0]);
    }
}

void HeaderDialog::FindQADefaultBin(wxCommandEvent &evt)
{
    wxArrayString objectList; // user's selection goes in here
    wxString arrytypes = ewObjectTypeName(EV_BIN); // initalize array types to the object type

    
    // invoke the object finder in single selection and non creation modes
    if( ewFindFilteredObjectName( this, arrytypes, m_failBins, objectList, qaDefaultBin->GetLineText(0)) > 0 
        && UnisonCanAccessSharedMemory() )
    {
        SharedMemory::lock shmLock;
      qaDefaultBin->ChangeValue(objectList[0]);
    }
}

void HeaderDialog::FindQASampleBin(wxCommandEvent &evt)
{
    wxArrayString objectList; // user's selection goes in here
    wxString arrytypes = ewObjectTypeName(EV_BIN); // initalize array types to the object type

    // invoke the object finder in single selection and non creation modes
    if( ewFindFilteredObjectName( this, arrytypes, m_passBins, objectList, qaSampleBin->GetLineText(0)) > 0 
        && UnisonCanAccessSharedMemory())
    {
        SharedMemory::lock shmLock;
      qaSampleBin->ChangeValue(objectList[0]);
    }
}

void HeaderDialog::ModifyHeader(wxCommandEvent &evt)
{
  fileHeaderVals.clear();
  fileHeaderVals.reserve(11);  // TODO: When skipping is ready, add 1 (e.g. should be 12)
  	
  std::string tmp = nameTxt->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("Name", tmp));  

  tmp = fileTypeTxt->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("FileType", tmp));

  tmp = revTxt->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("Revision", tmp));

  tmp = dateTxt->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("Date",    tmp ));

  tmp = commentTxt->GetValue().c_str();
  fileHeaderVals.push_back(make_pair("Comment",  tmp));

  tmp = qaSubFlowText->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QASubFlow",    tmp));

  tmp =  qaDefaultBin->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QADefaultBin", tmp));

  tmp =  qaSampleBin->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QASampleBin", tmp));

  tmp = qaStartAfter->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QAStartAfter", tmp));

  tmp = qaInterval->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QAInterval",    tmp ));

  tmp = qaStopAfter->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QAStopAfter",  tmp));

  tmp = checkInlineQA->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("InlineQAEnable",  tmp));

  tmp = checkQALimitsRequired->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("QALimitsRequired",  tmp));

  tmp = checkQASampleAllSites->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("QASampleAllSites",  tmp));

  tmp = qaRetestCount->GetLineText(0).c_str();
  fileHeaderVals.push_back(make_pair("QARetestCount",  tmp));

  tmp = checkKeepProdPassBin->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("QAKeepProductionPassBin",  tmp));

  tmp = checkDowngrading->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("DowngradingEnable",  tmp));

  tmp = checkSkipping->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("SkippingEnable",  tmp));

  tmp = checkSampling->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("SamplingEnable",  tmp));

  tmp = comboBinPriority->GetStringSelection();
  fileHeaderVals.push_back(make_pair("BinPriority",  tmp));

  tmp = improvedScaling->IsChecked() ? "true" : "false";
  fileHeaderVals.push_back(make_pair("ImprovedScaling",  tmp));

	evt.Skip();
}



IMPLEMENT_ABSTRACT_CLASS (LimitTablePrintout, UnisonPrintout)
///////////////////////////////////////////////////////////////////
// PRINTING
// /////////////////////////////////////////////////////////////////
wxPrintout *LimitTableView::OnCreatePrintout()
{
    LimitTableWindow *window = (LimitTableWindow *)(this->GetEditor());
    wxString Name = "LimitTable ";
    LimitTablePrintout *rval = new LimitTablePrintout(window, Name, Name, Name);

//    wxLogMessage (wxT("BinView::OnCreatePrintout"));
    return(rval);
}

LimitTablePrintout::LimitTablePrintout(LimitTableWindow* panelCtrl,const wxString& title, wxString header_arg, wxString footer_arg):
UnisonPrintout(panelCtrl->GetView()->GetDocumentManager(), title, header_arg, footer_arg), m_panel(panelCtrl)
{
    m_minPage = 1;
    m_LTHeight = 30;
    //
    // get font for header/footer
    int fontSize = 11;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");

    wxFont headerFont = wxFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
    SetFont (headerFont);
}

bool LimitTablePrintout::OnPrintPage(int page)
{
    return DrawPage(GetDC(),page);
}

bool LimitTablePrintout::HasPage(int page)
{
    return(page >= m_minPage && page <= m_maxPage);
}

void LimitTablePrintout::GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo)
{
    *minPage=m_minPage;
    *maxPage = m_maxPage;
    *selPageFrom=m_minPage;
    *selPageTo=m_maxPage;
}

//
// printout a single page
bool LimitTablePrintout::DrawPage(wxDC *dc,int page)
{
    CalculatePagination();
    PrintHeaderFooter(page); // header, footer and page number
    //
    // draw sheet
    LimitTableSheet *sheet = m_panel->GetSheet();
        if (sheet)
        sheet->PrintSheetPage(dc, m_drawRect, page-m_minPage, UnisonSheet::PrintRowHeader );
    return true;
}

//
// Determine how many pages are in our printout.
void LimitTablePrintout::CalculatePagination()
{
    // get the drawable area of the screen after headers and footers
    m_drawRect = GetDrawRect();
    // remove the space taken by the binmap line
    wxRect sheetDrawRect (m_drawRect.GetLeft(), m_drawRect.GetTop() + m_LTHeight, m_drawRect.GetWidth(), m_drawRect.GetHeight()-m_LTHeight);
    // pass remaining area to the sheet and see how many pages worth it has
    LimitTableSheet *sheet = m_panel->GetSheet();
    if (sheet)
        m_maxPage = sheet->GetNumPages(sheetDrawRect);
}

void LimitTablePrintout::OnPreparePrinting()
{
    CalculatePagination();
}

TestDialog::TestDialog(wxWindow *parent, wxWindowID id, const wxString &title)
:wxDialog(parent,id,title)
{
	wxGuiBuilder gbf (
		"V{"
			"[---------------------------------------------------------------------------]+,1"
 			"H{"
				"H''{"
					"'Guard Band'"
					"['Applied']"
				"}"
				"H\'External Limits File'{"
					"[-----------------------------------------],2"
					"['...']"//:browseBtn"
					"['Reload']"//:ReloadBtn"
				"}"
				"H''{"
//					"<spc>:10"
					"['Header']"//:headerBtn"
					"['Flags']"//:flagsBtn"
				"}"
 			"}+,1"
		"}"
		);

	if( gbf.Build(this, wxID_ANY)) // make the dialog appear, if built properly
	{
		gbf.GetSizer()->Fit(this);
		SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
	//	SetMinSize ( GetClientSize() ); // tell dialog that this is also the min size
	//	SetMinSize ( wxSize(800,600) ); // dlg->GetClientSize() );

		Centre(); // centers the dialog box on the display.
	}
}


LimitStructsList::LimitStructsList(wxWindow* parent, wxWindowID id,  const wxArrayString &strArr)
:wxListCtrl(parent, id,wxDefaultPosition, wxDefaultSize,wxLC_SORT_ASCENDING|wxLC_REPORT|wxLC_VIRTUAL|wxLC_SINGLE_SEL,wxDefaultValidator )
{
	strListOfLS = strArr;
	
}
wxString LimitStructsList::OnGetItemText(long item, long column) const
{
	if (item < strListOfLS.GetCount()) {
		return strListOfLS[item];
	}
	return "";
}
void FinderDlg::TextChanged(wxCommandEvent &evt)
{
	wxString str = srchTxt->GetLineText(0);
	if ((nSelectedIdx > -2))
		mResults_lbox->SetItemState(nSelectedIdx,0,wxLIST_STATE_SELECTED);
	nSelectedIdx= mResults_lbox->FindItem(0,str,true);
// 	if ((nIdx > 0)||(str.Length() < 1)) {
// 		mResults_lbox->SetItemState(-1,wxLIST_STATE_SELECTED,wxLIST_STATE_SELECTED);
// 	}
	if ((nSelectedIdx > -1) && str.Length() > 0) {
		mResults_lbox->SetItemState(nSelectedIdx,wxLIST_STATE_SELECTED,wxLIST_STATE_SELECTED);
	}
}
void FinderDlg::ItemSelected(wxCommandEvent &evt)
{
	if (mResults_lbox->GetSelectedItemCount() >0) 
	{

		signed int item = -1;
		item = mResults_lbox->GetNextItem (item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
		if (item > -1) 
		{
			strUsersChoice = mResults_lbox->GetItemText(item);
			srchTxt->ChangeValue(strUsersChoice);
		}
	}
}
void FinderDlg::OKBtnPressed(wxCommandEvent &evt)
{
	if (mResults_lbox->GetSelectedItemCount() >0) 
	{

		signed int item = -1;
		item = mResults_lbox->GetNextItem (item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
		if (item > -1) 
		{
			strUsersChoice = mResults_lbox->GetItemText(item);
			EndModal(wxID_OK);
		}
	}
	
}


void FinderDlg::Create(const wxArrayString &listOfItems)
{
	wxGuiBuilder gbf (
		"V{ "
//		"'Items:'"
		"H{ $2+,1:resultsbox    }+,2"
		"H{ 'Selected:'< }+"
		"H{ [-----------------------]+,1:srchText }+"
		"H{    [_OK_]  [_CANCEL_] }"
		"}+"
		);
	mResults_lbox = new LimitStructsList(this, RESULTS_LBOX_ID, listOfItems);//,wxDefaultPosition, wxDefaultSize, wxLC_REPORT|wxLC_VIRTUAL,wxDefaultValidator, "RESULTS_LBOX_ID");
	//mResults_lbox = new wxListCtrl (this, RESULTS_LBOX_ID,wxDefaultPosition, wxDefaultSize, wxLC_REPORT|wxLC_VIRTUAL,wxDefaultValidator, "RESULTS_LBOX_ID");
	wxListItem item ;
	item.SetId (0);
	if (finderType == FindByName)
		item.SetText ("Name");
	else
		item.SetText ("Test #");
	item.SetWidth(280);
	mResults_lbox->InsertColumn(0,item);
	mResults_lbox->SetItemCount(listOfItems.GetCount());
	gbf << wxGbTextCtrl("srchText",&srchTxt,SRCH_COMBOBOX_ID,wxDefaultSize);
	gbf << wxGbWindowStub(2, mResults_lbox);
	if( gbf.Build(this, wxID_ANY)) // make the dialog appear, if built properly
	{
		gbf.GetSizer()->Fit(this);
		SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
//		SetMinSize ( GetClientSize() ); // tell dialog that this is also the min size
		SetMinSize ( wxSize(300,450) ); // dlg->GetClientSize() );
		Centre(); // centers the dialog box on the display.
		Connect(SRCH_COMBOBOX_ID,wxEVT_COMMAND_TEXT_UPDATED,wxCommandEventHandler (FinderDlg::TextChanged));
		Connect(wxID_OK,wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler (FinderDlg::OKBtnPressed));
		Connect(RESULTS_LBOX_ID,wxEVT_COMMAND_LIST_ITEM_ACTIVATED,wxCommandEventHandler (FinderDlg::OKBtnPressed));//dblClick
		Connect(RESULTS_LBOX_ID,wxEVT_COMMAND_LIST_ITEM_SELECTED, wxCommandEventHandler (FinderDlg::ItemSelected));
	}
}
FinderDlg::FinderDlg(wxWindow *parent, wxWindowID id, const wxString &title, const wxArrayString listOfItems)
:wxDialog(parent,id,title),nSelectedIdx(-2)
{
	Create(listOfItems);
}
FinderDlg::FinderDlg(wxWindow *parent, wxWindowID id, const wxString &title,const UTL_LimitTable::TestNumbers listofTests)
:wxDialog(parent,id,title),nSelectedIdx(-2)
{
	finderType = FindByTestNumber;
	wxArrayString listOfItems;
	UTL_LimitTable::TestNumbers::iterator it;
    for ( it=listofTests.begin() ; it != listofTests.end(); it++ )
	{
		//wxMessageBox (wxString::Format("%d",*it));
		listOfItems.Add(wxString::Format("%d",*it));
	}
	// extract string values from listOfTests
	Create(listOfItems);
}
FinderDlg::FinderDlg(wxWindow *parent, wxWindowID id, const wxString &title, const UTL_LimitTable::LimitNames listofLimits)
:wxDialog(parent,id,title),nSelectedIdx(-2)
{
	finderType = FindByName;
	wxArrayString listOfItems;
	// extract string values from listofLimits
		UTL_LimitTable::LimitNames::iterator it;
    for ( it=listofLimits.begin() ; it != listofLimits.end(); it++ )
	{

		listOfItems.Add((wxString)*it);
	}
	Create(listOfItems);
	
}


// ==========================
// Defaults go here
// Defaults Dialog
// Defaults Editor 
//
// =========================
const signed int DefaultsPanel::ID_SPREADSHEET = wxNewId();
const signed int DefaultsDialog::ID_DONE = wxNewId();

BEGIN_EVENT_TABLE ( DefaultSpreadSheet, UnisonSheet )
//EVT_SHEET_CELL_LEFT_DCLICK(wxID_ANY, DefaultSpreadSheet::OnDoubleClick)
//EVT_SHEET_CELL_LEFT_DOWN (-1, DefaultSpreadSheet::OnCellLeftDown)
END_EVENT_TABLE ()

IMPLEMENT_CLASS( DefaultSpreadSheet, UnisonSheet )
DefaultSpreadSheet ::DefaultSpreadSheet (wxWindow *parent, wxWindowID id,const wxPoint& pos ,
		 const wxSize& size ,signed int style ,const wxString& name ):UnisonSheet(parent,id,pos,size,style,name)
{
	parentWindow = (DefaultsPanel *)parent;
}
void DefaultSpreadSheet ::ProcessGridCellMouseEvent( wxMouseEvent& event )
{
	UnisonSheet::ProcessGridCellMouseEvent(  event );
}
void DefaultSpreadSheet::OnCellLeftDown( wxSheetEvent& ev )
{
	//bSelectingRows = false;
	ev.Skip(true);
}
void DefaultSpreadSheet::SaveUnfinishedData ()
{
	  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
      {
            // Hide the edit control, so it won't interfer with drag-shrinking.
            if ( IsCellEditControlShown() )
                DisableCellEditControl(true);
	  }
}
 
void DefaultSpreadSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
	  DefaultSheetTable* ltxTable = (DefaultSheetTable*)GetTable();
	  if(ltxTable == NULL){
		return;
	  }
	
	  PrivacyWrapper<UTL_LimitTable> tobj = ltxTable->GetObject();
	  if(tobj == NULL){
		return;
	  }
	
	  // get the cell and see what's in it
	  SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
	  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
	
	  if ((adapter == NULL)) {
		  return;
	  }
	  int cache_row = 0, cache_col = 0;
	  if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
	  {
		return;
	  }
	 
	  // get the cell and see what's in it
	  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
	  if(cell == NULL){
		return;
	  }
	  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

	  if( !UnisonCanAccessSharedMemory() )
	  {
		if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
		wxLogMessage(wxT("Cannot access object while system is busy."));
		return;
	  }
	// now, figure out what's in the cell to look at
	  const BaseSymbol *what = NULL;
	  //ev_type what_type = EV_NOTHING;
	  const char * cell_value = cell->FetchCellString(ev_ShowValue);
	  const char * cell_expr = cell->FetchCellString(ev_ShowExpr);
      Expr * ee = NULL;
      int grp = -1;//cell->GetSpare4(); // grp =group id.
        int row = EXTRACT_ROW(cell);
        int col = EXTRACT_COL(cell);

	  // why is the semaphore handling so complex in this function? b/c we must not
	  // keep the semaphore while we have a dialog up!
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	  if(tryShmLock ) // is the semaphore avaliable?
	  {
        UTL_ToolCellData foo = tobj->GetCellData( grp, row, col );      
        ee = foo.GetExpr();
		what = TR_FindSymbol( cell_value );
		/*if(what)
		{
		  what_type = what->GetType();
		}*/
      }
	  // if boolean expression then check the string and toggle if no user setting
	  ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
	  if(cell->FetchCellCacheType() == WX_EXPR_CELL 
		 && exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
	  {
		const char * expr_str = (cell_expr && *cell_expr) ? cell_expr : cell_value;
	    if ( tryShmLock ) // is the semaphore avaliable?
        {
		  if( expr_str )
          {
            // if there is an existing expression
            if (ee) 
            {
	          //  if the expression is an output expression
              if (ee->IsStatusFlagSet(OUTPUT_EXPR))
              {
                if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that defined as output expression.")); 
              }
              else 
              {
                if ( (strcmp(expr_str, "")  == 0) || (strcasecmp(expr_str, "FALSE") == 0) ) 
                { // if empty or false then set it to true
		          ltxTable->SetValue(event.GetCoords(), "TRUE");
                }
                else if ( strcasecmp(expr_str, "TRUE") == 0 )
                {  // if currently True then set to False
                  ltxTable->SetValue(event.GetCoords(), "FALSE");
                }
                else
                {
                  if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that have user changes."));
                }
              }
            }                
            else
            {
              // no expression defined yet, default it to TRUE
              ltxTable->SetValue(event.GetCoords(), "TRUE");
            }
          }
		  else
		  {
		    if(frame)frame->UnisonStatusText(wxT("Cannot toggle empty boolean expressions."));
		  }
        }
	  }
	  // did not copy cell->FetchCellCacheType() == WX_META_CELL  condition
	  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
		 && exprCell->FetchCellExprFund() == EXPR_ENUM)
	  {
		
		wxArrayString EnumItems;
		int enum_index = -1;
		int seed = 0;
		wxString seedString = exprCell->FetchCellDisplayStr();
	
		if(tryShmLock ) // is the semaphore avaliable?
		{
		  if(ee == NULL)
		  {
			return;
		  }
		  const ExprType &etype = ee->GetExprType();
		  // if this is an enum, show the single selection finder 
		  enum_index = etype.GetEnumIndex();
		  int num_enums = 0;
			num_enums = ev_EnumNumberOfElements(enum_index);
		  if(num_enums < 1){
			return;
		  }
		  for(int ii = 0; ii < num_enums; ii++)
		  {
			const char *str = ev_EnumGetFullElement(enum_index, ii);
			if( str && *str )
			{
			  EnumItems.Add(str);
			  if(!seedString.IsEmpty() && seedString.IsSameAs(str))
			  {
				seed = ii;
			  }
			}
		  }
		}
		wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
		dlog.SetSelection(seed);
        SharedMemory::reverse_lock reverseShmLock;          
		if(dlog.ShowModal() == wxID_OK ) // is the semaphore avaliable?
		  {
            SharedMemory::lock shmLock;
			wxString usersChoice = dlog.GetStringSelection();
			EnumStringToSelection(enum_index, usersChoice);
		  }
	   }
	  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
			  && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || 
				  exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
			  && tryShmLock ) // is the semaphore avaliable?
	  {
		if(ee)
		{
		  BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
		  what = bs.dref();
		  ExamineObject ( what, NULL );
		}
	  }

}

IMPLEMENT_CLASS( DefaultSheetTable, LTXSheetCacheTable )
void DefaultSheetTable:: AttachSheet (DefaultSpreadSheet *sheet)
{
	m_sheet = sheet;
}
bool DefaultSheetTable::HasA(CacheCellWx * cell, LimitSheetTable::SpecialCellAttributes attr)
{
  if(cell)
  {
	int spare1 = cell->GetSpare1();
    return(spare1 & attr);
  }
  return(false);
}
DefaultSheetTable::DefaultSheetTable(LimitTableDocument * doc):LTXSheetCacheTable(),_limit_document(doc),m_sheet(0)
{
	PrivacyWrapper<UTL_LimitTable> limtab;
//	AttachSheet(sheet);
	CacheTableWx * cacheTable = new CacheTableWx();
	SetCacheTablePtr(cacheTable);

	IdeConfigAccess * access = NULL;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if(frame)
	{
		access = frame->GetConfigAccess();
	}

  SetConfigAccess(access);

    LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
    myattrp->SetGridTablePtr(this);
    SetAttrProvider( myattrp, true );

    DefaultSpreadSheetAdapter * adapter = new DefaultSpreadSheetAdapter();
    adapter->SetSheetTable(this);
    SetSheetAdapter(adapter);
	if (doc != NULL) 
	{
		SetLimitTable (doc->GetObject());
	}
	//Rebuild(true);
}
void DefaultSheetTable::SetObject			(PrivacyWrapper<UTL_LimitTable> tab)
{
SetLimitTable (tab);
Rebuild(true);

}
void DefaultSheetTable::Rebuild				(bool redrawTable)
{
	wxSheet *sheet = GetView();

	 FlushCache();            // since this is a complete rebuild, dump the cache and the wrapper map
   makeAll();               // makes the cachetable contents and the test wrapper map contents
    ApplyColumnWidths();


	UpdateSheetRowsCols(wxSHEET_UpdateAll);
  if (redrawTable)
    sheet->Refresh();
}


void DefaultSheetTable::makeAll()
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
	 if ( cacheTable == NULL)
    {
        // because of the need to figure out the width of the columns, we have to
        // wait until we have the sheet to get the text extent.
		 return;
    }
     SharedMemory::lock shmLock;
     int nFields = GetNumberCols();
	 int nRows = GetNumberRows(); // 

	int displayCol = 0; int displayRow = 0;

	for (int row =0;row < nFields; row++ )
	{
		displayRow = 0;
		for (int col = 0; col < nRows; col++) 
		
		{
			  // make and store the cell representation
			CacheCellWx *cell = makeCacheCell(row, col);
			cacheTable->SetCell(cell, displayRow, displayCol);
			//cacheTable->SetCell(cell, row, col);
			displayRow++;
		}
		displayCol++;
	}
	UpdateSheetRowsCols(wxSHEET_UpdateAll);
}
CacheCellWx * DefaultSheetTable::makeCacheCell( int obj_row, int obj_col )
{
	int grp = -1 ; // -1 implies defaults
	
  CacheCellWx *cell = NULL;
  wxSheet *sheet = m_sheet;//GetView();
  unsigned int l_t_CellAttribute = LimitSheetTable::NO_ATTRIBUTES; // start with no
   if( !UnisonCanAccessSharedMemory() || m_limitTable == NULL || sheet == NULL)
  {
    // don't need a message here.
    return(NULL);
  }
   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if(tryShmLock ) // is the semaphore avaliable?
  {
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 

  // Set the default settings for the cell. If we actually find something later,
  // we'll override these w/ appropriate values.
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
  

    UTL_ToolCellData foo = m_limitTable->GetCellData( grp, obj_row, obj_col );
    UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
    UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();

    // start filling up the test cell attribute
    l_t_CellAttribute = LimitSheetTable::UTLCellAttrToTest(cellAttr); // MEM 2009-03-24 124325 convert cellattr to test attr

	 switch( celltype )
	 {
		case UTL_ToolCellInfo::EXPR:
		{
			const char * display_string = NULL;

		builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
		builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
		builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
		
		l_t_CellAttribute |=  LimitSheetTable::PARAM_VALUE_ROW;
		
		int style_flags = 0;
		Expr * ee = foo.GetExpr(); // expression won't always be there (like last row of arrays)
		// if the expression is filled in get exprType of the expression, else
		// get it from the field's exprType
		const ExprType &etype = (ee) ? ee->GetExprType() : foo.GetExprType();
		int fund_type = -1;
		builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
		builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
		builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
		
		// save this now in case we over write it with the pretty enum
		const char * orig_string = NULL;
		wxString valueString = wxEmptyString;
		if ( builder.GetStringAttribute( ATTR_VALUE_STRING, &orig_string))
		{
		  valueString = orig_string;
		}
		  if (fund_type == EXPR_OBJECT_REF || fund_type == EXPR_ANY_OBJECT_REF)
		  {
			  ev_type obj_type = etype.GetObjectGroupType();  
		
			  // check if there is something there first.If there is, then
			  // figure it out so we can put the icon. This will override the 
			  // group
			if (ee)
			{
			  BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
			  const BaseSymbol *what = bs.dref();
			  if (what)
				obj_type = what->GetType();
			  }
			  builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));
		
		  if (ee && fund_type == EXPR_ENUM)
			{
			  // For expr which are EXPR_ENUM, returns a string containing only the value 
			  // portion of the enum, e.g. if the enum value is tm_rslt:PASS, returns "PASS"
			  // For a multi-site display, pass in ev_AllSites.
			  // If expr is not an EXPR_ENUM, return NULL.             
			  const char*prettyValue = ee->GetEnumValueOnly(getSiteNumber());
		
			  builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)));
			}
		
		  builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(1));//2 = center_alinged (horz)
		
		// we'll have to go find the colors
		//         const char * cmd_string = NULL;
		
	
		  }
		}
		break;
	 default:
		 {
			 const char *dstr = foo.GetDisplayString();
			 //     wxString display_string = wxString::Format("(%d,%d)",obj_row,obj_col);;
			 builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));
	
			 // 	     dstr = foo.GetDisplayString(ev_ShowValue);
			 builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
		 }
	 }
      // then we need to fill it create the cell contents based on this spec.  
     
  //}

 
  builder.SetAttribute(ATTR_SPARE_1, new IntAData(l_t_CellAttribute));

  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  builder.SetAttribute(ATTR_SPARE_4, new IntAData(grp));
  if(obj_row == 0)
  {
	  builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
	  builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
	  int heading_style_flags=0;
      builder.GetIntAttribute(ATTR_STYLE_FLAGS, &heading_style_flags);
	  heading_style_flags |=WX_READ_ONLY;
	  builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(heading_style_flags));

  }
  else
	  builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(1));
  cell = builder.MakeCacheCell();
 
  }
  return(cell);
}
wxString DefaultSheetTable::GetValue( const wxSheetCoords &coords )  
{
    DefaultSpreadSheetAdapter * adapter = GetDefaultsSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    if (sheet->IsCellEditControlShown() || IsEditMode(coords) )
        return(GetString(coords));

    if (cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
        int cache_row = 0, cache_col = 0;
        if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
        {
            CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
            if (cell)
            {
                ev_ExprDisplayMode  mode = getDisplayMode();
                if (InCopyMode())
                {
                    mode = ev_ShowExpr; // override this
                }

                if (mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
                {
                    ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
                    if (exprCell->FetchCellExprFund() == EXPR_ENUM)
                    {
                        return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
                    }
                }
                return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
            }
        }
    }
    return("");
}
BEGIN_EVENT_TABLE(DefaultsDialog, wxDialog)
  
END_EVENT_TABLE()

BEGIN_EVENT_TABLE(DefaultsPanel, UnisonPanel)
EVT_CLOSE(DefaultsPanel::OnClose)
END_EVENT_TABLE()

void DefaultsDialog::OnClose(wxCloseEvent& event)
{

   if(m_currView != NULL)
   {
   
	   m_currView->Cleanup();
   }
   m_currView = NULL;
   EndModal(wxID_OK);
   event.Skip(true);
}
wxBoxSizer* BoxSizer2;
	wxBoxSizer* BoxSizer1;
	
DefaultsPanel::DefaultsPanel( ewView *vv, wxWindow *parent, wxWindowID id,
               const wxPoint& pos ,
               const wxSize& size ,
               signed int style, 
               const wxString& name ):UnisonPanel(vv,parent,id,pos,size,style, name)
				
{
	m_Defaultsview= (DefaultsView *)(vv); 
    defaTable = NULL;
	BoxSizer1 = new wxBoxSizer(wxVERTICAL);
	BoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
	m_defaultsSpreadSheet = new DefaultSpreadSheet((wxWindow*)this, wxID_ANY, wxDefaultPosition,wxDefaultSize,wxWANTS_CHARS,wxT("LimitStruct Spreadsheet"));//wxSize(325,325)

	LimitTableDocument *tdoc = (LimitTableDocument *)m_Defaultsview->GetDefaultsDocument();
	if(tdoc && m_defaultsSpreadSheet)
	 {
		 defaTable = new DefaultSheetTable(tdoc);
		 tdoc->SetDefaultsTable(defaTable);
		 m_defaultsSpreadSheet->SetTable( defaTable, true);
		 
		
	 } 
	//BoxSizer1->Add(BoxSizer3, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	m_command_text = new FormulaBar(this, wxID_ANY);// wxEmptyString, wxDefaultPosition, wxSize(658,25), 0, wxDefaultValidator, _T("ID_TEXTCTRL1"));
	//disableRightClick( m_command_text);
	BoxSizer1->Add(m_command_text, 0, +wxALL|wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	//m_defaultsSpreadSheet->SetTable(defaTable,false);

	m_defaultsSpreadSheet->SetColWidth( -1, 0 );
	m_defaultsSpreadSheet->SetRowHeight( -1, 0 );
	m_defaultsSpreadSheet->SetColWidth( 0, 195 );
	m_defaultsSpreadSheet->SetColWidth( 1, 195 );
	m_defaultsSpreadSheet->SetDefaultRowHeight ( 20 );
	m_defaultsSpreadSheet->SetRowLabelWidth(0);

	m_defaultsSpreadSheet->SetFormulaBar(m_command_text);
	m_defaultsSpreadSheet->SetView(m_view);
	m_command_text->SetActiveId(m_defaultsSpreadSheet->GetId());

	BoxSizer2->Add(m_defaultsSpreadSheet, 1, wxLEFT|wxRIGHT|wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 0);
	BoxSizer1->Add(BoxSizer2, 1, wxLEFT|wxRIGHT|wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	SetSizer(BoxSizer1);
 	BoxSizer1->SetSizeHints(this);
 	BoxSizer1->Fit(this);
 	
   defaTable->AttachSheet(m_defaultsSpreadSheet);
   m_defaultsSpreadSheet->SetGridCursorCell (wxSheetCoords(0, 1));
   m_command_text->SetActiveId(m_defaultsSpreadSheet->GetId());
   m_command_text->SetFocus();

}
void DefaultsPanel::OnClose(wxCloseEvent& event)
{
	//int id = event.GetId();
	m_defaultsSpreadSheet->SaveUnfinishedData();
}

DefaultsView * DefaultsDialog::CreateView(LimitTableDocument *doc)
{
	
	DefaultsView *dview = NULL;
	wxClassInfo *dviewClassInfo = CLASSINFO(DefaultsView);  
	if(dviewClassInfo)
	{
		dview = (DefaultsView *)dviewClassInfo->CreateObject();
		if(dview)
		{ 
			dview->SetDefaultsDocument(doc);
			dview->SetDocument(doc);
			
		}
	}
	return dview;
}
DefaultsDialog::DefaultsDialog(LimitTableDocument *doc, wxWindow *parent, wxWindowID id, const wxString &title, PrivacyWrapper<UTL_LimitTable> tableRef):m_currView(NULL)
{

	DefaultsView *vv = CreateView (doc);
	m_currView = vv;
	Create(parent, id, "LimitTable Defaults" , wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE, _T("id"));
	wxBoxSizer *BoxSizer1 = new wxBoxSizer(wxVERTICAL);
	wxBoxSizer* BoxSizer3;
	BoxSizer3 = new wxBoxSizer(wxHORIZONTAL);
	if (vv != NULL) 
	{
		if(vv->OnCreate(doc, 0))
		{
			doc->AddDefaultsView(vv);
			m_DefaPanel = vv->GetPanel();
			BoxSizer1->Add(m_DefaPanel,1, +wxALL|wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
		}	
	}

	okBtn = new wxButton(this, ID_DONE, _("Done"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON1"));
	BoxSizer3->Add(okBtn, 1, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	BoxSizer1->Add(BoxSizer3, 0, +wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	okBtn->Connect(okBtn->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCloseEventHandler(DefaultsDialog::OnClose),(wxObject *)NULL,this);
    Connect(-1, wxEVT_CLOSE_WINDOW, wxCloseEventHandler(DefaultsDialog::OnClose), NULL, this);
	SetSizer(BoxSizer1);
 	BoxSizer1->SetSizeHints(this);
 	BoxSizer1->Fit(this);

	Move(wxDefaultPosition);
	if(vv != NULL)
		vv->OnUpdate(NULL, NULL);

}


/// view
IMPLEMENT_DYNAMIC_CLASS(DefaultsView, ewView)
BEGIN_EVENT_TABLE( DefaultsView, ewView)
END_EVENT_TABLE ()

DefaultsView::DefaultsView()
{
}
DefaultsView::~DefaultsView()
{
	
}
void DefaultsView::OnActivateView(bool WXUNUSED(activate), ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView))
{
}
void DefaultsView::OnChangeFilename()
{
}

BaseSymbol * DefaultsView::GetBaseSymbol() //SPR 147304
{
  LimitTableDocument * fdoc = (LimitTableDocument*)GetDocument();
  return(fdoc != NULL)? fdoc->GetObject().GetBasePointer(): NULL;
}

bool DefaultsView::OnCreate(ewDocument *doc, signed int flags)
{
	wxWindow *parent = wxWindow::FindWindowById(LimitTableWindow::ID_DEFAULTSDIALOG);
	m_limdoc = (LimitTableDocument *)(doc);
	m_panel = new DefaultsPanel (this, parent,wxID_ANY, wxDefaultPosition,wxDefaultSize,0);//wxWANTS_CHARS,wxT("LimitStruct Defaults"));wxSize(350,400)
	if(m_panel)
	{
	  SetWindow(m_panel);
	  return(true);	// success
	}

	return(false); // didnt work
}
void DefaultsView::OnDraw(wxDC *dc)
{
}
void DefaultsView::OnUpdate( ewView *sender, wxObject *hint)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	if( !UnisonCanAccessSharedMemory() || !tryShmLock )
	  {
		return;
	  }

	DefaultsPanel * twin = (DefaultsPanel*)(GetEditor());
	if (twin) {
		twin->DoRefresh(0);
	}
}

bool DefaultsView::OnClose(bool deleteWindow)
{
	  if(!GetDefaultDocument()->Close())
		return(false);

	Activate(false);

	if(deleteWindow)
	{
		SetWindow(NULL);
		return(true);
	}
	return(true);
}
void DefaultsView::Cleanup()
{
	if(m_panel)
	{
		m_panel->Close();
		delete m_panel;
		GetDocument()->RemoveView(this);
		GetDefaultDocument()->DeleteDefaultsView();
	}
}
void 	DefaultsPanel::DoRefresh	(int flushWhat) 
{
  ewView *viewx = GetView();
  if(viewx && viewx->GetDocument())	 // make it wake up and smell the context change?
  {
    LimitTableDocument *tdoc = (LimitTableDocument *)viewx->GetDocument();
    //LimitTableDocument *tdoc = m_Defaultsview->GetDefaultsDocument();
    if(tdoc && UnisonCanAccessSharedMemory())
    {
		DefaultSheetTable *lt_table = tdoc->GetDefaultsSheetTable();//defaTable;//tdoc->GetLimitSheetTable();
        if (lt_table) {
		   DefaultSpreadSheetAdapter  * adapter = lt_table->GetDefaultsSheetAdapter();
		   if(adapter==NULL)
			 return;
		   lt_table->FlushCache(); 
		   lt_table->makeAll();
		   m_defaultsSpreadSheet->Refresh(); //ForceRefresh ();  
        }
    }
  }
}


void DefaultSheetTable::SetValue( const wxSheetCoords& coords, const wxString& mystr) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if(!tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

    wxString msg = wxT("Cannot change values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  DefaultSpreadSheet *sheet = (DefaultSpreadSheet*)(GetView());
  if (sheet == NULL) {
	  return;
  }
  if( wxSheet::IsGridCell(coords) )
  {
    DefaultsPanel *parent = (DefaultsPanel*)((m_sheet)->GetDefaultsPanel ()) ; // get sheet's parent (x2)
	if( parent )
    { 
      DefaultsView *view = (DefaultsView *)(parent->GetDefaultsView()); // get view from the sheet's parent
      if( view )
      {
          LimitTableDocument *tdoc = (LimitTableDocument *)(view->GetDefaultDocument());
		  if (tdoc == NULL) {
			 return;
		  }
		  PrivacyWrapper<UTL_LimitTable> limTab = tdoc->GetObject();
		  DefaultSpreadSheetAdapter * adapter = GetDefaultsSheetAdapter();
		  CacheTableWx * cacheTable = GetCacheTablePtr();

		  if( !limTab || !adapter || !cacheTable)// || !UnisonCanExecGhost() )
			return;

		  int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int grp = cell->GetGroupId();
            int row = EXTRACT_ROW(cell);
            int col = EXTRACT_COL(cell);

            cacheTable->ZapCell(cache_row, cache_col);
            int success = 1;
            success &= limTab->SetCellValue(grp, row, col, mystr.c_str());//, m_doc->GetFlowNode() );

            // MEM 2011-12-15 
            cell = makeCacheCell(row,col);
            cacheTable->SetCell(cell, cache_row, cache_col);
            sheet->Update();

          } // if ( cell ) {

        } // if(adapter->SSCoords...

      }
    }
  }
 ResetString ();
  
 SetString(coords, mystr);
 if (m_sheet) 
 {
	 m_sheet->RefreshGridWindow();
		
 }

}
wxString DefaultSheetTable::GetString(const wxSheetCoords &coords )  
{
   if(m_formula_string.IsEmpty() || !IsEditMode(coords))
   { 
	SheetAdapterWx * adapter = GetSheetAdapter();
     CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return(buffer);
  }
  return(m_formula_string);
}

/// So, we have to save the temp string in our formula buffer as we don't
// send it to the object until there is an actual enter
void DefaultSheetTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
}


wxString ShowFinder(wxWindow *parent,  const UTL_LimitTable::LimitNames names)
{
	wxString strName;
	FinderDlg dlg (parent,wxID_ANY,"Find LimitStruct by Name",names);
  SharedMemory::reverse_lock reverseShmLock;
	if (wxID_OK ==dlg.ShowModal())
	{
		strName = "";
		strName += dlg.GetStringSelection() ;
	}
	return strName;
}

wxString ShowFinder(wxWindow *parent, const UTL_LimitTable::TestNumbers test)
{
	wxString strName;
	FinderDlg dlg (parent,wxID_ANY,"Find LimitStruct by Test Number",test);
  SharedMemory::reverse_lock reverseShmLock;
	if (wxID_OK ==dlg.ShowModal())
	{
		strName = "";
		strName += dlg.GetStringSelection() ;
	}
	return strName;
}



//----------------------------------------------------------------------------
//
// SingleLinePopup -- from samples/popup
//
//----------------------------------------------------------------------------
IMPLEMENT_CLASS(SingleLinePopup, wxPopupTransientWindow)
BEGIN_EVENT_TABLE(SingleLinePopup,wxPopupTransientWindow)
    EVT_MOUSE_EVENTS( SingleLinePopup::OnMouse )
	EVT_KEY_DOWN (SingleLinePopup::OnKeyDown)
	EVT_KEY_UP (SingleLinePopup::OnKeyDown)
    EVT_SIZE( SingleLinePopup::OnSize )
    EVT_SET_FOCUS( SingleLinePopup::OnSetFocus )
    EVT_KILL_FOCUS( SingleLinePopup::OnKillFocus )
END_EVENT_TABLE()

SingleLinePopup::SingleLinePopup( wxWindow *parent, wxPoint pos, wxColour ForeColor, wxColour BackColor )
  :wxPopupTransientWindow( parent ),bFromSpreadSheet(false),cellCoords(wxNullSheetCoords), mousePt(-1,-1),m_tipsTimer(NULL)
{

	wxTextAttr attr;
	wxBoxSizer *PopupMsgMessageSizer =new wxBoxSizer(wxHORIZONTAL);
	PopupMsgTxt = new wxRichTextCtrl(this, ID_POPUPMSG_TXT, _("Open Editor For:"), wxDefaultPosition, wxSize(210,30), 0,  wxDefaultValidator, _T("ID_POPUPMSG_TXT"));
	
	bool bStylesSupported = PopupMsgTxt->GetStyle(0,attr);
	attr = PopupMsgTxt->GetDefaultStyle();
	//if (bStylesSupported)
// 	{
//         wxFont fnt = attr.GetFont ();
// 		fnt.SetUnderlined(true);
// 		attr.SetFont(fnt);
// 		PopupMsgTxt->SetDefaultStyle(attr);
// 	}
	PopupMsgMessageSizer ->Add(PopupMsgTxt, 0, +wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL);//, 0);
	wxFont fnt = PopupMsgTxt->GetFont();
	fnt.SetUnderlined(true);
	PopupMsgTxt->SetFont(fnt);
	PopupMsgTxt ->SetBackgroundColour(BackColor);//wxColour("YELLOW"));
	PopupMsgTxt ->SetForegroundColour (ForeColor);

// 
// 	objNameTxt = new wxTextCtrl(this, ID_POPUPMSG_TXT, _("Object"), wxPoint(110,0), wxSize(100,25));//, 0,  wxDefaultValidator, _T("ID_POPUPMSG_TXT"));
// 	objNameTxt->SetFont(fnt);
// 	objNameTxt ->SetBackgroundColour(BackColor);//wxColour("YELLOW"));
// 	objNameTxt ->SetForegroundColour (wxColour("BLUE"));
// 	PopupMsgMessageSizer ->Add(objNameTxt, 0, wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL);//, 0);
	CloseBtn = new wxButton(this, ID_HIDE_TXT, _("X"), wxDefaultPosition, wxSize(25,30), 0, wxDefaultValidator, _T("ID_HIDE_TXT"));
	PopupMsgMessageSizer ->Add(CloseBtn, 0, +wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL,5);//, 0);

// 	//HideTxt = new wxTextCtrl(this, ID_POPUPMSG_TXT, _("Close"), wxPoint(210,0), wxSize(50,25));//, 0,  wxDefaultValidator, _T("ID_POPUPMSG_TXT"));
// 	HideTxt = new wxRichTextCtrl(this, ID_POPUPMSG_TXT, _("Close"), wxPoint(210,0), wxSize(50,30));//, 0,  wxDefaultValidator, _T("ID_POPUPMSG_TXT"));
// 	HideTxt->SetFont(fnt);
// 	HideTxt ->SetBackgroundColour(BackColor);//wxColour("YELLOW"));
// 	HideTxt ->SetForegroundColour (wxColour("BLACK"));
// 	//HideTxt->SetUnderlined(true);
	
//	PopupMsgMessageSizer ->Add(HideTxt, 0, wxEXPAND|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL);//, 0);
	Connect( wxEVT_KEY_UP,
 					 wxKeyEventHandler(SingleLinePopup::OnKeyDown),
 					 NULL, this);
//   PopupMsgTxt->Connect(PopupMsgTxt->GetId(), wxEVT_KEY_DOWN,
// 					 wxKeyEventHandler(SingleLinePopup::OnKeyDown),
// 					 NULL, this);
    PopupMsgTxt->Connect(PopupMsgTxt->GetId(),wxEVT_CHAR,
					 wxKeyEventHandler(SingleLinePopup::OnKeyDown),
					 NULL, this);
  PopupMsgTxt->Connect(wxEVT_MOTION,
				  wxMouseEventHandler(SingleLinePopup::OnMouse),
				  NULL, this);
  PopupMsgTxt->Connect(wxEVT_LEFT_DCLICK,
				  wxMouseEventHandler(SingleLinePopup::OnMouse),
				  NULL, this);
  PopupMsgTxt->Connect(wxEVT_LEFT_DOWN,
				  wxMouseEventHandler(SingleLinePopup::OnMouse),
				  NULL, this);
//  objNameTxt->Connect(wxEVT_LEFT_DOWN,
// 				  wxMouseEventHandler(SingleLinePopup::OnMouse),
// 				  NULL, this);
//  HideTxt->Connect(wxEVT_LEFT_DOWN,
// 				  wxMouseEventHandler(SingleLinePopup::OnHide),
// 				  NULL, this);
//
  CloseBtn->Connect(CloseBtn->GetId(),wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(SingleLinePopup::CloseButtonClicked),(wxObject *)NULL,this);
  static wxCursor handCursor(wxCURSOR_HAND);
		  PopupMsgTxt->SetCursor( handCursor );
  if(m_tipsTimer == NULL)
  {
	  m_tipsTimer = new HyperLinkTipsTimer();
	  m_tipsTimer->SetOwner(this);

  }



    PopupMsgMessageSizer->SetSizeHints(this);
    SetSizer( PopupMsgMessageSizer ); 
	PopupMsgTxt->SetFocus();
	//PopupMsgTxt->Enable(false);
}

SingleLinePopup::~SingleLinePopup()
{
	Close();
	delete PopupMsgTxt;
}
void SingleLinePopup::OnKeyDown(wxKeyEvent& event)
{
	Show(0);
	if(bFromSpreadSheet == true)
	{

		// LimitTableWindow's handler should get a key event here
		if (GetParent () != NULL) {
			if (GetParent()->GetEventHandler()!= NULL) {
            wxPostEvent(GetParent()->GetEventHandler(), event);
			}
		}
// 		}
		wxSheetEvent sheetEvt(0,wxEVT_SHEET_CELL_VALUE_CHANGING,NULL,cellCoords,mousePt);
// 		wxPostEvent(GetParent()->GetEventHandler(), sheetEvt);
	}

//	event.Skip(false);
	
}

void SingleLinePopup::Popup(wxPoint pos, wxWindow *focus)
{ 
  //wxSize sz = GetClientSize();
  //wxPoint pos = GetPosition();
  
  if (focus == NULL)  // try to auto-focus  -- didnt help
    focus = PopupMsgTxt;
  
  wxPopupTransientWindow::Popup(focus ? focus : PopupMsgTxt);
}

void SingleLinePopup::CloseButtonClicked(wxCommandEvent &event)
{
	bDismissHypTip = true;
	Show(0);
}
void SingleLinePopup::OnDismiss()
{
    wxPopupTransientWindow::OnDismiss();
}
#define CALL_CALLBK_FN(object, func) ((object).*(func))
bool SingleLinePopup::ProcessLeftDown(wxMouseEvent& event)
{
	Show(0);
	if(bFromSpreadSheet == true)
	{
		wxSheetEvent sheetEvt(0,wxEVT_SHEET_CELL_LEFT_DCLICK,NULL,cellCoords,mousePt);
		//wxPostEvent(GetParent()->GetEventHandler(), sheetEvt);
		//((LimitTableSheet *)GetParent())->*callBackFn (sheetEvt);
		callBackFn ((LimitTableSheet *)GetParent(), sheetEvt);
	}
	return wxPopupTransientWindow::ProcessLeftDown(event);
}

bool SingleLinePopup::Show( bool show )
{
    GetSizer()->Layout();
	if(m_tipsTimer != NULL)
	{
		if (show) 
		{
			m_tipsTimer->Start(TIPS_TIMER_TICKS, wxTIMER_ONE_SHOT);
			
		}
		else
		{
				m_tipsTimer->Stop();
		}
	}
    return wxPopupTransientWindow::Show(show);
}

void SingleLinePopup::OnSize(wxSizeEvent &event)
{
    event.Skip();
}

void SingleLinePopup::OnSetFocus(wxFocusEvent &event)
{
    event.Skip(false);
}

void SingleLinePopup::OnKillFocus(wxFocusEvent &event)
{
    Show(false);
	//event.Skip();
}

void SingleLinePopup::OnMouse(wxMouseEvent &event)
{
	wxEventType evtType = event.GetEventType();
	if(evtType == wxEVT_LEFT_DOWN)
	{
		wxLogMessage("Processing LeftMouse");
		ProcessLeftDown(event);
	}
	
	Refresh();

  //event.Skip();
}


wxString LimitTableSheet::ShowIncrTypeSelector(PrivacyWrapper<UTL_LimitTable> tobj, wxString &seedStr)
{

	if(tobj == NULL)
		return "";
	int seed = 0;

	wxArrayString EnumItems;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(UnisonCanAccessSharedMemory() && (tryShmLock))
	{
		// we shouldn't be doing this here every time.
		// the strings should be loaded to a static ArraySTring at creation time(of sheet)
		// and only used here. There is no chance that the enum list changes during runtime
		// 
		UTL_LimitTable::IncByTypes types;
		tobj->GetIncByTypes(types);
		int i =0;
		UTL_LimitTable::IncByTypes::iterator it;
		for (it = types.begin(); it != types.end(); it++) 
		{
			wxString str (*it);
			EnumItems.Add(str);
			if(str == seedStr)
				seed = i;
			i++;
		}

		
	}
	wxString usersChoice = "";
	wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
	dlog.SetSelection(seed);

  SharedMemory::reverse_lock reverseShmLock;
	if( dlog.ShowModal() == wxID_OK  
		&& UnisonCanAccessSharedMemory())
	{
    SharedMemory::lock shmLock;
	  wxArrayInt    inttypes;
	  usersChoice = dlog.GetStringSelection();
	//  ExprFundStringToSelection(EXPR_BOOLEAN, usersChoice, inttypes);
	}
	return usersChoice;
}
 
void LTLandmarks::DebugDump()
{
  int ngroups = m_group_array.GetCount();
  fprintf(stderr, "LTLandmarks::DebugDump has %d groups and %d visible rows \n",ngroups, m_visible_rows);
  for(int group = 0; group < ngroups; group++)
  {
    LTDisplayGroup * pg = m_group_array.Item(group);
    if(pg)
    {
      pg->DebugDump();
    }
  }  

}

/**
 * Returns the landmarks for this cache row
 * @param start_cache_row -- row of interest
 * @param the_end_row -- end row
 * @param group_row -- object coordinates for this row in this
 *                  group
 * 
 * @return bool -- true if a group defines this sheet row, false
 *         otherwise
 */
bool LTLandmarks::readGroupRow(int start_cache_row, int& group, int& the_end_row, int& group_row)
{
  int max_group = m_group_array.GetCount();
  for(int ii = 0; ii < max_group; ii++)
  {
    LTDisplayGroup* groupPtr = GetDisplayGroup(ii);
    if(groupPtr && groupPtr->readGroupRow(start_cache_row, the_end_row, group_row ))
    {
      group = groupPtr->GroupId();
      return true;
    }
  }
  return false;
}

bool LTLandmarks::CacheCoordsToSSCoords(int group, int group_row, int& ss_row)
{
  LTDisplayGroup* groupPtr = GetDisplayGroup(group);
  if(groupPtr)  //143826 2012-07-30 MEM
  {
    return groupPtr->CacheCoordsToSSCoords(group_row, ss_row);
  }
   return false;
}

/**
 * FindDisplayGroupIndex locates the group that STARTS at ss_row
 * 
 * @param ss_row
 * 
 * @return int index of the desired group or wxNOT_FOUND if not found
 */

int LTLandmarks::FindDisplayGroupIndex(int ss_row)
{
  int max_group = m_group_array.GetCount();

   // start at the target group. there is no need to fiddle with anything
   // that comes before it.
   for(int ii = 0; ii < max_group; ii++)
   {
      LTDisplayGroup* groupPtr = (LTDisplayGroup*)m_group_array.Item(ii);
      if(groupPtr == NULL){break;}

      if(groupPtr->GetSSRow() == ss_row)
      {
        return ii;
      }
   }
   return wxNOT_FOUND;
}

/** SetState of the target group and then adjust the sheet
 *  row references for all groups that follow below the
 *  target
 *  @param group - index of the group
 *  @param state - true means open, false means closed
 * 
 *  @return cache_row of the group that just changed
 *          state, -1 if error
 *   */
int LTLandmarks::SetState(int group, bool state)
{
  int cache_row = wxNOT_FOUND;
  int ss_start_row = 0;
  int max_group = m_group_array.GetCount();

  // start at the target group. there is no need to fiddle with anything
  // that comes before it.
  for(int ii = group; ii < max_group; ii++)
  {
     LTDisplayGroup* groupPtr = (LTDisplayGroup*)m_group_array.Item(ii);
     if(groupPtr == NULL){return cache_row;}

     // if this is the target group (and it should be), then let's get started
     if(group == ii)
     {
       // how many rows are possible in this group - this is the number of object rows/cache rows
       int group_rows = groupPtr->GetNumCacheRows(); 

       // on what sheet row does this group start?
       ss_start_row = groupPtr->GetSSRow();

       // set the state
       groupPtr->SetState(state);

       // now update the visible rows based upon whether we opened/closed it.
       groupPtr->SetDisplayRowCount(state?group_rows:1, ss_start_row);

       // sets us up for the next row.
       ss_start_row += groupPtr->GetDisplayRowCount();

       // calculate how much the sheet rows have changed by
       // if we opened the group, then we changed by group_rows - the heading row that remained open.
       // if we closed the group, then we changed by -group_rows - the heading row that remains open
       int num_rows_changed = state ? group_rows - 1 : 1 -  group_rows;
       // now update the total visible count by updating by the change amount
       int total_rows = GetNumVisible();
       total_rows += num_rows_changed;
       SetNumVisible(total_rows);

       // return the cache row where this group starts so we can update +/- icon
       cache_row = groupPtr->GetCacheRow();
     }
     else
     {
       // this is where we adjust the sheet row references down.
       groupPtr->SetSSRow(ss_start_row);

       // sets us up for the next row.
       ss_start_row += groupPtr->GetDisplayRowCount();
     }
  }
  return cache_row;
}


// Despite what the documentation was saying, I see no evidence that the chain of wxObjArray's are
// destructed. -- thanks for the leak
void LTLandmarks::Flush() 
{
  int max_group = m_group_array.GetCount();
  for(int ii = 0; ii < max_group; ii++)
  {
    LTDisplayGroup* group = (LTDisplayGroup*)m_group_array.Item(0);
    m_group_array.RemoveAt(0); // don't have to advance the index as it smushes for us.
    if(group)
    {
      delete group;
    }
  }
  m_group_array.Empty();
}

/**
 * GetDisplayGroup gets the display group at the given index. It returns NULL if group is out of bounds.
 * 
 * @param group  index for the group to get.
 * 
 * @return Ptr to display group or NULL
 */
LTDisplayGroup* LTLandmarks::GetDisplayGroup(int group)
{
  if(group >= 0 && group < GetNumGroups())
  {
    return m_group_array.Item(group);
  }
  return NULL;
}

/**
 * LTLandmarks::SSCoordsToCacheCoords converts the given sheet row and sheet column to
 * where the cache table coordinates.
 * 
 * @param ss_row    Sheet row
 * @param ss_col    Sheet column
 * @param cache_row reference to the cache_row. On return, this is set to the row coordinate of the cache cell.
 * @param cache_col reference to the cache_col. On return, this is set to the col coordinate of the cache cell.
 * However, if the column is beyond what is handled by this diplay row, then it returns -1.
 * 
 * @return bool True if both cache_row and cache_col are > -1.
 */
bool LTLandmarks::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
  int max_group = m_group_array.GetCount();
  for(int ii = 0; ii < max_group; ii++)
  {
    LTDisplayGroup* group = GetDisplayGroup(ii);
    if(group)
    {
      if (group->SSCoordsToCacheCoords(ss_row, ss_col, cache_row, cache_col))
      {
        return (cache_col >=0 && cache_row >= 0);
      }
    }
  }
  return false;
}

/**
 * Constructor for a group landmark
 * @param the_group_id - which group is this
 * @param state -- true means open
 * @param cache_row_start -- where the cache row starts
 * @param cache_num_rows -- number of rows in the group
 * @param ss_row_start -- where the sheet row starts
 */
LTDisplayGroup::LTDisplayGroup(int the_group_id, bool state, int cache_row_start, int cache_num_rows, int ss_row_start) 
:
  m_ss_row_start(ss_row_start), // know where the ss rows start
  m_ss_row_end(ss_row_start + cache_num_rows),   // convenience variable so we can determine if a ss_row is in this group
  m_visible_rows(cache_num_rows), // number of rows visible in the ss (either 1 or m_num_rows
  m_cache_row_start(cache_row_start), // where the first cache row is for this group
  m_cache_row_end(cache_row_start + cache_num_rows),   // where the last cache row is for this group - inclusive
  m_cache_num_rows(cache_num_rows),     // number of rows for the group in the object
  m_group_id(the_group_id),     // block heading rows have group id = -1 <-- No according to Mira
  m_state(state)    // true if the group is open, false if closed
{
  // now update the number of visible based upon the state
  if(!m_state)
  {
    m_visible_rows = 1; // only the group row is shown when the group is shown
  }
  // and the ss_row end
  m_ss_row_end = ss_row_start + m_visible_rows;
}

void LTDisplayGroup::SetState(bool state)
{
  m_state = state;
}
/**
 * Checks if ss_row is defined by this group
 * @param ss_row -- row of interest
 * 
 * @return bool -- true if handled by this group in this state,
 *         false otherwise
 */
bool LTDisplayGroup::Contains(int ss_row)
{
  return (m_ss_row_start <= ss_row && ss_row < m_ss_row_end);
}

/**
 * Checks if cache_row is defined by this group
 * @param cache_row -- row of interest
 * 
 * @return bool -- true if handled by this group in this state,
 *         false otherwise
 */
bool LTDisplayGroup::CacheContains(int cache_row)
{
  return (m_cache_row_start <= cache_row && cache_row < m_cache_row_end);
}

/**
 * If this group handles this sheet, then return the cache and
 * object coordinates. Note that these vaules treat the group
 * coordinates as if they are expanded.
 * @param start_cache_row -- row of interest
 * @param the_end_row -- end row
 * @param group_row -- object coordinates for this row in this
 *                  group
 * 
 * @return bool -- true if group defines this sheet row, false
 *         otherwise
 */
bool LTDisplayGroup::readGroupRow(int start_cache_row, int& the_end_row, int& group_row)
{
  // if the input cache_row is in this group, then handle it
  if(CacheContains(start_cache_row))
  {
    // it is possible that the input cache row is not the start of the object.
    // so calcute what cache_row is being asked for
    group_row = start_cache_row - m_cache_row_start;
    // the end of the group in the cache doesn't need calculation
    the_end_row = m_cache_row_end;
    return true;
  }
  return false;
}


bool LTDisplayGroup::CacheCoordsToSSCoords(int group_row, int& ss_row)
{
  ss_row = -1;
  // if we're in the range of this group
   if(CacheContains(m_cache_row_start+group_row))
   {
     ss_row = m_ss_row_start + group_row;
   }
   return ss_row != -1;
}
/**
 * LTDisplayGroup::SSCoordsToCacheCoords converts the given sheet row and sheet column to
 * where the cache table coordinates.
 * 
 * @param ss_row    Sheet row
 * @param ss_col    Sheet column
 * @param cache_row reference to the cache_row. On return, this is set to the row coordinate of the cache cell.
 * @param cache_col reference to the cache_col. On return, this is set to the col coordinate of the cache cell.
 * However, if the column is beyond what is handled by this diplay row, then it returns -1.
 * 
 * @return bool True if both cache_row and cache_col are > -1.
 */
bool LTDisplayGroup::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
  if(Contains(ss_row))
  {
    int offset = ss_row - m_ss_row_start;

    cache_row = offset + m_cache_row_start;

    if(cache_row > m_cache_row_start+ m_visible_rows)
    {
      cache_row = -1; 
    }
    cache_col = ss_col;

    return (true);
  }
  return false;
}

void LTDisplayGroup::DebugDump()
{
  fprintf(stderr, "\t\tLTDisplayGroup::DebugDump Group(%d) sheet start (%d) visible rows(%d) cache(%d - %d for %d rows) is %s\n", 
 		  GroupId(), m_ss_row_start, m_visible_rows, m_cache_row_start, m_cache_row_end,  m_cache_num_rows, m_state?"open":"closed");
}


