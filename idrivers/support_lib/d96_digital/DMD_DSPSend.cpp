// ***************************************************************************** 
// DMD_DSPSend.cpp
// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "DMD_DSPSend.h"
#include <CInstrumentManager.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "DMD_PatternExec.h"
#include "DMD_BurstLoader.h"
#include <CSCDPIN96DRAMField.h>
#include <string>                            //    STL string class
#include <sstream>
extern bool LtxUnitTestProgram;
// #include <Profiler/Region_Timer.hxx>

static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
    }
    return DigitalFilter;
}

// ***************************************************************************************
//     DMD_DSPSendMgrs class
// ***************************************************************************************

DMD_DSPSendMgrs *DMD_DSPSendMgrs::_instance = NULL;  

DMD_DSPSendMgrs::DMD_DSPSendMgrs()
{
}

DMD_DSPSendMgrs::~DMD_DSPSendMgrs()
{
    for(iterator iter = begin(); iter != end(); ++iter)
    {
 	DMD_DSPSendMgr *mgr = iter->second;
	if(mgr) {
            delete mgr;
 	}
    }
    clear();
}

DMD_DSPSendMgr* DMD_DSPSendMgrs::getInstance()
{
    if (!_instance)
    {
        _instance = new DMD_DSPSendMgrs();
    }
    
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();

    if(namespaceID == UTLBaseWrapper::InvalidID) {
	UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to call a DSP Send API.");
    }

    DMD_DSPSendMgr* mgr = NULL;
    iterator it = DMD_DSPSendMgrs::_instance->find(namespaceID);

    if (it == DMD_DSPSendMgrs::_instance->end())
    {
        mgr =  new DMD_DSPSendMgr();
        DMD_DSPSendMgrs::_instance->insert(std::make_pair(namespaceID, mgr));
    }
    else {
        mgr = it->second;
    }

    return mgr;
}

// ***************************************************************************************
//     DMD_DSPSendMgrs class
// ***************************************************************************************
DMD_DSPSendMgr::DMD_DSPSendMgr()
{
    _extendedDSPStatus = CSCInstrumentManager::getIMInstance()->getDPIN96ExtendedDSPStatus();
}

DMD_DSPSendMgr::~DMD_DSPSendMgr()
{
    clearDSPSendMap(UTL_VOID);
}

bool DMD_DSPSendMgr::debugDump(FILE *fp) const
{
    fprintf(fp, "Start of DMD_DSPSendMgr::debugDump ()\n");

    for ( DMD_DSPSendMap::const_iterator itr = _dspSends.begin(); 
	  itr != _dspSends.end(); ++itr )
    {
	(itr->second)->debugDump(fp);
    }

    for ( DMD_DSPSendMap::const_iterator itr = _dspSendGroups.begin(); 
	  itr != _dspSendGroups.end(); ++itr )
    {
	(itr->second)->debugDump(fp);
    }

    fprintf(fp, "End of DMD_DSPSendMgr::debugDump ()\n");

    return true;
}

DMD_DSPSend * DMD_DSPSendMgr::addDSPSend(const StringS& name, bool isGroup, int hwType)
{
    DMD_DSPSend *send = new DMD_DSPSend(name, isGroup, hwType);
    if(isGroup) {
	_dspSendGroups[name] = send;
    }
    else {
	_dspSends[name] = send;
    }
    return send;
}

DMD_DSPSend * DMD_DSPSendMgr::findDSPSend(const StringS&name)
{
    DMD_DSPSendMap::iterator itr= _dspSends.find(name);
    if (itr!= _dspSends.end())
    {
        return itr->second;
    }
    return NULL;
}

DMD_DSPSend * DMD_DSPSendMgr::findDSPSendGroup(const StringS&name)
{
    DMD_DSPSendMap::iterator itr= _dspSendGroups.find(name);
    if (itr!= _dspSendGroups.end())
    {
        return itr->second;
    }
    return NULL;
}

