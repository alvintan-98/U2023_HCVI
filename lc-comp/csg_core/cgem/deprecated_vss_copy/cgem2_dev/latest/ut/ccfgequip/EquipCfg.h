// EquipCfg.h: interface for the EquipCfg class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_EQUIPCFG_H__535FD398_D731_4DED_A6C7_7165F30367FB__INCLUDED_)
#define AFX_EQUIPCFG_H__535FD398_D731_4DED_A6C7_7165F30367FB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipDB.h"
namespace cgem
{


class CCFGEQUIP_API EquipCfg : public EquipDB  
{
public:
	EquipCfg(const char* pszCfgFileName) throw (CGEMErr);
	virtual ~EquipCfg();

};

};

#endif // !defined(AFX_EQUIPCFG_H__535FD398_D731_4DED_A6C7_7165F30367FB__INCLUDED_)
