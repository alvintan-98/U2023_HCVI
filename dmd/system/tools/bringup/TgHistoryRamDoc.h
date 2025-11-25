// TgHistoryRamDoc.h: interface for the CSCHistoryRamDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef TGHISTORYRAM_DOC
#define TGHISTORYRAM_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCInstDpin96;

///////////////////////////////////////////////////////////////////////////////////
//        CSCTgHistoryRamDoc

class CSCTgHistoryRamDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCTgHistoryRamDoc)

  public:
    CSCTgHistoryRamDoc()
    {
    };
    CSCTgHistoryRamDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                       int iRegAddrEnd, wxString strAddrRadix);
    ~CSCTgHistoryRamDoc(void);

    void Init(int iSectInd);
};


#endif //TGHISTORYRAM_DOC
