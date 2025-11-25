// ***************************************************************************** 
// fxhv_digital_levels.cpp
// This is the physical driver for the levels syntax of the FX1 digital. 
// ***************************************************************************** 
//
#include <UnisonDriver.h>
#include "fxhv_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>

#include "XS_Utilities.h"
#include "fxhv_digital_levels.h"
#include "UTL_ModelInterface.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// Properties classes

// ***************************************************************************** 
// FXHV_LEVEL - Base class for FXHV levels, combines common features for all FXHV level properties except VCH,VCL

class FXHV_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    using UTL_PROPERTY_FLOAT_PM1D::SetCache;//to call PROPERTY_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>::SetCache;
        
    FXHV_LEVEL (DIGITAL_PR propertyId, double min, double max,    double initVal = 0,
                 UTL_PROPERTY_DESCRIPTION propDesc = static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE),
            int instanceNum = XS_NUM_DIGITAL_CHANNELS)
        : UTL_PROPERTY_FLOAT_PM1D(propertyId, propDesc, instanceNum, initVal)
        , minLimit(min), maxLimit(max)

    {
        tempCache = new double[instanceNum + 1];
        for (int i = 0 ; i <= instanceNum ; i++)
             tempCache[i] = initVal;

        constraintValidated = false;
    }

    const double& GetTempCache(int instance) const
    {
        return tempCache[instance];
    }

    void GetTempCache(const utl_IPinML& pins, FloatM1D& value)
    {
        utl_IPinMLIter ipin;
        //utl_IRWFloatM1DIter ivalue((FloatM1D&)value, ipin);
        utl_IRWDataM1DIter<ITER_SVTYPE> ivalue((FloatM1D&)value, ipin);

        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
            *ivalue = tempCache[(*ipin).GetInstance()];
    }

    void SetCache(const utl_IPinML& pins, const FloatM1D& value)
    {
        utl_IPinMLIter ipin;
        utl_IRFloatM1DIter ivalue(value, ipin);

        for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
        {
            int instance = (*ipin).GetInstance();
            tempCache[instance] = *ivalue;
        }
    }

    virtual bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
    {
        return constraintValidated = UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value); 
    }

    bool ConstraintViolation()
    {
        return ! constraintValidated;
    }

    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;

    void GetConstraints(double &min, double &max) const;

    virtual ~FXHV_LEVEL()
    {
        delete [] tempCache;
    }

protected:
    const double minLimit;
    const double maxLimit;
private:
    double* tempCache;
    mutable bool constraintValidated;
};

void FXHV_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = minLimit;
    max = maxLimit;
}


void FXHV_LEVEL::GetConstraints(double &min, double &max) const
{
    min = minLimit;
    max = maxLimit;
}


// ***************************************************************************** 
// FXHV_VIH Property

class FXHV_VIH : public FXHV_LEVEL
{
public:
    FXHV_VIH () : FXHV_LEVEL(DIGITAL_PR_VIH, VIH_MIN , VIH_MAX, VIH_VIL_SEP ) // initialize VIH to min separation constraint , VIL to 0 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VIH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEDVH, pins, value);
}

// ***************************************************************************** 
// FXHV_VIL Property

class FXHV_VIL : public FXHV_LEVEL
{
public:                        
    FXHV_VIL () : FXHV_LEVEL(DIGITAL_PR_VIL, VIL_MIN, VIL_MAX) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VIL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEDVL, pins, value);
}

// ***************************************************************************** 
// FXHV_VOH Property

class FXHV_VOH : public FXHV_LEVEL
{
public:                        
    FXHV_VOH () : FXHV_LEVEL(DIGITAL_PR_VOH, VOH_MIN, VOH_MAX) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VOH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PECVH, pins, value);
}

// ***************************************************************************** 
// FXHV_VOL Property

class FXHV_VOL : public FXHV_LEVEL
{
public:                        
    FXHV_VOL () : FXHV_LEVEL(DIGITAL_PR_VOL, VOL_MIN, VOL_MAX) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VOL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PECVL, pins, value);
}


// ***************************************************************************** 
// FXHV_IOH Property

