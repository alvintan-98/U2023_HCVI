/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "InstrOptCap.h"

using namespace LTXC;
using namespace Cosmos;
using namespace Phoenix;

namespace
{
    Cosmos::CapImpl::CallbackToken tVerbose("Verbose",   "Turn on verbose messages on SMC transactions.");
    
    // ------------------
    // Instrument Specific
    // ------------------
    Cosmos::CapImpl::CallbackToken tInstName    ("INSTSPEC.InstName",  "Set/Get active instrument name.");
    Cosmos::CapImpl::CallbackToken tParamName   ("INSTSPEC.ParamName", "Set/Get active parameter name.");
    Cosmos::CapImpl::CallbackToken tIntVal      ("INSTSPEC.IntVal",    "Set/Get int value for active instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tDoubleVal   ("INSTSPEC.DoubleVal", "Set/Get double value for active instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tBoolVal     ("INSTSPEC.BoolVal",   "Set/Get bool value for active instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tStringVal   ("INSTSPEC.StringVal", "Set/Get string value for active instrument and parameter.");

    Cosmos::CapImpl::CallbackToken tInstrNum    ("INSTSPEC.InstrNum",  "Get instruments quantity.");
    Cosmos::CapImpl::CallbackToken tNdx         ("INSTSPEC.Ndx",       "Set index of instrument, parameter, choice.");
    Cosmos::CapImpl::CallbackToken tInstrNdxName("INSTSPEC.InstrNdxName",  "Get instrument name by index.");

    Cosmos::CapImpl::CallbackToken tParamNum    ("INSTSPEC.ParamNum",  "Get parameters quantity for specified instrument.");
    Cosmos::CapImpl::CallbackToken tParamNdxName("INSTSPEC.ParamNdxName",  "Get parameter name by index for specified instrument.");
    Cosmos::CapImpl::CallbackToken tParamLbl    ("INSTSPEC.ParamLbl",  "Get label for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tParamCtrlTp ("INSTSPEC.ParamCtrlTp",  "Get control type for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tMinIntVal   ("INSTSPEC.MinIntVal",    "Get min allowed int value for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tMaxIntVal   ("INSTSPEC.MaxIntVal",    "Get max allowed int value for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tMinDblVal   ("INSTSPEC.MinDblVal",    "Get min allowed double value for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tMaxDblVal   ("INSTSPEC.MaxDblVal",    "Get max allowed double value for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tChoiceNum   ("INSTSPEC.ChoiceNum",    "Get number of choices for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tChoiceNdxName("INSTSPEC.ChoiceNdxName",  "Get choice by index for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tMinValSet   ("INSTSPEC.MinValSet",  "Get min value set flag for specified instrument and parameter.");
    Cosmos::CapImpl::CallbackToken tMaxValSet   ("INSTSPEC.MaxValSet",  "Get max value set flag for specified instrument and parameter.");

    // -----------
    // Preferences
    // -----------
    Cosmos::CapImpl::CallbackToken tDLogUseTargetInSim   ("PREFERENCES.DLogUseTargetInSim",  "Set/Get bool value for DLogUseTargetInSim preferences option.");

    Cosmos::Mutex _myMutex(__FILE__);
    bool gbl_DLogUseTargetInSim (false);

    SMCGuiOptionsFactory _SMCFactory;
}

SMCGuiOptionsFactory::SMCGuiOptionsFactory():
	CapFactory("DCV.GUIOPTIONS"), _verbose(false)
{
	// Factories main responsibilty is to register the tokens at instantiation time.
	add(new Cosmos::CapFactoryBCallback<SMCGuiOptionsFactory> (tVerbose,this, &SMCGuiOptionsFactory::setVerbose,0));

	// ------------------
	// Intrument Specific
	// ------------------
	// set instrument name
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tInstName, this, &SMCGuiOptionsDriver::setInstName, &SMCGuiOptionsDriver::getInstName));
	// set parameter name
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tParamName, this, &SMCGuiOptionsDriver::setParameterName, &SMCGuiOptionsDriver::getParameterName));
	// set/get int value
	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tIntVal,this,&SMCGuiOptionsDriver::SetIntValue,&SMCGuiOptionsDriver::GetIntValue));
	// set/get double value
	add(new Cosmos::CapDriverDCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tDoubleVal,this,&SMCGuiOptionsDriver::SetDoubleValue,&SMCGuiOptionsDriver::GetDoubleValue));
	// set/get bool value
	add(new Cosmos::CapDriverBCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tBoolVal,this,&SMCGuiOptionsDriver::SetBoolValue,&SMCGuiOptionsDriver::GetBoolValue));
	// set/get bool value
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tStringVal,this,&SMCGuiOptionsDriver::SetStringValue,&SMCGuiOptionsDriver::GetStringValue));

	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tInstrNum, this, NULL, &SMCGuiOptionsDriver::GetNumInst));
	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tNdx, this, &SMCGuiOptionsDriver::SetNdx, NULL));
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tInstrNdxName,this,NULL,&SMCGuiOptionsDriver::GetInstrNdxName));

	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tParamNum, this, NULL, &SMCGuiOptionsDriver::GetNumParam));
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tParamNdxName,this,NULL,&SMCGuiOptionsDriver::GetParamNdxName));
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tParamLbl,this,NULL,&SMCGuiOptionsDriver::GetParamLabel));
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tParamCtrlTp,this,NULL,&SMCGuiOptionsDriver::GetParamCtrlTp));
	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tMinIntVal,this,NULL,&SMCGuiOptionsDriver::GetMinIntValue));
	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tMaxIntVal,this,NULL,&SMCGuiOptionsDriver::GetMaxIntValue));
	add(new Cosmos::CapDriverDCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tMinDblVal,this,NULL,&SMCGuiOptionsDriver::GetMinDoubleValue));
	add(new Cosmos::CapDriverDCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tMaxDblVal,this,NULL,&SMCGuiOptionsDriver::GetMaxDoubleValue));
	add(new Cosmos::CapDriverICallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tChoiceNum, this, NULL, &SMCGuiOptionsDriver::GetNumChoices));
	add(new Cosmos::CapDriverSCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tChoiceNdxName,this,NULL,&SMCGuiOptionsDriver::GetChoiceNdxName));
	add(new Cosmos::CapDriverBCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tMinValSet,this,NULL,&SMCGuiOptionsDriver::IsMinValueSet));
	add(new Cosmos::CapDriverBCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tMaxValSet,this,NULL,&SMCGuiOptionsDriver::IsMaxValueSet));

	// -----------
	// Preferences
	// -----------
	add(new Cosmos::CapDriverBCallback<SMCGuiOptionsDriver,SMCGuiOptionsFactory>(tDLogUseTargetInSim,this,&SMCGuiOptionsDriver::SetDLogUseTargetInSim, &SMCGuiOptionsDriver::GetDLogUseTargetInSim));






