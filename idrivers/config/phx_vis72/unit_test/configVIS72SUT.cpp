/***************************************************************************
 *  Description: Unit test for the VIS72CalData class
 *  Created: 2013-12-04 ADo
 *
 ***************************************************************************/

#include "dev/unit_test/UTL_UnitTestSutMacros.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "boost/lexical_cast.hpp"
#include "VIS72CalData.h"
#include "VIS72CalRelay.h"
#include "vis72.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace VIS72::CAL;

// TODO: This is an example needs to be modified to test VIS72

namespace 
{
    int slot(3);
    int channel(1);
    Core::Instrument *instr(0);

    bool isDebug() 
    {
        static bool debug = !!::getenv("VIS72_DEBUG");
        return true; //debug;
    }

    void DumpDebug0(std::string const &str) 
    {
        if (isDebug()) 
        {
            static char const padding[] = "********************";
            // : "----------");
            std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
        }
    }
    void DumpDebug1(std::string const &str) 
    {
        if (isDebug()) 
        {
            static char const padding[] = "----------";
            std::cout << padding << " " << str << " " << padding << std::endl;
        }
    }

    // reentrant test of each Characterizers
    void testCharacterizers(Core::HWContext &hwc, Core::InstrCal::Characterizer const &parent, bool isWriteDefaultsToHw) 
    {
        Core::InstrCal::Characterizer::List const &childrens(parent.getChildren());
        for (Core::InstrCal::Characterizer::List::const_iterator itr(childrens.begin()), iEnd(childrens.end()); itr != iEnd; ++itr) 
        {
            Core::InstrCal::Characterizer const &child(*(*itr));
            DumpDebug1("  -> "+std::string(child.getNodePath()));
            if (isWriteDefaultsToHw)
            {
                child.writeDefaultsToHw(hwc);
            }
            else
            {
                child.writeDataToHw(hwc);
            }
            testCharacterizers(hwc, child, isWriteDefaultsToHw);
        }
    }
}

TEST(Initialization)
{
    DumpDebug0("Initialization");
    instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    
    DumpDebug1("ThreadableRsrcTable");
    Core::InstrumentBase::ThreadableRsrcTable tTbl;
    instr->getThreadableRsrcTable(tTbl);
    CHECK_EQUAL(3, tTbl.size());
    if(3 == tTbl.size())
    {
        CHECK_EQUAL("3",                tTbl[0].str()); // Slot 3
        CHECK_EQUAL("576-615, 648-687", tTbl[1].str()); // VI and CBIT resources Seg1
        CHECK_EQUAL("616-647, 688-719", tTbl[2].str()); // VI and CBIT resources Seg2
    }
    
    DumpDebug1("checkAndClearStatus");
    Core::TesterBus::ErrorStatus estat;
    instr->checkAndClearStatus(estat);
    CHECK_EQUAL(false, estat.hasError());
    
    DumpDebug1("fullReset");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource rsrc(VIS72::VI::HARDWARE_TYPENAME_PMVIx); 
    LTXC::Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    instr->fullReset(hwc);    
}

