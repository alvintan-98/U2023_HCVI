// MemRawDoc.h: interface for the CSCMemRawDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef MEMRAW_DOC
#define MEMRAW_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"
#include "InteractDoc.h"

class CSCRawMemory;


class CSCMemRawDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCMemRawDoc)
  public:

    CSCMemRawDoc()
    {
    };
    CSCMemRawDoc(CSCInstrument * pInst, const wxString strRegName,
                 int iRegAddrBeg, int iRegAddrEnd, wxString strAddrRadix);
    ~CSCMemRawDoc(void);


    void Init(int iSectInd);
    void GetRegAttr(wxString & strRegName, int &iRegAddrBeg,
                    int &iRegAddrEnd);

    virtual bool IsReadOnly();

  private:
	wxString m_strRegName;
    int m_iRegInd;
};



#endif //MEMRAW_DOC
