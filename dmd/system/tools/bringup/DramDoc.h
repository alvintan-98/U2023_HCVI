// DramDoc.h: interface for the CSCDramDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DRAM_DOC
#define DRAM_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCInstDpin96;

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramDoc

class CSCDramDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDramDoc)

  public:
    CSCDramDoc()
    {
    };
    CSCDramDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg, int iRegAddrEnd,
               wxString strAddrRadix, const ChanRangeList * pChanRangeList);
    ~CSCDramDoc(void);
};

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramRawDoc

class CSCDramRawDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDramRawDoc)

  public:
    CSCDramRawDoc()
    {
    };
    CSCDramRawDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                  int iRegAddrEnd, wxString strAddrRadix, int iDataWidth);
    ~CSCDramRawDoc(void);

    void Init(int iSectInd);

    //bool CompareBitMode(int iBitMode){ return iBitMode == m_iBitMode;}
    int GetDataWidth()
    {
        return m_iDataWidth;
    }
    bool CompareDataWidth(int iDataWidth)
    {
        return iDataWidth == m_iDataWidth;
    }
  protected:
    int m_iDataWidth;
};

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramFailCapRawDoc

class CSCDramFailCapRawDoc:public CSCDramRawDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDramFailCapRawDoc)

  public:
    CSCDramFailCapRawDoc()
    {
    };
    CSCDramFailCapRawDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                         int iRegAddrEnd, wxString strAddrRadix);
    ~CSCDramFailCapRawDoc(void);

    void Init(int iSectInd);
};


///////////////////////////////////////////////////////////////////////////////////
//        CSCDramFailCapDoc

class CSCDramFailCapDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDramFailCapDoc)

  public:
    CSCDramFailCapDoc()
    {
    };
    CSCDramFailCapDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                      int iRegAddrEnd, wxString strAddrRadix,
                      const ChanRangeList * pChanRangeList);
    ~CSCDramFailCapDoc(void);
};

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramCDoc

class CSCDramCDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDramCDoc)

  public:
    CSCDramCDoc()
    {
    };
    CSCDramCDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg, int iRegAddrEnd,
                wxString strAddrRadix, const ChanRangeList * pChanRangeList);
    ~CSCDramCDoc(void);

    void Init(int iSectInd);
};

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramCFailCapDoc

class CSCDramCFailCapDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDramCFailCapDoc)

  public:
    CSCDramCFailCapDoc()
    {
    };
    CSCDramCFailCapDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                       int iRegAddrEnd, wxString strAddrRadix,
                       const ChanRangeList * pChanRangeList);
    ~CSCDramCFailCapDoc(void);

    void CreateMem(int iSectInd);
    void Init();
    bool CompareDocParams(wxString & strViewTitle,
                                     CSCInstrument * pInst,
                                     int iAddrBeg, int iAddrEnd,
                                     const ChanRangeList * pChanRangeList
                                     );
    bool CompareContextMode();
};

#endif //DRAM_DOC
