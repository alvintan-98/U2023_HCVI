// HistoryRamDoc.h: interface for the CSCHistoryRamDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef HISTORYRAM_DOC
#define HISTORYRAM_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCInstDpin96;

///////////////////////////////////////////////////////////////////////////////////
//        CSCHistoryRamDoc

class CSCHistoryRamDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCHistoryRamDoc)

  public:
    CSCHistoryRamDoc()
    {
    };

    CSCHistoryRamDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                     int iRegAddrEnd, wxString & strAddrRadix,
                     const ChanRangeList * pChanRangeList);
    ~CSCHistoryRamDoc(void);

    void Init(int iSectInd);
};


#endif //HISTORYRAM_DOC
