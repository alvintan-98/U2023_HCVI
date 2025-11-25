/****************************************************************************\
* (c) Copyright 2012-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include "PD1Board.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "PD1CalData.h"

using namespace LTXC;
using Phoenix::PD1Board;

namespace {
	unsigned const PD1_FORCEV_DELAY_SETTLING(5000); // 50us*100MHz
	unsigned int const SAMPLE_INT_VAL_DEF(819); // 8.19us user, but 8.18us in hw, not the same as hw default SAMPLE_INT_VAL_RESET of 10us
}

//-----------------------------------------------------------------------------
PD1Board::PD1Board(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &chain, const char * boardName):
	InstrumentModule(iInfo, boardName),
	_pDig(iInfo, "PDig"),
	_myBus(rBus)
{
    registerFpga(_pDig);
    // Construct our JTag chain. // Our fpga is a Xilinx Spartan 3.
    // This jtag device handle is used to program the FPGA.
    _pDig.setJTagDevice(*new Core::JTagDevice(chain, _pDig.getName(), 1, Core::JTagDevice::getControl("XC7K")));

    using namespace PHX_PD1::SEG1::PDIG; // Set to PDIG FPGA register space.
    CpiRegBus &mir(static_cast<CpiRegBus &>(_myBus.wrappedBus()));
    //------------------------------------------------------------------------- 
    //-- Register named poller registers. These are read about once every 500ns.
    //-- If multiple registers are read, each adds another 500ns to loop time.
    //-- multiple status checks from 1 register handled in 1 read cycle.
    iClockStatus = mir.registerStatusItem("CLOCK_STATUS", Core::HwStatus::Error, STATUS, STATUS_PLL_ERR, 0, true);
    iMeasBusy = mir.registerStatusItem("MEAS_BUSY", Core::HwStatus::Busy, STATUS, STATUS_MEASURE_BUSY, 0, true);
    iDacBusy = mir.registerStatusItem("DAC_BUSY", Core::HwStatus::Busy, STATUS, STATUS_DAC0_BUSY | STATUS_DAC1_BUSY | STATUS_DAC2_BUSY, 0, true);
    iSwitchBusy = mir.registerStatusItem("SWITCH_BUSY", Core::HwStatus::Busy, STATUS, STATUS_CPSW_BUSY | STATUS_CHSW_BUSY, 0, true);
    iAdcCfgBusy = mir.registerStatusItem("ADCCFG_BUSY", Core::HwStatus::Busy, STATUS, STATUS_ADC_CFG_BUSY, 0, true);
    iAdcCfgBusy = mir.registerStatusItem("DUTCONN_BUSY", Core::HwStatus::Busy, STATUS, STATUS_DUTCONN_BUSY, 0, true);
    iAdcTrainBusy = mir.registerStatusItem("ADC_TRAIN_BUSY", Core::HwStatus::Busy, STATUS, STATUS_ADC_TRAIN_BUSY, 0, true);
}

PD1Board::~PD1Board()
{
}

//-----------------------------------------------------------------------
void PD1Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    using namespace Core::TestSupport;
    using namespace PHX_PD1::SEG1::PDIG; // Set to PDIG FPGA register space.

    XDB::RegisterInfo const &pinData(_myBus.getRegisterTable().getReg(CH_ACC)); // rsrc="0-319"
    rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", CH_ACC, RegisterObj::BasicTest,
	                        pinData, 0, new ModMaskRegRsrcIter(getInstrTypeInfo(), pinData.getRsrcs(),getName())));
    // The register CPIN::FPGA_DIAG is already covered in CPInativeModule.cpp.
}

void PD1Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    using namespace Core::TestSupport;
    using namespace PHX_PD1::SEG1::PDIG; // Set to FPGA register space.
    // Use basic per-resource (0-319) Iter 
    TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

    // The Lfsr hydrant CPIN::SBUS_LFSR is already covered in CPInativeModule.cpp.
    RegisterObj pdigDat(getInstrTypeInfo(), "PDIG", MEMDAT_VAL, RegisterObj::MemoryPort,
	                    _myBus.getRegisterTable().getReg(MEMDAT), 0, sItr);

    RegisterObj pdigPtr(getInstrTypeInfo(), "PDIG", MEMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
	                    _myBus.getRegisterTable().getReg(MEMDAT_P), 0, sItr);

    HydControlReg pdigHyd(new BasicMemAddrReg(pdigPtr, MEMDAT_P_ADR));
    hset.insert(TestHydrant("PDIG_CAPT", pdigDat, pdigHyd));
}

//--------------------------------------------------------------------------
bool PD1Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        using namespace PHX_PD1::SEG1::CPIN; // Set to Segment1 fpga rev info..
        reg.setRegisterBus(_myBus);
        reg.write(FPGA_DIAG, 0xa382); // Try to talk to FPGA fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                ((dbg1 & 0xffff) == 0xa382) && 
                ((dbg2 & 0xffff) == 0xdb91));
    }
    if (str) *str << getStateString(alive);
    return alive || hwc.isSimMode();
}


void PD1Board::restartADC(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    // accessing global registers only so use setRegisterBus vs. setResource
    reg.setRegisterBus(_myBus);
    using namespace PHX_PD1::SEG1::PDIG;

    reg.write(MEASURE_CSR, MEASURE_CSR_CONVERT_EN_WE); // stop conversion
    reg.waitForTag(reg.getTag(100)); 

    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_PD_WE | MEASURE_CSR_ADC_PD); // Power off
    reg.waitForTag(reg.getTag(100000));
    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_FRC_CNV_WE | MEASURE_CSR_ADC_FRC_CNV); // force single cnv pulse
    reg.waitForTag(reg.getTag(100));
    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_PD_WE); // Power on
    reg.waitForTag(reg.getTag(1000));
    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_FRC_RST_WE | MEASURE_CSR_ADC_FRC_RST); // force reset on
    reg.waitForTag(reg.getTag(1));
    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_FRC_RST_WE); // force reset off
    reg.waitForTag(reg.getTag(200));
    reg.write(RDSIZE_ALT, (RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE));
    reg.write(ADC_CFG, (ADC_CFG_INX_WE | ((3 << ADC_CFG_INX_OFFSET) & ADC_CFG_INX) |
                        ADC_CFG_PGIA0_WE | ADC_CFG_PGIA1_WE | ADC_CFG_PGIA2_3_WE | ADC_CFG_PGIA7_4_WE | // 10V range
                        ADC_CFG_REFEN_WE |
                        ADC_CFG_CMS_WE | ADC_CFG_CMS | // warp off
                        ADC_CFG_SDO2_WE));
    reg.waitForTag(reg.getTag(100));
    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_FRC_CNV_WE | MEASURE_CSR_ADC_FRC_CNV); // force single cnv pulse
    reg.waitForTag(reg.getTag(100));
    reg.write(MEASURE_CSR, MEASURE_CSR_ADC_FRC_CNV_WE | MEASURE_CSR_ADC_FRC_CNV); // force single cnv pulse
    reg.waitForTag(reg.getTag(100));
    reg.write(MEASURE_CSR, MEASURE_CSR_CONVERT_EN_WE | MEASURE_CSR_CONVERT_EN); // start continuous conversion
    reg.waitForTag(reg.getTag(100));
    reg.write(ADC_MODE, ADC_MODE_CH_MODE_WE); // default to the 320 channel mode
    reg.waitForTag(reg.getTag(100));

    // DAC_CSR should be using defaults at power up thus no need to adjust
    reg.write(DAC0_STIME, (PD1_FORCEV_DELAY_SETTLING << DAC0_STIME_VAL_OFFSET) & DAC0_STIME_VAL);
    reg.write(DAC1_STIME, (PD1_FORCEV_DELAY_SETTLING << DAC1_STIME_VAL_OFFSET) & DAC1_STIME_VAL);
    reg.write(DAC2_STIME, (PD1_FORCEV_DELAY_SETTLING << DAC2_STIME_VAL_OFFSET) & DAC2_STIME_VAL);
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void PD1Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do no redo other than first time.
    Core::Register &reg(hwc.getRegister());
    /*TODO why is this generic code here? Is it needed?
    {
        using namespace PHX_PD1::SEG0::CPIN; // Set to Segment0 access.
        reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByName("Seg0"));
        reg.read(CKR_RST); // Read before to assure reset is processed next. ** Cannot read after until delay is pro
        reg.write(CKR_RST, CKR_RST_LCL_RST ); // Hard reset internal Fpga.
        Cosmos::MicroSecDelay::wait(50); // Wait 50us before any read/writes to CPI
    }*/

    // Issue a reset on our external interface, Not the HW / Instrument itself.
    static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(reg);
	
    if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        using namespace PHX_PD1::SEG1; // Set to Segment1 fpga rev info..
        reg.setRegisterBus(_myBus);
        unsigned int designRev(reg.read(CPIN::FPGA_REV));
        unsigned int pureRev(designRev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
        setFpgaDesignRev(_pDig, designRev, pureRev);        
        reg.write(PDIG::STATUS, PDIG::STATUS_PLL_ERR); // Clear the pll error status
    }
    else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
        _state = ConfigError;
}


