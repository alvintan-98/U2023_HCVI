
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: Calsets.cpp $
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
//#pragma hdrstop

#include <stdio.h>
#include "Calsets.h"
#include "NVMS.h"
//#include "ee_sym.h"     // for EEPROM_SIZE definition
//#pragma package(smart_init)

#include <cstdlib>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

//const char _SIGNATURE_[8] = "DIAMOND";




//-------------------------------------------------------------------
// class CEEPROM
//-------------------------------------------------------------------
    unsigned CEEPROM::readEEPROMBlock( unsigned EE_addr, unsigned EE_size/* number of WORDs*/,
                unsigned short *data/* data*/){
//        return dpin->getEepromSym()->read_block( EE_addr*2, EE_size*2, (char *)data);
        return dpin->getNvm()->NvmWrite.get_nvm(0)->read_block(
                                       EE_addr*2, EE_size*2, (char *)data);
    }

//-------------------------------------------------------------------
    unsigned CEEPROM::writeEEPROMBlock( unsigned EE_addr, unsigned EE_size/* number of WORDs*/,
                unsigned short *data/* data*/){
//        return dpin->getEepromSym()->write_block( EE_addr*2, EE_size*2, (const char *)data);
        return dpin->getNvm()->NvmWrite.get_nvm(0)->write_block(
                                    EE_addr*2, EE_size*2, (const char *)data);
    }

//-------------------------------------------------------------------
    unsigned CEEPROM::get_size()
    {
        return dpin->getNvm()->get_size();
    }