TEST(FieldOnlyCalTest)
{
  DumpDebug0("FieldOnlyCalTest");

  DumpDebug1("reference");
  VIS72CalData &calData(VIS72CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
  DumpDebug1("isValid");
  CHECK_EQUAL(false, calData.isValid());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Resource rsrc("AllSystemResources"); 
  LTXC::Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  DumpDebug1("defaultRegisters");
  calData.writeDefaultsToHw(hwc);
  DumpDebug1("writeDataToHw");
  calData.writeDataToHw(hwc);
  DumpDebug1("save");
  calData.save();
}

TEST(FactoryAndFieldCalTest)
{
    DumpDebug0("FactoryAndFieldCalTest");

    DumpDebug1("reference");
    VIS72CalData &calData(VIS72CalData::reference(instr->getInstrInfo(), Core::InstrCal::FACTORY_CAL | Core::InstrCal::FIELD_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
    DumpDebug1("isValid");
    CHECK_EQUAL(false, calData.isValid());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
    LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
    DumpDebug1("Board: writeDefaultsToHw");
    calData.writeDefaultsToHw(hwc);
    DumpDebug1("Nodes: writeDefaultsToHw");
    testCharacterizers(hwc, calData.getRoot(), true);

    int maxNdx = 0;
    DumpDebug1("Leaf: getDefault, R/W access");

    struct Nodes2DArray {
        Core::InstrCal::DArray &node;
        int const index1;
        int const index2;
    } nodes2DArray[] = {
        // DPS FV
        {calData.vis72_cal_dps.vForce,      CAL_RANGE_DPS_FV_RANGE_20_V,    channel},
        // DPS CL
        {calData.vis72_cal_dps.iClamp,      CAL_RANGE_DPS_CL_RANGE_LO,      channel},
        {calData.vis72_cal_dps.iClamp,      CAL_RANGE_DPS_CL_RANGE_HI,      channel},
        // PVM MV
        {calData.vis72_cal_pvm.vMeas,       CAL_RANGE_PVM_MV_RANGE_6_V,     channel},
        {calData.vis72_cal_pvm.vMeas,       CAL_RANGE_PVM_MV_RANGE_20_V,    channel},
        // DPS MV
        {calData.vis72_cal_dps.vMeas,       CAL_RANGE_DPS_MV_RANGE_10_V,    channel},
        {calData.vis72_cal_dps.vMeas,       CAL_RANGE_DPS_MV_RANGE_20_V,    channel},
        // DPS MI
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_5_uA,    channel},
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_25_uA,   channel},
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_250_uA,  channel},
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_2500_uA, channel},
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_25_mA,   channel},
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_500_mA,  channel},
        {calData.vis72_cal_dps.iMeas,       CAL_RANGE_DPS_MI_RANGE_1000_mA, channel},
        // DPS CPOV
        {calData.vis72_cal_dps.vComp,       CAL_RANGE_DPS_CPL_RANGE_V,      channel},
        {calData.vis72_cal_dps.vComp,       CAL_RANGE_DPS_CPH_RANGE_V,      channel},
        // DPS CPOI
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_5_uA,   channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_5_uA,   channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_25_uA,  channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_25_uA,  channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_250_uA, channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_250_uA, channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_2500_uA,channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_2500_uA,channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_25_mA,  channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_25_mA,  channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_500_mA, channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_500_mA, channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPL_RANGE_1000_mA,channel},
        {calData.vis72_cal_dps.iComp,       CAL_RANGE_DPS_CPH_RANGE_1000_mA,channel},
        // PCL SI
        {calData.vis72_cal_pcl.iForce,      CAL_RANGE_PCL_SI_RANGE_200_mA,  channel},
        {calData.vis72_cal_pcl.iForce,      CAL_RANGE_PCL_SI_RANGE_500_mA,  channel},
        {calData.vis72_cal_pcl.iForce,      CAL_RANGE_PCL_SI_RANGE_1000_mA, channel},
        // PCL MI
        {calData.vis72_cal_pcl.iMeas,       CAL_RANGE_PCL_MI_RANGE_200_mA,  channel},
        {calData.vis72_cal_pcl.iMeas,       CAL_RANGE_PCL_MI_RANGE_500_mA,  channel},
        {calData.vis72_cal_pcl.iMeas,       CAL_RANGE_PCL_MI_RANGE_1000_mA, channel},
        // PCL Open Voltage Level
        {calData.vis72_cal_pcl.vOpen,       CAL_RANGE_PCL_LEV,              channel},
        // PCL Voltage Protection
        {calData.vis72_cal_pcl.vProtect,    CAL_RANGE_PCL_VPROT,            channel},
        // Resistors
        {calData.vis72_cal_brd.resistors,   CAL_RANGE_RESISTORS_SEG0,       0},
        {calData.vis72_cal_brd.resistors,   CAL_RANGE_RESISTORS_SEG1,       0},
        {calData.vis72_cal_brd.resistors,   CAL_RANGE_RESISTORS_SEG2,       0},
        // DMM Used
        {calData.vis72_cal_brd.dmm_used,    CAL_RANGE_DMM_USED,             channel},
    };

    maxNdx = sizeof(nodes2DArray) / sizeof(Nodes2DArray);

    for (int ndx(0); ndx < maxNdx; ++ndx) 
    {
        int const index1(nodes2DArray[ndx].index1);
        int const index2(nodes2DArray[ndx].index2);
        nodes2DArray[ndx].node.selectDefault(index1);
        Cosmos::ConstArrayOfDouble const &valDefault(nodes2DArray[ndx].node.getDefault());
        int const size(valDefault.size());
        double vald[size];
        double step(0.1);
        
        DumpDebug1("  -> "+std::string(nodes2DArray[ndx].node.getNodePath().cString()));
        
        Core::CalData::Element const &elemR(nodes2DArray[ndx].node.getElement()[index1][index2]);
                
        for (int idx(0); idx < size; ++idx) 
        {
            CHECK_EQUAL(valDefault[idx], elemR.getD(idx));
            vald[idx] = valDefault[idx] + step;
            step += 0.1;
        }
        
        nodes2DArray[ndx].node.accessElement()[index1][index2].setDArray(Cosmos::ConstArrayOfDouble(vald, size, false));
        for (int idx(0); idx < size; ++idx)
        {
            CHECK_EQUAL(vald[idx], elemR.getD(idx));
        }
        
        int jdx(size >> 1);
        int jndex2(index2);
        if (jndex2)
        {
            ++jndex2;
        }
        nodes2DArray[ndx].node.accessElement()[index1][jndex2].setD(-vald[jdx], jdx);
        CHECK_EQUAL(-vald[jdx], nodes2DArray[ndx].node.getElement()[index1][jndex2].getD(jdx));
    }

    DumpDebug1("Board: writeDataToHw");
    calData.writeDataToHw(hwc);
    DumpDebug1("Nodes: writeDataToHw");
    testCharacterizers(hwc, calData.getRoot(), false);

    DumpDebug1("save");
    calData.save();
}

