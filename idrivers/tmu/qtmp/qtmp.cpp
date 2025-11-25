//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// qtmp.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical QTMP  instrument driver wrappers the existing driver in /vobs/testscape/Source/IDrivers/Qfvi.

//
// IMPLEMENTATION:
// QTMP_IDRIVER is managed by the UTL driver managers and used by the generic TMU driver.
// Properties that implement generic property IDs.
//
// 2011-11-24 krl performance changes
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "XDB/Phoenix/derived/registers/QTMP.h" // Must before legacy includes with #defines.  This use namespace which does not affect #defines.

#include "Qtmu/Qtmu.h"
#include "Qtmu/QtmuIDriver.h"
#include "InitTester.h"

#include "UnisonDriver.h"
// #include "xseries_qtmp/QTMPGlobals.h" // Moved in header file.
#include "qtmp.h"
#include <cmath>
#include <limits>
#include <vector>
#include <algorithm>

// lc-comp/core/testerbus
// #include "testerbus/manager/TesterBusIf.h" // Moved in header file.

//#include "include/xs/XS_Resource.h"

#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qtmp/QTMP_MatrixDefines.h"

using namespace LTXC;

#define QTMP_RELAY_CONNECT_TIME		330e-6
#define QTMP_RELAY_DISCONNECT_TIME	80e-6

namespace {
QTMP_DRIVER *driverInstance = NULL;
UTL_PROPERTY_MANAGER *propMgr = NULL;
UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
UTL_DELAY_MANAGER  *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

std::vector<int> ValidHWTypeV;  // To hold the HWTypes to filter the pins.

	int 					HWTypeQTMP 	= UTL_INVALID_HARDWARE_TYPE;
	int 					HWTypeQTMU  = UTL_INVALID_HARDWARE_TYPE;

PinML LatestTriggerPins;
PinML LatestRefPins;
utl_IPinML LatestMeasPinsAssociatedWithTrigPins;
utl_IPinML LatestMeasPins;

Qtmu *qtmu = NULL;

UTL_TMU_START_TYPE SaveStartType = UTL_TMU_START_USER;

bool	qtmpInstalled  = false;
bool	qtmuInstalled  = false;
class UTL_RESOURCE_QTMU_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
{
   public:
      UTL_RESOURCE_QTMU_DESCRIPTOR(std::string const &resource_type_name,
                                   int num_channels_per_board,
                                   int num_resources_per_channel,
                                   int instance_offset)
		   : UTL_RESOURCE_DESCRIPTOR(resource_type_name, num_channels_per_board,
									num_resources_per_channel, instance_offset, EVc_AnalogPin, UTL::PINTYPE_TMU_PIN )
		{}

    void Initialize(int the_res_type_id, int the_first_instance_id) {
        // Call the base class Initialize(), then fix the Channel value.
        UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
        for(int instance(0); instance < my_ResourceNum; ++instance) {
            RESOURCE_DATA &rDat(my_Instances[instance]);
            int channel(0);
            int  baseChannel = (instance / GetNumResourcesPerChannel()) % 4;
            int  channelType = instance % 3;
            if ( channelType == 0 )				//	channel A instances
                channel = (baseChannel * 2) + GetChannelOffset(); 
            else if ( channelType == 1 )		//	channel B instances
                channel = (baseChannel * 2) + 1 + GetChannelOffset(); 
            else								//	trigger instances
                channel = baseChannel + 8 + GetChannelOffset(); 
            rDat.SetSlotChan(rDat.GetSlot(), channel);
        }
    }

    void GetSlotAndAdapterChannel( int resource, int &slot, int &channel ) const {
        UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel( resource, slot, channel );
        channel = ((GetInstance(resource) / GetNumResourcesPerChannel()) % 4) + GetChannelOffset();
    }

};

////////////////////////////////////////////////////////////////////////////////
// GDT class:
class QTMP_GDT_Instrument: public UTL_TMU_GDT_Instrument
{
public:

	QTMP_GDT_Instrument (int hw_type):
		UTL_TMU_GDT_Instrument (hw_type) {}

	void InitializeSpecific (void);
};
}

namespace {
	// Pin/Cache indexer for the OSPREY/DiamondX QTMPx instrument.
	//  This has multiple dut connections for every instrument channel.
   	class QTMPxPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		QTMPxPinIndexer(const Core::InstrumentTypeInfo &tInfo): _typeInfo(tInfo) {}
		~QTMPxPinIndexer() {}

		static int ItemsPerInstr() {
			return (Phoenix::QTMP_MatrixDefines::ChanSize/* * Phoenix::QTMP_MatrixDefines::ModeSize*/);
		}

		int GetPinInstance(const utl_PinSRec &ps) const {
			/*
			const Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
			int instance(Phoenix::QTMP_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
			instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr()) + 1;
			return instance;
			*/
			int iResCount = Phoenix::QTMP_MatrixDefines::PortSize * Phoenix::QTMP_MatrixDefines::ModeSize;
			int instance = ps.GetInstance();
			int instanceStep = instance / iResCount;
			int instanceMeas = instance % iResCount;
			int instanceVal = instanceMeas % Phoenix::QTMP_MatrixDefines::ModeSize;
			instance = instanceVal + instanceStep * Phoenix::QTMP_MatrixDefines::ModeSize;
			return instance;
			//*/
		}

		int GetNumInstances(int numInstances) const {
			int num(_typeInfo.getInstrumentList().size() * ItemsPerInstr() * Phoenix::QTMP_MatrixDefines::ModeSize);
			return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
		}

	private: // Disallow copies of any kind;
		QTMPxPinIndexer(const QTMPxPinIndexer&);
		QTMPxPinIndexer &operator=(const QTMPxPinIndexer&);
	};
	const UTL_PROPERTY_PINBASE_INDEXER *qtmpIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
}

//-----------------------------------------------------------------------------------------------------
//---------------------------            Connect Section:                ------------------------------
//-----------------------------------------------------------------------------------------------------

////////////   SET RANGE   /////////////////////////////////////////////////////

class QTMP_PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_RANGE_VMAX (int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_RANGE_VMAX , UTL_PROPERTY_CACHE_ONLY,
        		maxResources,   QTMP_MAX_VOLTAGE, *qtmpIndexer) {}
    void GetConstraints (double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRRangeVMax;

class QTMP_PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_RANGE_VMIN (int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_RANGE_VMIN , UTL_PROPERTY_CACHE_ONLY,
        		maxResources,   QTMP_MIN_VOLTAGE, *qtmpIndexer) {}
    void GetConstraints (double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRRangeVMin;

class QTMP_PR_RANGE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QTMP_PR_RANGE_SETUP () :
        UTL_PROPERTY_STRUCT_PINML (
        		UTL::TMU_PR_RANGE_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QTMP_PR_RANGE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)  const
{
	const UTL_TMU_RANGE_STRUCT& st =(const UTL_TMU_RANGE_STRUCT&) value;
	utl_IPinMLIter 		piter;
	utl_IRFloatM1DIter  maxiter (st.Max, piter);
	utl_IRFloatM1DIter  miniter (st.Min, piter);

	switch (st.Task)
	{
	case UTL_SET_RANGE_TASK:
		if (!propMgr->ValidateProperty (TMU_PR_RANGE_VMAX, pins, (st.Max)) ||
		    !propMgr->ValidateProperty (TMU_PR_RANGE_VMIN, pins, (st.Min)))
			return false;
    	for (piter = pins.Begin(); !piter.End(); piter++)
       	  if (*miniter >= *maxiter)
	       {
		   	UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        	  "Minimum range must be less than Maximum range",
              *piter,
	    	  "Minimum voltage range", FloatS(*miniter),
		      "Maximum voltage range", FloatS(*maxiter),
       		  __FILE__, __LINE__);
			return false;
		   }
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetRange)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

#if 0
bool QTMP_PR_RANGE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_RANGE_STRUCT& st =(const UTL_TMU_RANGE_STRUCT&) value;

	switch (st.Task)
	{
	case UTL_SET_RANGE_TASK:
		if (!QtmpPRRangeVMax->Validate (hw_type, st.Max[pin_index]) ||
		    !QtmpPRRangeVMin->Validate (hw_type, st.Min[pin_index]))
			return false;
	    for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr)
	      if  (st.Min[*sItr][pin_index] >= st.Max[*sItr][pin_index])
		   {
			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
	          "Minimum range must be less than Maximum range",
	           hw_type,
		      "Minimum voltage range", FloatS(st.Min[*sItr][pin_index]),
			  "Maximum voltage range", FloatS(st.Max[*sItr][pin_index]),
	       	  __FILE__, __LINE__);
			return false;
		   }
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetRange)",
				hw_type, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}
#endif

void QTMP_PR_RANGE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_RANGE_STRUCT& st =(const UTL_TMU_RANGE_STRUCT&) value;

	utl_IPinMLIter piter;
	utl_IRFloatM1DIter minRng (st.Min, piter);
	utl_IRFloatM1DIter maxRng (st.Max, piter);

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int      instance  = qtmpIndexer->GetPinInstance( *piter );
		// Store the selected ranges for later use
		QtmpPRRangeVMax->SetCache(instance, *maxRng);
		QtmpPRRangeVMin->SetCache(instance, *minRng);
	}
}

/////////   SET FILTER   ///////////////////////////////////////////////////////

class QTMP_PR_FILTER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_FILTER_TYPE>
{
public:
	QTMP_PR_FILTER_TYPE (int maxResources) :
        UTL_PROPERTY_ENUM_PM1D <UTL::TMU_FILTER_TYPE> (
        		TMU_PR_FILTER_TYPE, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,  TMU_FILTER_BYPASS, *qtmpIndexer)
    {
        AddConstraint(TMU_FILTER_BYPASS);
        AddConstraint(TMU_FILTER_LOW_PASS);
    }
} *QtmpPRFilterType;

class QTMP_PR_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_FILTER_FREQUENCY (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_FILTER_FREQUENCY, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,   0.0, *qtmpIndexer) {}

    void GetConstraints (double& min, double& max) const { min = QTMP_MIN_FILTER_FREQ; max = QTMP_MAX_FILTER_FREQ; }
} *QtmpPRFilterFrequency;

class QTMP_PR_FILTER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QTMP_PR_FILTER_SETUP ():
		UTL_PROPERTY_STRUCT_PINML (UTL::TMU_PR_FILTER_SETUP,
				UTL_PROPERTY_WRITE_ONLY) {}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QTMP_PR_FILTER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_FILTER_STRUCT& st =(const UTL_TMU_FILTER_STRUCT&) value;

	switch (st.Task)
	{
	case UTL_SET_FILTER_TASK:
		if (!propMgr->ValidateProperty (TMU_PR_FILTER_TYPE, pins, TMUFilterTypeM1D( pins.GetNumPins(), TMUFilterTypeM(st.FilterType))))
			return false;
		if (st.FilterType == TMU_FILTER_LOW_PASS)
		{
			if (!propMgr->ValidateProperty (TMU_PR_FILTER_FREQUENCY, pins, (st.Frequency)))
				return false;
		}
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetFilter)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

#if 0
bool QTMP_PR_FILTER_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_FILTER_STRUCT& st =(const UTL_TMU_FILTER_STRUCT&) value;

	switch (st.Task)
	{
	case UTL_SET_FILTER_TASK:
		if (!QtmpPRFilterType->Validate (hw_type, TMUFilterTypeM(st.FilterType)))
			return false;
		if (st.FilterType == TMU_FILTER_LOW_PASS)
		{
			if (!QtmpPRFilterFrequency->Validate (hw_type, st.Frequency[pin_index]))
				return false;
		}
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetFilter)",
				hw_type, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}
#endif

void QTMP_PR_FILTER_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_FILTER_STRUCT& st =(const UTL_TMU_FILTER_STRUCT&) value;

	utl_IPinMLIter piter;
	utl_IRFloatM1DIter setFreq (st.Frequency, piter);

	// Store info about the selected filter for later use
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int      instance  = qtmpIndexer->GetPinInstance( *piter );
		QtmpPRFilterType->SetCache(instance, st.FilterType);
		if (st.FilterType != TMU_FILTER_LOW_PASS)
			QtmpPRFilterFrequency->SetCache(instance, QTMP_MAX_FILTER_FREQ);
		else
			QtmpPRFilterFrequency->SetCache(instance, *setFreq);
	}
}

////////   CONNECT   ///////////////////////////////////////////////////////////

class QTMP_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
	QTMP_PR_CONNECT_PATH (int maxResources) :
		UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH> (
				TMU_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY,
				maxResources, UTL::TMU_DISCONNECTED, *qtmpIndexer)
	{
		AddConstraint(TMU_DIRECT_TO_DUT);
		AddConstraint(TMU_BUFFERED_TO_DUT);
		AddConstraint(TMU_DISCONNECTED);
	}
} *QtmpPRConnectPath;

class QTMP_PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QTMP_PR_CONNECT_SETUP () :
            UTL_PROPERTY_STRUCT_PINML (
            	TMU_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    bool setPathRangeFilter(int instance, UINT slot, UINT channel, TMU_CONNECT_PATH path);
};

bool QTMP_PR_CONNECT_SETUP::setPathRangeFilter(int instance, UINT slot, UINT channel, TMU_CONNECT_PATH path)
{
	double vMax = QtmpPRRangeVMax->GetCache(instance);
	double vMin = QtmpPRRangeVMin->GetCache(instance);
	TMU_FILTER_TYPE filterType = QtmpPRFilterType->GetCache(instance);
	double filterFrequency = QtmpPRFilterFrequency->GetCache(instance);

	eQtmuPath   selectedPath = (path == TMU_DIRECT_TO_DUT) ? DirectPath : BufferedPath;
	eQtmuFilter selectedFilter = FilterNotSpecified;

	if (filterType == TMU_FILTER_LOW_PASS)
	{
		// Find the right filter enumeration
		if (filterFrequency <= 100.0E3)
			selectedFilter = Filter100KHz;
		else if (filterFrequency <= 1.0E6)
			selectedFilter = Filter1MHz;
		else if (filterFrequency <= 10.0E6)
			selectedFilter = Filter10MHz;
	}
	else
	{
		if (selectedPath == BufferedPath)
			selectedFilter = Filter10MHz;
	}
    // Validate max voltage against selected path and if everything is ok
    // establish the connection
	switch (selectedPath)
	{
	case DirectPath:
		if ( ((vMax < QTMP_MIN_DIR_PATH_VOLTAGE) || (vMax > QTMP_MAX_DIR_PATH_VOLTAGE)) ||
				((vMin < QTMP_MIN_DIR_PATH_VOLTAGE) || (vMin > QTMP_MAX_DIR_PATH_VOLTAGE)) )
		{
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
					"Voltage range for Direct path must be within -2.5V - +2.5V",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}
		if(qtmu->ConnectDutPath(slot, channel) != STISTATUS_OK)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING,
					"Failed Connect to DUT",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}

		if (qtmu->ConnectDirectPath(slot, channel, selectedFilter, vMin, vMax) != STISTATUS_OK)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING,
					"Failed Connect to Direct Path",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}
		break;

	case BufferedPath:
		if (qtmu->ConnectDutPath(slot, channel) != STISTATUS_OK)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING,
					"Failed Connect to DUT",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}
		if (filterType != TMU_FILTER_LOW_PASS)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING,
					"Filter type shoud be set TMU_FILTER_LOW_PASS for TMU_BUFFERED_TO_DUT connection",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}

		if (qtmu->ConnectBufferedPath(slot, channel, selectedFilter, vMin, vMax) != STISTATUS_OK)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING,
					"Failed Connect to Direct Path",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}
		break;
	default:
		break;
	}
	return true;
}

bool QTMP_PR_CONNECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_CONNECT_STRUCT& st = (const UTL_TMU_CONNECT_STRUCT&)value;

	switch (st.Task)
	{
	case UTL_TMU_DISCONNECT_TASK:
		break;
	case UTL_TMU_CONNECT_TASK:
//		if ((st.Path != TMU_DIRECT_TO_DUT) && (st.Path != TMU_BUFFERED_TO_DUT) && (st.Path != TMU_DISCONNECTED))
		if (!propMgr->ValidateProperty (TMU_PR_CONNECT_PATH, pins, TMUConnectPathM1D( pins.GetNumPins(), TMUConnectPathM(st.Path))))
			return false;
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Connect/Disconnect)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

#if 0
bool QTMP_PR_CONNECT_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_CONNECT_STRUCT& st = (const UTL_TMU_CONNECT_STRUCT&)value;

	switch (st.Task)
	{
	case UTL_TMU_DISCONNECT_TASK:
		break;
	case UTL_TMU_CONNECT_TASK:
		if (!QtmpPRConnectPath->Validate (hw_type, TMUConnectPathM(st.Path)))
			return false;
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Connect/Disconnect)",
				hw_type, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}
#endif

