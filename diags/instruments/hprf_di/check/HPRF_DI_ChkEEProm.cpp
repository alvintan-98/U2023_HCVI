// Copyright (C) Cohu 2020
//               All Rights Reserved

#include "HPRF_DI_ChkEEProm.h"
#include "HPRF_DI_ChkIDRegistry.h"      // for localRegistry[]
#include "genericDlog.h"
#include "UDSDiagSupport.h"

//#include "FlashHeader.h"
//#include "StepBusIo.h"
//#include "LbSupport.h"


#include "dev/UTLSysSupport.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "dev/DcvApiDiagSupport.h"
#include "instrument_generic/capconnect/EepromCap.h"

using namespace DCV;
using namespace std;
using namespace LTXC::DCVAPI;
using namespace LTXC;

namespace
{
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
}

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void HPRF_DI_ChkEEProm::InitParams(const utl_IPinML& pins)
{
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void HPRF_DI_ChkEEProm::TaskSetup(const utl_IPinML&)
{
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus HPRF_DI_ChkEEProm::Execute(const utl_IPinML& iPins)
{

   GenericDlog::useRegistry(HPRF_DI_ck_Registry);
   GenericDlog::DLogTestTitle(DiagSupportAPI::GetExternalName());

   utl_IPinMLIter piter;
   int slot = 232;
   for (piter = iPins.Begin() ; !piter.End() ; piter++)
   {
       slot = (*piter).GetBoardSlot();
   }
   
    Core::Resource  lbrdRsrc("LoadBoard");
    Core::Resource nullRsrc(Core::ResourceManager::Reference().getNullResource());
    if(lbrdRsrc == nullRsrc){
        GenericDlog::DLogFailMessage(slot, 0, 0, "LoadBoard not found", "");
        return DIAGSTATUS_FAIL;
    }
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Instrument &lbrdInst(lbrdRsrc.getFirstResourceItem().getInstrument());
    const Core::Instrument::EepromList &eeList(lbrdInst.getEeproms());
    const int numEeproms = 50;
    bool testStatus = true;
    int expectedEeproms = 9;
    const unsigned char reference[numEeproms] = {2,3,5,7,11,13,17,19,23,29,31,37,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,181,191,193,197,199,211,223,227,229,233,239,241};
    unsigned char data[numEeproms];
    int referenceNum = 0;
    bool misMatch = false;
    
    //For EEProm 1-8 read data from location 0 //first 8 prime numbers
    for(unsigned int itr(0); (itr < eeList.size()) && (referenceNum < numEeproms); ++itr){
        std::string eeprom = eeList[itr]->getName();
        if(eeprom.find("Scratch") != std::string::npos) {
            Core::Eeprom *eepToTest(eeList[itr]); // This is a scratch eeprom you can write / read it.  It typically has 256 bytes available.
            eepToTest->read(hwc,0,(&data[0]+referenceNum),1);
            double testData = (isSim()?reference[referenceNum]:data[referenceNum]);
            GenericDlog::DLog(100+itr,"Read " + eeprom + " data expecting " + std::to_string(reference[referenceNum]),testData,static_cast<double>(0),static_cast<double>(255),U_INT,"",slot,0/*channel*/);
            if(reference[referenceNum] != data[referenceNum])misMatch = true;            
            ++referenceNum;
        }
    }
    
    referenceNum = isSim() ? expectedEeproms : referenceNum;
    misMatch = isSim() ? false : misMatch;
    GenericDlog::DLog(1,"Check that all EEPROMs are being read ",static_cast<double>(referenceNum),static_cast<double>(expectedEeproms),static_cast<double>(expectedEeproms),U_INT,"",slot,0/*channel*/);
        
    if(misMatch){
        referenceNum = 0;
        //If the data does not match predescribed data
        //then write predescribed data to non-matching device(s)
        for(unsigned int itr(0); (itr < eeList.size()) && (referenceNum < numEeproms); ++itr)
            if(eeList[itr]->getName().find("Scratch") != std::string::npos) {
                Core::Eeprom *eepToTest(eeList[itr]); // This is a scratch eeprom you can write / read it.  It typically has 256 bytes available.
                if(reference[referenceNum] != data[referenceNum]){
                    eepToTest->write(hwc,0,(&reference[0]+referenceNum),1);
                }
                ++referenceNum;
            }
        
        referenceNum = 0;
        //re-run loop, if any devices do not match, log failure.
        for(unsigned int itr(0); (itr < eeList.size()) && (referenceNum < numEeproms); ++itr){
            std::string eeprom = eeList[itr]->getName();
            if(eeprom.find("Scratch") != std::string::npos) {
                Core::Eeprom *eepToTest(eeList[itr]); // This is a scratch eeprom you can write / read it.  It typically has 256 bytes available.
                eepToTest->read(hwc,0,(&data[0]+referenceNum),1);
                testStatus &= GenericDlog::DLog(200+itr,"Re-read " + eeprom + " data",static_cast<double>(data[referenceNum]),static_cast<double>(reference[referenceNum]),static_cast<double>(reference[referenceNum]),U_INT,"",slot,0/*channel*/);                
                ++referenceNum;
            }
        }
    }

    return testStatus ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void HPRF_DI_ChkEEProm::TaskCleanup(const utl_IPinML& iPins)
{
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void HPRF_DI_ChkEEProm::UpdateCharParams(const utl_IPinML& iPins)
{
}






