// *****************************************************************************
// mp1_digital_levels.cpp
// This is the physical driver for the levels syntax of the MP1 digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "mp1_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "mp1_digital_levels.h"
#include "dev/UTL_LevelsSupport.h"
#include "registers/PHX_MP1.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UTLDriverSupport.h"
#include "UTL_ModelInterface.h"

using namespace LTXC;

static UTL_PROPERTY_MANAGER* propMgr = NULL;

static unsigned short convertVoltToHex(double voltage)
{
	double numStep = 0;
	unsigned short hex = 0;

	numStep = fabs(voltage) / V_RES;
	hex = (unsigned short)(numStep);

	if (voltage < 0)
		hex = ~hex + 0x1;

	return hex;
}

static double convertHexToVolt(unsigned short hex)
{
	double voltage = 0.0;

	if (hex & (1 << 15))
	{
		hex = ~hex + 0x1;
		voltage = -(hex * V_RES);
	}
	else
		voltage = hex * V_RES;

	return voltage;
}

// *****************************************************************************
// MP1_LEVEL Base class for MP1 level properties
// *****************************************************************************
class MP1_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
	public:

		enum MP1_LevelCriteriaId
		{
			CRITERIA_ID_LEVEL_VALUE
		};

		MP1_LEVEL(int maxChannels, DIGITAL_PR propId, double min, double max, double init = 0.0) : UTL_PROPERTY_FLOAT_PM1D(
				propId,
				UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
			   	maxChannels,
				init), MP1_LevelCriteria(), minLimit(min), maxLimit(max)
		{
			MP1_LevelCriteria.AddDouble(CRITERIA_ID_LEVEL_VALUE, UTL_CRITERION_SCALAR);
		}

		MP1_LEVEL(int maxChannels, DIGITAL_PR propId, double init = 0.0) : UTL_PROPERTY_FLOAT_PM1D(
						propId,
						UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
					   	maxChannels,
						init), MP1_LevelCriteria(), minLimit(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT), maxLimit(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT)
		{
			MP1_LevelCriteria.AddDouble(CRITERIA_ID_LEVEL_VALUE, UTL_CRITERION_SCALAR);
		}

		void Read(const utl_IPinML& pins, FloatM1D& value);
		void Write(const utl_IPinML& pins, const FloatM1D& value);
		void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
		void GetConstraints(double &min, double &max) const;
	protected:
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&) = 0;
		virtual void HardwareWrite(Core::Register& , double) = 0;
	    const double minLimit;
	    const double maxLimit;
	    UTL_SERIALIZE_CRITERIA MP1_LevelCriteria;
};

void MP1_LEVEL::Write(const utl_IPinML& pins, const FloatM1D& value)
{
	UTL_SERIALIZER serializer (pins, MP1_LevelCriteria);
	serializer.SetDouble(CRITERIA_ID_LEVEL_VALUE, value);
	UTL_SERIALIZER_PHX_ITER iter(serializer, true);

	for (iter.Begin(); !iter.End(); ++iter) {
		double levelValue = iter.GetNewDoubleValue(CRITERIA_ID_LEVEL_VALUE);
		HardwareWrite(iter.GetRegister(), levelValue);
	}
}

void MP1_LEVEL::Read(const utl_IPinML& pins, FloatM1D& value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    std::map <int, unsigned> resultmap;
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    for (Core::SegmentRsrcIter segiter(pins.GetFilteredTesterBusResource()); !segiter.atEnd(); ++segiter)
    {
    	for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
    	{
    		dmabuff.setResource(*rsrciter);
    		HardwareRead(dmabuff, resultmap[rsrciter.getIterId()]);
    	}
    	dmabuff.doDma();
		dmabuff.clear();
    }

	utl_IPinMLIter pinIter;
	utl_IRWFloatM1DIter valueIter(value, pinIter);
	unsigned rawresult;

	for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
	{
		rawresult = resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
		if (rawresult == UTL_VOID_VALUE)
			*valueIter = UTL_VOID_VALUE;
		else
			*valueIter = convertHexToVolt(rawresult & 0xFFFF);
	}
}

void MP1_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
	GetConstraints(min[site][0], max[site][0]);
}

