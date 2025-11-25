#pragma once

////////////////////////////////////////////////////////////////////////////////
//  AT1x digital physical driver properties
////////////////////////////////////////////////////////////////////////////////

#include "dev/UTLDigitalSupport.h"
#include "at1x_digital.h"

namespace AT1x_DIGITAL {

/////////////////////////////////////////////////////////////////////////////////
/// AT1x Driver Properties Classes
/////////////////////////////////////////////////////////////////////////////////
class PR_INITIALIZE: public UTL_PROPERTY_STRUCT_PINML {
public:
    PR_INITIALIZE(); 
    virtual void Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value);
};
extern PR_INITIALIZE *prInit;

////////////////////////////////////////////////////////////////////////////////
// Internal cache, use to determine the path
class PR_CONNECT_PATH: public UTL_PROPERTY_INT_PM1D
{
public:
    PR_CONNECT_PATH(int maxChannels);
};
extern PR_CONNECT_PATH *prConnectPath;


class PR_LIN_CONNECT_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    PR_LIN_CONNECT_STATE(int maxChannels);
    void Read(const utl_IPinML& pins, ConnectStateM1D &connectState);
};
extern PR_LIN_CONNECT_STATE *prLinConnectState;


class PR_CAN_CONNECT_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    PR_CAN_CONNECT_STATE(int maxChannels);
    void Read(const utl_IPinML& pins, ConnectStateM1D &connectState);
};
extern PR_CAN_CONNECT_STATE *prCanConnectState;

class PR_ALL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    PR_ALL (int maxChannels, CONNECT_STATE state = CONNECT_OFF) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_ALL_PATH,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        state)
    {
        AddConstraint(CONNECT_OFF);
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value)
    {
        // intentionally left blank
    }
};


class PR_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML 
{
public:
    PR_CONNECT_SETUP();
    virtual void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    virtual bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const;
private:
    void Connect(const utl_IPinML& pins, const DigitalConnectPathS& Path, const bool InstrToMatrixOnly);
    void Disconnect(const utl_IPinML& pins, const DigitalConnectPathS& Path, const bool InstrToMatrixOnly);
};

extern PR_CONNECT_SETUP* prConnectSetup;

class PR_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_LEVEL(int maxChannels, DIGITAL_PR propId, double min, double max, double init = 0.0);
    PR_LEVEL(int maxChannels, DIGITAL_PR propId, double init = 0.0);

    void Read(const utl_IPinML& pins, FloatM1D& value);
    void Write(const utl_IPinML& pins, const FloatM1D& value);
    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(int hardware_type_id, FloatS& min, FloatS& max) const;
    void GetConstraints(double &min, double &max) const;
protected:
    virtual void HardwareWrite(LTXC::Core::Register& , double);
    const double minLimit;
    const double maxLimit;
};


// *****************************************************************************
//      PR_VIL Property
//      Description:
//              Set/Get the driver low levels.
// *****************************************************************************
class PR_VIL : public PR_LEVEL
{
public:
    PR_VIL (int maxChannels);    
private:
    void HardwareWrite(LTXC::Core::Register& , double);
    void DoHardwareWrite(const utl_IPinML& pins, const FloatM1D& value);
};

extern PR_VIL* prVil;

// *****************************************************************************
//      PR_VIH Property
//      Description:
//              Set/Get the driver high levels.
// *****************************************************************************
class PR_VIH : public PR_LEVEL
{
public:
    PR_VIH (int maxChannels);    
private:
    void HardwareWrite(LTXC::Core::Register& , double);
    void DoHardwareWrite(const utl_IPinML& pins, const FloatM1D& value);
};


extern PR_VIH* prVih;

// *****************************************************************************
//      PR_VOL Property
//      Description:
//              Set/Get the comparator low levels.
// *****************************************************************************
class PR_VOL : public PR_LEVEL
{
public:
    PR_VOL (int maxChannels);
};
extern PR_VOL* prVol;


// *****************************************************************************
//      PR_VOH Property
//      Description:
//              Set/Get the comparator high levels.
// *****************************************************************************
class PR_VOH : public PR_LEVEL
{
public:
    PR_VOH(int maxChannels);
};
extern PR_VOH* prVoh;

// *****************************************************************************
//      PR_VOL_HYS Property
//      Description:
//              Set/Get the compare low hysteresis levels.
// *****************************************************************************
class PR_VOL_HYS : public PR_LEVEL
{
public:
    PR_VOL_HYS (int maxChannels);
};
extern PR_VOL_HYS* prVolHys;

// *****************************************************************************
//      PR_VOH_HYS Property
//      Description:
//              Set/Get the compare high hysteresis levels.
// *****************************************************************************
class PR_VOH_HYS : public PR_LEVEL
{
public:
    PR_VOH_HYS (int maxChannels);
};
extern PR_VOH_HYS* prVohHys;

// *****************************************************************************
//      PR_IOH Property
//      Description:
//              Set/Get the source load current levels for the load.
// *****************************************************************************
class PR_IOH : public PR_LEVEL
{
public:
    PR_IOH (int maxChannels);
};
extern PR_IOH* prIoh;

