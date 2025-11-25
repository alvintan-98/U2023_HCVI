/**********************************************************************
 * Module:  load_eeprom.cpp                                              
 *                                                                    
 * Author:  Ben White
 *          Copyright 2004, Credence Systems Corporation              
 *                                                                    
 * Purpose: EEPROM load application for DPIN96 firmware code.
 *		OviC. 11/19/08 - currently is used to load FW only.
 *		base address hardcoded to 0x10000
 *                                                                    
 * Notes:
 *
 **********************************************************************/

#include <iostream>
#include "CDPIN96EEPROM.h"
#include "rt_common.h"
#include "dmd_addr.h"
#include "CSCMessageDriverInterface.h"
#include "CDPIN96RegDef.h"
//#include "DPIN96CardImp.h"
#include "CErrorException.h"
#include "OutputImpl.h"
#include "CSCStreamHandler.h"

#if 1
#include "CSCTracer.h"
CSCTracer ld_eep("ld_eep");
#endif

using namespace std;
using namespace csc;

//CSCDPIN96CardImp *pDPIN96;
//CSCDPIN96EEPROM  *pEEPROM;
static std::ofstream fout;
static std::string   filename;
static UINT32 startAddress;
static UINT32 g_module;
static UINT32 g_slot;

#define OUTPUT_TO_FILE  1
#undef OUTPUT_TO_FILE


static void verifySectorData(CSCDPIN96EEPROM &eeprom, csc::UINT32 address,
   csc::UINT32 wordCount, csc::UINT16 *expect_buffer)
{
   csc::UINT16  actual_buffer[65536];
   csc::UINT32  failCount = 0;
   const unsigned int MAX_FAILS = 16;

   cout << "Verifying sector data at addr " <<
      showbase << hex << address << dec << endl;

   unsigned int bytesRead = eeprom.readEEPROMBlock(address, wordCount,
      actual_buffer);
   if (bytesRead != wordCount)  {
      cerr << "Error!  Bytes read = " << bytesRead
         << ", expected " << wordCount << " bytes." << endl;
   }

   for (unsigned int i=0; (i<wordCount) && (failCount<MAX_FAILS); i++)  {
      if (expect_buffer[i] != actual_buffer[i])  {
         cerr << "Error!  Verify data failure @ sector addr " 
            << showbase << hex << i << ".";
         cerr << "  Exp = " << expect_buffer[i] << ", actual = ";
         cerr << actual_buffer[i] << "." ;
         cerr << dec << endl;
         CSCDPIN96EEPROM::EEPROMState state = eeprom.readEEPROMState();
         if (state != CSCDPIN96EEPROM::readState)  {
            cerr << "And furthermore, the EEPROM state = " << state
                 << " !!! " << endl;
         }
         failCount++;
      }
   }

   if (failCount > 0)  {
      cerr << "Exiting now to allow board debug..." << endl;
      exit(1);
   }
}
static void load_eeprom(CSCDPIN96EEPROM &eeprom, int module, int slot)
{
   std::ifstream fin;
   unsigned int  wordsWritten;
   UINT32 address;
   UINT32 sectorSize;
   int  byte1, byte2;
   csc::UINT16  word;
   UINT32 byteCount;
   UINT32 wordCount;

   // EEPROM start/end addresses for IC firmware
   const UINT32 sectorSize32K = 32768;
   const UINT32 sectorSize4K = 4096;

   csc::UINT16  buffer[sectorSize32K];


   fin.open(filename.data(), std::ios::binary);
   if (!fin.is_open()) {
      cerr << "Couldn't open file " << filename << endl;
      return;
   }
   if (fin.good() == 0)  {
      cerr << "Can't open file " << filename << endl;
      return;
   }

#if defined(OUTPUT_TO_FILE)
   fout.open("eeprom_data.out", std::ios::binary);
   if (!fout.is_open()) {
      std::cerr << "Couldn't open file " << "eeprom_data.out" << endl;
      return;
   }
   if (fout.good() == 0)  {
      cerr << "Can't open file " << "eeprom_data.out" << endl;
      return;
   }
#endif

#if defined(OUTPUT_TO_FILE)
   sectorSize = sectorSize32K;
#else
   eeprom.resetEEPROM();
   CSCDPIN96EEPROM::EEPROMState state = eeprom.readEEPROMState();
   if (state != CSCDPIN96EEPROM::readState)  {
      cerr << "Couldn't reset EEPROM " << endl;
      return ;
   }

   eeprom.setEEPROMaddress(startAddress);
   sectorSize = eeprom.getEEPROMSectorSize();
   if ((sectorSize != sectorSize4K) && (sectorSize != sectorSize32K))  {
      cerr << "Error:  sector size != 4K nor 32K. " << endl;
      return ;
   }
#endif

   // Write 1 sector of data at a time to EEPROM.  For now, we will just
   // assume that all sectors are 32K, as documented in the DPIN96_DS.doc.
   // For firmware config data, this should be true; for cal data it
   // might not be.
   
   address = startAddress;
   byteCount = 0;
   wordCount = 0;
   while ( (fin.eof() == 0))  {
      // Read in up to 1 sector of data from the input file.
      // 'count' is the number of BYTES read from the file.
      if (fin.eof() == 0)  {
         byte1 = fin.get();
         if (byte1 != EOF)  {
            byteCount++;
         }
      }
      if (fin.eof() == 0)  {
         byte2 = fin.get();
         if (byte1 != EOF)  {
            byteCount++;
         }
         fin.sync();
      }

      if (byteCount > 0)  {
         // big endian or little endian?
         word = (byte2 << 8) | byte1;
         buffer[wordCount] = word;
         wordCount++;
      }

      if ((wordCount >= sectorSize) || ((fin.eof() && (wordCount>0))))  {
         // Write the buffer out to EEPROM.
#if defined(OUTPUT_TO_FILE)
         wordsWritten = fake_writeEEPROMSector(address, wordCount, buffer);
#else
         // Change writeEEPROMSector to writeEEPROMBlock, 12/2/04.  -- BJW
         wordsWritten = eeprom.writeEEPROMBlock(address, wordCount, buffer);
         verifySectorData(eeprom, address, wordCount, buffer);
#endif

         if ((wordCount >= sectorSize) && (wordsWritten != wordCount))  {
            cerr << "Warning:  wordsWritten = " << wordsWritten
                 << ", but wordCount = "  << wordCount << " ." << endl;
         }
         address += sectorSize;
         wordCount = 0;

         // This EEPROM has varying sector sizes, so after writing a sector,
         // check the size of the next one.
         eeprom.setEEPROMaddress(address);
         sectorSize = eeprom.getEEPROMSectorSize();
      }
      byteCount = 0;
   }

   eeprom.reconfigureFirmware();  //pEEPROM->reconfigureFirmware();

   fin.close();

#if defined(OUTPUT_TO_FILE)
   fout.close();
#endif
}