void QTMP_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_CONNECT_STRUCT& st = (const UTL_TMU_CONNECT_STRUCT&)value;
    TMU_CONNECT_PATH path;

    switch (st.Task) {
    case UTL_TMU_DISCONNECT_TASK:
        path = TMU_DISCONNECTED;
        break;

    case UTL_TMU_CONNECT_TASK:
        path = st.Path;
        break;

    default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Unsupported API (TMU.Connect/Disconnect)",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.

    Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteless), the pinIter handles the site selection.
	typedef Core::SitelessResourceMemory<int> MatrixRelayData;
	MatrixRelayData mtxRelayData; // Organize data by unique values.
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    bool progSmartMatrix(!st.InstrToMatrixOnly && (Core::TesterBusIf().getSystemConfiguratorName() == "PHX"));

    double delay((path == TMU_DISCONNECTED) ? QTMP_RELAY_DISCONNECT_TIME : QTMP_RELAY_CONNECT_TIME);

    for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        int instance  = qtmpIndexer->GetPinInstance( *piter );
        UINT channel = mapToQtmpBoardChannel(piter);
        UINT slot    = (*piter).GetBoardSlot();

        if(progSmartMatrix) {
            const Core::ResourceItem &rItem(piter->GetTesterBusResourceItem());
            int insRelId(rItem.getInstrRelativeId());
            int mtxHwId(Phoenix::QTMP_MatrixDefines::calcMatrixId(insRelId) + rItem.getInstrInfo().getBaseRsrc());
            const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
            if ((path != TMU_DISCONNECTED) && mtxRsrcs.hasIntersect(mtxRItem)) {
                int aRelId(Phoenix::QTMP_MatrixDefines::calcInstrRelId((mtxHwId - mtxRItem.getInstrInfo().getBaseRsrc()),
                                                                       mtxRelayData.find(mtxRItem).data()));
                const Core::ResourceItem &aRItem(rMgr.getResourceItem(aRelId + mtxRItem.getInstrInfo().getBaseRsrc()));;
                const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
                const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
                std::stringstream detail;
                detail<<"Pin: "<<assignedPsRec.GetPinName()<<", Site: "<<assignedPsRec.GetSite();
                if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "Multiple pin assignment detected.",
                                 (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
                return;
            }

            mtxRsrcs |= mtxRItem;
            if (path != TMU_DISCONNECTED) {
                int rlyData (Phoenix::QTMP_MatrixDefines::calcRlyData(insRelId));
                mtxRelayData.assign(mtxRItem,rlyData);
            }
        }

			if (path == TMU_DISCONNECTED)
			{
				if (qtmu->DisconnectPath(slot, channel) != STISTATUS_OK)
					return;
			}
			else
			{
				if (!setPathRangeFilter(instance, slot, channel, path))
					return;
			}

			// Store the selected path for later use
        QtmpPRConnectPath->SetCache(instance, path);
    }

    if (mtxRsrcs.empty())  // No matrix HW, use SW based delay mechanism.
		DelayManager->QueueSystemDelay(delay);
    else { 
        using namespace PHX_QTMP::SPIBUS;
		Core::SitelessHwResource nsRsrc;
        Core::Register &reg(hwc.getRegister()); 
        reg.setResource(mtxRsrcs.getFirstResourceItem()); // Point to first resource.
		if (delay > 1e-6) // Only accumulate if delay is non-zero (REM 0 clears accumulator).
			reg.write(SMTX::WAIT, SMTX::WAIT_NO_WAIT | ((int)(delay *1e6))); // Post a delay into the SmartMatrix. No need to wait here.

        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            if (path == TMU_DISCONNECTED) { // Disconnect opens full Node.
                reg.setResource(nsRsrc); // Point to all resources.
                reg.write(SMTX::RLY, 0xff00); // Open (disconnect) full node.
            }
            else 
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to all resources.
                    reg.write(SMTX::RLY, valItr.data()); // Close the matrix as selected.
                }

            // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
	}
}

//-----------------------------------------------------------------------------------------------------
//---------------------------             Levels Section:                 -----------------------------
//-----------------------------------------------------------------------------------------------------

//////////   SET V LEVELS   ////////////////////////////////////////////////////

class QTMP_PR_VOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_VOH (int maxResources) :
		UTL_PROPERTY_FLOAT_PM1D (TMU_PR_VOH,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
						UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
						maxResources,   0.0, *qtmpIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter 		piter;
		utl_IRWFloatM1DIter miniter (min, piter);
		utl_IRWFloatM1DIter maxiter (max, piter);
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance  = qtmpIndexer->GetPinInstance( *piter );
			*miniter = QtmpPRRangeVMin->GetCache(instance);
			*maxiter = QtmpPRRangeVMax->GetCache(instance);
		}
	}

//	void GetConstraints (int hw_type, double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRVoh;

class QTMP_PR_VOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_VOH_HYST (int maxResources) :
		UTL_PROPERTY_FLOAT_PM1D (TMU_PR_VOH_HYST ,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
						UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
						maxResources, 0.0, *qtmpIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter 		piter;
		utl_IRWFloatM1DIter miniter (min, piter);
		utl_IRWFloatM1DIter maxiter (max, piter);
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance  = qtmpIndexer->GetPinInstance( *piter );
			*miniter = 0.0;

			if ((QtmpPRRangeVMax->GetCache(instance) <= QTMP_MAX_DIR_PATH_VOLTAGE) &&
			    (QtmpPRRangeVMin->GetCache(instance) >= QTMP_MIN_DIR_PATH_VOLTAGE))
			{
//				*miniter = QTMP_MIN_DIR_PATH_HYST;
				*maxiter = QTMP_MAX_DIR_PATH_HYST;
			}
			else if ((QtmpPRRangeVMax->GetCache(instance) <= QTMP_MAX_BUFF_PATH_25V_VOLTAGE) &&
			         (QtmpPRRangeVMin->GetCache(instance) >= QTMP_MIN_BUFF_PATH_25V_VOLTAGE))
			{
//				*miniter = QTMP_MIN_BUFF_PATH_25V_HYST;
				*maxiter = QTMP_MAX_BUFF_PATH_25V_HYST;
			}
			else
			{
//				*miniter = QTMP_MIN_BUFF_PATH_100V_HYST;
				*maxiter = QTMP_MAX_BUFF_PATH_100V_HYST;
			}
		}
	}

//	void GetConstraints (int hw_type, double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRVohHyst;

class QTMP_PR_VOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_VOL (int maxResources) :
		UTL_PROPERTY_FLOAT_PM1D (TMU_PR_VOL,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
						UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
						maxResources,   0.0, *qtmpIndexer) {}

	void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
	{
		utl_IPinMLIter 		piter;
		utl_IRWFloatM1DIter miniter (min, piter);
		utl_IRWFloatM1DIter maxiter (max, piter);
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			int instance  = qtmpIndexer->GetPinInstance( *piter );
			*miniter = QtmpPRRangeVMin->GetCache(instance);
			*maxiter = QtmpPRRangeVMax->GetCache(instance);
		}
	}

//	void GetConstraints (int hw_type, double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRVol;

class QTMP_PR_VOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_VOL_HYST (int maxResources) :
		UTL_PROPERTY_FLOAT_PM1D (TMU_PR_VOL_HYST,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
						UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
						maxResources,   0.0, *qtmpIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter miniter (min, piter);
        utl_IRWFloatM1DIter maxiter (max, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
			int instance  = qtmpIndexer->GetPinInstance( *piter );
			*miniter = 0.0;

			if ((QtmpPRRangeVMax->GetCache(instance) <= QTMP_MAX_DIR_PATH_VOLTAGE) &&
			    (QtmpPRRangeVMin->GetCache(instance) >= QTMP_MIN_DIR_PATH_VOLTAGE))
			{
//				*miniter = QTMP_MIN_DIR_PATH_HYST;
				*maxiter = QTMP_MAX_DIR_PATH_HYST;
			}
			else if ((QtmpPRRangeVMax->GetCache(instance) <= QTMP_MAX_BUFF_PATH_25V_VOLTAGE) &&
			         (QtmpPRRangeVMin->GetCache(instance) >= QTMP_MIN_BUFF_PATH_25V_VOLTAGE))
			{
//				*miniter = QTMP_MIN_BUFF_PATH_25V_HYST;
				*maxiter = QTMP_MAX_BUFF_PATH_25V_HYST;
			}
			else
			{
//				*miniter = QTMP_MIN_BUFF_PATH_100V_HYST;
				*maxiter = QTMP_MAX_BUFF_PATH_100V_HYST;
			}
        }
    }

//    void GetConstraints (int hw_type, double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRVolHyst;

class QTMP_PR_VTRIG: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_VTRIG (int maxResources) :
		UTL_PROPERTY_FLOAT_PM1D (TMU_PR_VTRIG,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
						UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
						maxResources,   0.0, *qtmpIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter miniter (min, piter);
        utl_IRWFloatM1DIter maxiter (max, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
			int instance  = qtmpIndexer->GetPinInstance( *piter );
        	*miniter = QtmpPRRangeVMin->GetCache(instance);
        	*maxiter = QtmpPRRangeVMax->GetCache(instance);
        }
    }

//	void GetConstraints (int hw_type, double& min, double& max) const { min = QTMP_MIN_VOLTAGE; max = QTMP_MAX_VOLTAGE; }
} *QtmpPRVTrig;

class QTMP_PR_VTRIG_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_VTRIG_HYST (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (TMU_PR_VTRIG_HYST,
				(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY +
						UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
        		maxResources,   0.0, *qtmpIndexer) {}

    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter 		piter;
        utl_IRWFloatM1DIter miniter (min, piter);
        utl_IRWFloatM1DIter maxiter (max, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
			int instance  = qtmpIndexer->GetPinInstance( *piter );
			*miniter = 0.0;

			if ((QtmpPRRangeVMax->GetCache(instance) <= QTMP_MAX_DIR_PATH_VOLTAGE) &&
			    (QtmpPRRangeVMin->GetCache(instance) >= QTMP_MIN_DIR_PATH_VOLTAGE))
			{
//				*miniter = QTMP_MIN_DIR_PATH_HYST;
				*maxiter = QTMP_MAX_DIR_PATH_HYST;
			}
			else if ((QtmpPRRangeVMax->GetCache(instance) <= QTMP_MAX_BUFF_PATH_25V_VOLTAGE) &&
			         (QtmpPRRangeVMin->GetCache(instance) >= QTMP_MIN_BUFF_PATH_25V_VOLTAGE))
			{
//				*miniter = QTMP_MIN_BUFF_PATH_25V_HYST;
				*maxiter = QTMP_MAX_BUFF_PATH_25V_HYST;
			}
			else
			{
//				*miniter = QTMP_MIN_BUFF_PATH_100V_HYST;
				*maxiter = QTMP_MAX_BUFF_PATH_100V_HYST;
			}
        }
    }

//    void GetConstraints (int hw_type, double& min, double& max) const { min = QTMP_MIN_DIR_PATH_HYST; max = QTMP_MAX_BUFF_PATH_100V_HYST; }
} *QtmpPRVTrigHyst;

class QTMP_PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QTMP_PR_VLEVELS_SETUP () :
	UTL_PROPERTY_STRUCT_PINML (UTL::TMU_PR_VLEVELS_SETUP,
			UTL_PROPERTY_WRITE_ONLY) {}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QTMP_PR_VLEVELS_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_VLEVELS_STRUCT& st =(const UTL_TMU_VLEVELS_STRUCT&) value;
	utl_IPinMLIter piter;

	switch (st.Task)
	{
	case UTL_TMU_VOH_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel >= QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "VOH level not available for trigger pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VOH), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VOH, pins, (st.VohLevel)))
			return false;
		break;
	case UTL_TMU_VOH_HYST_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel >= QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "VOH level not available for trigger pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VOH), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VOH, pins, (st.VohLevel)))
			return false;
		if (!propMgr->ValidateProperty (TMU_PR_VOH_HYST, pins, (st.VohHysteresis)))
			return false;
		break;
	case UTL_TMU_VOL_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel >= QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "VOL level not available for trigger pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VOH), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VOL, pins, (st.VolLevel)))
			return false;
		break;
	case UTL_TMU_VOL_HYST_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel >= QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "VOL level not available for trigger pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VOL), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VOL, pins, (st.VolLevel)))
			return false;
		if (!propMgr->ValidateProperty (TMU_PR_VOL_HYST, pins, (st.VolHysteresis)))
			return false;
		break;
	case UTL_TMU_VOHVOL_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel >= QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "VOH and VOL levels not available for trigger pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VOH), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VOL, pins, (st.VolLevel)))
			return false;
		break;
	case UTL_TMU_VOHVOL_HYST_TASK:
		// TODO: remove or report error
		break;
	case UTL_TMU_VTRIG_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel < QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "Trigger level not available for signal pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VTRIG), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VTRIG, pins, (st.VtrigLevel)))
			return false;
		break;
	case UTL_TMU_VTRIG_HYST_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			UINT channel    = mapToQtmpBoardChannel(piter);
			if (channel < QTMU_TRIGGER1)
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "Trigger level not available for signal pins", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_VTRIG), __FILE__, __LINE__);
				return false;
			}
		}
		if (!propMgr->ValidateProperty (TMU_PR_VTRIG, pins, (st.VtrigLevel)))
			return false;
		if (!propMgr->ValidateProperty (TMU_PR_VTRIG_HYST, pins, (st.VtrigHysteresis)))
			return false;
		break;

	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Set Levels)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

#if 0
bool QTMP_PR_VLEVELS_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_VLEVELS_STRUCT& st =(const UTL_TMU_VLEVELS_STRUCT&) value;

	switch (st.Task)
	{
	case UTL_TMU_VOH_HYST_TASK:
		if (!QtmpPRVohHyst->Validate (hw_type, st.VohHysteresis[pin_index]))
			return false;
	case UTL_TMU_VOH_TASK:
		if (!QtmpPRVoh->Validate (hw_type, st.VohLevel[pin_index]))
			return false;
		break;
	case UTL_TMU_VOL_HYST_TASK:
		if (!QtmpPRVolHyst->Validate (hw_type, st.VolHysteresis[pin_index]))
			return false;
	case UTL_TMU_VOL_TASK:
		if (!QtmpPRVol->Validate (hw_type, st.VolLevel[pin_index]))
			return false;
		break;
	case UTL_TMU_VOHVOL_TASK:
		if (!QtmpPRVoh->Validate (hw_type, st.VohLevel[pin_index]))
			return false;
		if (!QtmpPRVol->Validate (hw_type, st.VolLevel[pin_index]))
			return false;
		break;
	case UTL_TMU_VOHVOL_HYST_TASK:
		// TODO: remove or report error
		break;
	case UTL_TMU_VTRIG_HYST_TASK:
		if (!QtmpPRVTrigHyst->Validate (hw_type, st.VtrigHysteresis[pin_index]))
			return false;
	case UTL_TMU_VTRIG_TASK:
		if (!QtmpPRVTrig->Validate (hw_type, st.VtrigLevel[pin_index]))
			return false;
		break;

	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Set Levels)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}
#endif

void QTMP_PR_VLEVELS_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_VLEVELS_STRUCT& st =(const UTL_TMU_VLEVELS_STRUCT&) value;

	utl_IPinMLIter piter;
	utl_IRFloatM1DIter vohHystiter (st.VohHysteresis, piter);
	utl_IRFloatM1DIter vohiter (st.VohLevel, piter);
	utl_IRFloatM1DIter volHystiter (st.VolHysteresis, piter);
	utl_IRFloatM1DIter voliter (st.VolLevel, piter);
	utl_IRFloatM1DIter vtrigHystiter (st.VtrigHysteresis, piter);
	utl_IRFloatM1DIter vtrigiter (st.VtrigLevel, piter);

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
    	int instance 	= qtmpIndexer->GetPinInstance( *piter );
    	UINT channel	= mapToQtmpBoardChannel(piter);
    	UINT slot		= (*piter).GetBoardSlot();
		switch (st.Task)
		{
		case UTL_TMU_VOH_HYST_TASK:
			qtmu->SetVohHyst(slot, channel, *vohHystiter);
			QtmpPRVohHyst->SetCache(instance, *vohHystiter);
		case UTL_TMU_VOH_TASK:
			qtmu->SetVoh(slot, channel, *vohiter);
			QtmpPRVoh->SetCache(instance, *vohiter);
			break;
		case UTL_TMU_VOL_HYST_TASK:
			qtmu->SetVolHyst(slot, channel, *volHystiter);
			QtmpPRVolHyst->SetCache(instance, *volHystiter);
		case UTL_TMU_VOL_TASK:
			qtmu->SetVol(slot, channel, *voliter);
			QtmpPRVol->SetCache(instance, *voliter);
			break;
		case UTL_TMU_VOHVOL_TASK:
			qtmu->SetVoh(slot, channel, *vohiter);
			qtmu->SetVol(slot, channel, *voliter);
			QtmpPRVoh->SetCache(instance, *vohiter);
			QtmpPRVol->SetCache(instance, *voliter);
			break;
		case UTL_TMU_VOHVOL_HYST_TASK:
			// TODO: remove or report error
			return;
		case UTL_TMU_VTRIG_HYST_TASK:
			qtmu->SetTrigHyst(slot, channel, *vtrigHystiter);
			QtmpPRVTrigHyst->SetCache(instance, *vtrigHystiter);
		case UTL_TMU_VTRIG_TASK:
			qtmu->SetVtrig(slot, channel, *vtrigiter);
			QtmpPRVTrig->SetCache(instance, *vtrigiter);
			break;
		}
	}
}

//////////   Comparators States   ////////////////////////////////////////////////////
// TODO: These properties not supported in the legacy ?
class QTMP_PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CMP_STATE>
{
public:
	QTMP_PR_CMP_VSTATE (int maxResources) :
		UTL_PROPERTY_ENUM_PM1D <UTL::TMU_CMP_STATE> (
				TMU_PR_CMP_VSTATE, UTL_PROPERTY_READ_ONLY,
				maxResources,  TMU_CMP_STATE_LOW, *qtmpIndexer)
	{}

