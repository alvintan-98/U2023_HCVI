/**********************************************************************
 * Module:  clear_eeprom.cpp                                              
 *                                                                    
 * Author:  Ben White
 *		OC 11/20/08 - ask for confirmation - force user interaction.
 *		OC 11/20/08 - Allow erase of backup as well.
 *          Copyright 2004, Credence Systems Corporation              
 *                                                                    
 * Purpose: EEPROM cal data clear/reset application for DPIN96 .
 *                                                                    
 * Notes:
 * 		This does not reset FPGA image, old vernier cal data
 *
 **********************************************************************/

#include <iostream>

#include "CDPIN96EEPROM.h"

#include "rt_common.h"
#include "dmd_addr.h"
#include "CSCMessageDriverInterface.h"
#include "CDPIN96RegDef.h"
#include "DPIN96CardImp.h"

using namespace std;
using namespace csc;

CSCDPIN96CardImp *pDPIN96;
CSCDPIN96EEPROM  *pEEPROM;
std::ofstream fout;
std::string   filename;
UINT32 startAddress;
UINT32 length;
static UINT32 g_module;
static UINT32 g_slot;


#define OUTPUT_TO_FILE  1
#undef OUTPUT_TO_FILE

static void clear_eeprom(int module, int slot, unsigned int baseAddress , unsigned int size )
{

   pEEPROM->clearCalData(baseAddress, size);
}

static void show_usage()
{
    cerr << "Usage:  clear_eeprom  [module slot]" << endl;
    cerr << "        If present, both module and slot must be specified." << endl;
}

static void get_args(int argc, char *argv[])
{
    char *endptr;
    if ((argc != 1) && (argc != 3))  {
        show_usage();
        exit(-1);
    }

    startAddress = EEPROM_START_ADDR;
    length = 0x8000;  // size of one 32K sector.


    // Module and slot specification are optional,
    // but if present, both must be specified.
    if ((argc == 2) || (argc > 3))  {
        show_usage();
        exit(-1);
    }
    if (argc < 2) {
       g_module = 0;
       g_slot   = 0;
       return;
    }
    g_module = strtol(argv[1], &endptr, 16 );
    if (endptr == argv[1])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
    g_slot = strtol(argv[2], &endptr, 16 );
    if (endptr == argv[2])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
}


/**********************************************************************
 * Top Level Test Block
 * --------------------
 * chk_dram -- Test read/write of all memories: 
 *                  both channel and central.
 **********************************************************************/

int main(int argc, char *argv[])
{

	std::string s ;
        get_args(argc, argv);

        // Which instrument (device) to test?  Loop through all boards
        // in the testhead, and test those which are Dpin96 type.

        CSCMessageDriverInterface *msgdvr = CSCMessageDriverInterface::getInstance();
        std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
        std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   iter;
        msgdvr->getTestHeadConfig( slotConfigMapVec );

        for ( iter = slotConfigMapVec.begin(); iter != slotConfigMapVec.end(); iter++ )  {
           if (iter->get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
              unsigned int module = iter->get_m_module();
              unsigned int slot = iter->get_m_slot();
              if (module != g_module)  {
                 continue;
              }
              if (slot != g_slot)  {
                 continue;
              }
              pDPIN96 = new CSCDPIN96CardImp(iter->get_m_instInfoPtr(), module, slot, "");
              pEEPROM = pDPIN96->getEeprom();

              cout << "Clearing EEPROM for DPIN96 (mod,slot) ("
              << iter->get_m_module()
              << "," << iter->get_m_slot() << ")" << endl;

		m_dlog->DLogTestMessage(0, "You are about to erase all calibration data from eeprom" ) ;
		m_dlog->DLogTestMessage(0, "Are you sure you want to do this - board will need factory calibration" ) ;
		m_dlog->DLogTestMessage(0, "Type mixed case 'Yes' to erase, 'No' to abort" ) ;
		cin.clear();
		cin >> s;
		if ( s == "Yes" ) 
			clear_eeprom(module, slot, EEPROM_START_ADDR, NVM_BIG_BLOCK);
		m_dlog->DLogTestMessage(0, "Erase Backup as well?" );
		m_dlog->DLogTestMessage(0, "Are you sure you want to do this - board will need factory calibration" ) ;
		m_dlog->DLogTestMessage(0, "Type mixed case 'Yes' to erase, 'No' to abort" ) ;
		cin.clear();
		cin >> s;
		if ( s == "Yes" ) 
			clear_eeprom(module, slot, EEPROM_START_MIRROR_ADDR, NVM_BIG_BLOCK);

#if defined(OUTPUT_TO_FILE)
             break;   // quit after 1 EEPROM
#endif
           }
        }

        system("date");

        return 0;
}
