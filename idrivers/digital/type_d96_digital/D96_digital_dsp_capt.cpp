// *****************************************************************************
// D96_digital_dsp_capt.cpp
// This file contains code that implements DSP capt properties
// *****************************************************************************

#include "D96_digital.h"
#include "DMD_DSPCapt.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "DMD_DigCaptMemMgr.h"
#include <vector>
#include <string>
#include "DMD_PatternExec.h"
#include "cosmlib/string_util/EnvAccess.h"        // lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"        // lc-comp/core/testerbus

#include "burst_section_data.h"
#include "dev/UTL_ModelSupport.h" // for UTLTestProgSupport

static UTL_PROPERTY_MANAGER *pMan = NULL;
extern unsigned *UTL_GetInternalMemory(const UnsignedS1D &var, int &num_elements);

// **********************  utility functions  ****************************

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// *****************************************************************************
// Ten Property classes for DSP Capt
//  (1) D96_DC_PCAPT
//  (2) D96_DC_SCAPT
//
//  (6) D96_DC_START
//  (7) D96_DC_RCAPT
//
//  (9) D96_DC_WORDC
// (10) D96_DC_WAIT
// *****************************************************************************

// (Capt.1) D96_DC_PCAPT Property
// Task1: void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords)
// Task2: void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
// Task3: void ClearCapt(StringS Name)
// Task4: void ClearAllCapts()

class D96_DC_PCAPT : public  UTL_PROPERTY_STRUCT
{
public:
    D96_DC_PCAPT () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DC_PCAPT,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }

    bool Validate(const UTL_GENERIC_STRUCT& value) const;
    void Write(const UTL_GENERIC_STRUCT& value);
};

bool D96_DC_PCAPT::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalPCaptStruct::PCapture_NoRef:      // task 1, without CaptRef defined
    case UTL_DigitalPCaptStruct::PCapture_WRef:       // task 2, with CaptRef defined
        {
            unsigned nPins = pValue->Pins.GetNumPins();
            if (nPins > 32) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Attempt made to perform \"DefineParallelCapture\" with more than 32 pins per site.",
                                NO_SITES, pValue->Name, __FILE__, __LINE__);
                return false;
            }
            utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
            CSCRM_ResMap* resMap = CSCRM_ResMap::getInterface();
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

                int refSlot = -1;
                int refVMC = -1;
                for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++) {

                    // get the Diamond slot and channel for the Unison pin
                    csc::SignalID signalId = UTL_DMDGetSignalID(*piter);
                    std::vector<CSCRM_ResChannelPair*> *resChannels = resMap->getResChannel(signalId, dmdSite);
                    csc::ResID resourceId = (*resChannels)[0]->getResource();
                    CSCRM_ResourceInfo* resInfo = resMap->getResourceInfoByID(resourceId);
                    csc::Slot slotNum = resInfo->getSlot();
                    csc::Channel channel = (*resChannels)[0]->getChannel();
                    int VMC = channel / 48;

                    // check for all site pins on a single half-board
                    if (refSlot < 0) {
                        refSlot = slotNum;
                        refVMC = VMC;
                    }
                    else {
                        if (slotNum != refSlot || VMC != refVMC) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Attempt made to perform \"DefineParallelCapture\" with site's channels on more than one half-board.",
                                            *siteItr, pValue->Name, __FILE__, __LINE__);
                            return false;
                            // display only one error message per site, not one message per pin per site
                            break;
                        }
                    }
                }
            }
        }
        break;
    case UTL_DigitalPCaptStruct::PCapture_ClearAll:   // task 4, ClearAllCapts
    case UTL_DigitalPCaptStruct::PCapture_Clear:      // task 3, ClearCapt
        break;
    default:
        UTL_ReportError(UTL_ERR_INTERNAL,
                        "SYSTEM ERROR: Attempt made to perform \"Parallel Capture\" with an invalid Task Number.");
        return false;
    }
    return true;
}

void D96_DC_PCAPT::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *)&value;
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting DefineParallelCapture()");
        return;
    }
    NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
    if (dspCaptMgr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch DMD_DSPCaptMgr for active Namespace while attempting DefineParallelCapture()", NO_SITES, (UnsignedS)namespaceID, __FILE__, __LINE__);
        return;
    }

    switch(pValue->Task) {
    case UTL_DigitalPCaptStruct::PCapture_NoRef:     // task 1, without CaptRef defined
    case UTL_DigitalPCaptStruct::PCapture_WRef:      // task 2, with CaptRef defined
	 dspCaptMgr->addDSPCapture( pValue->Name, DIGITAL_CAPTURE_PARALLEL, pValue->Pins, pValue->CaptureRef, pValue->MaxWords, 8 /* WordSize. Not applicable for PARALLEL capture */, WORD_MSB_FIRST /* Orient. Not applicable for PARALLEL capture */);
	break;
    case UTL_DigitalPCaptStruct::PCapture_Clear:     // task 3, ClearCapt
	dspCaptMgr->clearDSPCapture(pValue->Name);
	break;
    case UTL_DigitalPCaptStruct::PCapture_ClearAll:  // task 4, ClearAllCapts
	dspCaptMgr->clearAllDSPCaptures();
	break;
    }
}