	void Read (const utl_IPinML& pins, TMUCMPStateM1D& invalue  )
	{
		utl_IPinMLIter piter;
		utl_IRWEnumM1DIter   invalueItr(invalue, piter);

		if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
		{
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				int instance = qtmpIndexer->GetPinInstance( *piter );
				UINT channel = mapToQtmpBoardChannel(piter);
				UINT slot    = (*piter).GetBoardSlot();
				UINT state;

				QtmuReadComparatorState(slot, channel, &state);

				if (channel >= QTMU_TRIGGER1)
					state &= 1;
				else if (channel % 2)
					state &= 4;
				else
					state &= 2;
				*invalueItr = state == 0 ? TMU_CMP_STATE_LOW : TMU_CMP_STATE_HIGH;
			}
		}
		else
		{
			for (piter = pins.Begin(); !piter.End(); piter++)
				*invalueItr = TMU_CMP_STATE_LOW;
		}
	}
};

class QTMP_PR_TEST_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT>
{
public:
	QTMP_PR_TEST_STATE (int maxResources) :
		UTL_PROPERTY_ENUM_PM1D <UTL::TM_RESULT> (
				TMU_PR_TEST_STATE, UTL_PROPERTY_CACHE_ONLY,
				maxResources,  TM_PASS, *qtmpIndexer)
	{
		AddConstraint(TM_PASS);
		AddConstraint(TM_FAIL);
	}
} *QtmpPRTestState;

class QTMP_PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QTMP_PR_TEST_CMP_SETUP ()
            : UTL_PROPERTY_STRUCT_PINML(TMU_PR_TEST_CMP_SETUP,
            		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)) {}

	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

void QTMP_PR_TEST_CMP_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_TEST_CMP_STRUCT& st = (const UTL_TMU_TEST_CMP_STRUCT&) value;

	utl_IPinMLIter piter;
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int instance = qtmpIndexer->GetPinInstance( *piter );
		UINT channel = mapToQtmpBoardChannel(piter);
		UINT slot    = (*piter).GetBoardSlot();
		UINT state;

		QtmuReadComparatorState(slot, channel, &state);

		if (channel >= QTMU_TRIGGER1)
			state &= 1;
		else if (channel % 2)
			state &= 4;
		else
			state &= 2;

		TMUCMPStateS tmuState = (state == 0) ? TMU_CMP_STATE_LOW : TMU_CMP_STATE_HIGH;
		QtmpPRTestState->SetCache(instance, tmuState == st.State ? UTL::TM_PASS : UTL::TM_FAIL);
	}
}


//-----------------------------------------------------------------------------------------------------
//---------------------------            Trigger Section:                ---------------------------
//-----------------------------------------------------------------------------------------------------

//////////   TRIGGER SETUP   ///////////////////////////////////////////////////

class QTMP_PR_TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE>
{
public:
    QTMP_PR_TRIGGER_TYPE (int maxResources) :
        UTL_PROPERTY_ENUM_PM1D <UTL::TMU_TRIGGER_TYPE> (
        		TMU_PR_TRIGGER_TYPE, UTL_PROPERTY_CACHE_ONLY,
        		maxResources, TMU_TRIGGER_IMMEDIATE, *qtmpIndexer)
    {
        AddConstraint(TMU_TRIGGER_IMMEDIATE);
        AddConstraint(TMU_TRIGGER_ON_PIN);
    }
} *QtmpPRTriggerType;

class QTMP_PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    QTMP_PR_TRIGGER_EDGE (int maxResources) :
        UTL_PROPERTY_ENUM_PM1D <UTL::TMU_EDGE_TYPE> (
        		TMU_PR_TRIGGER_EDGE, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,  TMU_RISING_EDGE, *qtmpIndexer)
    {
        AddConstraint(TMU_RISING_EDGE);
        AddConstraint(TMU_FALLING_EDGE );
    }
} *QtmpPRTriggerEdge;

class QTMP_PR_TRIGGER_SYNC: public UTL_PROPERTY_STRING_PM1D
{
public:
	QTMP_PR_TRIGGER_SYNC (int maxResources) :
        UTL_PROPERTY_STRING_PM1D (TMU_PR_TRIGGER_SYNC, UTL_PROPERTY_CACHE_ONLY,
        		maxResources, "", *qtmpIndexer) {

		}
} *QtmpPRTriggerSync;


class QTMP_PR_TRIGGER_SYNC_LINE: public UTL_PROPERTY_INT_PM1D
{
public:
	QTMP_PR_TRIGGER_SYNC_LINE (int maxResources)
	: UTL_PROPERTY_INT_PM1D (TMU_PR_TRIGGER_SYNC_LINE, UTL_PROPERTY_CACHE_ONLY,
			maxResources, 0, *qtmpIndexer) {}
    void GetConstraints (int& min, int& max) const
    {
      min = QTMP_SYNCBUS_LINE_MIN;
      max = QTMP_SYNCBUS_LINE_MAX;
    }
} *QtmpPRTriggerSyncLine;

class QTMP_PR_TRIGGER_CHANNEL: public UTL_PROPERTY_INT_PM1D
{
public:
	QTMP_PR_TRIGGER_CHANNEL (int maxResources)
		: UTL_PROPERTY_INT_PM1D (NUM_TMU_PROPS + 1,
				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
				maxResources, 0, *qtmpIndexer) {}
} *QtmpPRTriggerChannel;

class QTMP_PR_TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QTMP_PR_TRIGGER_SETUP ():
		UTL_PROPERTY_STRUCT_PINML (
				TMU_PR_TRIGGER_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QTMP_PR_TRIGGER_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_TRIGGER_STRUCT& st = (const UTL_TMU_TRIGGER_STRUCT&)value;

	switch (st.Task)
	{
	case UTL_TMU_TRIGGER_TASK:
	{
        if (!pins.Valid())
            return false;

        if (st.Type == TMU_TRIGGER_ON_PIN)
        {
    		utl_IPinMLIter piter;
    		utl_HWAttr HW_Types(ValidHWTypeV);
    		PinML trigPinsPinML = st.TriggerPins;
    		utl_IPinML trigpins = UTL_GetInternalPinML(trigPinsPinML);
            trigpins.SetFilter(HW_Types);
        	utl_IPinMLIter trigpiter;
            if (!st.TriggerPins.Valid())
			{
				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"API TMU.SetTrigger: Invalid Trigger Pins",
						NO_SITES, UTL_VOID,
						__FILE__, __LINE__);
				return false;
			}

            for ( piter = pins.Begin(),  trigpiter = trigpins.Begin(); !piter.End() && !trigpiter.End(); piter++, trigpiter++)
        	{
        		UINT channel = mapToQtmpBoardChannel(piter);
        		UINT slot    = (*piter).GetBoardSlot();

        		UINT trigSlot	 = (*trigpiter).GetBoardSlot();
        		UINT trigChannel = mapToQtmpBoardChannel(trigpiter);

        		if (slot != trigSlot)
        		{
        			UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        					"API TMU.SetTrigger: Invalid Trigger Pin: Trigger and Signal pins must reside on the same board",
        					NO_SITES, UTL_VOID,
        					__FILE__, __LINE__);
        			return false;
        		}

        		if (channel != trigChannel)
        		{
        			UINT associatedTrigChannel = (channel % 2) ? (channel + 1) : (channel - 1);
        			if (trigChannel >= QTMU_TRIGGER1)
        				associatedTrigChannel = (channel - 1) / 2 + 9;
        			if (trigChannel != associatedTrigChannel)
        			{
        				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        						"API TMU.SetTrigger: Invalid Trigger Pin",
        						NO_SITES, UTL_VOID,
        						__FILE__, __LINE__);
        				return false;
        			}
        		}
        	}
            if (!piter.End() || !trigpiter.End())
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"API TMU.SetTrigger: Trigger Pins count is not equal to Measure Pins count)",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
				return false;
			}
        }

		if (!propMgr->ValidateProperty( TMU_PR_TRIGGER_TYPE, pins, TMUTriggerTypeM1D(pins.GetNumPins(), TMUTriggerTypeM(st.Type))) ||
		    !propMgr->ValidateProperty( TMU_PR_TRIGGER_EDGE, pins, TMUEdgeTypeM1D(pins.GetNumPins(), TMUEdgeTypeM(st.Edge))))
			return false;
	}
		break;
	case UTL_TMU_TRIGGER_ON_SYNC_TASK:
		if ((st.Type != TMU_TRIGGER_ON_SYNCREF) ||
			!propMgr->ValidateProperty(TMU_PR_TRIGGER_SYNC_LINE, pins, st.SyncRefLine))
			return false;
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetTrigger)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

#if 0
bool QTMP_PR_TRIGGER_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_TRIGGER_STRUCT& st =(const UTL_TMU_TRIGGER_STRUCT&) value;

	bool valid_type = true;
	bool valid_edge = false;

	switch (st.Task)
	{
	case UTL_TMU_TRIGGER_TASK:
		valid_type = QtmpPRTriggerType->Validate( hw_type, TMUTriggerTypeM(st.Type) );
		valid_edge = QtmpPRTriggerEdge->Validate( hw_type, TMUEdgeTypeM(st.Edge) );
		return (valid_type && valid_edge);

	case UTL_TMU_TRIGGER_ON_SYNC_TASK:
		if ((st.Type != TMU_TRIGGER_ON_SYNCREF) ||
			!QtmpPRTriggerSyncLine->Validate(hw_type, st.SyncRefLine[pin_index]))
			return false;
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Trigger)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}
#endif

void QTMP_PR_TRIGGER_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_TRIGGER_STRUCT& st =(const UTL_TMU_TRIGGER_STRUCT&) value;
	utl_IPinMLIter      piter;

	switch (st.Task)
	{
	case UTL_TMU_TRIGGER_TASK:
	{
	    utl_HWAttr HW_Types(ValidHWTypeV);
		utl_IPinML trigPins = UTL_GetInternalPinML(st.TriggerPins);
	    trigPins.SetFilter(HW_Types);

        LatestTriggerPins = st.TriggerPins;
        LatestMeasPinsAssociatedWithTrigPins = pins;
        utl_IPinMLIter piterTrig;

        for (piter = pins.Begin(), piterTrig = trigPins.Begin();
             !piter.End() && !piterTrig.End();
             piter++, piterTrig++)
		{
			int instance = qtmpIndexer->GetPinInstance( *piter );
			UINT trigChannel = mapToQtmpBoardChannel(piterTrig);
			QtmpPRTriggerType->SetCache(instance, st.Type);
			QtmpPRTriggerEdge->SetCache(instance, st.Edge);
			QtmpPRTriggerChannel->SetCache(instance, trigChannel);
		}
		break;
	}
	case UTL_TMU_TRIGGER_ON_SYNC_TASK:
	{
		LatestTriggerPins.Erase();
		utl_IRIntM1DIter syncLineItr(st.SyncRefLine, piter);
		for (piter = pins.Begin(); !piter.End(); piter++ )
		{
			int instance = qtmpIndexer->GetPinInstance( *piter );
			QtmpPRTriggerType->SetCache(instance, st.Type);
			QtmpPRTriggerSync->SetCache(instance, st.SyncRef);
			QtmpPRTriggerSyncLine->SetCache(instance, *syncLineItr);
		}
		break;
	}
	}
}


//////////   TRIGGER DELAY SETUP   /////////////////////////////////////////////

class QTMP_PR_TRIGGER_TIME_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_TRIGGER_TIME_DELAY (int maxResources)
	: UTL_PROPERTY_FLOAT_PM1D (
			TMU_PR_TRIGGER_TIME_DELAY, UTL_PROPERTY_CACHE_ONLY,
			maxResources, QTMP_MIN_TRIGGER_TIME_DELAY, *qtmpIndexer) {}
	void GetConstraints (double& min, double& max) const
	{
		min = QTMP_MIN_TRIGGER_TIME_DELAY;
		max = QTMP_MAX_TRIGGER_TIME_DELAY;
	}
} *QtmpPRTriggerTimeDelay;

class QTMP_PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
	QTMP_PR_TRIGGER_EVENT_DELAY (int maxResources)
	: UTL_PROPERTY_UNSIGNED_PM1D (
			TMU_PR_TRIGGER_EVENT_DELAY, UTL_PROPERTY_CACHE_ONLY,
			maxResources, 0, *qtmpIndexer) {}

	void GetConstraints (unsigned& min, unsigned& max) const
	{
		min = QTMP_MIN_TRIGGER_EVENT_DELAY;
		max = QTMP_MAX_TRIGGER_EVENT_DELAY;
	}
} *QtmpPRTriggerEventDelay;

class QTMP_PR_TRIGGER_DELAY_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
	QTMP_PR_TRIGGER_DELAY_SETUP ():
		UTL_PROPERTY_STRUCT_PINML (
				TMU_PR_TRIGGER_DELAY_SETUP, UTL_PROPERTY_WRITE_ONLY) {}
	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
	void Write 	  (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool QTMP_PR_TRIGGER_DELAY_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_TRIGGER_DELAY_STRUCT& st = (const UTL_TMU_TRIGGER_DELAY_STRUCT&)value;
	utl_IPinMLIter      piter;

	switch (st.Task)
	{
	case UTL_TMU_TIME_DELAY_TASK:
		return (propMgr->ValidateProperty( TMU_PR_TRIGGER_TIME_DELAY, pins, st.TimeDelay ));

	case UTL_TMU_EVENT_DELAY_TASK:
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			if ((*piter).GetHardwareType() != HWTypeQTMP)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The Event Delay parameter not supported by QTMU", UTL_VOID, NO_SITES,
						"Property", propMgr->GetPropertyName(TMU_PR_TRIGGER_EVENT_DELAY), __FILE__, __LINE__);
				return false;
			}
		}
		return (propMgr->ValidateProperty(TMU_PR_TRIGGER_EVENT_DELAY, pins, st.EventDelay));

	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetTriggerDelay)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
	return false;
}

#if 0
bool QTMP_PR_TRIGGER_DELAY_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_TRIGGER_DELAY_STRUCT& st =(const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;

	switch (st.Task)
	{
	case UTL_TMU_TIME_DELAY_TASK:
		return (QtmpPRTriggerTimeDelay->Validate( hw_type, st.TimeDelay[pin_index] ));

	case UTL_TMU_EVENT_DELAY_TASK:
		if (hw_type != HWTypeQTMP)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The Event Delay parameter not supported by QTMU", UTL_VOID, NO_SITES,
					"Property", propMgr->GetPropertyName(TMU_PR_TRIGGER_EVENT_DELAY), __FILE__, __LINE__);
			return false;
		}
		return (QtmpPRTriggerEventDelay->Validate( hw_type, st.EventDelay[pin_index] ));
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.SetTriggerDelay)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
	return false;
}
#endif

void QTMP_PR_TRIGGER_DELAY_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_TRIGGER_DELAY_STRUCT& st =(const UTL_TMU_TRIGGER_DELAY_STRUCT&) value;
	utl_IPinMLIter      piter;
	utl_IRFloatM1DIter time_iter (st.TimeDelay, piter);
	utl_IRUnsignedM1DIter event_iter (st.EventDelay, piter);
	switch (st.Task)
	{
	case UTL_TMU_TIME_DELAY_TASK:
	{
		for ( piter = pins.Begin(); !piter.End(); piter++ )
		{
			int instance = qtmpIndexer->GetPinInstance( *piter );
			QtmpPRTriggerTimeDelay->SetCache(instance, *time_iter);
		}
		break;
	}

	case UTL_TMU_EVENT_DELAY_TASK:
	{
		for ( piter = pins.Begin(); !piter.End(); piter++ )
		{
			int instance = qtmpIndexer->GetPinInstance( *piter );
			QtmpPRTriggerEventDelay->SetCache(instance, *event_iter);
		}

		break;
	}
	}
}


//-----------------------------------------------------------------------------------------------------
//---------------------------            4. Measure Section:                ---------------------------
//-----------------------------------------------------------------------------------------------------

class QTMP_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_INVALID_MEASURE_VALUE (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D(
        		TMU_PR_INVALID_MEASURE_VALUE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
        		UTL_QTMP_MAX_CHANNELS, UTL_FAIL_VALUE, *qtmpIndexer) {}
    void GetConstraints (double& min, double& max) const { min = -DBL_MAX; max = DBL_MAX;}
} *QtmpPRInvalidMeasureValue;

