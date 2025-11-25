// BringupApp.h: interface for the CSCBringupApp class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BRINGUPAPP_H__DE590668_5EC3_445D_B1E4_5E60AA0F2221__INCLUDED_)
#define AFX_BRINGUPAPP_H__DE590668_5EC3_445D_B1E4_5E60AA0F2221__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/app.h"
#include "wx/docview.h"

class CSCBringupFrame;
class wxDocManager;
class CSCDebugger;
class CSCStdoutThread;
class CSCDocMDIChildFrame;
class CSCInstrument;
class CSCInstrDibu;
class CSCBringupDoc;
class CSCBuTester;
class wxFileName;

class CSCBPMLogicEventAndOrDoc;
class CSCBPMLogicEventConfigDoc;


class CSCBringupDocManager:public wxDocManager
{
    DECLARE_DYNAMIC_CLASS(CSCBringupDocManager)
  public:
    CSCBringupDocManager():wxDocManager()
    {
    };

    void OnFileNew(wxCommandEvent & event);
    void OnFileOpen(wxCommandEvent & event);
    void OnFileSave(wxCommandEvent & event);
    void OnFileSaveAs(wxCommandEvent & event);

    void OnUpdateFileSaveAs(wxUpdateUIEvent & event);

    virtual wxDocument *CreateDocument(const wxString & path, long flags = 0);
    CSCBringupDoc* FindDoc(wxString strFullPath);


#ifndef __WXMSW__
    virtual wxDocTemplate *FindTemplateForPath(const wxString & path);
#endif

  private:
    bool FileAlreadyOpen(const wxString & path, wxDocument * &pOpDoc);
    void ActivateDoc(wxDocument * pDoc);

    DECLARE_EVENT_TABLE()
};

/////////////////////////////////////////////////////////////////////
//          CSCBringupApp

class CSCBringupApp:public wxApp
{
  public:
    CSCBringupApp(void);

    bool OnInit(void);
    int OnExit(void);

    CSCDocMDIChildFrame *CreateChildFrame(wxDocument * pDoc, wxView * pView);
    CSCDocMDIChildFrame *CreateTransViewChildFrame(wxDocument * pDoc,
                                                   wxView * pView);
    void CreateTemplates();
    void CreateFrame();
    void GetCommandSw_and_Params();

    //<batch mode>
    int RunBM(wxFileName& file);
    int StopBM();
    void InitBM();
    void ExitBM(int ret_code);

    bool StopOnFail()
    {
        return m_bStopOnFail;
    }

    bool SaveChanges()
    {
        return m_bSaveChanges;
    }

     void Exit(int iRetCode);

  private:    
    int m_retCode;
    bool m_bStopOnFail;
    bool m_bSaveChanges; 
    CSCDebugger * m_pDebugger;
    CSCBuTester *m_pTester;
    //</batch mode>

  public:

    CSCBringupDocManager *GetDocManager()
    {
        return m_pDocManager;
    };
    wxDocTemplate *GetScriptTempl()
    {
        return m_pScriptDocTempl;
    }
    wxDocTemplate *GetChnlRawMemTempl()
    {
        return m_pMemChnlDocTempl;
    }
    wxDocTemplate *GetChnlRawRegTempl()
    {
        return m_pRegChnlDocTempl;
    }
    wxDocTemplate *GetRawMemTempl()
    {
        return m_pRawMemDocTempl;
    }
    wxDocTemplate *GetEsetTempl()
    {
        return m_pEsetDocTempl;
    }

	 wxDocTemplate *GetDpin96FailCounterTempl()
    {
        return m_pDpin96FailCounterDocTempl;
    }
	 
