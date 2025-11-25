/*
 * @file rfmux_source_api.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          08/23/2023           Source path selection done at the PortEXP driver is not quite right
 *                                                       because it does not include  maxlevel, PaPr and 2tone etc, so pass the user level to the RedDragon 
 *                                                       and RedDragon take care of compute the right path using overlay nominal path loss and get the right source path cal factors 
 *                                                       through the overlay mechanism.
 *@author Joao Mendes               06/20/2023           Implementation of SetAttenUser() API and source driver application
 *@author Venkat Kandasamy          01/08/2023           Created skeleton Idriver based on HMM.
 *
 */

#include "rfmux_config.h" // first include to assure can build standalone
#include "rfmux_source_api.h" // first include to assure can build standalone
#include "rfmux_module.h"
#include "rfmux_hardware.h"
#include "rfmux_cache_manager.h"
#include "UTLSerMapIterSupport.h" 
#include "rfmux_global_init.h"
#include "../support_lib/reddragon_support/idriver/RedDragonSupport.h"

using namespace LTXC;
using namespace RFMUX;
using namespace UTL;

namespace
{
    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::get()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_SOURCE_SUPPORT &RFMUX_SOURCE_SUPPORT::Get()
{
    static RFMUX_SOURCE_SUPPORT *self(new RFMUX_SOURCE_SUPPORT);
    return *self;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetUserLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_SOURCE_SUPPORT::GetUserLevel(int port, int tone)
{
    double userLevel = -200;
    port -= RFMUX_FIRST_PORT;
    int numOfPorts = (RFMUX_MAX_PORTS / 2);   
    if (port >= 0 &&
        port < numOfPorts &&
        tone < 2)
    {
        userLevel = m_user_level[port][tone];
    }
    return userLevel;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::SetUserLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_SOURCE_SUPPORT::SetUserLevel(int port, int tone, double value)
{
    port -= RFMUX_FIRST_PORT;
    int numOfPorts = (RFMUX_MAX_PORTS / 2);   
    if (port >= 0 &&
        port < numOfPorts &&
        tone < 2)
    {
        m_user_level[port][tone] = value; 
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetPortDsaListSplit()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::vector<double>& RFMUX_SOURCE_SUPPORT::GetPortDsaListSplit(const unsigned int moduleNum)
{
    return m_port_dsa_split[moduleNum];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::SetSplitModeConnectionState()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_SOURCE_SUPPORT::SetSplitModeConnectionState(const unsigned int moduleNum, const unsigned int moduleSection, const unsigned int moduleOutputLeg)
{
    std::pair<int, int> moduleInfo(moduleNum, moduleSection);
    if (m_ports_connected_split.find(moduleInfo) == m_ports_connected_split.end())
    {
        std::vector<bool> portsConnected (RFMUX_MOD_PORTS_PER_SECTION, false);
        m_ports_connected_split[moduleInfo] = portsConnected;
    }
    m_ports_connected_split[moduleInfo][moduleOutputLeg] = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::SetPortListSplit()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_SOURCE_SUPPORT::SetPortListSplit(const unsigned int moduleNum, const unsigned int moduleSection, const unsigned int portNum)

{
    std::pair<int, int> moduleInfo(moduleNum, moduleSection);
    if (m_port_list_split.find(moduleInfo) == m_port_list_split.end())
    {
        std::vector<int> portsConnected;
        m_port_list_split[moduleInfo] = portsConnected;
    }
    m_port_list_split[moduleInfo].push_back(portNum);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::ClearSplitModeCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_SOURCE_SUPPORT::ClearSplitModeCache()
{
    //clear split mode related caches
    for (int i = 0; i < RFMUX_PORT_MODULES; i++)
    {
        m_port_dsa_split[i].clear();
    }
    m_ports_connected_split.clear();
    m_port_list_split.clear();
    m_ref_port_map.clear(); 
} 

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::ClearUserLevelCache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_SOURCE_SUPPORT::ClearUserLevelCache()
{
    //clear split mode related caches
    for (int port = 0; port < (RFMUX_MAX_PORTS / 2); port++)
    {
        for(int tone = 0; tone < 2; tone++)
        {
            m_user_level[port][tone] = -200;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetSourceCalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_SOURCE_SUPPORT::GetSourceCalFactors(const int portNumber, const bool splitMode, const unsigned int sourcePath, const int genOpt, const bool adjOn, const double frequency)
{
    if(splitMode)
    {
    
        std::vector<double> dsaVals (RFMUX_MOD_PORTS_PER_SECTION, RFMUX_MODULE::RF_DSA_IGNORE);        
        RF_MODULE activeModNum = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portNumber);
        RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portNumber);
        std::pair<int, int> moduleInfo(activeModNum, modSection); 
        
        std::vector<int> activePorts;
        if(m_port_list_split.find(moduleInfo) != m_port_list_split.end())
            activePorts = m_port_list_split[moduleInfo];
        
        std::map<int , double> sourcePathGain;
        int ref_port = 0; 
        double ref_port_gain = -200;
        double group_level = -200;
	
        double extraAtten = 0.0;
        double maxUserLevel = -200;
        int maxUserLevelPort = -1;
        double refPortLevel = -200;
	
        for(int port : activePorts)
        {        
            int levelNum = 1;
            int toneMode = 1;
            double portGain = 0;
            double port_level = GetUserLevel(port, 0);
            double *cf_rfmux = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_SCALAR_SOURCE_PATH_GAIN, port/*port Number*/, 2/*Split*/, (int)sourcePath, toneMode, levelNum, adjOn, genOpt, (int)m_perfMode, frequency);
             
            if(!cf_rfmux)
            {
                char key[100];
                sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", port, 2, sourcePath, toneMode, levelNum, adjOn, genOpt, (int)m_perfMode);  
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid PortExp scalar source primary reference path gain calfactor", UTL_VOID, NO_SITES, "Port:Path:srcPath:Tone:Level:Adjacent:GenOpt:PerfMode", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
                return 0; 
            }
            
            portGain = sourcePathGain[port] = cf_rfmux[0];

            // Determine the PORTEXP Split reference port, which corresponds to path with most gain to determine group level. Then RD driver sets up to this ref Port, 
	    // and for the other non-ref split ports, the PORTEXP DSAs are used to attenuate to the desired level
            if ((port_level - portGain)  > group_level)
            {
                ref_port_gain = portGain;
                ref_port = port; 
                group_level =  port_level - portGain;
                refPortLevel = port_level;
            }

	    // store highest user level and corresponding port.
            if (port_level > maxUserLevel)
            {
                maxUserLevel = port_level;
                maxUserLevelPort = port;
            }
	    
        }

        /*
	   When running PORTEXP split with 4 ports of same RD ref port (ex. RF33 41 49 57), the Reddragon overlay port is passed down the highest user level of all PORTEXP split ports-
	   since in the beginning, driver cannot know which PORTEXP split port will be the reference port, as no path has been selected yet (which is required to retrieve calfactors). 
	   The RD driver receives four copies of the reference port (ex. 4 RF25 pins instead of RF33 41 49 57, and it avoids iterating through all redundantly by skipping after the
	   first iteration, and uses highest user level to make initial calculations.

       In almost all cases, PORTEXP Split Ref Port and highest user level port are the same. When the level difference between split ports is small, and the delta between PORTEXP
       Split Gain paths is at its largest (~1dB at 6GHz + few other freqs), we have this situation where the two are not the same, so the RD will set up for highest user level port,
       but use the path gain calfactor of the picked PORTEXP reference port, causing a general .5-1dB error accross all ports.
	 
	   To avoid this issue, we check for this special occasion where ref_port is not equal to maxUserLevelPort, and calculate this missing extra atten to apply to all PORTEXP DSAs
	   to compensate for this difference, resolving the .5-1dB offset.
	   
	   The alternative solution is to change how the driver passes down to RD the user level in PORTEXP Split to be the original FloatM userLevel instead of updatedLevels, and to 
	   have a loop sometime after path selection in RD driver that does not skip redundants, picks the reference port (by comparing FloatM userLevels to the st.overlayPorts passed 
	   down and calling overlay for calfactors) and then finally updating all related RD source variables (like expected_level and max_expected_level, etc) to reflect this change. 
	   This solution is more 'correct', but brings more bloat to the RD driver (especially having to re-update a bunch of already calculated values from before), and is also 
	   probably slower, as we need to iterate through all redundant pins every SetSource call, and might also have to fetch the PORTEXP source path gain calfactors twice since
	   gain is not determined until well into the RD SetSource routine (CHAPTER 3)- and is also prone to bugs, as we're modifying RD values what were populated 100s of lines before.
	   
	   This solution is much more focused and cleaner.
        */
        if (ref_port != maxUserLevelPort)
        {
            extraAtten = maxUserLevel - refPortLevel;
        }

       // cache Split Ref Port to be used when getting DUT DSA calfactors
       RFMUX_SOURCE_SUPPORT::Get().SetSourceSplitRefPort(ref_port);
       

       if (RFMUX_DRIVER::IsDebugPrintActive())
          RFMUX_DRIVER::GetDebugLog() << "RFMUX_SOURCE_SUPPORT::GetCalFactors SPLIT: REF_PORT=" << ref_port << ", REF_PORT_GAIN=" << ref_port_gain << ", REF_PORT_FREQ="<< frequency << ", REF_PORT_PATH=" << sourcePath << std::endl;

       for(int port : activePorts)
       {  
            double portGain = sourcePathGain[port];
            double port_level = GetUserLevel(port, 0);
            
            double dsa_comp = (port_level - portGain) - group_level - extraAtten;
            double selected_dsa_atten = GetSourceDsaCalfactorSplit(port, frequency, dsa_comp, 2/*split mode*/);
            
            if (selected_dsa_atten > RFMUX::RFMUX_MODULE::DSA_ATTEN_MAX)
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "DSA Attenuation Value is out of range");
    
            RF_PORT modOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN(port);
            dsaVals[modOutputLeg - 1] = selected_dsa_atten;
                        
            if (RFMUX_DRIVER::IsDebugPrintActive())
                RFMUX_DRIVER::GetDebugLog() << "RFMUX_SOURCE_SUPPORT::GetCalFactors SPLIT: PORT = " << port << ", DSACODE  = " << (selected_dsa_atten * 2) << std::endl;
       }
       
       m_port_dsa_split[activeModNum] = dsaVals;     
       return ref_port_gain;
   }
   else
   {
        int levelNum = 1;
        int toneMode = 1;
        double portGain = 0.0;
        double *cf_rfmux = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_SCALAR_SOURCE_PATH_GAIN, portNumber/*port Number*/, 1/*Mux*/, (int)sourcePath, toneMode, levelNum, adjOn, genOpt, (int)m_perfMode, frequency);

        if(!cf_rfmux)
        {
            char key[100];
            sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", portNumber, splitMode, sourcePath, toneMode, levelNum, adjOn, genOpt, (int)m_perfMode);  
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid PortExp scalar source primary reference path gain calfactor", UTL_VOID, NO_SITES, "Port:Path:srcPath:Tone:Level:Adjacent:GenOpt:PerfMode", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            return 0; 
        }
        
        portGain = cf_rfmux[0];
        
        double dsaStep = cacheMan.AttenUserDSA->GetUserAtten(portNumber);
        double dsa_offset = GetSourceDsaCalfactorMux(portNumber, frequency, dsaStep * 2, 1/*mux mode*/);
             
        if (RFMUX_DRIVER::IsDebugPrintActive())
           RFMUX_DRIVER::GetDebugLog() << "RFMUX_SOURCE_SUPPORT::GetCalFactors MUX: PORT=" << portNumber << ", REQ="<< frequency << ", PATH="<< sourcePath << ", GAIN =" << portGain <<", DSA=" << dsa_offset << std::endl;
        
        return portGain + dsa_offset;            
   }    
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetNominalCalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_SOURCE_SUPPORT::GetNominalCalFactors(const unsigned int portNum, const double frequency, const bool splitMode, bool refModeOnly)
{
    double userAtten = 0.0;
    if(!refModeOnly)
        userAtten = cacheMan.AttenUserDSA->GetUserAtten(portNum);
        
    return GetNominalPathLoss(frequency, splitMode, refModeOnly) - userAtten;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetSourceSplitRefPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns reference port if PORTEXP Split mode being used, or same port if mux mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RFMUX_SOURCE_SUPPORT::GetSourceSplitRefPort(int anyPortInSection)
{
    // figure out module # and module section from pin
    RF_MODULE activeModNum = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(anyPortInSection);
    RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(anyPortInSection);
    std::pair<int, int> moduleInfo(activeModNum, modSection);

    if (m_ref_port_map.find(moduleInfo) != m_ref_port_map.end())
        return m_ref_port_map[moduleInfo];

    return anyPortInSection;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::SetSourceSplitRefPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_SOURCE_SUPPORT::SetSourceSplitRefPort(int refPort)
{
    // figure out module # and module section from pin
    RF_MODULE activeModNum = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(refPort);
    RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(refPort);
    std::pair<int, int> moduleInfo(activeModNum, modSection);

    m_ref_port_map[moduleInfo] = refPort;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetSourceDsaCalfactorSplit()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_SOURCE_SUPPORT::GetSourceDsaCalfactorSplit(const unsigned portNum, const double frequency, const double dsaComp, const bool splitMode)
{
    double* cf_srcDSA = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, portNum/*port Number*/, 1 /*mux vs split - always 1 for now*/, 5, 0, 0, 0, 0, 0, frequency);
    if(!cf_srcDSA)
    {
        char key[100];
        sprintf(key,"%d:%d:%d", portNum, splitMode, 5);  
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid PortExp scalar source dsa calfactor", UTL_VOID, NO_SITES, "Port:MuxOrSplit:DSANumber", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
        return 0; 
    }   

    double dsaIndex(0);
	int totalDsaCode = 64;
	for (int i = 0; i < totalDsaCode; i++)
	{
		if (dsaComp >= cf_srcDSA[i])
		{
			//find the closet dsa code            
			int leftIndex = i - 1;
			int rightIndex = i + 1;
			double distFromRight = 200;
			double distFromLeft = 200;
			double distFromCenter = 200;

			distFromCenter = std::abs(dsaComp - cf_srcDSA[i]);
			if (rightIndex < totalDsaCode)
				distFromRight = std::abs(dsaComp - cf_srcDSA[rightIndex]);
				
			if (leftIndex >= 0)
				distFromLeft = std::abs(dsaComp - cf_srcDSA[leftIndex]);

			if (distFromCenter < distFromRight && distFromCenter < distFromLeft)
				dsaIndex = i;
			else if (distFromRight < distFromCenter && distFromRight < distFromLeft)
				dsaIndex = rightIndex;
			else if (leftIndex >= 0)
				dsaIndex = leftIndex;
				
			break;
		}
	}

    // returns dsa attenuation to program
    return (dsaIndex / 2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetSourceDsaCalfactorMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_SOURCE_SUPPORT::GetSourceDsaCalfactorMux(const unsigned portNum, const double frequency, const int dsaStep, const bool splitMode)
{
    if (dsaStep < 0 || dsaStep > 63)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid User DSA Step for source", UTL_VOID, NO_SITES, "Instrument", StringS("PORTEXP"), "Min DSA Step", IntS(0), "Max DSA Step", IntS(64), "Selected DSA Step", IntS(dsaStep), __FILE__, __LINE__);
        return 0.0;
    }

    if (dsaStep == 0)
        return 0.0;

    double* cf_srcDSA = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, portNum/*port Number*/, 1/*Mux or Split - always 1 for now*/, 5, 0, 0, 0, 0, 0, frequency);
    if(!cf_srcDSA)
    {
        char key[100];
        sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", portNum, splitMode, 5, 0, 0, 0, 0, 0);  
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid PortExp mux mode source DSA calfactor", UTL_VOID, NO_SITES, "Port:MuxOrSplit:DSANumber", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
        return 0; 
    }   

    return cf_srcDSA[dsaStep];
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_SOURCE_SUPPORT::GetSourceCalFactorDelta()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RFMUX_SOURCE_SUPPORT::GetSourceCalFactorDelta(int portNum, double freq, double userLevel, bool linearity, bool nominal, bool isSplitMode, double userDSA, int sourcePath, unsigned genOpt)
{
    double rfmuxGain = 0;
    if (nominal)
    {
        return 0.0;
    }
    else
    {
        int levelNum = 1;
        int toneMode = 1;
        int adjOn = 0;

        if (RFMUX_DRIVER::IsDebugPrintActive())
        {
            RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SOURCE_SETUP::getMuxPathLoss Cal keys: "
                                        << " factor = " << RFMUX_SCALAR_SOURCE_PATH_GAIN
                                        << " RFMUX Port = " << portNum
                                        << " RFMUX Path = " << (isSplitMode  == true ? 2 : 1)
                                        << " RD Source Path = " << sourcePath
                                        << " ToneMode = " << toneMode
                                        << " LevelNum = " << levelNum
                                        << " AdjOn = " << adjOn
                                        << " GenOpt = " << genOpt
                                        << " Freq = " << freq
                                        << std::endl;
        }

       double *cf_rfmux = RFMUX_HARDWARE::get().GetCalObj()->Get(RFMUX_SCALAR_SOURCE_PATH_DELTA_GAIN, portNum/*port Number*/, isSplitMode ? 2: 1/*Mux or Split*/, sourcePath, toneMode, levelNum, adjOn, /*genOpt*/1, linearity ? 0 : 1, freq);
       if (!cf_rfmux)
        {
            char key[100];
            sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", portNum, isSplitMode ? 2 : 1, sourcePath, toneMode, levelNum, adjOn, genOpt, linearity ? 0 : 1);  
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid portexp scalar source delta gain calfactor", UTL_VOID, NO_SITES, "Port:Path:srcPath:Tone:Level:Adjacent:GenOpt:PerfMode", StringS(key), "Frequency", FloatS(freq), __FILE__, __LINE__);
            return 0;        
        }        
        rfmuxGain = cf_rfmux[0];
     
        if (RFMUX_DRIVER::IsDebugPrintActive())
        {
            RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SOURCE_SETUP::getMuxPathLoss: RFMuxPortNum = " << portNum << ", RFMuxGain = " << rfmuxGain << std::endl;
        }
    }
    //retun the delta from the RedDragon reference channel
    return (rfmuxGain);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SOURCE_SETUP::SetSourcePath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_SOURCE_SETUP::SetSourcePath(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value, FloatM1D& updatedLevels)
{
    if(RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SOURCE_SETUP::SetSourcePath()" << std::endl;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const UTL_RF_SOURCE_STRUCT &st = (const UTL_RF_SOURCE_STRUCT &)value;
    bool isPMESplit = GlobalInit::get().setupMgr->IsPMESplit();
    bool isMultiTone = GlobalInit::get().setupMgr->IsMultiTone();
    std::map<std::pair<int, int>, double> ref_level_split;
    
    int numPins = pins.GetNumPins();
    updatedLevels.Resize(numPins);    

    // loop pins
    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_level1(st.Level1, i_pin);
    utl_IRFloatM1DIter i_level2(st.Level2, i_pin); 
    // updated FloatM1D for Level1, which will be passed down to base driver
    utl_IRWFloatM1DIter i_UpdatedLevel1(updatedLevels, i_pin);
        
    //clear split mode related caches, if any
    RFMUX_SOURCE_SUPPORT::Get().ClearSplitModeCache();
        
    RFMUX_SOURCE_SUPPORT::Get().ClearUserLevelCache();
    
    //////////////////////////////////////////////////
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const utl_PinSRec &psrec(*i_pin);
        const int portChan(psrec.GetBoardChannel());
        RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan);

        //if base pin, save level selected to populate updatedLevel (#3)
        if (portChan < RFMUX_FIRST_PORT)
        {    
            //if reference port being used, switch PME module back to bypass
            if (portChan >= 25 && portChan <= 32)
            {    
                RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan+8);
                RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan+8);
                RFMUX_MODULE* mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);

                if (mod)
                    mod->setModSectionInput(hwc, modSection, RF_MUX_BYPASS);
            }
            continue;
        }
        
        RFMUX_SOURCE_SUPPORT::Get().SetUserLevel(portChan, 0, *i_level1);
        
        if(isMultiTone)
            RFMUX_SOURCE_SUPPORT::Get().SetUserLevel(portChan, 1, *i_level2);

        RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan);
        RFMUX_MODULE *mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);
        RF_PORT modOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN(portChan);
        

        if (!mod)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PORTEXP Module supporting this RF pin not found in the system", UTL_VOID, NO_SITES, "Pin Number", IntS(portChan), "Module Number", EnumS<RF_MODULE>(moduleUsed), __FILE__, __LINE__);
            return false;
        }

        // set PORTEXP switches if not split
        if (!isPMESplit)
            mod->setModSectionMux(hwc, modSection, modOutputLeg);

        if (RFMUX_DRIVER::IsDebugPrintActive())
            RFMUX_DRIVER::GetDebugLog() << "->Selected module #" << (int)moduleUsed << ", Module Output#" << modOutputLeg << " for RF" << portChan << "." << std::endl;

        double userDSA = cacheMan.AttenUserDSA->GetUserAtten(portChan);

        if (!isPMESplit)
        {   
            mod->setDSA(hwc, modSection, modOutputLeg, userDSA);
        }
        else 
        {
            if (st.MaxLevel == UTL_VOID)     
            {   
                RFMUX_SOURCE_SUPPORT::Get().SetPortListSplit(moduleUsed, modSection, portChan);
                RFMUX_SOURCE_SUPPORT::Get().SetSplitModeConnectionState(moduleUsed, modSection, modOutputLeg - 1);
                
                std::pair<int, int> moduleInfo(moduleUsed, modSection);
                if (ref_level_split.find(moduleInfo) == ref_level_split.end())
                {     
                    ref_level_split[moduleInfo] = *i_level1;
                }
                else
                {
                    double ref_level = ref_level_split[moduleInfo];
                    if (*i_level1 > ref_level)
                        ref_level_split[moduleInfo] = *i_level1;
                }          
            }
        }
    } // end i_pin

    //In case MaxLevel used then populate PortListSplit cache with the loaded sites
    if (isPMESplit && st.MaxLevel != UTL_VOID)
    {
        ref_level_split.clear();
        int numPins = pins.GetNumPins();
        Sites sites(LoadedSites);
        for (SiteIter siteItr(sites.Begin()); !siteItr.End(); ++siteItr)
        {
            SITE const site(siteItr.GetValue());
            for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
            {
                utl_PinSRec const &psrec(pins.GetFilteredPinRec(site, pinIdx));    
                RF_PORT port = (RF_PORT)psrec.GetBoardChannel();
                if (port < RFMUX_FIRST_PORT)
                    continue;
                 
                double level1 = st.Level1[site][pinIdx]; 
                RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(port);  
                RF_PORT modOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN(port);
                RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(port);
                
                RFMUX_SOURCE_SUPPORT::Get().SetPortListSplit(moduleUsed, modSection, port);
                RFMUX_SOURCE_SUPPORT::Get().SetSplitModeConnectionState(moduleUsed, modSection, modOutputLeg - 1);
                RFMUX_SOURCE_SUPPORT::Get().SetUserLevel(port, 0, level1);
        
                if(isMultiTone)
                    RFMUX_SOURCE_SUPPORT::Get().SetUserLevel(port, 1, st.Level2[site][pinIdx]);
                    
                std::pair<int, int> moduleInfo(moduleUsed, modSection);
                if (ref_level_split.find(moduleInfo) == ref_level_split.end())
                {     
                    ref_level_split[moduleInfo] = level1;
                }
                else
                {
                    double ref_level = ref_level_split[moduleInfo];
                    if (level1 > ref_level)
                        ref_level_split[moduleInfo] = level1;
                }                                       
            }
        }
    }
    
    //////////////////////////////////////////////////
    // assign determined RD levels to updatedLevels FloatM1D to pass to base system for PME SPLIT
    if(isPMESplit)
    {
        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            const utl_PinSRec &psrec(*i_pin);
            const int portChan(psrec.GetBoardChannel());
            if (portChan < RFMUX_FIRST_PORT)
                continue;
                  
            RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan);  
            RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan);
            
            std::pair<int, int> moduleInfo(moduleUsed, modSection);
            double ref_level = -200;
            if (ref_level_split.find(moduleInfo) != ref_level_split.end())
            {     
                ref_level = ref_level_split[moduleInfo];
            }
            else
            {
                ref_level = *i_level1;
            }
            
            *i_UpdatedLevel1 = ref_level;
        }   
    }
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SOURCE_SETUP::SetSourcePathSplit()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_SOURCE_SETUP::SetSourcePathSplit()
{
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    SPLIT_CONNECT_STATE modules_info = RFMUX_SOURCE_SUPPORT::Get().GetPortsConnectedSplit();
    
    for(auto module : modules_info)
    {
        //get module section / module obj for this specific group
        RF_MODULE moduleUsed = (RF_MODULE)(module.first.first);
        RFMUX_MODULE *mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);
        RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)(module.first.second);
        
        
        if (!mod)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PORTEXP Module not found in the system", UTL_VOID, NO_SITES, "Module Number", EnumS<RF_MODULE>(moduleUsed), __FILE__, __LINE__);
            return false;
        }
        