// *****************************************************************************
// (Capt.2) D96_DC_SCAPT Property
// Task1: void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
// Task2: void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)

class D96_DC_SCAPT : public  UTL_PROPERTY_STRUCT
{
public:
    D96_DC_SCAPT () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DC_SCAPT,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }

    bool Validate(const UTL_GENERIC_STRUCT & value) const;
    void Write(const UTL_GENERIC_STRUCT& value);
};

bool D96_DC_SCAPT::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalSCaptStruct* pValue = (UTL_DigitalSCaptStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalSCaptStruct::SCapture_NoRef:      // task 1, without CaptRef defined
    case UTL_DigitalSCaptStruct::SCapture_WRef:       // task 2, with CaptRef defined
        break;
    default:
        UTL_ReportError(UTL_ERR_INTERNAL,
                        "SYSTEM ERROR: Attempt made to perform \"DefineSerialCapture\" with an invalid Task Number.");
        return false;
    }
    return true;
}

void D96_DC_SCAPT::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalSCaptStruct* pValue = (UTL_DigitalSCaptStruct *)&value;
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting DefineSerialCapture()");
        return;
    }
    NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
    if (dspCaptMgr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch DMD_DSPCaptMgr for active Namespace while attempting DefineSerialCapture()", NO_SITES, (UnsignedS)namespaceID, __FILE__, __LINE__);
        return;
    }
    dspCaptMgr->addDSPCapture( pValue->Name, DIGITAL_CAPTURE_SERIAL, pValue->Pins, pValue->CaptureRef, pValue->MaxWords, pValue->WordSize, pValue->Orient);

}

// *****************************************************************************
// (Capt.6) D96_DC_START Property
// Task1: void StartCapt(StringS1D Names)
// Task2: void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)

class D96_DC_START : public  UTL_PROPERTY_STRUCT
{
public:
    D96_DC_START () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DC_START,
					  GetUsageFlags(true, true, true, true, false, false, false)
					  )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void D96_DC_START::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_Digital_DT_CStartStruct* pValue = (UTL_Digital_DT_CStartStruct *)&value;
    UTL_DigitalCStartStruct* parent = (UTL_DigitalCStartStruct *)&(pValue->Parent);
    parent->Result = false; // don't support starting captures while pattern is running
}


bool D96_DC_START::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *) &value;

    std::map<int /*sliceIdx*/, UTL_DIGITAL_CAPTURE_WAVEFORM* /*waveform*/ > firstWaveform;

    const int NumVmcs  = 2;
    const unsigned int MAX_DES = 4;

    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *)&value;
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting StartCapture()");
        return false;
    }
    NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
    if (dspCaptMgr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch DMD_DSPCaptMgr for active Namespace while attempting StartCapture()", NO_SITES, (UnsignedS)namespaceID, __FILE__, __LINE__);
        return false;
    }

    NS_DMD_DSPCAPT::VmcChMap activeVmcChMap;

    for (std::vector<StringS>::const_iterator it = args->CaptureList.begin(); it != args->CaptureList.end(); it++)
    {
        UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->FindDigitalCaptureWaveform(*it, false);
        if (waveform)
        {
            int sliceIdx = waveform->GetSliceIdx();

            if (firstWaveform[sliceIdx] == 0) firstWaveform[sliceIdx] = waveform;

            if (firstWaveform[sliceIdx]->GetDigitalCaptureType() != waveform->GetDigitalCaptureType())
            {
                std::stringstream msg;

                msg << "Attempt made to perform \"StartCapture\" on a capture1, " << waveform->GetName()
                    << ", whose Type(serial/parallel) \"" << waveform->GetDigitalCaptureType()
                    << "\" is not the same as the Type \"" << firstWaveform[sliceIdx]->GetDigitalCaptureType()
                    << "\" of the capture, " << firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }

            if (firstWaveform[sliceIdx]->GetWordCount() != waveform->GetWordCount())
            {
                std::stringstream msg;

                msg << "Attempt made to perform \"StartCapture\" on a capture, "  << waveform->GetName()
                    << ", whose WordCount \""  << waveform->GetWordCount()
                    << "\" is not the same as the WordCount \""  << firstWaveform[sliceIdx]->GetWordCount()
                    << "\" of the capture, " << firstWaveform[sliceIdx]->GetName()<< ", that has already been started.";

                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }

            if (waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_SERIAL)
            {
                if (waveform->GetWordSize() != firstWaveform[sliceIdx]->GetWordSize())
                {
                    std::stringstream msg;

                    msg << "Attempt made to perform \"StartCapture\" on a capture, " << waveform->GetName()
                        << ", whose WordSize \"" << waveform->GetWordSize()
                        << "\" is not the same as the WordSize\"" << firstWaveform[sliceIdx]->GetWordSize()
                        << "\" of the capture, " <<  firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                if (waveform->GetOrientation() != firstWaveform[sliceIdx]->GetOrientation())
                {
                    std::stringstream msg;

                    msg << "Attempt made to perform \"StartCapture\" on a capture, " << waveform->GetName()
                        << ", whose WordOrientation \"" << waveform->GetOrientation()
                        << "\" is not the same as the WordOrientation\"" << firstWaveform[sliceIdx]->GetOrientation()
                        << "\" of the capture, " << firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }

                NS_DMD_DSPCAPT::DMD_DSPCapt* pDMD_DSPCapt = dspCaptMgr->findDSPCapture(waveform->GetName());
                if (pDMD_DSPCapt != NULL)
                {  
                    if ( args->CaptureList.size() >1 || pDMD_DSPCapt->isThereResourceConflict() )  { 
                        // optimized for common use-case.  Perform Resource Conflict check only if
                        // 1) StartCapture() has > 1 Captures  OR                      
                        // 2) StartCapture() has 1 Capture and it has resource conflict for LoadedSites
        
                        NS_DMD_DSPCAPT::SiteVmcChMap& tempSiteVmcChMap = pDMD_DSPCapt->getSiteVmcChMap();
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
                        {
                            for (NS_DMD_DSPCAPT::VmcChMap::const_iterator vmcChMapIter = tempSiteVmcChMap[*siteIter].begin(); vmcChMapIter != tempSiteVmcChMap[*siteIter].end(); ++vmcChMapIter)
                            {
                                activeVmcChMap[vmcChMapIter->first] += vmcChMapIter->second;   

                                if (activeVmcChMap[vmcChMapIter->first].numBits() > MAX_DES) {
                                    int vmcIndex = (*vmcChMapIter->second.begin())/48;
                                    int arrayIndex = vmcChMapIter->first;
                                    int cageSlotIndex = (arrayIndex - vmcIndex)/NumVmcs;
                                    std::stringstream ss;
                                    ss << "Attempt made to perform \"StartCapture\" with more than 4 channels on one half board of Slot=";
                                    ss << cageSlotIndex << " VMC[" << vmcIndex << "].";
                                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                    return false;
                                }                             
                            } // vmcChMapIter
                        } // siteIter
                    }
                }
            } // DIGITAL_CAPTURE_SERIAL
        }
        else {
           return false;
        }
    }

    if (!(args->Parent.Offset == UTL_VOID || args->Parent.Offset == 0))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "\"StartCapture\" with Offset != 0 is not supported on D96 instruments.",
                        NO_SITES,
                        args->CaptureList[0],
                        __FILE__,
                        __LINE__);

        return false;
    }

    if (!(args->Parent.MaxWords == UTL_VOID || args->Parent.MaxWords == 0))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "\"StartCapture\" with MaxWords != 0 is not supported on D96 instruments.",
                        NO_SITES,
                        args->CaptureList[0],
                        __FILE__,
                        __LINE__);

        return false;
    }

    return true;
}

