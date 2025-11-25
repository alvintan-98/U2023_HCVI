// Copyright (C) Cohu 2020
//               All Rights Reserved

#include "HPRF_DI_ChkCBit.h"
#include "HPRF_DI_ChkIDRegistry.h"      // for localRegistry[]
#include "genericDlog.h"
#include "UDSDiagSupport.h"

//#include "FlashHeader.h"
//#include "StepBusIo.h"
//#include "LbSupport.h"

#include "dev/UTLSysSupport.h"
#include "vector"
#include "string"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "dev/DcvApiDiagSupport.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "UDSTask.h"

using namespace DCV;
using namespace std;
using namespace LTXC::DCVAPI;
using namespace LTXC;

namespace {

bool showFaultBit = false;
bool showPDCD = false;
bool showSPLD = false;
bool walking0s = false;
bool walking1s = false;
int CBitControl = 128;
int CBitWrite = 128;

    namespace ECBITS {  // ECBITS reg address
        enum { REV      = 0x0,
               BRD_CSR  = 0x1,
               GRP_ADDR = 0x4,
               GRP_CSR  = 0x5,
               CHIP0_HN = 0x8,
               CHIP0_LN = 0x9,
               CHIP1_HN = 0xA,
               CHIP1_LN = 0xB,
               CHIP0_RD = 0xC,
               CHIP1_RD = 0xD
        };
    }

    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    bool readPDCD(const int test, const std::string& comment,
        const int slot, Core::HWContext& hwc) {
        if(showPDCD == false) return true;
        bool status = true;
        
        Core::Register &reg(hwc.getRegister());
        using namespace LTXC::Core::TesterBus;
        static InstrumentTable &instrTable(InstrumentTable::getInstrumentTable());
        const Core::Instrument    *instr(instrTable.getInstrument(slot));

        reg.setRegisterBus(instr->getRegisterBusByName("CbitBus"));

        double testData = 0;

        for (int g=0; g < 16; ++g) {
            reg.write(ECBITS::GRP_ADDR, 0x10 | g);  //  Select group and set WE bit
            unsigned int rdat(reg.read(ECBITS::GRP_CSR));
            unsigned int rdat1 = (rdat & 0x01);  // Examine bit 0
            unsigned int rdat2 = (rdat & 0x04) >> 2;  // Examine bit 3
            testData = isSim() ? 1 : rdat1;
            status &= GenericDlog::DLog(test+2000+g*2, comment, testData, 1/*lower*/, 1/*upper*/, U_INT, "PDCD 1 for lower 8 chan of group # "+std::to_string(g), slot, g/*channel*/);
            testData = isSim() ? 1 : rdat2;
            status &= GenericDlog::DLog(test+2001+g*2, comment, testData, 1/*lower*/, 1/*upper*/, U_INT, "PDCD 2 for upper 8 chan of group # "+std::to_string(g), slot, g/*channel*/);
        }
        reg.setRegisterBus(instr->getRegisterBusByName("LbrdBus"));
        return status;
    }

    bool readSPLD(const int test, const std::string& comment,
        const int slot, Core::HWContext& hwc) {
        if(showSPLD == false) return true;
        bool status = true;
        
        Core::Register &reg(hwc.getRegister());
        using namespace LTXC::Core::TesterBus;
        static InstrumentTable &instrTable(InstrumentTable::getInstrumentTable());
        const Core::Instrument    *instr(instrTable.getInstrument(slot));

        reg.setRegisterBus(instr->getRegisterBusByName("CbitBus"));

        unsigned int rdat(reg.read(ECBITS::GRP_CSR));
        rdat = (rdat & 0x02)>>1;  // Examine bit 1
        double testData = isSim() ? 0 : rdat;
        status &= GenericDlog::DLog(test+3000, comment, testData, 0/*lower*/, 0/*upper*/, U_INT, "SPLD", slot, 0/*channel*/);
            
        reg.setRegisterBus(instr->getRegisterBusByName("LbrdBus"));
        return status;
    }