class QTMP_PR_MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE>
{
public:
	QTMP_PR_MEASURE_TYPE (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE> (
			TMU_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY,
			maxResources, UTL::TMU_MEASURE_FREQUENCY, *qtmpIndexer)
			{
				AddConstraint(TMU_MEASURE_FREQUENCY);
				AddConstraint(TMU_MEASURE_DUTY_CYCLE);
				AddConstraint(TMU_MEASURE_PERIOD);
				AddConstraint(TMU_MEASURE_DELAY);
				AddConstraint(TMU_MEASURE_RISE_TIME);
				AddConstraint(TMU_MEASURE_FALL_TIME);
				AddConstraint(TMU_MEASURE_DIGITIZED);
				AddConstraint(TMU_MEASURE_PULSE_WIDTH);
			}
} *QtmpPRMeasureType;


class QTMP_PR_START_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>
{
public:
	QTMP_PR_START_COMPARATOR (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> (
			TMU_PR_START_COMPARATOR, UTL_PROPERTY_CACHE_ONLY,
			maxResources, UTL::TMU_CMP_HIGH, *qtmpIndexer)
			{
				AddConstraint(TMU_CMP_HIGH);
				AddConstraint(TMU_CMP_LOW);
			}
} *QtmpPRStartComparator;

class QTMP_PR_STOP_COMPARATOR: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR>
{
public:
	QTMP_PR_STOP_COMPARATOR (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_COMPARATOR> (
			TMU_PR_STOP_COMPARATOR, UTL_PROPERTY_CACHE_ONLY,
			maxResources, UTL::TMU_CMP_HIGH, *qtmpIndexer)
			{
				AddConstraint(TMU_CMP_HIGH);
				AddConstraint(TMU_CMP_LOW);
			}
} *QtmpPRStopComparator;


class QTMP_PR_START_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
	QTMP_PR_START_EDGE (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (
			TMU_PR_START_EDGE, UTL_PROPERTY_CACHE_ONLY,
			maxResources, UTL::TMU_RISING_EDGE, *qtmpIndexer)
			{
				AddConstraint(TMU_RISING_EDGE);
				AddConstraint(TMU_FALLING_EDGE);
			}
} *QtmpPRStartEdge;

class QTMP_PR_STOP_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
	QTMP_PR_STOP_EDGE (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE> (
			TMU_PR_STOP_EDGE, UTL_PROPERTY_CACHE_ONLY,
			maxResources, UTL::TMU_RISING_EDGE, *qtmpIndexer)
			{
				AddConstraint(TMU_RISING_EDGE);
				AddConstraint(TMU_FALLING_EDGE);
			}
} *QtmpPRStopEdge;

class QTMP_PR_SAMPLES: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
	QTMP_PR_SAMPLES (int maxResources)
	: UTL_PROPERTY_UNSIGNED_PM1D (
			TMU_PR_SAMPLES, UTL_PROPERTY_CACHE_ONLY,
			maxResources,   1, *qtmpIndexer) {}
	void GetConstraints (unsigned int & min, unsigned int& max) const
	{
		min = 1;
		max = QTMP_MAX_SAMPLES;
	}
} *QtmpPRSamples;

class QTMP_PR_EVENTS: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
	QTMP_PR_EVENTS (int maxResources)
	: UTL_PROPERTY_UNSIGNED_PM1D (TMU_PR_EVENTS, UTL_PROPERTY_CACHE_ONLY,
			maxResources,   1, *qtmpIndexer) {}
	void GetConstraints (unsigned int & min, unsigned int& max) const
	{
		min = 1;
		max = QTMP_MAX_EVENTS;
	}
} *QtmpPREvents;

class QTMP_PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DIGITIZE_MODE>
{
public:
	QTMP_PR_DIGITIZE_MODE (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_DIGITIZE_MODE> (
			TMU_PR_DIGITIZE_MODE, UTL_PROPERTY_CACHE_ONLY,
			maxResources, UTL::TMU_DIGITIZE_ABSOLUTE, *qtmpIndexer )
			{
				AddConstraint(TMU_DIGITIZE_ABSOLUTE);
				AddConstraint(TMU_DIGITIZE_RELATIVE);
			}
} *QtmpPRDigitizeMode;

class QTMP_PR_TIMEOUT_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:
	QTMP_PR_TIMEOUT_BOOL (int maxResources)
            : UTL_PROPERTY_BOOL_PM1D(
            		TMU_PR_TIMEOUT_BOOL, UTL_PROPERTY_CACHE_ONLY,
            		maxResources, FALSE, *qtmpIndexer ) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);
} *QtmpPRTimeoutBool;

class QTMP_PR_READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>
{
public:
	QTMP_PR_READ_STATUS (int maxResources)
	: UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS> (
			TMU_PR_READ_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
			maxResources, UTL::TMU_STATUS_IDLE, *qtmpIndexer) {}
	void Read (const utl_IPinML& pins,   TMUStatusM1D& invalue  )
	{
		utl_IPinMLIter piter = pins.Begin();
		utl_IRWEnumM1DIter viter (invalue, piter);
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
    		UINT channel = mapToQtmpBoardChannel(piter);
    		UINT slot    = (*piter).GetBoardSlot();
			bool done = true;
			int error_code;
			if (qtmu->MeasurementStatus(slot, channel, &done, &error_code) != STISTATUS_OK) {
				UTL_ReportError(UTL_ERR_GENERIC_WARNING,
						"Qtmp status retrieval error",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
			}
			*viter = done ? TMU_STATUS_IDLE : TMU_STATUS_BUSY;
		}
	}
} *QtmpPRReadStatus;


class QTMP_PR_READ_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
public:
	QTMP_PR_READ_SAMPLES ()
            : UTL_PROPERTY_FLOAT_PM2D (
            		TMU_PR_READ_SAMPLES,
            		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)) {}
    void Read (const utl_IPinML& pins, FloatM2D& invalue);
} *QtmpPRReadSamples;

class QTMP_PR_READ_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
	QTMP_PR_READ_AVERAGE (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_READ_AVERAGE,
        		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
        		maxResources, 0.0, *qtmpIndexer )  {}
    void Read (const utl_IPinML& pins, FloatM1D& invalue);
} *QtmpPRReadAverage;

//class QTMP_PR_READ_MIN: public UTL_PROPERTY_FLOAT_PM1D
//{
//public:
//    QTMP_PR_READ_MIN (int maxResources)
//        : UTL_PROPERTY_FLOAT_PM1D (
//        		TMU_PR_READ_MIN,
//        		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
//        		maxResources,  0.0) {}
//    void Read (const utl_IPinML& pins,   FloatM1D& invalue);
//} *QtmpPRReadMin;
//
//class QTMP_PR_READ_MAX: public UTL_PROPERTY_FLOAT_PM1D
//{
//public:
//    QTMP_PR_READ_MAX (int maxResources)
//        : UTL_PROPERTY_FLOAT_PM1D (
//        		TMU_PR_READ_MAX,
//        		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE),
//        		maxResources,  0.0) {}
//    void Read (const utl_IPinML& pins,   FloatM1D& invalue);
//} *QtmpPRReadMax;

class QTMP_PR_READ_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_READ_MIN (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_READ_MIN, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,  0.0, *qtmpIndexer) {}
    void Read (const utl_IPinML& pins,   FloatM1D& invalue);
} *QtmpPRReadMin;

class QTMP_PR_READ_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_READ_MAX (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_READ_MAX, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,  0.0, *qtmpIndexer) {}
    void Read (const utl_IPinML& pins,   FloatM1D& invalue);
} *QtmpPRReadMax;

class QTMP_PR_READ_STDDEV: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    QTMP_PR_READ_STDDEV (int maxResources)
        : UTL_PROPERTY_FLOAT_PM1D (
        		TMU_PR_READ_STDDEV, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,  0.0, *qtmpIndexer) {}
    void Read (const utl_IPinML& pins,   FloatM1D& invalue);
} *QtmpPRReadStddev;

class QTMP_PR_READ_EVENT_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    QTMP_PR_READ_EVENT_COUNT (int maxResources)
        : UTL_PROPERTY_UNSIGNED_PM1D (
        		TMU_PR_READ_EVENT_COUNT, UTL_PROPERTY_CACHE_ONLY,
        		maxResources,  0, *qtmpIndexer) {}
    void Read (const utl_IPinML& pins,   UnsignedM1D& invalue);
} *QtmpPRReadEventCount;


////////////////////////////////////////////////////////////////////////////////
//////////   Misc   ////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class QTMP_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
	QTMP_PR_TIMEOUT ()
        : UTL_PROPERTY_FLOAT_S (TMU_PR_TIMEOUT,	UTL_PROPERTY_CACHE_ONLY,  1.0) {}
    void GetConstraints (double& min, double& max) const { min = 0.0; max = 120.0; }
} *QtmpPRTimeout;

class QTMP_PR_MUX_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MUX_MODE>
{
public:
    QTMP_PR_MUX_MODE (int maxResources)
        : UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MUX_MODE> (
        		TMU_PR_MUX_MODE, UTL_PROPERTY_CACHE_ONLY,
        		maxResources, UTL::TMU_NON_MUXED, *qtmpIndexer ) {}
} *QtmpPRMuxMode;

class QTMP_PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    QTMP_PR_MEASURE_SETUP ()
        : UTL_PROPERTY_STRUCT_PINML(
        		TMU_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
//    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void MeasureFrequencySetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
    void MeasurePeriodSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
    void MeasureDutyCycleSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
    void MeasureDigitizeSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
    void MeasureDelaySetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
    void MeasurePulseWithSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
    void MeasureRiseFallTimeSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st);
};

void QTMP_PR_MEASURE_SETUP::MeasureRiseFallTimeSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st){
	int numpins = pins.GetNumPins();
	UnsignedM1D samplesM1D(numpins, 1);
	utl_IPinMLIter      piter;
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);
	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance = qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
		UINT slot		= (*piter).GetBoardSlot();

		switch (st.Task)
			{
				case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
				case UTL_TMU_MEASURE_RISETIME_TASK:
					QtmuRiseParameters riseTimeParameters;
					riseTimeParameters.Samples = *samplesItr;
					qtmu->SetRiseMode(slot, channel, &riseTimeParameters);
					break;
				case UTL_TMU_MEASURE_FALLTIME_TASK:
				case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
					QtmuFallParameters fallTimeParameters;
					fallTimeParameters.Samples = *samplesItr;
					qtmu->SetFallMode(slot, channel, &fallTimeParameters);
			}

		QtmpPRMeasureType->SetCache(instance, st.Type);
		QtmpPRSamples->SetCache(instance, *samplesItr);

	}
}

void QTMP_PR_MEASURE_SETUP::MeasurePulseWithSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st){
	int numpins = pins.GetNumPins();
	utl_IPinMLIter      piter;

	UnsignedM1D samplesM1D(numpins, 1);
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);
	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance = qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
		UINT slot		= (*piter).GetBoardSlot();

		QtmuPulseWidthParameters pulseWidthParameters;
		pulseWidthParameters.Samples         	= *samplesItr;
		pulseWidthParameters.StartEdge       	= st.StartEdge == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		pulseWidthParameters.StartThreshold  	= st.StartComparator == TMU_CMP_HIGH ? Voh : Vol;
		pulseWidthParameters.StopThreshold 		= st.StopComparator == TMU_CMP_HIGH ? Voh : Vol;;

		qtmu->SetPulseWidthMode(slot, channel, &pulseWidthParameters);

		QtmpPRMeasureType->SetCache(instance, st.Type);
		QtmpPRStartEdge->SetCache(instance, st.StartEdge);
		QtmpPRStartComparator->SetCache(instance, st.StartComparator);
		QtmpPRStopComparator->SetCache(instance, st.StopComparator);
		QtmpPRSamples->SetCache(instance, *samplesItr);
	}
}

void QTMP_PR_MEASURE_SETUP::MeasureDelaySetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st){
	int numpins = pins.GetNumPins();
	utl_IPinMLIter      piter;
	UnsignedM1D samplesM1D(numpins, 1);
	utl_HWAttr HW_Types(ValidHWTypeV);
  
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);

    LatestRefPins = st.RefPins;
	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance	= qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
    	UINT slot		= (*piter).GetBoardSlot();

		QtmuDelayParameters delayParameters;
		delayParameters.Samples         	= *samplesItr;
		delayParameters.StartEdge       	= st.StartEdge == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		delayParameters.StartThreshold  	= st.StartComparator == TMU_CMP_HIGH ? Voh : Vol;
		delayParameters.StopEdge 			= st.StopEdge == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		delayParameters.StopThreshold 		= st.StopComparator == TMU_CMP_HIGH ? Voh : Vol;;
		delayParameters.ReferenceChannel 	= (channel % 2) ? (channel + 1) : (channel - 1);

		qtmu->SetDelayMode(slot, channel, &delayParameters);

		QtmpPRMeasureType->SetCache(instance, st. Type );
		QtmpPRStartEdge->SetCache(instance, st.StartEdge);
		QtmpPRStopEdge->SetCache(instance, st.StopEdge);
		QtmpPRStartComparator->SetCache(instance, st.StartComparator);
		QtmpPRStopComparator->SetCache(instance, st.StopComparator);
		QtmpPRSamples->SetCache(instance, *samplesItr);
	}

  utl_IPinML refpins = UTL_GetInternalPinML(LatestRefPins);
  refpins.SetFilter(HW_Types);

  for ( piter = refpins.Begin(); !piter.End(); piter++)
  {
    int instance	= qtmpIndexer->GetPinInstance( *piter );
    
    QtmpPRMeasureType->SetCache(instance, st.Type);
    QtmpPRStartEdge->SetCache(instance, st.StartEdge);
    QtmpPRStartComparator->SetCache(instance, st.StartComparator);
    QtmpPRSamples->SetCache(instance, *samplesItr);
  }
}

void QTMP_PR_MEASURE_SETUP::MeasureFrequencySetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
{
	int numpins = pins.GetNumPins();
	TMUEdgeTypeS edgeS = st.StartEdge.Valid() ? st.StartEdge : TMUEdgeTypeS(TMU_RISING_EDGE);
	utl_IPinMLIter      piter;
	utl_IRFloatM1DIter expFreqItr (st.ExpectedFreq , piter);

	UnsignedM1D samplesM1D(numpins, 1);
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);

	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance	= qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
    	UINT slot		= (*piter).GetBoardSlot();
		double freq = *expFreqItr;

		TMU_MUX_MODE muxMode = freq > QTMP_MAX_EXP_FREQ_QTMU ? TMU_DUAL_MUXED : TMU_NON_MUXED;

		QtmuFrequencyParameters frequencyParameters;
		frequencyParameters.Samples         = 1;
		frequencyParameters.StartEdge       = edgeS == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		frequencyParameters.StartThreshold  = Voh;
		frequencyParameters.MuxMode         = muxMode == TMU_DUAL_MUXED ? true : false;
		frequencyParameters.EventsPerSample = *samplesItr;

		qtmu->SetFrequencyMode(slot, channel, &frequencyParameters);

		QtmpPRMeasureType->SetCache(instance, st.Type );
		QtmpPRMuxMode->SetCache(instance, muxMode );
		QtmpPRStartEdge->SetCache(instance, edgeS);
		QtmpPRSamples->SetCache(instance, *samplesItr);
	}
}

void QTMP_PR_MEASURE_SETUP::MeasurePeriodSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
{
	int numpins = pins.GetNumPins();
	TMUEdgeTypeS edgeS = st.StartEdge.Valid() ? st.StartEdge : TMUEdgeTypeS(TMU_RISING_EDGE);
	utl_IPinMLIter      piter;
	utl_IRFloatM1DIter expFreqItr (st.ExpectedFreq , piter);

	UnsignedM1D samplesM1D(numpins, 1);
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);

	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance	= qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
    	UINT slot		= (*piter).GetBoardSlot();
		double freq = *expFreqItr;

		TMU_MUX_MODE muxMode = freq > QTMP_MAX_EXP_FREQ_QTMU ? TMU_DUAL_MUXED : TMU_NON_MUXED;

		QtmuPeriodParameters periodParameters;
		periodParameters.Samples         = 1;
		periodParameters.StartEdge       = edgeS == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		periodParameters.StartThreshold  = Voh;
		periodParameters.MuxMode         = muxMode == TMU_DUAL_MUXED ? true : false;
		periodParameters.EventsPerSample = *samplesItr;

		qtmu->SetPeriodMode(slot, channel, &periodParameters);

		QtmpPRMeasureType->SetCache(instance, st.Type );
		QtmpPRMuxMode->SetCache(instance, muxMode );
		QtmpPRStartEdge->SetCache(instance, edgeS);
		QtmpPRSamples->SetCache(instance, *samplesItr);
	}
}

void QTMP_PR_MEASURE_SETUP::MeasureDutyCycleSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
{
	int numpins = pins.GetNumPins();
	TMUEdgeTypeS edgeS = st.StartEdge.Valid() ? st.StartEdge : TMUEdgeTypeS(TMU_RISING_EDGE);
	utl_IPinMLIter      piter;
	utl_IRFloatM1DIter expFreqItr (st.ExpectedFreq , piter);

	UnsignedM1D samplesM1D(numpins, 1);
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);

	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance	= qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
    	UINT slot		= (*piter).GetBoardSlot();
		double freq = *expFreqItr;

		TMU_MUX_MODE muxMode = freq > QTMP_MAX_EXP_FREQ_QTMU ? TMU_DUAL_MUXED : TMU_NON_MUXED;

		QtmuDutyCycleParameters dutyCycleParameters;
		dutyCycleParameters.Samples         = 1;
		dutyCycleParameters.StartEdge       = edgeS == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		dutyCycleParameters.StartThreshold  = Voh;
		dutyCycleParameters.MuxMode         = muxMode == TMU_DUAL_MUXED ? true : false;
		dutyCycleParameters.EventsPerSample = *samplesItr;

		qtmu->SetDutyCycleMode(slot, channel, &dutyCycleParameters);

		QtmpPRMeasureType->SetCache(instance, st.Type );
		QtmpPRMuxMode->SetCache(instance, muxMode );
		QtmpPRStartEdge->SetCache(instance, edgeS);
		QtmpPRSamples->SetCache(instance, *samplesItr);
	}
}

