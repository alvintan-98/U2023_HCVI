
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDmdMultiNvmCtrl.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describes ...
//             
//
// 02/01/05 EG: Created
//
//---------------------------------------------------------------------------
// file CDmdMultiNvmCtrlH.h

#ifndef CDmdMultiNvmCtrlH
#define CDmdMultiNvmCtrlH

#include <memory>
//#include "NvmBase.h"
#include "NVMS.h"
#include "CNvmBase.h"
#include "CMultiNvmCtrl.h"


class NVM_EEPROM;
class NVM_FILE;
class CSCDPIN96CardImp;

//-------------------------------------------------------------------
class CDmdMultiNvmCtrl : public CMultiNvmCtrl
{
public:
   CDmdMultiNvmCtrl(CSCDPIN96CardImp * _dpin);
   void use_add_file();
private:
   CSCDPIN96CardImp         * dpin;
   unique_ptr<NVM_EEPROM>     nvm_ee;
   unique_ptr<NVM_FILE>       nvm_file;
};

#endif
