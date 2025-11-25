
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CMultiNvmCtrl.h $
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
//---------------------------------------------------------------------------
// file CMultiNvmCtrl.h

#ifndef CMultiNvmCtrlH
#define CMultiNvmCtrlH

#include <memory>
#include "CNvmBase.h"
#include "CNvmUse.h"

//-------------------------------------------------------------------
class CMultiNvmCtrl
{
public:
   CMultiNvmCtrl() : _count(0), size(EEPROM_SIZE) {}
   int NVM_write(unsigned start, unsigned size, unsigned short *data);
   int NVM_read(unsigned start, unsigned size, unsigned short *data);
   unsigned count() { return _count; }
   void erase() { _count = 0; }
   unsigned get_size() { return size; }
   void set_size(unsigned _size) { size = _size; }
   CNvmUse       NvmRead, NvmWrite;
protected:
   unsigned _count;
private:
   unsigned size;
};





//-------------------------------------------------------------------

#endif
