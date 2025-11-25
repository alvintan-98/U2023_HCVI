//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 10/12/05 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: vcalload.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Oct, 12, 2005
//
//   Author:        Hanna Cai/Jim Atkinson
//
//   Description:   Modified UT_VernierCalLoadUnload.cpp  which loads a 
//                  vernier cal file and writes the content into the EEPROM
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   10/12/05 1.0	        hcai	 Created (UT_VernierCalLoadUnload.cpp)
//   11/20/05 1.0	        jatkinso Created (vcalload.cpp)
//
//=============================================================================

#include <memory>       //for unique_ptr
#include <iostream>
#include <string>
#include "Dpin96VernierCalibrationEEPROMIO.h"
#include "Dpin96VernierCalibrationFileIO.h"
#include "testerbus/manager/TesterBusIf.h"

static const int pass = 0;
static const int fail = 1;

static const std::string _VernierCalFilePath = "./";

using namespace std;

int main(int argc, char** argv)
{
    int status = pass;
    char **p = argv;
    //assuming we are dealing with the first slot.
    unsigned long module = 0;
    unsigned long slot = 0;
    string Diamond_ENV = getenv("DMD");
    string s1;
    string s2 = "load";
    string sSlot;
    string sMod;

	m_dlog->DLogTestMessage(0, "THIS TOOL IS ABSOLETE - USE NEW VERNIER CAL TO CALIBRATE BOARD" );
	return fail ;
    // string VernierCalFilePath = Diamond_ENV + _VernierCalFilePath;
    string VernierCalFilePath = _VernierCalFilePath;
    unique_ptr<Dpin96VernierCalibrationFileIO> pFileIO(new Dpin96VernierCalibrationFileIO());
    unique_ptr<Dpin96VernierCalibrationEEPROMIO> pEEPROM(new Dpin96VernierCalibrationEEPROMIO());
    pFileIO->setCalFilePath(VernierCalFilePath);
    Dpin96VernierCalData calData_from_file;
    Dpin96VernierCalData calData_from_EEPROM;

    // usage: vcal_load <mod> <slot>
    // usage: vcal_load 
    //  then you'll be prompted for slot
    // usage: vcal_load <dump>
    //  then you'll be prompted for slot

    if (argc > 1) {
	    if (strcmp(argv[1],"-?")==0 || strcmp(argv[1],"-help")==0 || strcmp(argv[1],"--help")==0) {
		    cout << "Usage :  " << argv[0] << " or " << endl ;
		    cout << argv[0] << " dump" << endl ;
		    cout << argv[0] << " m s (where m and s are module/slot numbers" << endl ;
		    cout << "xml file assumed to be in current directory or $DMD/cal/`hostname`" << endl ;
		    cout << "and it's name should be Dpin96VerCal_S_s.xml where s is absolute slot" << endl ;
		    return status ;
	    }
    }
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    if (argc > 0){
        while(*++p != NULL){
            if (strcmp(*p,"dump") == 0){
                s2 = *p;
            }else{
                if ( argc == 3 ) {
			sMod = *p;
			module = atoi(sMod.c_str()); 
			sSlot = *++p;
			slot = atoi(sSlot.c_str());
			slot = translator.physicalCageSlot2systemSlot(module, slot);
			cout << "Loading Vernier Calibration Data for: Slot " << slot
			     << endl;
			s2 = ""; // turn off prompt
		}                
            }
        }
    }


    // if prompted for slot
    if ((s2 == "dump") || (s2 == "load")){
        do {
            cout << "Enter which DPIN96 Slot(0-9) you want to " << s2
                << " Vernier Calibration Data: ";
            getline(cin, s1);
            slot = atoi(s1.c_str());
            cout << "You entered " << slot << endl;
        } while ((slot > 9) || (slot < 0));

        slot = translator.physicalCageSlot2systemSlot(module, slot);
        // if dump do it
        if (s2 == "dump"){
            pEEPROM->load(slot, calData_from_EEPROM);
            calData_from_EEPROM.display();
            return status;
        }
    }

    cout << "Accessing slot: " << slot << endl;

    //using the FILEIO object to load the data from file to the data 
    //structure
    m_dlog->DLogTestMessage(0, "Loading data from file..." );
    pFileIO->load(slot, calData_from_file);
    //print out the content of this data object
    // cout << "Data read from cal file:" << endl;
    //calData_from_file.display();
    //write the calibration data into the EEPROM
    m_dlog->DLogTestMessage(0, "writing data to the EEPROM..." );
    pEEPROM->unload(slot, calData_from_file);
    //read it back from the EEPROM
    m_dlog->DLogTestMessage(0, "Reading data back from the EEPROM..." );
    pEEPROM->load(slot, calData_from_EEPROM);
    m_dlog->DLogTestMessage(0, "Data read from EEPROM" );
    //calData_from_EEPROM.display();
    //check to see if the data structure contains the same data
    if (calData_from_EEPROM == calData_from_file){
        status = pass;
        m_dlog->DLogTestMessage(0, "Vernier Calibration Load PASSED!" );
    }else{
        status = fail;
        m_dlog->DLogTestMessage(0, "Vernier Calibration Load FAILED!" );
    }
    return status;
}
