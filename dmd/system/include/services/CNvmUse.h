
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CNvmUse.h $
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
// file CNvmUse.h
#ifndef CNvmUseH
#define CNvmUseH

#include <memory>
#include "CNvmBase.h"

//-------------------------------------------------------------------
class CNvmUse
{
public:
    CNvmUse() : _bits(0) {}
    unsigned bits() { return _bits; }
    unsigned count() { return _count; /* number of NVMs */ }
    int add(CNvmBase * nvm) {
       if (_count >= MAX_NVMS) {
          return -1;
       } else {
          _bits |= (1 << _count); Nvms[_count] = nvm; ++_count;
          return _count-1; // return id/*index*/
       }
    }
    void switch_at(unsigned id, bool state) {
        if (state)            _bits |= (1 << id);
        else                  _bits &= ~(1 << id);
    }
    CNvmBase * get_nvm(unsigned index)
      { return (index<_count) ? Nvms[index] : NULL; }
    void clear() { _count = 0; }
private:
   unsigned _bits;
   unsigned _count;
   CNvmBase *Nvms[MAX_NVMS];
};


#endif
