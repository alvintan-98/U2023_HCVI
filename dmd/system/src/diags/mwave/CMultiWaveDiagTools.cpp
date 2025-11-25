// mw diag

#include "CMultiWaveDiagTools.h"


// diamond

#include <CSCRM_ResMap.h>                    //    CSCRM_ResMap class
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include <map>                               //    STL map class
#include <set>



// std

#include <cmath>
                                                    
using namespace std;
using namespace CSC;
using namespace CSC::DMD;
                        
CSCMultiWaveTaskBase::CSCMultiWaveTaskBase() : CSimpleTaskBase<CSCMultiWaveType>( csc::keInstrumentType_MULTI_WAVE )
{
}

CSCMultiWaveTaskBase::~CSCMultiWaveTaskBase()
{
}

csc::SignalID CSCMultiWaveTaskBase::channelToSignal(csc::UINT32 channel)
{	
	unsigned int channelPosition = 0;
	
	if( channel == (csc::UINT32) allChannels())
	{
		channelPosition = CP_ALL_CHANNELS;
	}
	else if( channel == (csc::UINT32) allAwgChannels())
	{
		channelPosition = CP_AWG_CHANNELS;
	}
	else if( channel == (csc::UINT32) allAcpChannels())
	{
		channelPosition = CP_ACP_CHANNELS;
	}
	else
	{	
		for(std::vector<int>::const_iterator it = channels().begin(); it != channels().end(); ++it)
		{
			if(channel == (csc::UINT32) *it)
			{
				break;
			}
			
			channelPosition ++;
		}
	};
	
	// if nothing is found there are all channels

	csc::UINT32 result = csc::keInstrumentType_MULTI_WAVE << 24 | channelPosition + (getSlot() * 16); 
	//cerr << "CSCMultiWaveTaskBase::channelToSignal(" << channel << "); s=" << getSlot() << " -> " << hex << result << endl;
	return result;
}

int CSCMultiWaveTaskBase::allChannels() 
{
	return CP_ALL_CHANNELS;           
}	
                           
int CSCMultiWaveTaskBase::allAwgChannels() 
{
	return CP_AWG_CHANNELS;           
}

int CSCMultiWaveTaskBase::allAcpChannels() 
{
	return CP_ACP_CHANNELS;           
}

/**
******************************************************************************

@brief loadDiagonalResMap

@param 

@return status

*****************************************************************************/

