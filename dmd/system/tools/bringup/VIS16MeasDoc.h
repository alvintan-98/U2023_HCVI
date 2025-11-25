// VIS16MeasDoc.h: interface for the CSCVIS16MeasDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined _INCLUDED_VIS16MEASDOC
#define _INCLUDED_VIS16MEASDOC

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractDoc.h"

class CSCVisChnl;

class CSCVIS16MeasDoc: public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCVIS16MeasDoc);

  public:
    CSCVIS16MeasDoc(){};
    CSCVIS16MeasDoc(CSCInstVIS16 *pInstVIS16, int iPin);

    virtual ~ CSCVIS16MeasDoc();

    virtual void DataFromHw();
    virtual void DataToHw();

    bool CompareParams(CSCInstVIS16 *pInstVIS16, int iPin);
    
    int GetPin() {return m_iPin;}

	CSCVisChnl* VisChnlPtr() {return m_pVisChnl;};

  private:
    CSCInstVIS16 * m_pInstVIS16;
    int m_iPin;
	CSCVisChnl *m_pVisChnl;
};

#endif // !defined _INCLUDED_VIS16MEASDOC
