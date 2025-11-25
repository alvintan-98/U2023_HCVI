/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "RSGenerator.h" // First include to assure can compile standalone.

using namespace LTXC;
using RFSystem::RSGenerator;
using RFSystem::RSGenLimits;

//-------------------------------------------------------------------
namespace {
	class RSGenLookup {
		typedef std::map<std::string, RFSystem::RSGenLimits> RSGenTypeTable;
		RFSystem::RSGenLimits _defaultNull;
		RSGenTypeTable _knownGenTypes;

		RSGenLookup() {
			_knownGenTypes["SGS100A_6G_ATN_MOD"]  = RFSystem::RSGenLimits(-120.0, +25.0, 1e6, 6e9,     80e6, 400e-6);
			_knownGenTypes["SGS100A_12G"]         = RFSystem::RSGenLimits( -20.0, +25.0, 1e6, 12.75e9, 0.0,  400e-6);
			_knownGenTypes["SGS100A_12G_ATN"]     = RFSystem::RSGenLimits(-120.0, +25.0, 1e6, 12.75e9, 0.0,  400e-6);
			_knownGenTypes["SGS100A_12G_ATN_MOD"] = RFSystem::RSGenLimits(-120.0, +25.0, 1e6, 12.75e9, 80e6, 400e-6);
			_knownGenTypes["SGS100A_20G"]         = RFSystem::RSGenLimits(-100.0, +13.0, 1e6, 20e9,    0.0,  2e-3, 25e-3, true);
			_knownGenTypes["SGS100A_20G_ATN_MOD"] = RFSystem::RSGenLimits(-120.0, +25.0, 1e6, 20e9,    80e6, 2e-3, 25e-3, true);
			_knownGenTypes["SGS100A_40G_ATN_MOD"] = RFSystem::RSGenLimits(-120.0, +25.0, 1e6, 40e9,    80e6, 2e-3, 25e-3, true);
		}
		~RSGenLookup() {}
	public:
		static RSGenLookup &get() {
			static RSGenLookup *self(new RSGenLookup); // Compiler assure one time thread safe startup.
			return *self;
		}
		void registerGen(const std::string &name, const RFSystem::RSGenLimits &lim) {
			_knownGenTypes[name] = lim;
		}
		bool isValidType(const std::string &name) const {
			return _knownGenTypes.find(name) != _knownGenTypes.end();
		}
		const RFSystem::RSGenLimits &getLimits(const std::string &name) const {
			RSGenTypeTable::const_iterator itr(_knownGenTypes.find(name));
			if (itr != _knownGenTypes.end())
				return itr->second;
			return _defaultNull;
		}
	};
}

// Static limit methods
void RSGenerator::registerDefaultLimits(const std::string &genName, const RFSystem::RSGenLimits &lim)
{
	RSGenLookup::get().registerGen(genName, lim);
}

const RFSystem::RSGenLimits &RSGenerator::getDefaultLimits(const std::string &genName)
{
	return RSGenLookup::get().getLimits(genName);
}

//-------------------------------------------------------------------
RSGenLimits::RSGenLimits()
{
	minLevel = -1e-23, maxLevel = -1e-23;
	minFreq  = -1e-23, maxFreq  = -1e-23;
	minMod   =  0;
	dfltDelay = 0;
	attnDelay = 0;
	genOptions = 0;
}

RSGenLimits::RSGenLimits(double minDbm, double maxDbm, double minHz, double maxHz, 
						 double modMin, double dly, double atnDly, bool stacked) 
{
	minLevel = minDbm, maxLevel = maxDbm;
	minFreq  = minHz,  maxFreq  = maxHz;
	minMod   = modMin;
	dfltDelay = dly;
	attnDelay = atnDly;
	genOptions = 0;
	if (modMin > 0.1e-12) genOptions |= HasMod;
	if (atnDly > 0.1e-12) genOptions |= HasAttn;
	if (stacked)          genOptions |= IsStacked; // R&S special with 2 SG100 style modules operating as 1.
}

//-------------------------------------------------------------------
RSGenerator::RSGenerator(const Core::InstrumentInfo &iInfo, int id, const std::string &optName):
	Generator(iInfo, id, optName), _limits(getDefaultLimits(iInfo.getId().partName()))
	//_rsGen(atoi(iInfo.getId().serialNum().c_str())) 
{
	/*
	if (_limits.genOptions & RSGenLimits::IsStacked) {
		if (iInfo.getId().partName() == "SGS100A_20G") 
			_rsGen.connectTo20G();
		else
			_rsGen.connectToSGU();
	}
	*/
}

RSGenerator::~RSGenerator()
{
}

void RSGenerator::finalizeConfig()
{
}

void RSGenerator::sendCommand(Core::HWContext &hwc, int command, double d1, double d2)
{
	/*
	std::string rsltStr;
	if (command == RFS::FREQUENCY_AND_LEVEL) {
		if (d1 >= getMinFrequency() && d1 <= getMaxFrequency() &&
			d2 >= getMinLevel()     && d2 <= getMaxLevel()) {
			_rsGen.sendCommand((RFS::COMMAND)command, d1, d2, rsltStr);
			sendCommand(RFS::FAST_SYNC, 1e-20, 1e-20);
		}
		else if (d1 < getMinFrequency() || d1 > getMaxFrequency())
			std::cout<<"RF:RSGen Invalid SGMA generator frequency"
					 <<" Value "<<d1<<" Min "<<getMinFrequency()
					 <<" Max "<<getMaxFrequency()<<std::endl;
		else 
			std::cout<<"RF:RSGen Invalid SGMA generator level"
					 <<" Value "<<d2<<" Min "<<getMinLevel()
					 <<" Max "<<getMaxLevel()<<std::endl;
	*/
		/*
			//UTL_ReportError(UTL_ERR_INVALID_PARAMETER, , UTL_VOID, NO_SITES, 
			//"Value", FloatS(d1), "Min", FloatS(getMinFrequency()), 
			//"Max", FloatS(getMaxFrequency()), __FILE__, __LINE__);
		else
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator level", UTL_VOID, NO_SITES, 
							"Value", FloatS(d2), "Min", FloatS(getMinLevel()),
							"Max", FloatS(getMaxLevel()), __FILE__, __LINE__);
		*/
	/*
	}
	else if (command == RFS::MODULATION_OFF ||
			 command == RFS::MODULATION_ON) {
		_rsGen.sendCommand((RFS::COMMAND)command, d1, d2, rsltStr);
		sendCommand(RFS::FAST_SYNC);
	}
	else 
		_rsGen.sendCommand(command, d1, d2, rsltStr);
	*/
}

void RSGenerator::sendCommand(Core::HWContext&, const std::string &cmd)
{
	//_rsGen.sendCommand(cmd);
}
	
std::string RSGenerator::readResponse(Core::HWContext &hwc)
{
	return ""; //_rsGen.readResponse();
}

//-------------------------------------------------------------------