    wxDocTemplate *GetHistoryRamTempl()
    {
        return m_pHistoryRamDocTempl;
    }
    wxDocTemplate *GetTgHistoryRamTempl()
    {
        return m_pTgHistoryRamDocTempl;
    }
    wxDocTemplate *GetDramTempl()
    {
        return m_pDramDocTempl;
    }
    wxDocTemplate *GetDramCTempl()
    {
        return m_pDramCDocTempl;
    }
    wxDocTemplate *GetDramRawTempl()
    {
        return m_pDramRawDocTempl;
    }
	wxDocTemplate *GetDpin96ScanDataTempl()
    {
        return m_pDpin96ScanDataDocTempl;
    }
    wxDocTemplate *GetSramTempl()
    {
        return m_pSramDocTempl;
    }
    wxDocTemplate *GetSramRawTempl()
    {
        return m_pSramRawDocTempl;
    }
    wxDocTemplate *GetDramFailCapTempl()
    {
        return m_pDramFailCapDocTempl;
    }
    wxDocTemplate *GetDramCFailCapTempl()
    {
        return m_pDramCFailCapDocTempl;
    }
    wxDocTemplate *GetUramBraTempl()
    {
        return m_pUramBraDocTempl;
    }
    wxDocTemplate *GetVIS16MeasTempl()
    {
        return m_pVIS16MeasDocTempl;
    }
    wxDocTemplate *GetFormatLogicRamTempl()
    {
        return m_pFormatLogicRamDocTempl;
    }
    wxDocTemplate *GetUramLvmTempl()
    {
        return m_pUramLvmDocTempl;
    }
    wxDocTemplate *GetVenusTempl()
    {
        return m_pVenusDocTempl;
    }
    wxDocTemplate *GetPpmuTempl()
    {
        return m_pPpmuDocTempl;
    }
    wxDocTemplate *GetPateDriverTempl()
    {
        return m_pPateDriverDocTempl;
    }
    wxDocTemplate *GetPateComparatorTempl()
    {
        return m_pPateComparatorDocTempl;
    }
    wxDocTemplate *GetPateDiagAndTestTempl()
    {
        return m_pPateDiagAndTestDocTempl;
    }
    wxDocTemplate *GetCentralTempl()
    {
        return m_pCentralDocTempl;
    }
	 wxDocTemplate *GetDps16BlockDiagramTempl()
	 {
		 return m_pDps16BlockDiagramDocTemp;
	 }
	 wxDocTemplate *GetVis16MainDiagramTempl()
	 {
		 return m_pVis16MainDiagramDocTemp;
	 }

#ifdef VIS16_SELFTEST
	 wxDocTemplate *GetVis16SelftestDiagramTempl()
	 {
		 return m_pVis16SelftestDiagramDocTemp;
	 }
#endif
	 wxDocTemplate *GetVis16CompPanelDiagramTempl()
	 {
		 return m_pVis16CompPanelDiagramDocTemp;
	 }

  wxDocTemplate *GetBPMLogicEventConfigTempl()
	{
	 return m_pBPMLogicEventConfigTempl;
	}

  wxDocTemplate *GetBPMSlotEventRoutingTempl()
	{
	 return m_pBPMSlotEventRoutingTempl;
	}

  wxDocTemplate *GetBPMLogicEventAndOrTempl()
	{
	 return m_pBPMLogicEventAndOrTempl;
	}

    CSCBringupFrame *GetFrame()
    {
        return m_pFrame;
    }
    wxDocTemplate *GetAllDocTempl()
    {
        return m_pAllDocTempl;
    }

    wxDocTemplate *GetApgDcmMuxDocTempl()
    {
        return m_pApgDcmMuxDocTempl;
    }

    wxDocTemplate *GetPElevelsDocTempl()
	{
		return m_pPElevelsDocTempl;
	}

    wxDocTemplate *GetPeDriveCompareStateDocTempl()
    {
        return m_pPeDriveCompareStateDocTempl;
    }


    void CreateVIS16MeasView(int iPin);
	void CreateVis16CompPanelDiagram(int iPin);

    void CreateUramBraView(int iSectInd);
    void CreateUramLvmView(int iSectInd, int iAddrBeg, int iAddrEnd,
                           wxString strAddrRadix);

    void CreateFormatLogicRamView(int iSectInd);        //SB
    void CreateDramRawView(int iSectInd, int iAddrBeg, int iAddrEnd,
                           wxString strAddrRadix, int iDataWidth);

	void CreateScanDataView(int iSectInd, int iAddrBeg,
									 int iAddrEnd, wxString strAddrRadix);
	
    void CreateDramFailCapRawView(int iSectInd, int iAddrBeg, int iAddrEnd,
                                  wxString strAddrRadix);
    void CreateDramCView(int iSectInd, int iAddrBeg, int iAddrEnd,
                         wxString strAddrRadix);
    void CreateDramCFailCapView(int iSectInd, int iAddrBeg, int iAddrEnd,
                                wxString strAddrRadix);

    void CreateChnlMemRawView(int iSectInd, wxString strRegName,
                              wxString strRegPath, int iRegAddrBeg,
                              int iRegAddrEnd, wxString strAddrRadix);
    void CreateChnlRegRawView(wxString strSec, wxString strRegName);
    void CreateEsetView(int iSectInd);

	 void CreateFailCounter(int iSectInd);

	 void CreateHistoryRamView(int iSectInd, int iAddrBeg, int iAddrEnd,
                              wxString strAddrRadix);
    void CreateTgHistoryRamView(int iSectInd, int iAddrBeg, int iAddrEnd,
                                wxString strAddrRadix);
    void CreateMemRawView(wxString strSec, wxString strRegName,
                          int iRegAddrBeg, int iRegAddrEnd, wxString strAddrRadix);

	void CreateBPMLogicEventConfView(unsigned int uiCurModule);
    void CreateBPMSlotEventRoutingView();
	void CreateBPMLogicEventAndOrView(CSCBPMLogicEventConfigDoc* pDoc, bool bOr=true, int i=0);

