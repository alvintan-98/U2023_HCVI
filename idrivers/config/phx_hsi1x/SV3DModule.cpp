/*************************************************************************\    
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SV3DModule.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "cosmlib/time/CpuTickTime.h"
#include "instrument_generic/generic/Instrument.h"
#include <iomanip>

#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"
#include "SV3D_RegDefinition.h"
#include "HeliosGlobals.h"

using namespace LTXC;
using Helios::SV3DModule;

namespace {
  const Core::JTagDevice::DevControl _svDevCtl("EP5SGX", 33, 10, 0x006, 0x007, 0x03, 0x01); // Altera Stratix 5GX
}

//--------------------------------------------------------------------------
SV3DModule::SV3DModule(
  const Core::InstrumentInfo &iInfo,
  Core::InstrumentConfig &par, 
  Core::JTagPort &jport)
  :
  InstrumentModule(iInfo, UTL_HSI_PATTERN_GENERATOR),
  _parent(par),
  _myFpga(iInfo, getName()),
  _busA(&Core::RegisterBus::getNullBus()), // Crash protect.
  _busB(&Core::RegisterBus::getNullBus()),
  _jport(jport)
{ 
  registerFpga(_myFpga);
  _myFpga.setJTagDevice(*new Core::JTagDevice(jport, getName(), 1, _svDevCtl));

  Core::InstrumentId::Updater updr(_modId);
  updr.setDefault();
  updr.setParent("");
  updr.setPartName(getName()); // Set default for now.
  updr.setVarId   (iInfo.getId().variationId()); // Copy parent instrument variationId.
  updr.setRevId   (iInfo.getId().revisionId());
}

void SV3DModule::setExistence(bool doesExist, Core::RegisterBus &rawA, Core::RegisterBus &rawB)
{
  if (_state == Instanciated) {
    if (!doesExist)
      _state = NonExistent;
    else {
      _state = Configured;
      _busA = &rawA.registerToBusManager();
      _busB = &rawB.registerToBusManager();
      getInstrInfo().getInstr().getBus().registerRegBus(busA());
      getInstrInfo().getInstr().getBus().registerRegBus(busB());

      // Set our jtag device since we exist.
      //_myFpga.setJTagDevice(*new Core::JTagDevice(_jport, getName(), 1, _svDevCtl));
    }
  }
}

double SV3DModule::getTemp(Core::HWContext &hwc, bool hot) const
{
  if (!_parent.isConfigured() || (_state < Configured)) return 0;

  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(*_busA); // compile error when calling busA() here
  Cosmos::ulong64 tval(reg.read64(HELIOS::SV3D::GBL_TEMP));

  if (!hot) tval >>= 32; // Upper temp 
  tval &= 0xff;
  return tval; // 1C per lsb.
}

bool SV3DModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_parent.isConfigured() && _state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    using namespace HELIOS::SV3D;
    reg.setRegisterBus(*_busA); // compile error when calling busA() here
    reg.write(CFG_TARGT_MSK, 0xa382);  // Try to talk to fpga regs.
    unsigned int hwr1 = reg.read(CFG_MOD_REV);
    unsigned int dbg1 = reg.read(CFG_TARGT_MSK);
    reg.write(CFG_TARGT_MSK, 0xdb91);
    unsigned int hwr2 = reg.read(CFG_MOD_REV);
    unsigned int dbg2 = reg.read(CFG_TARGT_MSK);
    alive = ((hwr1 == hwr2) &&
             ((dbg1 & 0xffff) == 0xa382) &&
             ((dbg2 & 0xffff) == 0xdb91));
    alive |= hwc.isSimMode();
  }
  if (str) *str << getStateString(alive);
  return alive;
}

namespace {
  void readId(Core::Register &reg, unsigned int func, unsigned int nbytes, std::string &id, const char *simVal) {
    if (reg.isSimMode()) {
      if (simVal != 0) id = simVal;
      return;
    }

    Cosmos::ArrayOfInt rdArr((nbytes+3)/sizeof(int));
    reg.dmaRead(func, rdArr); // Read the data from the hw.
    const char *cptr((char*)rdArr.getBuffer());
    id.clear();
    for(unsigned int i(0); i<nbytes; ++i)
      if (isprint(cptr[i])) id += cptr[i];
      else break;
  }
}

void SV3DModule::configInitialize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (isAlive(hwc)) {
    writeABreg(hwc, HELIOS::SV3D::CFG_TARGT_MSK /* 0x0232*/, 0xffff); // Point to all 32 channels.
    writeABreg(hwc, HELIOS::SV3D::TX_VSWING /* 0x0510*/, 20000); // Set default Vswing to 20mV
  }
}

