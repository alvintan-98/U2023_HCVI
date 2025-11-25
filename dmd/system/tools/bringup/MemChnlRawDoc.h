// MemChnlRawDoc.h: interface for the CSCMemRawDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef MEMCHNLRAW_DOC
#define MEMCHNLRAW_DOC

#include <list>

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCChannelMemory;
class CSCChnlReg;
class CSCChanSelCombo;

/////////////////////////////////////////////////////////////////////////////////////////////////
//  CSCMemChnlRawDoc

class CSCMemChnlRawDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCMemChnlRawDoc)

  public:
    CSCMemChnlRawDoc(void)
    {
    };
    CSCMemChnlRawDoc(CSCInstDpin96 * pInstDpin96, const wxString strRegName,
                     const ChanRangeList * pChanRangeList, int iRegAddrBeg,
                     int iRegAddrEnd, wxString strAddrRadix);
    ~CSCMemChnlRawDoc(void);

    void Init(wxString strRegName, int iSectInd);
    CSCChannelMemory *GetChannelMemory()
    {
        return (CSCChannelMemory *) m_pMemory;
    };
    void GetRegAttr(wxString & strRegName, int &iRegAddrBeg,
                    int &iRegAddrEnd);

  private:
    wxString m_strRegName;
};

/////////////////////////////////////////////////////////////////////////////////////////////////
//  CSCRegChnlRawDoc

class CSCRegChnlRawDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCRegChnlRawDoc)

  public:
    CSCRegChnlRawDoc(void)
    {
    };
    CSCRegChnlRawDoc(CSCInstrument * pInst, const wxString strRegName,
                     const ChanRangeList * pChanRangeList);
    ~CSCRegChnlRawDoc(void);

    void Init(wxString strRegName, int iSectInd);
    CSCChnlReg *GetChannelMemory()
    {
        return (CSCChnlReg *) m_pMemory;
    };
    void GetRegAttr(wxString & strRegName);

    virtual bool IsReadOnly();


  private:
    wxString m_strRegName;
	int m_iRegInd;
};

#endif //MEMCHNLRAW_DOC
