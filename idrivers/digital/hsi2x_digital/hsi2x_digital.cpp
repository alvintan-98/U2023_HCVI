// *****************************************************************************
// hsi2x_digital.cpp
// This is the physical driver for the HSI2x instrument.
// *****************************************************************************

#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>
#include "hsi2x_digital_driver.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/UTLPatSetupSupport.h"  // for UTLDigitalSetupSupport
#include "/vobs/idrivers/support_lib/hsi_digital/burst/HSI_PatternExec.h"
#include <sstream>
#include <boost/algorithm/string.hpp>

using namespace LTXC;

static UTL_PROPERTY_MANAGER* propMgr;

static const char *GetInstrumentName(int hwtype)
{
    UTL_RESOURCE_MANAGER *res_mngr = UTL_RESOURCE_MANAGER::instance();
    if (res_mngr != NULL) 
        return res_mngr -> GetHardwareTypeName (hwtype);

    return "UNDEF";
}

// *****************************************************************************
// HSI2x Connection APIs
// *****************************************************************************

class HSI2X_DCL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

  HSI2X_DCL(int maxChannels) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
      DIGITAL_PR_DCL_PATH,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      CONNECT_OFF)
    {
    }
    
    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
    bool Validate (const utl_IPinML& pins, const ConnectStateM1D& value) const;
};

void HSI2X_DCL::Read(const utl_IPinML& pins, ConnectStateM1D& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to GetConnectState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

bool HSI2X_DCL::Validate(const utl_IPinML& pins, const ConnectStateM1D& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to Connect/Disconnect for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}

class HSI2X_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML 
{
public:
    HSI2X_CONNECT_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
        // Intentionally left blank
    }

    bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const;
};

bool HSI2X_CONNECT_SETUP::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to Connect/Disconnect for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}

class HSI2X_ALL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HSI2X_ALL (int maxChannels, CONNECT_STATE state = CONNECT_OFF) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_ALL_PATH,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        state)
    {
        AddConstraint(CONNECT_OFF);
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value)
    {
        //intentionally left blank. Error message for DIGITAL.Disconnect is set in DIGITAL_PR_CONNECT_SETUP. 
    }
};

class HSI2X_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HSI2X_ABUS () : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
        DIGITAL_PR_ABUS_PATH,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        0.0,
        CONNECT_OFF)
    {
    }

    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
};

void HSI2X_ABUS::Read(const utl_IPinML& pins, ConnectStateM1D& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to GetConnectState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

class HSI2X_LIN : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HSI2X_LIN () : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
        DIGITAL_PR_LIN_DCL_PATH,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        0.0,
        CONNECT_OFF)
    {
    }

    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
    bool Validate(const utl_IPinML& pins, const ConnectStateM1D& value) const;
};

void HSI2X_LIN::Read(const utl_IPinML& pins, ConnectStateM1D& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to GetConnectState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

bool HSI2X_LIN::Validate(const utl_IPinML& pins, const ConnectStateM1D& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to Connect/Disconnect for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}

class HSI2X_CAN : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    HSI2X_CAN () : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
        DIGITAL_PR_CAN_DCL_PATH,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        0.0,
        CONNECT_OFF)
    {
    }

    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
    bool Validate(const utl_IPinML& pins, const ConnectStateM1D& value) const;
};

void HSI2X_CAN::Read(const utl_IPinML& pins, ConnectStateM1D& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to GetConnectState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

bool HSI2X_CAN::Validate(const utl_IPinML& pins, const ConnectStateM1D& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to Connect/Disconnect for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}

// *****************************************************************************
// HSI2x Levels APIs
// *****************************************************************************

// *****************************************************************************
// Class for level properties that are not supported by HSI2x
// *****************************************************************************
class HSI2x_LEVEL_NoSupport : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSI2x_LEVEL_NoSupport( int maxChannels, DIGITAL_PR propId, double init = UTL_VOID_VALUE ) :
                                  UTL_PROPERTY_FLOAT_PM1D( propId, 
                                                           UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE), 
                                                           maxChannels, init ),
                                  minLimit(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT), 
                                  maxLimit(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT)
    {
        // Intentionally left blank
    }
    void Read(const utl_IPinML& pins, FloatM1D& value);
    void Write(const utl_IPinML& pins, const FloatM1D& value);

    void GetConstraints(double &min, double &max) const;