void SV3DModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!_parent.isConfigured() || (_state != Configured))
    return; // Do not redo if not existent first time.

  bool alive(isAlive(hwc));
  if (!alive) { // If SV3D is not alive, issue external reset to SV3D fpga.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByName("Seg1"));
    using namespace PHX_HSI1X::SEG1::HELIOS; // Set to Helios fpga namespace
    reg.write(SV_CSR, SV_CSR_RST); 
    reg.waitForTag(reg.getTag(2000)); // Wait 2ms for recovery
    alive = isAlive(hwc); // Recheck SV3D access.
  }
  if (alive) {
    _state = IsAlive;

    using namespace HELIOS::SV3D; // Set to BusA space.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(busA());

    std::string personality;
    std::string revIds; 
    std::string calVer;
    std::string serNum;
    readId(reg, CFG_PERS_ID, 24, personality, "FWIESPSV3D09A006");
    unsigned int fwRev = 0;
    getFwRevision(hwc, fwRev);

    readId(reg, CFG_REVID,   24, revIds,      "HW000004FW000000SW000005");
    //readId(reg, CFG_CAL_VER, 24, calVer,      "SV3D181202");
    readId(reg, CFG_SER_NUM, 16, serNum,      "SV3M16090002");
    unsigned int modRev(reg.read(CFG_MOD_REV));

    reg.setRegisterBus(busA());
    // Stuff the values for visibilty in ConfigDisplay / cmiService log files.
    setFpgaDesignRev(_myFpga, modRev, modRev);

    Core::InstrumentId::Updater upd(_modId);
    upd.setPartName (personality);
    upd.setPartNum  (revIds);
    upd.setSerialNum(serNum);
    //upd.setRevId    (calVer);

    if ((personality.size() > 12) && (personality[11] == '9')) {
      Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
      const Core::ResourceId *rId(rmgr.findResourceId("HSI1x_RXP"));
      if (rId) {
        Cosmos::BitMask allRxp(rId->getMask()); // Get current RXP resource mask.

        Cosmos::BitMask validRxp; // RX 1,2,3,6-12,14,15,17,18,20,21,23-29,31
        validRxp.insert(getBaseRsrc()+32, 0x5fdb6fe7); // Offset to our slot offset+Rx offset.
                
        allRxp -= getRsrcId().getMask();  // Knock out all our resources.
        allRxp += validRxp; // Add our valid Rxp resources back in.
        rmgr.createResourceGroup("HSI1x_RXP", allRxp); // Update the system mask.
      }
    }
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}


void SV3DModule::getFwRevision(Core::HWContext &hwc, unsigned int &fwRev)
{
    using namespace HELIOS::SV3D; // Set to BusA space.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(busA());

    // collect Personality ID and RevID information for all Personalities
    std::string tmpPersonality[2];
    std::string tmpRevIds[2];
    unsigned int tmpPersRev[2];
    unsigned int tmpFwRev[2];
    int numPersonalities = 0;

    for (int fwIdx = 0; fwIdx < 2; ++fwIdx) {

        for (int loop=0; loop < 4 && (tmpPersonality[fwIdx].size() == 0); loop++) {
            readId(reg, CFG_PERS_ID, 24, tmpPersonality[fwIdx], "FWIESPSV3D09A006");
            hwc.usDelay().wait(5000);  // wait for firmware to switch to complete
        }

      std::string PersRevName(tmpPersonality[fwIdx].substr(14,2));
      if (!PersRevName.empty()) {
        tmpPersRev[fwIdx] = atoi(PersRevName.c_str());
        numPersonalities++;
      }

      tmpFwRev[fwIdx] = 0;
      readId(reg, CFG_REVID,   24, tmpRevIds[fwIdx],      "HW000004FW000000SW000005");
      std::string FWRevName(tmpRevIds[fwIdx].substr(14,2));
      if (!FWRevName.empty())
        tmpFwRev[fwIdx] = atoi(FWRevName.c_str());

      if (tmpFwRev[fwIdx] > 0) {      // if combo FW, switch personality
        reg.write(0x2FB, 0);          // write command to switch the firmware
        hwc.usDelay().wait(5000000);  // wait for firmware to switch to complete
      }
      else
        break;
    }

    // combine Personality and FW Rev
    fwRev = 0;
    for (int fwIdx = 0; fwIdx < 2; ++fwIdx) {

      if (numPersonalities > fwIdx) {
        // std::cout << "\tFW " << fwIdx << ": " << tmpPersonality[fwIdx] << " " << tmpFwRev[fwIdx] << " " << tmpPersRev[fwIdx] << std::endl;
        if (tmpPersonality[fwIdx].size() > 12) {
          if ((tmpPersonality[fwIdx][10] == '0') && (tmpPersonality[fwIdx][11] == '9')) {
            fwRev |= ((tmpPersRev[fwIdx] & 0xff) << 24);
            fwRev |= ((tmpFwRev[fwIdx] & 0xff) << 16);
          }
          else {
            fwRev |= ((tmpPersRev[fwIdx] & 0xff) << 8);
            fwRev |= (tmpFwRev[fwIdx] & 0xff);
          }
        }
      }
    }
    // std::cout << "\tfwRev: 0x" << std::hex << fwRev << std::endl;
}


