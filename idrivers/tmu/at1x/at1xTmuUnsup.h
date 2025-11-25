#pragma once

////////////////////////////////////////////////////////////////////////////////
//  Unsupported Propetries
////////////////////////////////////////////////////////////////////////////////
#include "at1xTmu.h"

namespace AT1x_TMU
{

#if INCLUDE_UNSUPPORTED_PROPETRIES

////////////////////////////////////////////////////////////////////////////////
//
class PR_RANGE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_RANGE_SETUP();                                                              //
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;  //
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);           //

};

////////////////////////////////////////////////////////////////////////////////
//
class PR_RANGE_VMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RANGE_VMAX(int maxChannels);                                 //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);   //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_RANGE_VMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RANGE_VMIN(int maxChannels);                                 //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);   //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_RANGE_IMAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RANGE_IMAX(int maxChannels);                                                             //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);                               //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_RANGE_IMIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_RANGE_IMIN(int maxChannels);                                                              //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);                                //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_LEVEL_STATE: public UTL_PROPERTY_INT_PM1D
{
public:
    PR_LEVEL_STATE(int maxChannels);  //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_VOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VOH_HYST(int maxChannels);                                  //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);  //

};

////////////////////////////////////////////////////////////////////////////////
//
class PR_VOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VOL_HYST(int maxChannels);                                   //
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);   //
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_IOH: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_IOH(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_IOH_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_IOH_HYST(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_IOL: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_IOL(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_IOL_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_IOL_HYST(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_VTRIG: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VTRIG(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_VTRIG_HYST: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_VTRIG_HYST(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_VLEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_VLEVELS_SETUP();
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_TEST_STATE: public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
    PR_TEST_STATE(int maxChannels);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_MUX_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_MUX_MODE>
{
public:
    PR_MUX_MODE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUMuxModeM1D& value);

};

////////////////////////////////////////////////////////////////////////////////
//
class PR_ILEVELS_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_ILEVELS_SETUP();
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_CMP_VSTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    PR_CMP_VSTATE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_CMP_ISTATE: public UTL_PROPERTY_ENUM_PM1D<TMU_CMP_STATE>
{
public:
    PR_CMP_ISTATE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUCMPStateM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_TEST_CMP_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_TEST_CMP_SETUP();
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_EDGE: public UTL_PROPERTY_ENUM_PM1D<TMU_EDGE_TYPE>
{
public:
    PR_TRIGGER_EDGE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUEdgeTypeM1D& invalue);
};

extern PR_TRIGGER_EDGE *prTriggerEdge;

////////////////////////////////////////////////////////////////////////////////
//
class PR_TRIGGER_EVENT_DELAY: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_TRIGGER_EVENT_DELAY(int maxChannels);
    virtual void Read(const utl_IPinML& pins, UnsignedM1D& invalue);
};

extern PR_TRIGGER_EVENT_DELAY* prTriggerEventDelay;

////////////////////////////////////////////////////////////////////////////////
//
class PR_PRESCALER: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:

    PR_PRESCALER(int maxChannels);
    virtual void Read(const utl_IPinML& pins, UnsignedM1D& invalue);
    virtual bool Validate(const utl_IPinML& pins, const UnsignedM1D& invalue) const;
    virtual void Write(const utl_IPinML& pins, const UnsignedM1D& invalue);
};

extern PR_PRESCALER *prPrescaler;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DIGITIZE_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_DIGITIZE_MODE>
{
public:
    PR_DIGITIZE_MODE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUDigitizeModeM1D& invalue);
};

extern PR_DIGITIZE_MODE *prDigitizeMode;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_MEASURE_SETUP();
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

class PR_READ_MIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_READ_MIN(int maxChannels);
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class PR_READ_MAX: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_READ_MAX(int maxChannels);
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class PR_READ_STDDEV: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_READ_STDDEV(int maxChannels);
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

class PR_READ_EVENT_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_READ_EVENT_COUNT(int maxChannels);
    void Read(const utl_IPinML& pins, UnsignedM1D& invalue);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_PM1D<TMU_TRIGGER_MODE>
{
public:
    PR_MEASURE_TRIGGER_MODE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUTriggerModeM1D& invalue);
};

extern PR_MEASURE_TRIGGER_MODE *prMeasureTriggerMode;

////////////////////////////////////////////////////////////////////////////////
//
class PR_DIGITAL_FREQ_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    PR_DIGITAL_FREQ_COUNT(int maxChannels);
    virtual void Read(const utl_IPinML& pins, UnsignedM1D& invalue);
};

extern PR_DIGITAL_FREQ_COUNT *prPulseCount;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_READ_GATE_TIME(int maxChannels);
    void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

extern PR_READ_GATE_TIME *prGateTime;

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    PR_READ_RESOLUTION(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
};

extern PR_READ_RESOLUTION *prResolution;

////////////////////////////////////////////////////////////////////////////////
//
class PR_MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    PR_MEASURE_COUNT_SETUP();
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{

public:
    PR_READ_MEASURE_AVERAGE(int maxChannels);
    void Read(const utl_IPinML& pins, FloatM1D& retValue);

};

////////////////////////////////////////////////////////////////////////////////
//
class PR_READ_MEASURE_SAMPLES: public UTL_PROPERTY_FLOAT_PM2D
{
public:
    PR_READ_MEASURE_SAMPLES();
    void Read(const utl_IPinML& pins, FloatM2D& retValue);
};

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#endif
}