        std::vector<bool> portsConnected = module.second;
        std::vector<double> dsaVals = RFMUX_SOURCE_SUPPORT::Get().GetPortDsaListSplit(moduleUsed);
        if(dsaVals.empty())
              dsaVals.resize(RFMUX_MOD_PORTS_PER_SECTION, 0.0);        
        
        mod->setModSectionSplit(hwc, modSection, portsConnected, dsaVals);     
    } 
    return true;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SOURCE_SETUP::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_SOURCE_SETUP::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    int const numPins(pins.GetNumPins());
    FloatM1D overlayPorts(numPins);
    const UTL_RF_SOURCE_STRUCT &st = (const UTL_RF_SOURCE_STRUCT &)value;
    bool isPMESplit = GlobalInit::get().setupMgr->IsPMESplit();
    bool isRDSplit = GlobalInit::get().setupMgr->IsSplit();
    std::map<int, int> activeResources;
    
        
    //When Split mode enable, loop through LoadedSites instead of ActiveSites
    Sites sites((isRDSplit) ? LoadedSites :ActiveSites);
    for (SiteIter siteItr(sites.Begin()); !siteItr.End(); ++siteItr)
    {
        SITE const site(siteItr.GetValue());
        for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
        {
            utl_PinSRec const &psrec(pins.GetFilteredPinRec(site, pinIdx));
            RF_PORT port = (RF_PORT) psrec.GetBoardChannel();
            const int portResource = psrec.GetResource();
                  
            if (port < RFMUX_FIRST_PORT)
            {
                overlayPorts[site][pinIdx] = -1; // base ports 1 to 32
            }
            else
            {
                overlayPorts[site][pinIdx] = port; // overlay ports 33 to 64
                activeResources[portResource] = port;
            }
        }
    }
    
    RFMUX_SOURCE_SUPPORT::Get().m_perfMode = st.Performance;
    
    FloatM1D updatedLevels;
    if(SetSourcePath(pins, value, updatedLevels))
    {
        RFMUX_DRIVER::get().GetOverlayResourceMap().CacheActiveResources(activeResources);
      
        // Call RD SetSource
        Xfer_PROPERTY_STRUCT_PINML::Write(pins, UTL_RF_SOURCE_STRUCT(st.Task, isPMESplit?updatedLevels : st.Level1, st.Frequency1, st.Level2, st.Frequency2, st.Performance, st.Path , st.MaxLevel, isPMESplit, overlayPorts, st.CheckForInterpolation, st.SourceLevelMode));

        if(isPMESplit)
            SetSourcePathSplit();
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_FREQUENCY_TONE_1::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_FREQUENCY_TONE_1::GetConstraints(double& mini, double& maxi) const
{
    mini = 10.0e6; 
    maxi = 8.5e9; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_FREQUENCY_TONE_2::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_FREQUENCY_TONE_2::GetConstraints(double& mini, double& maxi) const
{
    mini = 10.0e6; 
    maxi = 8.5e9; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_LEVEL_TONE_1::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_LEVEL_TONE_1::GetConstraints(double& mini, double& maxi) const
{
    mini = -174; 
    maxi = 19; 
}

void UTL_RFMUX_PR_LEVEL_TONE_1::Get(const utl_IPinML& pins, FloatM1D& value)
{
    int numPins = pins.GetNumPins();
    value.Resize(numPins);
    bool native_port = true;
    utl_IPinMLIter i_pin;    
    utl_IRWFloatM1DIter i_value(value, i_pin);

    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const utl_PinSRec &psrec(*i_pin);
        const int portChan(psrec.GetBoardChannel());
        if(portChan >= RFMUX_FIRST_PORT)
        {
            
            *i_value = RFMUX_SOURCE_SUPPORT::Get().GetUserLevel(portChan, 0);
             native_port = false;  
        }
    }
    if(native_port)
        Xfer_PinBase::Get(pins, value);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_LEVEL_TONE_2::GetConstraints()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_LEVEL_TONE_2::GetConstraints(double& mini, double& maxi) const
{
    mini = -174; 
    maxi = 19; 
}

void UTL_RFMUX_PR_LEVEL_TONE_2::Get(const utl_IPinML& pins, FloatM1D& value)
{
    int numPins = pins.GetNumPins();
    value.Resize(numPins);
    bool native_port = true;
    utl_IPinMLIter i_pin;    
    utl_IRWFloatM1DIter i_value(value, i_pin);

    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const utl_PinSRec &psrec(*i_pin);
        const int portChan(psrec.GetBoardChannel());
        if(portChan >= RFMUX_FIRST_PORT)
        {
            
            *i_value = RFMUX_SOURCE_SUPPORT::Get().GetUserLevel(portChan, 1);
             native_port = false;  
        }
    }
    if(native_port)
        Xfer_PinBase::Get(pins, value);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_LEVEL_CONSTRAINTS::Validate()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_LEVEL_CONSTRAINTS::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_LEVEL_CONSTRAINTS::Validate()" << std::endl;  
    
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_LEVEL_CONSTRAINTS::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_LEVEL_CONSTRAINTS::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_LEVEL_CONSTRAINTS::Read()" << std::endl;  
    
    Xfer_PROPERTY_STRUCT_PINML::Read(pins, value);
}