static void show_usage()
{

    cerr << "Usage: load_eeprom address filename [module slot]" << endl;
    cerr << "address             required for backward compatibility, its value is ignored and 0x10000 is always assumed" << endl;
    cerr << "filename            required concatenated images of IC+VMC+VMC FPGA (.rbf filename)" << endl;
    cerr << "module              0-3 (default = 0)" << endl;
    cerr << "slot                0-9 (default = 0)" << endl;
}

static void get_args(int argc, char *argv[])
{
    char *endptr;
    if (argc < 3)  {
        show_usage();
        exit(-1);
    }
    startAddress = strtol(argv[1], &endptr, 16 );
    if (endptr == argv[1])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
    // 2006-10-06:  always start at hex 10000.  Otherwise, it's just an
    // opportunity for operator error (typos).     BJW.
    startAddress = 0x10000;

    filename = argv[2];

    // Module and slot specification are optional,
    // but if present, both must be specified.
    if ((argc == 4) || (argc > 5))  {
        show_usage();
        exit(-1);
    }
    if (argc < 4) {
       g_module = 0;
       g_slot   = 0;
       return;
    }
    g_module = strtol(argv[3], &endptr, 16 );
    if (endptr == argv[3])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
    g_slot = strtol(argv[4], &endptr, 16 );
    if (endptr == argv[4])  {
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

        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        CSCOutputHandler *streamHandler = new CSCStreamHandler;

        msg->addHandler(streamHandler);

        try {
        get_args(argc, argv);

        // Which instrument (device) to test?  Loop through all boards
        // in the testhead, and test those which are Dpin96 type.

        CSCMessageDriverInterface *msgdvr = CSCMessageDriverInterface::getInstance();
        std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
        std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   iter;
        msgdvr->getTestHeadConfig( slotConfigMapVec );

        for ( iter = slotConfigMapVec.begin(); iter != slotConfigMapVec.end(); iter++ )  {
           if (iter->get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
              //amargary (3 June, 2008)
              unsigned int module = iter->get_m_module();
              unsigned int slot = iter->get_m_slot();
              if (module != g_module)  {
                 continue;
              }
              if (slot != g_slot)  {
                 continue;
              }
              //amargary (3 June, 2008)
              //Creation of CSCDPIN96CardImp is not required if we just
              //want to use an instance of CSCDPIN96EEPROM. We can create
              //it directly

              //pDPIN96 = new CSCDPIN96CardImp(iter->get_m_instInfoPtr(), module, slot, "");
              // pEEPROM = new CSCDPIN96EEPROM(pDPIN96);
              //pEEPROM = pDPIN96->getEeprom();
              
              //pEEPROM = new CSCDPIN96EEPROM(module, slot);
              CSCDPIN96EEPROM eeprom(module, slot);

              cout << "Running EEPROM loader for DPIN96 (mod,slot) ("
              << iter->get_m_module()
              << "," << iter->get_m_slot() << ")" << endl;

              load_eeprom(eeprom, module, slot);


#if defined(OUTPUT_TO_FILE)
             break;   // quit after 1 EEPROM
#endif
           }
        }

        filename.clear();

        system("date");
        }
        catch (CSCErrorException& e) {
           msg->output(csc::Error_T, e.getMessage().data());
        }

        return 0;
}
