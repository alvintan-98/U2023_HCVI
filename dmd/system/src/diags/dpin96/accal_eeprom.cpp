/*****************************************************************
 * Module:  accal_eeprom.cpp
 *
 * Author:  Mark Dahl
 *          Copyright 2008, LTX-Credence
 *
 * Purpose: This module contains the implementation code for a
 *          command line program used to load the ID prom data
 *          for Diamond load boards.  
 *
 * Notes:   Developed from an original work by Jim Atkinson
 *          dated 8/20/2004.  His original accal_eeprom
 *          program was completely re-structured to eliminate
 *          duplication of code here and in the loadboard support
 *          code found in src/diag/common/LoadBoardAccalEeprom.cpp
 *          New functionality was added to support ID prom
 *          storage of the slot cal loadboard path delay delta
 *          values based on values read from an XML file. 
 *
 *****************************************************************/

#include <unistd.h>
#include <ctype.h>
#include <iostream>
#include <string>
#include <stdio.h>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <math.h>

#include "DIBURegDef.h"
#include "DIBUType.h"
#include "DIBUCardImp.h"
#include "Util.h"
#include "accal_eeprom.h"
#include "UtilImpl.h"
#include "CSCCalException.h"
#include "CSCTstExecException.h"

#include "TimingCalLoadboardFileReader.h"


using namespace std;
using namespace CSC::Services::Dibu;
using namespace CSC::Services;
using namespace CSC::DMD::CalManager;

float const MAX_PATH_DELTA = 1.0e-9;

void show_usage()
{
   cerr << endl << "Usage:  accal_eeprom  p/n s/n Rev" << endl;
   cerr << "        Example 1: accal_eeprom 671749801 621001 A " << endl;
   cerr << "        This will initialize accal3 eeprom to p/n 671-7498-01 s/n 621001 Rev A" << endl << endl;
   cerr << "        accal_eeprom -file filename s/n" << endl;
   cerr << "        Example 2: accal_eeprom -file 671974400.xml 1234546" << endl;
   cerr << "        This will initialize accal4 eeprom with the loadboard XML file and s/n 123456" << endl << endl;;
}


int main(int argc, char** argv)
{
   AccalEeprom bd;
   bd.accal_eeprom(argc, argv);
}


AccalEeprom::AccalEeprom() : LoadBoardAccalEeprom() { }

AccalEeprom::~AccalEeprom() { }


void
AccalEeprom::accal_eeprom(int argc, char** argv)
{
   string s;

   if(argc == 4) {

      if (isAccalLdbd()) {
          cout << "Accal Board is already initialized."
               << " Are you sure you want to re-initialize it? y/[n]";
          cin >> s;
          if ((s == "y") || (s == "Y")) {  // if yes continue else exit
             m_dlog->DLogTestMessage(0, endl << "... initializing." );
          }
          else { 
              m_dlog->DLogTestMessage(0, "Exiting without initializing." );
              return;
          }
      } 
      if(strcmp(argv[1], "-file") == 0) {
         loadFromXmlFile(argv[2], argv[3]);
         displayEeprom();
      }
      else {
         loadFromCommandLine(argv[1], argv[2], argv[3]);
         displayEeprom();
      }
   }
   else if (argc == 1) {   
      show_usage();
      if (isAccalLdbd()) {
          whatAccalLdbd();
          displayEeprom();
      }
   }
   else {
       m_dlog->DLogTestMessage(0, "**ERROR ** Exiting without initializing." );
       show_usage();
   }
}



void
AccalEeprom::displayEeprom()
{
   LdbdEeprom rb_ldbd_eeprom;

   ostringstream ostr;
   string str;
   string date_str;

   read_Accal_Eeprom(PnSn, rb_ldbd_eeprom);
   read_Accal_Eeprom(RevDate, rb_ldbd_eeprom);

   getCalDate(rb_ldbd_eeprom.calDate, date_str);
   cout << "Eeprom Date = " << date_str << endl;
   cout << "Eeprom Revision = " << rb_ldbd_eeprom.revision << endl;

   ostr << rb_ldbd_eeprom.partNumber; // convert to char stream
   str = ostr.str();                  // covert to string
   ostr.str("");                      // clear

   if (str.size() != 9) {
       m_dlog->DLogTestMessage(0, "part number needs to be 9 numbers" );
   }
   else {
       str.insert(3, "-"); 
       str.insert(8, "-"); 
   }

   cout << "Part number = " << str << endl;
   cout << "Serial number = " << dec << rb_ldbd_eeprom.serialNumber << endl;
   cout << "Board Rev = " << char(rb_ldbd_eeprom.brdRev) << endl;

   if(rb_ldbd_eeprom.revision == AcCal4Rev) {
      read_Accal_Eeprom(PathDeltas, rb_ldbd_eeprom);
      for(int module = 0; module < MaxModules; module++) {
         for(int slot = 0; slot < MaxSlots; slot++) {
             cout << "Module " << module << ", Slot " << slot << " path delta = "
             << rb_ldbd_eeprom.pathDelayDelta[module][slot] * 1e+12 << " ps" << endl;
         }
      }
   }
}


bool
AccalEeprom::isAccalLdbd()
{
   LdbdEeprom ldbd_eeprom;

   read_Accal_Eeprom(AccalEeprom::RevDate, ldbd_eeprom);
   if (ldbd_eeprom.revision == AcCal3Rev || ldbd_eeprom.revision == AcCal4Rev) {
       return true;
   }
   else {
       return false;
   }
}