bool  DMD_DSPSendMgr::clearDSPSendMap(const StringS& name)
{
    // std::cout << "-----In DMD_DSPSendMgr::clearDSPSendMap()" << endl;
    // debugDump(stdout);

    // clear all DSP Send if no name is specified
    if ( !name.Valid() || name.Length()== 0 )
    {
        for ( DMD_DSPSendMap::iterator itr = _dspSends.begin(); 
              itr != _dspSends.end(); ++itr )
        {
	    delete itr->second; 
        }
        _dspSends.clear();

	for ( DMD_DSPSendMap::iterator itr = _dspSendGroups.begin(); 
	      itr != _dspSendGroups.end(); ++itr )
	{
	    delete itr->second;
	}
	_dspSendGroups.clear();
        return true;
    }
    else // clear the DSP Send with that name
    {
	// if this send is not in a group
        DMD_DSPSendMap::iterator itr= _dspSends.find(name);
        if (itr!= _dspSends.end())
        {  
	    delete itr->second; 
	    _dspSends.erase(itr);
	    return true;
	}

	// this send belongs to a group, need to get the group name
	UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(name);
	if(!waveform) {
	    return false;
	}

        UTL_DIGITAL_SEND_GROUP *group = waveform->GetDigitalSendGroup();
        if(group) {
            group->ClearIsLoaded();
        }

	itr= _dspSendGroups.find(waveform->GetDigitalSendGroupName());
	if (itr!= _dspSendGroups.end())
	{  
	    delete itr->second; 
	    _dspSendGroups.erase(itr);
            return true;
	}

    }
    return false;
}

// for scan setup
int DMD_DSPSendMgr::getScanConfigId(int domainIdx)
{
    UTL_DIGITAL_SEND_LIST started_sends = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->GetStartedDSPSends()[domainIdx];
    if(!(started_sends.size() > 0)) {
	return -1;
    }

    UTL_DIGITAL_SEND_WAVEFORM* waveform = *(started_sends.begin());
    if(waveform) {
	if(waveform->GetDigitalSendGroup()) {
	    DMD_DSPSend *sendGroup = findDSPSendGroup(waveform->GetDigitalSendGroupName());
	    if(sendGroup) {
			return sendGroup->getScanConfigId();
		    }
		}
		else {
		    DMD_DSPSend *send = findDSPSend(waveform->GetName());
	    if(send) {
			return send->getScanConfigId();
		    }
		}
	    }
    return -1;
}

// physical scan start memory address
unsigned int DMD_DSPSendMgr::getScanAddr(int domainIdx)
{
    UTL_DIGITAL_SEND_LIST started_sends = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->GetStartedDSPSends()[domainIdx];
    if(!(started_sends.size() > 0)) {
	return 0;
    }

    UTL_DIGITAL_SEND_WAVEFORM* waveform = *(started_sends.begin());
    if(waveform) {
	if(waveform->GetDigitalSendGroup()) {
	    DMD_DSPSend *sendGroup = findDSPSendGroup(waveform->GetDigitalSendGroupName());
	    if(sendGroup) {
			return sendGroup->getScanAddr();
		    }
		}
		else {
		    DMD_DSPSend *send = findDSPSend(waveform->GetName());
	    if(send) {
			return send->getScanAddr();
		    }
		}
	    }
    return 0;
}

// ***************************************************************************************
//     DMD_DSPSend class
// ***************************************************************************************

DMD_DSPSend::DMD_DSPSend(const StringS &name, bool isGroup, int hwType):
    _name(name),
    _isGroup(isGroup),
    _hwType(hwType),
    _scanConfigId(-1),
    _scanMode(1),
    _dsmPid(0),
    _scanAddr(0)
{
}

DMD_DSPSend::~DMD_DSPSend()
{
    if(_dsmPid != 0)
    {
	DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
	PA->DeallocPattern(_dsmPid, DMD_SCAN_PATTERN);
	DMD_PatternAllocator::DeallocateDSMPid(_dsmPid);
	_dsmPid = 0;
       
    }
}

bool DMD_DSPSend::debugDump(FILE *fp) const
{
    fprintf(fp, "Start of DMD_DSPSend::debugDump ()\n");
    fprintf(fp, "	This = %p\n", this);	// 32_to_64_porting
    fprintf(fp, "	Name = %s\n", (const char *)_name);
    fprintf(fp, "	IsGroup = 0x%x\n", _isGroup);
    fprintf(fp, "End of DMD_DSPSend::debugDump ()\n");
   
    return true;
}