//--------------------------------------------------------------------------
void SV3DModule::writeABreg(Core::HWContext &hwc, unsigned int addr, unsigned int data)
{
  bool tx16Mode = false;
  writeABreg(hwc, addr, data, tx16Mode);    
}

void SV3DModule::writeABreg(Core::HWContext &hwc, unsigned int addr, unsigned int data, bool tx16Mode)
{
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(busA());
  reg.write(addr,data);
  if (!tx16Mode) {
    reg.setRegisterBus(busB());
    reg.write(addr,data);
  }
}

unsigned int SV3DModule::_readABreg(Core::HWContext &hwc, unsigned int addr)
{
  bool tx16Mode = false;
  return _readABreg(hwc, addr, tx16Mode);
}

unsigned int SV3DModule::_readABreg(Core::HWContext &hwc, unsigned int addr, bool tx16Mode)
{
  Core::Register &reg(hwc.getRegister());
  Cosmos::CpuTickTime tag1;
  reg.setRegisterBus(busA());
  unsigned int rval1(reg.read(addr));
  if (!tx16Mode) {
    reg.setRegisterBus(busB());
    unsigned int rval2(reg.read(addr));
    return rval1 | rval2;
  }
  else
    return rval1;
}

void SV3DModule::selfReset(Core::HWContext &hwc)
{
  bool tx16Mode = false;
  selfReset(hwc, tx16Mode);
}

