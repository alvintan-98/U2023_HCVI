/**********************************************************************
 * Module:  dump_eeprom.cpp                                              
 *                                                                    
 * Author:  Ben White
 *          Copyright 2004, Credence Systems Corporation              
 *                                                                    
 * Purpose: EEPROM dump/display application for DPIN96 firmware code.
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
#include "DPIN96CardImp.h"

#if 1
#include "CSCTracer.h"
CSCTracer ld_eep("ld_eep");
#endif

using namespace std;
using namespace csc;

CSCDPIN96CardImp *pDPIN96;
CSCDPIN96EEPROM  *pEEPROM;
std::ofstream fout;
UINT32 startAddress;
UINT32 length;
static UINT32 g_module;
static UINT32 g_slot;
static bool b_read ;
static bool doFile ;

static void dump_eeprom(int module, int slot);

#define INPUT_FROM_FILE  1
#undef INPUT_FROM_FILE


void show_usage()
{
    cerr << "Usage:  dump_eeprom  address length module slot " << endl;
    cerr << "        addr & len must be hexadecimal numbers with optional 0x prefix." << endl;
    cerr << "        If -f is first arg and second arg is either r or w and these are followed by the above args" << endl;
    cerr << "        this utility will either read or write, respectively, /tmp/eeprom_cal_content" << endl;
}

void get_args(int argc, char *argv[])
{
    char *endptr;
	 int base = 0 ;
    if (!( (argc == 5) || (argc==7) ) )  {
        show_usage();
        exit(-1);
    }
	 if ( argc==7 ) {
		doFile = true ;
		base = 2 ;
	 	if ( strcmp(argv[1], "-f")) {
        		show_usage();
        		exit(-1);
	   }
		if ( !strcmp(argv[2],"r") ) b_read = true;
		else if ( !strcmp(argv[2],"w") ) b_read = false ;
		     else{
        		show_usage();
        		exit(-1);
			  }
	 }
	 else doFile = false ;
    startAddress = strtol(argv[base+1], &endptr, 16 );
    if (endptr == argv[base+1])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
    length = strtol(argv[base+2], &endptr, 16 );
    if (endptr == argv[base+2])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
    g_module = strtol(argv[base+3], &endptr, 16 );
    if (endptr == argv[base+3])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
    g_slot = strtol(argv[base+4], &endptr, 16 );
    if (endptr == argv[base+4])  {
        // conversion failed
        show_usage();
        exit(-1);
    }
}

static char fname[] = "/tmp/eeprom_cal_contents.dat" ;
static void process_file()
{
	unsigned char buf[4*NVM_CAL_SIZE] ;
	FILE* fp;
	int items = 0 ;
	unsigned int cnt ;
	unsigned int amount = sizeof(buf)/2 ;
	if ( b_read ) fp = fopen(fname, "rb");
	else fp = fopen(fname,"wb");
	if ( fp==NULL) exit(-1);
	if ( b_read ) {
		items = fread((void*)buf, sizeof(buf),1,fp);
		if ( items == 0 ) { cout << "could not read " << fname << endl ; exit(-1);}
		cnt = pEEPROM->writeEEPROMBlock( EEPROM_START_MIRROR_ADDR, amount , (csc::UINT16 *)buf);
		assert ( cnt >= amount ) ;
	}
	else{
		cnt = pEEPROM->readEEPROMBlock( EEPROM_START_MIRROR_ADDR, amount, (csc::UINT16 *)&buf);
		assert ( cnt >= amount ) ;
		items = fwrite((void*)buf, sizeof(buf),1,fp);
		if ( items == 0 ) { cout << "could not write " << fname << endl ; exit(-1);}
	}
	fclose(fp);
}

int main(int argc, char *argv[])
{

        unsigned int module, slot ;
		  
		  get_args(argc, argv);
        CSCMessageDriverInterface *msgdvr = CSCMessageDriverInterface::getInstance();
        std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
        std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   iter;
        msgdvr->getTestHeadConfig( slotConfigMapVec );
        // Which instrument (device) to test?  Loop through all boards
        // in the testhead, and test those which are Dpin96 type.
        for ( iter = slotConfigMapVec.begin(); iter != slotConfigMapVec.end(); iter++ )  {
           if (iter->get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
              module = iter->get_m_module();
              slot = iter->get_m_slot();
              if (module != g_module)   continue; 
              if (slot != g_slot)  continue; 
              pDPIN96 = new CSCDPIN96CardImp(iter->get_m_instInfoPtr(), module, slot, "");
              pEEPROM = pDPIN96->getEeprom();
              if ( doFile ) process_file();
				  else dump_eeprom(module, slot);
              break; 
           }
        }
        return 0;
}


// This allows writing to file for debugging purposes.
int fake_writeEEPROMSector(UINT32 address, UINT32 count, csc::UINT16 *data)
{
    cout << "Debug:  writing " << count << " words of data at address "
       << address << "." << endl;
    for (unsigned int i=0; i<count; i++)  {
       //fout << (unsigned short) data[i] ;
       fout.put(data[i] & 0x00FF);
       fout.put((data[i] >> 8) & 0x00FF);
    }

   return(0);

}

static void dump_eeprom(int module, int slot)
{
   std::ifstream fin;
   UINT32 address;
   UINT32 sectorSize;
   int  byte1, byte2;
   csc::UINT16  word;
   UINT32 byteCount;
   UINT32 wordCount;
   UINT32 errorStatus = 0;

   // EEPROM start/end addresses for IC firmware
   const UINT32 endAddress    = startAddress + length;
   const UINT32 sectorSize4K = 4096;
   const UINT32 sectorSize32K = 32768;


#if defined(INPUT_FROM_FILE)
   fin.open("eeprom_data.bin", std::ios::binary);
   if (!fin.is_open()) {
      std::cerr << "Couldn't open file " << "eeprom_data.bin" << endl;
      return;
   }
   if (fin.good() == 0)  {
      cerr << "Can't open file " << "eeprom_data.bin" << endl;
      return;
   }
#endif


#if defined(INPUT_FROM_FILE)
   sectorSize = sectorSize32K;
#else
   pEEPROM->resetEEPROM();
   CSCDPIN96EEPROM::EEPROMState state = pEEPROM->readEEPROMState();
   if (state != CSCDPIN96EEPROM::readState)  {
      cerr << "Couldn't reset EEPROM " << endl;
      return ;
   }

   pEEPROM->setEEPROMaddress(startAddress);
   sectorSize = pEEPROM->getEEPROMSectorSize();
   if ((sectorSize != sectorSize32K) && (sectorSize != sectorSize4K))  {
      cerr << "Warning:  sector size != 32K nor 4K. " << endl;
      return ;
   }
#endif

   // Read 1 word of data at a time from EEPROM.  For now, we will just
   // assume that all sectors are 32K, as documented in the DPIN96_DS.doc.
   // For firmware config data, this should be true; for cal data it
   // might not be.
   
   cout << hex ;
   address = startAddress;
   byteCount = 0;
   wordCount = 0;
   cout << setfill('0') ;
   cout << setw(7) << address << " ";
   while ((address < endAddress) && (errorStatus == 0))  {

#if defined(INPUT_FROM_FILE)
      byte1 = fin.get();
      byte2 = fin.get();
      word  = (byte1 & 0x00FF) | ((byte2 & 0x00FF) << 8);
      if (fin.eof() != 0)  {
         break;
      }
#else
      word  = pEEPROM->readEEPROMData(address);
#endif
      byte1 = word & 0x00FF;
      byte2 = (word > 8) & 0x00FF;
      wordCount++;
      address++;

      cout << setw(4) << word << " " ;
      if (((wordCount % 8) == 0) && (wordCount != 0))  {
         cout << endl;
         cout << setw(7) << address << " ";
      }


   }

#if defined(INPUT_FROM_FILE)
   fin.close();
#endif
}