void QTMP_PR_MEASURE_SETUP::MeasureDigitizeSetup (const utl_IPinML& pins, const UTL_TMU_MEASURE_STRUCT& st)
{
	int numpins = pins.GetNumPins();
	TMUEdgeTypeS edgeS = st.StartEdge.Valid() ? st.StartEdge : TMUEdgeTypeS(TMU_RISING_EDGE);
	utl_IPinMLIter      piter;
	utl_IRFloatM1DIter expFreqItr (st.ExpectedFreq , piter);

	UnsignedM1D samplesM1D(numpins, 1);
	if (st.Samples.Valid())
		samplesM1D=st.Samples;
	utl_IRUnsignedM1DIter samplesItr = utl_IRUnsignedM1DIter(samplesM1D, piter);

	for ( piter = pins.Begin(); !piter.End(); piter++ )
	{
		int instance	= qtmpIndexer->GetPinInstance( *piter );
		UINT channel	= mapToQtmpBoardChannel(piter);
    	UINT slot		= (*piter).GetBoardSlot();
		double freq = *expFreqItr;

		TMU_MUX_MODE muxMode = freq > QTMP_MAX_EXP_FREQ_QTMU ? TMU_DUAL_MUXED : TMU_NON_MUXED;

		QtmuTEDParameters tedParameters;
		tedParameters.Events          = *samplesItr;
		tedParameters.TimeFormat      = st.Mode == TMU_DIGITIZE_ABSOLUTE ? TimeAbsolute : TimeRelative;
		tedParameters.StartEdge       = edgeS == TMU_RISING_EDGE ? RisingEdge : FallingEdge;
		tedParameters.Threshold       = Voh;
		tedParameters.SynchronousMode = false;
		tedParameters.MuxMode         = muxMode == TMU_DUAL_MUXED ? true : false;

		qtmu->SetTEDMode(slot, channel, &tedParameters);

		QtmpPRMeasureType->SetCache(instance, st.Type );
		QtmpPRMuxMode->SetCache(instance, muxMode );
		QtmpPRStartEdge->SetCache(instance, edgeS);
		QtmpPRSamples->SetCache(instance, *samplesItr);
		QtmpPRDigitizeMode->SetCache(instance, st.Mode);
	}
}

bool QTMP_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_MEASURE_STRUCT& st =(const UTL_TMU_MEASURE_STRUCT&) value;
	utl_IPinMLIter piter;
	int numpins = pins.GetNumPins();
	utl_HWAttr HW_Types(ValidHWTypeV);
	switch (st.Task)
	{
	case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
	case UTL_TMU_MEASURE_RISETIME_TASK:
		{
				if (st.Samples.Valid())
        	{
					utl_IRUnsignedM1DIter samplesItr (st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
					for ( piter = pins.Begin(); !piter.End(); piter++ )
					{
						unsigned int maxSamples = QTMP_MAX_SAMPLES;

						if ((*piter).GetHardwareType() != HWTypeQTMP)
							maxSamples = 1;
						if (*samplesItr > maxSamples || *samplesItr < 1)
						{
							UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
									"Invalid Samples value.",
									*piter,
									"Value", UnsignedS(*samplesItr),
									"Min constraint",   UnsignedS(1),
									"Max constraint",   UnsignedS(maxSamples),
									__FILE__, __LINE__);
							return false;
						}
					}
        		if (!propMgr->ValidateProperty (TMU_PR_SAMPLES, pins, st.Samples))
        			return false;
        	}
        	return true;
		}
	case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
	case UTL_TMU_MEASURE_FALLTIME_TASK:
		{
				if (st.Samples.Valid())
        	{
					utl_IRUnsignedM1DIter samplesItr (st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
					for ( piter = pins.Begin(); !piter.End(); piter++ )
					{
						unsigned int maxSamples = QTMP_MAX_SAMPLES;

						if ((*piter).GetHardwareType() != HWTypeQTMP)
							maxSamples = 1;

						if (*samplesItr > maxSamples || *samplesItr < 1)
						{
							UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
									"Invalid Samples value.",
									*piter,
									"Value", UnsignedS(*samplesItr),
									"Min constraint",   UnsignedS(1),
									"Max constraint",   UnsignedS(maxSamples),
									__FILE__, __LINE__);
							return false;
						}
					}
        		if (!propMgr->ValidateProperty (TMU_PR_SAMPLES, pins, st.Samples))
        			return false;
        	}
        	return true;

		}
	case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
	case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
        {
        	if (!propMgr->ValidateProperty (TMU_PR_START_EDGE, pins, TMUEdgeTypeM1D( pins.GetNumPins(), TMUEdgeTypeM( st.StartEdge ))) ||
        			!propMgr->ValidateProperty (TMU_PR_START_COMPARATOR, pins, TMUComparatorM1D( pins.GetNumPins(), TMUComparatorM(st.StartComparator ))) ||
        			!propMgr->ValidateProperty (TMU_PR_STOP_COMPARATOR, pins, TMUComparatorM1D( pins.GetNumPins(), TMUComparatorM(st.StopComparator ))))
        		return false;
        	if (st.Samples.Valid())
        	{
        		utl_IRUnsignedM1DIter samplesItr (st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
				for ( piter = pins.Begin(); !piter.End(); piter++ )
				{
					unsigned int maxSamples = QTMP_MAX_SAMPLES;

					if ((*piter).GetHardwareType() != HWTypeQTMP)
						maxSamples = 1;

					if (*samplesItr > maxSamples || *samplesItr < 1)
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
								"Invalid Samples value.",
								*piter,
								"Value", UnsignedS(*samplesItr),
								"Min constraint",   UnsignedS(1),
								"Max constraint",   UnsignedS(maxSamples),
								__FILE__, __LINE__);
						return false;
					}
				}
        		if (!propMgr->ValidateProperty (TMU_PR_SAMPLES, pins, st.Samples))
        			return false;
        	}
        	return true;
        }
	case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
	case UTL_TMU_MEASURE_DELAY_TASK:
		 {
			PinML refPinsPinML = st.RefPins;
			utl_IPinML refpins = UTL_GetInternalPinML(refPinsPinML);
            refpins.SetFilter(HW_Types);
        	utl_IPinMLIter refpiter;
            if (!pins.Valid())
        	{
        		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        				"Measure Delay: Invalid Measure Pin",
        				NO_SITES, UTL_VOID,
        				__FILE__, __LINE__);
        		return false;
        	}
            if (!refpins.Valid())
        	{
        		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
        				"Measure Delay: Invalid Reference Pins",
        				NO_SITES, UTL_VOID,
        				__FILE__, __LINE__);
        		return false;
        	}

            for ( piter = pins.Begin(),  refpiter = refpins.Begin(); !piter.End() && !refpiter.End(); piter++, refpiter++)
            {
            	UINT channel	= mapToQtmpBoardChannel(piter);
            	UINT slot		= (*piter).GetBoardSlot();

            	UINT associatedRefChannel = (channel % 2) ? (channel + 1) : (channel - 1);

            	UINT refChannel	= mapToQtmpBoardChannel(refpiter);
            	UINT refSlot	= (*refpiter).GetBoardSlot();

            	if ((slot != refSlot) || (refChannel != associatedRefChannel))
            	{
            		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
            				"Measure Delay: Invalid Reference Pin",
            				NO_SITES, UTL_VOID,
            				__FILE__, __LINE__);
            		return false;
            	}
            }
            if (!piter.End() || !refpiter.End())
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Measure Delay: Reference Pins count is not equal to Measure Pins count)",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
				return false;
			}

             if (!propMgr->ValidateProperty (TMU_PR_START_EDGE, refpins,
                                        TMUEdgeTypeM1D (numpins, UTL::TMU_EDGE_TYPE(st.StartEdge))))
                return false;

            if (!propMgr->ValidateProperty (TMU_PR_START_COMPARATOR, refpins,
                                       TMUComparatorM1D (numpins, UTL::TMU_COMPARATOR(st.StartComparator))))
                return false;

            if (!propMgr->ValidateProperty (TMU_PR_STOP_EDGE, pins,
                                       TMUEdgeTypeM1D (numpins, UTL::TMU_EDGE_TYPE(st.StopEdge))))
                return false;

            if (!propMgr->ValidateProperty (TMU_PR_STOP_COMPARATOR, pins,
                                       TMUComparatorM1D (numpins, UTL::TMU_COMPARATOR(st.StopComparator))))
                return false;

            if (st.Samples.Valid())
                {
					utl_IRUnsignedM1DIter samplesItr (st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
					for ( piter = pins.Begin(); !piter.End(); piter++ )
					{
						unsigned int maxSamples = QTMP_MAX_SAMPLES;

						if ((*piter).GetHardwareType() != HWTypeQTMP)
							maxSamples = 1;

						if (*samplesItr > maxSamples || *samplesItr < 1)
						{
							UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
									"Invalid Samples value.",
									*piter,
									"Value", UnsignedS(*samplesItr),
									"Min constraint",   UnsignedS(1),
									"Max constraint",   UnsignedS(maxSamples),
									__FILE__, __LINE__);
							return false;
						}
					}
                if (!propMgr->ValidateProperty (TMU_PR_SAMPLES, pins, st.Samples))
                        			return false;
                }
            return true;
            }
	case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:
	case UTL_TMU_MEASURE_DIGITIZE_TASK:
	{
		utl_IRFloatM1DIter expFreqItr (st.ExpectedFreq , piter);
		for ( piter = pins.Begin(); !piter.End(); piter++ )
		{
			if ((*piter).GetHardwareType() != HWTypeQTMP)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"Measure Digitize not supported by QTMU)",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
				return false;
			}
		}
		if (st.Mode.Valid())
		{
            TMUDigitizeModeM1D digModeM1D(numpins, UTL::TMU_DIGITIZE_MODE(st.Mode));
            if (!propMgr->ValidateProperty (TMU_PR_DIGITIZE_MODE, pins, digModeM1D))
                return false;
		}
	}
	case UTL_TMU_MEASURE_PERIOD_TASK:
	case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
	case UTL_TMU_MEASURE_FREQUENCY_TASK:
	case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
	case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
	case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:
	{
		utl_IRFloatM1DIter expFreqItr (st.ExpectedFreq , piter);
		for ( piter = pins.Begin(); !piter.End(); piter++ )
		{
			if ( (*piter).GetHardwareType() == HWTypeQTMP && *expFreqItr > QTMP_MAX_EXP_FREQ_QTMU )
			{
				UINT channel	= mapToQtmpBoardChannel(piter);
				// Allow mux mode only on odd-numbered *QTMU* channels (i.e. internal channels 1,2,5,6,9,10, etc)
				UINT chan_mod = channel % 4;
				if ( (chan_mod == 0) || (chan_mod == 3) )
				{
					const char *taskNames[] = {"TMU_MEASURE_DIGITIZE_TASK",
							"TMU_MEASURE_PERIOD_TASK",
							"TMU_MEASURE_FREQUENCY_TASK",
							"TMU_MEASURE_DUTYCYCLE_TASK"};
					const char *task = NULL;
					switch (st.Task)
					{
					case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:
					case UTL_TMU_MEASURE_DIGITIZE_TASK:        {task = taskNames[0]; break;}
					case UTL_TMU_MEASURE_PERIOD_TASK:
					case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:   {task = taskNames[1];break;}
					case UTL_TMU_MEASURE_FREQUENCY_TASK:
					case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:{task = taskNames[2];break;}
					case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
					case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:{task = taskNames[3];break;}
					default: break;
					}
					UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
							"Mux mode allowed only on odd-numbered *QTMU* channels(i.e. 1,3,5,7, etc)",
							*piter,
							"Task", StringS(task),
							__FILE__, __LINE__);
					return false;
				}
			}
			double maxFrequency = (*piter).GetHardwareType() == HWTypeQTMP ? QTMP_MAX_EXP_FREQ_QTMP : QTMP_MAX_EXP_FREQ_QTMU;
			if (*expFreqItr > maxFrequency || *expFreqItr < 0.0)
			{
				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Invalid Expected Frequency value.",
						*piter,
						"Value", FloatS(*expFreqItr),
						"Min constraint",   FloatS(0),
						"Max constraint",   FloatS(maxFrequency),
						__FILE__, __LINE__);
				return false;
			}
		}

		if (st.Samples.Valid())
		{
			utl_IRUnsignedM1DIter samplesItr (st.Samples.Valid() ? st.Samples : UnsignedM1D(numpins, 1), piter);
			for ( piter = pins.Begin(); !piter.End(); piter++ )
			{
				unsigned int maxSamples = QTMP_MAX_PERIODS;
				if (st.Task == UTL_TMU_MEASURE_DUTYCYCLE_TASK || st.Task == UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK)
				{
					if ((*piter).GetHardwareType() == HWTypeQTMP)
						maxSamples = QTMP_MAX_PERIODS_DUTY_CYCLE_QTMP;
					else
						maxSamples = QTMP_MAX_PERIODS_DUTY_CYCLE_QTMU;
				}
				else if (st.Task == UTL_TMU_MEASURE_DIGITIZE_TASK || st.Task == UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK)
				{
					maxSamples = QTMP_MAX_DIGITIZE_EVENTS;
				}

				if (*samplesItr > maxSamples || *samplesItr < 1)
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
							"Invalid Samples value.",
							*piter,
							"Value", IntS(*samplesItr),
							"Min constraint",   UnsignedS(1),
							"Max constraint",   UnsignedS(maxSamples),
							__FILE__, __LINE__);
					return false;
				}
			}
		}
		if (st.StartEdge.Valid())
		{
			TMUEdgeTypeM1D edgeM1D(numpins, UTL::TMU_EDGE_TYPE(st.StartEdge));
			if (!propMgr->ValidateProperty (TMU_PR_START_EDGE, pins, edgeM1D))
				return false;
		}
		break;
	}
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Set Measure)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}
	return true;
}

#if 0
bool QTMP_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_TMU_MEASURE_STRUCT& st =(const UTL_TMU_MEASURE_STRUCT&) value;

	switch (st.Task)
	{
	case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
	case UTL_TMU_MEASURE_RISETIME_TASK:
	case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
	case UTL_TMU_MEASURE_FALLTIME_TASK:
		{
			if (st.Samples.Valid())
			{
				unsigned int maxSamples = QTMP_MAX_SAMPLES;

				if (hw_type != HWTypeQTMP)
					maxSamples = 1;

				if (st.Samples[pin_index] > maxSamples)
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
											"Invalid Expected Frequency value.",
											hw_type,
											"Value", UnsignedM(st.Samples[pin_index]),
											"Min constraint",   UnsignedM(1),
											"Max constraint",   UnsignedM(maxSamples),
											__FILE__, __LINE__);
					return false;
				}

            	if (!QtmpPRSamples->Validate(hw_type, st.Samples[pin_index]))
            		return false;
			}
            	return true;
		}
	case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
	case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
		if (!QtmpPRStartEdge->Validate(hw_type, st.StartEdge))
                return false;
            if (!QtmpPRStartComparator->Validate(hw_type, st.StartComparator))
                return false;
            if (!QtmpPRStopComparator->Validate(hw_type, st.StopComparator))
                return false;
            if (st.Samples.Valid())
                {
					unsigned int maxSamples = QTMP_MAX_SAMPLES;

					if (hw_type != HWTypeQTMP)
						maxSamples = 1;

					if (st.Samples[pin_index] > maxSamples)
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
												"Invalid Expected Frequency value.",
												hw_type,
												"Value", UnsignedM(st.Samples[pin_index]),
												"Min constraint",   UnsignedM(1),
												"Max constraint",   UnsignedM(maxSamples),
												__FILE__, __LINE__);
						return false;
					}
					if (!QtmpPRSamples->Validate(hw_type, st.Samples[pin_index]))
						return false;
                }
            return true;
	case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
	case UTL_TMU_MEASURE_DELAY_TASK:
		{
			if (!QtmpPRStartEdge->Validate(hw_type, st.StartEdge))
                return false;
            if (!QtmpPRStartComparator->Validate(hw_type, st.StartComparator))
                return false;
            if (!QtmpPRStopEdge->Validate(hw_type, st.StopEdge))
                return false;
            if (!QtmpPRStopComparator->Validate(hw_type, st.StopComparator))
                return false;
            if (st.Samples.Valid())
                {
					unsigned int maxSamples = QTMP_MAX_SAMPLES;

					if (hw_type != HWTypeQTMP)
						maxSamples = 1;

					if (st.Samples[pin_index] > maxSamples)
					{
						UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
												"Invalid Expected Frequency value.",
												hw_type,
												"Value", UnsignedM(st.Samples[pin_index]),
												"Min constraint",   UnsignedM(1),
												"Max constraint",   UnsignedM(maxSamples),
												__FILE__, __LINE__);
						return false;
					}
					if (!QtmpPRSamples->Validate(hw_type, st.Samples[pin_index]))
						return false;
                }
            return true;
		}
	case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:
	case UTL_TMU_MEASURE_DIGITIZE_TASK:
	{
		if (hw_type != HWTypeQTMP)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
					"API TMU.MeasureDigitize not supported by QTMU)",
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
		}
		if (st.Mode.Valid())
		{
            if (!QtmpPRDigitizeMode->Validate(hw_type, st.Mode))
                return false;
		}
	}
	case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
	case UTL_TMU_MEASURE_PERIOD_TASK:
	case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
	case UTL_TMU_MEASURE_FREQUENCY_TASK:
	case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:
	case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
	{
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
		{
			double maxFrequency = hw_type == HWTypeQTMP ? QTMP_MAX_EXP_FREQ_QTMP : QTMP_MAX_EXP_FREQ_QTMU;
			if ( st.ExpectedFreq[*siter][pin_index] > maxFrequency || st.ExpectedFreq[*siter][pin_index] < 0.0)
			{
				UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
						"Invalid Expected Frequency value.",
						hw_type,
						"Value", FloatS(st.ExpectedFreq[*siter][pin_index]),
						"Min constraint",   FloatS(0),
						"Max constraint",   FloatS(maxFrequency),
						__FILE__, __LINE__);
				return false;
			}
		}
		if (st.Samples.Valid())
		{
			for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
			{
				unsigned int maxSamples = QTMP_MAX_PERIODS;
				if (st.Task == UTL_TMU_MEASURE_DUTYCYCLE_TASK || st.Task == UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK)
				{
					if (hw_type == HWTypeQTMP)
						maxSamples = QTMP_MAX_PERIODS_DUTY_CYCLE_QTMP;
					else
						maxSamples = QTMP_MAX_PERIODS_DUTY_CYCLE_QTMU;
				}
				else if (st.Task == UTL_TMU_MEASURE_DIGITIZE_TASK || st.Task == UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK)
				{
					maxSamples = QTMP_MAX_DIGITIZE_EVENTS;
				}
				if ( st.Samples[*siter][pin_index] > maxSamples )
				{
					UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
							"Invalid Samples value.",
							hw_type,
							"Value", UnsignedS(st.Samples[*siter][pin_index]),
							"Min constraint",   UnsignedS(0),
							"Max constraint",   UnsignedS(maxSamples),
							__FILE__, __LINE__);
					return false;
				}
			}
		}
		if (st.StartEdge.Valid())
		{
			if (!QtmpPRStartEdge->Validate(hw_type, st.StartEdge))
				return false;
		}
		break;
	}
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Set Measure)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}

	return true;
}
#endif

