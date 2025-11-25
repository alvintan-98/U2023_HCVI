// ***************************************************************************** 
// fx2_digital_levels.cpp
// This is the physical driver for the levels syntax of theFX2 digital. 
// ***************************************************************************** 
//
#include <UnisonDriver.h>
#include "fx2_digital.h"
#include "include/dev/UTLDigitalSupport.h"
#include <FX1_tester_specific.hxx>

#include "XS_Utilities.h"
#include "fx2_digital_levels.h"
#include "UTL_ModelInterface.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// Properties classes

// ***************************************************************************** 
// FX2_LEVEL - Base class for FX2 levels, combines comon features for all FX2 level properties

class FX2_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    
    using UTL_PROPERTY_FLOAT_PM1D::SetCache;//to call PROPERTY_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>::SetCache;
        
    FX2_LEVEL (DIGITAL_PR propertyId, double min, double max,    double initVal = 0,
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

    virtual ~FX2_LEVEL()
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

void FX2_LEVEL::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    min = minLimit;
    max = maxLimit;
}

void FX2_LEVEL::GetConstraints(double &min, double &max) const
{
    min = minLimit;
    max = maxLimit;
}


// ***************************************************************************** 
// FX2_VIH Property

class FX2_VIH : public FX2_LEVEL
{
public:
    FX2_VIH () : FX2_LEVEL(DIGITAL_PR_VIH, VIH_MIN , VIH_MAX, VIH_VIL_SEP ) // initialize VIH to min separation constraint , VIL to 0 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_VIH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEDVH, pins, value);
}

// ***************************************************************************** 
// FX2_VIL Property

class FX2_VIL : public FX2_LEVEL
{
public:                        
    FX2_VIL () : FX2_LEVEL(DIGITAL_PR_VIL, VIL_MIN, VIL_MAX) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_VIL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEDVL, pins, value);
}

// ***************************************************************************** 
// FX2_VOH Property

class FX2_VOH : public FX2_LEVEL
{
public:                        
    FX2_VOH () : FX2_LEVEL(DIGITAL_PR_VOH, VOH_MIN, VOH_MAX) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_VOH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PECVH, pins, value);
}

// ***************************************************************************** 
// FX2_VOL Property

class FX2_VOL : public FX2_LEVEL
{
public:                        
    FX2_VOL () : FX2_LEVEL(DIGITAL_PR_VOL, VOL_MIN, VOL_MAX) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_VOL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PECVL, pins, value);
}

// ***************************************************************************** 
// FX2_IOH Property

class FX2_IOH : public FX2_LEVEL
{
public:
    FX2_IOH () : FX2_LEVEL(DIGITAL_PR_IOH, IOH_MIN, IOH_MAX)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_IOH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEISNK, pins, value);
}

// *****************************************************************************
// FX2_IOHR Property

class FX2_IOHR : public FX2_LEVEL
{
public:
    FX2_IOHR () : FX2_LEVEL(DIGITAL_PR_IOHR, IOH_MIN, IOH_MIN, IOH_MIN,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_IOHR::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = IOH_MIN;  // Range is represented as a negative value (per analog convention.)
}

// ***************************************************************************** 
// FX2_IOL Property

class FX2_IOL : public FX2_LEVEL
{
public:                        
    FX2_IOL () : FX2_LEVEL(DIGITAL_PR_IOL, IOL_MIN, IOL_MAX)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_IOL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PEISRC, pins, value);
}

// ***************************************************************************** 
// FX2_IOLR Property
//

class FX2_IOLR : public FX2_LEVEL
{
public:                        
    FX2_IOLR () : FX2_LEVEL(DIGITAL_PR_IOLR, IOL_MAX, IOL_MAX, IOL_MAX,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_IOLR::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = IOL_MAX;
}

// ***************************************************************************** 
// FX2_VREF Property

class FX2_VREF : public FX2_LEVEL
{
public:                    
	//minLimit/maxLimit member variable defined in FX2_LEVEL are used for vttMin/vttMax that are defined 
	//here as member references to them. For hvvt min and max new member vars are defined here.
    FX2_VREF () : FX2_LEVEL (DIGITAL_PR_VREF, VREF_MIN, VREF_MAX, 0, UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)), 
	hvttMin(HVTT_MIN), 
	hvttMax(HVTT_MAX), 
	vttMin(minLimit), 
	vttMax(maxLimit)
    {
    }
    void Read (const utl_IPinML& pins, FloatM1D& value);
    void Get (const utl_IPinML& pins, FloatM1D& value);
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max)const;
    void GetConstraints(int hardware_type_id, double& min, double& max) const;