// *****************************************************************************
//      PR_IOL Property
//      Description:
//              Set/Get the load current sink level for the load.
// *****************************************************************************
class PR_IOL : public PR_LEVEL
{
public:
    PR_IOL (int maxChannels);
};
extern PR_IOL* prIol;


// *****************************************************************************
//      PR_IOH Property
//      Description:
//              Set/Get the source load current levels for the load.
// *****************************************************************************
class PR_IOHR : public PR_LEVEL
{
public:
    PR_IOHR (int maxChannels);
};
extern PR_IOHR* prIohr;

// *****************************************************************************
//      PR_IOL Property
//      Description:
//              Set/Get the load current sink level for the load.
// *****************************************************************************
class PR_IOLR : public PR_LEVEL
{
public:
    PR_IOLR (int maxChannels);
};
extern PR_IOLR* prIolr;



// *****************************************************************************
//      PR_VCH Property
//      Description:
//              Set/Get the transmission line clamp high levels.
// *****************************************************************************
class PR_VCH : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VCH(int maxChannels);
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML& pins, FloatM1D& value);
    void Write(const utl_IPinML& pins, const FloatM1D& value);
    bool Validate(const utl_IPinML& pins,const FloatM1D& value) const;
};
extern PR_VCH* prVch;

// *****************************************************************************
//      PR_VCL Property
//      Description:
//              Set/Get the transmission line clamp low levels.
// *****************************************************************************
class PR_VCL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VCL(int maxChannels);
    void GetConstraints(double &min, double &max) const;
    void Read(const utl_IPinML& pins, FloatM1D& value);
    void Write(const utl_IPinML& pins, const FloatM1D& value);
};
extern PR_VCL* prVcl;

// *****************************************************************************
//      PR_VREF Property
//      Description:
//              Set/Get reference voltage for the load.
// *****************************************************************************
class PR_VREF : public PR_LEVEL
{
public:
    PR_VREF (int maxChannels);
};
extern PR_VREF* prVref;


// *****************************************************************************
// PR_EXEC_LEVELS Property
// *****************************************************************************
class PR_EXEC_LEVELS : public UTL_PROPERTY_INT_PM1D
{
public:
    PR_EXEC_LEVELS (int maxChannels);
    bool Validate(const utl_IPinML& pins, const IntM1D& task) const;
    void Write(const utl_IPinML& pins, const IntM1D& task);
};
extern PR_EXEC_LEVELS* prExecLevel;

// *****************************************************************************
// PR_CLV Property
// *****************************************************************************
class PR_CLV : public UTL_PROPERTY_FLOAT_PM1D
{
public:

    PR_CLV(int maxChannels);
    void GetConstraints(double &min, double &max) const;
    void Write(const utl_IPinML& pins, const FloatM1D& value);
};

extern PR_CLV* prClv;

// Internal cache, use to store true CLOAD in interger for easy comparison
class PR_CLOAD: public UTL_PROPERTY_INT_PM1D
{
public:
    PR_CLOAD(int maxChannels);
};
extern PR_CLOAD *prCLoad;


// *****************************************************************************                                                            :q
// 
// PR_RLV Property
// *****************************************************************************
class PR_RLV : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RLV(int maxChannels);
    void GetConstraints(double &min, double &max) const;
    void Write(const utl_IPinML& pins, const FloatM1D& value);
};

extern PR_RLV* prRlv;

// Internal cache, use to store true RLOAD in interger for easy comparison
class PR_RLOAD: public UTL_PROPERTY_INT_PM1D
{
public:
    PR_RLOAD(int maxChannels);
};
extern PR_RLOAD *prRLoad;


// *****************************************************************************
//      PR_DRIVEMODE Property.
//      Description:
//              Set/Get drive mode for the specified digital pins.
//      Supported modes:
//              DIGITAL_DRV_MODE_ON
//              DIGITAL_DRV_MODE_LOW
//              DIGITAL_DRV_MODE_HIGH
//              DIGITAL_DRV_MODE_OFF
// *****************************************************************************
class PR_DRIVEMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:
    PR_DRIVEMODE(int maxChannels, DIGITAL_DRV_MODE drvMode = DIGITAL_DRV_MODE_ON);
    void Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value);
    bool Validate(const utl_IPinML& pins, const DigitalDrvModeM1D& value) const;
};
extern PR_DRIVEMODE* prDriveMode;

// *****************************************************************************
//      PR_LOADMODE Property.
//      Description:
//              Set/Get load mode for the specified digital pins.
//      Supported modes:
//              DIGITAL_LD_MODE_OFF
//              DIGITAL_LD_MODE_RLOAD
//              DIGITAL_LD_MODE_CLOAD
//              DIGITAL_LD_MODE_RCLOAD
// *****************************************************************************
class PR_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
    PR_LOADMODE(int maxChannels, DIGITAL_LOAD_MODE = DIGITAL_LD_MODE_RCLOAD);
    void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);
    bool Validate(const utl_IPinML& pins, const DigitalLoadModeM1D& value) const;
};
extern PR_LOADMODE *prLoadMode;
}
