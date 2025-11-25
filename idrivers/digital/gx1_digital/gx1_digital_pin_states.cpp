// *****************************************************************************
// gx1_digital_pin_states.cpp
// This is the physical driver for the pin states syntax of the GX1 digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "gx1_digital.h"
#include "gx1_digital_pin_states.h"
#include "registers/PHX_GX1.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "gx1_digital_hwaccess.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

static UTL_PROPERTY_MANAGER* propMgr = NULL;


// *****************************************************************************
//	GX1_DRIVESTATE Property.
//	Description:
//		Set/Get the pin driver state for the specified digital pins, independent of a pattern burst.
//	Supported modes:
//		DIGITAL_DRV_STATE_OFF
//		DIGITAL_DRV_STATE_LOW
//		DIGITAL_DRV_STATE_HIGH
// *****************************************************************************
GX1_DRIVESTATE::GX1_DRIVESTATE(int maxChannels, DIGITAL_DRV_STATE drvState): UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>(
					DIGITAL_PR_DRVSTATE,
					UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
					maxChannels,
					drvState),
					ConnectCriteria()
					{
						UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
						UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DRVMODE, GX1_DRIVER::GetHWTypeGX1());
						UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *prDrvMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *)digDriver->GetProperty(DIGITAL_PR_DRVMODE);
						GX1DriveStateStored = new GX1_DRIVESTATE_STORED (maxChannels);
						ConnectCriteria.AddInt(CRITERIA_ID_DRV_STATE, UTL_CRITERION_SCALAR, this);
						ConnectCriteria.AddInt(CRITERIA_ID_DRV_MODE, UTL_CRITERION_MATCH, prDrvMode, DIGITAL_DRV_MODE_PATTERN );
						ConnectCriteria.AddInt(CRITERIA_ID_DRV_STATE_STORED, UTL_CRITERION_SCALAR, GX1DriveStateStored);
					}

GX1_DRIVESTATE_STORED* GX1_DRIVESTATE::getDriveStateStored()
{
    return GX1DriveStateStored;
}

void GX1_DRIVESTATE::Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value)
{
	unsigned int data;
	utl_IPinMLIter pinIter;

	UTL_SERIALIZER serializer (pins, ConnectCriteria);
	serializer.SetInt(CRITERIA_ID_DRV_STATE, value);
	serializer.SetInt(CRITERIA_ID_DRV_STATE_STORED, value);

	UTL_SERIALIZER_PHX_ITER iter(serializer, true);

	for (iter.Begin(); !iter.End(); ++iter)
	{
		DIGITAL_DRV_STATE drvState = static_cast<DIGITAL_DRV_STATE>(iter.GetNewIntValue(CRITERIA_ID_DRV_STATE));
		Core::Register& reg = iter.GetRegister();
		switch(drvState)
		{
			case DIGITAL_DRV_STATE_OFF:
				{
					//Pin Electronics Formater
					data =	TG_PEFMT_SIOE_WE	|
						(0 << TG_PEFMT_SIOE_OFFSET);//0: OFF
					reg.write(TG_PEFMT, data);
				}
				break;
			case DIGITAL_DRV_STATE_LOW:
				{
					//Pin Electronics Formater
					data =	TG_PEFMT_SIOE_WE	|
						(1 << TG_PEFMT_SIOE_OFFSET)	|//1: ON
						TG_PEFMT_SDAT_WE	|
						(0 << TG_PEFMT_SDAT_OFFSET);//0:LOW
					reg.write(TG_PEFMT, data);
				}
				break;
			case DIGITAL_DRV_STATE_HIGH:
				{
					//Pin Electronics Formater
					data =	TG_PEFMT_SIOE_WE	|
						(1 << TG_PEFMT_SIOE_OFFSET)	|//1: ON
						TG_PEFMT_SDAT_WE	|
						(1 << TG_PEFMT_SDAT_OFFSET)	;//1: HIGH
					reg.write(TG_PEFMT, data);
				}
				break;
			default:
				break;
		}
	}
}

void GX1_DRIVESTATE::Read(const utl_IPinML& pins, DigitalDrvStateM1D& value)
{
	if(propMgr->GetSimulation())
	{
		utl_IPinMLIter pinIter;
		utl_IRWEnumM1DIter valueIter(value, pinIter);
		DigitalDrvModeM1D drvMode(pins.GetNumPins());
		propMgr->GetProperty(DIGITAL_PR_DRVMODE, pins, drvMode);
		utl_IREnumM1DIter drvModeIter(drvMode, pinIter);

		for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
		switch(*drvModeIter)
		{
		case DIGITAL_DRV_MODE_OFF:
			*valueIter = DIGITAL_DRV_STATE_OFF;
			break;

		case DIGITAL_DRV_MODE_LOW:
			*valueIter = DIGITAL_DRV_STATE_LOW;
			break;

		case DIGITAL_DRV_MODE_HIGH:
			*valueIter = DIGITAL_DRV_STATE_HIGH;
			break;

		case DIGITAL_DRV_MODE_ON:
		case DIGITAL_DRV_MODE_PATTERN:
			*valueIter = GX1DriveStateStored->GetCache((*pinIter).GetInstance()); 
			break;
			}
		}
	}
	else
	{	
		Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());

		if (pins.GetNumPins() > 3)
		{
			std::map <int, unsigned> readDrvStateData;
			Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
			const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
			for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
			{
				for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
				{
					dmabuff.setResource(*rsrciter);
					dmabuff.postRead(TGFMT, readDrvStateData[rsrciter.getIterId()]);
				}
				dmabuff.doDma();
				dmabuff.clear();
			}

			utl_IPinMLIter pinIter;
			utl_IRWEnumM1DIter valueIter(value, pinIter);

			for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
			{
				unsigned int regData = readDrvStateData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
				GX_DigitalHwAccess().getDriveState(regData,(DIGITAL_DRV_STATE&)*valueIter);
			}
		}
		else 
		{
			Core::Register& reg(hwc.getRegister());
			utl_IPinMLIter pinIter;
			utl_IRWEnumM1DIter valueIter(value, pinIter);

			for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) 
			{
				reg.setResource((*pinIter).GetTesterBusResourceItem());
				unsigned int regData = reg.read(TGFMT);
				GX_DigitalHwAccess().getDriveState(regData,(DIGITAL_DRV_STATE&)*valueIter); 
			}
		}
	}
}