private:
	const double hvttMin;
	const double hvttMax;
	const double& vttMin;//reference to minLimit, defined in FX2_LEVEL
	const double& vttMax;//reference to maxLimit, defined in FX2_LEVEL
};

void FX2_VREF::Read (const utl_IPinML& pins, FloatM1D& value)
{
    DigitalLoadModeM1D load_mode (pins.GetNumPins());
    pMan->GetProperty (DIGITAL_PR_LOADMODE, pins, load_mode);
    utl_IPinMLIter pi;
    utl_IREnumM1DIter load_mode_iter (load_mode, pi);
    utl_IRWFloatM1DIter value_iter (value, pi);
    double reg_val = 0.0;
    for (pi = pins.Begin (); !pi.End (); pi++) {
        switch (*load_mode_iter) {
            case DIGITAL_LD_MODE_VTT:
                evRead (PEVTRM, *pi, reg_val);
                break;
            case DIGITAL_LD_MODE_HVTT:
                evRead (PEHVTRM, *pi, reg_val);
                break;
            default:
                evRead (PEVREF, *pi, reg_val);
                break;
        }
	*value_iter = reg_val;
    }
}

void FX2_VREF::Get (const utl_IPinML& pins, FloatM1D& value) {
        Read (pins, value);
}

void FX2_VREF::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
	DigitalLoadModeM1D load_mode (pins.GetNumPins());
	//Get load mode from PEMODE cache 
    pMan->GetProperty (DIGITAL_PR_LOADMODE, pins, load_mode);
    utl_IPinMLIter pi;

    utl_IREnumM1DIter li (load_mode, pi);
    utl_IRWFloatM1DIter mini (min, pi);
    utl_IRWFloatM1DIter maxi (max, pi);

	for(pi = pins.Begin(); !pi.End(); pi++)
	{
		switch (*li){
			case DIGITAL_LD_MODE_OFF:         // -2V, 6.5V
			case DIGITAL_LD_MODE_ACTIVE_LOAD: // -2V, 6.5V
			case DIGITAL_LD_MODE_VTT:         // -2V, 6.5V
				*mini = vttMin;
				*maxi = vttMax;
				break;
			case DIGITAL_LD_MODE_HVTT:        // -2V, 13V
				*mini = hvttMin; 
				*maxi = hvttMax;
		}
	}
}


void FX2_VREF::GetConstraints(int hwtype, double& min, double& max) const
{
    min = vttMin;
    max = hvttMax;
}

// *****************************************************************************
// FX2_RLV Property

// Shouldn't write in hardware or in Cache
// SetRlv shouldn't generate any error ever
// GetRlv should return UTL_VOID_VALUE always
// only DIGITAL.GetConstraints should return correct values

class FX2_RLV : public FX2_LEVEL
{
public:
    FX2_RLV () : FX2_LEVEL(DIGITAL_PR_RLV, -static_cast<double>(UTL_VOID_VALUE), UTL_VOID_VALUE, UTL_VOID_VALUE/* default value*/,
                                          UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_RLV::Read (const utl_IPinML& pins, FloatM1D& value)
{
    value = UTL_VOID_VALUE;
}


// ***************************************************************************** 
// FX2_VCH Property

class FX2_VCH : public FX2_LEVEL
{
public:                        
    FX2_VCH () : FX2_LEVEL(DIGITAL_PR_VCH, VCH_MIN, VCH_MAX, VCH_MAX)
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_VCH::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PETCH, pins, value);
}

// ***************************************************************************** 
// FX2_VCL Property

class FX2_VCL : public FX2_LEVEL
{
public:                        
    FX2_VCL () : FX2_LEVEL(DIGITAL_PR_VCL, VCL_MIN, VCL_MAX, VCL_MIN) 
    {
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
};

void FX2_VCL::Read (const utl_IPinML& pins, FloatM1D& value)
{
    evRead(PETCL, pins, value);
}


// ***************************************************************************** 
// FX2_EXEC_LEVELS Property

class FX2_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    FX2_EXEC_LEVELS () : UTL_PROPERTY_INT_PM1D(
                        DIGITAL_PR_EXEC_LEVELS,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
                        XS_NUM_DIGITAL_CHANNELS,
                        -1), VihVilSep(VIH_VIL_SEP), VchVclSep(VCH_VCL_SEP)
    {
    }
    bool Validate (const utl_IPinML& pins, const IntM1D &val)const;
    void Write (const utl_IPinML& pins, const IntM1D &val);

private:
    bool Validate(const utl_IPinML& pins, double minSep, DIGITAL_PR highPropId, bool updateHigh, DIGITAL_PR lowPropId,    bool updateLow,
        DIGITAL_PR vrefPropId = DIGITAL_PR_INVALID, bool updateVref = false) const
    {
        utl_IPinMLIter pi;

        FX2_LEVEL* propHigh = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(highPropId));
        if( updateHigh && propHigh->ConstraintViolation() )
            return false;