    void CreateVenusDiagram(int iPin);
    void CreatePpmuDiagram(int iPin);
    void CreatePateDriverDiagram(int iPin);
    void CreatePateComparatorDiagram(int iPin);
    void CreatePateDiagAndTestDiagram(int iPin);
    void CreateCentralDiagram();

	 void CreateDps16BlockDiagram(int iPin);

	 void CreateVis16MainDiagram(int iPin);
	void CreateVis16SelftestDiagram(int iPin);

    void CreateApgDcmMuxView();

	void CreatePElevels();

	void CreatePeDriveCompareState();
	
    void EnableMemViewEditing(bool bEdit);

    void CreateDocument(wxDocTemplate * pDocTempl, wxDocument * pDoc,
                        const wxString & path);
    wxString GetCCaseId();

    wxString DndMarketingVersion();

    enum EBuMode
    {
        BU_REGULAR = 0,
        BU_LIGHT,
        BU_BATCH
    };

    EBuMode GetBuMode()
    {
        return m_eBuMode;
    };

  private:
    int m_iLastFaultsCount;

  public:

    void WxGtkRedirectStdout(
#ifdef REDIRECT_STDOUT
        bool bEnableMutexGui
#endif
        );

    void WxGtkRestoreStdout();

#if defined(__WXGTK__)

  public:
    void RedirectStdout(
#ifdef REDIRECT_STDOUT
        bool bEnableMutexGui
#endif
        );
    void RestoreStdout();
    bool m_Waiting;

  private:
    FILE * m_stdoutOrigin;
    CSCStdoutThread *m_pStdoutThread;
    int m_PipeFd[2];
    FILE *m_PipeStream[2];
    wxMutex *m_pMutex;
    wxCondition *m_pCondition;

#endif //defined(__WXGTK__)


  protected:
    CSCBringupFrame * m_pFrame;
    CSCBringupDocManager *m_pDocManager;

  private:
    wxDocTemplate * m_pScriptDocTempl;
    wxDocTemplate *m_pAllDocTempl;
    wxDocTemplate *m_pRawMemDocTempl;
    wxDocTemplate *m_pEsetDocTempl;
	wxDocTemplate *m_pDpin96FailCounterDocTempl;
    wxDocTemplate *m_pHistoryRamDocTempl;
    wxDocTemplate *m_pTgHistoryRamDocTempl;
    wxDocTemplate *m_pMemChnlDocTempl;
    wxDocTemplate *m_pRegChnlDocTempl;
    wxDocTemplate *m_pDramDocTempl;
    wxDocTemplate *m_pDramCDocTempl;
    wxDocTemplate *m_pDramRawDocTempl;
	wxDocTemplate *m_pDpin96ScanDataDocTempl;
    wxDocTemplate *m_pSramDocTempl;
    wxDocTemplate *m_pSramRawDocTempl;
    wxDocTemplate *m_pDramFailCapDocTempl;
    wxDocTemplate *m_pDramCFailCapDocTempl;
    wxDocTemplate *m_pUramBraDocTempl;
    wxDocTemplate *m_pVIS16MeasDocTempl;
    wxDocTemplate *m_pUramLvmDocTempl;
    wxDocTemplate *m_pFormatLogicRamDocTempl;
    wxDocTemplate *m_pVenusDocTempl;
    wxDocTemplate *m_pCentralDocTempl;
    wxDocTemplate *m_pPpmuDocTempl;
    wxDocTemplate *m_pPateDriverDocTempl;
    wxDocTemplate *m_pPateComparatorDocTempl;
	 wxDocTemplate *m_pVis16CompPanelDiagramDocTemp;
    wxDocTemplate *m_pPateDiagAndTestDocTempl;
	 wxDocTemplate *m_pDps16BlockDiagramDocTemp;
	 wxDocTemplate *m_pVis16MainDiagramDocTemp;
   wxDocTemplate *m_pBPMLogicEventConfigTempl;
   wxDocTemplate *m_pBPMSlotEventRoutingTempl;
   wxDocTemplate *m_pBPMLogicEventAndOrTempl;
   wxDocTemplate *m_pApgDcmMuxDocTempl;
   wxDocTemplate *m_pPElevelsDocTempl;
   wxDocTemplate *m_pPeDriveCompareStateDocTempl;



#ifdef VIS16_SELFTEST
	 wxDocTemplate *m_pVis16SelftestDiagramDocTemp;
#endif

    wxArrayString m_parameters;
    wxArrayString m_switches;
    EBuMode m_eBuMode;

};

DECLARE_APP(CSCBringupApp)
//int MessageBox(const wxString& message );
     int _MessageBox(const wxString & message, const wxString & caption =
                     "Message", int style = wxOK, wxWindow * parent =
                     NULL, int x = -1, int y = -1);




#endif // !defined(AFX_BRINGUPAPP_H__DE590668_5EC3_445D_B1E4_5E60AA0F2221__INCLUDED_)