void D96_DC_START::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_Digital_DT_CStartStruct* pValue = (UTL_Digital_DT_CStartStruct *)&value;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCSV_DigiCaptureManager* digiCaptMgr = CSCSV_DigiCaptureManager::getInstance();
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting StartCapture()");
        return;
    }
    NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
    if (dspCaptMgr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch DMD_DSPCaptMgr for active Namespace while attempting StartCapture()", NO_SITES, (UnsignedS)namespaceID, __FILE__, __LINE__);
        return;
    }

    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = digitalCaptureManager->FindDigitalCaptureWaveform(pValue->CaptureList[0]);
    if(!waveform) return;

    if(waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_SERIAL && !dspCaptMgr->createMapDESNumber(waveform->GetDomainIdx()))
    {
	return;
    }

    DMD_PatExecMgr::Instance()->setDspCaptureActive(true);

    try {
	// setup to capture selected(tagged) only
	instrMgr->setCaptureMode(CSC::DMD::CAPTURE_TAGGED);

	// setup to never capture data inside a match loop
	instrMgr->setMatchCaptureMode(CSC::DMD::NEVER_CAPTURE);

	// select data capture hardware format
        instrMgr->selectCaptureAttribute(CSC::DMD::DCM_ATTR_CYC);

	// setup to capture cycles starting at 1
	instrMgr->setArmControl(CSC::DMD::DCM_ARM_ALWAYS);
	instrMgr->setTrigControl(CSC::DMD::DCM_TRIG_ALWAYS);

	// setup the maximum number of cycles to capture
	instrMgr->setStopCounter(waveform->GetWordCount());
	instrMgr->enableStopCounter();

	if(waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_PARALLEL)
	{
	    digiCaptMgr->disableDeserializers();
	}
	else
	{
	    std::map<csc::ResID, unsigned int*> mapDESSignal, mapDESFrameSignal;
	    mapDESSignal = dspCaptMgr->getDESMapSignal();
	    digiCaptMgr->enableDeserializers( waveform->GetWordSize(),
					      (waveform->GetOrientation() == WORD_MSB_FIRST)? true:false, // endianMode
					      0, // frameSignalID
					      mapDESSignal,
					      mapDESFrameSignal);
	}
    }
    catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
}

// *****************************************************************************
// (Capt.7) D96_DC_RCAPT Property
// Task1: UnsignedM1D ReadCapt(StringS Name)
// task2: UnsignedM1D ReadCapt(StringS Name, UnsignedM Offset, UnsignedS WordCount)