protected:
    const double minLimit;
    const double maxLimit;
};

void HSI2x_LEVEL_NoSupport::GetConstraints(double &min, double &max) const
{
    max = maxLimit;
    min = minLimit;
}

void HSI2x_LEVEL_NoSupport::Read(const utl_IPinML& pins, FloatM1D& /*value*/)
{
    DIGITAL_PR propId = (DIGITAL_PR)GetID();
    std::string name((const char *)propMgr->GetPropertyName(propId));
    boost::to_lower(name);
    name[0] = std::toupper(name[0]);   
    if (propId == DIGITAL_PR_IOHR || propId == DIGITAL_PR_IOLR) {
        int nameSz(name.length());
        name[nameSz-1] = std::toupper(name[nameSz-1]);
        name += "ange";
    }
    std::stringstream err_str;
    err_str << "Unable to Get" << name << " for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}
void HSI2x_LEVEL_NoSupport::Write(const utl_IPinML& pins, const FloatM1D& /*value*/)
{
    DIGITAL_PR propId = (DIGITAL_PR)GetID();
    std::string name((const char *)propMgr->GetPropertyName(propId));
    boost::to_lower(name);
    name[0] = std::toupper(name[0]);
    if (propId == DIGITAL_PR_IOHR || propId == DIGITAL_PR_IOLR) {
        int nameSz(name.length());
        name[nameSz-1] = std::toupper(name[nameSz-1]);
        name += "ange";
    }    
    std::stringstream err_str;
    err_str << "Unable to Set" << name << " for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}


// *****************************************************************************
// HSI2x Modes Properties
// *****************************************************************************

class HSI2X_DRIVEMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:
    HSI2X_DRIVEMODE (int maxChannels, DIGITAL_DRV_MODE drvMode = DIGITAL_DRV_MODE_PATTERN) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>(DIGITAL_PR_DRVMODE,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
    maxChannels,
    drvMode)
  {
  }

  void Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalDrvModeM1D& value);
  static  UTL_PROPERTY_MANAGER *  GetSerdesPropertyManager();
};