// create a scan configuration and allocate memory for loading the scan data
bool  DMD_DSPSend::resolveScanConfig()
{
    PinML pins;
    DigitalSendTypeS digitalSendType;
    unsigned int wordCount;
    unsigned int wordSize;
    unsigned int max_scan_chain_length = 0;

    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
    if(_isGroup) {
        UTL_DIGITAL_SEND_GROUP *group = digitalSendManager->FindDigitalSendGroup(_name);
        if(!group) {
            return false;
        }
	unsigned int listSize = group->GetDigitalSendListSize();
	ArrayOfPinML arrayPinML(listSize);
	int arrayIdx = 0;
	for(int i = 0; i< listSize; i++) {
	    const UTL_DIGITAL_SEND_WAVEFORM *waveform = group->GetDigitalSend(i);
	    if(waveform) {
		pins = waveform->GetPins();
		utl_IPinML iPins = UTL_GetInternalPinML(pins);
		utl_HWAttr hwType = GetDigitalFilter();
		iPins.SetFilter(hwType);
		const LTXC::Core::Resource d96Rsrcs(iPins.GetFilteredTesterBusResource());
		if(!d96Rsrcs.empty()) {
		    arrayPinML[arrayIdx++] = pins;
		    digitalSendType = waveform->GetDigitalSendType();
		    wordCount = waveform->GetWordCount();
		    wordSize = waveform->GetWordSize();
		    unsigned int scan_chain_length = (digitalSendType == DIGITAL_SEND_SERIAL)? wordCount*wordSize: wordCount;
		    if(scan_chain_length > max_scan_chain_length) {
			max_scan_chain_length = scan_chain_length;
		    }
		}
	    }
	}
	arrayPinML.Resize(arrayIdx);
	_scanConfigId = DMD_ScanSetup::SubmitScanSetup(arrayPinML, 0, true, _name);
	pins = group->GetPins();
    }
    else {
        UTL_DIGITAL_SEND_WAVEFORM *waveform = digitalSendManager->FindDigitalSendWaveform(_name);
        if(!waveform) {
	    return false;
        }
	pins = waveform->GetPins();
	digitalSendType = waveform->GetDigitalSendType();
	wordCount = waveform->GetWordCount();
	wordSize = waveform->GetWordSize();
        max_scan_chain_length = (digitalSendType == DIGITAL_SEND_SERIAL)? wordCount*wordSize: wordCount;
	_scanConfigId = DMD_ScanSetup::SubmitScanSetup(ArrayOfPinML(pins), 0, true, _name);
    }
    
    DMD_ScanSetup * scanSetup = DMD_ScanSetup::GetScanSetup(_scanConfigId);
    if( scanSetup == NULL)
    {
	// error
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"DMD_DSPSend::resolveScanConfig(): DMD_ScanSetup::GetScanSetup() returned NULL.",
			NO_SITES, 
			UTL_VOID,
			__FILE__, 
			__LINE__);
	return false;
    }

    // cache _scanMode locally
    _scanMode = scanSetup->GetScanMode();
    // check for resolve success 
    if (scanSetup->IsDirty())
    {
        if (! LtxUnitTestProgram ) {
            // error
            UTL_ReportError(UTL_ERR_INTERNAL, 
                            "DMD_ScanSetup::Resolve() failed...",
                            NO_SITES, 
                            UTL_VOID,
                            __FILE__, 
                            __LINE__);
        }
        return false;
    }

    // Now allocate new DSM pid and pattern memory
    _dsmPid = DMD_PatternAllocator::AllocateDSMPid();

    // calculate numAddrs
    unsigned int num_vectors_per_addr = CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
    unsigned int numAddrs = ((max_scan_chain_length + num_vectors_per_addr -1)/num_vectors_per_addr)*(1<<_scanMode);

    //std::cout << "DMD_DSPSend::resolveScanConfig()" << std::endl;
    // std::cout << "\tmax_scan_chain_length = " << max_scan_chain_length << ", num_vectors_per_address = " << num_vectors_per_addr   
    //           << ", numAddrs = " << numAddrs << std::endl;

    // allocate memory for scan data
    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    if(! PA->AllocPattern(numAddrs, _dsmPid, DMD_SCAN_PATTERN)) 
    {
	// assume that error will be reported by AllocPattern() function
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"DMD_DSPSend::resolveScanConfig(): DMD_PatternAllocator::AllocPattern() returned false.",
			NO_SITES, 
			UTL_VOID,
			__FILE__, 
			__LINE__);
	return false;
    }

    // cache _scanAddr locally
    unsigned int len = 0;
    if(!PA->GetPatternInfo(_dsmPid, _scanAddr, len, DMD_SCAN_PATTERN))
    {
	//report error
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"DMD_DSPSend::resolveScanConfig(): DMD_PatternAllocator::GetPatternInfo() returned false.",
			NO_SITES, 
			UTL_VOID,
			__FILE__, 
			__LINE__);
	return false;
    }

    //std::cout << "DMD_DSPSend::resolveScanConfig(), _scanAddr = 0x" << std::hex << _scanAddr 
    //<< ", _dsmPid = 0x" << std::hex << _dsmPid << ",len = " << std::dec << len << std::endl;

    // Initlize scanBusIDs in the newly allocated scan memory
    const utl_IPinML iPins = UTL_GetInternalPinML(pins);
    csc::SignalID signalID = UTL_DMDGetSignalID(iPins, _hwType);
    try {
        if (UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator() == false)
            CSCInstrumentManager::getIMInstance()->initScanBusID(signalID, _scanAddr, numAddrs, (1<<_scanMode) - 1);
    }
    catch(...)
    {
      	UTL_ReportError(UTL_ERR_INTERNAL, 
			"DMD_DSPSend::resolveScanConfig(): Hardware write failed (scanBusIDs).",
			NO_SITES, 
			UTL_VOID,
			__FILE__, 
			__LINE__);
	return false;
    }
    
    return true;
}

