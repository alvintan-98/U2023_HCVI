// BringupApp.cpp: implementation of the CSCBringupApp class.
//
//////////////////////////////////////////////////////////////////////


// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY
#define COMPONENT "Bringup"
#define CCASE_ID_STR "*main*DMD_v1b_Integration*23"
#define CCASE_BUGFIX_LABEL ""
// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#if !wxUSE_MDI_ARCHITECTURE
#error You must set wxUSE_MDI_ARCHITECTURE to 1 in setup.h!
#endif

#include "wx/textfile.h"
#include "wx/cmdline.h"
#include <iostream>//for std::cout

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Tester.h"
#include "MemRawDoc.h"
#include "MemChnlRawDoc.h"
#include "MemChnlRawView.h"
#include "EsetDoc.h"
#include "EsetView.h"
#include "Dpin96FailCounterView.h"
#include "Dpin96FailCounterDoc.h"
#include "Dpin96ScanDataView.h"
#include "Dpin96ScanDataDoc.h"
#include "HistoryRamView.h"
#include "HistoryRamDoc.h"
#include "TgHistoryRamView.h"
#include "TgHistoryRamDoc.h"
#include "SramDoc.h"
#include "SramView.h"
#include "BringupDoc.h"
#include "UramLvmDoc.h"
#include "UramLvmView.h"
#include "UramBraDoc.h"
#include "UramBraView.h"
#include "VIS16MeasView.h"
#include "FormatLogicRamView.h"
#include "FormatLogicRamDoc.h"
#include "RegisterMap.h"
#include "VenusView.h"
#include "PpmuView.h"
#include "PpmuDoc.h"
#include "Dpin96CntrResView.h"
#include "Dpin96CntrResDoc.h"
#include "PateDriverDoc.h"
#include "PateDriverView.h"
#include "PateComparatorDoc.h"
#include "PateComparatorView.h"
#include "PateDiagAndTestDoc.h"
#include "PateDiagAndTestView.h"
#include "Dps16BlockDiagramView.h"
#include "Dps16BlockDiagramDoc.h"
#include "VIS16MainDiagramView.h"
#include "VIS16MainDiagramDoc.h"
#ifdef VIS16_SELFTEST
#include "VIS16SelftestDiagramView.h"
#include "VIS16SelftestDiagramDoc.h"
#endif
#include "VIS16CompPanelDiagramView.h"
#include "VIS16CompPanelDiagramDoc.h"
#include "BPMLogicEventConfigView.h"
#include "BPMLogicEventConfigDoc.h"
#include "BPMSlotEventRoutingView.h"
#include "BPMSlotEventRoutingDoc.h"
#include "BPMLogicEventAndOrView.h"
#include "BPMLogicEventAndOrDoc.h"
#include "ApgDcmMuxDoc.h"
#include "ApgDcmMuxView.h"
#include "PElevelsDoc.h"
#include "PElevelsView.h"
#include "PeDriveCompareStateDoc.h"
#include "PeDriveCompareStateView.h"



#include "Debuger.h"

#define SUCCESS_CODE 0
#define SEMANTIC_ERROR_CODE 2
#define SYNTAX_ERROR_CODE 3

using namespace std;

// the code below defines a IMPLEMENT_WXWIN_MAIN macro which you can use if
// your compiler really, really wants main() to be in your main program (e.g.
// hello.cpp). Now IMPLEMENT_APP should add this code if required.
#ifdef IMPLEMENT_WXWIN_MAIN
#undef IMPLEMENT_WXWIN_MAIN
#endif

#include <vector>
#include <string>
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"

namespace {
	void bootTp() {
		using namespace LTXC;
		std::cout<<"LTXC::Core::TesterBus startup"<<std::endl;
		std::cout<<" Step1: BusDetect"<<std::endl;
		Core::TesterBusIf().busDetect(); // This will load the configurators.

		// Step2: Instantiate instruments.
		std::cout<<" Step2: Instantiate instruments"<<std::endl;
		Core::TesterBusIf().probeBus();

		// Step3: InstrumentTable config 
		std::cout<<" Step3: InstrumentTable config SystemType("
				 <<Core::TesterBusIf().getSystemTypeName()<<")"<<std::endl;
		Core::TesterBusIf().configBus(Core::InstrumentConfig::Update);
		Core::TesterBusIf().initBus();

		// Step4: Probe instruments
		std::cout<<" Step4: Probe instruments"<<std::endl;
		Core::HWContext hwc;
		Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
		Cosmos::BitMask allSlots(iTbl.getAllSlots());
		for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
			Core::Instrument *instr(iTbl.getInstrument(*slot));
			std::cout<<"  Probing: "<<*instr<<std::endl;
			instr->probeConfig(hwc);
		}
		// Step5: Configure ResourceManager
		std::cout<<" Step5: Configure ResourceManager"<<std::endl;
		Core::ResourceManager::Reference().initialize();

		// Step6: Configure instruments
		std::cout<<" Step6: Configure instruments"<<std::endl;
		Core::Resource allRsrcs("AllSystemResources");
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(hwc, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout<<"  Config:  "<<instr<<std::endl;
			instr.hwConfig(hwc, Core::InstrumentConfig::Update);
		}
	}
}

// need to redirect the main to be a tr_main to be enVision.
#define IMPLEMENT_WXWIN_MAIN \
   int tr_main(int argc, char **argv) { bootTp();  return wxEntry(argc, argv); }

IMPLEMENT_CLASS(CSCBringupDocManager, wxDocManager)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBringupDocManager, wxDocManager)
  EVT_MENU(wxID_NEW, CSCBringupDocManager::OnFileNew)  
  EVT_MENU(wxID_OPEN, CSCBringupDocManager::OnFileOpen) 
  EVT_MENU(wxID_SAVE, CSCBringupDocManager::OnFileSave)
  EVT_MENU(wxID_SAVEAS, CSCBringupDocManager::OnFileSaveAs)
  EVT_UPDATE_UI(wxID_SAVEAS, CSCBringupDocManager::OnUpdateFileSaveAs)
END_EVENT_TABLE()
 /* *INDENT-ON* */

#ifdef BU_WXWIN_2_8
// Try to get a more suitable parent frame than the top window,
// for selection dialogs. Otherwise you may get an unexpected
// window being activated when a dialog is shown.
static wxWindow* wxFindSuitableParent()
{
    wxWindow* parent = wxTheApp->GetTopWindow();

    wxWindow* focusWindow = wxWindow::FindFocus();
    if (focusWindow)
    {
        while (focusWindow &&
                !focusWindow->IsKindOf(CLASSINFO(wxDialog)) &&
                !focusWindow->IsKindOf(CLASSINFO(wxFrame)))

            focusWindow = focusWindow->GetParent();

        if (focusWindow)
            parent = focusWindow;
    }
    return parent;
}
#endif

void 
CSCBringupDocManager::OnFileNew(wxCommandEvent & event)
{
    wxGetApp().GetAllDocTempl()->SetFlags(wxTEMPLATE_INVISIBLE);
    event.Skip();
}

void
CSCBringupDocManager::OnFileOpen(wxCommandEvent & event)
{
    wxGetApp().GetAllDocTempl()->SetFlags(wxTEMPLATE_VISIBLE);
    event.Skip();
}

void
CSCBringupDocManager::OnFileSaveAs(wxCommandEvent & event)
{
    wxGetApp().GetAllDocTempl()->SetFlags(wxTEMPLATE_VISIBLE);
    event.Skip();
}


void
CSCBringupDocManager::OnUpdateFileSaveAs(wxUpdateUIEvent & event)
{
    wxDocument *doc = GetCurrentDocument();

    if (doc) {
        wxDocTemplate *pTempl = doc->GetDocumentTemplate();
        wxDocTemplate *pScriptTempl = wxGetApp().GetScriptTempl();
        wxDocTemplate *pAllTempl = wxGetApp().GetAllDocTempl();

        event.Enable((doc != (wxDocument *) NULL)
                     && (pTempl == pScriptTempl || pTempl == pAllTempl));
    }
}

void
CSCBringupDocManager::OnFileSave(wxCommandEvent & event)
{
    wxGetApp().GetAllDocTempl()->SetFlags(wxTEMPLATE_VISIBLE);
    wxDocManager::OnFileSave(event);
}


#ifndef __WXMSW__
wxDocTemplate *
CSCBringupDocManager::FindTemplateForPath(const wxString & path)
{
    wxDocTemplate *theTemplate = (wxDocTemplate *) NULL;

    wxDocTemplate *theAllTemplate = (wxDocTemplate *) NULL;

    // Find the template which this extension corresponds to
    size_t i;

    for (i = 0; i < m_templates.GetCount(); i++) {
        wxDocTemplate *temp = (wxDocTemplate *) m_templates.Item(i)->GetData();

        //<AA>        
        if (temp->GetFileFilter() == "*")
            theAllTemplate = temp;
        //</AA>

        if (temp->FileMatchesTemplate(path)) {
            theTemplate = temp;
            break;
        }

    }
    if (theTemplate)
        return theTemplate;
    else
        return theAllTemplate;
}
#endif

void
CSCBringupDocManager::ActivateDoc(wxDocument * pDoc)
{
    pDoc->GetFirstView()->Activate(true);

    //?????????????????if there is several templates, 3 view
    CSCBringupView *pView = (CSCBringupView *) pDoc->GetFirstView();

    pView->GetMDIChildFrame()->Activate();
}

bool
CSCBringupDocManager::FileAlreadyOpen(const wxString & path,
                                      wxDocument * &pOpDoc)
{
    pOpDoc = 0;
    wxNode *pNode = m_docs.GetFirst();

    while (pNode) {
        wxDocument *pDoc = (wxDocument *) pNode->GetData();
        wxString sName = pDoc->GetFilename();

        if (sName == path) {
            pOpDoc = pDoc;
            return true;
        }

        pNode = pNode->GetNext();
    }
    return false;
}