#if defined(DEBUG)
	std::cerr<<"DCV.GUIOPTIONS CapConnection registered."<<std::endl;
#endif
}

void SMCGuiOptionsFactory::setVerbose(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	_verbose = val;
#ifdef LOG_OUTPUT
	std::cout<<" Driver:"<<this<<", VerboseMode "<<(_verbose?"enabled":"disabled")<<std::endl;	
#endif
}

SMCGuiOptionsDriver *SMCGuiOptionsFactory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	SMCGuiOptionsDriver *dvr = static_cast<SMCGuiOptionsDriver*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new SMCGuiOptionsDriver(*this, _instSprecOptions));
	return dvr;
}

void SMCGuiOptionsFactory::doInit (Cosmos::CapContext&)
{
    _instSprecOptions.ReadInstrSpecOptions();
}

void SMCGuiOptionsFactory::doReset(Cosmos::CapContext&)
{
#ifdef LOG_OUTPUT
	std::cout<<"Reseting SMC"<<std::endl;
#endif

	// Put your simulator reset code here.
}

//////////////////////////////////////////////////////////////////////

SMCGuiOptionsDriver::SMCGuiOptionsDriver(SMCGuiOptionsFactory &parent, InstrSpecOptions& instSpecOpt):
	CapDriver(parent)
    , m_instSpecOpt(instSpecOpt)
    , m_iNdx(-1)
{
}

SMCGuiOptionsDriver::~SMCGuiOptionsDriver()
{
}
// -----------
// Preferences
// -----------
void SMCGuiOptionsDriver::SetDLogUseTargetInSim(const Cosmos::Token &token, bool val, Cosmos::CapContext &ccxt, bool whatsthis)
{
    Cosmos::Mutex::Lock lock(_myMutex);
    gbl_DLogUseTargetInSim = val;

#ifdef LOG_OUTPUT
    std::cout << "set DLogUseTargetInSim is " << val << std::endl;
#endif
}

void SMCGuiOptionsDriver::GetDLogUseTargetInSim(const Cosmos::Token &token, bool &val, Cosmos::CapContext &ccxt)
{
    Cosmos::Mutex::Lock lock(_myMutex);
    val = gbl_DLogUseTargetInSim;

#ifdef LOG_OUTPUT
    std::cout << "get DLogUseTargetInSim is " << val << std::endl;
#endif
}



