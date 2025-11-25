// DiagramDoc.h: interface for the CSCDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DIAGRAMDOC_H__D3852B68_FD96_4D2B_93EC_61B8E0C4FF56__INCLUDED_)
#define AFX_DIAGRAMDOC_H__D3852B68_FD96_4D2B_93EC_61B8E0C4FF56__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractDoc.h"

class CSCInstDpin96;
class CSCBringupFrame;
class CSCBlock;
class CSCWire;
class CSCDac;
class CSCSwitch;
class CSCRelay;
class CSCParallelRelay;
class CSCTextBlock;
class CSCCentralDac;
class CSCCentralADC;
class CSCCpuReg;
class CSCCpuBusBlue;
class CSCWidgetBlkDouble;

//-------------------------------------------------------------------------------
//              CSCDiagramDoc 
//-------------------------------------------------------------------------------

class CSCDiagramDoc:public CSCInteractDocBase
{
    DECLARE_DYNAMIC_CLASS(CSCDiagramDoc)

  public:
    CSCDiagramDoc();
    CSCDiagramDoc(CSCInstrument * pInst);
    virtual ~ CSCDiagramDoc();

    void ClearDiagram();
    virtual int BlockCount()
    {
        return 0;
    };
    virtual int WireCount()
    {
        return 0;
    };
    virtual void Draw(wxDC * pDc);
    virtual CSCBlock *HitTest(const wxPoint & point);
	 CSCBlock** GetBlockPtr() { return m_parrBlock; };

	 double GetDoubleFromWidgetBlkDouble(CSCWidgetBlkDouble* p);
	 void SetDoubleToWidgetBlkDouble(CSCWidgetBlkDouble* p, double dValue);

	 virtual void InitBlocks()
	 {
	 };

  public:                      //AA.
    virtual void CreateBlocks()
    {
    };

    wxSize GetDiagrSize()
    {
        return m_szDiag;
    }
    wxPoint GetLeftTop()
    {
        return m_ptLeftTop;
    }

    virtual void ShowDataByRadix()
    {
        assert(false);
    };


  protected:                   //AA.
    wxSize m_szDiag;
    wxPoint m_ptLeftTop;

  protected:
    CSCBlock ** m_parrBlock;
    CSCWire **m_parrWire;
};


#endif // !defined(AFX_DIAGRAMDOC_H__D3852B68_FD96_4D2B_93EC_61B8E0C4FF56__INCLUDED_)