    //Expected Fault Usage: single integer indicates the channel group where a
    //fault is expected 999 means a fault is expected on all groups
    bool readFaultBits(const int test, const std::string& comment,
      const int slot, Core::HWContext& hwc, int expectFault = -16) {
        if(showFaultBit == false) return true;
        bool status = true;
        
        Core::Register &reg(hwc.getRegister());
        using namespace LTXC::Core::TesterBus;
        static InstrumentTable &instrTable(InstrumentTable::getInstrumentTable());
        const Core::Instrument    *instr(instrTable.getInstrument(slot));

        reg.setRegisterBus(instr->getRegisterBusByName("CbitBus"));

        double testData = 0;

        for (int g=0; g<(CBitControl/16); ++g) {
            //cout << "write(0x" << hex << ECBITS::GRP_ADDR <<  ", " << (0x10 | groupId) << dec << endl;
            reg.write(ECBITS::GRP_ADDR, 0x10 | g);  //  Select group and set WE bit
            unsigned int rdat(reg.read(ECBITS::GRP_CSR));
            //cout << "read(0x" << hex << ECBITS::GRP_CSR <<  " = 0x" << (rdat) << dec << endl;
            rdat = (rdat & 0x10) >> 4;  // Examine bit 4
            ostringstream buff;
            buff << "Fault bit for chan group # " << g;
            if((expectFault/16) == g || expectFault==999){//expect fault on a single group of on all groups
                testData = isSim() ? 0 : rdat;
                status &= GenericDlog::DLog(test+1000, comment, testData, 0/*lower*/, 0/*upper*/, U_INT, buff.str().c_str(), slot, g/*channel*/);
            }else{
                testData = isSim() ? 1 : rdat;
                status &= GenericDlog::DLog(test+1000, comment, testData, 1/*lower*/, 1/*upper*/, U_INT, buff.str().c_str(), slot, g/*channel*/);
            }
        }
        
        //Fault bit for group 15 expect to see a fault
        reg.write(ECBITS::GRP_ADDR, 0x10 | 15);  //  Select group and set WE bit
        unsigned int rdat(reg.read(ECBITS::GRP_CSR));
        //cout << "read(0x" << hex << ECBITS::GRP_CSR <<  " = 0x" << (rdat) << dec << endl;
        rdat = (rdat & 0x10) >> 4;  // Examine bit 4
        ostringstream buff;
        buff << "Fault bit for chan group # 15";
        testData = isSim() ? 0 : rdat;
        status &= GenericDlog::DLog(test+1000, comment, testData, 0/*lower*/, 0/*upper*/, U_INT, buff.str().c_str(), slot, 15/*channel*/);
        
        reg.setRegisterBus(instr->getRegisterBusByName("LbrdBus"));
        return status;
    }

    //opposite BitMask is a mask of the ECbits that are expected to have the
    //opposite limits from the other ECbits passed in
    bool readCBits(const int test, const std::string& comment, int limit,const int slot, CommonSys::LoadBoard::HwInterface& hwIf,
      Core::HWContext& hwc, Cosmos::BitMask opposite = ""+std::to_string(999)){
        bool status = true;
        // To read back, do:
        Cosmos::BitMask readbackState;
        Cosmos::BitMask CbitsToRead("0-"+std::to_string(CBitControl-1)+",254-255");
        opposite &= CbitsToRead;
        hwIf.cBitStatus(hwc, CbitsToRead, readbackState);
        // The Cbit state is in the readbackState BitMask.
        int lastLimit = limit;
        double testData = 0;
        for (int i(0); i<CBitControl; ++i){//128
            Cosmos::BitMask iter = ""+std::to_string(i);
            if(iter.hasIntersect(opposite)){
                int temp = limit;
                if(temp == 0) 
                    temp = 1;
                else 
                    temp = 0;
                    
                testData = isSim() ? temp : readbackState[i];
                status &= GenericDlog::DLog(test,comment,testData,static_cast<double>(temp),static_cast<double>(temp),U_INT,"",slot,i+1/*channel*/);
                
                if(i==127) 
                    lastLimit = temp;
            }else{
                testData = isSim() ? limit : readbackState[i];
                status &= GenericDlog::DLog(test,comment,testData,static_cast<double>(limit),static_cast<double>(limit),U_INT,"",slot,i+1/*channel*/);
            }
        }
        testData = isSim() ? limit : readbackState[254];
        status &= GenericDlog::DLog(test,comment,testData,static_cast<double>(lastLimit),static_cast<double>(lastLimit),U_INT,"",slot,255/*channel*/);
        testData = isSim() ? 1 : readbackState[255];
        status &= GenericDlog::DLog(test,comment,testData,static_cast<double>(1),static_cast<double>(1),U_INT,"",slot,256/*channel*/);
        return status;
    }

}