void HSI2X_DRIVEMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
{    
    utl_IPinML txPins(pins); 
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerdesPropertyManager(); 
    std::stringstream err_str;
    
    if (value.GetDataConfig() == SV_SCALAR_S) 
    {
        SERDES_DRV_MODE drvMode(SERDES_DRV_MODE_PAT);
        switch ((DIGITAL_DRV_MODE)value.GetScalarValue()) {
        case DIGITAL_DRV_MODE_LOW:
            drvMode = SERDES_DRV_MODE_LOW;
            break;
        case DIGITAL_DRV_MODE_HIGH:
            drvMode = SERDES_DRV_MODE_HIGH;
            break;
        case DIGITAL_DRV_MODE_ON:
            drvMode = SERDES_DRV_MODE_PAT;
            break;
        case DIGITAL_DRV_MODE_PATTERN:
            drvMode = SERDES_DRV_MODE_PAT;
            break;
        case DIGITAL_DRV_MODE_OFF:
            err_str << "Unable to set drive mode to DIGITAL_DRV_MODE_OFF for pins " << *propMgr->GetCurrentPins() << ". This mode is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
            return;
        }
        SerdesDrvModeM1D drvModes(txPins.GetNumPins(), drvMode);
        SerdesPMan->WriteProperty(UTL_SERDES_PR_DRVMODE, *propMgr->GetCurrentPins(), drvModes);
    }
    else 
    {
        utl_IPinMLIter pItr(txPins.Begin());;
        utl_IREnumM1DIter viter(value, pItr);
        SerdesDrvModeM1D drvModes(txPins.GetNumPins());
        for(; !pItr.End(); pItr++)  
        {
            int pinIndex = (*pItr).GetPinIndex();
            switch ((DIGITAL_DRV_MODE)*viter) {
                case DIGITAL_DRV_MODE_LOW:
                    drvModes[(*pItr).GetSite()][pinIndex] =  SERDES_DRV_MODE_LOW;
                    break;
                case DIGITAL_DRV_MODE_HIGH:
                    drvModes[(*pItr).GetSite()][pinIndex] =  SERDES_DRV_MODE_HIGH;
                    break;
                case DIGITAL_DRV_MODE_ON:
                    drvModes[(*pItr).GetSite()][pinIndex] =  SERDES_DRV_MODE_PAT;
                    break;
                case DIGITAL_DRV_MODE_PATTERN:
                    drvModes[(*pItr).GetSite()][pinIndex] =  SERDES_DRV_MODE_PAT;
                    break;
                case DIGITAL_DRV_MODE_OFF:
                    err_str << "Unable to set drive mode to DIGITAL_DRV_MODE_OFF for pins " << *propMgr->GetCurrentPins() << ". This mode is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
                    return;
            }
        }
        SerdesPMan->WriteProperty(UTL_SERDES_PR_DRVMODE, *propMgr->GetCurrentPins(), drvModes);
    }
}

void HSI2X_DRIVEMODE::Read(const utl_IPinML& pins, DigitalDrvModeM1D& value)
{
    utl_IPinML txPins(pins);
    UTL_PROPERTY_MANAGER *SerdesPMan = GetSerdesPropertyManager();
    
    SerdesDrvModeM1D values(txPins.GetNumPins());    
    SerdesPMan->GetProperty(UTL_SERDES_PR_DRVMODE, *propMgr->GetCurrentPins(), values);
    
    if (values.GetDataConfig() == SV_SCALAR_S) 
    {
        DIGITAL_DRV_MODE drvMode(DIGITAL_DRV_MODE_PATTERN);
        switch ((SERDES_DRV_MODE)values.GetScalarValue()) {
            case SERDES_DRV_MODE_LOW:
                drvMode =  DIGITAL_DRV_MODE_LOW;
                break;
            case SERDES_DRV_MODE_HIGH:
                drvMode = DIGITAL_DRV_MODE_HIGH;
                break;
            case SERDES_DRV_MODE_PAT:
                drvMode = DIGITAL_DRV_MODE_ON;
                break;
            case SERDES_DRV_MODE_LOOPBACK:
                drvMode = DIGITAL_DRV_MODE_ON;
                break;
        }
        value = drvMode;
    }
    else 
    {
        utl_IPinMLIter pItr(txPins.Begin());;
        utl_IREnumM1DIter viter(values, pItr);
        DigitalDrvModeM1D drvModes(txPins.GetNumPins());
        for(; !pItr.End(); pItr++)  
        {
            int pinIndex = (*pItr).GetPinIndex();
            switch ((SERDES_DRV_MODE)*viter) {
                case SERDES_DRV_MODE_LOW:
                    drvModes[(*pItr).GetSite()][pinIndex] =  DIGITAL_DRV_MODE_LOW;
                    break;
                case SERDES_DRV_MODE_HIGH:
                    drvModes[(*pItr).GetSite()][pinIndex] =  DIGITAL_DRV_MODE_HIGH;
                    break;
                case SERDES_DRV_MODE_PAT:
                    drvModes[(*pItr).GetSite()][pinIndex] =  DIGITAL_DRV_MODE_ON;
                    break;
                case SERDES_DRV_MODE_LOOPBACK:
                    drvModes[(*pItr).GetSite()][pinIndex] =  DIGITAL_DRV_MODE_ON;
                    break;
            }
        }
        value = drvModes;
    }
    
}
UTL_PROPERTY_MANAGER * HSI2X_DRIVEMODE::
GetSerdesPropertyManager() 
{
    static UTL_PROPERTY_MANAGER *SerdesPMan = NULL;
    if (SerdesPMan == NULL) {
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager ();
        if (DM ==  NULL) {
            throw;
        }
        SerdesPMan = DM -> GetPropertyManager (SERDES_NAME);
        if (SerdesPMan == NULL) {
            throw;
        }
    }
    return SerdesPMan;
}