#ifndef BU_WXWIN_2_8
wxDocument *
CSCBringupDocManager::CreateDocument(const wxString & path, long flags)
{
    wxDocTemplate **templates = new wxDocTemplate *[m_templates.Number()];
    int i;
    int n = 0;

    for (i = 0; i < m_templates.Number(); i++) {
        wxDocTemplate *temp = (wxDocTemplate *) (m_templates.Nth(i)->Data());

        if (temp->IsVisible()) {
            templates[n] = temp;
            n++;
        }
    }
    if (n == 0) {
        delete[]templates;
        return (wxDocument *) NULL;
    }
    // If we've reached the max number of docs, close the
    // first one.




    if (GetDocuments().Number() >= m_maxDocsOpen) {
        wxDocument *doc = (wxDocument *) GetDocuments().First()->Data();

        if (doc->Close()) {
            // Implicitly deletes the document when
            // the last view is deleted
            doc->DeleteAllViews();

            // Check we're really deleted
            if (m_docs.Member(doc))
                delete doc;


        } else {
            delete[]templates;
            return (wxDocument *) NULL;
        }
    }
    // New document: user chooses a template, unless there's only one.
    if (flags & wxDOC_NEW) {
        if (n == 1) {
            wxDocTemplate *temp = templates[0];

            delete[]templates;
            wxDocument *newDoc = temp->CreateDocument(path, flags);

            if (newDoc) {
                newDoc->SetDocumentName(temp->GetDocumentName());
                newDoc->SetDocumentTemplate(temp);
                newDoc->OnNewDocument();
            }
            return newDoc;
        }

        wxDocTemplate *temp = SelectDocumentType(templates, n);

        delete[]templates;
        if (temp) {
            wxDocument *newDoc = temp->CreateDocument(path, flags);

            if (newDoc) {
                newDoc->SetDocumentName(temp->GetDocumentName());
                newDoc->SetDocumentTemplate(temp);
                newDoc->OnNewDocument();
            }
            return newDoc;
        } else
            return (wxDocument *) NULL;
    }
    // Existing document
    wxDocTemplate *temp = (wxDocTemplate *) NULL;

    wxString path2(wxT(""));

    if (path != wxT(""))
        path2 = path;


    if (flags & wxDOC_SILENT)
        temp = FindTemplateForPath(path2);
    else
        temp = SelectDocumentPath(templates, n, path2, flags);

    delete[]templates;

    //<AA>
    wxDocument *pOpDoc = 0;

    if (FileAlreadyOpen(path2, pOpDoc)) {
        ActivateDoc(pOpDoc);
        return pOpDoc;          //(wxDocument *) NULL;
    }
    //</AA>
    if (temp) {
        wxDocument *newDoc = temp->CreateDocument(path2, flags);

        if (newDoc) {
            newDoc->SetDocumentName(temp->GetDocumentName());
            newDoc->SetDocumentTemplate(temp);
            if (!newDoc->OnOpenDocument(path2)) {
                newDoc->DeleteAllViews();
                // delete newDoc; // Implicitly deleted by DeleteAllViews
                return (wxDocument *) NULL;
            }
            AddFileToHistory(path2);
        }
        return newDoc;
    }

    return (wxDocument *) NULL;
}
#else
wxDocument *CSCBringupDocManager::CreateDocument(const wxString& path, long flags)
{
    wxDocTemplate   **templates = new wxDocTemplate *[m_templates.GetCount()];
    int               n = 0;

    for (size_t i = 0; i < m_templates.GetCount(); i++)
    {
        wxDocTemplate *temp = (wxDocTemplate *)(m_templates.Item(i)->GetData());
        if (temp->IsVisible())
        {
            templates[n] = temp;
            n ++;
        }
    }
    if (n == 0)
    {
        delete[] templates;
        return (wxDocument *) NULL;
    }

    wxDocument* docToClose = NULL;

    // If we've reached the max number of docs, close the
    // first one.
    if ( (int)GetDocuments().GetCount() >= m_maxDocsOpen )
    {
        wxDocument *doc = (wxDocument *)GetDocuments().GetFirst()->GetData();
        docToClose = doc;
    }

    // New document: user chooses a template, unless there's only one.
    if (flags & wxDOC_NEW)
    {
        if (n == 1)
        {
            if (docToClose)
            {
                if (!CloseDocument(docToClose, false))
                {
                    delete[] templates;
                    return NULL;
                }
            }

            wxDocTemplate *temp = templates[0];
            delete[] templates;
            wxDocument *newDoc = temp->CreateDocument(path, flags);

            if (newDoc)
            {
                newDoc->SetDocumentName(temp->GetDocumentName());
                newDoc->SetDocumentTemplate(temp);
                if (!newDoc->OnNewDocument() )
                {
                     // Document is implicitly deleted by DeleteAllViews
                     newDoc->DeleteAllViews();
                     return NULL;
                }
            }
            return newDoc;
        }

        wxDocTemplate *temp = SelectDocumentType(templates, n);
        delete[] templates;
        if (temp)
        {
            if (docToClose)
            {
                if (!CloseDocument(docToClose, false))
                {
                    return NULL;
                }
            }

            wxDocument *newDoc = temp->CreateDocument(path, flags);

            if (newDoc)
            {
                newDoc->SetDocumentName(temp->GetDocumentName());
                newDoc->SetDocumentTemplate(temp);
                if (!newDoc->OnNewDocument() )
                {
                     // Document is implicitly deleted by DeleteAllViews
                     newDoc->DeleteAllViews();
                     return NULL;
                }
            }
            return newDoc;
        }
        else
            return (wxDocument *) NULL;
    }

    // Existing document
    wxDocTemplate *temp;

    wxString path2 = path;

    if (flags & wxDOC_SILENT)
    {
        temp = FindTemplateForPath(path2);
        if (!temp)
        {
            // Since we do not add files with non-default extensions to the FileHistory this
            // can only happen if the application changes the allowed templates in runtime.
            (void)wxMessageBox(_("Sorry, the format for this file is unknown."),
                                _("Open File"),
                               wxOK | wxICON_EXCLAMATION, wxFindSuitableParent());
        }
    }
    else
        temp = SelectDocumentPath(templates, n, path2, flags);

    delete[] templates;

    //<AA>
    wxDocument *pOpDoc = 0;

    if (FileAlreadyOpen(path2, pOpDoc)) {
        ActivateDoc(pOpDoc);
        return pOpDoc;          //(wxDocument *) NULL;
    }
    //</AA>

    if (temp)
    {
        if (docToClose)
        {
            if (!CloseDocument(docToClose, false))
            {
                return NULL;
            }
        }

        //see if this file is already open
        for (size_t i = 0; i < GetDocuments().GetCount(); ++i)
        {
            wxDocument* currentDoc = (wxDocument*)(GetDocuments().Item(i)->GetData());
#ifdef __WXMSW__
            //file paths are case-insensitive on Windows
            if (path2.CmpNoCase(currentDoc->GetFilename()) == 0)
#else
            if (path2.Cmp(currentDoc->GetFilename()) == 0)
#endif
            {
                //file already open. Just activate it and return
                if (currentDoc->GetFirstView())
                {
                    ActivateView(currentDoc->GetFirstView(), true);
                    if (currentDoc->GetDocumentWindow())
                        currentDoc->GetDocumentWindow()->SetFocus();
                    return currentDoc;
                }
            }
        }

        wxDocument *newDoc = temp->CreateDocument(path2, flags);
        if (newDoc)
        {
            newDoc->SetDocumentName(temp->GetDocumentName());
            newDoc->SetDocumentTemplate(temp);
            if (!newDoc->OnOpenDocument(path2))
            {
                newDoc->DeleteAllViews();
                // delete newDoc; // Implicitly deleted by DeleteAllViews
                return (wxDocument *) NULL;
            }
            // A file that doesn't use the default extension of its document
            // template cannot be opened via the FileHistory, so we do not
            // add it.
            if (temp->FileMatchesTemplate(path2))
                AddFileToHistory(path2);
        }
        return newDoc;
    }

    return (wxDocument *) NULL;
}
#endif

CSCBringupDoc *
CSCBringupDocManager::FindDoc(wxString strFullPath)
{
    wxList & lstDocs = wxGetApp().GetDocManager()->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCBringupDoc))
            && strFullPath == pDoc->GetFilename())
            return (CSCBringupDoc *) pDoc;
    }
    return NULL;
}

///////////////////////////////////////////////////////////////////////////////////
//                          CSCBringupApp
///////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_APP(CSCBringupApp)

    CSCBringupApp::CSCBringupApp(void)
{

    m_pFrame = (CSCBringupFrame *) NULL;
    m_pDocManager = (CSCBringupDocManager *) NULL;
    m_eBuMode = BU_REGULAR;

#if defined(__WXGTK__)

//        // B. White, 2005-12-07
//        setenv("DMD_DPIN96_MULTISITELESS", "1", 1);

    m_pStdoutThread = NULL;
    m_stdoutOrigin = NULL;
    m_pMutex = NULL;
    m_pCondition = NULL;

#endif //defined(__WXGTK__)

}

bool
CSCBringupApp::OnInit(void)
{  
  m_retCode = 0;
  m_bStopOnFail = false;
  
  if (wxGetApp().argc > 1) {
    GetCommandSw_and_Params();
  }
  
  if( m_eBuMode == BU_BATCH )
  {
    InitBM();
  }
  else
  {
    CreateTemplates();
    CreateFrame();   
  }

    if (wxGetApp().argc > 1) {
        bool fDocCreated = TRUE;
        wxString* arg;
        size_t param_count = m_parameters.GetCount();

        for (size_t m = 0; m < param_count; m++) {
            wxFileName* file_name = new wxFileName(m_parameters[m]);

            file_name->MakeAbsolute();
            arg = new wxString(file_name->GetFullPath());
            wxTextFile file(*arg);

            if (file.Exists()) {                

                if(m_eBuMode == BU_BATCH)
                {
                  m_retCode = RunBM(*file_name);
                  if(m_retCode == SYNTAX_ERROR_CODE)//if there is syntax errors - return
                  {                   
					delete file_name;
					delete arg;
                    ExitBM(m_retCode);                    
                    //return FALSE;
                  }
                }
                else{
                  m_pDocManager->CreateDocument(*arg, wxDOC_SILENT);
                  fDocCreated = FALSE;
                }

            } else {
                wxString message;

                message.Printf("Sorry, could not open %s.", arg->c_str());
                if(m_eBuMode == BU_BATCH)
                {
                  std::cout<<message<<std::endl;
                  m_retCode = 1;
				  delete file_name;
				  delete arg;
                  return FALSE;
                }
                else
                {
                  _MessageBox(message, _T("Warning"));
                }
                
            }
			delete arg;
			delete file_name;
        }

        if(m_eBuMode == BU_BATCH)
        {
          //m_pFrame->Close();
          
          ExitBM(m_retCode);                    
          return TRUE;                    
        }
        
        if (fDocCreated) {
            m_pDocManager->CreateDocument(wxT(""), wxDOC_NEW);
        }
    } else
#if 0 && defined(__WXDEBUG__) //&& defined(EMULATOR)
        //CreatePateDiagAndTestDiagram(0);
        //CreateUramLvmView(0, 0, 0, "Hex");
		//CreateVis16MainDiagram(0);
		//CreateVIS16MeasView(0);
		//CreateVis16CompPanelDiagram(0);
		//CreateVis16SelftestDiagram(0);
		//CreateApgDcmMuxView();
		//CreateHistoryRamView(0, 0, 9, "Hex");
		//CreatePElevels();
		CreatePeDriveCompareState();
#else
        m_pDocManager->CreateDocument(wxT(""), wxDOC_NEW);
#endif


    if (CSCInstrument::InstrumentCount())
        m_pFrame->IntrumentChanged();

/*#if 1 && defined(__WXDEBUG__) && defined(EMULATOR)
    {                           /////////////////////////////////////////////////DELETE THIS BLOCK///////////
        wxCommandEvent event;

        event.SetInt(0);
        GetFrame()->OnTreeHide(event);
    }                           /////////////////////////////////////////////////DELETE THIS BLOCK///////////
#endif
*/    
    return TRUE;
}

int
CSCBringupApp::OnExit(void)
{    
    delete m_pDocManager;
    
    return m_retCode;
}

void CSCBringupApp::InitBM()
{
    m_pTester = new CSCBuTester(NULL);
    CSCInstrument::SetTester(m_pTester);
    m_pTester->InitTester();

    m_pDebugger = new CSCDebugger(m_pTester);    
}

void CSCBringupApp::ExitBM(int ret_code)
{      
  if (m_pDebugger) {
    delete m_pDebugger;
  }
  if (m_pTester) {
    delete m_pTester;
  }    

  Exit(ret_code);
}

int
CSCBringupApp::RunBM(wxFileName& file)
{  
   int iInstCount = m_pTester->InstrumentCount();
    if(iInstCount == 0)      
      return SEMANTIC_ERROR_CODE;//??

    CSCInstrument *pInst = m_pTester->GetInstrument(0);	

    m_pDebugger->SetActiveInstrument(pInst);
    
    wxString strTitle = file.GetFullName();    

    m_pDebugger->InitDebuggerBM(file);

    strTitle += " : Running script ...\n";

    cout << strTitle.c_str();
    
    int retSyn = m_pDebugger->RunBM(this);

    int retSem = StopBM();

    if(retSyn)
      return SYNTAX_ERROR_CODE;
    else
      if(retSem)
        return SEMANTIC_ERROR_CODE;
      else
        return SUCCESS_CODE;    
}