//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void HPRF_DI_ChkCBit::InitParams(const utl_IPinML& pins)
{
    DiagSupportAPI::AddCharParameter("Show Fault Bit","Show Fault Bit",showFaultBit);
    DiagSupportAPI::AddCharParameter("Show PDCD","Show PDCD",showPDCD);
    DiagSupportAPI::AddCharParameter("Show SPLD","Show SPLD",showSPLD);
    DiagSupportAPI::AddCharParameter("Run walking 0s test","Run walking 0s test",walking0s);
    DiagSupportAPI::AddCharParameter("Run walking 1s test","Run walking 1s test",walking1s);
    DiagSupportAPI::AddCharParameter("Number of ECbits to control","Number of ECbits to control",CBitControl);
    DiagSupportAPI::AddCharParameter("Number of ECbits to write to","Number of ECbits to write to",CBitWrite);
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void HPRF_DI_ChkCBit::TaskSetup(const utl_IPinML&)
{
}
//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus HPRF_DI_ChkCBit::Execute(const utl_IPinML& iPins)
{

    bool status = true;
    GenericDlog::useRegistry(HPRF_DI_ck_Registry);
    GenericDlog::DLogTestTitle(DiagSupportAPI::GetExternalName());
    
    UpdateCharParams(iPins);
    
    utl_IPinMLIter piter;
    int slot = 232;
    for (piter = iPins.Begin() ; !piter.End() ; piter++)
    {
       slot = (*piter).GetBoardSlot();
       break;
    }
   
    Core::Resource lbrdRsrc("LoadBoard");
    Core::Resource nullRsrc(Core::ResourceManager::Reference().getNullResource());
    if(lbrdRsrc == nullRsrc){
        GenericDlog::DLogFailMessage(slot, 0, 0, "LoadBoard not found", "");
        return DIAGSTATUS_FAIL;
    }
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Instrument &lbrdInst(lbrdRsrc.getFirstResourceItem().getInstrument());
    CommonSys::LoadBoard *lbrd(dynamic_cast<CommonSys::LoadBoard*>(&lbrdInst));
    if (lbrd) {
        CommonSys::LoadBoard::HwInterface &hwIf(lbrd->getHwInterface());
        Cosmos::BitMask  cBits_to_Control;
        Cosmos::BitMask  cBits_to_TurnOn;
        // set Cbits_to_control and cBits_to_TurnOn;
        status &= readSPLD(600, "Default", slot, hwc);
        status &= readPDCD(800, "Default", slot, hwc);
        
        cBits_to_Control = "0-"+std::to_string(CBitControl-1)+",254";
        
//set all odd CBits to closed, even CBits to open. expect all to read low(0)
        cBits_to_TurnOn = "1,3.."+std::to_string(CBitWrite-1);
        
//        std::cout <<"CbitMask: "<< cBits_to_TurnOn << std::endl;//debug test
        status &= readFaultBits(0, "Default", slot, hwc);
        hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
        // To read back, do:
        status &= readFaultBits(0, "Close(On) odd CBits", slot, hwc, 999);
        status &= readCBits(0,"Close(On) odd CBits",1,slot,hwIf,hwc);
        
        cBits_to_TurnOn = "";
//        std::cout <<"CbitMask: "<< cBits_to_TurnOn << std::endl;//debug test
        status &= readFaultBits(1, "Close(On) odd CBits", slot, hwc, 999);
        hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
        // To read back, do:
        status &= readFaultBits(1, "Open(Off) all CBits", slot, hwc);
        status &= readCBits(1,"Open(Off) all CBits",0,slot,hwIf,hwc);
        
//set all even CBits to closed, odd CBits to open. expect all to read low(0)
        cBits_to_TurnOn = "0,2.."+std::to_string(CBitWrite-2);
        
//        std::cout <<"CbitMask: "<< cBits_to_TurnOn << std::endl;//debug test
        status &= readFaultBits(2, "Open(Off) all CBits", slot, hwc);
        hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
        // To read back, do:
        status &= readFaultBits(2, "Close(On) even CBits", slot, hwc, 999);
        status &= readCBits(2,"Close(On) even CBits",1,slot,hwIf,hwc);
        
        cBits_to_TurnOn = "0-"+std::to_string(CBitWrite-1);
        
//        std::cout <<"CbitMask: "<< cBits_to_TurnOn << std::endl;//debug test
        status &= readFaultBits(3, "Close(On) even CBits", slot, hwc, 999);
        hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
        // To read back, do:
        status &= readFaultBits(3, "Close(On) all CBits", slot, hwc);
        status &= readCBits(3,"Close(On) all CBits",1,slot,hwIf,hwc);

        if(walking1s)
            for (int i=0; i<CBitWrite; ++i) {//walking 1s
                ostringstream buff;
                buff << i ;
                cBits_to_TurnOn = buff.str().c_str();
                std::cout <<"CbitMask: "<< cBits_to_TurnOn << std::endl;
//                status &= readFaultBits(400+i, "Walking Cbit One", slot, hwc);
                hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
                status &= readFaultBits(400+i, "Walking Cbit One", slot, hwc, i);
                Cosmos::BitMask cBits_grounded("");
                if(i%2==0){//then i and i+1 should be grounded (1)
                    cBits_grounded = std::to_string(i)+","+std::to_string(i+1);
                }else{//i and i -1 should be grounded (1)
                    cBits_grounded = std::to_string(i-1)+","+std::to_string(i);
                }
                status &= readCBits(400+i,"Walking Cbit One",0,slot,hwIf,hwc,cBits_grounded);
            }

        if(walking0s)
            for (int i=0; i<CBitWrite; ++i) {//walink 0s
                ostringstream buff;
                for (int j(0); j<CBitWrite; ++j)
                    if (i != j){
                        buff << j;
                        if(j!=(CBitWrite-1) && !(j==(CBitWrite-2) && i==(CBitWrite-1))) buff<<",";
                    }
                cBits_to_TurnOn = buff.str().c_str();
                std::cout <<"CbitMask: "<< cBits_to_TurnOn << std::endl;
//                status &= readFaultBits(40+i, "Walking Cbit Zero", slot, hwc);
                hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
                status &= readFaultBits(40+i, "Walking Cbit Zero", slot, hwc, i);
                status &= readCBits(40+i,"Walking Cbit Zero",1,slot,hwIf,hwc);//all CBits should be grounded
            }
        
        //Open Cbits
        cBits_to_TurnOn = "";
        hwIf.cBitControl(hwc, cBits_to_Control, cBits_to_TurnOn);
    }

//    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
    return status ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void HPRF_DI_ChkCBit::TaskCleanup(const utl_IPinML& iPins)
{
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void HPRF_DI_ChkCBit::UpdateCharParams(const utl_IPinML& iPins)
{
    DiagSupportAPI::GetCharParameter("Show Fault Bit",showFaultBit);
    DiagSupportAPI::GetCharParameter("Show PDCD",showPDCD);
    DiagSupportAPI::GetCharParameter("Show SPLD",showSPLD);
    DiagSupportAPI::GetCharParameter("Run walking 0s test",walking0s);
    DiagSupportAPI::GetCharParameter("Run walking 1s test",walking1s);
    DiagSupportAPI::GetCharParameter("Number of ECbits to control",CBitControl);
    DiagSupportAPI::GetCharParameter("Number of ECbits to write to",CBitWrite);
}