class HSI2X_CMPMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:

    HSI2X_CMPMODE(int maxChannels, DIGITAL_CMP_MODE cmpMode = DIGITAL_CMP_MODE_MASK) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE> (DIGITAL_PR_CMPMODE,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, cmpMode)
    {
        AddConstraint( DIGITAL_CMP_MODE_MASK);
    }
};

class HSI2X_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
    HSI2X_LOADMODE(int maxChannels, DIGITAL_LOAD_MODE loadMode = DIGITAL_LD_MODE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> (DIGITAL_PR_LOADMODE,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, loadMode)
    {
        AddConstraint(DIGITAL_LD_MODE_OFF);
    }
};
   
class HSI2X_INSTR_MODE : public UTL_PROPERTY_STRUCT_PINML
{
public:

    enum WriteRes { NOP, ValidHS, ValidHV, ValidMax, ValidMin, InvalidPM, InvalidSR, InvalidSRH, InvalidIM, ValidFE };
    HSI2X_INSTR_MODE() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INSTR_MODE, 
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE| UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
    }
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
};

void HSI2X_INSTR_MODE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to GetInstrumentMode for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

bool HSI2X_INSTR_MODE::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to SetInstrumentMode for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}

// *****************************************************************************
// HSI2x States Properties
// *****************************************************************************

class HSI2X_DRIVESTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
	public:

		HSI2X_DRIVESTATE (int maxChannels, DIGITAL_DRV_STATE drvState = DIGITAL_DRV_STATE_OFF): UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>(
					DIGITAL_PR_DRVSTATE,
					UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
					maxChannels,
					drvState)
					{
					}

		void Read(const utl_IPinML& pins, DigitalDrvStateM1D& value);
		bool Validate(const utl_IPinML& pins, const DigitalDrvStateM1D& value) const;
};

void HSI2X_DRIVESTATE::Read(const utl_IPinML& pins, DigitalDrvStateM1D& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to GetDriveState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

bool HSI2X_DRIVESTATE::Validate(const utl_IPinML& pins, const DigitalDrvStateM1D& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to SetDriveState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}

class HSI2X_CMPSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
    public:
        HSI2X_CMPSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
                DIGITAL_PR_CMPSTATE,
                UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_THREAD_READ_BACKGROUND | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                maxChannels,
                DIGITAL_CMP_STATE_UNKNOWN)
                {
                }

        void Read(const utl_IPinML& pins, DigitalCmpStateM1D& value);
};

void HSI2X_CMPSTATE::Read(const utl_IPinML& pins, DigitalCmpStateM1D& /*value*/)
{
    std::stringstream err_str;
    err_str << "Unable to ReadCompareState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
}

class HSI2X_TESTSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
    public:
        HSI2X_TESTSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
                DIGITAL_PR_TESTSTATE,
                UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                maxChannels,
                DIGITAL_CMP_STATE_UNKNOWN)
                {
                }
            
    bool Validate(const utl_IPinML& pins, const DigitalCmpStateM1D& value) const;
};

bool HSI2X_TESTSTATE::Validate(const utl_IPinML& pins, const DigitalCmpStateM1D& /*value*/) const
{
    std::stringstream err_str;
    err_str << "Unable to TestCompareState for pins " << *propMgr->GetCurrentPins() << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
    return false;
}