void MP1_LEVEL::GetConstraints(double &min, double &max) const
{
	max = maxLimit;
	min = minLimit;
}

// *****************************************************************************
// Properties classes
// *****************************************************************************
// MP1_VIH Property

class MP1_VIH : public MP1_LEVEL
{
	public:
		MP1_VIH (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VIH, VIH_MIN , VIH_MAX, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VIH::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(PHX_MP1::SEG1::PAT::DRH_REF, convertVoltToHex(value));
}

void MP1_VIH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	dmabuff.postRead(PHX_MP1::SEG1::PAT::DRH_REF, result);
}


// *****************************************************************************
// MP1_VIL Property
class MP1_VIL : public MP1_LEVEL
{
	public:
		MP1_VIL (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VIL, VIL_MIN , VIL_MAX, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VIL::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(PHX_MP1::SEG1::PAT::DRL_REF, convertVoltToHex(value));
}

void MP1_VIL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	dmabuff.postRead(PHX_MP1::SEG1::PAT::DRL_REF, result);
}

// *****************************************************************************
// MP1_VOH Property
class MP1_VOH : public MP1_LEVEL
{
	public:
		MP1_VOH (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VOH, VOH_MIN , VOH_MAX, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VOH::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(PHX_MP1::SEG1::PAT::CMP_TH_REF, convertVoltToHex(value));
}

void MP1_VOH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	dmabuff.postRead(PHX_MP1::SEG1::PAT::CMP_TH_REF, result);
}