// -----------
// Options
// -----------
void SMCGuiOptionsDriver::setInstName(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
	m_strInstName = sVal;

#ifdef LOG_OUTPUT
	std::cout << "setInstName: instrument name is " << sVal << std::endl;
#endif
}

void SMCGuiOptionsDriver::getInstName(const Cosmos::Token&, std::string& sVal, Cosmos::CapContext&)
{
	sVal = m_strInstName;

#ifdef LOG_OUTPUT
	std::cout << "getInstName: instrument name is " << sVal << std::endl;
#endif
}

void SMCGuiOptionsDriver::setParameterName(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
	m_strParameterName = sVal;

#ifdef LOG_OUTPUT
	std::cout << "setParameterName: parameter name is " << sVal << std::endl;
#endif
}

void SMCGuiOptionsDriver::getParameterName(const Cosmos::Token&, std::string& sVal, Cosmos::CapContext&)
{
	sVal = m_strParameterName;

#ifdef LOG_OUTPUT
	std::cout << "getParameterName: parameter name is " << sVal << std::endl;
#endif
}

void SMCGuiOptionsDriver::SetIntValue(const Cosmos::Token& token, int val, Cosmos::CapContext& cxt, bool)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.SetIntValue(m_strInstName, m_strParameterName, val);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is set to " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetIntValue(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.GetIntValue(m_strInstName, m_strParameterName, val);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetMinIntValue(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt)
{
    bool bSet = m_instSpecOpt.IsMinValueSet(m_strInstName, m_strParameterName);
	if (m_strInstName != "" && m_strParameterName != "" && bSet)
	{
		val = m_instSpecOpt.GetMinIntValue(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " min value is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
		if (!bSet)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Min value is not set for parameter " << m_strParameterName << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetMaxIntValue(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt)
{
    bool bSet = m_instSpecOpt.IsMaxValueSet(m_strInstName, m_strParameterName);
	if (m_strInstName != "" && m_strParameterName != "" && bSet)
	{
		val = m_instSpecOpt.GetMaxIntValue(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " max value is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
		if (!bSet)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Max value is not set for parameter " << m_strParameterName << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetMinDoubleValue(const Cosmos::Token& token, double& val, Cosmos::CapContext& cxt)
{
    bool bSet = m_instSpecOpt.IsMinValueSet(m_strInstName, m_strParameterName);
	if (m_strInstName != "" && m_strParameterName != "" && bSet)
	{
		val = m_instSpecOpt.GetMinDoubleValue(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " min value is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
		if (!bSet)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Min value is not set for parameter " << m_strParameterName << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetMaxDoubleValue(const Cosmos::Token& token, double& val, Cosmos::CapContext& cxt)
{
    bool bSet = m_instSpecOpt.IsMaxValueSet(m_strInstName, m_strParameterName);
	if (m_strInstName != "" && m_strParameterName != "" && bSet)
	{
		val = m_instSpecOpt.GetMaxDoubleValue(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " max value is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
		if (!bSet)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Max value is not set for parameter " << m_strParameterName << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetNumInst(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt)
{
    vector<string> arrInstr = m_instSpecOpt.GetInstruments();
    val = arrInstr.size();
#ifdef LOG_OUTPUT
    std::cout << "Instruments quantity is: " << val << std::endl;
#endif
}

void SMCGuiOptionsDriver::SetNdx(const Cosmos::Token& token, int val, Cosmos::CapContext& cxt, bool)
{
    if (val < 0)
    {
#ifdef LOG_OUTPUT
        std::cout << "ERROR: Index cannot be negative!" << std::endl;
#endif
    }
    else
    {
        m_iNdx = val;
#ifdef LOG_OUTPUT
        std::cout << "Index is set to: " << val << std::endl;
#endif
    }
}

void SMCGuiOptionsDriver::GetInstrNdxName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
    if (m_iNdx < 0)
    {
#ifdef LOG_OUTPUT
        std::cout << "ERROR: Instrument index cannot be negative!" << std::endl;
#endif
    }
    else
    {
        vector<string> arrInstr = m_instSpecOpt.GetInstruments();
        sVal = arrInstr[m_iNdx];
#ifdef LOG_OUTPUT
        std::cout << "Instrument name for index " << m_iNdx << "is: " << sVal << std::endl;
#endif
    }
    m_iNdx = -1;
}

void SMCGuiOptionsDriver::GetNumParam(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt)
{
    if (m_strInstName != "")
    {
        vector<string> arrParams = m_instSpecOpt.GetParameters(m_strInstName);
        val = arrParams.size();
#ifdef LOG_OUTPUT
        std::cout << "Parameters quantity for instrument " << m_strInstName << " is: " << val << std::endl;
#endif
    }
    else
    {
#ifdef LOG_OUTPUT
        std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
    }
}

void SMCGuiOptionsDriver::GetParamNdxName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	if (m_strInstName != "" && m_iNdx >= 0)
	{
        vector<string> arrParams = m_instSpecOpt.GetParameters(m_strInstName);
        sVal = arrParams[m_iNdx];
#ifdef LOG_OUTPUT
        std::cout << "Parameter name for index " << m_iNdx << "is: " << sVal << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_iNdx < 0)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument index cannot be negative!" << std::endl;
#endif
        }
	}
    m_iNdx = -1;
}

void SMCGuiOptionsDriver::GetNumChoices(const Cosmos::Token& token, int& val, Cosmos::CapContext& cxt)
{
    if (m_strInstName != "" && m_strParameterName != "")
    {
        vector<string> arrChoices = m_instSpecOpt.GetChoices(m_strInstName, m_strParameterName);
        val = arrChoices.size();
#ifdef LOG_OUTPUT
        std::cout << "Choices quantity for instrument " << m_strInstName << 
            "and parameter" << m_strParameterName << " is: " << val << std::endl;
#endif
    }
    else
    {
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
		if (m_iNdx < 0)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Choice index cannot be negative!" << std::endl;
#endif
        }
    }
}

void SMCGuiOptionsDriver::GetChoiceNdxName(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	if (m_strInstName != "" && m_strParameterName != "" && m_iNdx >= 0)
	{
        vector<string> arrChoices = m_instSpecOpt.GetChoices(m_strInstName, m_strParameterName);
        sVal = arrChoices[m_iNdx];
#ifdef LOG_OUTPUT
        std::cout << "Choice name for index " << m_iNdx << "is: " << sVal << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
		if (m_iNdx < 0)
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Choice index cannot be negative!" << std::endl;
#endif
        }
	}
    m_iNdx = -1;
}

void SMCGuiOptionsDriver::SetDoubleValue(const Cosmos::Token&, double val, Cosmos::CapContext&, bool)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.SetDoubleValue(m_strInstName, m_strParameterName, val);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is set to " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetDoubleValue(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.GetDoubleValue(m_strInstName, m_strParameterName, val);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::SetBoolValue(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.SetBoolValue(m_strInstName, m_strParameterName, val);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is set to " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::IsMinValueSet(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = false;
	if (m_strInstName != "" && m_strParameterName != "")
	{
		val = m_instSpecOpt.IsMinValueSet(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " min value set to " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::IsMaxValueSet(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = false;
	if (m_strInstName != "" && m_strParameterName != "")
	{
		val = m_instSpecOpt.IsMaxValueSet(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " max value is set to " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}


void SMCGuiOptionsDriver::GetBoolValue(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.GetBoolValue(m_strInstName, m_strParameterName, val);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is " << val << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::SetStringValue(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.SetStringValue(m_strInstName, m_strParameterName, sVal);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is set to " << sVal << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetStringValue(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		m_instSpecOpt.GetCharValue(m_strInstName, m_strParameterName, sVal);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " is " << sVal << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetParamLabel(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		sVal = m_instSpecOpt.GetParameterLabel(m_strInstName, m_strParameterName);
#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " the label is " << sVal << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}

void SMCGuiOptionsDriver::GetParamCtrlTp(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	if (m_strInstName != "" && m_strParameterName != "")
	{
		ControlTypes type = m_instSpecOpt.GetParameterControlType(m_strInstName, m_strParameterName);
        if (type == eCheckbox)
            sVal = "Checkbox";
        else if (type == eChoicebox)
            sVal = "Choicebox";
        else if (type == eText)
            sVal = "Text";
        else if (type == eSpinbox)
            sVal = "Spinbox";
        else if (type == eInteger)
            sVal = "Integer";
        else if (type == eFloat)
            sVal = "Float";
        else
            sVal = "";

#ifdef LOG_OUTPUT
		std::cout << "For instrument " << m_strInstName << " parameter " << 
			m_strParameterName << " the control type is " << sVal << std::endl;
#endif
	}
	else
	{
		if (m_strInstName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Instrument name is not set!" << std::endl;
#endif
        }
		if (m_strParameterName == "")
        {
#ifdef LOG_OUTPUT
            std::cout << "ERROR: Parameter name is not set!" << std::endl;
#endif
        }
	}
}