int
CSCBringupApp::StopBM()
{  
  if (m_pDebugger->m_sMessage.empty()) {
    std::cout<<"\n";
  } else {
    std::cout<<m_pDebugger->m_sMessage.c_str();
  }
    
  int ret = m_pDebugger->
    ReplaceRdDataBM( CSCBuCommon::DATA_HEX);  
  
  return ret;
}


void
CSCBringupApp::GetCommandSw_and_Params()
{  
  m_bStopOnFail = false;
  m_bSaveChanges = false;

  m_switches.Empty();
  m_parameters.Empty();

  //separating switches and parameters
  for (int i = 1; i < wxGetApp().argc; i++) {
      wxString strVal = wxGetApp().argv[i];

      if (strVal.Len() > 1 && strVal.GetChar(0) == '-' && strVal.GetChar(1) != '-')       //short option
          m_switches.Add(strVal);
      else if (strVal.Len() > 2 && strVal.GetChar(0) == '-' && strVal.GetChar(1) == '-')  //long option
          m_switches.Add(strVal);
      else
          m_parameters.Add(strVal);
  }
  //

  
  size_t count = m_switches.GetCount();

  for (size_t n = 0; n < count; n++) {

    const char* pArg = m_switches[n].c_str();

#if 0
      if ( wxStricmp(pArg, "-v") == 0 || wxStricmp(pArg, "--version") == 0) {          
          
          Exit(0);
      } else  
#endif
          if (wxStricmp(pArg, "-l") == 0 
                  || wxStricmp(pArg, "--lite") == 0) {
          m_eBuMode = BU_LIGHT;
          
          wxPrintf("Only the low-level read/write commands will be available (e.g. RL, WL)\n");
          fflush(stdout);
          break;
      } else if (wxStricmp(pArg, "-h") == 0 
                || wxStricmp(pArg, "--help") == 0) {          

          wxPrintf
#if 0
//              ("Usage: bringup [-l] [-v] [-h] [-p] [ [-b [-s]] input file...]\n\t 
//-v, --version\t\t Print ClearCase Version ID\n\t 
#endif

              ("Usage: bringup [-l] [-h] [-p] [ [-b [-s]] input file...]\n\n\t \
-l, --lite\t\t Only the low-level read/write commands\n\t\t \
\t\t will be available (e.g. RL, WL)\n\t \
-p, --stop_on_fail \t Execution of bringup scripts stops on fail\n\t \
-b, --batch \t\t Command line execution of bringup scripts \n\t \
-s, --save_changes \t Save script files after running in batch mode \n\t \
-h, --help\t\t Print available options\n");
          
          fflush(stdout);
          Exit(0);
      }  else if (wxStricmp(pArg, "-p") == 0 
                  || wxStricmp(pArg, "--stop_on_fail") == 0) {          
         m_bStopOnFail = true;

      } else if (wxStricmp(pArg, "-b") == 0 
                 || wxStricmp(pArg, "--batch") == 0) {          
          m_eBuMode = BU_BATCH;
        

      } else if (wxStricmp(pArg, "-s") == 0 
                 || wxStricmp(pArg, "--save_changes") == 0) {          
        if( m_eBuMode == BU_BATCH){
         m_bSaveChanges = true;
        }
        else{          
          wxPrintf("Option `%s` must be used in batch mode and after -b switch\n", pArg);
          
          fflush(stdout);
          Exit(0);
        }         
      }
      else {          

          wxPrintf("Unknown option: `%s`.\nUsage: \
bringup [-l] [-v] [-h] [-p] [ [-b [-s]] input file...]\n", pArg);
          
          fflush(stdout);
          Exit(0);
      }
  }

}

void
CSCBringupApp::CreateFrame()
{
   m_pFrame =
        new CSCBringupFrame((wxDocManager *) m_pDocManager, (wxFrame *) NULL,
                            _T("Bringup Tool"), wxPoint(0, 0), wxSize(1066,
                                                                      630),
                            wxDEFAULT_FRAME_STYLE
                            /*| wxNO_FULL_REPAINT_ON_RESIZE */ , m_bStopOnFail);

#ifdef __WXMSW__
    m_pFrame->SetIcon(wxIcon(_T("doc")));
#endif
#ifdef __X__
    m_pFrame->SetIcon(wxIcon(_T("doc.xbm")));
#endif


    m_pFrame->CreateMainFrameMenuBar();
    m_pFrame->Centre(wxBOTH);        
    m_pFrame->Show(TRUE);    

    SetTopWindow(m_pFrame);
}

void
CSCBringupApp::CreateTemplates()
{
    m_pDocManager = new CSCBringupDocManager;

    m_pScriptDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Bringup Script"), _T("*.bts"),
                          _T(""), _T("bts"), _T("Bringup Doc"),
                          _T("Bringup View"), CLASSINFO(CSCBringupDoc),
                          CLASSINFO(CSCBringupView));

    m_pAllDocTempl =
        new wxDocTemplate(m_pDocManager, _T("All Files"), _T("*"), _T(""),
                          _T(""), _T("All Doc"), _T("All View"),
                          CLASSINFO(CSCBringupDoc),
                          CLASSINFO(CSCBringupView));
    m_pAllDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);     //for first create new

    m_pRawMemDocTempl =
        new wxDocTemplate(m_pDocManager, _T("MemRaw"), _T("*.?"), _T(""),
                          _T("bt"), _T("MemRaw Doc"), _T("MemRaw View"),
                          CLASSINFO(CSCMemRawDoc), CLASSINFO(CSCMemRawView));
    m_pRawMemDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pEsetDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Eset"), _T("*.?"), _T(""),
                          _T("bt"), _T("Eset Doc"), _T("Eset View"),
                          CLASSINFO(CSCEsetDoc), CLASSINFO(CSCEsetView));
    m_pEsetDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

	 m_pDpin96FailCounterDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Dpin96FailCounter"), _T("*.?"), _T(""),
                          _T("bt"), _T("Dpin96FailCounter Doc"), _T("Dpin96FailCounter View"),
                          CLASSINFO(CSCDpin96FailCounterDoc), CLASSINFO(CSCDpin96FailCounterView));
    m_pDpin96FailCounterDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pHistoryRamDocTempl =
        new wxDocTemplate(m_pDocManager, _T("History RAM"), _T("*.?"), _T(""),
                          _T("bt"), _T("History RAM Doc"),
                          _T("History RAM View"), CLASSINFO(CSCHistoryRamDoc),
                          CLASSINFO(CSCHistoryRamView));
    m_pHistoryRamDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pTgHistoryRamDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Tg History RAM"), _T("*.?"),
                          _T(""), _T("bt"), _T("Tg History RAM Doc"),
                          _T("Tg History RAM View"),
                          CLASSINFO(CSCTgHistoryRamDoc),
                          CLASSINFO(CSCTgHistoryRamView));
    m_pTgHistoryRamDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pMemChnlDocTempl =
        new wxDocTemplate(m_pDocManager, _T("MemChnlRaw"), _T("*.?"), _T(""),
                          _T("bt"), _T("Mem Chnl Doc"), _T("Mem Chnl View"),
                          CLASSINFO(CSCMemChnlRawDoc),
                          CLASSINFO(CSCMemChnlRawView));
    m_pMemChnlDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pRegChnlDocTempl =
        new wxDocTemplate(m_pDocManager, _T("RegChnlRaw"), _T("*.?"), _T(""),
                          _T("bt"), _T("Reg Chnl Doc"), _T("Reg Chnl View"),
                          CLASSINFO(CSCRegChnlRawDoc),
                          CLASSINFO(CSCRegChnlRawView));
    m_pRegChnlDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pDramDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Dram"), _T("*.?"), _T(""),
                          _T("bt"), _T("Dram Doc"), _T("Dram View"),
                          CLASSINFO(CSCDramDoc), CLASSINFO(CSCDramView));
    m_pDramDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pDramRawDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Dram Raw"), _T("*.?"), _T(""),
                          _T("bt"), _T("Dram Raw Doc"), _T("Dram Raw View"),
                          CLASSINFO(CSCDramRawDoc),
                          CLASSINFO(CSCDramRawView));
    m_pDramRawDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

	m_pDpin96ScanDataDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Scan Data"), _T("*.?"), _T(""),
                          _T("bt"), _T("Scan Data Doc"), _T("Scan Data View"),
                          CLASSINFO(CSCDpin96ScanDataDoc),
                          CLASSINFO(CSCDpin96ScanDataView));
    m_pDpin96ScanDataDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pDramCDocTempl =
        new wxDocTemplate(m_pDocManager, _T("DramC"), _T("*.?"), _T(""),
                          _T("bt"), _T("DramC Doc"), _T("DramC View"),
                          CLASSINFO(CSCDramCDoc), CLASSINFO(CSCDramCView));
    m_pDramCDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pSramDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Sram"), _T("*.?"), _T(""),
                          _T("bt"), _T("Sram Doc"), _T("Sram View"),
                          CLASSINFO(CSCSramDoc), CLASSINFO(CSCSramView));
    m_pSramDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pSramRawDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Sram Raw"), _T("*.?"), _T(""),
                          _T("bt"), _T("Sram Raw Doc"), _T("Sram Raw View"),
                          CLASSINFO(CSCSramRawDoc),
                          CLASSINFO(CSCSramRawView));
    m_pSramRawDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pDramFailCapDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Dram Fail Capture"), _T("*.?"),
                          _T(""), _T("bt"), _T("Dram Fail Capture Doc"),
                          _T("Dram Fail Capture View"),
                          CLASSINFO(CSCDramFailCapDoc),
                          CLASSINFO(CSCDramFailCapView));
    m_pDramFailCapDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pDramCFailCapDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Dram Fail Capture"), _T("*.?"),
                          _T(""), _T("bt"), _T("Dram Fail Capture Doc"),
                          _T("Dram Fail Capture View"),
                          CLASSINFO(CSCDramCFailCapDoc),
                          CLASSINFO(CSCDramCFailCapView));
    m_pDramCFailCapDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pUramBraDocTempl =
        new wxDocTemplate(m_pDocManager, _T("UramBra"), _T("*.?"), _T(""),
                          _T("bt"), _T("UramBra Doc"), _T("UramBra View"),
                          CLASSINFO(CSCUramBraDoc),
                          CLASSINFO(CSCUramBraView));
    m_pUramBraDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pVIS16MeasDocTempl =
        new wxDocTemplate(m_pDocManager, _T("VIS16Meas"), _T("*.?"), _T(""),
                          _T(""), _T("VIS16Meas Doc"), _T("VIS16Meas View"),
                          CLASSINFO(CSCVIS16MeasDoc),
                          CLASSINFO(CSCVIS16MeasView));
    m_pVIS16MeasDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pFormatLogicRamDocTempl =
        new wxDocTemplate(m_pDocManager, _T("FormatLogicRam"), _T("*.?"),
                          _T(""), _T("bt"), _T("FormatLogicRam Doc"),
                          _T("FormatLogicRam View"),
                          CLASSINFO(CSCFormatLogicRamDoc),
                          CLASSINFO(CSCFormatLogicRamView));
    m_pFormatLogicRamDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);  //SB

    m_pUramLvmDocTempl =
        new wxDocTemplate(m_pDocManager, _T("UramLvm"), _T("*.?"), _T(""),
                          _T("bt"), _T("UramLvm Doc"), _T("UramLvm View"),
                          CLASSINFO(CSCUramLvmDoc),
                          CLASSINFO(CSCUramLvmView));
    m_pUramLvmDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pVenusDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Venus"), _T("*.?"), _T(""),
                          _T("bt"), _T("Venus Doc"), _T("Venus View"),
                          CLASSINFO(CSCVenusDoc), CLASSINFO(CSCVenusView));
    m_pVenusDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pCentralDocTempl =
        new wxDocTemplate(m_pDocManager, _T("Central Resources"), _T("*.?"),
                          _T(""), _T("bt"), _T("Central Doc"),
                          _T("Central View"), CLASSINFO(CSCDpin96CntrResDoc),
                          CLASSINFO(CSCDpin96CntrResView));
    m_pCentralDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pPpmuDocTempl =
        new wxDocTemplate(m_pDocManager, _T("PPMU"), _T("*.?"), _T(""),
                          _T("bt"), _T("Ppmu Doc"), _T("Ppmu View"),
                          CLASSINFO(CSCPpmuDoc), CLASSINFO(CSCPpmuView));
    m_pPpmuDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pPateDriverDocTempl =
        new wxDocTemplate(m_pDocManager, _T("PateDriver"), _T("*.?"), _T(""),
                          _T("bt"), _T("PateDriver Doc"),
                          _T("PateDriver View"), CLASSINFO(CSCPateDriverDoc),
                          CLASSINFO(CSCPateDriverView));
    m_pPateDriverDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pPateComparatorDocTempl =
        new wxDocTemplate(m_pDocManager, _T("PateComparator"), _T("*.?"),
                          _T(""), _T("bt"), _T("PateComparator Doc"),
                          _T("PateComparator View"),
                          CLASSINFO(CSCPateComparatorDoc),
                          CLASSINFO(CSCPateComparatorView));
    m_pPateComparatorDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pPateDiagAndTestDocTempl =
        new wxDocTemplate(m_pDocManager, _T("PateDiagAndTest"), _T("*.?"),
                          _T(""), _T("bt"), _T("PateDiagAndTest Doc"),
                          _T("PateDiagAndTest View"),
                          CLASSINFO(CSCPateDiagAndTestDoc),
                          CLASSINFO(CSCPateDiagAndTestView));
    m_pPateDiagAndTestDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

	 m_pDps16BlockDiagramDocTemp =
        new wxDocTemplate(m_pDocManager, _T("Dps16BlockDiagram"), _T("*.?"), _T(""),
                          _T("bt"), _T("Dps16BlockDiagram Doc"), _T("Dps16BlockDiagram View"),
                          CLASSINFO(CSCDps16BlockDiagramDoc), CLASSINFO(CSCDps16BlockDiagramView));
    m_pDps16BlockDiagramDocTemp->SetFlags(wxTEMPLATE_INVISIBLE);

	 m_pVis16MainDiagramDocTemp =
        new wxDocTemplate(m_pDocManager, _T("Vis16MainDiagram"), _T("*.?"), _T(""),
                          _T("bt"), _T("Vis16MainDiagram Doc"), _T("Vis16MainDiagram View"),
                          CLASSINFO(CSCVIS16MainDiagramDoc), CLASSINFO(CSCVIS16MainDiagramView));
    m_pVis16MainDiagramDocTemp->SetFlags(wxTEMPLATE_INVISIBLE);

