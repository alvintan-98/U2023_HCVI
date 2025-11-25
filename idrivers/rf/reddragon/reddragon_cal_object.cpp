/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_cal_object.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_driver.h"
#include "rf/reddragon/reddragon_properties.h"
#include "rf/reddragon/reddragon_cal_object.h"
#include "rf/reddragon/reddragon_config.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
                

// fff support
#include "dev/UTLFocusFrequencySupport.h"

// plugin support
#include "UnisonPlugin.h"
#include "UTLErrorHandler.hxx"

// /vobs/lc-comp
#include "testerbus/manager/TesterBusIf.h"


using namespace UTL;

// c++
#include <iterator>
#include <fstream>
#include <sstream>
#include <iomanip> // std::setw
#include <memory>
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE REDDRAGON
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
    const int MULTIS_MAX_DERIVS = 5;  //Multiport S-Parameters on RedDragon, possible Derivation Path "Length"; i.e. 1-3, 3-5 = 2 paths; max of 5 per ALB config
  
    // Warning: index is enum RD_FFF_MODE thus array must be in sync with enum
    static std::string const RD_FFF_MODE_STR[REDDRAGON::RD_FFF_MODE_NUM] = {
        "RF_SETUP_SOURCE      ",
        "RF_SETUP_MEASURE     ",
        "RF_SETUP_NOISE       ",
        "RF_SETUP_VECTOR      ",
        "RF_SETUP_VECTOR_PORT2",
        "RF_SETUP_SWEPT       ",
        "RF_SETUP_SWEPT_PORT2 ",
        "RF_SOURCE_MOD        "
    };

    struct CAL_FACTORS
    {
        std::string name;
        int         num_keys;
        int         num_values;
    };

    CAL_FACTORS CalFactors[] = {
        // CALFACTOR                                                       # KEYS #FACTORS  KEY1     : KEY2     : KEY3     : KEY4     : KEY5     : KEY6     : KEY7     : KEY8     : RF FREQUENCY
        //----------------------------------------------------------------   ----  -------  --------   --------   --------   --------   --------   --------   --------   --------   ------------
        {"SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN",                           6,   1}, // PORT     : Path     : Tone     : GenOpt   : Level    : ???      : 0        : 0        : RF FREQUENCY
        {"SCALAR_SOURCE_DELTA_RF_DSA_GAIN",                                     3, 128}, // PORT     : DSANum   : Input    : 0        : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"SCALAR_SOURCE_DELTA_RF_PA_GAIN",                                      2, 256}, // PORT     : Level    :          :          :          :          :          :          : RF FREQUENCY
        {"SCALAR_SOURCE_DELTA_RF_GEN_GAIN",                                     3,   1}, // GenOpt   : Path     : GenLvlNum:          :          :          :          :          : RF FREQUENCY
        {"SCALAR_MEASURE_PATH_ABS_GAIN",                                        8,   1}, // PORT     : RFPATH   : RFDiscri : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY
        {"SCALAR_MEASURE_RF_DSA_DELTA_GAIN",                                    4, 128}, // PORT     : RFPATH   : RFDiscri : RFDSA    : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"SCALAR_MEASURE_IF_DSA_DELTA_GAIN",                                    8, 128}, // MODULE   : IFDSA    : 0        : IFDiplex : IFFilter : MSBFilter: DIGFilter: DIGConv  : 0 (FREQUENCY)
        {"SCALAR_MEASURE_IF_FREQ_DELTA_GAIN",                                   8,1000}, // MODULE   : IFDSA    : IFDiplex : IFFilter : MSBDSA   : MSBFilter: DIGFilter: DIGConv  : RF FREQUENCY
        {"NOISE_MEASURE",                                                       2,   4}, // PORT     : LO Side  : 0        : 0        : 0        : 0        : 0        : 0        : RF FREQUENCY
        {"NOISE_SOURCE_AND_MEASURE",                                            2,   2}, // ??       : ??       : ??       : 0        : 0        : 0        : 0        : 0        : ??
        {"NOISE_SOURCE",                                                        1,   2}, // PORT     :          :          :          :          :          :          :          : RF FREQUENCY
        {"VECTOR_ONE_PORT_ERROR_TERM",                                          2,   6}, // PORT     : PATH     :          :          :          :          :          :          : RF FREQUENCY
        {"VECTOR_TWO_PORT_ERROR_TERM",                                          4,  12}, // PORT1    : PORT 2   : PATH     : PATH 2   :          :          :          :          : RF FREQUENCY
        {"SWEPT_ONE_PORT_ERROR_TERM",                                           4,   6}, // PORT     : PATH     : STEPIDX1 : STEPIDX2 :          :          :          :          : RF CENTER FREQUENCY
        {"SWEPT_TWO_PORT_ERROR_TERM",                                           6,  12}, // PORT1    : PORT 2   : PATH     : PATH 2   : STEPIDX1 : STEPIDX2 :          :          : RF CENTER FREQUENCY
        {"AWG_MODULATION",                                                      4,   5}, // PORT     :GEN ID    : AWGFILTER: AWGType  :          :          :          :          : RF FREQUENCY
        {"NOISE_SOURCE_GAMMA",                                                  1,   2}, // PORT     :          :          :          :          :          :          :          : RF FREQUENCY
        {"NOISE_MEASURE_GAMMA",                                                 1,   2}, // PORT     :          :          :          :          :          :          :          : RF FREQUENCY
        {"MODULATION_CW_CORRECTION",                                            3,   1}, // PORT     : SRC PATH : ??       :          :          :          :          :          : RF FREQUENCY
        {"MODULATION_CW_MSR_CORRECTION",                                        2,4000}, // PORT     : SRC PATH :          :          :          :          :          :          : RF FREQUENCY
        {"EXTERNAL_SOURCE",                                                     1,   1}, // Level    :          :          :          :          :          :          :          : RF FREQUENCY
    };
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::REDDRAGON_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_CAL_OBJECT::REDDRAGON_CAL_OBJECT(int num_bricks, int firstPort) : UTL_CAL_OBJECT("RED_DRAGON", REDDRAGON_COEFFICIENT_NUM, 0), _num_bricks(num_bricks), _firstPort(firstPort), _num_generators(REDDRAGON_GENERATORS), _num_dig_channels(REDDRAGON_DIG_CHANNELS)
{
	_debug = getenv("REDDRAGON_DEBUG_CAL_OBJECT");
	
	if (_debug) 
	  Debug("REDDRAGON_CAL_OBJECT::REDDRAGON_CAL_OBJECT(%d)\n", REDDRAGON_COEFFICIENT_NUM);
	for (int i = 0 ; i < REDDRAGON_COEFFICIENT_NUM ; i++)
	{
		myCalFactorDescriptors[i].name = CalFactors[i].name;
		myCalFactorDescriptors[i].numOfKeys = CalFactors[i].num_keys;
		myCalFactorDescriptors[i].numValues = CalFactors[i].num_values;
	}
	myCalDataObject = new UTL_CAL_DATA(REDDRAGON_COEFFICIENT_NUM, this);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::~REDDRAGON_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_CAL_OBJECT::~REDDRAGON_CAL_OBJECT()
{
	if (_debug) 
	  Debug("REDDRAGON_CAL_OBJECT::~REDDRAGON_CAL_OBJECT()\n");
	for (int i = 0; i < myNumCalFactors; i++)
		myCalFactorDescriptors[i].name.clear();
	myCalFactorDescriptors.clear();
	delete myCalDataObject;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::SetupCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS REDDRAGON_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS scope, PinML ports, BoolS use_service_fff, BoolS use_default_fff)
{
    return SetupCalObject(scope, ports, use_service_fff, use_default_fff, false);
}

BoolS REDDRAGON_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS scope, PinML ports, BoolS use_service_fff, BoolS use_default_fff, BoolS use_incremental_fff)
{
    if (_debug) 
        Debug("REDDRAGON_CAL_OBJECT::SetupCalObject(scope=%d, use_service_fff=%d, use_default_fff=%d)\n", (int)scope, (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F');

    BoolS flag = false; 
    switch (scope) {
    case RF_CALIBRATION_FULL_CAL: {
        myCalDataObject->ClearCalData();
        break;
    }
    case RF_CALIBRATION_SMART_CAL: {
        flag = fileExist(myCalDataObject->calfilename);
        break;
    }
    case RF_CALIBRATION_RESUME_CAL: // Not supported on RedDragon
    default:
        flag = false;
        break;
    }

    //Use ports to determine which brick(s) are selected
    if(ports != UTL_VOID){
        bool brickOneUsed = false;
        bool brickTwoUsed = false;
        
        utl_IPinML ipins = UTL_GetInternalPinML(ports);
        utl_IPinMLIter ipinsIter;
        
        for(ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++) {
            RF_PORT portInst = (RF_PORT)((*ipinsIter).GetBoardChannel());
            int brick = (int) REDDRAGON_BRICK_PORT(portInst);
            
            if (brick == 1 && !brickOneUsed) brickOneUsed = true;
            else if (brick == 2 && !brickTwoUsed) brickTwoUsed = true;
            
            if(brickOneUsed && brickTwoUsed) break;
        }
        
        
        this->_num_bricks = brickOneUsed + brickTwoUsed; 
        int portNum = brickOneUsed ? 1 : (brickTwoUsed ? 2 : 0);
        this->_firstPort = portNum;
        if(_debug){
            Debug("REDDRAGONCALOBJ - _num_bricks:%d , _firstPort: %d", this->_num_bricks, this->_firstPort);
        }
    }

    // Now read the frequency files either user specified or default file
    createFFFMaps(use_service_fff, use_default_fff, use_incremental_fff);

    return flag;
}

void REDDRAGON_CAL_OBJECT::setup_TwoPort(
    const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, 
    int port,
    double freqToStore, 
    bool needInterpolation, 
    double freqToStoreForInterpolation)
{
    bool isSwept;
    if(data->mode == "RF_SETUP_SWEPT")
        isSwept = true;
    else 
        isSwept = false; //isVector 
        
    int optionalPort = data->optPort;
    if (_debug)
    {
        Debug("RF_SETUP_VECTOR\t Port: %d Port: %d\n", port, optionalPort);
        //std::cout << "RF_SETUP_VECTOR: Port " << data->port << " optionalPort " << optionalPort << "\n";            
    }

    // 1 port is required to be calibrated for optional 2 port
    if (isSwept)
        AddToMap(port, data, RD_FFF_RF_SETUP_SWEPT); // 1 port //freqtostore = 0 for all swept 
    else
    {
        AddToMap(port, freqToStore, RD_FFF_RF_SETUP_VECTOR); // 1 port
    }
    
    if (needInterpolation && !isSwept) 
    {
      AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR);
    }
    
    PortList pListA, pListB;
    
    if (optionalPort != invalid_port) 
    { // 2 port version            
         //Handle "ALL" vs. specific ports by using loop and building the PortLists accordingly
         if (port==0) //ALL
         {
            for(int i=32;i>0; --i)
                pListA.push_front(i);
         }
         else if (port != invalid_port)
            pListA.push_front(port);

         if (optionalPort==0) //ALL
         {
            for(int i=32;i>0; --i)
                pListB.push_front(i);
         }
         else if (optionalPort != invalid_port)
            pListB.push_front(optionalPort);
         
         for (PortList::const_iterator portAIter(pListA.begin()), pEnd(pListA.end()); portAIter != pEnd; ++portAIter) 
         {
            port = *portAIter;

            for (PortList::const_iterator portBIter(pListB.begin()), pEnd(pListB.end()); portBIter != pEnd; ++portBIter) 
            {
                optionalPort = *portBIter; 
                
                //Restrictions to Multi-S are same QPM and cross brick
                if ( port % 2 != optionalPort % 2 )  //cross brick
                    continue;
                
                if ( port % 8 == optionalPort % 8 )  //same QPM
                    continue;
            
                bool isDirect = REDDRAGON::REDDRAGON_SUPPORT::IsDirectV2PCalPair(port, optionalPort);  //Check for direct cal, if direct no need for Multi-S derivations
            
                if (!isDirect)
                {
                   
                   multiS_DerivationPath(data, port, optionalPort, freqToStore, needInterpolation, freqToStoreForInterpolation); 
                    
            
                } //isDirect.... Port pair is a direct cal, Multi-S derivation not required
                else
                { 
                    for (PortList::const_iterator ptr(portPairsBase[port].begin()), pEnd(portPairsBase[port].end()); ptr != pEnd; ++ptr) 
                    {
                        int const port2(*ptr);
        
                        if (optionalPort && optionalPort != port2)
                            continue; // the focus freq data for the optional port is not "ALL", do not add all port options
        
                        if (_debug) Debug("\tV2P: Direct AddToMap Ports %d & %d\n", port, port2);

                        
                        if(isSwept)
                        {
                            AddToMap(port, data, RD_FFF_RF_SETUP_SWEPT_PORT2, port2);
                            if (optionalPort) // the focus freq data for the optional port is not "ALL", we need to add the opposite orientation to the 2-port swept map
                                AddToMap(port2, data, RD_FFF_RF_SETUP_SWEPT_PORT2, port);
                            
                            AddToMap(port2, data, RD_FFF_RF_SETUP_SWEPT); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
                        }
                        else
                        {
                            AddToMap(port, freqToStore, RD_FFF_RF_SETUP_VECTOR_PORT2, port2);
        
                            AddToMap(port2, freqToStore, RD_FFF_RF_SETUP_VECTOR); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
                        }
                        
                        if (needInterpolation && !isSwept) 
                        {
                            AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR_PORT2, port2);
                            if (optionalPort)
                                AddToMap(port2, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR_PORT2, port);
                            AddToMap(port2, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR);
                        }//needInterpolation
                    }
                }
            } //For portListB
        }//For portListA    
    }//!invalid_port
    
}//setup_TwoPort()


