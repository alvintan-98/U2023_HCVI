
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CNvmBase.h $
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

#ifndef NvmBaseH
#define NvmBaseH

#include <memory>

//---------------------------------------------------------------------------
// class CNvmBase is the base class for generic NVM object (EEPROM_SYM, File, etc.)
// All parameters are in unuts [bytes]
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
const unsigned MAX_NVMS = 5;
//const unsigned NVM_SIZE   = 0x200000;    /* 2 Mbytes */
const unsigned EEPROM_SIZE   = 0x100000;    /* [WORDs] 2 Mbytes */
//-------------------------------------------------------------------

//-------------------------------------------------------------------
typedef struct { unsigned short buf[EEPROM_SIZE*2]; } TEEbuf;
//-------------------------------------------------------------------

//---------------------------------------------------------------------------
class CNvmBase
{
public:
        virtual int create(unsigned _size) { size = _size; return 0;}
        virtual unsigned write_block( unsigned addr, unsigned sizeArg, const char *data){return 0;}
        virtual unsigned read_block ( unsigned addr, unsigned sizeArg, char *data){return 0;}
        unsigned get_size() { return size; }
        void set_size(unsigned _size) { size = _size; }
private:
   unsigned size;
};


//-------------------------------------------------------------------

#endif