//------------------------------------------------------------------------------------------
//- Begin of Read capture with threaded support. -------------------------------------------
using namespace LTXC;

namespace {
	int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded, 3 = orig.

    // SPR158414 Dpin parallel read limit, default parallel board limit = 5.
    int MaxParaDpinRCThreads(Cosmos::EnvAccess::getInt("DMDX_DPIN_READCAPTURE_PARALLEL_BOARDS", 5));

	// Threadable reader for DCM capture data.
	//  contains an table based on cards (instrument instances)
	//   each card contains a list of sites to read.
	//    card / siteInfo contains reference to:
	//      a. site info to determine the instrument object for HW access
	//      b. pointers to utl result buffer where to put data.
	//
	//   data is read from hw per-card / per-site.
	//    if multi-threading is enabled each card runs in its own thread
	//    otherwise readback / conversion occurs in calling thread.
	//
	class DCMThreadableReader {
	public:
		typedef struct {		// Site info captured in read setup loop.
                        int                dmdSite;
			csc::UINT32      startAddr;
			csc::UINT32      size;      //  Raw size of the array.
			csc::UINT32*     dataPtr;
                        csc::ResID resID;
                        csc::UINT32 desNum;
                        csc::UINT32 ch;
		} SiteInfo;

	private: // References to capture objects used to fill in exception messages where needed.
                CSCInstrumentType* _iType;
                CSCSV_DigiCaptureManager* _digiCaptMgr;
                UTL_DigitalCReadStruct* _pCaptRead;
                DIGITAL_CAPTURE_TYPE _type;
                csc::SignalID _signalID;
                CSC::DMD::CSCDCMMode _dcmMode;
                CSC::Services::DCMFilterMode _filterMode;
                CSC::Services::DCMRecordSize _recSize;
		//------------------------------------------------------------------------------------
		// CardReader for each instrument instance, contains site list for instrument.
		//  This object will run the readCapture and processing in a separate thread.
		class CardReader : public Cosmos::FutureData { // REM this is a managed object.
			const DCMThreadableReader &_parent;
			std::vector<SiteInfo> _sites;
			int _curSite;

			virtual ~CardReader() { // Only deleteable by base-class destroy method.
			}

		public:
			CardReader(const DCMThreadableReader &p):
				_parent(p), _curSite(0) {
			}

			void addSite(const SiteInfo &siteInfo) {
				_sites.push_back(siteInfo);
			}

			int curSite() const { return _curSite; }

			void doSiteLoop() {
				for(int i(0); i< _sites.size(); ++i)
					doSiteCapture(_sites[i]);
				setDone();	// Set to done.
			}

		private:
			//***********************************************************************************
			// Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
			void doSiteCapture(const SiteInfo &siteInfo) {
				_curSite = siteInfo.dmdSite; // Let parent see site for possible exceptions.
                                if (_parent._type == DIGITAL_CAPTURE_PARALLEL) {
				        _parent._digiCaptMgr->getCaptureDataBySite(siteInfo.dmdSite,
                                                                           siteInfo.startAddr,
				                                           siteInfo.size,
								           siteInfo.dataPtr,
								           _parent._signalID,
                                                                           _parent._dcmMode);
                                }
                                else {
				        _parent._digiCaptMgr->getDESCaptureDataBySiteMT(siteInfo.dmdSite,
                                                                           siteInfo.startAddr,
				                                           siteInfo.size,
								           siteInfo.dataPtr,
								           _parent._signalID,
                                                                           _parent._dcmMode,
                                                                           _parent._filterMode,
                                                                           _parent._recSize,
                                                                           siteInfo.resID,
				                                           siteInfo.desNum,
								           siteInfo.ch);
                                }
			}

			void UserCode() { // Method called by FutureData when assigned an active thread.
				try {
					for(int i(0); i< _sites.size(); ++i)
						doSiteCapture(_sites[i]);
				}
				UTL_REDIRECT_DMD_TO_COSMOS_EXCEPTIONS();
			}

			// End of threading code.
			//***********************************************************************************
			// Disallow copies of any kind.
			CardReader(const CardReader&);
			CardReader &operator=(const CardReader&);
		};
		typedef Cosmos::ManagedObjectMap<int, CardReader> ThreadTable;
		ThreadTable _tTbl;

	public:
		//----------------------------------------------------------------------------------------
		DCMThreadableReader(CSCInstrumentType *iType,
                                    CSCSV_DigiCaptureManager* digiCaptMgr,
                                    UTL_DigitalCReadStruct* pCaptRead,
                                    DIGITAL_CAPTURE_TYPE type,
                                    csc::SignalID signalID,
                                    CSC::DMD::CSCDCMMode dcmMode,
                                    CSC::Services::DCMFilterMode filterMode,
                                    CSC::Services::DCMRecordSize recSize):
			_iType(iType), _digiCaptMgr(digiCaptMgr), _pCaptRead(pCaptRead), _type(type),
                        _signalID(signalID), _dcmMode(dcmMode), _filterMode(filterMode), _recSize(recSize) {
			if (digiCaptMgr==NULL) {
				UTL_ReportError(UTL_ERR_INTERNAL,
								"Invalid Capture Manager pointer",
								0, "", StringS(""),
								__FILE__, __LINE__);
			}
			if (pCaptRead==NULL) {
				UTL_ReportError(UTL_ERR_INTERNAL,
								"Requested a read of data for an undefined Capture",
								0, "", StringS(""),
								__FILE__, __LINE__);
			}
			if (signalID==0) {
				UTL_ReportError(UTL_ERR_INTERNAL,
								"Requested a read of data for an undefined pins",
								0, "Capture Name", StringS(_pCaptRead->Name),
								__FILE__, __LINE__);
			}
			if (iType==NULL) {
				UTL_ReportError(UTL_ERR_INTERNAL,
								"Requested a read of data for an undefined instrument type",
								0, "Capture Name", StringS(_pCaptRead->Name),
								__FILE__, __LINE__);
			}
		}