void REDDRAGON_CAL_OBJECT::multiS_DerivationPath(
    const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data,  
    int port,
    int optionalPort,
    double freqToStore, 
    bool needInterpolation, 
    double freqToStoreForInterpolation)
{

    bool isSwept = data->mode == "RF_SETUP_SWEPT";
    
    if (_debug) Debug("\tV2P: Derivation Required!\n");
                            
    std::vector<int> pathMarkers[MULTIS_MAX_DERIVS][32];  //Map that tracks the possible derivations paths  
    for (int i = 0; i<MULTIS_MAX_DERIVS; ++i)  //Initialize the map
    {
        for (int p = 0; p<32; ++p)
            pathMarkers[i][p].push_back(-1);
    }
                        
    PortList derivList[MULTIS_MAX_DERIVS];
  
    bool foundDeriv = false;
    int derivLoop = 0;
    while (!foundDeriv && derivLoop < MULTIS_MAX_DERIVS)
    {
        if (_debug) Debug("\tV2P: Deriv Path search derivLoop ** %d\n", derivLoop);
        
        PortList pList;
        if (derivLoop)
            pList= derivList[derivLoop-1];  //Next derivation level in we scan the prior port's Direct Cal list
        else
            pList= portPairsBase[port];     //Start with the first port's Direct Cal list

        //Scan the Derived Pairs, populate the list, check for desired port before breaking
        // The outerPort list is derivation layer[derivLoop]
        // The innerPort list is derivation layer[derivLoop+1], which is a flattened list of the outerPort's Direct Cal list
        for (PortList::const_iterator portOuterIter(pList.begin()), pEnd(pList.end()); portOuterIter != pEnd; ++portOuterIter) 
        {
            int const outerPort(*portOuterIter);
            PortList innerPortList = portPairsBase[outerPort];

            for (PortList::const_iterator portIter(innerPortList.begin()), pEnd(innerPortList.end()); portIter != pEnd; ++portIter)
            {
                int const pPair(*portIter);
                //add to the running list, align with derivation order
                derivList[derivLoop].push_front(pPair);
                pathMarkers[derivLoop][pPair-1].push_back(outerPort-1) ; //Breadcrumb trail to map how deriv port got added

                if (pPair == optionalPort)
                {
                    foundDeriv = true;
                    break;
                }
            }//For... inner port list
                                        
            derivList[derivLoop].sort();
            derivList[derivLoop].unique(); //If we already mapped that port once, don't include it again
            
            if (foundDeriv)
                break;
            
        }///For... outer port list
        
        if (!foundDeriv)
            ++derivLoop;
    }
                    
    //Now figure out the path to get there
    if (foundDeriv)
    {
        if (_debug) Debug("\tV2P: Found Deriv List, mapping path for ports %d & %d\n", port, optionalPort);
    
        PortList derivPath;
        derivPath.push_front(optionalPort); //The last port is the optPort
        int matchPort = optionalPort;
        for(int derivPathIter = derivLoop; derivPathIter >=0; --derivPathIter)
        {
            //For each level of derivation, find the matching port from the direct cal path and walk it backwards
            PortList pList2;
            if (derivPathIter)
                pList2= derivList[derivPathIter-1];
            else
                pList2= portPairsBase[matchPort];
                
            //Remove any previously used ports as possible derivation ports, this avoids circling back to a previous port
            for (PortList::const_iterator portIter(derivPath.begin()), pEnd(derivPath.end()); portIter != pEnd; ++portIter) 
            {
                int const pRem(*portIter);
                pList2.remove( pRem ); 
            }
            
            //Scan the Derived Pairs, populate the list, check for desired port before breaking
            bool matchFound = false;  //By logic we should never NOT find the match, but let's be sure
            for (PortList::const_iterator portIter(pList2.begin()), pEnd(pList2.end()); portIter != pEnd; ++portIter) 
            {
                int const pDerived(*portIter);
                //Always look back to the direct cal path to find the match
                for (PortList::const_iterator portIter2(portPairsBase[pDerived].begin()), pEnd(portPairsBase[pDerived].end()); portIter2 != pEnd; ++portIter2) 
                {
                    int const pDirect(*portIter2);
                    std::vector<int>::iterator markerIter = find (pathMarkers[derivPathIter][matchPort-1].begin(), pathMarkers[derivPathIter][matchPort-1].end(), pDerived-1);
                    if (pDirect == matchPort && markerIter != pathMarkers[derivPathIter][matchPort-1].end())
                    {
                        matchFound = true;
                        derivPath.push_front(pDerived);
                        
                        break;
                    }       
                }
            
                if (_debug) Debug("\t\tV2P: Deriv Path mapping, derivLoop ** %d ; Port %d maps to Port %d ?? %s\n", derivPathIter, matchPort, pDerived, matchFound ? "T" : "F" );
                
                if (matchFound)
                {
                    matchPort = pDerived;
                    break;    
                }                     
            }//look for matchPort
        
            if (!matchFound)
            {
                std::ostringstream stm;
                stm << "REDDRAGON: VECTOR 2-PORT, invalid pairs " << port << " & " << optionalPort;
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, stm.str().c_str());
            }
            
        } //end for... derivPathIter
    
        std::vector<int> derivPathVector;
        derivPath.push_front(port); //The first port is the starting port
        //Bang through the path, contiguous entries are port pairs required for derivation.  Get rid of forward_list and use regular vector
        for (PortList::const_iterator portIter(derivPath.begin()), pEnd(derivPath.end()); portIter != pEnd; ++portIter) 
        {
            derivPathVector.push_back(*portIter);
        }
        
        int szOf = derivPathVector.size();
        for (int d=0; d<szOf-1; ++d)
        {                            
            int portA = derivPathVector[d];
            int portB = derivPathVector[d+1];
            
            if (_debug) Debug("\t\tV2P: Port %d to Port %d requires derivation Direct Cal Port %d to Port %d\n", port, optionalPort, portA, portB);
            
            //1-->2
            REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, port, optionalPort, portA);
            REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, port, optionalPort, portB);        
            
            if (isSwept)
            {
                AddToMap(portA, data, RD_FFF_RF_SETUP_SWEPT_PORT2, portB);
                AddToMap(portB, data, RD_FFF_RF_SETUP_SWEPT_PORT2, portA);
                AddToMap(portB, data, RD_FFF_RF_SETUP_SWEPT);
            }//Swept
            else
            {
                AddToMap(portA, freqToStore, RD_FFF_RF_SETUP_VECTOR_PORT2, portB);
                AddToMap(portB, freqToStore, RD_FFF_RF_SETUP_VECTOR_PORT2, portA);
                
                AddToMap(portB, freqToStore, RD_FFF_RF_SETUP_VECTOR); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
            }//Vector
            
            if (needInterpolation && !isSwept) 
            {
                AddToMap(portA, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR_PORT2, portB);
                AddToMap(portB, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR_PORT2, portA);
                AddToMap(portB, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR);
            }//needInterpolation
            
        }//Port Iterative derivPath
        
        //Also add the path that requires the derivation
        if(isSwept)
        {
            AddToMap(port,         data, RD_FFF_RF_SETUP_SWEPT_PORT2, optionalPort);
            AddToMap(optionalPort, data, RD_FFF_RF_SETUP_SWEPT_PORT2, port);
            AddToMap(optionalPort, data, RD_FFF_RF_SETUP_SWEPT);
        }//swept 
        else
        {
            AddToMap(port,         freqToStore, RD_FFF_RF_SETUP_VECTOR_PORT2, optionalPort);
            AddToMap(optionalPort, freqToStore, RD_FFF_RF_SETUP_VECTOR_PORT2, port);
            
            AddToMap(optionalPort, freqToStore, RD_FFF_RF_SETUP_VECTOR);
        }//vector 

        if (needInterpolation && !isSwept) 
        {
            AddToMap(port,         freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR_PORT2, optionalPort);
            AddToMap(optionalPort, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR_PORT2, port);
            AddToMap(optionalPort, freqToStoreForInterpolation, RD_FFF_RF_SETUP_VECTOR);
        }//needInterpolation
        
        //Now flip the orientation of derivation and stuff optPort->port
        std::vector<int> innerList = REDDRAGON::REDDRAGON_SUPPORT::RetrieveDerivationPath(isSwept, port, optionalPort);
        szOf = innerList.size();    
        if (szOf>=3 && szOf <=6)
        {                                
            //2-->1
            for (int d=szOf-1; d>=1; --d)
            {                            
                int portA = innerList[d]  +1;
                int portB = innerList[d-1]+1;
                if (_debug) Debug("\t\tV2P: Port %d to Port %d requires derivation Direct Cal Port %d to Port %d\n", optionalPort, port, portA, portB);

                REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, optionalPort, port, portA);
                REDDRAGON::REDDRAGON_SUPPORT::PopulateDerivationPath(isSwept, optionalPort, port, portB);
            }
        }
    }
    else //!foundDeriv... invalid pairing, report to user
    {
        //Only report in the event that port is specified as opposed to 'ALL'
        if (data->port && data->optPort)  //ALL=0 
        {
            std::ostringstream stm;
            stm << "REDDRAGON: VECTOR 2-PORT, invalid pairs " << port << " & " << optionalPort;
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, stm.str().c_str());
        }
    }
}//multiS_DerivationPath()


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::createFFFMaps()
// NOTE: Use local version of FFFMap called RD_FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_CAL_OBJECT::createFFFMaps(BoolS use_service_fff, BoolS use_default_fff)
{
    createFFFMaps(use_service_fff, use_default_fff, false);
}