#ifdef VIS16_SELFTEST
	m_pVis16SelftestDiagramDocTemp =
        new wxDocTemplate(m_pDocManager, _T("Vis16SelftestDiagram"), _T("*.?"), _T(""),
                          _T("bt"), _T("Vis16SelftestDiagram Doc"), _T("Vis16SelftestDiagram View"),
                          CLASSINFO(CSCVIS16SelftestDiagramDoc), CLASSINFO(CSCVIS16SelftestDiagramView));
    m_pVis16SelftestDiagramDocTemp->SetFlags(wxTEMPLATE_INVISIBLE);
#endif

	 m_pVis16CompPanelDiagramDocTemp =
        new wxDocTemplate(m_pDocManager, _T("Vis16CompPanelDiagram"), _T("*.?"), _T(""),
                          _T("bt"), _T("Vis16CompPanelDiagram Doc"), _T("Vis16CompPanelDiagram View"),
                          CLASSINFO(CSCVIS16CompPanelDiagramDoc), CLASSINFO(CSCVIS16CompPanelDiagramView));
    m_pVis16CompPanelDiagramDocTemp->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pBPMLogicEventConfigTempl=
        new wxDocTemplate(m_pDocManager, _T("BPMLogicEventConfig"), _T("*.?"), _T(""),
                          _T("bt"), _T("BPMLogicEventConfig Doc"), _T("BPMLogicEventConfig View"),
                          CLASSINFO(CSCBPMLogicEventConfigDoc), CLASSINFO(CSCBPMLogicEventConfigView));
    m_pBPMLogicEventConfigTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pBPMSlotEventRoutingTempl=
        new wxDocTemplate(m_pDocManager, _T("BPMSlotEventRouting"), _T("*.?"), _T(""),
                          _T("bt"), _T("BPMSlotEventRouting Doc"), _T("BPMSlotEventRouting View"),
                          CLASSINFO(CSCBPMSlotEventRoutingDoc), CLASSINFO(CSCBPMSlotEventRoutingView));
    m_pBPMSlotEventRoutingTempl->SetFlags(wxTEMPLATE_INVISIBLE);

	m_pBPMLogicEventAndOrTempl=
        new wxDocTemplate(m_pDocManager, _T("BPMLogicEventAndOr"), _T("*.?"), _T(""),
                          _T("bt"), _T("BPMLogicEventAndOr Doc"), _T("BPMLogicEventAndOr View"),
                          CLASSINFO(CSCBPMLogicEventAndOrDoc), CLASSINFO(CSCBPMLogicEventAndOrView));
    m_pBPMLogicEventAndOrTempl->SetFlags(wxTEMPLATE_INVISIBLE);

    m_pApgDcmMuxDocTempl =
        new wxDocTemplate(m_pDocManager, _T("ApgDcmMux"), _T("*.?"), _T(""),
                          _T("bt"), _T("ApgDcmMux Doc"), _T("ApgDcmMux View"),
                          CLASSINFO(CSCApgDcmMuxDoc),
                          CLASSINFO(CSCApgDcmMuxView));
    m_pApgDcmMuxDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);



	 m_pPElevelsDocTempl = new wxDocTemplate(m_pDocManager, _T("PElevels"), _T("*.?"), _T(""),
                          _T("bt"), _T("PElevels Doc"), _T("PElevels View"),
                          CLASSINFO(CSCPElevelsDoc), CLASSINFO(CSCPElevelsView));
    m_pPElevelsDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

	m_pPeDriveCompareStateDocTempl = new wxDocTemplate(m_pDocManager, _T("PeDriveCompareState"), _T("*.?"), _T(""),
                          _T("bt"), _T("PeDriveCompareState Doc"), _T("PeDriveCompareState View"),
                          CLASSINFO(CSCPeDriveCompareStateDoc), CLASSINFO(CSCPeDriveCompareStateView));
    m_pPeDriveCompareStateDocTempl->SetFlags(wxTEMPLATE_INVISIBLE);

}

/*
* Centralised code for creating a document frame.
* Called from BringupView.cpp, when a view is created.
*/

CSCDocMDIChildFrame *
CSCBringupApp::CreateChildFrame(wxDocument * pDoc, wxView * pView)
{
    //// Make a child frame
    CSCDocMDIChildFrame *pSubframe =
        new CSCDocMDIChildFrame(pDoc, pView, m_pFrame, -1, _T("Child Frame"),
                                wxPoint(-1, -1), wxSize(500, 300),
                                wxDEFAULT_FRAME_STYLE |
                                wxNO_FULL_REPAINT_ON_RESIZE);

#ifdef __WXMSW__
    pSubframe->SetIcon(wxString(_T("notepad")));
#endif

#ifdef __X__
    pSubframe->SetIcon(wxIcon(_T("doc.xbm")));
#endif
    return pSubframe;
}


/*
* Centralised code for creating a document frame.
* Called from MemRawView.cpp, when a view is created.
*/

CSCDocMDIChildFrame *
CSCBringupApp::CreateTransViewChildFrame(wxDocument * pDoc, wxView * pView)
{
    //// Make a child frame
    CSCDocMDIChildFrame *pSubframe =
        new CSCDocMDIChildFrame(pDoc, pView, m_pFrame, -1, _T("Child Frame"),
                                wxPoint(-1, -1), wxSize(500, 300),
                                wxDEFAULT_FRAME_STYLE |
                                wxNO_FULL_REPAINT_ON_RESIZE);

#ifdef __WXMSW__
    pSubframe->SetIcon(wxString(_T("notepad")));
#endif
#ifdef __X__
    pSubframe->SetIcon(wxIcon(_T("doc.xbm")));
#endif

    m_pFrame->ShowOutput(false);

    return pSubframe;
}

void
CSCBringupApp::CreateEsetView(int iSectInd)
{
    static const char *pchTitle = "Eset View";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    wxString strEsetView;

    strEsetView.Printf("%s/Omni%i/Eset",
                       GetFrame()->SelBrdModuleSlot().c_str(),
                       iSectInd & 0x1);

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCEsetDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(strEsetView,
                                                            pInstDpin96,
                                                            pChanRangeList)) {
            ((CSCEsetView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }
    if (!node) {
        CSCEsetDoc *pEsetDoc = new CSCEsetDoc(pInstDpin96, pChanRangeList);

        CreateDocument(GetEsetTempl(), pEsetDoc, strEsetView);

        CSCEsetView *pEsetView =
            (CSCEsetView *) GetEsetTempl()->CreateView(pEsetDoc, wxDOC_NEW);
        pEsetView->SetTitle_Tooltip(pchTitle, strEsetView);
        pEsetDoc->Init(iSectInd);
        pEsetView->AutoSizeColumns();
    }
}

void
CSCBringupApp::CreateFailCounter(int iSectInd)
{
    static const char *pchTitle = "Fail Proccessing";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    wxString strFailCounter;

    strFailCounter.Printf("%s/Omni%i/Fail Proccessing",
                       GetFrame()->SelBrdModuleSlot().c_str(),
                       iSectInd & 0x1);

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDpin96FailCounterDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(strFailCounter,
                                                            pInstDpin96,
                                                            pChanRangeList)) {
            ((CSCDpin96FailCounterView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }
    if (!node) {
        CSCDpin96FailCounterDoc *pDoc = new CSCDpin96FailCounterDoc(pInstDpin96, pChanRangeList);

        CreateDocument(GetDpin96FailCounterTempl(), pDoc, strFailCounter);

        CSCDpin96FailCounterView *pView =
            (CSCDpin96FailCounterView *) GetDpin96FailCounterTempl()->CreateView(pDoc, wxDOC_NEW);
        pView->SetTitle_Tooltip(pchTitle, strFailCounter);
        pDoc->Init(iSectInd);

    }
}

void
CSCBringupApp::CreateHistoryRamView(int iSectInd, int iAddrBeg, int iAddrEnd,
                                    wxString strAddrRadix)
{
    static const char *pchTitle = "History RAM";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    wxString strHistoryRamView;

    strHistoryRamView.Printf("%s/Omni%i/History RAM",
                             GetFrame()->SelBrdModuleSlot().c_str(),
                             iSectInd & 0x1);

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCHistoryRamDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(strHistoryRamView,
                                                            pInstDpin96,
                                                            iAddrBeg,
                                                            iAddrEnd,
                                                            pChanRangeList)) {
            CSCHistoryRamView *pHistoryRamView =
                (CSCHistoryRamView *) (pDoc->GetFirstView());
            pHistoryRamView->AddrRadixChange(strAddrRadix);
            pHistoryRamView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCHistoryRamDoc *pHistoryRamDoc =
            new CSCHistoryRamDoc(pInstDpin96, iAddrBeg, iAddrEnd,
                                 strAddrRadix, pChanRangeList);
        CreateDocument(GetHistoryRamTempl(), pHistoryRamDoc,
                       strHistoryRamView);

        CSCHistoryRamView *pHistoryRamView =
            (CSCHistoryRamView *) GetHistoryRamTempl()->
            CreateView(pHistoryRamDoc, wxDOC_NEW);
        pHistoryRamView->SetTitle_Tooltip(pchTitle, strHistoryRamView);
        pHistoryRamDoc->Init(iSectInd);
    }

}

void
CSCBringupApp::CreateTgHistoryRamView(int iSectInd, int iAddrBeg,
                                      int iAddrEnd, wxString strAddrRadix)
{
    static const char *pchTitle = "Tg History RAM";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strTgHistoryRamView;

    strTgHistoryRamView.Printf("%s/Omni%i/Tg History RAM",
                               GetFrame()->SelBrdModuleSlot().c_str(),
                               iSectInd & 0x1);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCTgHistoryRamDoc)) &&
            ((CSCInteractDoc *) pDoc)->CompareDocParams(strTgHistoryRamView,
                                                        pInstDpin96, iAddrBeg,
                                                        iAddrEnd)) {
            CSCTgHistoryRamView *pTgHistoryRamView =
                (CSCTgHistoryRamView *) (pDoc->GetFirstView());
            pTgHistoryRamView->AddrRadixChange(strAddrRadix);
            pTgHistoryRamView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCTgHistoryRamDoc *pTgHistoryRamDoc =
            new CSCTgHistoryRamDoc(pInstDpin96, iAddrBeg, iAddrEnd,
                                   strAddrRadix);
        CreateDocument(GetTgHistoryRamTempl(), pTgHistoryRamDoc,
                       strTgHistoryRamView);

        CSCTgHistoryRamView *pTgHistoryRamView =
            (CSCTgHistoryRamView *) GetTgHistoryRamTempl()->
            CreateView(pTgHistoryRamDoc, wxDOC_NEW);
        pTgHistoryRamView->SetTitle_Tooltip(pchTitle, strTgHistoryRamView);
        pTgHistoryRamDoc->Init(iSectInd);
    }
}