void CSCMultiWaveTaskBase::staticLoadDiagonalResMap(int slot, int numOfInstruments,unsigned int channelSelection)
{

	//cout << "CSCMultiWaveTaskBase::staticLoadDiagonalResMap(" << slot << "," << hex << channelSelection << ");" << endl;

	csc::teInstrumentType currentInstrumentType;
	                                         
	csc::UINT32 site_count   = 1; //  assumption for unit test
	csc::UINT32 module_count = 4; 
	csc::UINT32 slot_count   = csc::KMAX_SLOT; //  Max of Slot 
							
	unsigned int numOfMultiWaveInstruments = numOfInstruments;
	
	CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
	pResMap->init( numOfMultiWaveInstruments, site_count, module_count, slot_count); 					// !! there will only 2 boards init (from begining, so the real boardnum is not relevant)
	
	bool bMultiwave = false;
	
	csc::UINT32 multiWaveBordNum = 0;
	
	CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
	CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
		csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(entry.get_m_instrumentType(), 0);
		csc::UINT32 res_slot = entry.get_m_slot();
		
		currentInstrumentType 						= getInstrumentType( instrumentType_ID );
	
		if( currentInstrumentType == csc::keInstrumentType_MULTI_WAVE)
		{
			unsigned int mwChannelCount = 8;
			
			// resource_ID = $IIII RSBB
			
			csc::UINT32 resource_ID = ((instrumentType_ID & 0xffff) << 16) | ((res_slot & 0xff) << 8) | (multiWaveBordNum  & 0xff);
	
			multiWaveBordNum++;	// we have only multiwave boards, so goto next
			
			if( bMultiwave == false )
			{            
				pResMap->getResMap()->addInstrumentType(getInstrumentType(instrumentType_ID), 4096, 0, mwChannelCount); 
				bMultiwave = true;
			}
		
			try
			{
				pResMap->getResMap()->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_slot);
			}
			catch( ... )
			{
				cerr << "CSCMultiWaveTaskBase::loadDiagonalResMap: addResource for slot = " << res_slot << " fails!" << endl;
			}
				
			// fill with selected channels
			
			unsigned int signalOffset   = res_slot * 16;			
			unsigned int signalPosition = signalOffset;
			
			for(unsigned int tSig = 0; tSig < mwChannelCount; tSig++)
			{
				if( (1 << tSig) & channelSelection)
				{   
				
					//cout << "try to add at pos " << dec << signalPosition << "	value " <<hex <<  ((1 << tSig) & channelSelection) << endl;
					
					csc::UINT32 uiSignalID = (instrumentType_ID << 16) | signalPosition;
					pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, 0, resource_ID, tSig);
					
					signalPosition++; 
				}
			} 
			
			signalPosition = signalOffset + CP_ALL_CHANNELS;
			
			// 8 is all
			
			for(unsigned int bitCount = 0; bitCount < mwChannelCount; bitCount++)
			{
				if((1<<bitCount) & channelSelection)
				{
					csc::UINT32 uiSignalID = (instrumentType_ID << 16) + signalPosition;	
					pResMap->getResMap()->addSignalGroup(uiSignalID, 0, resource_ID, bitCount );
				}
			}
			
			signalPosition = signalOffset +  CP_AWG_CHANNELS; 
			
			unsigned int awgCSelection = channelSelection & 0x55;
			unsigned int acpCSelection = channelSelection & 0xaa;
			
			// 9 is awg
			
			for(unsigned int bitCount = 0; bitCount < mwChannelCount; bitCount++)
			{
				if((1<<bitCount) & awgCSelection)
				{
					csc::UINT32 uiSignalID = (instrumentType_ID << 16) + signalPosition;	
					pResMap->getResMap()->addSignalGroup(uiSignalID, 0, resource_ID, bitCount );
				}
			}
			
			signalPosition = signalOffset + CP_ACP_CHANNELS; 
			
			// 10 is acp
			
			for(unsigned int bitCount = 0; bitCount < mwChannelCount; bitCount++)
			{
				if((1<<bitCount) & acpCSelection)
				{
					csc::UINT32 uiSignalID = (instrumentType_ID << 16) + signalPosition;	
					pResMap->getResMap()->addSignalGroup(uiSignalID, 0, resource_ID, bitCount );
				}
			}
			//} 
		}     
	}                        
    
	//  instantiate instrument manager
	
	CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
	//  set qualified sites
	
	pResMap->getResMapInterface()->setQualifiedSite(0, true);
	//  introduce Resource Map to Instrument Manager
	
	vector<csc::UINT32> failSlotVec;
	vector<csc::UINT32> failInstVec;
	
	pIManager->initResourceMap(pResMap, failSlotVec, failInstVec);
	
	//  generate signal/site map memory images
	
	pResMap->generateTables();
	pIManager->loadResource();
		
	// set qualified sites, only site 0 is qualified
	
	csc::UINT32 siteBits[8] = {1, 0, 0, 0, 0, 0, 0, 0};  
	pIManager->setQualifySite(site_count, siteBits);
}


// this is OSI conversion type function for "displayDcData"