class HSI2X_TESTPIN : public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
    public:
        HSI2X_TESTPIN (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(
                DIGITAL_PR_TESTPIN,
                UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                maxChannels,
                TM_PASS)
                {
                }

        void Read(const utl_IPinML &pins, TMResultM1D& value);
};

void HSI2X_TESTPIN::Read(const utl_IPinML &pins, TMResultM1D& value)
{
    //intentionally left blank. DIGITAL_PR_TESTPIN only called in DIGITAL.TestCompareState after DIGITAL_PR_TESTSTATE. Error message for TestCompareState set in DIGITAL_PR_TESTSTATE. 
}

// *****************************************************************************
// HSI2x Flags and Counters Properties
// *****************************************************************************

class HSI2X_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    HSI2X_FL_FVAL () : UTL_PROPERTY_STRUCT(        
                        DIGITAL_PR_DT_FL_FVAL, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE |
                        UTL_PROPERTY_WITHOUT_CACHE))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
};

void HSI2X_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
    std::stringstream err_str;
    err_str << "Unable to SetFlag. This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str());
}

void HSI2X_FL_FVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT&) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(HSI2X_DRIVER::GetDriver());
    DigitalFlagS Flag = st.GetFlag();
    BoolM& dtValue = dt_res.Value; // Update the dtValue in rest of the code

    switch (Flag) {
        case DIGITAL_FLAG_FAIL:
        case DIGITAL_FLAG_CPU:
        case DIGITAL_FLAG_F1:
        case DIGITAL_FLAG_F2:
        case DIGITAL_FLAG_F3:
        {
            UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());

            const PinML pins = setupSupport.GetPatternPins();
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(HSI2X_DRIVER::GetHSI2XHWAttrFilter());

            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter pIter = iPins.Begin(*si1);
                dtValue[*si1] = false;
            }
        }
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Flag): Invalid flag type.");
            return;
    } 
}

class HSI2X_FL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSI2X_FL_EXEC () : UTL_PROPERTY_STRUCT_PINML(        
                        DIGITAL_PR_DT_FL_EXEC, 
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE |
                        UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
    }

    void Read(const utl_IPinML &iPins, UTL_GENERIC_STRUCT & value);
};

void HSI2X_FL_EXEC::Read(const utl_IPinML &iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);

    switch (pValue->Flag) {
        case DIGITAL_FLAG_FAIL:
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                for (utl_IPinMLIter iter = iPins.Begin(*si1); !iter.End(); ++iter) {
                    int pin = (*iter).GetPinIndex();
                    pValue->ValueBoolM1D[*si1][pin] = false;
                }
            }
            break;
        case DIGITAL_FLAG_USEQ_F1:
        case DIGITAL_FLAG_USEQ_F2:
        case DIGITAL_FLAG_USEQ_F3:
        {
            std::stringstream err_str;
            err_str << "Unable to ReadFlag. This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << 
            " instrument for flag " << pValue->Flag << ".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str());
        }
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Pin, Flag): Invalid flag type.");
            return;
    }

}


////////////////////////////////////////////////////////////////////////////////
static bool hasHSIPin(const PinM& pin)
{
    utl_IPinML iPins = UTL_GetInternalPinML(pin);
    iPins.SetFilter(HSI2X_DRIVER::GetHSI2XHWAttrFilter());
    utl_IPinMLIter iPinIter = iPins.Begin();

    if (!iPinIter.End())
        return true;
    return false;
}


// *****************************************************************************
// HSI2x Synchronization of Instruments Properties
// *****************************************************************************

class HSI2X_SB_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    HSI2X_SB_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SB_EXEC, 
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_CACHE |
                                                    UTL_PROPERTY_WITHOUT_READ))
    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

