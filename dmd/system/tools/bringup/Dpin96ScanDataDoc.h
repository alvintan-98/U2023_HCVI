// Dpin96ScanDataDoc.h: interface for the CSCDpin96ScanDataDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DPIN96_SCAN_DATA_DOC
#define DPIN96_SCAN_DATA_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCInstDpin96;

///////////////////////////////////////////////////////////////////////////////////
//        CSCDpin96ScanDataDoc
///////////////////////////////////////////////////////////////////////////////////

class CSCDpin96ScanDataDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDpin96ScanDataDoc)

  public:
    CSCDpin96ScanDataDoc()
    {
    };
    CSCDpin96ScanDataDoc(CSCInstDpin96 * pInstDpin96, int iRegAddrBeg,
                       int iRegAddrEnd, wxString strAddrRadix);
    ~CSCDpin96ScanDataDoc(void);

    void Init(int iSectInd);
};


#endif //DPIN96_SCAN_DATA_DOC