// NOTE: loadSend() function handles 2 types of data load.
// loadSendData() - Legacy load - At present this function does not support >32 bit (work pending for SPR144819)
// loadSendDataExtended() - Recently modified firmware to support 3 bit DSP
//                        - supports >32 bit
void DMD_DSPSend::loadSend(const StringS& name, const UnsignedM1D &data, bool extendedLoad)
{
    // Region_Timer rt ("DMD_DSPSend::loadSend", __FILE__, __LINE__, 0);
    (extendedLoad) ? loadSendDataExtended(name, data) : loadSendData(name, data);

}

bool DMD_DSPSend::checkLoadDataForSharedPins(const UnsignedM1D &data, UTL_DIGITAL_SEND_WAVEFORM* waveform)
{
    bool hasSharedPins(false);
    std::map<int, LTXC::Cosmos::BitMask> mapRsrcToSites; // map<ResourceId, sites> > sites that share same resource
    std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap; 

    int numPins = waveform->GetPins().GetNumPins();
    const utl_IPinML ipins = UTL_GetInternalPinML(waveform->GetPins());

    SiteIter siteItr = LoadedSites.Begin();
    for (; !siteItr.End(); ++siteItr) {
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
            int rscId = pinRec.GetResource(); 
            iterMap = mapRsrcToSites.find(rscId);
            if (iterMap != mapRsrcToSites.end()) {
                (iterMap->second) += siteItr.GetValue();
                hasSharedPins = true;
            }
            else {
                LTXC::Cosmos::BitMask siteMask;
                siteMask += siteItr.GetValue();
                mapRsrcToSites.insert(std::pair<int, LTXC::Cosmos::BitMask>(rscId, siteMask));
            }
        }
    }

    if (! hasSharedPins) {
        return true;
    }
  
    if ( (waveform->GetDigitalSendType() == DIGITAL_SEND_SERIAL) ) { 

        // Generic layer guarantees there is only one pin in SERIAL send
        if (numPins > 1) {
            UTL_ReportError(UTL_ERR_INTERNAL, "DMD_DSPSend::checkLoadDataForSharedPins() - More than one pin in Serial Send", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        LTXC::Cosmos::BitMask checkedSites;
        SiteIter siteItr = LoadedSites.Begin();
        for (; !siteItr.End(); ++siteItr) {
            if (checkedSites[siteItr.GetValue()]) {
                continue;
            }

            utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, 0);
            int rscId = pinRec.GetResource(); 
            iterMap = mapRsrcToSites.find(rscId);

            if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                unsigned int firstSite = ( *bitMaskIter );
                UnsignedS1D firstSiteData = data[ (UTL::SITE) firstSite ];
                ++bitMaskIter;
                for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                {
                    UnsignedS1D siteData = data[(UTL::SITE) *bitMaskIter];
                    if ( (siteData.Equal(firstSiteData)).AnyEqual(false) ) {
                        std::stringstream ss;
                        ss << "The pin \"" << (waveform->GetPins()) << "\" shares the same resource for Site " << firstSite << " and Site " 
                           << (*bitMaskIter) << ", however, the supplied data for waveform \"" << waveform->GetName() 
                           << "\" is not the same for these sites.";
                        UTL_ReportExtValidationWarning(ss.str().c_str());
                        return false;
                    }
                    checkedSites += (*bitMaskIter);                                       
                }
            }
            checkedSites += (siteItr.GetValue());
        } // siteItr
    }
    else if (waveform->GetDigitalSendType() == DIGITAL_SEND_PARALLEL) {
        int Mask[MAX_PINS_PER_WORD];
        int DataOffset[MAX_PINS_PER_WORD];

        // data for 35 bit send is expected to be packed in this format by user regardless of the orientation (MSB/LSB)
        //          data[0] = Bit31-Bit0            
        //          data[1] = Bit34-Bit32  

        // The Mask array defines the mask value for each bit in a data word to retrieve that bit.  
        // DataOffset array defines the offset into data for that bit
        int numDataPass = (waveform->GetWordSize() + DSP_WORD_SIZE - 1) / DSP_WORD_SIZE;
        for (int pass = 1; pass <= numDataPass; ++pass) 
        {
            int start = DSP_WORD_SIZE * (pass - 1);
            int end = (start + DSP_WORD_SIZE) > waveform->GetWordSize() ? (waveform->GetWordSize() - 1) : (start + DSP_WORD_SIZE - 1);  
            for (int bit = start; bit <= end; ++bit) 
            {            
                DataOffset[bit] = pass - 1;
                Mask[bit] = (1 << (bit % DSP_WORD_SIZE));    
            }
        }

        if (numDataPass > 1) {
            int bit=0;
            for (int pinIdx = numPins-1; pinIdx>=0; --pinIdx, ++bit) {

                LTXC::Cosmos::BitMask checkedSites;

                SiteIter siteItr = LoadedSites.Begin();
                for (; !siteItr.End(); ++siteItr) {
                    if (checkedSites[siteItr.GetValue()]) {
                        continue;
                    }

                    utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                    int rscId = pinRec.GetResource(); 
                    iterMap = mapRsrcToSites.find(rscId);

                    if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                        unsigned int firstSite = ( *bitMaskIter );
                        ++bitMaskIter;
                        for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                        {
                            for (int wordCount = 0; wordCount < waveform->GetWordCount(); ++wordCount)
                            {

                                unsigned int firstSiteData = data[(UTL::SITE) firstSite][(wordCount * numDataPass) + DataOffset[bit]] & Mask[bit];
                                unsigned int siteData = data[(UTL::SITE) *bitMaskIter][(wordCount * numDataPass) + DataOffset[bit]] & Mask[bit];
                                if ( firstSiteData != siteData ) {
                                    std::stringstream ss;
                                    ss << "The pin \"" << (waveform->GetPins()) << "\" shares the same resource for Site " << firstSite << " and Site " 
                                       << (*bitMaskIter) << ", however, the supplied data for waveform \"" << waveform->GetName() 
                                       << "\" is not the same for these sites.";
                                    UTL_ReportExtValidationWarning(ss.str().c_str());
                                    return false;
                                }
                            }
                            checkedSites += (*bitMaskIter);                                       
                        }
                    }
                    checkedSites += (siteItr.GetValue());
                } // siteItr
            } // pinIdx
        } // numDataPass 
        else {
            int bit=0;
            for (int pinIdx = numPins-1; pinIdx>=0; --pinIdx, ++bit) {

                std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap; 
                LTXC::Cosmos::BitMask checkedSites;

                SiteIter siteItr = LoadedSites.Begin();
                for (; !siteItr.End(); ++siteItr) {
                    if (checkedSites[siteItr.GetValue()]) {
                        continue;
                    }

                    utl_PinSRec pinRec = ipins.GetPinRec(*siteItr, pinIdx);
                    int rscId = pinRec.GetResource(); 
                    iterMap = mapRsrcToSites.find(rscId);

                    if (iterMap != mapRsrcToSites.end() && iterMap->second.isMulti()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskIter = iterMap->second.begin(); 
                        unsigned int firstSite = ( *bitMaskIter );
                        UnsignedS1D firstSiteData = data[ (UTL::SITE) firstSite ];

                        ++bitMaskIter;
                        for (; bitMaskIter != iterMap->second.end(); ++bitMaskIter)
                        {
                            UnsignedS1D siteData = data[(UTL::SITE) *bitMaskIter];
                            siteData &= Mask[bit];  // Apply mask for the bit
                            if ( (siteData.Equal(firstSiteData)).AnyEqual(false) ) {
                                if ( firstSiteData != siteData ) {
                                    std::stringstream ss;
                                    ss << "The pin \"" << (waveform->GetPins()) << "\" shares the same resource for Site " << firstSite << " and Site " 
                                       << (*bitMaskIter) << ", however, the supplied data for waveform \"" << waveform->GetName() 
                                       << "\" is not the same for these sites.";
                                    UTL_ReportExtValidationWarning(ss.str().c_str());
                                    return false;
                                }
                            }
                            checkedSites += (*bitMaskIter);                                       
                        }
                    }
                    checkedSites += (siteItr.GetValue());
                } // siteItr
            } // pinIdx
        } // numDataPass
    } // type
    return true;
}