bool HSI2X_SB_EXEC::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);

    std::stringstream err_str;
    if (hasHSIPin(pValue->Pin)) {

        switch (pValue->Task){
        case SBTask_ConPinRefTrg:
            err_str << "Unable to ConnectSyncRefTrigger for pins " << pValue->Pin << ". This API is not supported on the " << GetInstrumentName (HSI2X_DRIVER::GetHWType()) << " instrument.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str() );
            return false;
        case SBTask_ConPinRefClk:
            // Fault raised in PHX driver.
        case SBTask_ConSyncRefs:
        case SBTask_DisconnectAll:
        case SBTask_DiscSyncRef:
            // Fault raised in PHX driver.
        case SBTask_ConSyncFlag:
            // Fault raised in PHX driver.
        case SBTask_ClearLatch:
            // Fault raised in PHX driver.
        case SBTask_DiscSyncFlag:
        case SBTask_GetFlagSyncRef:
            // Fault raised in PHX driver.
        default:
            return true;
        }
    }
    return true;
}

void HSI2X_SB_EXEC::Write(const UTL_GENERIC_STRUCT & /*value*/)
{
    //Intentionally left blank.
}

// *****************************************************************************
// HSI2X_EXEC_LEVELS Property
// *****************************************************************************
class HSI2X_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    HSI2X_EXEC_LEVELS (int maxChannels) :
        UTL_PROPERTY_INT_PM1D(DIGITAL_PR_EXEC_LEVELS, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, -1)
    {
        //Intentionally left blank
    }
};

// *****************************************************************************
// HSI2X Defaults 
// *****************************************************************************

class HSI2X_DEFAULTS : public UTL_PROPERTY_STRUCT_PINML
{
public:
   	HSI2X_DEFAULTS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INITIALIZE,
						UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ
						| UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
	{
	}

	void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT& /*value*/)
	{
        propMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, DigitalDrvModeM1D(pins.GetNumPins(), DIGITAL_DRV_MODE_ON));
	}
};


void HSI2X_DRIVER::InitializeLevels()
{
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VIH));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VIL));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VOH));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VOL));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_IOH));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_IOL));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VCH));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VCL));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_VREF));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_RLV));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_IOHR));
    RegisterProperty (new HSI2x_LEVEL_NoSupport  (maxChannels, DIGITAL_PR_IOLR));
}

void HSI2X_DRIVER::InitializeProperties()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new HSI2X_DCL(maxChannels));
    RegisterProperty (new HSI2X_CONNECT_SETUP());
    RegisterProperty (new HSI2X_ALL(maxChannels));
    RegisterProperty (new HSI2X_ABUS());
    RegisterProperty (new HSI2X_LIN());
    RegisterProperty (new HSI2X_CAN());
    InitializeLevels();

    RegisterProperty (new HSI2X_EXEC_LEVELS (maxChannels));
    
    RegisterProperty (new HSI2X_DRIVEMODE (maxChannels));
    RegisterProperty (new HSI2X_CMPMODE (maxChannels));
    RegisterProperty (new HSI2X_LOADMODE(maxChannels));
    RegisterProperty (new HSI2X_INSTR_MODE());

    RegisterProperty (new HSI2X_DRIVESTATE(maxChannels));
    RegisterProperty (new HSI2X_CMPSTATE (maxChannels));
    RegisterProperty (new HSI2X_TESTSTATE (maxChannels));
    RegisterProperty (new HSI2X_TESTPIN (maxChannels));

    RegisterProperty (new HSI2X_FL_FVAL()); 
    RegisterProperty (new HSI2X_FL_EXEC());
    //RegisterProperty (new HSI2X_FL_WVAL ()); 

    //RegisterProperty(new HSI2X_DS_PSEND());
    //RegisterProperty(new HSI2X_DS_SSEND());

    //RegisterProperty(new HSI2X_DC_PCAPT());
    //RegisterProperty(new HSI2X_DC_SCAPT());

    RegisterProperty (new HSI2X_SB_EXEC());
    //RegisterProperty (new HSI2X_LVL_INTR());

    RegisterProperty(new HSI2X_DEFAULTS());
}