        FX2_LEVEL* propLow = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(lowPropId));
        if( updateLow && propLow->ConstraintViolation() )
            return false;

        if(vrefPropId != DIGITAL_PR_INVALID) {
            FX2_LEVEL* propVref = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(vrefPropId));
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
                sprintf(message, "Value%s violate%s minimum separation constraint for FX2 digital",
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
        FX2_LEVEL* property = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(propId));

        utl_IPinMLIter pi;
        for (pi = pins.Begin(); !pi.End(); pi++) {
            int instance = (*pi).GetInstance();
            evWrite(regName, *pi, property->GetTempCache(instance));
            property->SetCache(instance, property->GetTempCache(instance));
        }
    }

    void Write(const utl_IPinML& pins, DIGITAL_PR propId, bool resetVref = false) const
	{
		FX2_LEVEL* pr = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(propId));

		if (resetVref) { // init. all
			utl_IPinMLIter piter;

			for (piter = pins.Begin() ; !piter.End() ; piter++)	{
				double v = pr->GetTempCache((*piter).GetInstance());
				// reset VTT
				evWrite (PEVTRM, *piter, v);
				// reset HVTT
				evWrite (PEHVTRM, *piter, v);
				// reset VREF
				evWrite (PEVREF, *piter, v);
			}
		}
		else {
			DigitalLoadModeM1D load_mode (pins.GetNumPins());
			pMan->GetProperty (DIGITAL_PR_LOADMODE, pins, load_mode);
			utl_IPinMLIter piter;
			utl_IREnumM1DIter load_mode_iter (load_mode, piter);

			for (piter = pins.Begin() ; !piter.End() ; piter++)	{
				double v = pr->GetTempCache((*piter).GetInstance());
				switch (*load_mode_iter) {
					case DIGITAL_LD_MODE_VTT:
						evWrite (PEVTRM, *piter, v);
						break;
					case DIGITAL_LD_MODE_HVTT:
						evWrite (PEVTRM, *piter, v);   // hardware requires a write to PEVTRM and PEHVTRM for HVTT
						evWrite (PEHVTRM, *piter, v);
						break;
					default:
						evWrite (PEVREF, *piter, v);
						break;
				}
			}
		}
	}

    void Write(const utl_IPinML& pins, DIGITAL_PR highPropId, reg_names highReg, DIGITAL_PR lowPropId, reg_names lowReg, double minSep) const
    {
        FX2_LEVEL* propHigh = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(highPropId));
        FX2_LEVEL* propLow = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(lowPropId));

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


    void Write(const utl_IPinML& pins, DIGITAL_PR highPropId, reg_names highReg, DIGITAL_PR lowPropId, reg_names lowReg) const
    {
        FX2_LEVEL* propHigh = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(highPropId));
        FX2_LEVEL* propLow = static_cast<FX2_LEVEL*>(pMan->GetPropertyInstance(lowPropId));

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
    const double VchVclSep;
};

bool FX2_EXEC_LEVELS::Validate (const utl_IPinML& pins, const IntM1D &val) const 
{

    FX2_LEVEL* propHigh, *propLow, *propVref;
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
        case DIGITAL_TASK_VREF_INITIALIZE:
            return Validate(pins, 0, DIGITAL_PR_IOH, false, DIGITAL_PR_IOL, false, DIGITAL_PR_VREF, true);

        case DIGITAL_TASK_VCH:
            return Validate(pins, VchVclSep, DIGITAL_PR_VCH, true, DIGITAL_PR_VCL, false);
        case DIGITAL_TASK_VCL:
            return Validate(pins, VchVclSep, DIGITAL_PR_VCH, false, DIGITAL_PR_VCL, true);
        case DIGITAL_TASK_VCHVCL:
            return Validate(pins, VchVclSep, DIGITAL_PR_VCH, true, DIGITAL_PR_VCL, true);

        default:
            return true;
    }
}

void FX2_EXEC_LEVELS::Write (const utl_IPinML& pins, const IntM1D &val)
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
        case DIGITAL_TASK_VREF_INITIALIZE:
            Write(pins, DIGITAL_PR_VREF, true);
            break;
        case DIGITAL_TASK_VCHVCL:
            evWrite(DCLCR, pins, IntS(EVr_TERMINTAION_CLAMP_ENABLE));
            Write(pins, DIGITAL_PR_VCH, PETCH, DIGITAL_PR_VCL, PETCL, VchVclSep);
            break;
        case DIGITAL_TASK_VCH:
            evWrite(DCLCR, pins, IntS(EVr_TERMINTAION_CLAMP_ENABLE));
            Write(pins, DIGITAL_PR_VCH, PETCH);
            break;
        case DIGITAL_TASK_VCL:
            evWrite(DCLCR, pins, IntS(EVr_TERMINTAION_CLAMP_ENABLE));
            Write(pins, DIGITAL_PR_VCL, PETCL);
            break;
        // Unsupported resources
        case DIGITAL_TASK_RLV:
        default:
            break;
    }
    static UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    DelayManager->QueueSystemDelay (LEVEL_DAC_DELAY);
}