void DMD_DSPSend::loadSendData(const StringS& name, const UnsignedM1D &data)
{
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
    DMD_ScanSetup * scanSetup = DMD_ScanSetup::GetScanSetup(_scanConfigId);
    if (!scanSetup)
    {
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"DMD_DSPSend::loadSendData(): DMD_ScanSetup::GetScanSetup() returned NULL.",
			NO_SITES, 
			UTL_VOID,
			__FILE__, 
			__LINE__);
        return;
    }
    // use passed in name, which is a send name; _name can be send name or group name
    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(name);
    if(!waveform) {
	return;
    }

    if ( UTL_DRIVER_MANAGER::IsExtendedValidation() && (! checkLoadDataForSharedPins(data, waveform) ) ) {
        return;
    }

    // load up to _wordCount
    unsigned int numWords = waveform->GetWordCount();

    // std::cout << "In DMD_DSPSend::loadSend(), scanAddr = 0x " << std::hex << scanAddr << std::dec << std::endl;

    // get loaded sites
    int nsites = 0;
    const SITE *Sites = UTL_SiteInfo::GetLoadedSites(nsites);

    const utl_IPinML iPins = UTL_GetInternalPinML(waveform->GetPins());
    int numPins = iPins.GetNumPins();
    csc::SignalID signalID = UTL_DMDGetSignalID(iPins, _hwType);

    std::vector<csc::UINT32> serial_bits;
    std::vector < std::vector<csc::UINT32> > parallel_bits(numPins);

    // Is data different among site? if not, we will load the same data array to all sites
    bool per_site_data = true;
    if((nsites > 1) && data == data[Sites[0]])
    {
	per_site_data = false;
    }

    // values need in the loop
    unsigned int wordSize = waveform->GetWordSize();
    UTL::WordOrientationS orientation = waveform->GetOrientation();
    for (int sIdx = 0; sIdx < nsites; sIdx++)
    {
        SITE site = Sites[sIdx];
        // dmd site number is 0 - nsites-1.
	std::vector<CSCRM_ResChannelPair*> *resChannels = pResMap->getResChannel(signalID, sIdx);
	std::vector<CSCRM_ResChannelPair*>::iterator pairItr;

	if (waveform->GetDigitalSendType() == DIGITAL_SEND_SERIAL)
	{
	    //std::cout << "data_size = "  << _wordSize << ", orientation = " << ((_orientation == WORD_LSB_FIRST)?"WORD_LSB_FIRST":"WORD_MSB_FIRST") << std::dec << std::endl;
	    // pack the data into "serial_bits" array
	    if(per_site_data || sIdx == 0)
	    {
		serial_bits.clear();
		serial_bits.reserve(numWords * wordSize);

		// fill in "serial_bits" with data
		const UnsignedS1D & site_data = data[site];
		unsigned long long mask = 0x1;
		unsigned long long data_word= 0;
		unsigned int wIdxInc = (wordSize+DSP_WORD_SIZE-1)/DSP_WORD_SIZE;
		for (unsigned int wIdx = 0; wIdx < numWords; wIdx ++)
		{
		    if (orientation == WORD_LSB_FIRST)
		    {
			for (int bit = 0; bit < wordSize; ++bit)
			{
			    if((bit % DSP_WORD_SIZE) == 0)
			    {
				mask = 0x1;
				data_word = site_data[wIdx*wIdxInc + bit/DSP_WORD_SIZE];
			    }
			    else {
				mask <<= 1;
			    }
			    //std::cout << "data_word = 0x" << std::hex << data_word << ", mask = 0x" << mask << ", 	data = 0x" << ((data_word & mask) != 0) << std::dec << std::endl;
			    if (data_word & mask)
			    {
				serial_bits.push_back(0x5); // 0x4 for drive, 0x1 for compare
			    }
			    else
			    {
				serial_bits.push_back(0x0);
			    }
			}
		    }
		    else // _orientation == WORD_MSB_FIRST
		    {
			for (int bit = wordSize - 1; bit >= 0; --bit)
			{
			    if((bit == (wordSize - 1)) || ((bit % DSP_WORD_SIZE) == (DSP_WORD_SIZE - 1)))
			    {
				mask = 0x1;
				mask <<= (bit % DSP_WORD_SIZE);
				data_word = site_data[wIdx*wIdxInc + bit/DSP_WORD_SIZE];
			    }
			    else {
				mask >>= 1;
			    }
			    //std::cout << "data_word = 0x" << std::hex << data_word << ", mask = 0x" << mask <<  ", 	data = 0x" << ((data_word & mask) != 0) << std::dec << std::endl;
			    if (data_word & mask)
			    {
				serial_bits.push_back(0x5); // 0x4 for drive, 0x1 for compare
			    }
			    else
			    {
				serial_bits.push_back(0x0);
			    }
			}
		    }
	
		}
	    }

	    // load "serial_bits" to HW
	    pairItr = resChannels->begin(); // only one pin
	    try
	    {
		CSCInstrumentManager::getIMInstance()->writeDSMVectorData((*pairItr)->getResource(), 
									  (*pairItr)->getChannel(),
									  _scanAddr, 
									  scanSetup->GetChannelScanBus((*pairItr)->getResource(), (*pairItr)->getChannel()),
									  0, // offset 
									  _scanMode, 
									  serial_bits,
									  true); // write ScanID
	    }
	    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
	}
	else // _type == DIGITAL_SEND_PARALLEL
	{ 
	    unsigned long long mask = 1;
	    if (orientation == WORD_MSB_FIRST)
	    {
		mask <<= (numPins - 1);
	    }

	    int pinIdx = 0;

	    const UnsignedS1D & site_data = data[site];

	    for (pairItr = resChannels->begin(); pairItr != resChannels->end(); pairItr++, pinIdx++) 
	    {	   
		std::vector<csc::UINT32> & pin_parallel_bits = parallel_bits[pinIdx];

		// pack the data into "parallel_bits"
		if(per_site_data || sIdx == 0)
		{
		    pin_parallel_bits.clear();
		    pin_parallel_bits.reserve(numWords);

		    //fill in "parallel_bits" with data
		    for (unsigned int wIdx = 0; wIdx < numWords; wIdx++)
		    {
			if (site_data[wIdx] & mask)
			{
			    pin_parallel_bits.push_back(0x5); // 0x4 for drive, 0x1 for compare
			}
			else
			{
			    pin_parallel_bits.push_back(0x0);
			}
		    }

		    // get ready for next channel
		    if (orientation == WORD_MSB_FIRST)
		    {
			mask >>= 1;
		    }
		    else
		    {
			mask <<= 1;
		    }
		}

		// load "parallel_bits" to HW
		try
		{
		    CSCInstrumentManager::getIMInstance()->writeDSMVectorData((*pairItr)->getResource(),
									      (*pairItr)->getChannel(),
									      _scanAddr, 
									      scanSetup->GetChannelScanBus((*pairItr)->getResource(), (*pairItr)->getChannel()),
									      0, // offset 
									      _scanMode, 
									      pin_parallel_bits,
									      true); // write ScanID
		}
		UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
	    }
	}
    } // end site loop

    for(int pIdx = 0; pIdx < numPins; pIdx++) {
	serial_bits.clear();
	parallel_bits[pIdx].clear();
    }

    return;
}