void
CSCBringupApp::CreateChnlRegRawView(wxString strSec, wxString strRegName)
{
    wxBusyCursor busyCursor;
    CSCInstrument *pInst = GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    wxString strChnlRegView;

    strChnlRegView =
        GetFrame()->SelBrdModuleSlot() + "/" +
        strSec + "/" +
        strRegName;

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCRegChnlRawDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(strChnlRegView,
                                                            pInst,
                                                            pChanRangeList)) {
            ((CSCRegChnlRawView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }
    if (!node) {
        CSCRegChnlRawDoc *pRegChnlDoc =
            new CSCRegChnlRawDoc(pInst, strRegName, pChanRangeList);
        CreateDocument(GetChnlRawRegTempl(), pRegChnlDoc, strChnlRegView);

        CSCRegChnlRawView *pRegChnlView =
            (CSCRegChnlRawView *) GetChnlRawRegTempl()->
            CreateView(pRegChnlDoc, wxDOC_NEW);
        pRegChnlView->SetTitle_Tooltip(strRegName, strChnlRegView);
        pRegChnlDoc->Init(strRegName, pInst->FindSectInd(strSec));
    }
}


void
CSCBringupApp::CreateUramBraView(int iSectInd)
{
    static const char *pchTitle = "Uram Bra View";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strUramBraView;

    strUramBraView.Printf("%s/Omni%i/BraCtrl",
                          GetFrame()->SelBrdModuleSlot().c_str(),
                          iSectInd & 0x1);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCUramBraDoc)) &&
            ((CSCUramBraView *) pDoc->GetFirstView())->GetToolTip() ==
            strUramBraView
            && ((CSCInteractDoc *) pDoc)->DocInstDpin96() == pInstDpin96) {
            ((CSCUramBraView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }
    if (!node) {
        CSCUramBraDoc *pUramBraDoc =
            new CSCUramBraDoc(pInstDpin96, GetFrame()->GetUramOff());
        CreateDocument(GetUramBraTempl(), pUramBraDoc, strUramBraView);

        CSCUramBraView *pUramBraView =
            (CSCUramBraView *) GetUramBraTempl()->CreateView(pUramBraDoc,
                                                             wxDOC_NEW);
        pUramBraView->SetTitle_Tooltip(pchTitle, strUramBraView);
        pUramBraDoc->Init(iSectInd);
    }
}

void
CSCBringupApp::CreateVIS16MeasView(int iPin)
{  
    static const char *pchTitle = "Measurement Panel";
    wxBusyCursor busyCursor;
    CSCInstVIS16 *pInstVIS16 = (CSCInstVIS16 *) GetFrame()->SelectedBoard();

    wxString strVIS16MeasView;

    strVIS16MeasView.Printf("%s/Measurement Panel/Chnl %i", 
                          GetFrame()->SelBrdModuleSlot().c_str(),
                          iPin);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCVIS16MeasDoc)) &&
            ((CSCVIS16MeasView *) pDoc->GetFirstView())->GetToolTip() == strVIS16MeasView
            &&  ((CSCVIS16MeasDoc *) pDoc)->CompareParams( pInstVIS16, iPin)) 
            
        {
            ((CSCVIS16MeasView *) pDoc->GetFirstView())->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCVIS16MeasDoc *pVIS16MeasDoc = new CSCVIS16MeasDoc(pInstVIS16, iPin);
        CreateDocument(GetVIS16MeasTempl(), pVIS16MeasDoc, strVIS16MeasView);

        CSCVIS16MeasView *pVIS16MeasView =
            (CSCVIS16MeasView *) GetVIS16MeasTempl()->CreateView(pVIS16MeasDoc, wxDOC_NEW);
        pVIS16MeasView->SetTitle_Tooltip(pchTitle, strVIS16MeasView);

		pVIS16MeasDoc->DataFromHw();
    }
}

void
CSCBringupApp::CreateVis16CompPanelDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_VIS16));

    wxBusyCursor busyCursor;
    CSCInstVIS16 *pInstVis16 = (CSCInstVIS16 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("VIS16 Comparator Panel Diagram P%d", iPin);

    wxString strCompPanelDiagramView;

    strCompPanelDiagramView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                        strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCVIS16CompPanelDiagramDoc)) &&
            ((CSCVIS16CompPanelDiagramDoc *) pDoc)->CompareDocParams(strCompPanelDiagramView,
                                                     pInstVis16, iPin)) {
            ((CSCVIS16CompPanelDiagramView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCVIS16CompPanelDiagramDoc *pVis16CompPanelDiagramDoc = new CSCVIS16CompPanelDiagramDoc(pInstVis16, iPin);

        CreateDocument(GetVis16CompPanelDiagramTempl(), pVis16CompPanelDiagramDoc, strCompPanelDiagramView);

        CSCVIS16CompPanelDiagramView *pVis16CompPanelDiagramView =
            (CSCVIS16CompPanelDiagramView *) GetVis16CompPanelDiagramTempl()->CreateView(pVis16CompPanelDiagramDoc,
                                                         wxDOC_NEW);
        pVis16CompPanelDiagramView->SetTitle_Tooltip(strTitle, strCompPanelDiagramView);
    }
    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreateFormatLogicRamView(int iSectInd)
{
    static const char *pchTitle = "Format Logic RAM";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strFormatLogicRamView;

    strFormatLogicRamView.Printf("%s/Omni%i/Format Logic RAM",
                                 GetFrame()->SelBrdModuleSlot().c_str(),
                                 iSectInd & 0x1);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCFormatLogicRamDoc)) &&
            ((CSCFormatLogicRamView *) pDoc->GetFirstView())->GetToolTip() ==
            strFormatLogicRamView
            && ((CSCInteractDoc *) pDoc)->DocInstDpin96() == pInstDpin96) {
            ((CSCFormatLogicRamView *) pDoc->GetFirstView())->
                GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCFormatLogicRamDoc *pFormatLogicRamDoc =
            new CSCFormatLogicRamDoc(pInstDpin96);
        CreateDocument(GetFormatLogicRamTempl(), pFormatLogicRamDoc,
                       strFormatLogicRamView);

        CSCFormatLogicRamView *pFormatLogicRamView =
            (CSCFormatLogicRamView *) GetFormatLogicRamTempl()->
            CreateView(pFormatLogicRamDoc, wxDOC_NEW);
        pFormatLogicRamView->SetTitle_Tooltip(pchTitle,
                                              strFormatLogicRamView);
        pFormatLogicRamDoc->Init(iSectInd);
    }
}

void
CSCBringupApp::CreateBPMLogicEventConfView(unsigned int uiCurModule)
{
    static const char *pchTitle = "Logic Event Configuration";
    wxBusyCursor busyCursor;
    CSCInstDIBU *pInstDIBU =
        (CSCInstDIBU *) GetFrame()->SelectedBoard();    

    wxString strBPMLogicEventConfigView;
	strBPMLogicEventConfigView.Printf("M%d / Logic Event Configuration", uiCurModule);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCBPMLogicEventConfigDoc)) &&          
          ((CSCInteractDocBase *) pDoc)->CompareDocParams(strBPMLogicEventConfigView,
                                                            pInstDIBU)){
            ((CSCBPMLogicEventConfigView *) pDoc->GetFirstView())->
                GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCBPMLogicEventConfigDoc *pBPMLogicEventConfigDoc =
			new CSCBPMLogicEventConfigDoc(pInstDIBU, uiCurModule);
        CreateDocument(GetBPMLogicEventConfigTempl(), pBPMLogicEventConfigDoc,
                       strBPMLogicEventConfigView);

        CSCBPMLogicEventConfigView *pBPMLogicEventConfigView =
            (CSCBPMLogicEventConfigView *) GetBPMLogicEventConfigTempl()->
            CreateView(pBPMLogicEventConfigDoc, wxDOC_NEW);
        pBPMLogicEventConfigView->SetTitle_Tooltip(pchTitle,
                                              strBPMLogicEventConfigView);
        pBPMLogicEventConfigDoc->Init();

		//Search child docs
		for(int iOr = 0; iOr <= 1; iOr++)
			for(int iNum = 0; iNum < DIBU_FUNCS_NUM/2; iNum++)
			{
				bool bOr = !!iOr;
				wxString strBPMLogicEventAndOrView;
				strBPMLogicEventAndOrView.Printf("M%d / BPM/%s-%d", uiCurModule, bOr ? "OR" : "AND", iNum);
				
				wxList & lstDocs = m_pDocManager->GetDocuments();
				wxNode *node;
				
				for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
					wxDocument *pDoc = (wxDocument *) node->GetData();
					
					if (pDoc->IsKindOf(CLASSINFO(CSCBPMLogicEventAndOrDoc)) &&          
						((CSCBPMLogicEventAndOrDoc *) pDoc)->CompareDocParams(strBPMLogicEventAndOrView,
						pInstDIBU)){
						pBPMLogicEventConfigDoc->setDiagDoc((CSCBPMLogicEventAndOrDoc *) pDoc, iNum*2 + (bOr ? 0 : 1 ));
						((CSCBPMLogicEventAndOrDoc *) pDoc)->setTableDoc(pBPMLogicEventConfigDoc);
					}
				}
			}
		/////////////////////////////////////////
    }
}
void
CSCBringupApp::CreateBPMSlotEventRoutingView()
{
    static const char *pchTitle = "Slot Event Routing";
    wxBusyCursor busyCursor;
    CSCInstDIBU *pInstDIBU =
        (CSCInstDIBU *) GetFrame()->SelectedBoard();    

    wxString strBPMSlotEventRoutingView;
    strBPMSlotEventRoutingView.Printf("Slot Event Routing");

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCBPMSlotEventRoutingDoc)) &&          
          ((CSCInteractDocBase *) pDoc)->CompareDocParams(strBPMSlotEventRoutingView,
                                                            pInstDIBU)){
            ((CSCBPMSlotEventRoutingView *) pDoc->GetFirstView())->
                GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCBPMSlotEventRoutingDoc *pBPMSlotEventRoutingDoc =
            new CSCBPMSlotEventRoutingDoc(pInstDIBU);
        CreateDocument(GetBPMSlotEventRoutingTempl(), pBPMSlotEventRoutingDoc,
                       strBPMSlotEventRoutingView);

        CSCBPMSlotEventRoutingView *pBPMSlotEventRoutingView =
            (CSCBPMSlotEventRoutingView *) GetBPMSlotEventRoutingTempl()->
            CreateView(pBPMSlotEventRoutingDoc, wxDOC_NEW);
        pBPMSlotEventRoutingView->SetTitle_Tooltip(pchTitle,
                                              strBPMSlotEventRoutingView);
        pBPMSlotEventRoutingDoc->Init();
    }
}