class FX2_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
    friend class FX2_MCL_EXEC;
public:
    FX2_LVL_INTR ():UTL_PROPERTY_STRUCT_PINML( UTL::DIGITAL_PR_LVL_INTR,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ))
         {
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


typedef enum {V_NONE = 0, V_L, V_H, V_LH} V_FLAGS;

void FX2_LVL_INTR::Write(const utl_IPinML &pins,    const UTL_GENERIC_STRUCT &value)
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

	int hw_type = FX2_DRIVER::GetInstance()->GetHWType()+
    	          UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT;
    intptr_t driver_id = FX2_DRIVER::GetInstance()->GetDriverID();
    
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

    vlFlags = levelsColumn.GetClampHi() != UTL_VOID && levelsColumn.GetClampLo() != UTL_VOID ? V_LH 
        : levelsColumn.GetClampLo() != UTL_VOID ? V_L 
        : levelsColumn.GetClampHi() != UTL_VOID ? V_H 
        : V_NONE;

    valueExpr = (vlFlags == V_LH) ? levelsColumn.GetClampLoHi() : levelsColumn.GetClampLo();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_CLAMP_LO, pinExpr, valueExpr, vlFlags);
    }
    valueExpr = (vlFlags == V_LH) ? levelsColumn.GetClampHiLo() : levelsColumn.GetClampHi();
    if ( valueExpr != UTL_VOID) {
        levelsColumn.AddHardwareCell(hw_type, UTL::DIGITAL_PR_MCL_LEVELS, driver_id, UTL::DIG_CLAMP_HI, pinExpr, valueExpr, vlFlags);
    }

    // Unsupported resources (Do not add.)
    // - DIG_RLV
}


class FX2_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    FX2_MCL_EXEC() : UTL_PROPERTY_STRUCT_PINML(
            UTL::DIGITAL_PR_MCL_LEVELS,
            UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)
            ) 
    {
    }

    // This function is called for levels subject to min separation constraint 
    // Writes the value in case one of the pairs is empty.
    // If both cell (e.g vih and vil) are nonempty writes both high and
    // low values on a call from the last paired cell
    void Write(const utl_IPinML &pins, V_FLAGS vlhUsage, DIGITAL_LEVELS_TASK task);
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


// This function is called for levels subject to min separation constraint 
// Writes the value in case one of the pairs is empty.
// If both cell (e.g vih and vil) are nonempty writes both high and
// low values on a call from the last paired cell

void FX2_MCL_EXEC::Write(const utl_IPinML &pins, V_FLAGS vlhUsage, DIGITAL_LEVELS_TASK task) 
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


void FX2_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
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
        case DIG_CLAMP_LO:
            pMan->WriteProperty(DIGITAL_PR_VCL, pins, levelValue );
            Write(pins, vlhUsage, vlhUsage == V_LH ? DIGITAL_TASK_VCHVCL : DIGITAL_TASK_VCL);
            break;
        case DIG_CLAMP_HI:
            pMan->WriteProperty(DIGITAL_PR_VCH, pins, levelValue);
            Write(pins, vlhUsage, vlhUsage == V_LH ? DIGITAL_TASK_VCHVCL : DIGITAL_TASK_VCH);
            break;
        // Not supported
        case DIG_RLV:
        default:
            break;
    }
}


void FX2_DRIVER::InitializeLevels()
{
    pMan = GetPropertyManager();

    RegisterProperty (new FX2_VIH ());
    RegisterProperty (new FX2_VIL ());
    RegisterProperty (new FX2_VOH ());
    RegisterProperty (new FX2_VOL ());
    RegisterProperty (new FX2_IOH ());
    RegisterProperty (new FX2_IOHR ());
    RegisterProperty (new FX2_IOL ());
    RegisterProperty (new FX2_IOLR ());
    RegisterProperty (new FX2_VREF ());
    RegisterProperty (new FX2_RLV ());
    RegisterProperty (new FX2_VCL ());
    RegisterProperty (new FX2_VCH ());

    RegisterProperty (new FX2_EXEC_LEVELS ());
    RegisterProperty (new FX2_LVL_INTR()); 
    RegisterProperty (new FX2_MCL_EXEC()); 
}