void DMD_DSPSend::loadSendDataExtended(const StringS& name, const UnsignedM1D &data)
{
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
    DMD_ScanSetup * scanSetup = DMD_ScanSetup::GetScanSetup(_scanConfigId);
    if (!scanSetup)
    {
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"DMD_DSPSend::loadSendDataExtended(): DMD_ScanSetup::GetScanSetup() returned NULL.",
			NO_SITES, 
			UTL_VOID,
			__FILE__, 
			__LINE__);
        return;
    }

    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(name);
    if(!waveform) {
        return;
    }

    if ( UTL_DRIVER_MANAGER::IsExtendedValidation() && ! checkLoadDataForSharedPins(data, waveform) ) {
        return;
    }

    // load up to _wordCount
    unsigned int numWords = waveform->GetWordCount();

    const utl_IPinML iPins = UTL_GetInternalPinML(waveform->GetPins());
    int numPins = iPins.GetNumPins();
    csc::SignalID signalID = UTL_DMDGetSignalID(iPins, _hwType);

    int nChains = scanSetup->getNumScanChains();

    std::vector<csc::UINT32>* chainData;
    csc::ResID* chainResID;
    int* chainChannel;  

    chainData = new std::vector<csc::UINT32>[nChains];
    chainResID = new csc::ResID[nChains];  // to identify board number
    chainChannel = new int[nChains];  // to identify VMC within board

    DigitalSendTypeS digitalSendType = waveform->GetDigitalSendType();
    unsigned int wordSize = waveform->GetWordSize();
    UTL::WordOrientationS orientation = waveform->GetOrientation();
    for (int i = 0; i < nChains; ++i)
    {
	if (digitalSendType == DIGITAL_SEND_PARALLEL)
	{
	    chainData[i].resize(numWords, 0);
	}
	else 
	{
	    chainData[i].resize(numWords * wordSize, 0);
	}
    }


    bool* activeChains = new bool[nChains];  // chains that are loaded by this send (for Active Sites)
    for (int i=0; i < nChains; i++)
    {
        activeChains[i] = false;
    }
      
    unsigned int Mask[DMD_DSPSend::MAX_PINS_PER_WORD];
	
	//initalize Mask
	for(int i = 0 ; i < DMD_DSPSend::MAX_PINS_PER_WORD ; ++i)
		Mask[i] = 0;
	
    int DataOffset[DMD_DSPSend::MAX_PINS_PER_WORD];

	//initalize DataOffset
	for(int i = 0 ; i < DMD_DSPSend::MAX_PINS_PER_WORD ; ++i)
		DataOffset[i] = 0;
	
	
    // data for 35 bit send is expected to be packed in this format by user regardless of the orientation (MSB/LSB)
    //          data[0] = Bit31-Bit0            
    //          data[1] = Bit34-Bit32  

    // the Shift array defines the shift value for each bit in a data word
    // to retrieve that bit.  DataOffset array defines the offset into data for that bit
    int numDataPass = (wordSize+DSP_WORD_SIZE-1)/DSP_WORD_SIZE ;
    for (int pass = 1; pass <= numDataPass; ++pass) 
    {
        int start = DSP_WORD_SIZE * (pass - 1);
        int end = (start + DSP_WORD_SIZE) > wordSize ? (wordSize - 1) : (start + DSP_WORD_SIZE - 1);
        for (int bit = start; bit <= end; ++bit) 
        {            
            DataOffset[bit] = pass - 1;    
            Mask[bit] = 1 << (bit % DSP_WORD_SIZE);
        }
    }

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        // dmd site number starts from 0
	std::vector<CSCRM_ResChannelPair*> *resChannels = pResMap->getResChannel(signalID, UTL_DMDSites::getDMDSite(*siteIter));
	std::vector<CSCRM_ResChannelPair*>::iterator pairItr;

        const UnsignedS1D & site_data = data[*siteIter];

        int bit = wordSize - 1;
        for (pairItr = resChannels->begin(); pairItr != resChannels->end(); pairItr++, bit--) 
        {	   
            int scanChain, scanBit;
            scanSetup->getDspScanChainData((*pairItr)->getResource(), (*pairItr)->getChannel(), scanChain, scanBit); 

            chainResID[scanChain] = (*pairItr)->getResource();
            chainChannel[scanChain] = (*pairItr)->getChannel();
            activeChains[scanChain] = true;

            if (digitalSendType == DIGITAL_SEND_PARALLEL)
            {
                // pack the data into scan chains
                for (int wIdx = 0; wIdx < numWords; wIdx++)
                {
                    if (site_data[(wIdx*numDataPass) + DataOffset[bit] ] & Mask[bit])
                    {
                        chainData[scanChain][wIdx] = chainData[scanChain][wIdx] | (1 << scanBit);
                    }
                }
            }
            else // _type == DIGITAL_SEND_SERIAL
            {
                for (int wIdx = 0; wIdx < numWords; wIdx++)
                {
                    if (orientation == WORD_LSB_FIRST)
                    {
                        for (bit = 0; bit < wordSize; bit++)
                        {
                            unsigned int temp2 = (site_data[(wIdx*numDataPass) + DataOffset[bit] ] & Mask[bit]) ? 1 : 0;
                            chainData[scanChain][wIdx*wordSize + bit] = chainData[scanChain][wIdx*wordSize + bit] | (temp2 << scanBit);
                        }
                    }
                    else // WORD_MSB_FIRST)
                    {
                        int temp = 0;
                        for (bit = wordSize-1; bit >=0; bit--, temp++)
                        {
                            if (site_data[(wIdx*numDataPass) + DataOffset[bit] ] & Mask[bit])
                            {
                                chainData[scanChain][wIdx*wordSize + temp] = chainData[scanChain][wIdx*wordSize + temp] | (1 << scanBit);
                            }
                        }
                    }
                }

            }

        }
    } // end site loop

    // load data to HW
    for(int i = 0; i < nChains; ++i) 
    {
        if (!activeChains[i])
        {
            continue;           // belongs to group, but not to this send and data not initialized yet
        }
           
        // Begin chainData dump
        //std::cout << "Enter chainData[" << i << "]" << std::endl;
        //for (int jj = 0; jj< chainData[i].size(); ++jj)
        //{
        //        std::cout << "chainData[" << i << "][" << jj << "]=" << chainData[i][jj] << std::endl;
        //}
        //std::cout << "Exit chainData[" << i << "]" << std::endl;
        //std::cout << "ResID=" << (int) chainResID[i] << ", Channel=" << (int) chainChannel[i] 
        //          << ", ScanMode=" << scanMode << ", scanBus=" << (int) scanSetup->GetChannelScanBus(chainResID[i], chainChannel[i]) << std::endl;
        // End chainData dump

        CSCInstrumentManager::getIMInstance()->writeDSMVectorData(chainResID[i],
                                                                  chainChannel[i],
                                                                  _scanAddr,
                                                                  scanSetup->GetChannelScanBus(chainResID[i], chainChannel[i]),
                                                                  0, // offset 
                                                                  _scanMode,
                                                                  chainData[i],
                                                                  true); // write ScanID


    }

    

    delete [] chainData;
    delete [] chainResID;
    delete [] chainChannel;
    chainData = NULL;
    chainResID = NULL;
    chainChannel = NULL;

    delete [] activeChains;
    
    return;
}
