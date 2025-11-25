// UramBraDoc.h: interface for the CSCUramBraDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_URAMBRADOC_H__0607AC67_6460_46DB_A50D_01756AA78E4B__INCLUDED_)
#define AFX_URAMBRADOC_H__0607AC67_6460_46DB_A50D_01756AA78E4B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractDoc.h"

class CSCInstDpin96;

class CSCUramBraDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCUramBraDoc);

  public:
    CSCUramBraDoc()
    {
    };
    CSCUramBraDoc(CSCInstDpin96 * pInstDpin96, int iMemOffset);

    virtual ~ CSCUramBraDoc();

    void Init(int iSectInd);

    void SetRegVal(int iRegId, unsigned int uiVal);
    unsigned int GetRegVal(int iRegId);

    void SetAddrOff(unsigned int uiOffset);

	 virtual void DataFromHw();
	 virtual void DataToHw();

  private:
    int m_iMemOffset;
};

#endif // !defined(AFX_URAMBRADOC_H__0607AC67_6460_46DB_A50D_01756AA78E4B__INCLUDED_)