class FXHV_IOH : public FXHV_LEVEL
{
public:
    FXHV_IOH () : FXHV_LEVEL(DIGITAL_PR_IOH, IOH_MIN, IOH_MAX)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_IOH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEISNK, pins, value);
}

// *****************************************************************************
// FXHV_IOHR Property

class FXHV_IOHR : public FXHV_LEVEL
{
public:
    FXHV_IOHR () : FXHV_LEVEL(DIGITAL_PR_IOHR, IOH_MIN, IOH_MIN, IOH_MIN,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_IOHR::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = IOH_MIN; // Range is represented as a negative value (per analog convention.)
}

// ***************************************************************************** 
// FXHV_IOL Property

class FXHV_IOL : public FXHV_LEVEL
{
public:                        
    FXHV_IOL () : FXHV_LEVEL(DIGITAL_PR_IOL, IOL_MIN, IOL_MAX)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_IOL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEISRC, pins, value);
}

// ***************************************************************************** 
// FXHV_IOLR Property

class FXHV_IOLR : public FXHV_LEVEL
{
public:                        
    FXHV_IOLR () : FXHV_LEVEL(DIGITAL_PR_IOLR, IOL_MAX, IOL_MAX, IOL_MAX,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_IOLR::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = IOL_MAX;
}

// ***************************************************************************** 
// FXHV_VREF Property

class FXHV_VREF : public FXHV_LEVEL
{
public:                        
    FXHV_VREF () : FXHV_LEVEL (DIGITAL_PR_VREF, VREF_MIN, VREF_MAX, 0, UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE))
    {
    }
    void Read (const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VREF::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEVREF, pins, value);
}

// ***************************************************************************** 
// FXHV_RLV Property

// Shouldn't write in hardware or in Cache
// SetVch shouldn't generate any error ever
// GetVch should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values
class FXHV_RLV : public FXHV_LEVEL
{
public:
    FXHV_RLV () : FXHV_LEVEL(DIGITAL_PR_RLV, -static_cast<double>(UTL_VOID_VALUE), UTL_VOID_VALUE, UTL_VOID_VALUE/* default value*/,
                                          UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_RLV::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}

// *****************************************************************************
// FXHV_VCH Property

// Shouldn't write in hardware or in Cache
// SetVch shouldn't generate any error ever
// GetVch should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class FXHV_VCH : public FXHV_LEVEL
{
public:                        
    FXHV_VCH () : FXHV_LEVEL(DIGITAL_PR_VCH, -static_cast<double>(UTL_VOID_VALUE), UTL_VOID_VALUE, UTL_VOID_VALUE/* default value*/,
                                          UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VCH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// ***************************************************************************** 
// FXHV_VCL Property

// Shouldn't write in hardware or in Cache
// SetVcl shouldn't generate any error ever
// GetVcl should return UTL_VOID_VALUE allways
// only DIGITAL.GetConstraints should return correct values
class FXHV_VCL : public FXHV_LEVEL
{
public:                        
    FXHV_VCL () :  FXHV_LEVEL(DIGITAL_PR_VCL, -static_cast<double>(UTL_VOID_VALUE), UTL_VOID_VALUE, UTL_VOID_VALUE/* default value*/,
                                           UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FXHV_VCL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// ***************************************************************************** 
// FXHV_EXEC_LEVELS Property

class FXHV_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    FXHV_EXEC_LEVELS () : UTL_PROPERTY_INT_PM1D(
                        DIGITAL_PR_EXEC_LEVELS,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                        XS_NUM_DIGITAL_CHANNELS,
                        -1), VihVilSep(VIH_VIL_SEP)
    {
    }
    bool Validate (const utl_IPinML& pins, const IntM1D &val)const;
    void Write (const utl_IPinML& pins, const IntM1D &val);

private:
    // don't call this function for vcl,vch. Thay don't have a cache, and not to need to be validated
    bool Validate(const utl_IPinML& pins, double minSep, DIGITAL_PR highPropId, bool updateHigh, DIGITAL_PR lowPropId,    bool updateLow,
        DIGITAL_PR vrefPropId = DIGITAL_PR_INVALID, bool updateVref = false) const
    {
        utl_IPinMLIter pi;

        FXHV_LEVEL* propHigh = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(highPropId));
        if( updateHigh && propHigh->ConstraintViolation() )
            return false;

        FXHV_LEVEL* propLow = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(lowPropId));
        if( updateLow && propLow->ConstraintViolation() )
            return false;

        if(vrefPropId != DIGITAL_PR_INVALID) {
            FXHV_LEVEL* propVref = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(vrefPropId));
            if(updateVref && propVref->ConstraintViolation())
                return false;
        }

        if(! minSep) //No minimum separation constraint
            return true;

        for (pi = pins.Begin(); !pi.End(); pi++)
        {
            int instance = (*pi).GetInstance();

            double high = updateHigh ? propHigh->GetTempCache(instance) : propHigh->GetCache(instance);
            double low = updateLow ? propLow->GetTempCache(instance) : propLow->GetCache(instance);

            if ( high - low < minSep)
            {
                FloatM1D highM1D(pins.GetNumPins()); 
                FloatM1D lowM1D(pins.GetNumPins());    
                FloatS minSepS(minSep);

                highM1D.SetUnits("V");
                lowM1D.SetUnits("V");
                minSepS.SetUnits("V");

                updateHigh ?  propHigh->GetTempCache(pins, highM1D) : propHigh->Get(pins, highM1D);
                updateLow ?  propLow->GetTempCache(pins, lowM1D) : propLow->Get(pins, lowM1D);

                bool updateBoth = updateHigh && updateLow;
                char message[64];
                sprintf(message, "Value%s violate%s minimum separation constraint for FXHV digital",
                        updateBoth ? "s" : "", updateBoth ? "" : "s");

                char propValDescr[12];
                sprintf(propValDescr, "Propert%s", (updateBoth ? "ies" : "y"));

                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    message,
                    *(pMan->GetCurrentPins()),
					UTL::NO_SITES,
                    propValDescr,
                    (updateBoth) ? propHigh->GetName() + "," + propLow->GetName() : (updateHigh ? propHigh->GetName() : propLow->GetName()),
                    StringS("Value") + (updateBoth ? " 1" : ""),
                    !updateLow ? highM1D : lowM1D,
                    StringS("Value ") + (updateBoth ? "2" : (updateHigh ? propLow->GetName() : propHigh->GetName())),
                    !updateLow ? lowM1D : highM1D,
                    "Minimun Separation Required",
					minSepS,
                            __FILE__,
                            __LINE__);

               return false;

            }

        }
        return true;
    }

