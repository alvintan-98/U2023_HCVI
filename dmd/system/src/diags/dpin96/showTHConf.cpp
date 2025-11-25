//************************************************************************************
//
//   $Workfile: showTHConfig.cpp $
//
//------------------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc. , 2003
//   
//   Version: 1.0
//
//   Date: Dec. 12, 2003
//
//   Author: LXiang
//
//   Description: This file generates a singleton class object
//   CSCMessageDriverInterface which enumerate the instruments in the testhead and
//   populate the CSCTHConfig map accordingly. The testhead configuration is
//   stored inside file "tree_db.cpp" in the format required by the SPE  controller.
//
//------------------------------------------------------------------------------------

#include <iostream>
#include <fstream>
#include "CSCMessageDriverInterface.h"

using namespace std;

int main()
{
    int status = 0;     // status 0 is OK , otherwise wrong

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    if( pTHConfig == 0 ){
        return (++status);
    }

    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    if( slotConfigMaps.empty() ){
        m_dlog->DLogTestMessage(0, "TH config empty" );
        return (++status);
    }

    unsigned int size = slotConfigMaps.size();
    cout << "Size of slotConfigMaps is " << size << endl;

    unsigned int slot, vendorID, deviceID;
    csc::teInstrumentType instrumentType;
    string str_instrType;
    bool active;
    string cardNum;
    ofstream fout;

    fout.open("tree_db.cpp");
    if (!fout.is_open()) {
       cerr << "Couldn't open file tree_db.cpp" << endl;
       return (++status);
    }

    fout << "wxString TesterDefinition[] = {" << endl;
    // tree_db.cpp is in the following format:
    // Level_in_Hierachy  Node_Name(Board_Name)  Module_Type  Part_Number

    // Level 0: tester
    fout << "wxT(\"0 Diamond_Tester System Test_Head\")" << endl;

    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        slot    = itr->second.get_m_slot();
        vendorID = itr->second.get_m_vendorID();
        deviceID = itr->second.get_m_deviceID();
        instrumentType = itr->second.get_m_instrumentType();
        active = itr->second.get_m_active();
        cardNum = itr->second.get_m_cardNum();

        // Level 1: instrument type 
        // Question: Where does slot fit in?
        switch (instrumentType) {
           case csc::keInstrumentType_DPS16: str_instrType = "DPS16"; break;
           case csc::keInstrumentType_DcCard: str_instrType = "DcCard"; break;
           case csc::keInstrumentType_ScanClockCard: str_instrType = "ScanClockCard"; break;
           case csc::keInstrumentType_DPin96: str_instrType = "DPin96"; break;
           case csc::keInstrumentType_ScanDataCard: str_instrType = "ScanDataCard"; break;
           default: 
             cerr << "Invalid instrument type." << endl;
             break;
        }
        fout << ",wxT(\"1 " << str_instrType << " FRU " << cardNum << "\")" << endl;

#if 0
        cout << slot << "\t" << vendorID << "\t" << deviceID 
             << "\t\t" << instrumentType << "\t" << active << "\t" << cardNum <<endl ;
#endif

    }

    fout << "};" << endl;
    fout << "#define TESTER_DB_NUMBER " << size << endl;
    
    fout.close();

    return status;
}