void QTMP_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	const UTL_TMU_MEASURE_STRUCT& st = (const UTL_TMU_MEASURE_STRUCT&) value;
	int numpins = pins.GetNumPins();
	UnsignedM1D tmpSamples(numpins, 1);
	utl_IPinMLIter      piter;
	switch (st.Task)
	{
	case UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK:
	case UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK:
	case UTL_TMU_MEASURE_RISETIME_TASK:
	case UTL_TMU_MEASURE_FALLTIME_TASK:
		MeasureRiseFallTimeSetup(pins, st);
	    break;
	case UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK:
	case UTL_TMU_MEASURE_PULSEWIDTH_TASK:
		MeasurePulseWithSetup(pins, st);
		break;
	case UTL_TMU_MEASURE_DELAY_TASK:
	case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK:
		 MeasureDelaySetup (pins, st);
		 break;
	case UTL_TMU_MEASURE_FREQUENCY_TASK:
	case UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK:
		MeasureFrequencySetup(pins, st);
		break;
	case UTL_TMU_MEASURE_PERIOD_TASK:
	case UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK:
		MeasurePeriodSetup(pins, st);
		break;
	case UTL_TMU_MEASURE_DUTYCYCLE_TASK:
	case UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK:
		MeasureDutyCycleSetup(pins, st);
		break;
	case UTL_TMU_MEASURE_DIGITIZE_TASK:
	case UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK:
		MeasureDigitizeSetup(pins, st);
		break;
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported API (TMU.Set Measure)",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
	LatestMeasPins = pins;
}

class QTMP_PR_START: public UTL_PROPERTY_INT_PINML
{
public:
	QTMP_PR_START ()
            : UTL_PROPERTY_INT_PINML(
            		TMU_PR_START,
            		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE))
            		{}
    void Write (const utl_IPinML& pins, const int& value);
    bool CheckTmuParallelMeasOK (const utl_IPinML& pins);
    bool isSubsetOfMeasPins(const utl_IPinML& pins, const utl_IPinML& measpins);

};

bool QTMP_PR_START::CheckTmuParallelMeasOK (const utl_IPinML& pins)
{
	std::map<int, int> channelsInUse;
	utl_IPinMLIter piter;
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		UINT slot    = (*piter).GetBoardSlot();
		UINT channel = mapToQtmpBoardChannel(piter);
		int qtmpChan = 1 << ((channel -1) / 2);
		std::map<int, int>::iterator pChan = channelsInUse.find(slot);
		if (pChan == channelsInUse.end())
		{
			channelsInUse.insert(std::make_pair(slot, qtmpChan));
		}
		else
		{
			if (pChan->second & qtmpChan)
				return false;
			else
				pChan->second |= qtmpChan;
		}
	}
	return true;
}

bool setArmMode(int instance, UINT slot, UINT channel, TMU_MEASURE_TYPE measureType)
{
	QtmuArmParameters Arm;
	TMU_TRIGGER_TYPE triggerType = QtmpPRTriggerType->GetCache(instance);
	eQtmuEdge triggerEdge = (QtmpPRTriggerEdge->GetCache(instance) == TMU_RISING_EDGE) ? RisingEdge : FallingEdge;
	if (triggerType == TMU_TRIGGER_IMMEDIATE)
	{
		Arm.ArmingMode = ArmImmediate;
	}
	else if (triggerType == TMU_TRIGGER_ON_PIN)
	{
		UINT trigChannel = QtmpPRTriggerChannel->GetCache(instance);
		if (trigChannel == channel)
		{
			if (trigChannel % 2) //if the channel number is odd, then channel is on the start path
				Arm.ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStart;
			else
				Arm.ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
			Arm.ArmingMode = ArmSelf;
		}
		else
		{
			if (channel % 2)
			{
				// If the channel number is odd, then channel is on the start path
				// In this case, we can then only arm through the stop or trigger path

				// Find the stop channel associated with this start path
				UINT associatedStopChannel = channel + 1;
				if (trigChannel == associatedStopChannel)
					Arm.ArmingMode = ArmStopPath;
				else
				{
					// Check if the arm channel is the trigger input associated with
					UINT associatedTriggerChannel = ((channel + 1) / 2) + UTL_QTMP_MAX_INPUT_CHANNELS_PER_BOARD;
					if (trigChannel == associatedTriggerChannel)
						Arm.ArmingMode = ArmTriggerPath;
					else
					{
						// The user is trying to use an arm input that is not
						// supported by the hardware
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
								"Unsupported arm input",
								NO_SITES, UTL_VOID, __FILE__, __LINE__);
						return false;
					}
				}
			}
			else
			{
				// If the channel number is even, then channel is on the stop path
				// In this case, we can then only arm through the start or trigger path

				// Find the start channel associated with this stop path
				UINT associatedStartChannel = channel - 1;
				if (trigChannel == associatedStartChannel)
					Arm.ArmingMode = ArmStartPath;
				else
				{
					// Check if the arm channel is the trigger input associated with
					// this stop path
					UINT associatedTriggerChannel = (channel / 2) + UTL_QTMP_MAX_INPUT_CHANNELS_PER_BOARD;
					if (trigChannel == associatedTriggerChannel)
						Arm.ArmingMode = ArmTriggerPath;
					else
					{
						// The user is trying to use an arm input that is not
						// supported by the hardware
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
								"Unsupported arm input",
								NO_SITES, UTL_VOID, __FILE__, __LINE__);
						return false;
					}
				}
			}
		}

		// Store arming mode parameters depending on the arming mode selected
		switch (Arm.ArmingMode)
		{
		case ArmStartPath:
		case ArmStopPath:
			Arm.ArmingParameters.ArmStartParameters.ArmingEdge = triggerEdge;
			break;

		case ArmSelf:
			Arm.ArmingParameters.ArmSelfParameters.ArmingEdge = triggerEdge;
			break;

		case ArmTriggerPath:
			Arm.ArmingParameters.ArmTriggerParameters.TriggerChannel = trigChannel;
			Arm.ArmingParameters.ArmTriggerParameters.ArmingEdge = triggerEdge;
			break;

		default:
			break;
		}
	}
	else // triggerType == TMU_TRIGGER_ON_SYNCREF
	{
		Arm.ArmingMode = ArmSyncBus;
		Arm.ArmingParameters.ArmSyncBusParameters.SyncBusLine = QtmpPRTriggerSyncLine->GetCache(instance) + 1;
		Arm.ArmingParameters.ArmSyncBusParameters.ArmingEdge = triggerEdge;
	}
	Arm.TimeDelay = QtmpPRTriggerTimeDelay->GetCache(instance);
	Arm.EventDelay = (measureType == TMU_MEASURE_DIGITIZED) ? QtmpPRTriggerEventDelay->GetCache(instance) : 0;

	qtmu->SetArmMode(slot, channel, &Arm);

	return true;
}

bool QTMP_PR_START::isSubsetOfMeasPins(const utl_IPinML& pins, const utl_IPinML& measpins)
{
	if (pins == measpins)
		return true;

	utl_IPinMLIter piter;
	utl_IPinMLIter pMiter;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	bool found = false;
    	for (pMiter = measpins.Begin(); !pMiter.End(); pMiter++)
    	{
    		if (qtmpIndexer->GetPinInstance( *piter ) == qtmpIndexer->GetPinInstance( *pMiter ))
    		{
    			found = true;
    			break;
    		}
    	}
    	if (!found)
    		return false;
    }

	return true;
}

void QTMP_PR_START::Write (const utl_IPinML& pins, const int& value)
{
	utl_IPinMLIter piter = pins.Begin();
	int instance = qtmpIndexer->GetPinInstance( *piter );


	TMU_MEASURE_TYPE measureType = QtmpPRMeasureType->GetCache(instance);
	TMU_TRIGGER_TYPE triggerType = QtmpPRTriggerType->GetCache(instance);
	if (triggerType != TMU_TRIGGER_ON_SYNCREF)
	{
		if (!LatestTriggerPins.ValidGroup())
		{
    		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
    				"Invalid trigger pins",
    				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    		return;
		}
		if (!isSubsetOfMeasPins(pins, LatestMeasPinsAssociatedWithTrigPins))
		{
    		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
    				"Measure pins in TMU.Start() differ from measure pins set in TMU.SetTrigger()",
    				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    		return;
		}
	}

    // Save the type of start
    SaveStartType = (UTL::UTL_TMU_START_TYPE)value;

    if (SaveStartType == UTL_TMU_START_USER)
	{
    	if (!isSubsetOfMeasPins(pins, LatestMeasPins))
    	{
    		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
    				"Measure pins in TMU.Start() differ from measure pins set in TMU.Set...Measure()",
    				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    		return;
    	}
    	if (!CheckTmuParallelMeasOK(pins))
    	{
    		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
    				"Invalid measure pins combination",
    				NO_SITES, UTL_VOID, __FILE__, __LINE__);
    		return;
    	}
	}
    else
    	return;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		instance = qtmpIndexer->GetPinInstance( *piter );
		UINT channel = mapToQtmpBoardChannel(piter);
		UINT slot    = (*piter).GetBoardSlot();

		if (!setArmMode(instance, slot, channel, measureType))
			return;

		qtmu->Start(slot, channel);
	}
}

void QTMP_PR_TIMEOUT_BOOL::Read (const utl_IPinML& pins, BoolM1D& value)
{
	utl_IPinMLIter piter;
	utl_IRWBoolM1DIter viter (value, piter);
	double userTimeout = QtmpPRTimeout->GetCache();

	if (UTL_PROPERTY_MANAGER::GetSimulation() || (SaveStartType == UTL_TMU_START_MEASURE))
//	if (UTL_PROPERTY_MANAGER::GetSimulation())
	{
	    for (piter = pins.Begin(); !piter.End(); piter++)
	        *viter = false;
	    return;
	}
    struct 	timeval startTime;
    struct 	timeval currTime;
	double	lapseTime = 0.0;
    gettimeofday(&startTime, NULL);

    // Loop until either all measurements are completed or
    // when the timeout occurs
    bool time_is_out = false;
    // Initialize the array to true;
    for (piter = pins.Begin(); !piter.End(); piter++)
	{
        *viter = true;
	}

   	bool 	all_done = false;
   	bool 	done;
   	int 	error_code;
    while ( all_done == false )
    {
    	// Loop for every site
		all_done = true;
    	for (piter = pins.Begin(); !piter.End(); piter++)
    	{
    		int instance = (*piter).GetInstance();
    		UINT channel = (*piter).GetBoardChannel();
    		UINT slot    = (*piter).GetBoardSlot();

    		// Check if the measurement has completed and then check the timeout
    		// If the measurement was not completed, check again
    		if (*viter) 
			{
    			if (qtmu->MeasurementStatus(slot, channel, &done, &error_code) != STISTATUS_OK) 
				{
    				UTL_ReportError(UTL_ERR_GENERIC_WARNING,
    						"Qtmp status retrieval error",
    						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    				return;
    			}

    			if (done)
				{	
    				*viter = false;
				}
				else
				{
					all_done = false;
				}
    		}
    	}
    	gettimeofday(&currTime, NULL);
		lapseTime = (currTime.tv_sec - startTime.tv_sec) + ((currTime.tv_usec - startTime.tv_usec) * 1.0e-6);

    	if (all_done) 	// All measurements are done, get out of here!
		{
    		break;
    	}
		if ( lapseTime > userTimeout )
		{
			break;
		}

    }
}

void GetParallelMeasurePins(const utl_IPinML& pins, std::vector<int> &MeasPinVector1, std::vector<int> &MeasPinVector2)
{
	utl_IPinMLIter piter;

    std::map<int, int> channelsInUse;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int instance   = qtmpIndexer->GetPinInstance( *piter );
		int channel    = mapToQtmpBoardChannel(piter);
		int slot       = (*piter).GetBoardSlot();

		int qtmpChan = 1 << ((channel -1) / 2);
		std::map<int, int>::iterator pChan = channelsInUse.find(slot);
		if (pChan == channelsInUse.end())
		{
			channelsInUse.insert(std::make_pair(slot, qtmpChan));
			MeasPinVector1.push_back(instance);
		}
		else
		{
			if (pChan->second & qtmpChan)
				MeasPinVector2.push_back(instance);
			else
			{
				MeasPinVector1.push_back(instance);
				pChan->second |= qtmpChan;
			}
		}
	}
}

void StartMeasure (const utl_IPinML& pins, std::vector<int> &MeasPinVector)
{
	utl_IPinMLIter piter = pins.Begin();

	int instance = qtmpIndexer->GetPinInstance( *piter );

	TMU_MEASURE_TYPE measureType = QtmpPRMeasureType->GetCache(instance);

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		instance = qtmpIndexer->GetPinInstance( *piter );
		if (find(MeasPinVector.begin(), MeasPinVector.end(), instance) != MeasPinVector.end())
		{
			UINT channel = mapToQtmpBoardChannel(piter);
			UINT slot    = (*piter).GetBoardSlot();

			if (!setArmMode(instance, slot, channel, measureType))
				return;

			qtmu->Start(slot, channel);
		}
	}
}

bool IsTimeout (const utl_IPinML& pins, std::vector<int> &MeasPinVector)
{
	BoolM1D value(pins.GetNumPins());
	utl_IPinMLIter piter;
	utl_IRWBoolM1DIter viter (value, piter);
	double user_timeout = QtmpPRTimeout->GetCache();
    unsigned int user_timeout_secs  = 0;
    struct timeval current_time;
    struct timeval timeout_time;
    struct timeval user_timeval;
    struct timezone tz;

    user_timeval.tv_sec  = int(user_timeout);
    user_timeval.tv_usec = int((user_timeout - user_timeout_secs)*1.0E6);
    gettimeofday(&current_time, &tz);

    timeout_time.tv_sec = current_time.tv_sec + user_timeval.tv_sec;
    timeout_time.tv_usec = current_time.tv_usec + user_timeval.tv_usec;
    if (timeout_time.tv_usec >= 1000000)
    {
      timeout_time.tv_sec++;
      timeout_time.tv_usec -= 1000000;
    }

    // Loop until either all measurements are completed or
    // when the timeout occurs
    bool time_is_out = false;
    // Initialize the array to true;
    for (piter = pins.Begin(); !piter.End(); piter++)
        *viter = true;

    while (!time_is_out)
    {
    	bool all_done = true;
    	// Loop for every site
    	for (piter = pins.Begin(); !piter.End(); piter++)
    	{
    		int instance = qtmpIndexer->GetPinInstance( *piter );
    		if (find(MeasPinVector.begin(), MeasPinVector.end(), instance) != MeasPinVector.end())
    		{
    			UINT channel = mapToQtmpBoardChannel(piter);
    			UINT slot    = (*piter).GetBoardSlot();
    			//      for (i = 0; i < cnt; i++) {
    			// check if we are  past the timeout time
    			gettimeofday(&current_time, &tz);
    			if ( timercmp(&current_time, &timeout_time, >) )
    			{
    				//    			QtmuDebugMessage("Timeout occurred");
    				time_is_out = true;
    			}
    			// Check if the measurement has completed even though
    			// the timeout has already occurred
    			// (we have to do that because our task might be preempted by the operating system.
    			// If the task is preempted long enough the timeout expires but the measurement
    			// may complete as well. So the "right" way to detect a timeout is when *both*
    			// the timeout expires *and* the measurement is not finished)

    			// If the measurement is not completed yet, check again
    			if (*viter) {
    				bool done;
    				int error_code;
    				if (qtmu->MeasurementStatus(slot, channel, &done, &error_code) != STISTATUS_OK) {
    					UTL_ReportError(UTL_ERR_GENERIC_WARNING,
    							"Qtmp status retrieval error",
    							NO_SITES, UTL_VOID, __FILE__, __LINE__);
    					return true;
    				}

    				if (done)
    					*viter = false;
    				// Keep track whether  all measurements for all sites are completed or not
    				if (all_done && (!done))
    					all_done = false;
    			}
    		}
    		else
    		{
				*viter = false;
    		}
    	}

    	if (all_done) {
    		// All measurements are done, get out of here!
    		return false;
    	}
    }
    return true;
}