    void Write(const utl_IPinML& pins, DIGITAL_PR propId, reg_names regName)
    {
        FXHV_LEVEL* property = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(propId));

        utl_IPinMLIter pi;
        for (pi = pins.Begin(); !pi.End(); pi++) {
            int instance = (*pi).GetInstance();
            evWrite(regName, *pi, property->GetTempCache(instance));
            property->SetCache(instance, property->GetTempCache(instance));
        }
    }

    void Write(const utl_IPinML& pins, DIGITAL_PR propId) const
	{
		FXHV_LEVEL* pr = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(propId));
		utl_IPinMLIter pi;
		for (pi = pins.Begin() ; !pi.End() ; pi++)	{
			double v = pr->GetTempCache((*pi).GetInstance());
			evWrite (PEVREF, *pi, v);
			evWrite (PEVTRM, *pi, v);
            pr->SetCache((*pi).GetInstance(), v); 
		}
	}

    void Write(const utl_IPinML& pins, DIGITAL_PR highPropId, reg_names highReg, DIGITAL_PR lowPropId, reg_names lowReg, double minSep) const
    {
        FXHV_LEVEL* propHigh = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(highPropId));
        FXHV_LEVEL* propLow = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(lowPropId));

        utl_IPinMLIter pi;
        for (pi = pins.Begin(); !pi.End(); pi++) 
        {
            int instance = (*pi).GetInstance();
            double prevLow = propLow->GetCache(instance);
            double thisHigh = propHigh->GetTempCache(instance);

            if(thisHigh - prevLow > minSep)
            {
                evWrite(highReg, *pi, propHigh->GetTempCache(instance));
                propHigh->SetCache(instance, propHigh->GetTempCache(instance));
            }

            evWrite(lowReg, *pi, propLow->GetTempCache(instance));
            propLow->SetCache(instance, propLow->GetTempCache(instance));

            if(thisHigh - prevLow <= minSep)
            {
                evWrite(highReg, *pi, propHigh->GetTempCache(instance));
                propHigh->SetCache(instance, propHigh->GetTempCache(instance));
            }
        }
    }


    void Write(const utl_IPinML& pins, DIGITAL_PR highPropId, reg_names highReg, DIGITAL_PR lowPropId, reg_names lowReg,
        DIGITAL_PR vrefPropId = DIGITAL_PR_INVALID, reg_names vrefReg = PEVREF    ) const
    {
        FXHV_LEVEL* propHigh = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(highPropId));
        FXHV_LEVEL* propLow = static_cast<FXHV_LEVEL*>(pMan->GetPropertyInstance(lowPropId));

        utl_IPinMLIter pi;
        for (pi = pins.Begin(); !pi.End(); pi++) 
        {
            int instance = (*pi).GetInstance();

            evWrite(lowReg, *pi, propLow->GetTempCache(instance));
            propLow->SetCache(instance, propLow->GetTempCache(instance));

            evWrite(highReg, *pi, propHigh->GetTempCache(instance));
            propHigh->SetCache(instance, propHigh->GetTempCache(instance));

        } 
    }

    const double VihVilSep;
};

