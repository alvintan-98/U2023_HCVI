// ***************************************************************************** 
// DMD_DSPCapt.cpp
// ***************************************************************************** 
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "DMD_DSPCapt.h"
#include "CSCRM_ResMap.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "UODResMapInterface.h"
#include <UTL_ModelSupport.h>
#include <Profiler/Region_Timer.hxx>
using namespace NS_DMD_DSPCAPT;
static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

const char* ev_Indent (int indent);

// ***************************************************************************************
//     DMD_DSPCaptMgr class
// ***************************************************************************************

unsigned int DMD_DSPCaptMgr::INVALID_CHANNEL_NUM = 100;

DMD_DSPCaptMgr::DMD_DSPCaptMgr(int namespaceID) :
    _namespaceID(namespaceID), _mapDESSignal(), _dspCapts()
{
}

DMD_DSPCaptMgr::~DMD_DSPCaptMgr()
{
    // _mapDESSignal is only deleted when DMD_DSPCaptMgr is deleted. Trying to avoid allocating int[MAX_DES * 2] all the time
    std::map<csc::ResID, unsigned int *>::iterator mapIter;
    for( mapIter =  _mapDESSignal.begin(); mapIter != _mapDESSignal.end(); ++mapIter ) 
    {
        if(mapIter->second) {
            delete[] mapIter->second;
            mapIter->second = NULL;
        }
    }
    _mapDESSignal.clear();
}

// get capture manager for namespace
DMD_DSPCaptMgr * DMD_DSPCaptMgr::getInstance(int namespaceID)
{
    static std::map<int, DMD_DSPCaptMgr> _dspCaptMgrs;

    std::pair<std::map<int, DMD_DSPCaptMgr>::iterator, bool> ret;
    ret = _dspCaptMgrs.insert( std::pair<int, DMD_DSPCaptMgr>(namespaceID, DMD_DSPCaptMgr(namespaceID)) );
    
    return &(ret.first->second);
}

bool DMD_DSPCaptMgr::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sStart of DMD_DSPCaptMgr::debugDump ()\n", EV_NS(ev_Indent(indent)));
    fprintf(fp, "%sthis = %p\n", EV_NS(ev_Indent(indent+1)), this);	// 32_to_64_porting
    fprintf(fp, "%sNamespaceID = %d\n", EV_NS(ev_Indent(indent+1)), getNamespaceID());
    fprintf(fp, "%sCurrent DeSerializer Allocation:\n", EV_NS(ev_Indent(indent+1)));

    const unsigned int MAX_DES = 4;
    std::map<csc::ResID, unsigned int *>::const_iterator mapIter;

    for( mapIter =  _mapDESSignal.begin(); mapIter != _mapDESSignal.end(); ++mapIter ) 
    {
        fprintf(fp, "%sSlot = %d, Channels: ", EV_NS(ev_Indent(indent+2)), (unsigned int)getSlot(mapIter->first));
        if(mapIter->second) {
            unsigned int* pArrayDESSignal = mapIter->second;

            fprintf(fp, "VMC[0] = ");
            for(unsigned int i = 0; i < (MAX_DES); i++)
            {
                if (pArrayDESSignal[i] != 100) {
                   fprintf(fp, "%d, ", pArrayDESSignal[i]);
                }
                else {
                   fprintf(fp, "-, ");
                }
            }
            fprintf(fp, ", VMC[1] = ");
            for(unsigned int i = MAX_DES; i < (MAX_DES * 2); i++)
            {
                if (pArrayDESSignal[i] != 100) {
                   fprintf(fp, "%d, ", pArrayDESSignal[i]);
                }
                else {
                   fprintf(fp, "-, ");
                }
            }

            fprintf(fp, "\n");
        }
    }

    fprintf(fp, "%sNumber of DSP Captures = %zd\n", EV_NS(ev_Indent(indent+1)), _dspCapts.size());

    for (DMD_DSPCaptMap::const_iterator Iter = _dspCapts.begin(); Iter != _dspCapts.end(); ++Iter) 
    {
        Iter->second.debugDump(fp, indent+2);
    }
    fprintf(fp, "%sEnd of DMD_DSPCaptMgr::debugDump ()\n", EV_NS(ev_Indent(indent)));

    return true;
}

DMD_DSPCapt * DMD_DSPCaptMgr::addDSPCapture(const StringS& name, DigitalCaptureTypeS type, const PinML &pins, const StringS &captureRef, const UnsignedS &maxWords, const UnsignedS &wordSize, const WordOrientationS &orient)
{  
    clearDSPCapture(name);
    _dspCapts[name] = DMD_DSPCapt(name, type, pins, captureRef, maxWords, wordSize, orient);
    return &(_dspCapts[name]);
}