		~DCMThreadableReader() {
		}

		void addSite(const SiteInfo &siteInfo, bool doOrig) {
			if (doOrig) {
				doOrigCapture(siteInfo);
                        }
			else {
				int brdIdx;
				csc::Channel tmpChan;
                                _iType->getSpecifiedSiteChanBySig(siteInfo.dmdSite, _signalID, brdIdx, tmpChan);
				CardReader *cRdr(_tTbl[brdIdx]);
				if (!cRdr)
					_tTbl.insert(brdIdx, cRdr = new CardReader(*this));

				cRdr->addSite(siteInfo);

			}
		}

		void waitForDone() {
			// Multi-thread only usable on Phoenix system databus, will cause Diamond bus to thrash (10x slow-down).
			bool forceSerial(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"));
			forceSerial |= (_tTbl.size() < 2); // If only 1 threadable entry, use serial mode.
			forceSerial |= (testMode == 1);
			if (testMode == 2) forceSerial = false;
			if (!_tTbl.empty() && testMode)
				std::cout<<"DCM data readback forced to read mode:"
						 <<(forceSerial?"Serial":"Threaded")
						 <<":"<<pthread_self()<<std::endl;

			if (forceSerial) {
				CardReader *curCard(0);
				try {
					for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
						(curCard = itr->second)->doSiteLoop();
				}
				UTL_DMD_HANDLE_EXCEPTIONS(curCard->curSite(), "Capture Name", StringS(_pCaptRead->Name));
			}
			else {
                                // For threading, assure we have a thread for each item.
				Cosmos::FutureData::ThreadPool::Reserve(_tTbl.size());

                typedef Cosmos::ManagedObjectVector<CardReader> TList;
                TList deferList;
                TList execList;
				int timeOutSite(-1);
				CardReader *exceptionCard(0);

                // For each card (threadable item) trigger execution or move to defer list.
                for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
                    if (execList.size() < MaxParaDpinRCThreads) {
                        itr->second->triggerExecution();
                        execList.push_back(itr->second);
                    }
                    else
                        deferList.push_back(itr->second);
                }

                while (!execList.empty()) {
                    // For each card wait for done, using 5sec as an arbitrary timeout value.
                    //  NOTE this is read data so is only dependent on data size, 5 sec is way overkill.
                    Cosmos::MicroSecDelay timeOut(5000000);
                    for(TList::const_iterator itr(execList.begin()), etr(execList.end()); itr != etr; ++itr)
                        (*itr)->waitForDone(timeOut);

                    // For each card see if there is an error and process it.
                    //  An exception has precidence over a timeout.
                    for(TList::const_iterator itr(execList.begin()), etr(execList.end()); itr != etr; ++itr)
                        if (!(*itr)->isDone()) {
                            if (timeOutSite < 0) timeOutSite = (*itr)->curSite(); // Grab first timeout site.
                            (*itr)->kill(); // Timeout, kill thread to trigger shutdown.
                        }
                        else if ((*itr)->hasException() && !exceptionCard)
                            exceptionCard = (*itr); // Capture first card with exception.

                    execList.erase(); // Done with current execList, empty it without memory release.

                    // Execute next group of boards.
                    while (!deferList.empty() && (execList.size() < MaxParaDpinRCThreads)) {
                        deferList.back()->triggerExecution();
                        execList.push_back(deferList.back());
                        deferList.pop_back();
                    }
				}

				if (exceptionCard) { // Exceptions take precedence over timeouts.
					if (exceptionCard->getBaseException() != 0) {
						UTL_MAP_DMD_COSMOS_REDIRECTED_EXCEPTIONS
							(exceptionCard->getBaseException(),
							 UTL_DMDSites::getUnisonSite(exceptionCard->curSite()), "Capture Name", StringS(_pCaptRead->Name));
					}
					else if (!exceptionCard->getStdExceptionString().empty()) {
						UTL_ReportError(UTL_ERR_INTERNAL, exceptionCard->getStdExceptionString().c_str(),
								UTL_DMDSites::getUnisonSite(exceptionCard->curSite()), "Capture Name", StringS(_pCaptRead->Name),
								__FILE__, __LINE__);
					}
					else {
						UTL_ReportError(UTL_ERR_INTERNAL,
							        "Requested read of waveform_tTbl data encountered an unknown exception",
								UTL_DMDSites::getUnisonSite(exceptionCard->curSite()), "Capture Name", StringS(_pCaptRead->Name),
								__FILE__, __LINE__);
					}
				}
				else if (timeOutSite>=0) {
					UTL_ReportError(UTL_ERR_INTERNAL, "Requested read of waveform data had capture timeout",
							timeOutSite, "Capture Name", StringS(_pCaptRead->Name),
							__FILE__, __LINE__);
				}
			}
		}