bool FXHV_EXEC_LEVELS::Validate (const utl_IPinML& pins, const IntM1D &val) const 
{

    FXHV_LEVEL* propHigh, *propLow, *propVref;
    bool updateHigh, updateLow, updateVref;
    const int& task_value = val.GetScalarValue();

    switch(task_value) 
    {
        case DIGITAL_TASK_VIH:
            return Validate(pins, VihVilSep, DIGITAL_PR_VIH, true, DIGITAL_PR_VIL, false);
        case DIGITAL_TASK_VIL:
            return Validate(pins, VihVilSep, DIGITAL_PR_VIH, false, DIGITAL_PR_VIL, true);
        case DIGITAL_TASK_VIHVIL:
            return Validate(pins, VihVilSep, DIGITAL_PR_VIH, true, DIGITAL_PR_VIL, true);

        case DIGITAL_TASK_VOH:
            return Validate(pins, 0, DIGITAL_PR_VOH, true, DIGITAL_PR_VOL, false);
        case DIGITAL_TASK_VOL:
            return Validate(pins, 0, DIGITAL_PR_VOH, false, DIGITAL_PR_VOL, true);
        case DIGITAL_TASK_VOHVOL:
            return Validate(pins, 0, DIGITAL_PR_VOH, true, DIGITAL_PR_VOL, true);

        case DIGITAL_TASK_IOH:
            return Validate(pins, 0, DIGITAL_PR_IOH, true, DIGITAL_PR_IOL, false);
        case DIGITAL_TASK_IOL:
            return Validate(pins, 0, DIGITAL_PR_IOH, false, DIGITAL_PR_IOL, true);
        case DIGITAL_TASK_IOHIOL:
            return Validate(pins, 0, DIGITAL_PR_IOH, true, DIGITAL_PR_IOL, true, DIGITAL_PR_VREF, true);
        case DIGITAL_TASK_VREF:
            return Validate(pins, 0, DIGITAL_PR_IOH, false, DIGITAL_PR_IOL, false, DIGITAL_PR_VREF, true);

        // not supported
        case DIGITAL_TASK_RLV:
        case DIGITAL_TASK_VCH:
        case DIGITAL_TASK_VCL:
        case DIGITAL_TASK_VCHVCL:
            return true;
        default:
            return true;
    }
}

