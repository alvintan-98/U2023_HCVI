// InteractDoc.h: interface for the CSCInteractDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INTERACTDOC_H__43868B61_830D_4EDF_8D6D_9D5DA4984B1A__INCLUDED_)
#define AFX_INTERACTDOC_H__43868B61_830D_4EDF_8D6D_9D5DA4984B1A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/docview.h"

#include "ChanSelCombo.h"

class CSCMemory;
class CSCInstrument;
class CSCInstDpin96;
class CSCInstDps16;
class CSCInstVIS16;
class CSCInstDIBU;
class CSCBringupFrame;
class CSCDpin96PinElectronics;
//-------------------------------------------------------------------------------
//              CSCInteractDocBase 
//-------------------------------------------------------------------------------

class CSCInteractDocBase:public wxDocument
{
    DECLARE_DYNAMIC_CLASS(CSCInteractDocBase)

  public:
    CSCInteractDocBase();
    CSCInteractDocBase(CSCInstrument * pInst);
    virtual ~ CSCInteractDocBase();

  public:
    virtual void DataFromHw()
    {
    };
    virtual void DataToHw()
    {
    };

    bool CompareDocParams(wxString & strViewTitle,
                          CSCInstrument * pInst);

    CSCInstDpin96 *DocInstDpin96()
    {
        return (CSCInstDpin96*) m_pInst;
    };

    CSCInstDps16 *DocInstDps16()
    {
        return (CSCInstDps16*) m_pInst;
    };

    CSCInstDIBU *DocInstDIBU()
    {
        return (CSCInstDIBU*) m_pInst;
    };

	CSCBringupFrame* GetMainFrame();

    CSCInstrument *DocInstrument()
    {
        return m_pInst;
    };

	virtual void UpdateDacIntValue(unsigned int iPin, int eDac, unsigned int uiVal){};

	virtual void UpdateDacLvlGrpRangeIndex(unsigned int iPin, int eDacLvlGrp, int iRangeIndex){};

	virtual void UpdateCpuRegValue(CSCDpin96PinElectronics *pPe, int eCpuReg, unsigned int uiVal){};

  protected:
    CSCInstrument * m_pInst;
};


//-------------------------------------------------------------------------------
//              CSCInteractDoc 
//-------------------------------------------------------------------------------

class CSCInteractDoc:public CSCInteractDocBase
{
    DECLARE_DYNAMIC_CLASS(CSCInteractDoc)

  public:
    CSCInteractDoc();
    CSCInteractDoc(CSCInstrument * pInst);    
    CSCInteractDoc(CSCInstrument * pInst, int iRegAddrBeg,
                   int iRegAddrEnd, wxString strAddrRadix);
    virtual ~ CSCInteractDoc();

  public:
    virtual void DataFromHw()
    {
        HwToTable();
    };
    virtual void DataToHw()
    {
        TableToHw();
    };

    virtual bool OnSaveDocument(const wxString & sFilename);
    virtual bool OnOpenDocument(const wxString & sFilename);
    virtual bool IsModified(void) const;
    virtual void Modify(bool bMod);

    virtual CSCMemory *GetMemory()
    {
        return m_pMemory;
    };
    virtual bool IsReadOnly()
    {
        return false;
    }
    virtual void HwToTable();
    virtual void TableToHw();

    bool CompareDocParams(wxString & strViewTitle,
                          CSCInstrument * pInst, int iAddrBeg,
                          int iAddrEnd);

    void GetMemAddrRange(int &iAddrBeg, int &iAddrEnd)
    {
        iAddrBeg = m_iRegAddrBeg;
        iAddrEnd = m_iRegAddrEnd;
    };

    void SetAddrRadix(wxString strAddrRadix)
    {
        m_strAddrRadix = strAddrRadix;
    }
    wxString GetAddrRadix()
    {
        return m_strAddrRadix;
    }

  protected:
    CSCMemory * m_pMemory;
    int m_iRegAddrBeg;
    int m_iRegAddrEnd;
    wxString m_strAddrRadix;

};

//-------------------------------------------------------------------------------
//              CSCInteractChnlDoc 
//-------------------------------------------------------------------------------

class CSCInteractChnlDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCInteractChnlDoc)

  public:
    CSCInteractChnlDoc();
    CSCInteractChnlDoc(CSCInstrument * pInst,
                       const ChanRangeList * pChanRangeList);
      CSCInteractChnlDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                         int iRegAddrEnd, wxString strAddrRadix,
                         const ChanRangeList * pChanRangeList);

      virtual ~ CSCInteractChnlDoc();

    bool CompareDocParams(wxString & strViewTitle,
                          CSCInstrument * pInst, int iAddrBeg,
                          int iAddrEnd, const ChanRangeList * pChanRangeList);

    bool CompareDocParams(wxString & strViewTitle,
                          CSCInstrument * pInst,
                          const ChanRangeList * pChanRangeList);



    const ChanRangeList *GetChanRangeList() const
    {
        return m_pChanRangeList;
    }
    int GetChnlGrps()
    {
        return m_pChanRangeList->size();
    };

    void ChnlFromTo(int &iK, int &iNum, unsigned int &uiChnlFrom,
                       unsigned int &uiChnlTo, int iChnlGrp);

  protected:
    void ChnlRngLst2ChnlGrps(const ChanRangeList * pChanRangeList);



    const ChanRangeList *m_pChanRangeList;

    typedef unsigned int (*Arr2IntPtr)[2];

    Arr2IntPtr m_arrChnlGrps;

    int  m_iChnlGrps;
};


#endif // !defined(AFX_INTERACTDOC_H__43868B61_830D_4EDF_8D6D_9D5DA4984B1A__INCLUDED_)
