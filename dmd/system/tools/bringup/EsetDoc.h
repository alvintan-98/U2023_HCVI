// EsetDoc.h: interface for the CSCEsetDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef ESET_DOC
#define ESET_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCChanSelCombo;
class CSCEsetMem;

class CSCEsetDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCEsetDoc)

  public:
    CSCEsetDoc(void);
      CSCEsetDoc(CSCInstDpin96 * pInstDpin96,
                 const ChanRangeList * pChanRangeList);
     ~CSCEsetDoc(void);

    CSCEsetMem *GetEsetMem() const
    {
        return (CSCEsetMem *) m_pMemory;
    }

    void Init(int iSectInd);

    void InitDfltPeriod(int iTset);
    bool TgPerRamChanged(wxString & srtPeriod);
    void WritePeriod();


    int GetUramAddr()
    {
        return m_iUramAddr;
    };
    void SetUramAddr(int iUramAddr)
    {
        m_iUramAddr = iUramAddr;
    };

    int GetTset()
    {
        return m_iTimeSet;
    };
    void SetTset(int iTset)
    {
        m_iTimeSet = iTset;
    };

    int GetFset()
    {
        return m_iFormatSet;
    };
    void SetFset(int iFset)
    {
        m_iFormatSet = iFset;
    };

  public:
    wxString m_strPeriod;
  private:
    int m_iSectInd;

    int m_iTgPerRam;

    int m_iUramAddr;

    int m_iTimeSet;
    int m_iFormatSet;

};

#endif //ESET_DOC