void 
CSCBringupApp::CreateBPMLogicEventAndOrView(CSCBPMLogicEventConfigDoc* pDoc, bool bOr, int i)
{
   unsigned int uiModule = pDoc->GetCurModule();
   
   static const char *pchTitle = "BPM Logic Event Or/And";

	wxBusyCursor busyCursor;
	CSCInstDIBU *pInstDIBU =
		(CSCInstDIBU *) GetFrame()->SelectedBoard();    
	
	wxString strBPMLogicEventAndOrView;
	strBPMLogicEventAndOrView.Printf("M%d / BPM/%s-%d", uiModule, bOr ? "OR" : "AND", i);
	
	wxList & lstDocs = m_pDocManager->GetDocuments();
	wxNode *node;
	
	for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
		wxDocument *pDoc = (wxDocument *) node->GetData();
		
		if (pDoc->IsKindOf(CLASSINFO(CSCBPMLogicEventAndOrDoc)) &&          
			((CSCBPMLogicEventAndOrDoc *) pDoc)->CompareDocParams(strBPMLogicEventAndOrView,
			pInstDIBU)){
			((CSCBPMLogicEventAndOrView *) pDoc->GetFirstView())->
				GetMDIChildFrame()->Activate();
			break;
		}
	}
	if (!node) {
		int iThmbEvents = pInstDIBU->NumTHMBEvents();

		CSCBPMLogicEventAndOrDoc *pBPMLogicEventAndOrDoc =
			new CSCBPMLogicEventAndOrDoc(pInstDIBU, pDoc, uiModule, bOr, i, iThmbEvents);
		CreateDocument(GetBPMLogicEventAndOrTempl(), pBPMLogicEventAndOrDoc,
			strBPMLogicEventAndOrView);
		
		pDoc->setDiagDoc(pBPMLogicEventAndOrDoc, i*2 + (bOr ? 0 : 1 ));
		
		CSCBPMLogicEventAndOrView *pBPMLogicEventAndOrView =
			(CSCBPMLogicEventAndOrView *) GetBPMLogicEventAndOrTempl()->
			CreateView(pBPMLogicEventAndOrDoc, wxDOC_NEW);
		pBPMLogicEventAndOrView->SetTitle_Tooltip(pchTitle,
			strBPMLogicEventAndOrView);
		
		m_pFrame->ShowOutput(false);
		m_pFrame->ShowNavigator(false);
	}
}

void
CSCBringupApp::CreateUramLvmView(int iSectInd, int iAddrBeg, int iAddrEnd,
                                 wxString strAddrRadix)
{
    static const char *pchTitle = "Uram Lvm View";

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strUramLvmView;

    strUramLvmView.Printf("%s/Omni%i/LVM",
                          GetFrame()->SelBrdModuleSlot().c_str(),
                          iSectInd & 0x1);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCUramLvmDoc)) &&
            ((CSCInteractDoc *) pDoc)->CompareDocParams(strUramLvmView,
                                                        pInstDpin96, iAddrBeg,
                                                        iAddrEnd)) {
            CSCUramLvmView *pUramLvmView =
                (CSCUramLvmView *) (pDoc->GetFirstView());
            pUramLvmView->AddrRadixChange(strAddrRadix);
            pUramLvmView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCUramLvmDoc *pUramLvmDoc =
            new CSCUramLvmDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix);
        CreateDocument(GetUramLvmTempl(), pUramLvmDoc, strUramLvmView);

        CSCUramLvmView *pUramLvmView =
            (CSCUramLvmView *) GetUramLvmTempl()->CreateView(pUramLvmDoc,
                                                             wxDOC_NEW);
        pUramLvmView->SetTitle_Tooltip(pchTitle, strUramLvmView);
        pUramLvmDoc->Init(iSectInd);
    }
}


void
CSCBringupApp::CreateDramFailCapRawView(int iSectInd, int iAddrBeg,
                                        int iAddrEnd, wxString strAddrRadix)
{
    static const char *pchTitle = "Raw Dram Fail Capture";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strDramView;

    strDramView.Printf("%s/MC%i/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                       CSCRegisterMap::m_pSectionNames[iSectInd].chipId,
                       pchTitle);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDramRawDoc)) &&
            ((CSCInteractDoc *) pDoc)->CompareDocParams(strDramView,
                                                        pInstDpin96, iAddrBeg,
                                                        iAddrEnd)) {
            CSCDramRawView *pDramView =
                (CSCDramRawView *) (pDoc->GetFirstView());
            pDramView->AddrRadixChange(strAddrRadix);
            pDramView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCDramFailCapRawDoc *pDramDoc =
            new CSCDramFailCapRawDoc(pInstDpin96, iAddrBeg, iAddrEnd,
                                     strAddrRadix);
        CreateDocument(GetDramRawTempl(), pDramDoc, strDramView);

        CSCDramRawView *pDramView =
            (CSCDramRawView *) GetDramRawTempl()->CreateView(pDramDoc,
                                                             wxDOC_NEW);
        pDramView->SetTitle_Tooltip(pchTitle, strDramView);
        pDramDoc->Init(iSectInd);
    }
}


void
CSCBringupApp::CreateDramRawView(int iSectInd, int iAddrBeg, int iAddrEnd,
                                 wxString strAddrRadix, int iDataWidth)
{
    static const char *pchTitle = "Raw Dram";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strDramView;

    strDramView.Printf("%s/MC%i/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                       CSCRegisterMap::m_pSectionNames[iSectInd].chipId,
                       pchTitle);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDramRawDoc)) &&
            ((CSCInteractDoc *) pDoc)->CompareDocParams(strDramView,
                                                        pInstDpin96, iAddrBeg,
                                                        iAddrEnd)
            && ((CSCDramRawDoc *) pDoc)->CompareDataWidth(iDataWidth)) {
            CSCDramRawView *pDramView =
                (CSCDramRawView *) (pDoc->GetFirstView());
            pDramView->AddrRadixChange(strAddrRadix);
            pDramView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCDramRawDoc *pDramDoc =
            new CSCDramRawDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                              iDataWidth);
        CreateDocument(GetDramRawTempl(), pDramDoc, strDramView);

        CSCDramRawView *pDramView =
            (CSCDramRawView *) GetDramRawTempl()->CreateView(pDramDoc,
                                                             wxDOC_NEW);
        pDramView->SetTitle_Tooltip(pchTitle, strDramView);
        pDramDoc->Init(iSectInd);
    }
}

void
CSCBringupApp::CreateScanDataView(int iSectInd, int iAddrBeg,
											 int iAddrEnd, wxString strAddrRadix)
{
    static const char *pchTitle = "Scan Data";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strScanDataView;

    strScanDataView.Printf("%s/MC%i/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                       CSCRegisterMap::m_pSectionNames[iSectInd].chipId,
                       pchTitle);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDpin96ScanDataDoc)) &&
            ((CSCInteractDoc *) pDoc)->CompareDocParams(strScanDataView,
                                                        pInstDpin96, iAddrBeg,
                                                        iAddrEnd)) {
            CSCDpin96ScanDataView *pScanDataView =
                (CSCDpin96ScanDataView *) (pDoc->GetFirstView());
            pScanDataView->AddrRadixChange(strAddrRadix);
            pScanDataView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCDpin96ScanDataDoc *pScanDataDoc =
            new CSCDpin96ScanDataDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix);
		
        CreateDocument(GetDpin96ScanDataTempl(), pScanDataDoc, strScanDataView);

        CSCDpin96ScanDataView *pScanDataView =
            (CSCDpin96ScanDataView *) GetDpin96ScanDataTempl()->CreateView(pScanDataDoc,
                                                             wxDOC_NEW);
        pScanDataView->SetTitle_Tooltip(pchTitle, strScanDataView);
        pScanDataDoc->Init(iSectInd);
    }
}


void
CSCBringupApp::CreateChnlMemRawView(int iSectInd, wxString strRegName,
                                    wxString strRegPath, int iRegAddrBeg,
                                    int iRegAddrEnd, wxString strAddrRadix)
{
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    strRegPath =
        GetFrame()->SelBrdModuleSlot() + "/" +
        CSCRegisterMap::m_pSectionNames[iSectInd].sectionName + "/" +
        strRegName;

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCMemChnlRawDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(strRegPath,
                                                            pInstDpin96,
                                                            iRegAddrBeg,
                                                            iRegAddrEnd,
                                                            pChanRangeList)) {
            CSCMemChnlRawView *pMemRawView =
                (CSCMemChnlRawView *) (pDoc->GetFirstView());
            pMemRawView->AddrRadixChange(strAddrRadix);
            pMemRawView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCMemChnlRawDoc *pMemRawDoc =
            new CSCMemChnlRawDoc(pInstDpin96, strRegName, pChanRangeList,
                                 iRegAddrBeg, iRegAddrEnd, strAddrRadix);
        CreateDocument(GetChnlRawMemTempl(), pMemRawDoc, strRegName);

        CSCMemChnlRawView *pMemRawView =
            (CSCMemChnlRawView *) GetChnlRawMemTempl()->CreateView(pMemRawDoc,
                                                                   wxDOC_NEW);
        pMemRawView->SetTitle_Tooltip(strRegName, strRegPath);
        pMemRawDoc->Init(strRegName, iSectInd);
    }
}

void
CSCBringupApp::CreateMemRawView(wxString strSec, wxString strRegName,
                                int iRegAddrBeg, int iRegAddrEnd, wxString strAddrRadix)
{
    wxBusyCursor busyCursor;
    CSCInstrument *pInst = GetFrame()->SelectedBoard();

    wxString strRegPath =
        GetFrame()->SelBrdModuleSlot() + "/" +
        strSec + "/" +
        strRegName;
    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCMemRawDoc)) &&
            ((CSCInteractDoc *) pDoc)->CompareDocParams(strRegPath,
                                                        pInst,
                                                        iRegAddrBeg,
                                                        iRegAddrEnd)) {
            CSCMemRawView *pMemRawView =
                (CSCMemRawView *) (pDoc->GetFirstView());
            pMemRawView->AddrRadixChange(strAddrRadix);
            pMemRawView->GetMDIChildFrame()->Activate();

            break;
        }
    }
    if (!node) {
        CSCMemRawDoc *pMemRawDoc =
            new CSCMemRawDoc(pInst, strRegName, iRegAddrBeg,
                             iRegAddrEnd, strAddrRadix);
        CreateDocument(GetRawMemTempl(), pMemRawDoc, strRegName);

        CSCMemRawView *pMemRawView =
            (CSCMemRawView *) GetRawMemTempl()->CreateView(pMemRawDoc,
                                                           wxDOC_NEW);
        pMemRawView->SetTitle_Tooltip(strRegName, strRegPath);
        pMemRawDoc->Init(pInst->FindSectInd(strSec.c_str()));
    }
}