DMD_DSPCapt * DMD_DSPCaptMgr::findDSPCapture(const StringS & name)
{
    DMD_DSPCapt *dspCapt = NULL;
    DMD_DSPCaptMap::iterator iter= _dspCapts.find(name);
    if (iter!= _dspCapts.end())
    {
        dspCapt = &(iter->second);
    }
    return dspCapt;
}

void DMD_DSPCaptMgr::clearDSPCapture(const StringS& name)
{
    _dspCapts.erase(name);
}

void DMD_DSPCaptMgr::clearAllDSPCaptures()
{
    _dspCapts.clear();
}

void DMD_DSPCaptMgr::clearDESMapSignal()
{
    // clear old allocation
    const unsigned int MAX_DES = 4;
    std::map<csc::ResID, unsigned int *>::iterator mapIter;
    for( mapIter =  _mapDESSignal.begin(); mapIter != _mapDESSignal.end(); ++mapIter ) 
    {
	unsigned int* pArrayDESSignal = mapIter->second;
	for(unsigned int i = 0; i < (MAX_DES * 2); i++)
        {
	    pArrayDESSignal[i] = INVALID_CHANNEL_NUM;
        }
    }
}

// ported to here from CSCDCM_CaptureSet::createapDESNumber() for diamond
bool DMD_DSPCaptMgr::createMapDESNumber(int domainId)
{
    // clear old map   
    clearDESMapSignal();

    NS_DMD_DSPCAPT::VmcChMap activeVmcChMap;

    UTL_DIGITAL_CAPTURE_LIST &startedCaptureList = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->GetStartedDigitalCaptures()[domainId];

    // merge Resources for all Started Captures for Active Sites 
    for (UTL_DIGITAL_CAPTURE_LIST::const_iterator captureIter = startedCaptureList.begin(); captureIter != startedCaptureList.end(); ++captureIter) {
        if ((*captureIter)->GetDigitalCaptureType() != DIGITAL_CAPTURE_SERIAL) {
            continue;
        }       
        NS_DMD_DSPCAPT::DMD_DSPCapt* pDMD_DSPCapt = findDSPCapture((*captureIter)->GetName());
        if (pDMD_DSPCapt != NULL)
        {          
            NS_DMD_DSPCAPT::SiteVmcChMap& tempSiteVmcChMap = pDMD_DSPCapt->getSiteVmcChMap();
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
            {
                for (NS_DMD_DSPCAPT::VmcChMap::const_iterator vmcChMapIter = tempSiteVmcChMap[*siteIter].begin(); vmcChMapIter != tempSiteVmcChMap[*siteIter].end(); ++vmcChMapIter)
                {
                    activeVmcChMap[vmcChMapIter->first] += vmcChMapIter->second;                   
                } // vmcChMapIter
            } // siteIter
        }
    } // captureList

    // assign DeSerializers 
    UODResMapInterface *uodIF = UODResMapInterface::Instance();
    const int NumVmcs  = 2;
    const unsigned int MAX_DES = 4;
    for (NS_DMD_DSPCAPT::VmcChMap::const_iterator vmcChMapIter = activeVmcChMap.begin(); vmcChMapIter != activeVmcChMap.end(); ++vmcChMapIter)
    {
        int vmcIndex = (*vmcChMapIter->second.begin())/48;
        int arrayIndex = vmcChMapIter->first;
        int cageSlotIndex = (arrayIndex - vmcIndex)/NumVmcs;
        // get the deserializer allocation map for this instrument
        csc::ResID resID = uodIF->getResID(cageSlotIndex);
        if (resID < 0) {
            UTL_ReportError(UTL_ERR_INTERNAL, "Failed to get csc::ResID from slot.", NO_SITES, (UnsignedS)resID, __FILE__, __LINE__);
            return false;
        }

        std::map<csc::ResID, unsigned int *>::iterator mapIter = _mapDESSignal.find(resID);
        unsigned int* pArrayDESSignal;
        if(mapIter != _mapDESSignal.end()) {
            pArrayDESSignal = mapIter->second;
        }
        else {
            pArrayDESSignal = new unsigned int[MAX_DES * 2] ;
            for(unsigned int i = 0; i < (MAX_DES * 2); i++)
                pArrayDESSignal[i] = INVALID_CHANNEL_NUM;
            _mapDESSignal.insert(std::make_pair(resID, pArrayDESSignal));
        }

        // point MC0 and MC1 to available deserializers
        unsigned int MC0(0), MC1(0);
        for (LTXC::Cosmos::BitMask::iterator bitMaskIter = vmcChMapIter->second.begin(); bitMaskIter != vmcChMapIter->second.end(); ++bitMaskIter)
        {
            if (vmcIndex == 0) {
                if(MC0 >= MAX_DES){
                    UTL_ReportError(UTL_ERR_RESOURCE_UNAVAILABLE, 
                                    "Requesting more than 4 deserialization units on DPin96 MC0", 
                                    NO_SITES, 
                                    UnsignedS(MC0+1), 
                                    __FILE__, 
                                    __LINE__);
                    return false;
                }
                pArrayDESSignal[MC0] = *bitMaskIter;
                MC0++;
            }
            else {
                if(MC1 >= MAX_DES){
                    UTL_ReportError(UTL_ERR_RESOURCE_UNAVAILABLE, 
                                    "Requesting more than 4 deserialization units on DPin96 MC1", 
                                    NO_SITES, 
                                    UnsignedS(MC1+1), 
                                    __FILE__, 
                                    __LINE__);
                    return false;
                }
                pArrayDESSignal[MC1+MAX_DES] = *bitMaskIter;
                MC1++;
            }
        }   
    } // vmcChMapIter
    return true;
}