void REDDRAGON_CAL_OBJECT::createFFFMaps(BoolS use_service_fff, BoolS use_default_fff, BoolS use_incremental_fff)
{
  if (_debug)
    Debug("REDDRAGON_CAL_OBJECT::createFFFMaps(use_service_fff=%d, use_default_fff=%d, use_incremental_fff=%d)\n", (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F', (bool)use_incremental_fff ? 'T' : 'F');

  // number of records
  int num_records = 0;

  // user file
  std::string const default_fff("DEFAULT_REDDRAGONCALCFG.csv");
  std::string path("/ltx/testers/");
  path += getenv("LTX_TESTER");
  path += "/calfiles/";
  if (!use_service_fff && !use_default_fff && !use_incremental_fff) // normal user mode
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true);

  // default file
  if (num_records == 0 || use_default_fff)
  {
    CopyFFF(default_fff);
    std::string fff = path + default_fff;
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true); // num_records is reset
  }

  // diag file
  if (!use_service_fff && !use_incremental_fff)
  {
    std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("reddragon");
    std::string fff = diagTaskPaths[0];
    fff += "/REDDRAGONCalibration_RFCALCFG.csv";
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str()); // num_records is incremented
  }

  // service file
  if (use_service_fff)
  {
    std::string service_fff("SERVICE_REDDRAGONCALCFG.csv");
    CopyFFF(service_fff);
    std::string fff = path + service_fff;
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true); // num_records is reset
  }
  
  if (use_incremental_fff)
  {
    std::string incremental_fff("INCREMENTAL_REDDRAGONCALCFG.csv");
    CopyFFF(incremental_fff);
    std::string fff = path + incremental_fff;
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true); // num_records is reset
  }

  // Put files for DCV automation onto tester if they don't exist
  CopyDcvAutomation();
  CopyHutAutomation();
  
  // debug
  bool DEBUG_FFFMAPS(!!getenv("RD_DEBUG_FFFMAPS"));
  if (DEBUG_FFFMAPS) {
    std::string thefile(getenv("HOME"));
    thefile += "/FocusFreqFileDumpRD.log";
    FILE *log(fopen(thefile.c_str(), "w"));
    UTLFocusFrequencySupport::DebugDump(log, 0);
    fclose(log);
  }

  // clear maps
  for (int mdx(0) ; mdx < RD_FFF_MODE_NUM ; ++mdx)
    if (!RD_FFFMap[mdx].empty())
      RD_FFFMap[mdx].clear();
  
  for (int mdx(0) ; mdx < 2 ; ++mdx)
    if(!RD_FFFSweptMap[mdx].empty())
            RD_FFFSweptMap[mdx].clear();
        
  if(!centerFreqs.empty())
      centerFreqs.clear();

  // populate the focus frequency maps with data read from the files
  for (int fdx(0); fdx < num_records; ++fdx) {
    std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct> data(UTLFocusFrequencySupport::GetFocusFreqData(fdx));
    
    double const freq(data->frequency);
    if (freq < REDDRAGON_FREQUENCY_MIN || freq > REDDRAGON_FREQUENCY_MAX) {
      std::ostringstream stm;
      stm << "REDDRAGON: Focus Frequency " << freq << " Hz should be between " << REDDRAGON_FREQUENCY_MIN << " Hz and " <<REDDRAGON_FREQUENCY_MAX << " Hz. Skipping Focus Frequency entry \"" << data->mode << ", ";
      if (data->port)
        stm << data->port << ", ";
      else
        stm << "ALL, ";
      if (data->optPort != invalid_port) {
        if (data->optPort)
          stm << data->optPort;
        else
          stm << "ALL";
      }
      stm << ", " << freq;
      if (data->mode == "RF_SETUP_SWEPT")
        stm << ", " << data->optStopFrequency;
      stm << "\".";
      UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, stm.str().c_str());
      continue; // TODO may need to enhance to limits per mode (source, measure, noise...)
    }
    // special user mode SourceOnly (RF32) not applicable to RD

    //convert FFF entry from PORTEXP ports to its respective RD reference ports to be calibrated
    if (data->port && data->port > REDDRAGON_PORTS)
    {
        int tempPort = data->port;
        while (tempPort > REDDRAGON_PORTS) tempPort -= 8;
    
        data->port = tempPort;
    }
    if (data->optPort != invalid_port && data->optPort > REDDRAGON_PORTS)
    {
        int tempPort = data->optPort;
        while (tempPort > REDDRAGON_PORTS) tempPort -= 8;
            
        data->optPort = tempPort;
    }

    int const first_port((data->port ? data->port : _firstPort));
    if (_num_bricks == 1 && first_port % 2 != _firstPort % 2) {
      // silently skip for odd port on even RD brick and even port on odd RD brick because this condition would occur from system wide user fff.
      if (DEBUG_FFFMAPS) {
        char const *const oddeven((_firstPort % 2) ? "odd" : "even");
        std::ostringstream stm;
        stm << "REDDRAGON: First Port id " << first_port << " is not " << oddeven << " on a system configuration with one " << oddeven << " REDDRAGON brick. Silently skipping Focus Frequency entry for \"" << data->mode << ", ";
        if (data->port)
          stm << data->port << ", ";
        else
          stm << "ALL, ";
        if (data->optPort != invalid_port) {
          if (data->optPort)
            stm << data->optPort;
          else
            stm << "ALL";
        }
        stm << ", " << freq;
        if (data->mode == "RF_SETUP_SWEPT")
          stm << ", " << data->optStopFrequency;
        stm << "\".";
        std::string thefile(getenv("HOME"));
        thefile += "/FocusFreqFileDumpRD.log";
        std::ofstream ofs;
        ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
        ofs << stm.str();
        ofs.close();
      }
      continue;
    }
    if (data->optPort != invalid_port && data->optPort && /*cross-brick*/data->optPort % 2 != first_port % 2) { // 2 port version
      // silently skip for odd port on even RD brick and even port on odd RD brick because this condition would occur from system wide user fff.
      if (DEBUG_FFFMAPS) {
        char const *const oddeven((first_port % 2) ? "odd" : "even");
        std::ostringstream stm;
        stm << "REDDRAGON: Second Port id " << data->optPort << " should be " << oddeven << " on a system configuration with one " << oddeven << " REDDRAGON brick, or Dual Bricks. Silently skipping Focus Frequency entry for \"" << data->mode << ", ";
        if (data->port)
          stm << data->port << ", ";
        else
          stm << "ALL, ";
        if (data->optPort != invalid_port) {
          if (data->optPort)
            stm << data->optPort;
          else
            stm << "ALL";
        }
        stm << ", " << freq;
        if (data->mode == "RF_SETUP_SWEPT")
          stm << ", " << data->optStopFrequency;
        stm << "\".";
        std::string thefile(getenv("HOME"));
        thefile += "/FocusFreqFileDumpRD.log";
        std::ofstream ofs;
        ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
        ofs << stm.str();
        ofs.close();
      }
      continue;
    }

    static double const freqLsb(1e6);
    int const removeDecimals(freq / freqLsb);
    double const freqToStore(removeDecimals * freqLsb);
    double const freqToStoreForInterpolation(freqToStore + freqLsb);
    bool const needInterpolation((freq - freqToStore) != 0.0);

    int const last_port((data->port ? data->port : 32));
    // port pairing for 2 bricks RD odd - RD even is same as RD odd-odd and RD even-even (pairing cross bricks not supported)
    // port pairing supported for RD odd-odd or RD even-even
    // _num_bricks = num REDDRAGON bricks
    for (int port(first_port); port <= last_port; port += (3 - _num_bricks)) {
      // add port/frequency to corresponding map
      if (data->mode == "RF_SETUP_SOURCE") {
        
        AddToMap(port, freqToStore, RD_FFF_RF_SETUP_SOURCE);
        
        // Need to add port pair number to map
        int splitPortNumPair = REDDRAGON::REDDRAGON_SUPPORT::GetSplitModePairedPort(port);
        PinM splitPortPin = GetGabPin(splitPortNumPair);
        splitPortNumPair = splitPortPin.GetResourceInstance()[SITE_1]; 
        AddToMap(splitPortNumPair, freqToStore, RD_FFF_RF_SETUP_SOURCE);
        
        // Adjacent port
        int adjPortNumPair = GetAdjPort(port);
        PinM adjPortPin = GetGabPin(adjPortNumPair);
        adjPortNumPair = adjPortPin.GetResourceInstance()[SITE_1]; 
        AddToMap(adjPortNumPair, freqToStore, RD_FFF_RF_SETUP_SOURCE);
        
        if (needInterpolation) {
          AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SETUP_SOURCE);
          AddToMap(splitPortNumPair, freqToStoreForInterpolation, RD_FFF_RF_SETUP_SOURCE);
          AddToMap(adjPortNumPair, freqToStoreForInterpolation, RD_FFF_RF_SETUP_SOURCE);
         }
      }
      else if (data->mode == "RF_SETUP_MEASURE") {
        
        AddToMap(port, freqToStore, RD_FFF_RF_SETUP_MEASURE);
        // RF_SETUP_MEASURE calfactors require the source to be calibrated so also add source option
        AddToMap(port, freqToStore, RD_FFF_RF_SETUP_SOURCE);
        
        if (needInterpolation) {
          AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SETUP_MEASURE);
          AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SETUP_SOURCE);
        }
      }
      else if (data->mode == "RF_SETUP_NOISE") {
        AddToMap(port, freqToStore, RD_FFF_RF_SETUP_NOISE);
        if (needInterpolation)
          AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SETUP_NOISE);
      }
      else if (data->mode == "RF_SETUP_VECTOR") 
          setup_TwoPort(data, port, freqToStore, needInterpolation, freqToStoreForInterpolation);
        
      else if (data->mode == "RF_SETUP_SWEPT") 
          setup_TwoPort(data, port, freqToStore, needInterpolation, freqToStoreForInterpolation);
            
        
      else if (data->mode == "RF_SOURCE_MOD") {
        AddToMap(port, freqToStore, RD_FFF_RF_SOURCE_MOD);
        if (needInterpolation)
          AddToMap(port, freqToStoreForInterpolation, RD_FFF_RF_SOURCE_MOD);
      }
    }
  } //end fdx loop  


  if (DEBUG_FFFMAPS) {
    std::string thefile(getenv("HOME"));
    thefile += "/FocusFreqFileDumpRD.log";
    std::ofstream ofs;
    ofs.open(thefile.c_str(), std::ofstream::out | std::ofstream::app);
    ofs<<"\nFFFMap"<<std::endl;
    for (int mdx(0) ; mdx < RD_FFF_MODE_NUM ; ++mdx) {
      ofs<<" ["<<RD_FFF_MODE_STR[mdx]<<"]"<<std::endl;
      for (fffMapIter ftr(RD_FFFMap[mdx].begin()), fEnd(RD_FFFMap[mdx].end()) ; ftr != fEnd; ++ftr)
        //if (RD_FFF_RF_SETUP_SWEPT == mdx || RD_FFF_RF_SETUP_SWEPT_PORT2 == mdx)
        //    RD_SweptSFFF->DumpStartStopRes(ofs);        
        {
          ofs<<std::fixed<<"  ["<<std::setw(2)<<ftr->first.first<<","<<std::setw(2)<<ftr->first.second<<"] = "<<std::scientific;
          std::copy(ftr->second.begin(), ftr->second.end(), std::ostream_iterator<double>(ofs, " "));
          ofs<<std::endl;
        }
    }
    ofs.close();
  }
  if (_debug)
    Debug("  FFF RECORDS=%ld\n", num_records);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::AddToMap()
