
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: NVMS.cpp $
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
// file NVMS.cpp

#include <sstream>
#include <fstream>

#include "NVMS.h"
#include "Calsets.h"

//---------------------------------------------------------------------------
using namespace std;

//-------------------------------------------------------------------
// class NVM_EEPROM
//-------------------------------------------------------------------
NVM_EEPROM::NVM_EEPROM(CSCDPIN96CardImp * _dpin) : dpin(_dpin)
{
   fname = string("/tmp/.") + string("NVM_EEPROM_") + string(dpin->get_ID());
   read_block ( 0/*addr*/, EEPROM_SIZE*2/*size*/, (char *)buf);
}

//-------------------------------------------------------------------
int NVM_EEPROM::create(unsigned size)
{
    for (unsigned i=0; i<size/2; i++) buf[i] = 0xFFFF;
    ofstream os(fname.c_str(), ios::out | ios::binary | ios::trunc);
    os.write((const char *)buf, size);
    return 0;
}

//-------------------------------------------------------------------
NVM_EEPROM::~NVM_EEPROM() {}// FileClose(iFileHandle); }

//-------------------------------------------------------------------
unsigned NVM_EEPROM::write_block( unsigned addr, unsigned size, const char *data)
{
   ofstream os(fname.c_str(), ios::out | ios::in | ios::binary);
   os.seekp((EEPROM_CALSETVERTBL_ADDR+addr));
   os.write((const char *)data, size);
   return size;
}

//-------------------------------------------------------------------
unsigned NVM_EEPROM::read_block ( unsigned addr, unsigned size, char *data)
{
   ifstream is(fname.c_str(), ios::in | ios::binary);
   if (!is.is_open()) {
      create(EEPROM_SIZE*2);
       is.open(fname.c_str());
   }
   is.seekg(addr);
   is.read((char *)data, size);
   return size;
}

//-------------------------------------------------------------------
unsigned NVM_EEPROM::get_size()
{
    return EEPROM_SIZE;
}

//-------------------------------------------------------------------
// class NVM_FILE
//-------------------------------------------------------------------
NVM_FILE::NVM_FILE(CSCDPIN96CardImp * _dpin) : dpin(_dpin)
{
   fname = string("/tmp/.") + string("NVM_FILE_") + string(dpin->get_ID());
   read_block ( 0/*addr*/, EEPROM_SIZE*2/*size*/, (char *)buf);
}

//-------------------------------------------------------------------
int NVM_FILE::create(unsigned size)
{
    for (unsigned i=0; i<size/2; i++) buf[i] = 0xFFFF;
    ofstream os(fname.c_str(), ios::out | ios::binary | ios::trunc);
    os.write((const char *)buf, size);
    return 0;
}

//-------------------------------------------------------------------
NVM_FILE::~NVM_FILE() {}// FileClose(iFileHandle); }

//-------------------------------------------------------------------
unsigned NVM_FILE::write_block( unsigned addr, unsigned size, const char *data)
{
   ofstream os(fname.c_str(), ios::out | ios::in | ios::binary);
   os.seekp((EEPROM_CALSETVERTBL_ADDR+addr));
   os.write((const char *)data, size);
   return size;
}

//-------------------------------------------------------------------
unsigned NVM_FILE::read_block ( unsigned addr, unsigned size, char *data)
{
   ifstream is(fname.c_str(), ios::in | ios::binary);
   if (!is.is_open()) {
      create(EEPROM_SIZE*2);
       is.open(fname.c_str());
   }
   is.seekg(addr);
   is.read((char *)data, size);
   return size;
}

//-------------------------------------------------------------------
unsigned NVM_FILE::get_size()
{
    return EEPROM_SIZE;
}

//#pragma package(smart_init)