// *****************************************************************************
// MP1_VOL Property
class MP1_VOL : public MP1_LEVEL
{
	public:
		MP1_VOL (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VOL, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VOL::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_VOL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_IOH Property
class MP1_IOH : public MP1_LEVEL
{
	public:
		MP1_IOH (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_IOH, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_IOH::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_IOH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_IOL Property
class MP1_IOL : public MP1_LEVEL
{
	public:
		MP1_IOL (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_IOL, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_IOL::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_IOL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_VCH Property
class MP1_VCH : public MP1_LEVEL
{
	public:
		MP1_VCH (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VCH, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VCH::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_VCH::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_VCL Property
class MP1_VCL : public MP1_LEVEL
{
	public:
		MP1_VCL (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VCL, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VCL::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_VCL::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_VREF Property
class MP1_VREF : public MP1_LEVEL
{
	public:
		MP1_VREF (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_VREF, VREF_MIN , VREF_MAX, init )
		{
		}

		void Read(const utl_IPinML& pins, FloatM1D& value);
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_VREF::HardwareWrite(Core::Register& reg, double value)
{
    reg.write(PHX_MP1::SEG1::PAT::VTERM_REF, convertVoltToHex(value));
}

void MP1_VREF::Read(const utl_IPinML& pins, FloatM1D& value)
{
	utl_IPinMLIter pinIter;
	utl_IRWFloatM1DIter valueIter(value, pinIter);

	unsigned int result;
	unsigned int pin_dir;
	unsigned int vih_value;
	unsigned int vil_value;
	Core::Resource rsrc;
	Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());

	for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
	{
		rsrc = pinIter->GetTesterBusResourceItem();

		// Push resource into the context for access.
		Core::HWContext::ResourcePusher pushit(hwc, rsrc);

		Core::Register &reg(hwc.getRegister());

		reg.setResource(rsrc);

		pin_dir = reg.read(PHX_MP1::SEG1::PAT::DUT_PIN_CFG);
		if (pin_dir == 1)
			result = reg.read(PHX_MP1::SEG1::PAT::VTERM_REF);
		else
		{
			vih_value = reg.read(PHX_MP1::SEG1::PAT::DRH_REF);
			vil_value = reg.read(PHX_MP1::SEG1::PAT::DRL_REF);
			result = (vih_value + vil_value) / 2;
		}

		*valueIter = convertHexToVolt(result & 0xFFFF);
	}
}

void MP1_VREF::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
}

// *****************************************************************************
// MP1_IOHRange Property
class MP1_IOHR : public MP1_LEVEL
{
	public:
		MP1_IOHR (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_IOHR, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_IOHR::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_IOHR::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_IOLRange Property
class MP1_IOLR : public MP1_LEVEL
{
	public:
		MP1_IOLR (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_IOLR, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_IOLR::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_IOLR::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_RLV Property
class MP1_RLV : public MP1_LEVEL
{
	public:
		MP1_RLV (int maxChannels, double init = 0.0) : MP1_LEVEL(maxChannels, DIGITAL_PR_RLV, init )
		{
		}
	private:
		virtual void HardwareWrite(Core::Register&, double);
		virtual void HardwareRead(Core::DmaAccessBuffer&, unsigned int&);
};

void MP1_RLV::HardwareWrite(Core::Register& reg, double value)
{
}

void MP1_RLV::HardwareRead(Core::DmaAccessBuffer& dmabuff, unsigned int& result)
{
	result = UTL_VOID_VALUE;
}

// *****************************************************************************
// MP1_EXEC_LEVELS Property
// *****************************************************************************
class MP1_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
	MP1_EXEC_LEVELS (int maxChannels) : UTL_PROPERTY_INT_PM1D(
                        DIGITAL_PR_EXEC_LEVELS,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        -1)
    {
    }
};

// Levels interpreter.
class MP1_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		MP1_LVL_INTR ():UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_LVL_INTR,
                		UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
                        { }
            virtual ~MP1_LVL_INTR() {}
            void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    private:
            void AddDigitalHWCell(UTLDigitalColumn &colObj);
};

void MP1_LVL_INTR::AddDigitalHWCell(UTLDigitalColumn &colObj)
{
    UTL::Expression pinExpr = colObj.GetPins();
    int hwType = MP1_DRIVER::GetHWTypeMP1()+
    			 UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT;
    intptr_t driver_id = MP1_DRIVER::GetInstance()->GetDriverID();

    UTL::Expression valueExpr;

    valueExpr = colObj.GetVil();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VIL, driver_id, UTL::DIG_VIL, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVih();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VIH, driver_id, UTL::DIG_VIH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVoh();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VOH, driver_id, UTL::DIG_VOH, pinExpr, valueExpr, 0);
    }
    valueExpr = colObj.GetVref();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell(hwType, DIGITAL_PR_VREF, driver_id, UTL::DIG_VREF, pinExpr, valueExpr, 0);
    }
}

void MP1_LVL_INTR::Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levelsStruct = (UTLLevelsStruct&)value;
    unsigned int id = levelsStruct.LevelsObjID;
    int col = levelsStruct.ColumnIndex;
    UTL::LEVELS_COL_TYPE type = levelsStruct.Type;

    if ( type != UTL::DIGITAL_COLUMN) {
    	UTL_ReportError(UTL_ERR_INTERNAL, "Digital Column interpreter is invoked for non Digital Column");
        return;
    }
    UTLLevels utlLevels(id);
    UTLDigitalColumn colObj = utlLevels.GetDigitalColumn(col);
    AddDigitalHWCell(colObj);
}

class MP1_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
	MP1_MCL_EXEC() : UTL_PROPERTY_STRUCT_PINML(
            UTL::DIGITAL_PR_MCL_EXEC,
            UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)
            )
    {
    }

    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


void MP1_MCL_EXEC::Write(const utl_IPinML &ipins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;

    switch (PARAMS_ENUM(mclStruct.Id))
    {
        default:
            break;
    }
}

void MP1_DRIVER::InitializeLevels()
{
	propMgr = GetPropertyManager();

	RegisterProperty (new MP1_VIH (maxChannels));
	RegisterProperty (new MP1_VIL (maxChannels));
	RegisterProperty (new MP1_VOH (maxChannels));
	RegisterProperty (new MP1_VOL (maxChannels));
	RegisterProperty (new MP1_IOH (maxChannels));
	RegisterProperty (new MP1_IOL (maxChannels));
	RegisterProperty (new MP1_VCH (maxChannels));
	RegisterProperty (new MP1_VCL (maxChannels));
	RegisterProperty (new MP1_VREF (maxChannels));
	RegisterProperty (new MP1_IOHR (maxChannels));
	RegisterProperty (new MP1_IOLR (maxChannels));
	RegisterProperty (new MP1_RLV (maxChannels));

	RegisterProperty (new MP1_EXEC_LEVELS (maxChannels));
	RegisterProperty (new MP1_LVL_INTR());
	RegisterProperty (new MP1_MCL_EXEC());
}