void ReadMeasureSamples(const utl_IPinML& pins, FloatM2D& invalue, std::vector<int> &MeasPinVector)
{
	utl_IPinMLIter piter;
	unsigned int num_measurements;
	unsigned int *event_count = NULL;
	double *measurement = NULL;

	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (piter = pins.Begin(*siter); !piter.End(); piter++)
		{
			int instance = qtmpIndexer->GetPinInstance( *piter );
			if (find(MeasPinVector.begin(), MeasPinVector.end(), instance) != MeasPinVector.end())
			{
				UINT channel = mapToQtmpBoardChannel(piter);
				UINT slot    = (*piter).GetBoardSlot();
				int pinIdx   = (*piter).GetPinIndex();

				qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measurement);
				if (invalue.GetSize(1) < num_measurements)
				{
					invalue.Resize(pins.GetNumPins(), num_measurements, 0.0); // TODO: pad with invalid value instead of zeroes
				}
				double min = std::numeric_limits<double>::max();
				double max = std::numeric_limits<double>::max() * (-1.0);
				double avg = 0.0;
				double stdev = 0.0;
				for (int i = 0; i < num_measurements; i++)
				{
					invalue[*siter][pinIdx][i] = measurement[i];
					if (min > measurement[i])
						min = measurement[i];
					if (max < measurement[i])
						max = measurement[i];
					avg += measurement[i];
				}
				avg /= num_measurements;
				for (int i = 0; i < num_measurements; i++)
				{
					stdev += pow((measurement[i] - avg),2);
				}
				stdev = sqrt(stdev / num_measurements);
				QtmpPRReadMin->SetCache(instance, min);
				QtmpPRReadMax->SetCache(instance, max);
				QtmpPRReadStddev->SetCache(instance, stdev);
				if (QtmpPRMeasureType->GetCache(instance) == TMU_MEASURE_DIGITIZED)
				{
					QtmpPRReadEventCount->SetCache(instance, *event_count);
				}
				delete[] event_count; event_count = NULL;
				delete[] measurement; measurement = NULL;
			}
		}
	}
}

void QTMP_PR_READ_SAMPLES::Read (const utl_IPinML& pins, FloatM2D& invalue)
{
	utl_IPinMLIter piter;
	unsigned int num_measurements;
	unsigned int *event_count = NULL;
	double *measurement = NULL;

	if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
	{
	    if (SaveStartType == UTL_TMU_START_MEASURE)
	    {
	    	std::vector<int> MeasPinVector1, MeasPinVector2;
	    	GetParallelMeasurePins(pins, MeasPinVector1, MeasPinVector2);
	    	StartMeasure (pins, MeasPinVector1);
	    	if (!IsTimeout (pins, MeasPinVector1))
	    		ReadMeasureSamples(pins, invalue, MeasPinVector1);
	        if (!MeasPinVector2.empty())
	        {
		    	StartMeasure (pins, MeasPinVector2);
		    	if (!IsTimeout (pins, MeasPinVector2))
		    		ReadMeasureSamples(pins, invalue, MeasPinVector2);
	        }
	    }
	    else
	    {
	    	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	    	{
	    		for (piter = pins.Begin(*siter); !piter.End(); piter++)
	    		{
	    			int instance = qtmpIndexer->GetPinInstance( *piter );
	    			UINT channel = mapToQtmpBoardChannel(piter);
	    			UINT slot    = (*piter).GetBoardSlot();
	    			int pinIdx   = (*piter).GetPinIndex();

	    			qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measurement);
	    			if (invalue.GetSize(1) < num_measurements)
	    			{
	    				invalue.Resize(pins.GetNumPins(), num_measurements, 0.0); // TODO: pad with invalid value instead of zeroes
	    			}
	    			double min = std::numeric_limits<double>::max();
	    			double max = std::numeric_limits<double>::max() * (-1.0);
	    			double avg = 0.0;
	    			double stdev = 0.0;
	    			for (int i = 0; i < num_measurements; i++)
	    			{
	    				invalue[*siter][pinIdx][i] = measurement[i];
	    				if (min > measurement[i])
	    					min = measurement[i];
	    				if (max < measurement[i])
	    					max = measurement[i];
	    				avg += measurement[i];
	    			}
	    			avg /= num_measurements;
	    			for (int i = 0; i < num_measurements; i++)
	    			{
	    				stdev += pow((measurement[i] - avg),2);
	    			}
	    			stdev = sqrt(stdev / num_measurements);
	    			QtmpPRReadMin->SetCache(instance, min);
	    			QtmpPRReadMax->SetCache(instance, max);
	    			QtmpPRReadStddev->SetCache(instance, stdev);
	    			if (QtmpPRMeasureType->GetCache(instance) == TMU_MEASURE_DIGITIZED)
	    			{
	    				QtmpPRReadEventCount->SetCache(instance, *event_count);
	    			}
	    			delete[] event_count; event_count = NULL;
	    			delete[] measurement; measurement = NULL;
	    		}
	    	}
	    }
	}
	else
	{
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (piter = pins.Begin(*siter); !piter.End(); piter++)
			{
				int instance = qtmpIndexer->GetPinInstance( *piter );
				int pinIdx   = (*piter).GetPinIndex();
				num_measurements = QtmpPRSamples->GetCache(instance);
				if (invalue.GetSize(1) < num_measurements)
				{
					invalue.Resize(pins.GetNumPins(), num_measurements, 0.0); // TODO: pad with invalid value instead of zeroes
				}
				for (int i = 0; i < num_measurements; i++)
				{
					invalue[*siter][pinIdx][i] = 0.0;
				}
				QtmpPRReadMin->SetCache(instance, 0.0);
				QtmpPRReadMax->SetCache(instance, 0.0);
				QtmpPRReadStddev->SetCache(instance, 0.0);
				QtmpPRReadEventCount->SetCache(instance, 0);
			}
		}
	}
}

void ReadMeasureAverage(const utl_IPinML& pins, FloatM1D& invalue, std::vector<int> &MeasPinVector)
{
	utl_IPinMLIter piter;
	utl_IRWFloatM1DIter   invalueItr(invalue, piter);
	unsigned int num_measurements;
	unsigned int *event_count = NULL;
	double *measurement = NULL;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int instance = qtmpIndexer->GetPinInstance( *piter );
		if (find(MeasPinVector.begin(), MeasPinVector.end(), instance) != MeasPinVector.end())
		{
			UINT channel = mapToQtmpBoardChannel(piter);
			UINT slot    = (*piter).GetBoardSlot();

			qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measurement);
			if (QtmpPRMeasureType->GetCache(instance) == TMU_MEASURE_DIGITIZED)
			{
				*invalueItr = measurement[num_measurements-1]; // take last event only
			}
			else
			{
				double min = std::numeric_limits<double>::max();
				double max = std::numeric_limits<double>::max() * (-1.0);
				double avg = 0.0;
				double stdev = 0.0;
				for (int i = 0; i < num_measurements; i++)
				{
					if (min > measurement[i])
						min = measurement[i];
					if (max < measurement[i])
						max = measurement[i];
					avg += measurement[i];
				}
				avg /= num_measurements;
				*invalueItr = avg;
				for (int i = 0; i < num_measurements; i++)
				{
					stdev += pow((measurement[i] - avg),2);
				}
				stdev = sqrt(stdev / num_measurements);
				QtmpPRReadMin->SetCache(instance, min);
				QtmpPRReadMax->SetCache(instance, max);
				QtmpPRReadStddev->SetCache(instance, stdev);
			}
			delete[] event_count; event_count = NULL;
			delete[] measurement; measurement = NULL;
		}
	}
}

void QTMP_PR_READ_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& invalue)
{
	utl_IPinMLIter piter;
	utl_IRWFloatM1DIter   invalueItr(invalue, piter);
	unsigned int num_measurements;
	unsigned int *event_count = NULL;
	double *measurement = NULL;

	if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
	{
	    if (SaveStartType == UTL_TMU_START_MEASURE)
	    {
	    	std::vector<int> MeasPinVector1, MeasPinVector2;
	    	GetParallelMeasurePins(pins, MeasPinVector1, MeasPinVector2);
	    	StartMeasure (pins, MeasPinVector1);
	    	if (!IsTimeout (pins, MeasPinVector1))
	    		ReadMeasureAverage(pins, invalue, MeasPinVector1);
	        if (!MeasPinVector2.empty())
	        {
		    	StartMeasure (pins, MeasPinVector2);
		    	if (!IsTimeout (pins, MeasPinVector2))
		    		ReadMeasureAverage(pins, invalue, MeasPinVector2);
	        }
	    }
	    else
	    {
	    	for (piter = pins.Begin(); !piter.End(); piter++)
	    	{
	    		int instance = qtmpIndexer->GetPinInstance( *piter );
	    		UINT channel = mapToQtmpBoardChannel(piter);
	    		UINT slot    = (*piter).GetBoardSlot();

	    		qtmu->ReadMeasurements(slot, channel, &num_measurements, &event_count, &measurement);
	    		if (QtmpPRMeasureType->GetCache(instance) == TMU_MEASURE_DIGITIZED)
	    		{
	    			*invalueItr = measurement[num_measurements-1]; // take last event only
	    		}
	    		else
	    		{
	    			double min = std::numeric_limits<double>::max();
	    			double max = std::numeric_limits<double>::max() * (-1.0);
	    			double avg = 0.0;
	    			double stdev = 0.0;
	    			for (int i = 0; i < num_measurements; i++)
	    			{
	    				if (min > measurement[i])
	    					min = measurement[i];
	    				if (max < measurement[i])
	    					max = measurement[i];
	    				avg += measurement[i];
	    			}
	    			avg /= num_measurements;
	    			*invalueItr = avg;
	    			for (int i = 0; i < num_measurements; i++)
	    			{
	    				stdev += pow((measurement[i] - avg),2);
	    			}
	    			stdev = sqrt(stdev / num_measurements);
	    			QtmpPRReadMin->SetCache(instance, min);
	    			QtmpPRReadMax->SetCache(instance, max);
	    			QtmpPRReadStddev->SetCache(instance, stdev);
	    		}
	    		delete[] event_count; event_count = NULL;
	    		delete[] measurement; measurement = NULL;
	    	}
	    }
	}
	else
	{
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			*invalueItr = 0.0;
			int instance = qtmpIndexer->GetPinInstance( *piter );
			QtmpPRReadMin->SetCache(instance, 0.0);
			QtmpPRReadMax->SetCache(instance, 0.0);
			QtmpPRReadStddev->SetCache(instance, 0.0);
		}
	}
}

void QTMP_PR_READ_MIN::Read (const utl_IPinML& pins,   FloatM1D& invalue)
{
	if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
	{
		QtmpPRReadMin->Get(pins, invalue);
	}
	else
	{
			invalue = 0.0;
	}
}

void QTMP_PR_READ_MAX::Read (const utl_IPinML& pins,   FloatM1D& invalue)
{
	if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
	{
		QtmpPRReadMax->Get(pins, invalue);
	}
	else
	{
			invalue = 0.0;
	}
}

void QTMP_PR_READ_STDDEV::Read (const utl_IPinML& pins,   FloatM1D& invalue)
{
	if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
	{
		QtmpPRReadStddev->Get(pins, invalue);
	}
	else
	{
			invalue = 0.0;
	}
}

void QTMP_PR_READ_EVENT_COUNT::Read (const utl_IPinML& pins,   UnsignedM1D& invalue)
{
	if ( !UTL_PROPERTY_MANAGER::GetSimulation() )
	{
		QtmpPRReadEventCount->Get(pins, invalue);
	}
	else
	{
			invalue = 0;
	}
}

class QTMP_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
	QTMP_PR_INITIALIZE ()
    : UTL_PROPERTY_INT_PINML( TMU_PR_INITIALIZE,
    		(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE +  UTL_PROPERTY_WITHOUT_VALIDATE)) {}

    void Write (const utl_IPinML& pins, const int& value);
};

void QTMP_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
    bool slot_initialized[OEM_TOTAL_SLOTS];
    bzero(slot_initialized, sizeof(slot_initialized));

    utl_IPinMLIter piter;
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        UINT slot = (*piter).GetBoardSlot();

        if (!slot_initialized[slot])
        {
            int signalInstances[12];
            int triggerInstances[12];
            int numSignalInstances = 0;
            int numTriggerInstances = 0;

            qtmu->BoardInit(slot);
            slot_initialized[slot] = true;
            int instance = qtmpIndexer->GetPinInstance(*piter);
            UINT channel = mapToQtmpBoardChannel(piter);

            if (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")))
            {
                int firstInstance = (instance / 12) * 12;

                signalInstances[0] = firstInstance + 0;
                signalInstances[1] = firstInstance + 1;
                signalInstances[2] = firstInstance + 2;
                signalInstances[3] = firstInstance + 3;
                signalInstances[4] = firstInstance + 4;
                signalInstances[5] = firstInstance + 5;
                signalInstances[6] = firstInstance + 6;
                signalInstances[7] = firstInstance + 7;
                signalInstances[8] = firstInstance + 8;
                signalInstances[9] = firstInstance + 9;
                signalInstances[10] = firstInstance + 10;
                signalInstances[11] = firstInstance + 11;

                numSignalInstances = 12;

                triggerInstances[0] = firstInstance + 2;
                triggerInstances[1] = firstInstance + 5;
                triggerInstances[2] = firstInstance + 8;
                triggerInstances[3] = firstInstance + 11;

                numTriggerInstances = 4;
            }
            else
            {
                int firstInstance = (instance / 12) * 12;

                signalInstances[0] = firstInstance + 0;
                signalInstances[1] = firstInstance + 1;
                signalInstances[2] = firstInstance + 3;
                signalInstances[3] = firstInstance + 4;
                signalInstances[4] = firstInstance + 6;
                signalInstances[5] = firstInstance + 7;
                signalInstances[6] = firstInstance + 9;
                signalInstances[7] = firstInstance + 10;

                numSignalInstances = 8;

                triggerInstances[0] = firstInstance + 2;
                triggerInstances[1] = firstInstance + 5;
                triggerInstances[2] = firstInstance + 8;
                triggerInstances[3] = firstInstance + 11;

                numTriggerInstances = 4;
            }

            // initialize signal channels
            for (int i = 0; i < numSignalInstances; i++)
            {
                int instance = signalInstances[i];
                QtmpPRInvalidMeasureValue->SetCache(instance, QTMP_INVALID_MEASURE_VALUE);
                QtmpPRVoh->SetCache(instance, 0.0);
                QtmpPRVol->SetCache(instance, 0.0);
                QtmpPRVohHyst->SetCache(instance, 0.0);
                QtmpPRVolHyst->SetCache(instance, 0.0);
                QtmpPRMeasureType->SetCache(instance, TMU_MEASURE_FREQUENCY);
                QtmpPRTriggerType->SetCache(instance, TMU_TRIGGER_IMMEDIATE);
                QtmpPRTriggerTimeDelay->SetCache(instance, QTMP_MIN_TRIGGER_TIME_DELAY);
                QtmpPRTriggerEventDelay->SetCache(instance, 0);
                QtmpPRRangeVMin->SetCache(instance, QTMP_MIN_VOLTAGE);
                QtmpPRRangeVMax->SetCache(instance, QTMP_MAX_VOLTAGE);
                QtmpPRConnectPath->SetCache(instance, TMU_DISCONNECTED);
                QtmpPRFilterType->SetCache(instance, TMU_FILTER_BYPASS);
                QtmpPRFilterFrequency->SetCache(instance, 0.0);
                QtmpPRSamples->SetCache(instance, 1);
            }

            // initialize trigger channels
            for (int i = 0; i < numTriggerInstances; i++)
            {
                int instance = triggerInstances[i];
                QtmpPRVTrig->SetCache(instance, 0.0);
                QtmpPRVTrigHyst->SetCache(instance, 0.0);
                QtmpPRRangeVMin->SetCache(instance, QTMP_MIN_VOLTAGE);
                QtmpPRRangeVMax->SetCache(instance, QTMP_MAX_VOLTAGE);
                QtmpPRConnectPath->SetCache(instance, TMU_DISCONNECTED);
                QtmpPRFilterType->SetCache(instance, TMU_FILTER_BYPASS);
                QtmpPRFilterFrequency->SetCache(instance, 0.0);
            }
        }
    }

    //open all SmartMatrix relays
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::SitelessHwResource allRsrcs(Core::Resource("QTMP_MtxHw"));    // all resources.
    Core::SitelessHwResource nsRsrc;

    for (Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr)
    {
        nsRsrc = *segItr;    // Convert to a siteless resource to talk to HW.
        reg.setResource(nsRsrc);    // Point to all relays
        reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, 0xff00);    // Open relays

        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
        hwc.usDelay() |= tag.get();
    }
    hwc.usDelay().wait();

    propMgr->WriteProperty(TMU_PR_TIMEOUT, FloatS(1.0));
    QtmpPRTimeout->SetCache(1.0);
}

////////////////////////////////////////////////////////////////////////////////
// Driver class Methods
////////////////////////////////////////////////////////////////////////////////

// Constructor
QTMP_DRIVER::QTMP_DRIVER()
    : UTL_DRIVER( "qtmp", "tmu", "fix_later", UTL_DRIVER_TYPE_PHYSICAL), maxResources(0)