// *****************************************************************************
//	GX1_CMPSTATE Property.
//	Description:
//		This statement returns the current compare state for the specified pins as a one-dimensional multi-site array.
// *****************************************************************************
class GX1_CMPSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
	public:
		GX1_CMPSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
				DIGITAL_PR_CMPSTATE,
				UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_THREAD_READ_BACKGROUND | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				maxChannels,
				DIGITAL_CMP_STATE_UNKNOWN)
				{
					AddConstraint(DIGITAL_CMP_STATE_LOW);
					AddConstraint(DIGITAL_CMP_STATE_HIGH);
					AddConstraint(DIGITAL_CMP_STATE_FLOAT);
					AddConstraint(DIGITAL_CMP_STATE_REVERSE);
				}

		void Read(const utl_IPinML& pins, DigitalCmpStateM1D& value);
};


void GX1_CMPSTATE::Read(const utl_IPinML& pins, DigitalCmpStateM1D& value)
{
	Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register& reg(hwc.getRegister());

	utl_IPinMLIter pinIter;
	utl_IRWEnumM1DIter valueIter(value, pinIter);

	// Design: As the DmaAccessBuffer is not giving the overall efficiency, its decided to move to legacy of reading
	for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
		reg.setResource((*pinIter).GetTesterBusResourceItem());
		unsigned int compState = reg.read(PE::TGFMT) & 0xC;
		if (compState  == PE::TGFMT_CL) {
			*valueIter = DIGITAL_CMP_STATE_LOW;
		}
		else if (compState  == PE::TGFMT_CH) {
			*valueIter = DIGITAL_CMP_STATE_HIGH;
		}
		else if (compState) {  // CH = 1; CL = 1
			*valueIter = DIGITAL_CMP_STATE_REVERSE;
		}
		else { // CH = 0; CL = 0
			*valueIter = DIGITAL_CMP_STATE_FLOAT;
		}
	}

	if(propMgr->GetSimulation())
	{
		DigitalDrvStateM1D drvStates(pins.GetNumPins());
		propMgr->GetProperty(DIGITAL_PR_DRVSTATE, pins, drvStates);
		utl_IREnumM1DIter drvStatesIter(drvStates, pinIter);
		for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
		{
		  if (*drvStatesIter == DIGITAL_DRV_STATE_LOW)
			*valueIter = DIGITAL_CMP_STATE_LOW;
		  else if (*drvStatesIter == DIGITAL_DRV_STATE_HIGH)
			*valueIter = DIGITAL_CMP_STATE_HIGH;
		  else
			*valueIter = DIGITAL_CMP_STATE_UNKNOWN;
		}
	}
}

// *****************************************************************************
//	GX1_TESTSTATE Property
//	Description:
//		This statement test the current state of the comparators for the specified pins and returns a multi-site test result.
// *****************************************************************************
class GX1_TESTSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
	public:
		GX1_TESTSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
				DIGITAL_PR_TESTSTATE,
				UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				maxChannels,
				DIGITAL_CMP_STATE_UNKNOWN)
				{
					AddConstraint(DIGITAL_CMP_STATE_LOW);
					AddConstraint(DIGITAL_CMP_STATE_HIGH);
					AddConstraint(DIGITAL_CMP_STATE_FLOAT);
					AddConstraint(DIGITAL_CMP_STATE_REVERSE);
				}
};

class GX1_TESTPIN : public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
	public:
		GX1_TESTPIN (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(
				DIGITAL_PR_TESTPIN,
				UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
				maxChannels,
				TM_PASS)
				{
				}

		void Read(const utl_IPinML &pins, TMResultM1D& value);
};


void GX1_TESTPIN::Read(const utl_IPinML &pins, TMResultM1D& value)
{
	DigitalCmpStateM1D controleStates(pins.GetNumPins());
	propMgr->GetProperty(DIGITAL_PR_TESTSTATE, pins, controleStates);

	DigitalCmpStateM1D hardwareStates(pins.GetNumPins());
	propMgr->GetProperty(DIGITAL_PR_CMPSTATE, pins, hardwareStates);

	utl_IPinMLIter pinItr;
	utl_IREnumM1DIter hardwareStateItr(hardwareStates, pinItr);
	utl_IREnumM1DIter controlStateItr(controleStates, pinItr);
	utl_IRWEnumM1DIter resultItr(value, pinItr);

	for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
	{
		*resultItr = (*controlStateItr == *hardwareStateItr) ? TM_PASS : TM_FAIL;
	}
}

void GX1_DRIVER::InitializePinStates()
{
	propMgr = GetPropertyManager();

	RegisterProperty (new GX1_DRIVESTATE (maxChannels));
	RegisterProperty (new GX1_CMPSTATE (maxChannels));
	RegisterProperty (new GX1_TESTSTATE (maxChannels));
	RegisterProperty (new GX1_TESTPIN (maxChannels));

}