	private:

		// Original capture code.
		//  When this is selected to be used, multi-thread is not possible so orig code is maintained.
		void doOrigCapture(const SiteInfo &siteInfo) {
			try {
                                if (_type == DIGITAL_CAPTURE_PARALLEL) {
				        _digiCaptMgr->getCaptureDataBySite(siteInfo.dmdSite,
                                                                           siteInfo.startAddr,
				                                           siteInfo.size,
								           siteInfo.dataPtr,
								           _signalID,
                                                                           _dcmMode);
                                }
                                else {
				        std::map<csc::ResID, csc::UINT32> mapResID2DesNum;
		                        mapResID2DesNum[siteInfo.resID] = siteInfo.desNum;
					std::map<csc::ResID, csc::UINT32> mapResID2Channel;
		                        mapResID2Channel[siteInfo.resID] = siteInfo.ch;

				        _digiCaptMgr->getDESCaptureDataBySite(siteInfo.dmdSite,
                                                                           siteInfo.startAddr,
				                                           siteInfo.size,
								           siteInfo.dataPtr,
								           _signalID,
                                                                           _dcmMode,
                                                                           _filterMode,
                                                                           _recSize,
				                                           mapResID2DesNum,
								           mapResID2Channel);
                               }
			}
			UTL_DMD_HANDLE_EXCEPTIONS(siteInfo.dmdSite, "Capture Name", StringS(_pCaptRead->Name));
		}

		// Disallow copies of any kind.
		DCMThreadableReader(const DCMThreadableReader&);
		DCMThreadableReader &operator=(const DCMThreadableReader&);
	};
}


// *****************************************************************************
// (Capt.7) D96_DC_RCAPT Property
// UnsignedM1D ret

class D96_DC_RCAPT : public  UTL_PROPERTY_STRUCT
{
public:
    D96_DC_RCAPT () : UTL_PROPERTY_STRUCT(
					 DIGITAL_PR_DT_DC_RCAPT,
					 GetUsageFlags(true, false, false, true, false, false, false)
					 )
    {
    }

    void Read(UTL_GENERIC_STRUCT& value);
};

// The following paragraphs were taken from DigitalSyntax.doc, to be used as my
// reference for implementing DIGITAL.ReadCapture(Names)

// " These statements wait for the specified capture to finish or time out and read
// the capture data back. Each capture word is padded with zeroes on the left side
// up to a 32-bit boundary. If the capture word is wider than 32 bits, each word
// is stored in multiple consecutive Unsigned words (32 bits) starting with the least significant one.
//
// The number of capture words the first statement returns is equal to the MaxWords
// setting for the capture. The second statement allows for a partial read to start at
// an offset from the beginning of the memory allocated for the capture.
//
// In case the capture has been started with no offset and is being read with no offset,
// it should be padded after the valid capture words up to the requested length with capture
// words containing the invalid integer value right-aligned (see the DIGITAL.SetInvalidIntegerValue statement).
//
// If a capture is started or read with an offset, no padding with the invalid value will be
// performed. In that case the user should read the exact number of points taken
// (see the DIGITAL.ReadCaptureWordCount) routine or be aware that there may be garbage in the
// capture memory or results from previous test."