// TODO: BUILD_ID instead of "fix_later"
//    : UTL_DRIVER( "qtmp", "tmu", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{

    // register all supported hardware types
	HWTypeQTMP = RegisterHardwareType("QTMP");
	HWTypeQTMU = RegisterHardwareType("QTMU");
}

void QTMP_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  bool isOkayToUnload(true);
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (!testerType.compare("Xseries")) { 
  UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "QTMP");
  qtmpInstalled = !isOkayToUnload;
  OkayToUnload = isOkayToUnload;
  }else if (!testerType.compare("PHX")) {
	  UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "PHX_QTMP");
	  qtmpInstalled = !isOkayToUnload;
	  OkayToUnload = isOkayToUnload;

  }
  isOkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "QTMU");
  qtmuInstalled = !isOkayToUnload;
  OkayToUnload &= isOkayToUnload;
}

void QTMP_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (testerType.empty())
		return; // no tester type found (when no user_config)

    if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
    {
        UTL_RESOURCE_BOARD_INFO	boardInfo;
		boardInfo.HardwareType = HWTypeQTMP;
		boardInfo.BoardName    = "QTMP";
		boardInfo.Revision     = "";
		boardInfo.MinVariation = 0;
		boardInfo.MaxVariation = 255;

		maxResources = UTL_QTMP_MAX_CHANNELS;

		if (!testerType.compare("Xseries")) { // legacy tester

			UTL_RESOURCE_DESCRIPTOR * QTMUResDes = new UTL_RESOURCE_QTMU_DESCRIPTOR((const char *)"QTMU", 4, 3, 1 );

			boardInfo.PartNumber   = "974-1111";
			QTMUResDes->AddHardwareType(HWTypeQTMP, boardInfo);

			boardInfo.HardwareType = HWTypeQTMU;
			boardInfo.BoardName    = "QTMU";
			boardInfo.PartNumber   = "974-1045"; // Also register QTMU version for XSeries.
			QTMUResDes->AddHardwareType(HWTypeQTMU, boardInfo);

			std::vector< std::string >	qtmuPrefixes;
			qtmuPrefixes.push_back( "TMU" );
			QTMUResDes->SetPrefixes( qtmuPrefixes );

			std::vector< std::string >	qtmuSuffixes;
			qtmuSuffixes.push_back( "A" );
			qtmuSuffixes.push_back( "B" );
			qtmuSuffixes.push_back( "TRIG" );
			QTMUResDes->SetSuffixes( qtmuSuffixes );

			RegisterResource (QTMUResDes);
		}
		else if (!testerType.compare("PHX")) { // PHX tester
			Core::Resource qtmpxRsrcs("PHX_QTMP");
			if (qtmpxRsrcs.any())
				qtmpIndexer = new QTMPxPinIndexer(qtmpxRsrcs.getInstrTypeInfo());
			UTL_RESOURCE_DESCRIPTOR *QTMUResDes = new UTL_RESOURCE_QTMU_DESCRIPTOR(LTXC::UTL_HWTYPE_QTMU, LTXC::MAX_CHANNELS_PER_BOARD_QTMP,
								      LTXC::MAX_RESOURCES_PER_BOARD_QTMP_SMART_MATRIX / LTXC::MAX_CHANNELS_PER_BOARD_QTMP, 1 );

			boardInfo.PartNumber   = "979-1568";  // Always use FRU part# seen by customer.
			QTMUResDes->AddHardwareType(HWTypeQTMP, boardInfo);
			boardInfo.PartNumber   = "974-1568";  // Include base board.
			QTMUResDes->AddHardwareType(HWTypeQTMP, boardInfo);

			std::vector< std::string >	qtmuPrefixes;
			qtmuPrefixes.push_back( "TMU" );
			QTMUResDes->SetPrefixes( qtmuPrefixes );

			std::vector< std::string >	qtmuSuffixes;
			qtmuSuffixes.push_back( "A_A" );
			qtmuSuffixes.push_back( "A_B" );
			qtmuSuffixes.push_back( "A_TRIG" );
			qtmuSuffixes.push_back( "B_A" );
			qtmuSuffixes.push_back( "B_B" );
			qtmuSuffixes.push_back( "B_TRIG" );
			qtmuSuffixes.push_back( "C_A" );
			qtmuSuffixes.push_back( "C_B" );
			qtmuSuffixes.push_back( "C_TRIG" );
			qtmuSuffixes.push_back( "D_A" );
			qtmuSuffixes.push_back( "D_B" );
			qtmuSuffixes.push_back( "D_TRIG" );
			qtmuSuffixes.push_back( "AltA_A" );
			qtmuSuffixes.push_back( "AltA_B" );
			qtmuSuffixes.push_back( "AltA_TRIG" );
			qtmuSuffixes.push_back( "AltB_A" );
			qtmuSuffixes.push_back( "AltB_B" );
			qtmuSuffixes.push_back( "AltB_TRIG" );
			QTMUResDes->SetSuffixes( qtmuSuffixes );

			RegisterResource (QTMUResDes);
		}
    }

    ValidHWTypeV.push_back(HWTypeQTMU);
    ValidHWTypeV.push_back(HWTypeQTMP);

	// Register properties:
	// Connect
	RegisterProperty (QtmpPRConnectPath 		= new QTMP_PR_CONNECT_PATH(maxResources));
	RegisterProperty (new QTMP_PR_CONNECT_SETUP());

	RegisterProperty (QtmpPRRangeVMax 			= new QTMP_PR_RANGE_VMAX(maxResources));
	RegisterProperty (QtmpPRRangeVMin 			= new QTMP_PR_RANGE_VMIN(maxResources));
	RegisterProperty (new QTMP_PR_RANGE_SETUP());

	RegisterProperty (QtmpPRFilterType 			= new QTMP_PR_FILTER_TYPE(maxResources));
	RegisterProperty (QtmpPRFilterFrequency 		= new QTMP_PR_FILTER_FREQUENCY(maxResources));
	RegisterProperty (new QTMP_PR_FILTER_SETUP());

	RegisterProperty (QtmpPRVoh       			= new QTMP_PR_VOH(maxResources));
	RegisterProperty (QtmpPRVohHyst   			= new QTMP_PR_VOH_HYST(maxResources));
	RegisterProperty (QtmpPRVol       			= new QTMP_PR_VOL(maxResources));
	RegisterProperty (QtmpPRVolHyst   			= new QTMP_PR_VOL_HYST(maxResources));
	RegisterProperty (QtmpPRVTrig       		= new QTMP_PR_VTRIG(maxResources));
	RegisterProperty (QtmpPRVTrigHyst   		= new QTMP_PR_VTRIG_HYST(maxResources));
	RegisterProperty (new QTMP_PR_VLEVELS_SETUP());

	RegisterProperty (							  new QTMP_PR_CMP_VSTATE(maxResources));
	RegisterProperty (QtmpPRTestState			= new QTMP_PR_TEST_STATE(maxResources));
	RegisterProperty (new QTMP_PR_TEST_CMP_SETUP());

	RegisterProperty (QtmpPRTriggerType			= new QTMP_PR_TRIGGER_TYPE(maxResources));
	RegisterProperty (QtmpPRTriggerEdge			= new QTMP_PR_TRIGGER_EDGE(maxResources));
	RegisterProperty (QtmpPRTriggerSync			= new QTMP_PR_TRIGGER_SYNC(maxResources));
	RegisterProperty (QtmpPRTriggerSyncLine		= new QTMP_PR_TRIGGER_SYNC_LINE(maxResources));
	RegisterProperty (new QTMP_PR_TRIGGER_SETUP());

	RegisterProperty (QtmpPRTriggerTimeDelay	= new QTMP_PR_TRIGGER_TIME_DELAY(maxResources));
	RegisterProperty (QtmpPRTriggerEventDelay	= new QTMP_PR_TRIGGER_EVENT_DELAY(maxResources));
	RegisterProperty (new QTMP_PR_TRIGGER_DELAY_SETUP());

	RegisterProperty (QtmpPRInvalidMeasureValue	= new QTMP_PR_INVALID_MEASURE_VALUE(maxResources));
	RegisterProperty (QtmpPRMeasureType	        = new QTMP_PR_MEASURE_TYPE(maxResources));
	RegisterProperty (QtmpPRStartComparator	    = new QTMP_PR_START_COMPARATOR(maxResources));
	RegisterProperty (QtmpPRStopComparator	    = new QTMP_PR_STOP_COMPARATOR(maxResources));
	RegisterProperty (QtmpPRStartEdge	        = new QTMP_PR_START_EDGE(maxResources));
	RegisterProperty (QtmpPRStopEdge	        = new QTMP_PR_STOP_EDGE(maxResources));
	RegisterProperty (QtmpPRSamples	            = new QTMP_PR_SAMPLES(maxResources));
	RegisterProperty (QtmpPREvents	            = new QTMP_PR_EVENTS(maxResources));
	RegisterProperty (QtmpPRDigitizeMode	    = new QTMP_PR_DIGITIZE_MODE(maxResources));
    RegisterProperty (QtmpPRMuxMode	            = new QTMP_PR_MUX_MODE(maxResources));
	RegisterProperty (new QTMP_PR_MEASURE_SETUP());

    RegisterProperty (new QTMP_PR_START());

    RegisterProperty (QtmpPRTimeoutBool         = new QTMP_PR_TIMEOUT_BOOL(maxResources));
    RegisterProperty (QtmpPRTimeout	            = new QTMP_PR_TIMEOUT());
    RegisterProperty (QtmpPRReadStatus          = new QTMP_PR_READ_STATUS(maxResources));
    RegisterProperty (QtmpPRReadSamples         = new QTMP_PR_READ_SAMPLES());
    RegisterProperty (QtmpPRReadAverage         = new QTMP_PR_READ_AVERAGE(maxResources));
    RegisterProperty (QtmpPRReadMin             = new QTMP_PR_READ_MIN(maxResources));
    RegisterProperty (QtmpPRReadMax             = new QTMP_PR_READ_MAX(maxResources));
    RegisterProperty (QtmpPRReadStddev          = new QTMP_PR_READ_STDDEV(maxResources));
    RegisterProperty (QtmpPRReadEventCount      = new QTMP_PR_READ_EVENT_COUNT(maxResources));
    RegisterProperty (                            new QTMP_PR_INITIALIZE());

                      QtmpPRTriggerChannel	    = new QTMP_PR_TRIGGER_CHANNEL(maxResources);

	propMgr = ::driverInstance->GetPropertyManager();

	  // Get the legacy driver:
    qtmu = (Qtmu*)GetIDriverPointer (TH_SLOT_QTMU);
//    qtmu->SetDebugFlag(1);

	// Register the GDTs:
    RegisterGDTInstrument( new QTMP_GDT_Instrument( HWTypeQTMP ) );
    RegisterGDTInstrument( new QTMP_GDT_Instrument( HWTypeQTMU ) );
}

void QTMP_DRIVER::InitializeEntirePropertyCache ()
{
    for (int i = 0 ; i < GetPropertiesNum() ; i++)
        if (GetProperty (i))
            GetProperty (i)->InitializeCache();
}

void QTMP_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
    switch ( driver_event )
    {

        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            InitializeEntirePropertyCache ();
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
            break;

        default:
            break;
    }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_qtmp_driver_instance()
{
  if (!driverInstance)
  {
	  driverInstance = new QTMP_DRIVER();
//      propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}

void QTMP_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "QTMP.xml" ;

	//  register the first GDT panel for the hardware type

	RegisterPanel( "qtmp", TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_QTMP_Link1", xmlFile, "QTMP", GetHardwareType() ) );

	//
 	//	register the all possible enum values for this physical GDT instrument
	//

	//	Measure type enums
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	0,	"TMU_MEASURE_FREQUENCY",  	TMU_MEASURE_FREQUENCY );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	1,	"TMU_MEASURE_DUTY_CYCLE",	TMU_MEASURE_DUTY_CYCLE );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	2,	"TMU_MEASURE_PERIOD",		TMU_MEASURE_PERIOD );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	3,	"TMU_MEASURE_DELAY",		TMU_MEASURE_DELAY );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	4,	"TMU_MEASURE_RISE_TIME",  	TMU_MEASURE_RISE_TIME );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	5,	"TMU_MEASURE_FALL_TIME",	TMU_MEASURE_FALL_TIME );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	6,	"TMU_MEASURE_DIGITIZED",	TMU_MEASURE_DIGITIZED );
	LoadEnum( TMU_GDT_PR_MEASURE_TYPE, 	7,	"TMU_MEASURE_PULSE_WIDTH",	TMU_MEASURE_PULSE_WIDTH );

	//	digitize mode enums
	LoadEnum( TMU_GDT_PR_DIGITIZE_MODE, 	0,	"TMU_DIGITIZE_ABSOLUTE",  TMU_DIGITIZE_ABSOLUTE );
	LoadEnum( TMU_GDT_PR_DIGITIZE_MODE, 	1,	"TMU_DIGITIZE_RELATIVE",  TMU_DIGITIZE_RELATIVE );

	//	trigger type enums
	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE, 	0,	"TMU_TRIGGER_IMMEDIATE",  TMU_TRIGGER_IMMEDIATE );
	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE, 	1,	"TMU_TRIGGER_ON_PIN",  	  TMU_TRIGGER_ON_PIN );
 	LoadEnum( TMU_GDT_PR_TRIGGER_TYPE, 	2,	"TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF );

	//start edge enums
	LoadEnum( TMU_GDT_PR_START_EDGE, 	0,	"TMU_RISING_EDGE",  TMU_RISING_EDGE );
	LoadEnum( TMU_GDT_PR_START_EDGE, 	1,	"TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//start digital comparator enums
	LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR, 	0,	"TMU_CMP_HIGH",  TMU_CMP_HIGH );
	LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR, 	1,	"TMU_CMP_LOW",   TMU_CMP_LOW  );

	//start direct comparator enums
	LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR, 	0,	"TMU_CMP_HIGH",  TMU_CMP_HIGH );
	LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR, 	1,	"TMU_CMP_LOW",   TMU_CMP_LOW  );

	//start filter  enums
	LoadEnum( TMU_GDT_PR_START_FILTER_TYPE, 	0,	"TMU_FILTER_BYPASS",  	 TMU_FILTER_BYPASS );
	LoadEnum( TMU_GDT_PR_START_FILTER_TYPE, 	1,	"TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );

	//start connect  enums
	LoadEnum( TMU_GDT_PR_START_CONNECT_PATH, 	0,	"TMU_DIRECT_TO_DUT",  	 TMU_DIRECT_TO_DUT );
	LoadEnum( TMU_GDT_PR_START_CONNECT_PATH, 	1,	"TMU_BUFFERED_TO_DUT",   TMU_BUFFERED_TO_DUT );
	LoadEnum( TMU_GDT_PR_START_CONNECT_PATH, 	2,	"TMU_DISCONNECTED",   	 TMU_DISCONNECTED );

	//Mux Mode enums
	LoadEnum( TMU_GDT_PR_MUX_MODE, 	0,	"TMU_NON_MUXED",  TMU_NON_MUXED );
	LoadEnum( TMU_GDT_PR_MUX_MODE, 	1,	"TMU_DUAL_MUXED", TMU_DUAL_MUXED );

	//stop edge enums
	LoadEnum( TMU_GDT_PR_STOP_EDGE, 	0,	"TMU_RISING_EDGE",  TMU_RISING_EDGE );
	LoadEnum( TMU_GDT_PR_STOP_EDGE, 	1,	"TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//stop digital comparator enums
	LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 	0,	"TMU_CMP_HIGH",  TMU_CMP_HIGH );
	LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 	1,	"TMU_CMP_LOW",   TMU_CMP_LOW  );

	//stop direct comparator enums
	LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR, 	0,	"TMU_CMP_HIGH",  TMU_CMP_HIGH );
	LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR, 	1,	"TMU_CMP_LOW",   TMU_CMP_LOW  );

	//stop filter  enums
	LoadEnum( TMU_GDT_PR_STOP_FILTER_TYPE, 	0,	"TMU_FILTER_BYPASS",  	 TMU_FILTER_BYPASS );
	LoadEnum( TMU_GDT_PR_STOP_FILTER_TYPE, 	1,	"TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );

	//stop connect  enums
	LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH, 	0,	"TMU_DIRECT_TO_DUT",  	 TMU_DIRECT_TO_DUT );
	LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH, 	1,	"TMU_BUFFERED_TO_DUT",   TMU_BUFFERED_TO_DUT);
	LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH, 	2,	"TMU_DISCONNECTED",   	 TMU_DISCONNECTED );


	//trigger edge enums
	LoadEnum( TMU_GDT_PR_TRIGGER_EDGE, 	0,	"TMU_RISING_EDGE",  TMU_RISING_EDGE );
	LoadEnum( TMU_GDT_PR_TRIGGER_EDGE, 	1,	"TMU_FALLING_EDGE", TMU_FALLING_EDGE);

	//trigger filter  enums
	LoadEnum( TMU_GDT_PR_TRIGGER_FILTER_TYPE, 	0,	"TMU_FILTER_BYPASS",  	 TMU_FILTER_BYPASS );
	LoadEnum( TMU_GDT_PR_TRIGGER_FILTER_TYPE, 	1,	"TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );

	//trigger connect  enums
	LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH, 	0,	"TMU_DIRECT_TO_DUT",  	 TMU_DIRECT_TO_DUT );
	LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH, 	1,	"TMU_BUFFERED_TO_DUT",   TMU_BUFFERED_TO_DUT );
	LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH, 	2,	"TMU_DISCONNECTED",   	 TMU_DISCONNECTED );

}