void SV3DModule::selfReset(Core::HWContext &hwc, bool tx16Mode)
{
  if (!_parent.isConfigured())
    return; // Do not try to reset if parent is not properly configured.

  using namespace HELIOS::SV3D; // Set to BusA space.
  Core::Register &reg(hwc.getRegister());

  _readABreg(hwc,  GBL_STAT      /* 0x0102*/, tx16Mode);
  writeABreg(hwc, CFG_RST_DFLT  /* 0x02fe*/, 0x0, tx16Mode);

  _readABreg(hwc,  GBL_STAT      /* 0x0102*/, tx16Mode);
  writeABreg(hwc, DCV_HSTAT_CLR /* 0xfe36*/, 0xffffffff, tx16Mode);
  writeABreg(hwc, GBL_STAT_CLR  /* 0x0106*/, 0xffffffff, tx16Mode);
  writeABreg(hwc, RX_CORCLK_SRC /* 0x043f*/, 0x0, tx16Mode);

  _readABreg(hwc,  GBL_STAT      /* 0x0102*/, tx16Mode);

  Core::Resource allA(busA().getRsrcId());
  Core::Resource allB(busB().getRsrcId());

  reg.setResource(allA); // Point to all busA lanes.
  reg.write(TX_FORCE_ZERO /* 0x0584*/, 0xffff); // mask drive for all lanes
  reg.write(RX_REFCLK_SRC /* 0x043C*/, 0x1);
  if (!tx16Mode) {
    reg.setResource(allB); // Point to all busB lanes.
    reg.write(TX_FORCE_ZERO /* 0x0584*/, 0xffff); // mask drive for all lanes
    reg.write(RX_REFCLK_SRC /* 0x043C*/, 0x1);
  }

  reg.setResource(allA); // Point to all busA lanes.
  reg.write(RX_BWDTH_CTRL /* 0x0460*/, 0x2);
  reg.write(TX_DCYC_DIST  /* 0x0570*/, 0x4); // 50% duty cycle 
  reg.write(PAT_TXDIS_SEL /* 0x0334*/, 0x2); // Drive zeros with pattern not running.
  if (!tx16Mode) {
    reg.setResource(allB); // Point to all busB lanes.
    reg.write(RX_BWDTH_CTRL /* 0x0460*/, 0x2);
    reg.write(TX_DCYC_DIST  /* 0x0570*/, 0x4); // 50% duty cycle 
    reg.write(PAT_TXDIS_SEL /* 0x0334*/, 0x2); // Drive zeros with pattern not running.
  }

  // Set Module to:
  //  System 100MHz (sv3d external) clock
  //  500MHz data-rate to lower heat disapation in default condition.
  reg.setRegisterBus(busA());
  reg.write  (CLK_REF_FREQ  /* 0x0812*/, 100000); // System clock = 100Mhz
  reg.write  (CLK_REF_SRC   /* 0x0810*/, 0);      // Select external clock.
  reg.write  (CLK_SSC_ENAB  /* 0x0822*/, 0);      // Disable SSC
  reg.write64(SYS_DATA_RATE /* 0x0830*/, 5000000000LL); // 500MHz
  if (!tx16Mode) {
    reg.setRegisterBus(busB());
    reg.write  (CLK_REF_FREQ  /* 0x0812*/, 100000);
    reg.write  (CLK_REF_SRC   /* 0x0810*/, 0);
    reg.write  (CLK_SSC_ENAB  /* 0x0822*/, 0);      // Disable SSC
    reg.write64(SYS_DATA_RATE /* 0x0830*/, 5000000000LL);
  }

  writeABreg(hwc, CLK_CMT_CHG /* 0x0880*/, 0x0, tx16Mode); // * Commit all clock changes.

  // Reset the lane-to-lane delay values (coarse and fine) to their default state after a clock-commit
  // Needs double write for Cal values to take effect.
  reg.setResource(allA); // Point to all busA lanes.
  reg.write(TX_CRS_DELAY  /* 0x0552*/, 1);
  reg.write(TX_FIN_DELAY  /* 0x0550*/, -1);
  if (!tx16Mode) {
    reg.setResource(allB); // Point to all busB lanes.
    reg.write(TX_CRS_DELAY  /* 0x0552*/, 1);
    reg.write(TX_FIN_DELAY  /* 0x0550*/, -1);
  }

  reg.setResource(allA); // Point to all busA lanes.
  reg.write(TX_CRS_DELAY  /* 0x0552*/, HELIOS_COARSE_DELAY_DEFAULT); // Write coarse DriveOffset to default value
  reg.write(TX_FIN_DELAY  /* 0x0550*/, HELIOS_FINE_DELAY_DEFAULT);   // Write fine DriveOffset to default value
  if (!tx16Mode) {
    reg.setResource(allB); // Point to all busB lanes.
    reg.write(TX_CRS_DELAY  /* 0x0552*/, HELIOS_COARSE_DELAY_DEFAULT); // Write coarse DriveOffset to default value
    reg.write(TX_FIN_DELAY  /* 0x0550*/, HELIOS_FINE_DELAY_DEFAULT);   // Write fine DriveOffset to default value
  }

  reg.setResource(allA);
  reg.write(TX_VSWING  /* 0x0510*/, 20000); // Set default Vswing to 20mV
  if (!tx16Mode) {
    reg.setResource(allB);
    reg.write(TX_VSWING  /* 0x0510*/, 20000); // Set default Vswing to 20mV
  }

  Core::HwStatus::TagPtr tag(busB().getTag(0)); // REM SV3D_BUSY contains both BusA/B busy
  tag->append(Core::HwStatus::Event(busB().getStatusItem("SV3D_BUSY"), Core::HwStatus::IsClear), 2000000);
  hwc.usDelay() |= tag.get();
}

//--------------------------------------------------------------------------
