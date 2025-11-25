// Dpin96FailCounterDoc.h: interface for the CSCDpin96FailCounterDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DPIN96_FAIL_COUNTER_DOC
#define DPIN96_FAIL_COUNTER_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"

class CSCChanSelCombo;
class CSCDpin96FailCounterMem;

class CSCDpin96FailCounterDoc:public CSCInteractChnlDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDpin96FailCounterDoc)
		
public:
    CSCDpin96FailCounterDoc(void);
    CSCDpin96FailCounterDoc(CSCInstDpin96 * pInstDpin96,
		const ChanRangeList * pChanRangeList);
	~CSCDpin96FailCounterDoc(void);
	
    CSCDpin96FailCounterMem *GetDpin96FailCounterMem() const
    {
        return (CSCDpin96FailCounterMem *) m_pMemory;
    }
	
	void Init(int iSectInd);
	
private:
    int m_iSectInd;
	
};

#endif //DPIN96_FAIL_COUNTER_DOC