int CSCMultiWaveTaskBase::displayDcDataOSI( int testINumber, 
                                            int channel,
                                            const std::string& testName,
                                            const std::string& resultName,
                                            STI_UNITS unit,
                                            double expectValue,
                                            double actualValue,
                                            double highGB,
                                            double lowGB,
                                            double offsetAdj,
                                            double rngError,
                                            int useFsrError,
                                            double fsrError,
                                            double fsRange,
                                            int calVal,
                                            int slot)
{
	double	vHiLimit  		= 0;
	double	vLoLimit  		= 0;
	double	noCalError      = 1; //1=no additional error
	
	stringstream resultNameStream;
	
	fsRange = fabs(fsRange);
	channel &=0xFFFF;
	
    resultNameStream << testName << "-" << resultName;
   
	if(!calVal)  //no cal values
	{
		noCalError = 4.0; //more error room WITHOUT cal values
	}
	
	// use noCalError multiplier x offset error??
	
	if (useFsrError==1)		// limit calculation over FSR error
	{
		//                          ======== hardware % gain error  *  ==== guardband adjust ==========
		vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (highGB/100.0)));
		vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (lowGB/100.0)));
	}
	else			// limit calculation over measError and offset  !!! tbd not coded
	{
		//                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========    
		vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (highGB/100.0)));
		vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (lowGB /100.0)));
	}

	
	bool cresult =  m_dlog->DLog (testINumber, 
	    m_testName,
		actualValue,
		vLoLimit, 
		vHiLimit, 
		unit, 
		resultNameStream.str().c_str(), // comment
		slot,
		channel); 
	
	int retFail = 0;	
    if	(!cresult)
	{
	  setFail();
	  retFail = 1;
    } 	
		
	return retFail;
}

// This is used to display data in dB unit
int CSCMultiWaveTaskBase::displaydBDataOSI( int testINumber, 
                                            int channel,
                                            const std::string& testName,
                                            const std::string& resultName,
                                            STI_UNITS unit,
                                            double expectValue,
                                            double actualValue,
                                            double highGB,
                                            double lowGB,
                                            double offsetAdj,
                                            double rngError,
                                            int useFsrError,
                                            double fsrError,
                                            double fsRange,
                                            int calVal,
                                            int slot)
{
	double	vHiLimit  		= 0;
	double	vLoLimit  		= 0;
	double	noCalError      = 1; //1=no additional error
	
	stringstream resultNameStream;
	
	fsRange = fabs(fsRange);
	channel &=0xFFFF;
	
    resultNameStream << testName << "-" << resultName;
   
	if(!calVal)  //no cal values
	{
		noCalError = 4.0; //more error room WITHOUT cal values
	}
	
	// use noCalError multiplier x offset error??
	
	if (useFsrError==1)		// limit calculation over FSR error
	{
		//                          ======== hardware % gain error  *  ==== guardband adjust ==========
		vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (highGB/100.0)));
		vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (lowGB/100.0)));
	}
	else			// limit calculation over measError and offset  !!! tbd not coded
	{
		//                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========    
		vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (highGB/100.0)));
		vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (lowGB /100.0)));
	}

	
	bool cresult =  m_dlog->DLog (testINumber, 
        slot,
        channel,
        actualValue,
        TR_NO_FLOAT,
        vLoLimit,
        vHiLimit,
        DLOG_SCALE_AUTO,
        DCV::DLOG_UNIT_DB,
		resultNameStream.str().c_str(), // comment
        4,
        STDF_RATIO_10LOG);

	int retFail = 0;	
    if	(!cresult)
	{
	  setFail();
	  retFail = 1;
    } 	
		
	return retFail;
}



double CSCMultiWaveTaskBase::measDMM(double measTime)
{
   double result=1; // SPR KS was - result = 0, changed to 1, to exclude dividing to 0 in calibration tasks
   if(vm() != 0)
	   result = vm()->measRes();
   return (result);
  
   
}

bool CSCMultiWaveTaskBase::loopMsmnt(bool passed)
{
   int res = ReportMsrmntResult((passed==0)?keTR_PASSED:keTR_FAILED);
   if((res == keCMD_STOP) 
      || (res == keCMD_MAX_FAIL)) {
      throw AbortTestException(GetName());
   } else if(res == keCMD_REPEAT_MEASUREMENT) {
      return true;
   } else {
      return false;
   }
}

