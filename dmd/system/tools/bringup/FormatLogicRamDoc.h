// FormatLogicRamDoc.h: interface for the CSCFormatLogicRamDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FormatLogicRamDOC_H__61CD8A91_B7E8_4F0A_A681_BE0843B60659__INCLUDED_)
#define AFX_FormatLogicRamDOC_H__61CD8A91_B7E8_4F0A_A681_BE0843B60659__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractDoc.h"

class CSCInstDpin96;

class CSCFormatLogicRamDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCFormatLogicRamDoc);

  public:
    CSCFormatLogicRamDoc()
    {
    };

    CSCFormatLogicRamDoc(CSCInstDpin96 * pInstDpin96);
    virtual ~ CSCFormatLogicRamDoc();

    void Init(int iSectInd);
};

#endif // !defined(AFX_FormatLogicRamDOC_H__61CD8A91_B7E8_4F0A_A681_BE0843B60659__INCLUDED_)