// NOTE: Use local version of FFFMap called RD_FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool REDDRAGON_CAL_OBJECT::AddToMap(int port, double frequency, int mode, int port2)
{
    if (_debug)
        Debug("REDDRAGON_CAL_OBJECT::AddToMap(port=%d, frequency=%f, mode=%d, port2=%d)\n", port, frequency, mode, port2);

    // look for port (or pair) in map
    fffMapIter i_map = RD_FFFMap[mode].find(std::pair<int,int>(port,port2));

    // select correct frequency or frequencies (1MHz resolution)
    double frequency_1 = ((int)(frequency / 1e6))*1e6;
    double frequency_2 = (frequency == frequency_1 ? frequency : frequency_1 + 1e6);

    // if map found, just insert frequency
    if (i_map != RD_FFFMap[mode].end())
    {
        i_map->second.insert(frequency_1);
        if (frequency_1 != frequency_2)
            i_map->second.insert(frequency_2);
    }
    // if map not found, create new frequency list
    else
    {
        doubleSet frequency_list;
        frequency_list.insert(frequency_1);
        if (frequency_1 != frequency_2)
            frequency_list.insert(frequency_2);
        RD_FFFMap[mode][std::pair<int,int>(port,port2)] = frequency_list;
    }

    // always good?
    return true;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::AddToMap()
// Overload of the addToMap function, intended specifically for sweptS calobject entries.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool REDDRAGON_CAL_OBJECT::AddToMap(int port, const std::unique_ptr<UTLFocusFrequencySupport::UTLFocusFrequencyStruct>& data, int mode, int port2)
{
    if (_debug)
        Debug("REDDRAGON_CAL_OBJECT::AddToMap(port=%d, startFreq=%f, stopFreq=%f, freqStep=%f, port2=%d)\n", 
            port, data->frequency, data->optStopFrequency, data->optFrequencyStep, port2);
    
    //tuples containing sweep args are used for each entry; first value is start freq, 2nd is stop, 3rd is freq step size.
    std::tuple<double, double, double> sweep(data->frequency, data->optStopFrequency, data->optFrequencyStep);
        
    std::map<std::tuple<double, double, double>, std::set<double, std::less<double> > >::iterator iter = centerFreqs.find(sweep);    
    std::set<double, std::less<double> > modFreqs;
    
    //if this sweep has already been used, just get it from the map
    if(iter != centerFreqs.end())
    {
        modFreqs = centerFreqs[sweep];
    }
    //otherwise call the freq plan to determine the list of center freqs for mod freqs and populate it in the map
    else
    {    
        std::set<double, std::less<double> > m_measureFreqSet;
        //use arbitrary values for the path arguments so the freq plan knows this is for dcv; the value itself otherwise has no effect when passed in non-zero
        REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(UTL_VOID, UTL_VOID, RF_RCV_PATH_6, RF_RCV_PATH_6, UTL_VOID, UTL_VOID, data->frequency, data->optStopFrequency, data->optFrequencyStep, m_measureFreqSet, RF_SWEPT_USER_FREQ_GRID);
        for(int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
        {
            modFreqs.insert(REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex]);
        }
        centerFreqs[sweep] = modFreqs;
    }            
    
    for(std::set<double, std::less<double> >::iterator modFreq = modFreqs.begin(); modFreq != modFreqs.end(); ++modFreq)
        AddToMap(port, *modFreq, RD_FFF_RF_SOURCE_MOD);
    
    
    int task;
    if(mode == RD_FFF_RF_SETUP_SWEPT)
        task = 0;
    else
        task = 1;
        
    // look for port (or pair) in map
    fffSweptMapIter i_map = RD_FFFSweptMap[task].find(std::pair<int,int>(port,port2));
    
    // if map found, just insert frequency
    if (i_map != RD_FFFSweptMap[task].end())
    {
        i_map->second.insert(sweep);
    }
    // if map not found, create new frequency list
    else
    {
        sweepSet sweep_list;
        sweep_list.insert(sweep);
        RD_FFFSweptMap[task][std::pair<int,int>(port,port2)] = sweep_list;
    }

    // always good?
    return true;
};


unsigned short GetMaxPortGroupSize (RFSetupModeS Mode, unsigned short numBricks, unsigned short numGenerators, unsigned short numDIGChans, RFAutoCalConnectModeS CalLoadboardMode, RFResourceModeS GenMode)
   {
    unsigned short groupSize = 1;

	 //
	 // Assumed for now RF_GEN_PER_PORT 
	 //
	 if ( RF_GEN_PER_PORT == GenMode )
     {
	     if ( 1 == numBricks )
	     {
             switch (numGenerators)
             {
                 case 1: groupSize = 1; break;
                 case 2: groupSize = 2; break;
                 case 3: groupSize = 1; break;   // this configurations should not exists
                 case 4: groupSize = 1; break;   // this configurations should not exists
             }
	     }
	  else // ( 2 == numBricks )
	   {
	   switch (numGenerators)
        {
		   case 1: groupSize = 1; break;
		   case 2: groupSize = 2; break;
		   case 3: groupSize = 2; break; 
		   case 4: groupSize = 4; break; 
		}
	    }
	 }
	 
         // for 2 tones, the goupSize is halved for RF_GEN_PER_PORT
        if (groupSize > 1)
        {
            groupSize = ( RF_SOURCE_2TONE == Mode ) ? (groupSize/2) : (groupSize); 
        }
    
        // determine AutoCalLoadboard connection limitation
        unsigned short configLimit = 1;
        switch (CalLoadboardMode)
        {
            case RF_AUTOCAL_NOISE_SOURCE:                                            
            case RF_AUTOCAL_EXTERNAL_SOURCE: 
            configLimit = 1;                     
            break;
            case RF_AUTOCAL_POWER_SENSOR:    
            configLimit = 2;                     
            break;
            case RF_AUTOCAL_OPEN:
            case RF_AUTOCAL_SHORT:
            case RF_AUTOCAL_50OHM:
            case RF_AUTOCAL_75OHM:
            configLimit = (numBricks*2);         
            // we are using digitizer under these connection
            // make sure we don't exceed the digitizer number.
            configLimit = (configLimit > numDIGChans) ? numDIGChans : configLimit;
            break;
            case RF_AUTOCAL_THRU:                                                    
            case RF_AUTOCAL_THRU_10DB:       
            configLimit = numBricks;             
            break;
            default:
            break;      
        }
    
        // compare groupSize to configLimit; if groupSize is larger, clip to configLimit
        groupSize =  (groupSize > configLimit) ? configLimit : groupSize;
    
        return groupSize;
}

struct Cal2PortGroup
    {
	int A;
	int B;
    };
    
struct Cal4PortGroup
    {
	int A;
	int B;
	int C;
	int D;
    };

struct Cal2PortGroup  PortGroupSized2_2Tone[16] = { {  1,  8 }, {  2,  7 }, {  3,  6 }, {  4,  5 }, {  9, 16 }, { 10, 15 }, { 11, 14 }, { 12, 13 }, 
							{ 17, 24 }, { 18, 23 }, { 19, 22 }, { 20, 21 }, { 25, 32 }, { 26, 31 }, { 27, 30 }, { 28, 29 }   };
struct Cal2PortGroup  PortGroupSized2[16] =       { {  1,  7 }, {  3,  5 }, {  9, 15 }, { 11, 13 }, { 17, 23 }, { 19, 21 }, { 25, 31 }, { 27, 29 }, 
							{  2,  8 }, {  4,  6 }, { 10, 16 }, { 12, 14 }, { 18, 24 }, { 20, 22 }, { 26, 32 }, { 28, 30 }   };
struct Cal4PortGroup  PortGroupSized4[8] =        { {  1,  2,  7,  8 }, {  3,  4,  5,  6 }, {  9, 10, 15, 16 }, { 11, 12, 13, 14 }, 
							{ 17, 18, 23, 24 }, { 19, 20, 21, 22 }, { 25, 26, 31, 32 }, { 27, 28, 29, 30 } };
							
struct Cal2PortGroup GetCal2PortGroup(int index, RFSetupModeS Mode)  
    {
	if ( RF_SOURCE_2TONE == Mode ) 
	    return PortGroupSized2_2Tone[index];
	else
	    return PortGroupSized2[index];
    }
    
struct Cal4PortGroup GetCal4PortGroup(int index)  
{
    return PortGroupSized4[index];
}
    
// Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated
PinM REDDRAGON_CAL_OBJECT::GetGabPin(IntS port)
{
     StringS newPinName("Slot");
     bool isOdd = port%2 == 1 ? true : false;

     std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
     if( systemType.compare("PHX") == 0 )
     {
         newPinName += isOdd ? "20_" : "21_";
     }
     else
     {
         newPinName += isOdd ? "228_" : "229_";
     }
     StringS pinNameSuffix = "RF_" + port.GetText();
     newPinName += pinNameSuffix;
     PinM gabPin(newPinName);
     return (gabPin);
}

int REDDRAGON_CAL_OBJECT::GetPortPair(int sourcePort)
{
#if 0
    // In Dual brick system pairing cross bricks not supported
    return sourcePort + (_num_bricks == 2 ? (sourcePort % 2) * 2 - 1 :
                          _firstPort == 1 ? ((sourcePort + 1) % 4) * 2 - 2 : (sourcePort % 4) * 2 - 2);
#else
    //                    1  2  3  4  5  6  7  8  9   10  11 12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32
    int pair_port[32] = { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30};
    return pair_port[sourcePort - 1];
#endif
}

int REDDRAGON_CAL_OBJECT::GetAdjPort(int sourcePort)	//based on the Calibration teams input
{
    //                    1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32
    int adj_port[32] = { 11, 12,  9, 10, 15, 16, 13, 14,  3,  4,  1,  2,  7,  8,  5,  6, 27, 28, 25, 26, 31, 32, 29, 30, 19, 20, 17, 18, 23, 24, 21, 22};
    return adj_port[sourcePort-1];
}

// ----------------------------------------------------------------------------------------------------------------------------------
//                                            GetPortList
// 	This function parses the FFFMaps and creates the parallel port / frequecy lists for DCV.  DCV can manually modify the
//  RD_FFFMap using the optional function pointer.  This modification will be done before the parallel algorithm is called
// NOTE: Use local version of FFFMap called RD_FFFMap (due to larger size as compared to FFFMap from base class UTL_CAL_OBJECT)
// ----------------------------------------------------------------------------------------------------------------------------------
	//used when the coupler is not available freq < 100MHz this will also allow the caller to specify same freq per port or different per port.
	RFCalPortFreqList*  REDDRAGON_CAL_OBJECT::GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode, RFPortListRestrictionS  FreqRestriction,   fffMap (*myFuncPtr)(fffMap myFFFMap))
	{
		PinML pins, adjPins, buddyPins;
		FloatM1D FreqM1D;
		doubleSet myFreqList;

		fffMap workingFFFMap;
		fffMap::iterator  myMapIter;

		// TODO: this is a bit of a hack for now - do we need to do this for source, measure, and noise modes?
		bool const isPort2(CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB);
		if      (Mode == RF_MEASURE_VECTOR)
			workingFFFMap = RD_FFFMap[(isPort2) ? RD_FFF_RF_SETUP_VECTOR_PORT2 : RD_FFF_RF_SETUP_VECTOR];
		else if (Mode == RF_SOURCE_NOISE)
			workingFFFMap = RD_FFFMap[RD_FFF_RF_SETUP_NOISE];
		else if (Mode == RF_MEASURE)
			workingFFFMap = RD_FFFMap[RD_FFF_RF_SETUP_MEASURE];
		else if (Mode == RF_SOURCE_MOD)
			workingFFFMap = RD_FFFMap[RD_FFF_RF_SOURCE_MOD];
		else
			workingFFFMap = RD_FFFMap[RD_FFF_RF_SETUP_SOURCE];

        if(Mode != RF_SETUP_NONE)
        {
            //createFFFMaps was called in the constructor.  If the user passes a function pointer otherwise we use the Default maps
            switch ( Mode )
            {
    //      case RF_SETUP_NONE:
    //          break;
            default :
                {
                    myCalPortFreqList.clear(); 
                    if ( !workingFFFMap.empty() )
                    {
                        if ( myFuncPtr !=NULL )
                        {
                            // TODO: this is a bit of a hack for now - do we need to do this for source, measure, and noise modes?
                            if      (Mode == RF_MEASURE_VECTOR)
                                workingFFFMap = myFuncPtr(RD_FFFMap[(isPort2) ? RD_FFF_RF_SETUP_VECTOR_PORT2 : RD_FFF_RF_SETUP_VECTOR]);
                            else if (Mode == RF_SOURCE_NOISE)
                                workingFFFMap = myFuncPtr(RD_FFFMap[RD_FFF_RF_SETUP_NOISE]);
                            else if (Mode == RF_MEASURE)
                                workingFFFMap = myFuncPtr(RD_FFFMap[RD_FFF_RF_SETUP_MEASURE]);
                             else if (Mode == RF_SOURCE_MOD)
                                workingFFFMap = myFuncPtr(RD_FFFMap[RD_FFF_RF_SOURCE_MOD]);
                            else
                                workingFFFMap = myFuncPtr(RD_FFFMap[RD_FFF_RF_SETUP_SOURCE]);
                        }
                        // determine maxPortGroupSize
                        // NOTE: Second parameter to GetMaxPortGroupSize() will eventually be passed in
                        //       as an argument to GetPortList(); currently hardcoded to RF_GEN_PER_PORT. 
                        //       Resolve() needs to be modified to handle generator options correctly before 
                        //       RF_GEN_SPLIT can be used.
                        unsigned short maxPortGroupSize = 1;
                        if ( myCalDataObject->GetCalMode() == RF_ENG_CAL_SERIAL )
                        {
                            // serial, so, always one port at a time
                            maxPortGroupSize = 1;
                        }
                        else
                        {
                            maxPortGroupSize = GetMaxPortGroupSize(Mode, _num_bricks, _num_generators, _num_dig_channels, CalLoadboardMode, RF_GEN_PER_PORT);  
                        }
    
                        if ( maxPortGroupSize > 1 )
                        {
                            int i = 0;
    
                            // groups of 2
                            if ( maxPortGroupSize == 2 )
                            {
                                unsigned short numPortPairs = (_num_bricks == 1) ? 8 : 16;
                                for ( unsigned short idx = 0;  idx < numPortPairs; idx++ )
                                {
                                    struct Cal2PortGroup cal2Ports = GetCal2PortGroup(idx, Mode);
                                    //sprintf(portString, "RF32_%d+RF32_%d", cal2Ports.A, cal2Ports.B) ;
                                    //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "Port: " << portString ;
                                    //pins = portString;
                                    pins =  GetGabPin(cal2Ports.A) + GetGabPin(cal2Ports.B);
                                    //sprintf(portString, "RF32_%d+RF32_%d", GetPortPair(cal2Ports.A, NumBricks), GetPortPair(cal2Ports.B, NumBricks));
                                    //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "     Buddy Port: " << portString << endl;
                                    //buddyPins = portString;
                                    buddyPins =  GetGabPin(GetPortPair(cal2Ports.A)) + GetGabPin(GetPortPair(cal2Ports.B));
                                    //sprintf(portString, "RF32_%d+RF32_%d", GetAdjPort(cal2Ports.A), GetAdjPort(cal2Ports.B));                 
                                    //adjPins = portString;
                                    adjPins = GetGabPin(GetAdjPort(cal2Ports.A)) + GetGabPin(GetAdjPort(cal2Ports.B));
    
                                    doubleSet            freqSuperSet;
                                    doubleSet            freqList;
                                    doubleSet::iterator  myFreqIter;
    
                                    freqSuperSet.clear(); 
    
                                    for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
                                    {
                                        // create superset of freq for ports A & B
                                        if (   ((*myMapIter).first.first == cal2Ports.A) 
                                            || ((*myMapIter).first.first == cal2Ports.B) )
                                        {
                                            freqList = (*myMapIter).second;
                                            for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
                                            {
                                                freqSuperSet.insert(*myFreqIter);
    
                                            }
                                        }
                                    }
    
                                    if (freqSuperSet.size())
                                    {
                                        FreqM1D.Resize(freqSuperSet.size());
                                        for ( i = 0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
                                        {
                                            FreqM1D[SITE_1][i] = *myFreqIter;
                                            if (  getenv("RF32_DEBUG_GETPORTLIST" ))  std::cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << std::endl;
                                            i++;
                                        }
    
                                        TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
                                        myCalPortFreqList.push_back(myStruct);
                                    }
                                }
                            }
                            else if ( maxPortGroupSize == 4 )
                            {
                                for ( unsigned short idx = 0;  idx < 8; idx++ )
                                {
                                    struct Cal4PortGroup cal4Ports = GetCal4PortGroup(idx);
                                    //sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", cal4Ports.A, cal4Ports.B, cal4Ports.C, cal4Ports.D) ;
                                    //pins = portString;
                                    pins =  GetGabPin(cal4Ports.A) + GetGabPin(cal4Ports.B) + GetGabPin(cal4Ports.C) + GetGabPin(cal4Ports.D);
                                    //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "Port: "<< portString ;
                                    //sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", GetPortPair(cal4Ports.A, NumBricks), GetPortPair(cal4Ports.B, NumBricks), GetPortPair(cal4Ports.C, NumBricks), GetPortPair(cal4Ports.D, NumBricks));
                                    //if (  getenv("RF32_DEBUG_GETPORTLIST" )) cout << "     Buddy Port: " << portString << endl;
                                    //buddyPins = portString;
                                    buddyPins =  GetGabPin(GetPortPair(cal4Ports.A)) + GetGabPin(GetPortPair(cal4Ports.B)) + GetGabPin(GetPortPair(cal4Ports.C)) + GetGabPin(GetPortPair(cal4Ports.D));
                                    //sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", GetAdjPort(cal4Ports.A), GetAdjPort(cal4Ports.B), GetAdjPort(cal4Ports.C), GetAdjPort(cal4Ports.D));
                                    //adjPins = portString;
                                    adjPins = GetGabPin(GetAdjPort(cal4Ports.A)) + GetGabPin(GetAdjPort(cal4Ports.B)) + GetGabPin(GetAdjPort(cal4Ports.C)) + GetGabPin(GetAdjPort(cal4Ports.D));
    
                                    doubleSet            freqSuperSet;
                                    doubleSet            freqList;
                                    doubleSet::iterator  myFreqIter;
    
                                    for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
                                    {
                                        // create superset of freq for ports A, B, C & D
                                        if ( ((*myMapIter).first.first == cal4Ports.A) 
                                             || ((*myMapIter).first.first == cal4Ports.B)
                                             || ((*myMapIter).first.first == cal4Ports.C) 
                                             || ((*myMapIter).first.first == cal4Ports.D) )
                                        {
                                            freqList = (*myMapIter).second;
                                            for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
                                            {
                                                freqSuperSet.insert(*myFreqIter);
                                            }
                                        }
                                    }
    
                                    if ( freqSuperSet.size() )
                                    {
                                        FreqM1D.Resize(freqSuperSet.size());
    
                                        for ( i=0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
                                        {
                                            FreqM1D[SITE_1][i] = *myFreqIter;
                                            if (  getenv("RF32_DEBUG_GETPORTLIST" )) std::cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << std::endl;
                                            i++;
                                        }
    
                                        TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
                                        myCalPortFreqList.push_back(myStruct);
                                    }
                                }
                            }
    
                        }
                        else
                        {
                            // iterate thru RD_FFFMap
                            for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end(); myMapIter++)
                            {
                                pins =  GetGabPin(myMapIter->first.first);
                                if (getenv("RF32_DEBUG_GETPORTLIST")) std::cout << "Port: " << pins << std::endl;
                                if (myMapIter->first.second == 0) 
                                    buddyPins =  GetGabPin(GetPortPair(myMapIter->first.first));
                                else 
                                    buddyPins =  GetGabPin(myMapIter->first.second);
                                if (  getenv("RF32_DEBUG_GETPORTLIST" )) std::cout << "     Buddy Port: " << buddyPins << std::endl;
                                adjPins =  GetGabPin(GetAdjPort(myMapIter->first.first));
    
                                // now we can convert from a set to a vector to be stored in the TestFreqPortStructure
                                
                                //myFreqList = (*myMapIter).second; 
                                myFreqList = myMapIter->second; 
                                //doubleList::iterator myFreqIter;
                                doubleSet::iterator myFreqIter;
                                int i = 0;
    
                                if (myFreqList.size())
                                {
                                    FreqM1D.Resize(myFreqList.size());
                                    //FreqM2D.Resize(myFreqList.size(), 1);
                                    for (myFreqIter = myFreqList.begin(); myFreqIter != myFreqList.end(); myFreqIter++)
                                    {
                                        FreqM1D[SITE_1][i] = *myFreqIter;
                                        //FreqM2D[SITE_1][i][0] = *doubleCalListIter;
                                        if (getenv("RF32_DEBUG_GETPORTLIST"))  std::cout << "FreqM1D[SITE_1][" << i << "] = " << *myFreqIter << std::endl;
                                        i++;
                                    }
    
                                    TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
    
                                    myCalPortFreqList.push_back(myStruct);
                                }
                                
                                
                            } //mapiter loop
                        }
                    }//if SourceFFFMap != empty
                    break;
                }//default case
            }//switch
        }

		return &myCalPortFreqList;
	}

RFCalPortFreqList*  REDDRAGON_CAL_OBJECT::GetSweptPortList(RFSetupModeS Mode, fffSweptMap (*mySweptFuncPtr)(fffSweptMap myFFFSweptMap), RFAutoCalConnectModeS CalLoadboardMode, RFPortListRestrictionS  FreqRestriction,   fffMap (*myFuncPtr)(fffMap myFFFMap))
{
    PinML pins, adjPins, buddyPins;
    FloatM1D startFreqM1D;
    FloatM1D stopFreqM1D;
    FloatM1D freqStepM1D;
    sweepSet myFreqList;

    fffSweptMap workingFFFMap;
    fffSweptMapIter  myMapIter;
    
    if (Mode != RF_MEASURE_SWEPT)
        return &myCalPortFreqList;
    
    bool const isPort2(CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB);
    
    workingFFFMap = RD_FFFSweptMap[(isPort2) ? 1 : 0];
    myCalPortFreqList.clear(); 
    
    if ( !workingFFFMap.empty() )
    {
        
        if ( mySweptFuncPtr !=NULL )
            workingFFFMap = mySweptFuncPtr(RD_FFFSweptMap[(isPort2) ? 1 : 0]);   
        
        unsigned short maxPortGroupSize = 1;
        if ( myCalDataObject->GetCalMode() == RF_ENG_CAL_SERIAL )
        {
            // serial, so, always one port at a time
            maxPortGroupSize = 1;
        }
        else
        {
            maxPortGroupSize = GetMaxPortGroupSize(Mode, _num_bricks, _num_generators, _num_dig_channels, CalLoadboardMode, RF_GEN_PER_PORT);  
        }
        
        if(maxPortGroupSize > 1)
        {
            struct Cal4PortGroup cal4Ports {};
            struct Cal2PortGroup cal2Ports {};
            // groups of 2
            if ( maxPortGroupSize == 2 )
            {
                unsigned short numPortPairs = (_num_bricks == 1) ? 8 : 16;
                for ( unsigned short idx = 0;  idx < numPortPairs; idx++ )
                {
                    Cal2PortGroup cal2Ports = GetCal2PortGroup(idx, Mode);
                    pins =  GetGabPin(cal2Ports.A) + GetGabPin(cal2Ports.B);
                    buddyPins =  GetGabPin(GetPortPair(cal2Ports.A)) + GetGabPin(GetPortPair(cal2Ports.B));
                    adjPins = GetGabPin(GetAdjPort(cal2Ports.A)) + GetGabPin(GetAdjPort(cal2Ports.B));
                    
                }
            }
            else if ( maxPortGroupSize == 4 )
            {
                for ( unsigned short idx = 0;  idx < 8; idx++ )
                {
                    Cal4PortGroup cal4Ports = GetCal4PortGroup(idx);
                    pins =  GetGabPin(cal4Ports.A) + GetGabPin(cal4Ports.B) + GetGabPin(cal4Ports.C) + GetGabPin(cal4Ports.D);
                    buddyPins =  GetGabPin(GetPortPair(cal4Ports.A)) + GetGabPin(GetPortPair(cal4Ports.B)) + GetGabPin(GetPortPair(cal4Ports.C)) + GetGabPin(GetPortPair(cal4Ports.D));
                    adjPins = GetGabPin(GetAdjPort(cal4Ports.A)) + GetGabPin(GetAdjPort(cal4Ports.B)) + GetGabPin(GetAdjPort(cal4Ports.C)) + GetGabPin(GetAdjPort(cal4Ports.D));   
                    
                }
            }
            
            sweepSet            freqSuperSet;
            sweepSet            freqList;
            sweepSet::iterator  myFreqIter;
    
            freqSuperSet.clear(); 
    
            for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
            {
                bool calPorts = false;
                
                if(maxPortGroupSize == 2)
                    calPorts = ((*myMapIter).first.first == cal2Ports.A) 
                    || ((*myMapIter).first.first == cal2Ports.B) ;
                else if(maxPortGroupSize == 4)
                    calPorts = ((*myMapIter).first.first == cal4Ports.A) 
                     || ((*myMapIter).first.first == cal4Ports.B)
                     || ((*myMapIter).first.first == cal4Ports.C) 
                     || ((*myMapIter).first.first == cal4Ports.D);
                
                // create superset of freq for ports A & B
                if (calPorts)
                {
                    freqList = (*myMapIter).second;
                    for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
                    {
                        freqSuperSet.insert(*myFreqIter);
                    }
                }
            }
    
            if (freqSuperSet.size())
            {
                startFreqM1D.Resize(freqSuperSet.size());
                stopFreqM1D.Resize(freqSuperSet.size());
                freqStepM1D.Resize(freqSuperSet.size());
                
                int i;
                for (i = 0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
                {
                    startFreqM1D[SITE_1][i] = std::get<0>(*myFreqIter);
                    stopFreqM1D[SITE_1][i] = std::get<1>(*myFreqIter);
                    freqStepM1D[SITE_1][i] = std::get<2>(*myFreqIter);
                    if (  getenv("REDDRAGON_DEBUG_INFO" ))  std::cout << "startFreqM1D[SITE_1]["<< i <<"] = " << std::get<0>(*myFreqIter) << std::endl;
                    i++;
                }
    
                TestFreqPortStructure myStruct(pins, buddyPins, startFreqM1D, stopFreqM1D, freqStepM1D, adjPins);
                myCalPortFreqList.push_back(myStruct);
            }
        }
        else
        {
            // iterate thru RD_FFFMap
            for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end(); myMapIter++)
            {
                pins =  GetGabPin(myMapIter->first.first);
                if (getenv("REDDRAGON_DEBUG_INFO")) std::cout << "Port: " << pins << std::endl;
                if (myMapIter->first.second == 0) 
                    buddyPins =  GetGabPin(GetPortPair(myMapIter->first.first));
                else 
                    buddyPins =  GetGabPin(myMapIter->first.second);
                if (  getenv("REDDRAGON_DEBUG_INFO" )) std::cout << "     Buddy Port: " << buddyPins << std::endl;
                adjPins =  GetGabPin(GetAdjPort(myMapIter->first.first));

                // now we can convert from a set to a vector to be stored in the TestFreqPortStructure 
                myFreqList = myMapIter->second; 
                sweepSet::iterator myFreqIter;
                int i = 0;
                
                if (myFreqList.size())
                {
                    startFreqM1D.Resize(myFreqList.size());
                    stopFreqM1D.Resize(myFreqList.size());
                    freqStepM1D.Resize(myFreqList.size());
                    for (myFreqIter = myFreqList.begin(); myFreqIter != myFreqList.end(); myFreqIter++)
                    {
                        startFreqM1D[SITE_1][i] = std::get<0>(*myFreqIter);
                        stopFreqM1D[SITE_1][i] = std::get<1>(*myFreqIter);
                        freqStepM1D[SITE_1][i] = std::get<2>(*myFreqIter);
                        
                        if (getenv("REDDRAGON_DEBUG_INFO"))  std::cout << "FreqM1D[SITE_1][" << i << "] = " << std::get<0>(*myFreqIter) << std::endl;
                        i++;
                    }

                    TestFreqPortStructure myStruct(pins, buddyPins, startFreqM1D, stopFreqM1D, freqStepM1D, adjPins);
                    myCalPortFreqList.push_back(myStruct);
                }
                
                
            } //mapiter loop
        
        }        
           
       
        
    }
    
    
    return &myCalPortFreqList;
}    

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_CAL_OBJECT::CopyFFF(std::string filename)
{
  const char *tester = getenv("LTX_TESTER");
  if (tester && *tester != '\0')
  {
    std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/calfiles/")+filename;
    if (!fileExist(copy_to))
    {
      std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("reddragon");
      std::string copy_from = diagTaskPaths[0];
      copy_from += "/" + filename;    
      std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
      std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
      outfile << infile.rdbuf();
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGONIF_CAL_OBJECT::CopyDcvAutomation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_CAL_OBJECT::CopyDcvAutomation()
{
    const char *tester = getenv("LTX_TESTER");
    if (tester && *tester != '\0')
    {
        std::vector<std::string> files;
        files.push_back("Dcv_Auto_Run.py");
        files.push_back("smcplus.conf");
        files.push_back("smcplus_BoardUser_setuplist_automation.xml");
        
        for(auto filename : files)
        {       
            std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/checker_data/dcv_automation/");
            
            if(!opendir(copy_to.c_str()))
                mkdir(copy_to.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
            
            copy_to += filename;
            
            if (!fileExist(copy_to))
            {
                std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("reddragon");
                std::string copy_from = diagTaskPaths[0] + "/dcv_automation/" + filename; 
                std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
                std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
                
                //have to write part specific info to the config file
                if(filename.compare("smcplus.conf") == 0)
                {
                    string line;
                    bool lineFound = false;
                    
                    while(infile >> line)
                    {
                        //issue warning if line not found
                        if(line.compare("[PerRoleSettings/BoardUser/Inventory/Cage0]") == 0)
                        {
                            lineFound = true;
                            
                            //skip to the next line
                            line += "\n";
                            outfile << line;
                            infile >> line;
                            
                            for(int brick = 0; brick < REDDRAGONHW->GetNumBricks(); ++brick)
                            {
                                std::string slot = std::to_string(REDDRAGONHW->GetBrick(RF_BRICK(brick+1))->getInstrInfo().getSlotId());
                                const char * sn = REDDRAGONHW->GetBrick(RF_BRICK(brick+1))->getInstrInfo().getId().serialNum().c_str();
                                
                                line = "[PerRoleSettings/BoardUser/Inventory/Cage0/Slot";
                                line += slot;
                                line += "]\n";
                                outfile << line;
                                
                                //next line is instrument                       
                                line = "instrument=LTXC_RED_DRAGON\n";
                                outfile << line;
                                
                                //next line is p/n
                                line = "part_nm=979-1748\n";
                                outfile << line;
                                
                                //next line is s/n
                                line = "serial_nm="; 
                                line += sn;
                                line += "\n";
                                outfile << line;
                                
                                //next line is pin select
                                line = "sel_pins=Slot";
                                line += slot;
                                line += "Pins\n";
                                outfile << line;
                            }
                            
                            //advance input to line after instrument selection
                            while(line.compare("[PerRoleSettings/BoardUser/Loadboard]") != 0)
                                infile >> line;
                        }
                        
                        //these specific lines get delimited by spaces, keep them a single line
                        if(line.compare("AutoSave=No") == 0 || line.compare("auto") == 0 || line.compare("Page=Char") == 0)
                            line += " ";
                        else
                            line += "\n";
                        
                        outfile << line;
                    }//while infile
                    
                    if(!lineFound)
                        std::cout << "\nSoftware Engineering internal warning: line [PerRoleSettings/BoardUser/Inventory/Cage0] not found in \n" <<
                            copy_from << ". \nDCV automation scripts may not function properly. This will not affect regular DCV use." << std::endl;
                
                }
                else
                    outfile << infile.rdbuf();
                               
            }//if !fileExist
        }//filename
    }//if tester
}

//copies the hut automation script from the diags dir in the build if the script isn't present on the current system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::CopyHutAutomation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_CAL_OBJECT::CopyHutAutomation()
{
    const char *tester = getenv("LTX_TESTER");
    if (tester && *tester != '\0')
    {
        std::vector<std::string> files;
        files.push_back("hut_auto_run.py");
        
        for(auto filename : files)
        {       
            std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/checker_data/hut_automation/");
            
            if(!opendir(copy_to.c_str()))
                mkdir(copy_to.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
            
            copy_to += filename;
            
            if (!fileExist(copy_to))
            {
                std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("reddragon");
                std::string copy_from = diagTaskPaths[0] + "/hut_automation/" + filename; 
                std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
                std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
                
                outfile << infile.rdbuf();
                               
            }//if !fileExist
        }//filename
    }//if tester
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_CAL_OBJECT::Debug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_CAL_OBJECT::Debug(const char* format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	std::string name = getenv("HOME");
	name += "/reddragon.log";
	FILE* log = fopen(name.c_str(), "a+");
	fprintf(log, "%s", str); 
	fclose(log);
}
