
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CMultiNvmCtrl.cpp $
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
// file CMultiNvmCtrl.cpp

#include "CMultiNvmCtrl.h"

//-------------------------------------------------------------------
// class CMultiNvmCtrl
//-------------------------------------------------------------------
int CMultiNvmCtrl::NVM_write(unsigned start, unsigned size, unsigned short *data)
{
    unsigned ss = (start + size)*2;
    if (ss == 0 || ss > get_size())  return -1;
    // write the data_image to the requested NVMs
    for (unsigned bit = 0; bit < NvmWrite.count(); bit++) {
        if ( NvmWrite.bits() & (1<<bit) )
           NvmWrite.get_nvm(bit)->write_block(start*2, size*2, (const char *)data);
    }
/*
    if (NvmWrite.UseEeprom())
        dpin->getEeprom()->writeEEPROMBlock(start, size, data);

    if (NvmWrite.UseFile()) {
        ofstream os(dpin->get_ID(), ios::out | ios::in | ios::binary);
        os.seekp((EEPROM_CALSETVERTBL_ADDR+start)*2);
        os.write((const char *)data, size*2);
    }
*/
    return 0;
}

//-------------------------------------------------------------------
int CMultiNvmCtrl::NVM_read(unsigned start, unsigned size, unsigned short *data)
{
    unsigned ss = (start + size)*2;
    if (ss == 0 || ss > get_size())  return -1;
    // read (update) the data_image from the requested NVMs
    for (unsigned bit = 0; bit < NvmRead.count(); bit++) {
        if ( NvmRead.bits() & (1<<bit) )
           NvmRead.get_nvm(bit)->read_block(start*2, size*2, (char *)data);
    }
/*
    if (NvmRead.UseEeprom())
        dpin->getEeprom()->readEEPROMBlock(start, size, data);
    if (NvmRead.UseFile()) {
        ifstream is(dpin->get_ID(), ios::in | ios::binary);
        if (!is.is_open()) {
            erase_NVM();
            is.open(dpin->get_ID());
        }
        is.seekg(start*2);
        is.read((char *)data, size*2);
    }
*/
    return 0;
}