void D96_DC_RCAPT::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalCReadStruct* pValue = (UTL_DigitalCReadStruct *)&value;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCSV_DigiCaptureManager* digiCaptMgr = CSCSV_DigiCaptureManager::getInstance();
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting ReadCapture()");
        return;
    }
    NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
    if (dspCaptMgr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch DMD_DSPCaptMgr for active Namespace while attempting ReadCapture()", NO_SITES, (UnsignedS)namespaceID, __FILE__, __LINE__);
        return;
    }

    int cycleCount = 0;

    CSCInstrumentType *instrument = DIGITAL_D96_DRIVER::GetInstrumentPtr();
    try {
	UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->FindDigitalCaptureWaveform(pValue->Name);
	if(!waveform) return;

	const PinML pins = waveform->GetPins();
	const utl_IPinML iPins = UTL_GetInternalPinML(pins);

        unsigned nPins = iPins.GetNumPins();

        // get Diamond services layer SignalID for the user Pins parameter
	int hwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType(); //SPR 134507  PHX supports only dd1096_32
        csc::SignalID signalID = UTL_DMDGetSignalID(iPins, hwType);

        csc::VecMemAddr captStartAddr = DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr();

	//IntM1D invalidInt = DIGITAL.GetInvalidIntegerValue(pins);
	int wordCount = waveform->GetWordCount();

        // filterMode & recSize is applicable for Serial Capture only
        DCMThreadableReader threadReader(static_cast<CSCInstrumentType *>(instrument),
                                         digiCaptMgr, pValue, waveform->GetDigitalCaptureType(),
                                         signalID, CSC::DMD::DCM_HW, CSC::Services::DCM_FILTER_THRU, CSC::Services::REC_SIZE_32BIT);

        bool forceOrig(!!::getenv("DCM_DEBUG_CAPTURE"));
        forceOrig |= (testMode == 3);
        if (forceOrig)
	   std::cout<<"DCM capture readback force to original per site serial read mode:"
			   <<testMode<<std::endl;

	if(waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_PARALLEL) {

	    // get the number of cycles actually captured
	    cycleCount = digiCaptMgr->getCaptureCycleCount();
	    // get maximum size of Data for all sites
            int maxDataSize = 0;
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		SITE site = *siteItr;


		int readDataSize = (pValue->Task == UTL_DigitalCReadStruct::CRead_WOffSet)?
		    std::min((int)(cycleCount - pValue->Offset[site]), (int)(unsigned)pValue->WordCount) : std::min(cycleCount, wordCount);

		if(readDataSize > maxDataSize)
                    maxDataSize = readDataSize;

            }
            if (maxDataSize > 0) {
                if (maxDataSize > pValue->Data.GetSize())
                    pValue->Data.Resize(maxDataSize);

	        // load the DCM data into the return structure (by site)
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    SITE site = *siteItr;
		    int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

		    int readDataSize = (pValue->Task == UTL_DigitalCReadStruct::CRead_WOffSet)?
			std::min((int)(cycleCount - pValue->Offset[site]), (int)(unsigned)pValue->WordCount) : std::min(cycleCount, wordCount);

		// get captured data
		// use DCM_HW mode because we've already made sure that all the pins for any one site belongs to one VMC
		// Add site to reader, doing forceOrig read if requested.


	        DCMThreadableReader::SiteInfo siteInfo;
                siteInfo.dmdSite = dmdSite;
                siteInfo.startAddr = (pValue->Task == UTL_DigitalCReadStruct::CRead_WOffSet)?
						  (captStartAddr + (unsigned int)pValue->Offset[site]):captStartAddr;
                siteInfo.size = readDataSize;

                    unsigned int *dataPtrStart, *dataPtrEnd;
                    pValue->Data[site].GetPointers(dataPtrStart, dataPtrEnd);
                    siteInfo.dataPtr = (csc::UINT32 *)dataPtrStart;

                siteInfo.resID = 0;
                siteInfo.desNum = 0;
                siteInfo.ch = 0;
	        threadReader.addSite(siteInfo, forceOrig);
	    }
	}
	}
	else { // serial capture
	    // get serial cycle count
	    csc::ResID resID;
	    csc::Channel channel;
	    unsigned int DESNum = 8;
	    csc::UINT32 residualCount;
	    csc::UINT32 desNumInUse;

	    // get maximum size of Data for all sites
            int maxDataSize = 0;
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

		SITE site = *siteItr;
		int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

		// get DESNum, resID, channel and desNumInUse of the first pin
	        DESNum = dspCaptMgr->getDESNumber(pins, dmdSite, hwType, resID, channel, desNumInUse);
	        cycleCount = digiCaptMgr->getCaptureDESRecordCount(resID, channel, signalID, DESNum, residualCount);

		int readDataSize = (pValue->Task == UTL_DigitalCReadStruct::CRead_WOffSet)?
		    std::min((int)(cycleCount - pValue->Offset[site]), (int)(unsigned)pValue->WordCount) : std::min(cycleCount, wordCount);

		if(readDataSize > maxDataSize)
                    maxDataSize = readDataSize;
            }
            if (maxDataSize > 0)
            {
                if (maxDataSize > pValue->Data.GetSize())
                {
                    std::stringstream txt;
                    txt << "ReadCapture" << " \"" << waveform->GetName()
                        << "\" " << "requires " << maxDataSize
                        << "words. Supplied size of data array is "
                        << pValue->Data.GetSize() << "words.";
                    UTL_ReportError(UTL_ERR_INTERNAL, txt.str().c_str());
                }

	        // load the DCM data into the return structure (by site)
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                    // get captured data
                    SITE site = *siteItr;
                    int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

                    // get DESNum, resID and channel of the first pin
                    DESNum = dspCaptMgr->getDESNumber(pins, dmdSite, hwType, resID, channel, desNumInUse);
                    cycleCount = digiCaptMgr->getCaptureDESRecordCount(resID, channel, signalID, DESNum, residualCount);

                    int readDataSize = (pValue->Task == UTL_DigitalCReadStruct::CRead_WOffSet)?
                        std::min((int)(cycleCount - pValue->Offset[site]), (int)(unsigned)pValue->WordCount) : std::min(cycleCount, wordCount);

                    DCMThreadableReader::SiteInfo siteInfo;
                    siteInfo.dmdSite = dmdSite;
                    siteInfo.startAddr = (pValue->Task == UTL_DigitalCReadStruct::CRead_WOffSet)?
                                                      (captStartAddr + (unsigned int)pValue->Offset[site]*desNumInUse):captStartAddr;
                    siteInfo.size = readDataSize;

                    unsigned int *dataPtrStart, *dataPtrEnd;
                    pValue->Data[site].GetPointers(dataPtrStart, dataPtrEnd);
                    siteInfo.dataPtr = (csc::UINT32 *)dataPtrStart;

                siteInfo.resID = resID;
                siteInfo.desNum = DESNum;
                siteInfo.ch = channel;
	        threadReader.addSite(siteInfo, forceOrig);
	    }
	}
	}
        threadReader.waitForDone();
    }
    catch (CSCFatalException &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCErrorException &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// *****************************************************************************
// (Capt.9) D96_DC_WORDC Property
// UnsignedM1D ret

class D96_DC_WORDC : public UTL_PROPERTY_STRUCT
{
public:
    D96_DC_WORDC () : UTL_PROPERTY_STRUCT(
					      DIGITAL_PR_DT_DC_WORDC,
					      GetUsageFlags(true, false, false, true, false, false, false)
					      )
    {
    }

    void Read(UTL_GENERIC_STRUCT& value);
};


void D96_DC_WORDC::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalCWordCountStruct* pValue = (UTL_DigitalCWordCountStruct *)&value;

    CSCSV_DigiCaptureManager* digiCaptMgr = CSCSV_DigiCaptureManager::getInstance();

    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting ReadCaptureWordCount()");
        return;
    }
    NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
    if (dspCaptMgr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Failed to fetch DMD_DSPCaptMgr for active Namespace while attempting ReadCaptureWordCount()", NO_SITES, (UnsignedS)namespaceID, __FILE__, __LINE__);
        return;
    }

    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->FindDigitalCaptureWaveform(pValue->Name);
    if(!waveform) return;

    int cycleCount = 0;

    try {
	if(waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_PARALLEL) {
	    // get the number of cycles actually captured
	    pValue->WordCount = (unsigned int)digiCaptMgr->getCaptureCycleCount();
	}
	else { // serial capture
	    csc::ResID resID;
	    csc::Channel channel;
	    unsigned int DESNum = 8;
	    csc::UINT32 residualCount;
            csc::UINT32 desNumInUse;

	    int hwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType(); //SPR 134507  PHX supports only dd1096_32
	    csc::SignalID signalID = UTL_DMDGetSignalID(UTL_GetInternalPinML(waveform->GetPins()), hwType);

	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

		// get captured data
		SITE site = *siteItr;
		int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

		// get DESNum, resID and channel of the first pin
		DESNum = dspCaptMgr->getDESNumber(waveform->GetPins(), dmdSite, hwType, resID, channel, desNumInUse);
		pValue->WordCount[site] = (unsigned int)digiCaptMgr->getCaptureDESRecordCount(resID, channel, signalID, DESNum, residualCount);
	    }
	}
    }
    catch (CSCFatalException &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCErrorException &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception &e) {
	UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// *****************************************************************************
// (Capt.10) D96_DC_WAIT Property


class D96_DC_WAIT : public UTL_PROPERTY_STRUCT
{
public:
    D96_DC_WAIT () : UTL_PROPERTY_STRUCT(
					 DIGITAL_PR_DT_DC_WAIT,
					 GetUsageFlags(true, false, false, true, false, false, false)
					  )
    {
    }

    void Read(UTL_GENERIC_STRUCT& value);
};


void D96_DC_WAIT::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalCWaitStruct* pValue = (UTL_DigitalCWaitStruct *)&value;
    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->FindDigitalCaptureWaveform(pValue->Name);
    if(!waveform) return;

    pMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_WAIT_RES));
    D96::BURST_SECTION_DATA* bsd = D96::BURST_SECTION_DATA::GetInstance();
    if (bsd->timeoutOccurred()){
	pValue->TimeOut = true;
	return;
    }

    // burst has done, if we haven't get enough capture count yet, set timeout to true
    UnsignedM wordCount = waveform->GetWordCount();
    UnsignedM capturedCount;
    UTL_DigitalCWordCountStruct value0(pValue->Name, capturedCount);
    pMan->ReadProperty(DIGITAL_PR_DC_WORDC, value0);
    pValue->TimeOut = wordCount.Greater(capturedCount);  // determine if timed out

    return;
}

void DIGITAL_D96_DRIVER::InitializeDSPCapt()
{
    pMan = GetPropertyManager();

    //---------------------------------------
    // RegisterProperty calls for DSP Capt
    //---------------------------------------

    // Task1: void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords)
    // Task2: void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
    // Task3: void ClearCapt(StringS Name)
    // Task4: void ClearAllCapts()
    RegisterProperty (new D96_DC_PCAPT()); // --Capt.1--

    // Task1: void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    // Task2: void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    RegisterProperty (new D96_DC_SCAPT()); // --Capt.2--

    // Task1: void StartCapt(StringS1D Names)
    // Task2: void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)
    RegisterProperty (new D96_DC_START()); // --Capt.6--

    // Task1: UnsignedM1D ReadCapt(StringS Name)
    // task2: UnsignedM1D ReadCapt(StringS Name, UnsignedM Offset, UnsignedS WordCount)
    RegisterProperty (new D96_DC_RCAPT()); // --Capt.7--

    // UnsignedM1D ret
    // UnsignedM ReadCaptWordCount(StringS Name)
    RegisterProperty (new D96_DC_WORDC()); // --Capt.9--

    //
    RegisterProperty (new D96_DC_WAIT()); // --Capt.10--
}