void
CSCBringupApp::CreateDramCView(int iSectInd, int iAddrBeg, int iAddrEnd,
                               wxString strAddrRadix)
{
    static const char *pchTitle = "Dram";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxString strDramView;

    strDramView.Printf("%s/MC%i/Dram", GetFrame()->SelBrdModuleSlot().c_str(),
                       CSCRegisterMap::m_pSectionNames[iSectInd].chipId);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDramCDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(strDramView,
                                                            pInstDpin96,
                                                            iAddrBeg,
                                                            iAddrEnd,
                                                            pChanRangeList)) {
            CSCDramCView *pDramView = (CSCDramCView *) (pDoc->GetFirstView());

            pDramView->AddrRadixChange(strAddrRadix);
            pDramView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCDramCDoc *pDramDoc =
            new CSCDramCDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                            pChanRangeList);
        CreateDocument(GetDramCTempl(), pDramDoc, strDramView);

        CSCDramCView *pDramView =
            (CSCDramCView *) GetDramCTempl()->CreateView(pDramDoc, wxDOC_NEW);
        pDramView->SetTitle_Tooltip(pchTitle, strDramView);
        pDramDoc->Init(iSectInd);
    }
}

void
CSCBringupApp::CreateDramCFailCapView(int iSectInd, int iAddrBeg,
                                      int iAddrEnd, wxString strAddrRadix)
{
    static const char *pchTitle = "Dram Fail Capture";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    assert(iSel != -1);

    ChanRangeList *pChanRangeList =
        (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxString strDramView;

    strDramView.Printf("%s/MC%i/Dram Fail Capture",
                       GetFrame()->SelBrdModuleSlot().c_str(),
                       CSCRegisterMap::m_pSectionNames[iSectInd].chipId);

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDramCFailCapDoc)) &&
        ((CSCDramCFailCapDoc *) pDoc)->CompareDocParams(strDramView,
                                                            pInstDpin96,
                                                            iAddrBeg,
                                                            iAddrEnd,
                                                            pChanRangeList)) {
            CSCDramCFailCapView *pDramView =
                (CSCDramCFailCapView *) (pDoc->GetFirstView());
            pDramView->AddrRadixChange(strAddrRadix);
            pDramView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCDramCFailCapDoc *pDramDoc =
            new CSCDramCFailCapDoc(pInstDpin96, iAddrBeg, iAddrEnd,
                                   strAddrRadix, pChanRangeList);
        CreateDocument(GetDramCFailCapTempl(), pDramDoc, strDramView);
        pDramDoc->CreateMem(iSectInd);

        CSCDramCFailCapView *pDramView =
            (CSCDramCFailCapView *) GetDramCFailCapTempl()->
            CreateView(pDramDoc, wxDOC_NEW);
        pDramView->SetTitle_Tooltip(pchTitle, strDramView);
        pDramDoc->Init();
    }
}

