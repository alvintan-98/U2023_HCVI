
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: NVMS.h $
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
// file NVMS.h

#ifndef NVMSH
#define NVMSH
//---------------------------------------------------------------------------
#include "CNvmBase.h"
//#include "Calsets.h"

#include <string>
//#include "DPIN96CardImp.h"

class CSCDPIN96CardImp;

//-------------------------------------------------------------------
class NVM_EEPROM : public CNvmBase
{
public:
    NVM_EEPROM(CSCDPIN96CardImp * _dpin);   // constructor
    virtual ~NVM_EEPROM();  // destructor
    virtual int create(unsigned size);
    virtual unsigned write_block( unsigned addr, unsigned size, const char *data);
    virtual unsigned read_block ( unsigned addr, unsigned size, char *data);
    virtual unsigned get_size();
private:
    unsigned short buf[EEPROM_SIZE];
    CSCDPIN96CardImp * dpin;
    std::string fname;
};


//-------------------------------------------------------------------
class NVM_FILE : public CNvmBase
{
public:
    NVM_FILE(CSCDPIN96CardImp * _dpin);   // constructor
    virtual ~NVM_FILE();  // destructor
    virtual int create(unsigned size);
    virtual unsigned write_block( unsigned addr, unsigned size, const char *data);
    virtual unsigned read_block ( unsigned addr, unsigned size, char *data);
    virtual unsigned get_size();
private:
    unsigned short buf[EEPROM_SIZE];
    CSCDPIN96CardImp * dpin;
    std::string fname;
};



#endif