void FXHV_EXEC_LEVELS::Write (const utl_IPinML& pins, const IntM1D &val)
{
    const int task_value = val.GetScalarValue();
    switch(task_value) 
    {
        case DIGITAL_TASK_VIH:
            Write(pins, DIGITAL_PR_VIH, PEDVH);
            break;
        case DIGITAL_TASK_VIL:
            Write(pins, DIGITAL_PR_VIL, PEDVL);
            break;
        case DIGITAL_TASK_VIHVIL:
            Write(pins, DIGITAL_PR_VIH, PEDVH, DIGITAL_PR_VIL, PEDVL, VihVilSep);
            break;
        case DIGITAL_TASK_VOHVOL:
            Write(pins, DIGITAL_PR_VOH, PECVH, DIGITAL_PR_VOL, PECVL);
            break;
        case DIGITAL_TASK_VOH:
            Write(pins, DIGITAL_PR_VOH, PECVH);
            break;
        case DIGITAL_TASK_VOL:
            Write(pins, DIGITAL_PR_VOL, PECVL);
            break;
        case DIGITAL_TASK_IOHIOL:
            Write(pins, DIGITAL_PR_IOH, PEISNK, DIGITAL_PR_IOL, PEISRC);
			Write(pins, DIGITAL_PR_VREF);
            break;
        case DIGITAL_TASK_IOH:
            Write(pins, DIGITAL_PR_IOH, PEISNK);
            break;
        case DIGITAL_TASK_IOL:
            Write(pins, DIGITAL_PR_IOL, PEISRC);
            break;
        case DIGITAL_TASK_VREF:
            Write(pins, DIGITAL_PR_VREF);
            break;

        // not supported
        case DIGITAL_TASK_RLV:
        case DIGITAL_TASK_VCHVCL:
        case DIGITAL_TASK_VCH:
        case DIGITAL_TASK_VCL:
            break;
        default:
            break;
    }
    static UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    DelayManager->QueueSystemDelay (LEVEL_DAC_DELAY);
}

class FXHV_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
    friend class FXHV_MCL_EXEC;
public:
    FXHV_LVL_INTR ():UTL_PROPERTY_STRUCT_PINML( UTL::DIGITAL_PR_LVL_INTR,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ))
         {
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


typedef enum {V_NONE = 0, V_L, V_H, V_LH} V_FLAGS;

void FXHV_LVL_INTR::Write(const utl_IPinML &pins,    const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levelsStruct = (UTLLevelsStruct&)value;
    if (levelsStruct.Type != UTL::DIGITAL_COLUMN) 
        UTL_ReportError(UTL_ERR_INTERNAL, "Digital Column interpreter is invoked for non Digital Column");

    unsigned int id = levelsStruct.LevelsObjID;
    int columnIndex = levelsStruct.ColumnIndex;

    UTLLevels utlLevels(id);
    UTLDigitalColumn levelsColumn = utlLevels.GetDigitalColumn(columnIndex);

    UTL::Expression pinExpr = levelsColumn.GetPins();
    UTL::Expression valueExpr;

    //For levels subject to min separation constrain save usage flags
    //to be used during Validation of min separation constraint
    V_FLAGS vlFlags;

         vlFlags    = levelsColumn.GetVil() != 
        UTL_VOID && levelsColumn.GetVih() != UTL_VOID ? V_LH 
        : levelsColumn.GetVil() != UTL_VOID ? V_L 
        : levelsColumn.GetVih() != UTL_VOID ? V_H 
        : V_NONE;

	int hw_type = FXHV_DRIVER::GetInstance()->GetHWType()+
    	          UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT;
    intptr_t driver_id = FXHV_DRIVER::GetInstance()->GetDriverID();
    
    valueExpr = (vlFlags == V_LH) ? levelsColumn.GetVihVil() : levelsColumn.GetVih();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_VIH, pinExpr, valueExpr, vlFlags);
    }
    valueExpr = (vlFlags == V_LH) ? levelsColumn.GetVilVih() : levelsColumn.GetVil();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_VIL, pinExpr, valueExpr, vlFlags);
    }


    valueExpr = levelsColumn.GetVol();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_VOL, pinExpr, valueExpr, V_NONE);
    }

    valueExpr = levelsColumn.GetVoh();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_VOH, pinExpr, valueExpr, V_NONE);
    }

    valueExpr = levelsColumn.GetIol();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_IOL, pinExpr, valueExpr, V_NONE);
    }

    valueExpr = levelsColumn.GetIoh();
    if ( valueExpr != UTL_VOID) {
         levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_IOH, pinExpr, valueExpr, V_NONE);
    }

    valueExpr = levelsColumn.GetVref();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_VREF, pinExpr, valueExpr, V_NONE);
    }

    // Unsupported resources (Do not add.)
    // - DIG_RLV
    // - DIG_VCH
    // - DIG_VCL
}