// ported to here from CSCDCM_CaptureSet::getDESNumber() for diamond
unsigned int DMD_DSPCaptMgr::getDESNumber(const PinML& pin,
					  const unsigned long siteNum, 
					  int hwType, 
					  csc::ResID& resID, 
					  csc::Channel& signalChannel,
					  csc::UINT32& desNumInUse)
{
    const unsigned int MAX_DES = 8;
    const unsigned int MAX_DES_div_2 = 4;

    csc::SignalID signalID = UTL_DMDGetSignalID(UTL_GetInternalPinML(pin), hwType);
    std::vector<CSCRM_ResChannelPair*>* resChannel = CSCRM_ResMap::getInterface()->getResChannel(signalID, siteNum);
    resID = resChannel->front()->getResource();
    signalChannel = resChannel->front()->getChannel();
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();

    std::map<csc::ResID , unsigned int*> mapDESSignal = DMD_DSPCaptMgr::getInstance(namespaceID)->getDESMapSignal();
    std::map<csc::ResID , unsigned int*>::iterator iter = mapDESSignal.find(resID);

    // cout << "DMD_DSPCapt::getDESNumber(resID = 0x" << hex << resID << ", signalChannel = " << signalChannel << ")";

    unsigned int DESNum = MAX_DES;
    if(iter != mapDESSignal.end()){
        unsigned int *pDesNum = iter->second;
        for( int i = 0; i < MAX_DES; i++ ) {
            if( *pDesNum == signalChannel ) {
                DESNum = i;
		// cout << ", found DES number = " << i << endl;
                break;
            } 
            pDesNum++;
        }

	if(DESNum < MAX_DES) { // now that we've found the DES number
	    // get the total number of deserializers used on the VMC
	    desNumInUse = 0;
	    pDesNum = iter->second;
	    if(DESNum >= MAX_DES_div_2) { // we are looking at VMC1
		pDesNum += MAX_DES_div_2; 
	    }
	    for( int i = 0; i < MAX_DES_div_2; i++ ) {
		if(*pDesNum != DMD_DSPCaptMgr::INVALID_CHANNEL_NUM) {
		    desNumInUse++;
		}
		pDesNum++;
	    }
        }
        else {
	    UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch the deserializer number. Signal channel should have been assigned a deserializer earlier.", NO_SITES, UnsignedS(DESNum + 1), __FILE__, __LINE__);
        }
    } else {
	UTL_ReportError(UTL_ERR_INTERNAL, "Signal to deserializer map is empty for serial capture.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return DESNum;
}

// For all DspCaptureRef pins in all patterns in the burst, register those pins with the InstrumentManager
// so they can be excluded when determining the burst pass/fail status
void DMD_DSPCaptMgr::registerDspCapturePins()
{
    Region_Timer rt( "DMD_DSPCaptMgr::registerDspCapturePins()", __FILE__, __LINE__, 0 );
    try {
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        instrMgr->clearPinFailCountFilter();

		std::map<int, UTL_DIGITAL_CAPTURE_LIST>& captures = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->GetStartedDigitalCaptures();

		for (std::map<int, UTL_DIGITAL_CAPTURE_LIST>::iterator domainItr = captures.begin(); domainItr != captures.end(); ++domainItr) {
			int DomainId = domainItr->first;

			for (std::vector<UTL_DIGITAL_CAPTURE_WAVEFORM *>::iterator itr = domainItr->second.begin(); itr != domainItr->second.end(); ++itr) {
				UTL_DIGITAL_CAPTURE_WAVEFORM *capture = (*itr);
				PinML pins = capture->GetPins();

				if (pins.ValidGroup() && pins.GetNumPins() > 0) {
					// this hardware type works for either DD1096-32 or DD1096-64
					int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
					utl_IPinML iPins = UTL_GetInternalPinML(pins);
					utl_HWAttr hwAttr = GetDigitalFilter();
					iPins.SetFilter(hwAttr);
					const LTXC::Core::Resource d96Rsrcs(iPins.GetFilteredTesterBusResource());
					if(!d96Rsrcs.empty()) {
					csc::SignalID sigId = UTL_DMDGetSignalID(iPins, hwType);
						instrMgr->addToPinFailCountFilter(sigId);
					}
				}
			}
		}
	}
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************************
//     DMD_DSPCapt class
// ***************************************************************************************

DMD_DSPCapt::DMD_DSPCapt(const StringS &name, DigitalCaptureTypeS type, const PinML &pins, const StringS &captureRef, const UnsignedS &maxWords, const UnsignedS &wordSize, const WordOrientationS &orient):
    _name(name), _type(type), _pins(pins), _captureRef(captureRef), _maxWordCount(maxWords), _wordSize(wordSize), _orientation(orient), _hasResourceConflict(false)
{ 

    if (_type == DIGITAL_CAPTURE_SERIAL) {

        const int NumVmcs  = 2;

        // cache Map for LoadedSites, user can dynamically change ActiveSites anytime.
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        utl_HWAttr hwAttr = GetDigitalFilter();
        iPins.SetFilter(hwAttr);
        int numPins = iPins.GetNumPins();
        int numSites = 0;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(numSites);

        for (int siteIndex = 0; siteIndex < numSites; siteIndex++)
        { 
            VmcChMap tempVmcChMap;
            for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
            {
                const utl_PinSRec iPinSRec = iPins.GetFilteredPinRec(sites[siteIndex], pinIndex);

                if (iPinSRec.Valid())
                {
                    int cageSlotIndex = iPinSRec.GetBoardSlot ();
                    int slotChannel   = iPinSRec.GetBoardChannel ();
                    int vmcIndex      = slotChannel / 48;    // 0 for slotChannel = 0..47, 1 for slotChannel = 48..95
                    int arrayIndex    = (cageSlotIndex * NumVmcs) + vmcIndex;                      
                    tempVmcChMap[arrayIndex] += slotChannel;
                    if (tempVmcChMap[arrayIndex].numBits() > 4) {
                        _hasResourceConflict = true;
                    }
                }                  
            } 
            _siteVmcChMap[sites[siteIndex]] = tempVmcChMap;    
        } 
    }
}

bool DMD_DSPCapt::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sStart of DMD_DSPCapt::debugDump ()\n", EV_NS(ev_Indent(indent)));
    fprintf(fp, "%sthis = %p\n", EV_NS(ev_Indent(indent+1)), this);	// 32_to_64_porting
    fprintf(fp, "%sName = %s\n", EV_NS(ev_Indent(indent+1)), (const char *)_name);
    fprintf(fp, "%sType = %s\n", EV_NS(ev_Indent(indent+1)), (_type == DIGITAL_CAPTURE_SERIAL)? "DIGITAL_CAPTURE_SERIAL" : "DIGITAL_CAPTURE_PARALLEL");
    fprintf(fp, "%sPins = %s\n", EV_NS(ev_Indent(indent+1)), (const char *)_pins.GetName());
    fprintf(fp, "%sCaptureRef = %s\n", EV_NS(ev_Indent(indent+1)), (const char *)_captureRef);
    fprintf(fp, "%sWordCount = %d\n", EV_NS(ev_Indent(indent+1)), _maxWordCount);
    fprintf(fp, "%sWordSize = %d\n", EV_NS(ev_Indent(indent+1)), _wordSize);
    fprintf(fp, "%sOrientation = %s\n", EV_NS(ev_Indent(indent+1)), (_orientation == WORD_MSB_FIRST)? "WORD_MSB_FIRST" : "WORD_LSB_FIRST");
    fprintf(fp, "%sHas resource conflict within Loaded Sites? = %s\n", EV_NS(ev_Indent(indent+1)), (_hasResourceConflict == true)? "Yes" : "No");
    if (_type == DIGITAL_CAPTURE_SERIAL) {
        for (SiteVmcChMap::const_iterator siteVmcChMapIter = _siteVmcChMap.begin(); siteVmcChMapIter != _siteVmcChMap.end(); ++siteVmcChMapIter) {
            fprintf(fp, "%sSite[%d] Channel Map: \n", EV_NS(ev_Indent(indent+1)), siteVmcChMapIter->first);
            for (VmcChMap::const_iterator vmcChMapIter = (siteVmcChMapIter->second).begin(); vmcChMapIter != (siteVmcChMapIter->second).end(); ++vmcChMapIter) {
                 fprintf(fp, "%sVMC[%d] = %s\n", EV_NS(ev_Indent(indent+2)), vmcChMapIter->first, (vmcChMapIter->second.str()).c_str());
            }
        }
    }
    fprintf(fp, "%sEnd of DMD_DSPCapt::debugDump ()\n", EV_NS(ev_Indent(indent)));

    return true;
}