void PD1Board::trainingADC(Core::HWContext &hwc)
{
    bool const isSim(Core::TesterBusIf().isSimMode());
    if (isSim)
        return; // Can't train in SIM
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_PD1::SEG1::PDIG;
	const int usTimeout = 100000;  
    Core::HwStatus::TagPtr tag;                                                      

    // accessing per pin registers so use setResource vs. setRegisterBus
    Core::Resource rsrc(_myBus.getRsrcId());
    reg.setResource(rsrc); // Talk to all channels
    // 1. Enable MEASURE_CSR Conversion
    reg.write(MEASURE_CSR, MEASURE_CSR_CONVERT_EN_WE | 0x1 << MEASURE_CSR_CONVERT_EN_OFFSET);
    reg.waitForTag(reg.getTag(100));

    // 2. Progam all 320 channels to LEAKAGE DAC and wait for it to be done 
    reg.write(CHSW_STATE, CHSW_STATE_LKSW_ST | CHSW_STATE_LKSW_ST_WE);
    reg.write(CHSW_CSR, CHSW_CSR_PROG);
    tag = reg.getTag(100); 
    tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), usTimeout);
    hwc.usDelay() |= tag.get();

    // 3. Program CPSW_ST1,CPSW_ST2 and CPSW_ST4 to connect leakage and open/short DAX to resistors and 10v range and wait
    reg.write(CPSW_ST1, CPSW_ST1_VF_LK0_BUF_LK0 | CPSW_ST1_VF_LK0_BUF_LK0_WE | CPSW_ST1_VF_LK1_BUF_LK1 | CPSW_ST1_VF_LK1_BUF_LK1_WE);
    reg.write(CPSW_ST2, CPSW_ST2_VF_BUF_OS3_WE | CPSW_ST2_VF_BUF_OS3 | CPSW_ST2_VF_BUF_OS2_WE | CPSW_ST2_VF_BUF_OS2 | CPSW_ST2_VF_BUF_OS1_WE | CPSW_ST2_VF_BUF_OS1| CPSW_ST2_VF_BUF_OS0_WE | CPSW_ST2_VF_BUF_OS0);
    reg.write(CPSW_ST4, CPSW_ST4_VCOM_OFST3_WE | CPSW_ST4_VCOM_OFST2_WE | CPSW_ST4_VCOM_OFST1_WE | CPSW_ST4_VCOM_OFST0_WE);
    reg.write(CPSW_CSR, CPSW_CSR_PROG);
    tag = reg.getTag(100);
    tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), usTimeout);
    hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();  // wait
    if (reg.getStatusItem("SWITCH_BUSY")->isSet()) {
        _errString = "PD2Board::trainingADC error detected: switch_busy is timeout";
        return;
    }
    hwc.usDelay().clear();

    // 4. Program DAC with 0xABF0 and wait for DAC to settle 1010 1011 1111 0000
    //    we dont need to program ADC_TRAIN_PAT as this program will trigger the spi read to generate same value
    const unsigned int DacValue = 0xABF0;
    reg.write(DAC1_LVL, DacValue);
    tag = reg.getTag(500); 
    tag->append(Core::HwStatus::Event(reg.getStatusItem("DAC_BUSY"), Core::HwStatus::IsClear), usTimeout);
    hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
    if (reg.getStatusItem("DAC_BUSY")->isSet()) {
        _errString = "PD2Board::trainingADC error detected: dac_busy is timeout";
        return;
    }
    hwc.usDelay().clear();

    // 5.put firmware in training mode and perform training measurement
    Core::Resource adcPins("PD_ADC");
    adcPins &= _myBus.getRsrcId(); // mask with current slot rsrcs 
    Core::HwStatus::TagPtr trainingTag;
    for (Core::RsrcItemIter rItr(adcPins); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      reg.write(ADC_TRAIN, ADC_TRAIN_TRAIN_CTL_WE | ADC_TRAIN_TRAIN_CTL | ADC_TRAIN_TRAIN);
      trainingTag = reg.getTag(100); 
      trainingTag->append(Core::HwStatus::Event(reg.getStatusItem("ADC_TRAIN_BUSY").get(), Core::HwStatus::IsClear), usTimeout);
      hwc.usDelay() |= trainingTag.get(); 
    }  

    reg.setResource(rsrc);
    // 6. Program default delay and ADC_CFG to normal mode (320 channels) and wait for it to be done
    reg.write(ADC_MODE, ADC_MODE_CH_MODE_WE); // default to the 320 channel mode
    reg.waitForTag(reg.getTag(100));
    reg.write(SAMPLE_INT, SAMPLE_INT_EN_WE | SAMPLE_INT_EN | SAMPLE_INT_VAL_WE | ((SAMPLE_INT_VAL_DEF << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL));    
    reg.waitForTag(reg.getTag(100));
    reg.write(ADC_CFG,  (ADC_CFG_INX_WE | ((3 << ADC_CFG_INX_OFFSET) & ADC_CFG_INX) |
                         ADC_CFG_PGIA0_WE | ADC_CFG_PGIA1_WE | ADC_CFG_PGIA2_3_WE | ADC_CFG_PGIA7_4_WE | // 10V range
                         ADC_CFG_REFEN_WE |
                         ADC_CFG_CMS_WE | ADC_CFG_CMS | // warp off
                         ADC_CFG_SDO2_WE));   
    tag  = reg.getTag(100);
    tag->append(Core::HwStatus::Event(reg.getStatusItem("ADCCFG_BUSY"), Core::HwStatus::IsClear), usTimeout);
    hwc.usDelay() |= tag.get();
    reg.waitForTag(tag);
    if (reg.getStatusItem("ADCCFG_BUSY")->isSet()) {
         _errString = "PD2Board::trainingADC error detected: ADCCFG_Busy is timeout";
         return;
    }

    // 7. Perform Measurement until training is done
    const int numSamples = 16;
    reg.write(MEASURE_SIZE, (numSamples << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
    reg.write(TRIG_SIZE, (1 << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
    reg.write(AVG_SIZE, (1 << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
    reg.write(MEASURE_CSR, MEASURE_CSR_ARM_WE |  MEASURE_CSR_ARM | MEASURE_CSR_TRIGGER_WE |  MEASURE_CSR_TRIGGER);
    tag = reg.getTag(100);
    tag->append(Core::HwStatus::Event(reg.getStatusItem("MEAS_BUSY"), Core::HwStatus::IsClear), usTimeout);
    hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
    if (reg.getStatusItem("MEAS_BUSY")->isSet()) {
         _errString = "PD2Board::trainingADC error detected: Meas_busy is timeout";
         return;
    }
    if (reg.getStatusItem("ADC_TRAIN_BUSY")->isSet()) {
         _errString = "PD2Board::trainingADC error detected: ADC_TRAINING is timeout";
         return;
    }
    hwc.usDelay().clear();

    // 8. Read back the measurement for all ADC channel
    unsigned hwSize(reg.read(MEASURE_CNT));
    if (isSim)
        hwSize = reg.read(TRIG_SIZE) * reg.read(MEASURE_SIZE);

    unsigned hwRawSize(hwSize * MAX_VI_CHANNELS_PER_BOARD_PD1);
    Cosmos::ArrayOfInt dataArr;
    if (hwRawSize > dataArr.size())
      dataArr.resize(hwRawSize);
    Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
    reg.write(RDSIZE_ALT, RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE | RDSIZE_ALT_VAL_WE | ((hwSize & RDSIZE_ALT_VAL) << RDSIZE_ALT_VAL_OFFSET));
    reg.write(DDRDAT_P, 0);
    reg.dmaRead(DDRDAT, rawData);

    // 9. Process data to find the optimize data then program rd_edge for each ADC
    Core::Resource rsrcFailingTraining;
    unsigned int data;
    unsigned int rd_edge;
    unsigned int optimalDat = DacValue & 0xF800;  // only care from bit 11-15
    for (Core::RsrcItemIter rItr(adcPins); !rItr.atEnd(); ++rItr) {
      int const chan(rItr.getInstrRelativeId());
      int rdEdgeSt = 0;
      int rdEdgeSp = 0;
      int offset = chan * numSamples;
      bool found = false;
      for (int idx(0); idx < numSamples; ++idx) {
        data = rawData[offset + idx] & 0xF800;
        if (optimalDat == data) {
          if (!found) {
            rdEdgeSt = idx;
            rdEdgeSp = idx;
            found = true;
          } else {
            ++rdEdgeSp;
          }
        } else {
          if (found) {
            // and consistently pass atleast 3 times then return
            if (rdEdgeSp - rdEdgeSt >= 2)
              break;
            else { // just one, two pass and fail need to find again
              found = false;
              rdEdgeSt = rdEdgeSp = 0;
            }
          }
        }
      }
      if (found)
        rd_edge = rdEdgeSt + ( (rdEdgeSp - rdEdgeSt) / 2 );
      else {
        rd_edge = 0x9 ; // ADC_TRAIN_RD_EDGE_RESET_PD2;
        rsrcFailingTraining += *rItr;
      }

      reg.setResource(*rItr);
      reg.write(ADC_TRAIN, (rd_edge << ADC_TRAIN_RD_EDGE_OFFSET) | ADC_TRAIN_RD_EDGE_WE);
    }
    if (!rsrcFailingTraining.empty()) {
      std::ostringstream detail;
      detail <<  "Error detected: rd_edge can not be determined for Resource: " << rsrcFailingTraining;
      _errString += detail.str();
    }
    return;
}


// Initalize the FPGA (may occur multiple times after power-on).
void PD1Board::selfInit(Core::HWContext &hwc)
{
    using namespace LTXC::PD;
    selfReset(hwc);
    if (_state >= Configured) {// Don't want to do it unless the instrument is configured and Fpga is loaded.
      // Cal data object must be constructed before cal expiration checking
      // occurs.
      try { // catch the exception in case of bad calData reference and output the error message
        PDCalData &caldata(PDCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
      }
      catch (Cosmos::BaseException &exc) {
        std::cout<<std::endl
          <<"**** Warning: Failed to reference calData."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    }
}

// Reset from any condition.
void PD1Board::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_PD1::SEG1::PDIG;

    // perform ADC training only for firmware >= 0x2010E
    if (_pDig.getDesignRev() >= 0x2010E) {
      Core::Resource rsrcAdc("PD_ADC");
      rsrcAdc &= _myBus.getRsrcId(); // mask with current slot rsrcs 
      if (rsrcAdc.hasIntersect(Core::Resource(UTL_PHX_HWTYPE_PD2))) { // only for PD2
        Core::Resource rsrcAdcTrained(rsrcAdc);
        for (Core::RsrcItemIter rItr(rsrcAdc); !rItr.atEnd(); ++rItr) {
          reg.setResource(*rItr);
          if (!(ADC_TRAIN_TRAINED & reg.read(ADC_TRAIN)))
            rsrcAdcTrained -= *rItr;
        }
        if (rsrcAdcTrained != rsrcAdc) { // some ADC not trained
          // No need for try/catch or throw exception as we only do read/write
          restartADC(hwc);
          try { // catch the exception in case of any issue in trainingADC due to dmaRead
            trainingADC(hwc);
          }
          catch (Cosmos::BaseException &exc) {
            std::cout<<std::endl
            <<"**** Warning: Exception in trainingADC in config."<<std::endl
            <<" Instrument="<<getInstrInfo().getName()
            <<" Slot="<<getInstrInfo().getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
          }
          Cosmos::BaseException::clearException();

          if (!_errString.empty())
            _state = ConfigError;
        }
      }
      else { // PD1x does not need training thanks to wider timing margin
        restartADC(hwc);
        reg.setResource(rsrcAdc);
        reg.write(ADC_TRAIN, ADC_TRAIN_RD_EDGE_RESET << ADC_TRAIN_RD_EDGE_OFFSET);
      }
    }
    else
      restartADC(hwc);

    // accessing per pin registers so use setResource vs. setRegisterBus
    reg.setResource(_myBus.getRsrcId()); // Talk to all channels
    reg.write(CPSW_ST0,
            CPSW_ST0_VCOM3_INT_WE | CPSW_ST0_VCOM2_INT_WE | CPSW_ST0_VCOM1_INT_WE | CPSW_ST0_VCOM0_INT_WE |
            CPSW_ST0_VF_OS3_PMU0_WE | CPSW_ST0_VF_OS2_PMU0_WE | CPSW_ST0_VF_OS1_PMU0_WE | CPSW_ST0_VF_OS0_PMU0_WE |
            CPSW_ST0_DAC_REFB_BD_CAL_HS_WE | CPSW_ST0_DAC_REFA_BD_CAL_HS_WE |
            CPSW_ST0_VCOM3_BD_CAL_HS_WE | CPSW_ST0_VCOM2_BD_CAL_HS_WE | CPSW_ST0_VCOM1_BD_CAL_HS_WE | CPSW_ST0_VCOM0_BD_CAL_HS_WE |
            CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE);
    reg.write(CPSW_ST1,
            CPSW_ST1_NCLAMP_U50_TIE_PT_WE | CPSW_ST1_PCLAMP_U50_TIE_PT_WE |
            CPSW_ST1_VF_OS_3_TIE_PT_WE | CPSW_ST1_VF_OS_2_TIE_PT_WE | CPSW_ST1_VF_OS_1_TIE_PT_WE | CPSW_ST1_VF_OS_0_TIE_PT_WE |
            CPSW_ST1_VREF25_BD_CAL_HS_WE | CPSW_ST1_PMU1_TIE_PT_WE |
            CPSW_ST1_NCLAMP_U31_TIE_PT_WE | CPSW_ST1_PCLAMP_U31_TIE_PT_WE |
            CPSW_ST1_VF_LK1_BUF_LK1_WE | CPSW_ST1_VF_LK1_TIE_PT_WE |
            CPSW_ST1_VF_LK0_BUF_LK0_WE | CPSW_ST1_VF_LK0_TIE_PT_WE);
    reg.write(CPSW_ST2, CPSW_ST2_VF_BUF_OS3_WE | CPSW_ST2_VF_BUF_OS2_WE | CPSW_ST2_VF_BUF_OS1_WE | CPSW_ST2_VF_BUF_OS0_WE);
    reg.write(CPSW_ST3,
            CPSW_ST3_NCLAMP_LVL_MON_WE | CPSW_ST3_CDACLVSOUT_WE | CPSW_ST3_CDACLVOUT_WE |
            CPSW_ST3_CDACHVOUT3_WE | CPSW_ST3_CDACHVOUT2_WE | CPSW_ST3_CDACHVOUT1_WE | CPSW_ST3_CDACHVOUT0_WE |
            CPSW_ST3_K_HVLK3_WE | CPSW_ST3_K_HVLK2_WE | CPSW_ST3_K_HVLK1_WE | CPSW_ST3_K_HVLK0_WE |
            CPSW_ST3_K_HVOS3_WE | CPSW_ST3_K_HVOS2_WE | CPSW_ST3_K_HVOS1_WE | CPSW_ST3_K_HVOS0_WE);
    reg.write(CPSW_ST4,
            CPSW_ST4_NCLAMP_DISABLE_WE | CPSW_ST4_NCLAMP_GND_WE |
            CPSW_ST4_VCOM_OFST3_WE | CPSW_ST4_VCOM_OFST2_WE | CPSW_ST4_VCOM_OFST1_WE | CPSW_ST4_VCOM_OFST0_WE);
    reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE | CHSW_STATE_LKSW_ST_WE | CHSW_STATE_DUTCONN_WE);
    reg.write(CPSW_CSR, CPSW_CSR_PROG);
    reg.write(CHSW_CSR, CHSW_CSR_PROG);
    reg.write(TRIG_DLY, TRIG_DLY_EN_WE);
    reg.write(TRIG_SIZE, (TRIG_SIZE_VAL_RESET << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
    reg.write(MEASURE_SIZE, (MEASURE_SIZE_VAL_RESET << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
    reg.write(AVG_SIZE, (AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
    reg.write(SAMPLE_INT, SAMPLE_INT_EN_WE | SAMPLE_INT_EN | SAMPLE_INT_VAL_WE | ((SAMPLE_INT_VAL_DEF << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL));

    hwc.usDelay() |= reg.getTag(100).get(); // post a 100us to let reset set out.
}


//-----------------------------------------------------------------------
bool PD1Board::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (iClockStatus->isClear() &&
	    iAdcCfgBusy->isClear())
		return false; // Exit if no errs to process

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	reg.setRegisterBus(_myBus);

	using namespace PHX_PD1::SEG1::PDIG;
	unsigned int status(reg.read(STATUS)); // Read the raw status

	// Process error status
	std::ostringstream detail;
	detail << getName() << "ERR(0x" << std::hex << status << std::dec << "):";
	if (status & STATUS_PLL_ERR) {
		detail << " CLK100";
		reg.write(STATUS, STATUS_PLL_ERR); // Clear the pll error status
	}
	if (status & STATUS_ADC_CFG_BUSY)
		detail << " ADCCFG";

	estat.insertError(getSlotId(), 0x40000010, detail.str());
	return true;
}



void PD1Board::displayExtra(Core::HWContext& context, std::ostream &str, 
				   Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{
     if ((int) flgs & Core::ConfigDisplay::Extra) {
         InstrumentModule::displayExtra(context, str, flgs, offsIn);
     }
     if (_state == ConfigError && !_errString.empty()) {
         str << getName() << " Failed ADC training: " << _errString <<  std::endl;
     }
}