TEST(NoCalWithExistingCalFileTest)
{
    DumpDebug0("NoCalTestWithExistingCalFile");

    DumpDebug1("reference");
    VIS72CalData &calData(VIS72CalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL));

//  DumpDebug1("getSerialNumber");
//  CHECK_EQUAL("0", calData.getSerialNumber());
    DumpDebug1("isValid");
    CHECK_EQUAL(false, calData.isValid());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource myRsrcsToTest("AllSystemResources"); 
    LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
    DumpDebug1("defaultRegisters");
    calData.writeDefaultsToHw(hwc);
    DumpDebug1("writeDataToHw");
    calData.writeDataToHw(hwc);
    DumpDebug1("save negative test");
    CHECK_THROW(calData.save(), Cosmos::RuntimeError); // neg test
}

TEST(CalRelayTest)
{
    DumpDebug0("CalRelayTest");
    
    const int D_SIZE = 2;
    unsigned char reldata[D_SIZE];
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource rsrc(VIS72::VI::HARDWARE_TYPENAME_PMVIx); 
    LTXC::Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    
    DumpDebug1("getCalRelay object");
    LTXC::Core::Eeprom& calrel(
            rsrc.getFirstResourceItem().
                getInstrument().
                    getEeprom(VIS72::VI::VIRTUAL_CALRELAY_EEPROM_NAME));
    
    reldata[0] = 0;
    reldata[1] = 0;
    
    DumpDebug1("CalRelay::Reset");
    calrel.write(hwc, 0x0, reldata, D_SIZE);
    
    DumpDebug1("CalRelay::Write - Close all SPI relays");
    reldata[1] = VIS72::VI::I_CALREL_CLOSE;
    for(int i = (int)VIS72::VI::I_CALREL_SPI_CON_CAP; i <= (int)VIS72::VI::I_CALREL_SPI_CON_RES_25UA; ++i)
    {
        reldata[0] = i;
        calrel.write(hwc, 0x1, reldata, D_SIZE);
    }
    
    DumpDebug1("CalRelay::Write - Open all SPI relays");
    reldata[1] = VIS72::VI::I_CALREL_OPEN;
    for(int i = (int)VIS72::VI::I_CALREL_SPI_CON_CAP; i <= (int)VIS72::VI::I_CALREL_SPI_CON_RES_25UA; ++i)
    {
        reldata[0] = i;
        calrel.write(hwc, 0x1, reldata, D_SIZE);
    }
    
    DumpDebug1("CalRelay::Write - Close all CPIn relays");
    reldata[1] = VIS72::VI::I_CALREL_CLOSE;
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BHF_SHF;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BHS_SHS;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BLF_SLF;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BLS_SLS;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BHG_SHG;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    
    
    DumpDebug1("CalRelay::Write - Open all CPIn relays");
    reldata[1] = VIS72::VI::I_CALREL_OPEN;
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BHF_SHF;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BHS_SHS;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BLF_SLF;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BLS_SLS;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    reldata[0] = VIS72::VI::I_CALREL_CPIN_CON_BHG_SHG;      calrel.write(hwc, 0x2, reldata, D_SIZE);
    
    DumpDebug1("CalRelay::SPI Negative Test");
    // Illegal SPI relay index
    // Cannot test illegal open/close index. Auto reverts to open on a illegal value
    reldata[0] = 100;                               reldata[1] = VIS72::VI::I_CALREL_OPEN;
    CHECK_THROW(calrel.write(hwc, 0x1, reldata, D_SIZE), Cosmos::RuntimeError);
    // Illegal CPIn relay index
    // Cannot test illegal open/close index. Auto reverts to open on a illegal value
    reldata[0] = 0x20;                              reldata[1] = VIS72::VI::I_CALREL_OPEN;
    CHECK_THROW(calrel.write(hwc, 0x2, reldata, D_SIZE), Cosmos::RuntimeError);
    // Illegal data size
    reldata[0] = VIS72::VI::I_CALREL_SPI_CON_CAP;   reldata[1] = VIS72::VI::I_CALREL_OPEN;
    CHECK_THROW(calrel.write(hwc, 0x2, reldata, 100), Cosmos::RuntimeError);
    // Illegal address
    reldata[0] = VIS72::VI::I_CALREL_SPI_CON_CAP;   reldata[1] = VIS72::VI::I_CALREL_OPEN;
    CHECK_THROW(calrel.write(hwc, 0xF, reldata, D_SIZE), Cosmos::RuntimeError);
}

SIMPLE_RUN_ALL();