void
CSCBringupApp::CreateVenusDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPin96));

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("Venus P%d", iPin);

    wxString strVenusView;

    strVenusView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                        strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCVenusDoc)) &&
            ((CSCVenusDoc *) pDoc)->CompareDocParams(strVenusView,
                                                     pInstDpin96, iPin)) {
            ((CSCVenusView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCVenusDoc *pVenusDoc = new CSCVenusDoc(pInstDpin96, iPin);

        CreateDocument(GetVenusTempl(), pVenusDoc, strVenusView);

        CSCVenusView *pVenusView =
            (CSCVenusView *) GetVenusTempl()->CreateView(pVenusDoc,
                                                         wxDOC_NEW);
        pVenusView->SetTitle_Tooltip(strTitle, strVenusView);
//    pVenusDoc->Init(iSectInd);
    }

    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreatePpmuDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPin96));

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("PPMU P%d", iPin);

    wxString strPpmuView;

    strPpmuView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                       strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCPpmuDoc)) &&
            ((CSCPpmuDoc *) pDoc)->CompareDocParams(strPpmuView, pInstDpin96,
                                                    iPin)) {
            ((CSCPpmuView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCPpmuDoc *pPpmuDoc = new CSCPpmuDoc(pInstDpin96, iPin);

        CreateDocument(GetPpmuTempl(), pPpmuDoc, strPpmuView);

        CSCPpmuView *pPpmuView =
            (CSCPpmuView *) GetPpmuTempl()->CreateView(pPpmuDoc, wxDOC_NEW);
        pPpmuView->SetTitle_Tooltip(strTitle, strPpmuView);

    }

    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreatePateDriverDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPin96));

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("Driver P%d", iPin);

    wxString strPateDriverView;

    strPateDriverView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                             strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCPateDriverDoc)) &&
            ((CSCPateDriverDoc *) pDoc)->CompareDocParams(strPateDriverView,
                                                          pInstDpin96,
                                                          iPin)) {
            ((CSCPateDriverView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCPateDriverDoc *pPateDriverDoc =
            new CSCPateDriverDoc(pInstDpin96, iPin);
        CreateDocument(GetPateDriverTempl(), pPateDriverDoc,
                       strPateDriverView);

        CSCPateDriverView *pPateDriverView =
            (CSCPateDriverView *) GetPateDriverTempl()->
            CreateView(pPateDriverDoc, wxDOC_NEW);
        pPateDriverView->SetTitle_Tooltip(strTitle, strPateDriverView);
    }

    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreatePateComparatorDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPin96));

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strTitle;

    strTitle.Printf("Comparator P%d", iPin);

    wxString strPateComparatorView;

    strPateComparatorView.Printf("%s/%s",
                                 GetFrame()->SelBrdModuleSlot().c_str(),
                                 strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCPateComparatorDoc)) &&
            ((CSCPateComparatorDoc *) pDoc)->
            CompareDocParams(strPateComparatorView, pInstDpin96, iPin)) {
            ((CSCPateComparatorView *) pDoc->GetFirstView())->
                GetMDIChildFrame()->Activate();
            break;
        }
    }

    if (!node) {
        CSCPateComparatorDoc *pPateComparatorDoc =
            new CSCPateComparatorDoc(pInstDpin96, iPin);
        CreateDocument(GetPateComparatorTempl(), pPateComparatorDoc,
                       strPateComparatorView);

        CSCPateComparatorView *pPateComparatorView =
            (CSCPateComparatorView *) GetPateComparatorTempl()->
            CreateView(pPateComparatorDoc, wxDOC_NEW);
        pPateComparatorView->SetTitle_Tooltip(strTitle,
                                              strPateComparatorView);
    }

    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreatePateDiagAndTestDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPin96));

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();

    wxString strTitle;

    strTitle.Printf("Diag & Test Mux P%d", iPin);

    wxString strPateDiagAndTestView;

    strPateDiagAndTestView.Printf("%s/%s",
                                  GetFrame()->SelBrdModuleSlot().c_str(),
                                  strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCPateDiagAndTestDoc)) &&
            ((CSCPateDiagAndTestDoc *) pDoc)->
            CompareDocParams(strPateDiagAndTestView, pInstDpin96, iPin)) {
            ((CSCPateDiagAndTestView *) pDoc->GetFirstView())->
                GetMDIChildFrame()->Activate();
            break;
        }
    }

    if (!node) {
        CSCPateDiagAndTestDoc *pPateDiagAndTestDoc =
            new CSCPateDiagAndTestDoc(pInstDpin96, iPin);
        CreateDocument(GetPateDiagAndTestTempl(), pPateDiagAndTestDoc,
                       strPateDiagAndTestView);

        CSCPateDiagAndTestView *pPateDiagAndTestView =
            (CSCPateDiagAndTestView *) GetPateDiagAndTestTempl()->
            CreateView(pPateDiagAndTestDoc, wxDOC_NEW);
        pPateDiagAndTestView->SetTitle_Tooltip(strTitle,
                                               strPateDiagAndTestView);
    }

    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreateCentralDiagram()
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPin96));

    CSCInstDpin96 *pInstDpin96 =
        (CSCInstDpin96 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("Cntr Res");

    wxString strCentralView;

    strCentralView.Printf("%s/Central Resources",
                          GetFrame()->SelBrdModuleSlot().c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDpin96CntrResDoc)) &&
            ((CSCDpin96CntrResDoc *) pDoc)->CompareDocParams(strCentralView,
                                                             pInstDpin96)) {
            ((CSCDpin96CntrResView *) pDoc->GetFirstView())->
                GetMDIChildFrame()->Activate();
            break;
        }
    }

    if (!node) {
        CSCDpin96CntrResDoc *pCentralDoc =
            new CSCDpin96CntrResDoc(pInstDpin96);
        CreateDocument(GetCentralTempl(), pCentralDoc, strCentralView);

        CSCDpin96CntrResView *pCentralView =
            (CSCDpin96CntrResView *) GetCentralTempl()->
            CreateView(pCentralDoc, wxDOC_NEW);
        pCentralView->SetTitle_Tooltip(strTitle, strCentralView);
//    pCentralDoc->Init(iSectInd);
    }

    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreateDps16BlockDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_DPS16));

    wxBusyCursor busyCursor;
    CSCInstDps16 *pInstDps16 =
        (CSCInstDps16 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("Dps16 Block Diagram P%d", iPin);

    wxString strBlockDiagramView;

    strBlockDiagramView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                        strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCDps16BlockDiagramDoc)) &&
            ((CSCDps16BlockDiagramDoc *) pDoc)->CompareDocParams(strBlockDiagramView,
                                                     pInstDps16, iPin)) {
            ((CSCDps16BlockDiagramView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCDps16BlockDiagramDoc *pDps16BlockDiagramDoc = new CSCDps16BlockDiagramDoc(pInstDps16, iPin);

        CreateDocument(GetDps16BlockDiagramTempl(), pDps16BlockDiagramDoc, strBlockDiagramView);

        CSCDps16BlockDiagramView *pDps16BlockDiagramView =
            (CSCDps16BlockDiagramView *) GetDps16BlockDiagramTempl()->CreateView(pDps16BlockDiagramDoc,
                                                         wxDOC_NEW);
        pDps16BlockDiagramView->SetTitle_Tooltip(strTitle, strBlockDiagramView);
    }
    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}

void
CSCBringupApp::CreateVis16MainDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_VIS16));

    wxBusyCursor busyCursor;
    CSCInstVIS16 *pInstVis16 =
        (CSCInstVIS16 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("VIS16 Main Diagram P%d", iPin);

    wxString strMainDiagramView;

    strMainDiagramView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                        strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCVIS16MainDiagramDoc)) &&
            ((CSCVIS16MainDiagramDoc *) pDoc)->CompareDocParams(strMainDiagramView,
                                                     pInstVis16, iPin)) {
            ((CSCVIS16MainDiagramView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCVIS16MainDiagramDoc *pVis16MainDiagramDoc = new CSCVIS16MainDiagramDoc(pInstVis16, iPin);

        CreateDocument(GetVis16MainDiagramTempl(), pVis16MainDiagramDoc, strMainDiagramView);

        CSCVIS16MainDiagramView *pVis16MainDiagramView =
            (CSCVIS16MainDiagramView *) GetVis16MainDiagramTempl()->CreateView(pVis16MainDiagramDoc,
                                                         wxDOC_NEW);
        pVis16MainDiagramView->SetTitle_Tooltip(strTitle, strMainDiagramView);
    }
    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}
#ifdef VIS16_SELFTEST
void
CSCBringupApp::CreateVis16SelftestDiagram(int iPin)
{
    assert(GetFrame()->IsCurrInst(CSCBuCommon::IT_VIS16));

    wxBusyCursor busyCursor;
    CSCInstVIS16 *pInstVis16 = (CSCInstVIS16 *) GetFrame()->SelectedBoard();


    wxString strTitle;

    strTitle.Printf("VIS16 Selftest Diagram P%d", iPin);

    wxString strSelftestDiagramView;

    strSelftestDiagramView.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(),
                        strTitle.c_str());

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCVIS16SelftestDiagramDoc)) &&
            ((CSCVIS16SelftestDiagramDoc *) pDoc)->CompareDocParams(strSelftestDiagramView,
                                                     pInstVis16, iPin)) {
            ((CSCVIS16SelftestDiagramView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }

    if (!node) {
        CSCVIS16SelftestDiagramDoc *pVis16SelftestDiagramDoc = new CSCVIS16SelftestDiagramDoc(pInstVis16, iPin);

        CreateDocument(GetVis16SelftestDiagramTempl(), pVis16SelftestDiagramDoc, strSelftestDiagramView);

        CSCVIS16SelftestDiagramView *pVis16SelftestDiagramView =
            (CSCVIS16SelftestDiagramView *) GetVis16SelftestDiagramTempl()->CreateView(pVis16SelftestDiagramDoc,
                                                         wxDOC_NEW);
        pVis16SelftestDiagramView->SetTitle_Tooltip(strTitle, strSelftestDiagramView);
    }
    m_pFrame->ShowOutput(false);
    m_pFrame->ShowNavigator(false);
}
#endif

void
CSCBringupApp::EnableMemViewEditing(bool bEdit)
{
    //static wxColour clrDefaultCellBackground;

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCMemRawDoc))) {
            //((CSCMemRawView*)pDoc->GetFirstView())->GetGrid()->EnableEditing(bEdit);
            if (bEdit) {
                ((CSCMemRawView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                    Enable();
                //((CSCMemRawView*)pDoc->GetFirstView())->GetGrid()->SetCellBackgroundColour(clrDefaultCellBackground);
            } else {
                ((CSCMemRawView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                    Disable();
                //clrDefaultCellBackground = ((CSCMemRawView*)pDoc->GetFirstView())->GetGrid()->GetDefaultCellBackgroundColour();
                //((CSCMemRawView*)pDoc->GetFirstView())->GetGrid()->SetCellBackgroundColour(*wxLIGHT_GREY);
            }
        }
    }
}

#include <wx/msgdlg.h>          //wxMessageBox

int
_MessageBox(const wxString & message, const wxString & caption, int style,
            wxWindow * parent, int x, int y)
{
    return::wxMessageBox(message, caption, style,
                         (wxWindow *) wxGetApp().GetFrame());
}

void CSCBringupApp::Exit(int iRetCode)
{
	CleanUp();
	exit(iRetCode);
};



void
CSCBringupApp::CreateDocument(wxDocTemplate * pDocTempl, wxDocument * doc,
                              const wxString & path)
{
    doc->SetFilename(path);
    doc->SetDocumentTemplate(pDocTempl);
    pDocTempl->GetDocumentManager()->AddDocument(doc);
    doc->SetCommandProcessor(doc->OnCreateCommandProcessor());
/*
    if (doc->OnCreate(path, flags))
        return ;//doc;
    else
    {
        if (pDocTempl->GetDocumentManager()->GetDocuments().Member(doc))
            doc->DeleteAllViews();
        return ;//(wxDocument *) NULL;
    }
*/
}

wxString
CSCBringupApp::GetCCaseId()
{
    wxString sCCaseId;

    //sCCaseId.Printf("ClearCase Version ID: %s\n", CCASE_ID_STR);
    return sCCaseId;
}


void
CSCBringupApp::WxGtkRedirectStdout(
#ifdef REDIRECT_STDOUT
        bool bEnableMutexGui
#endif
        )
{
#ifdef __WXGTK__
    bu::wxStreamToTextRedirector redirect((bu::wxTextCtrl *)GetFrame()->GetOutputTxtWnd());
    RedirectStdout(
#ifdef REDIRECT_STDOUT
        bEnableMutexGui
#endif
        );
#endif //__WXGTK__
}

void
CSCBringupApp::WxGtkRestoreStdout()
{
#ifdef __WXGTK__
    RestoreStdout();
#endif //__WXGTK__
};

#if defined(__WXGTK__)

#include "DebugThread.h"
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdio_ext.h>

void
CSCBringupApp::RedirectStdout(
#ifdef REDIRECT_STDOUT
        bool bEnableMutexGui
#endif
        )
{

    if (pipe(m_PipeFd) == -1) {
        fprintf(stderr, "could not create pipe\n");
        Exit(0);
    }

    m_PipeStream[0] = fdopen(m_PipeFd[0], "r");
    m_PipeStream[1] = fdopen(m_PipeFd[1], "w");

    m_pMutex = new wxMutex();
    m_pCondition = new wxCondition(*m_pMutex);

    m_pStdoutThread =
        new CSCStdoutThread(GetFrame()->GetOutputTxtWnd(), m_PipeFd[0],
                            m_pMutex, m_pCondition
#ifdef REDIRECT_STDOUT
        , bEnableMutexGui
#endif
                            );

#if 0 && defined(__WXDEBUG__)
    printf("stdout is redirected.....!\n");
#endif //__WXDEBUG__

    m_stdoutOrigin = stdout;
    stdout = m_PipeStream[1];

    m_Waiting = false;
    m_pStdoutThread->Run();
}

void
CSCBringupApp::RestoreStdout()
{
#if 0 && defined (__WXDEBUG__)
    fprintf(stderr, "RestoreStdout ---- Start\n");
#endif

    size_t bytespending = __fpending(stdout);

#if 0 && defined (__WXDEBUG__)
    fprintf(stderr, "RestoreStdout - bytespending = %d\n", bytespending);
#endif

    int bytesReady = 0;

    if (!bytespending) {
        if (ioctl(m_PipeFd[0], FIONREAD, &bytesReady) == -1) {
            fprintf(stderr,
                    "Error: ioctl (m_PipeFd[0], FIONREAD, &bytesReady)\n");
            Exit(0);
        }
#if 0 && defined (__WXDEBUG__)
        fprintf(stderr, "RestoreStdout - bytesReady = %d\n", bytesReady);
#endif
    }

    if (bytespending || bytesReady) {
        if (m_pMutex->Lock() != wxMUTEX_NO_ERROR) {
#if 0 && defined (__WXDEBUG__)
            fprintf(stderr, "Error: m_pMutex->Lock()\n");
#endif
        }
        m_Waiting = true;
#if 0 && defined (__WXDEBUG__)
        fprintf(stderr, "m_pCondition.Wait() - Start   \n");
#endif
        m_pCondition->Wait();

#if 0 && defined (__WXDEBUG__)
        fprintf(stderr, "m_pCondition.Wait() - Finish   \n");
#endif
    }

#if 0 && defined(__WXDEBUG__)
    fprintf(stderr, "m_pStdoutThread->Delete()\n");
#endif //__WXDEBUG__
    m_pStdoutThread->Delete();


#if 0 && defined(__WXDEBUG__)
    fprintf(stderr, "delete m_pStdoutThread\n");
#endif //__WXDEBUG__
    delete m_pStdoutThread;

    m_pStdoutThread = NULL;
    m_pMutex->Unlock();
    delete m_pMutex;

    m_pMutex = NULL;
    delete m_pCondition;

    m_pCondition = NULL;

    stdout = m_stdoutOrigin;
#if 0 && defined(__WXDEBUG__)
    printf(".....stdout is restored!\n");
#endif //__WXDEBUG__

    fclose(m_PipeStream[0]);
    fclose(m_PipeStream[1]);
}
#endif //defined(__WXGTK__)


#if defined(EMULATOR)

wxString
CSCBringupApp::DndMarketingVersion()
{
    return "Product Version: Emulator";
}
#else

#include "CSCVersion.h"

wxString
CSCBringupApp::DndMarketingVersion()
{
    Version ver;
    wxString strPv("Product Version: ");

    return strPv + ver.getMarketingVersion().c_str();
}

#endif

void
CSCBringupApp::CreateApgDcmMuxView()
{
    static const char *pchTitle = "APG DCM Multiplexers";

    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96=(CSCInstDpin96 *) GetFrame()->SelectedBoard();

	wxString strToolTip;

    strToolTip.Printf("%s/%s", GetFrame()->SelBrdModuleSlot().c_str(), pchTitle);

    wxList& lstDocs = m_pDocManager->GetDocuments();

	wxNode *node;
    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

        if (pDoc->IsKindOf(CLASSINFO(CSCApgDcmMuxDoc)) && 
						pInstDpin96==((CSCApgDcmMuxDoc*)pDoc)->DocInstDpin96()) {
            CSCApgDcmMuxView *pApgDcmMuxView = (CSCApgDcmMuxView *) (pDoc->GetFirstView());
            pApgDcmMuxView->GetMDIChildFrame()->Activate();
            break;
        }
    }
    if (!node) {
        CSCApgDcmMuxDoc *pApgDcmMuxDoc = new CSCApgDcmMuxDoc(pInstDpin96);
        CreateDocument(GetApgDcmMuxDocTempl(), pApgDcmMuxDoc, pchTitle);

        CSCApgDcmMuxView *pApgDcmMuxView =
            (CSCApgDcmMuxView *) GetApgDcmMuxDocTempl()->CreateView(pApgDcmMuxDoc,
                                                             wxDOC_NEW);
        pApgDcmMuxView->SetTitle_Tooltip(pchTitle, strToolTip);
        pApgDcmMuxDoc->Init();

    }
}

void
CSCBringupApp::CreatePElevels()
{
    static const char *pchTitle = "PE Levels";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 = (CSCInstDpin96 *) GetFrame()->SelectedBoard();

	wxString strToolTip;

    strToolTip.Printf("%s/ %s", GetFrame()->SelBrdModuleSlot().c_str(), pchTitle);

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    wxASSERT(iSel != -1);

    ChanRangeList *pChanRangeList = (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

		wxString str(pchTitle);

        if (pDoc->IsKindOf(CLASSINFO(CSCPElevelsDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(str,
                                                            pInstDpin96,
                                                            pChanRangeList)) {
            ((CSCPElevelsView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }
    if (!node) {
        CSCPElevelsDoc *pDoc = new CSCPElevelsDoc(pInstDpin96, pChanRangeList);

        CreateDocument(GetPElevelsDocTempl(), pDoc, pchTitle);

        CSCPElevelsView *pView =
            (CSCPElevelsView *) GetPElevelsDocTempl()->CreateView(pDoc, wxDOC_NEW);
        pView->SetTitle_Tooltip(pchTitle, strToolTip);
        pDoc->Init();

    }
}

void
CSCBringupApp::CreatePeDriveCompareState()
{
    static const char *pchTitle = "PE Drive/Compare State";
    wxBusyCursor busyCursor;
    CSCInstDpin96 *pInstDpin96 = (CSCInstDpin96 *) GetFrame()->SelectedBoard();

	wxString strToolTip;

    strToolTip.Printf("%s/ %s", GetFrame()->SelBrdModuleSlot().c_str(), pchTitle);

    int iSel = m_pFrame->GetChannelSelCombo()->GetSelection();

    wxASSERT(iSel != -1);

    ChanRangeList *pChanRangeList = (ChanRangeList *) (m_pFrame->GetChannelSelCombo()->
                           GetClientData(iSel));

    wxList & lstDocs = m_pDocManager->GetDocuments();
    wxNode *node;

    for (node = lstDocs.GetFirst(); node; node = node->GetNext()) {
        wxDocument *pDoc = (wxDocument *) node->GetData();

		wxString str(pchTitle);

        if (pDoc->IsKindOf(CLASSINFO(CSCPeDriveCompareStateDoc)) &&
            ((CSCInteractChnlDoc *) pDoc)->CompareDocParams(str,
                                                            pInstDpin96,
                                                            pChanRangeList)) {
            ((CSCPeDriveCompareStateView *) pDoc->GetFirstView())->GetMDIChildFrame()->
                Activate();
            break;
        }
    }
    if (!node) {
        CSCPeDriveCompareStateDoc *pDoc = new CSCPeDriveCompareStateDoc(pInstDpin96, pChanRangeList);

        CreateDocument(GetPeDriveCompareStateDocTempl(), pDoc, pchTitle);

        CSCPeDriveCompareStateView *pView =
            (CSCPeDriveCompareStateView *) GetPeDriveCompareStateDocTempl()->CreateView(pDoc, wxDOC_NEW);
        pView->SetTitle_Tooltip(pchTitle, strToolTip);
        pDoc->Init();

    }
}


void preExit()
{
}

