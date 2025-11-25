#ifndef HSMSEquipImp_h_included
#define HSMSEquipImp_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSEquipImp.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HSMSEquip.h"

namespace amcl
{
namespace sock
{
namespace hsms
{

class HSMSEquipImp : public HSMSEquip
{
public:
    
    HSMSEquipImp();
    virtual ~HSMSEquipImp();

    virtual eInitStatus init(const HSMSEntityPrm& prm);
    virtual void done();

protected:
    
    virtual void onHSMSInfo(const char* pszText);
    virtual void onHSMSErrr(const char* pszText);
    virtual void onHSMSState(eHSMSState hsmsState);

    virtual void onPrimaryMsg();
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef HSMSEquipImp_h_included