class FXHV_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    FXHV_MCL_EXEC() : UTL_PROPERTY_STRUCT_PINML(
            UTL::DIGITAL_PR_MCL_LEVELS,
            UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)
            ) 
    {
    }

    void Write(const utl_IPinML &pins, V_FLAGS vlhUsage, DIGITAL_LEVELS_TASK task);
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


// This function is called for levels subject to min separation constraint 
// Writes the value in case one of the pairs is empty.
// If both cell (e.g vih and vil) are nonempty writes both high and
// low values on a call from the last paired cell
void FXHV_MCL_EXEC::Write(const utl_IPinML &pins, V_FLAGS vlhUsage, DIGITAL_LEVELS_TASK task) 
{
        static bool flip = true;
        // if either high or low voltage cell is empty
        if (vlhUsage == V_L || vlhUsage == V_H) {
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), task));
            return;
        }

        //switch this value before the WriteProperty call since it never comes back on error
        if(flip = !flip) //if both low and high voltage cells are non empty.
            // write both high and low values 
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, IntM1D(pins.GetNumPins(), task));
}


void FXHV_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;

    FloatM1D levelValue(pins.GetNumPins(), mclStruct.Value);
    IntM1D taskValue(pins.GetNumPins());

    V_FLAGS vlhUsage = V_FLAGS(mclStruct.Modifier);

    switch (PARAMS_ENUM(mclStruct.Id))
    {
        case DIG_VIL:
            pMan->WriteProperty(DIGITAL_PR_VIL, pins, levelValue );
            Write(pins, vlhUsage, vlhUsage == V_LH ? DIGITAL_TASK_VIHVIL : DIGITAL_TASK_VIL);
            break;
        case DIG_VIH:
            pMan->WriteProperty(DIGITAL_PR_VIH, pins, levelValue);
            Write(pins, vlhUsage, vlhUsage == V_LH ? DIGITAL_TASK_VIHVIL : DIGITAL_TASK_VIH);
            break;
        case DIG_VOL:
            pMan->WriteProperty(DIGITAL_PR_VOL, pins, levelValue );    
            taskValue = DIGITAL_TASK_VOL;
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, taskValue);
            break;
        case DIG_VOH:
            pMan->WriteProperty(DIGITAL_PR_VOH, pins, levelValue );    
            taskValue = DIGITAL_TASK_VOH;
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, taskValue);
            break;
        case DIG_IOL:
            pMan->WriteProperty(DIGITAL_PR_IOL, pins, levelValue );    
            taskValue = DIGITAL_TASK_IOL;
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, taskValue);
            break;
        case DIG_IOH:
            pMan->WriteProperty(DIGITAL_PR_IOH, pins, levelValue );    
            taskValue = DIGITAL_TASK_IOH;
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, taskValue);
            break;
        case DIG_VREF:
            pMan->WriteProperty(DIGITAL_PR_VREF, pins, levelValue );    
            taskValue = DIGITAL_TASK_VREF;
            pMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, pins, taskValue);
            break;

        //not supported
        case DIG_RLV:
        case DIG_CLAMP_LO:
        case DIG_CLAMP_HI:
            break;
        default:
            break;
    }
}


void FXHV_DRIVER::InitializeLevels()
{
    pMan = GetPropertyManager();

    RegisterProperty (new FXHV_VIH ());
    RegisterProperty (new FXHV_VIL ());
    RegisterProperty (new FXHV_VOH ());
    RegisterProperty (new FXHV_VOL ());
    RegisterProperty (new FXHV_IOH ());
    RegisterProperty (new FXHV_IOHR ());
    RegisterProperty (new FXHV_IOL ());
    RegisterProperty (new FXHV_IOLR ());
    RegisterProperty (new FXHV_VREF ());
    RegisterProperty (new FXHV_RLV ());
    RegisterProperty (new FXHV_VCL ());
    RegisterProperty (new FXHV_VCH ());

    RegisterProperty (new FXHV_EXEC_LEVELS ());
    RegisterProperty (new FXHV_LVL_INTR()); 
    RegisterProperty (new FXHV_MCL_EXEC()); 
}