AccalEeprom::AccalType
AccalEeprom::whatAccalLdbd()
{
   LdbdEeprom ldbd_eeprom;
   AccalType type;

   read_Accal_Eeprom(PnSn, ldbd_eeprom);

   switch (ldbd_eeprom.partNumber) {

       case Accal3PnNative:
           type = Native;
           m_dlog->DLogTestMessage(0, "Calibration board: Accal3 : Native" );
           break;

       case Accal3PnFT:
           type = FT;
           m_dlog->DLogTestMessage(0, "Calibration board: Accal3 : FT" );
           break;

       case Accal3PnProbe:
           type = Probe;
           m_dlog->DLogTestMessage(0, "Calibration board: Accal3 : Probe" );
           break;

       case Accal3PnD40:
           type = D40;
           m_dlog->DLogTestMessage(0, "Calibration board: Accal3 : D40" );
           break;

       case Accal3PnDash20:
	   type = Dash20;
	   m_dlog->DLogTestMessage(0, "Calibration board: Accal3 : Dash20" );
	   break;

      case Accal4PnD10FT00:
      case Accal4PnD10FT01:
           type = FT;
           m_dlog->DLogTestMessage(0, "Calibration board: Timing Cal (Accal4) : FT" );
           break;

      case Accal4PnD10Native:
           type = Native;
           m_dlog->DLogTestMessage(0, "Calibration board: Timing Cal (Accal4) : Native" );
           break;

      case Accal4PnD10WS:
           type = Probe;
           m_dlog->DLogTestMessage(0, "Calibration board: Timing Cal (Accal4) : Probe" );
           break;

      case Accal4PnD40FT:
           type = FT;
           m_dlog->DLogTestMessage(0, "Calibration board: Timing Cal (Accal4) : FT" );
           break;

       default:
           m_dlog->DLogTestMessage(0, "Calibration board: UNKNOWN" );
       break;
   }

   return type;
}


void
AccalEeprom::loadFromCommandLine(char *partNumber, char *serialNumber, char *revision)
{
   char *endptr;
   time_t timeStamp;
   LdbdEeprom ldbd_eeprom;

   // prepare ID prom data
   ldbd_eeprom.partNumber = strtol(partNumber, &endptr, 10);
   ldbd_eeprom.serialNumber = strtol(serialNumber, &endptr, 10);
   ldbd_eeprom.brdRev = revision[0];
   ldbd_eeprom.revision = AcCal3Rev; 
   time(&timeStamp);
   ldbd_eeprom.calDate = timeStamp;

   // write the ID prom data structure into the eeprom
   write_Accal_Eeprom(PnSn, ldbd_eeprom);
   write_Accal_Eeprom(RevDate, ldbd_eeprom);
}


void
AccalEeprom::loadFromXmlFile(char *filename, char *serialNumber)
{
   char *endptr;
   time_t timeStamp;
   string partNumber;
   string revision;
   stringstream ostrStrem;
   LdbdEeprom ldbd_eeprom;
   stringstream errorMsg;

   // use path defined in environment if present otherwise use filename
   // as provided if file exists and finally look in $DMD/sys directory
   char* pEnv = getenv("DMD_TIMING_CAL_LOADBOARD_DIR");

   if (0 != pEnv) {
      ostrStrem << pEnv << "/" << filename;
   }
   else if (access(filename, R_OK) == 0 ) {
      ostrStrem << filename;
   }
   else {
      ostrStrem << getenv("DMD") << "/sys/" << filename;
   }

   try {

      TimingCalLoadboardFileReader xmlReader(ostrStrem.str());

      // prepare the ID prom data
      xmlReader.readDeltaFile();
      xmlReader.getPartNumber(partNumber);
      ldbd_eeprom.partNumber = strtol(partNumber.c_str(), &endptr, 10);
      xmlReader.getBoardRevision(revision);
      ldbd_eeprom.brdRev = revision[0];
      ldbd_eeprom.serialNumber = strtol(serialNumber, &endptr, 10);
      ldbd_eeprom.revision = AcCal4Rev; 
      time(&timeStamp);
      ldbd_eeprom.calDate = timeStamp;

      // get path delta value for each slot & check if in bounds     
      for(int module = 0; module < MaxModules; module++) {
         for(int slot = 0; slot < MaxSlots; slot++) {
            ldbd_eeprom.pathDelayDelta[module][slot] =
            xmlReader.getDeltaValue(module, slot);
            if(fabs(ldbd_eeprom.pathDelayDelta[module][slot]) > MAX_PATH_DELTA) {
                errorMsg << "Path delta for module[" << module << "] slot[" << slot << "] exceeds " << MAX_PATH_DELTA * 1.0e+9 << " ns" << endl;
                  CSCErrorException e (errorMsg.str());
                  throw e;
            }
         }
      }
   }
   catch (CSCErrorException  &e) {
      cerr << endl << e.getMessage().c_str() << endl;
      exit(-1);
   }
   catch (exception  &e) {
      cerr << e.what() << endl;
      exit(-1);
   }

   // write the ID prom data structure into the eeprom
   write_Accal_Eeprom(PnSn, ldbd_eeprom);
   write_Accal_Eeprom(RevDate, ldbd_eeprom);
   write_Accal_Eeprom(PathDeltas, ldbd_eeprom);
}
