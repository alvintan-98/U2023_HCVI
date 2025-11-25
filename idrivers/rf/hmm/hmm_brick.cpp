/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "hmm_brick.h" // first include to assure can compile standalone.
#include "hmm_driver.h"
#include "hmm_constants.h"
#include "derived/registers/HMM_BRICK.h"
#include "include/dev/UTLRFCommon.h"
#include "instrument_generic/generic/Instrument.h"

extern int ev_i_am_utlrt;

using namespace UTL;
using namespace LTXC;
using namespace mmWave_HMM;

//-----------------------------------------------------------------------------------------------
HMM_BRICK::HMM_BRICK(Xseries::RF_ModuleSupportBoard &msb, int i):
	RFSystem::MsbBrick(msb, i, "HMM")
{
}

HMM_BRICK::~HMM_BRICK()
{
}

void HMM_BRICK::finalizeConfig()
{
	const Core::Instrument::InstrModList &modList(getInstrInfo().getInstr().getModules());
	for(unsigned int i(0); i < modList.size(); ++i) {
		Core::InstrumentModule *mod(modList[i]);
		if (mod == &getConfigMod()) continue; // MSB Brick module.

		LTXC::Xseries::RF_BrickModule *bMod(dynamic_cast<LTXC::Xseries::RF_BrickModule*>(mod));
		if (bMod) {
			setMsbModule(new HMM_MODULE(*bMod));
			_portIds.push_back(bMod->getModNum());
		}
	}
}

RFSystem::MsbModule* HMM_BRICK::getMuxModule(int id) const
{
	return 0; // HMM does not contain Mux modules.
}

int HMM_BRICK::getMuxId(int id) const
{
	return -1; // HMM does not contain Mux modules.
}

HMM_MODULE* HMM_BRICK::getPortModule(int id) const 
{
	id -= RF_MODULE_1;
	if ((id >= 0) && (id < (int)_portIds.size()))
		return dynamic_cast<HMM_MODULE *>(getMsbModule(_portIds[id]));
	return 0;
}

int HMM_BRICK::getPortId(int id) const
{
	for(unsigned int i(0); i < _portIds.size(); ++i) 
		if (_portIds[i] == id)
			return RF_MODULE_1 + i;
	return -1;
}

void HMM_BRICK::initialize(Core::HWContext &hwc)
{ // For program startup.
}

void HMM_BRICK::shutdown(Core::HWContext &hwc)
{ // For program shutdown.
}

void HMM_BRICK::reset(LTXC::Core::HWContext&, bool full)
{
	using namespace LTXC::Xseries_HMM::BIG;
    // only on restart tester
	if (!ev_i_am_utlrt)
	{
		// reset FPGA
        WriteReg16(MSB::CSR, BIT(15));
        if (!using_sim) Cosmos::MicroSecDelay(1000);

		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		// dummy ADC read
		ReadADC(hwc, 0);

		// reset all modules
		WriteReg16(MSB::MOD_BWR_CFG, 0x007F);
		WriteReg16(PORT::REV_RST_BCAST, BIT(15));
		if (!using_sim) Cosmos::MicroSecDelay(1000);
	}

	// full reset
	if (full)
	{
		ProbeModules();
	}
  // partial reset
	else
	{
        const Core::Instrument::InstrModList &modList(getInstrInfo().getInstr().getModules());
	    for(unsigned int i(0); i < modList.size(); ++i) {
            Core::InstrumentModule *mod(modList[i]);
            if (mod == &getConfigMod()) continue; // MSB Brick module.

            LTXC::Xseries::RF_BrickModule *bMod(dynamic_cast<LTXC::Xseries::RF_BrickModule*>(mod));
            if (bMod) {
		HMM_MODULE *hmm_mod(0);
                hmm_mod = new HMM_MODULE(*bMod);
                hmm_mod->Reset(false);
                delete hmm_mod;
            }
	    }
	}
}

bool HMM_BRICK::ProbeModules()
{

	constexpr bool ok(true);

	return ok;
}

double HMM_BRICK::readMonitor(Core::HWContext& hwc, int monitor, double wait)
{
	// debug
  if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"HMM_BRICK::ReadMonitor(monitor="<<monitor<<")"<<std::endl;

  // make measurement
  double voltage = ReadADC(hwc, (unsigned short)monitor);

  // convert to current in A
  if (monitor == RF_BRICK_P10V_GALI)
    voltage /= 2.0;

  // return value
  return voltage;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_BRICK::ReadADC()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double HMM_BRICK::ReadADC(Core::HWContext &hwc, const unsigned short input)
{
  // debug
  if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"HMM_BRICK::ReadADC(input="<<input<<")"<<std::endl;

  return 0;
}

void HMM_BRICK::WriteReg16(const unsigned short address, const unsigned short value)
{

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getConfigMod().getRegBus());
	reg.write(address, value);
}

unsigned short HMM_BRICK::ReadReg16(const unsigned short address, const unsigned short sim_value)
{
	if (using_sim) return sim_value;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getConfigMod().getRegBus());
	return reg.read(address); // Base RegBus object from xseries_config does proper # of reads.
}

void HMM_BRICK::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"HMM_Brick"<<getBrickId();
	if (!getName().empty()) ostr<<":"<<getName();
	ostr<<", "<<getId()
		<<std::endl;
	std::string noffs(offs+" ");
	for(auto itr(_msbModMap.begin()), etr(_msbModMap.end()); itr != etr; ++itr) {
        itr->second->dump(hwc,ostr,noffs);
        /*		ostr<<noffs;
		if (itr->second->getConfigMod().isPortMod()) ostr<<"Port"<<getPortId(itr->second->getModuleId())<<":";
		ostr<<"Mod"<<itr->second->getModuleId();
		if (!itr->second->getName().empty()) ostr<<":"<<itr->second->getName();
		ostr<<", "<<itr->second->getId()
        <<std::endl; */
	}
}

//-----------------------------------------------------------------------------------------------
