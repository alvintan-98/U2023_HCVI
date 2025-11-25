#pragma once
///////////////////////////////////////////////////////
// DPIN96 TMU driver
///////////////////////////////////////////////////////

#include "UTLDriver.h"

namespace DPIN96_TMU_DRIVER
{

#define INSTRUMENT_NAME  "dpin96_tmu"

class TMU_DRIVER: public UTL_DRIVER
{
public:
    TMU_DRIVER();

    void Initialize(UTL_DRIVER_MODE driver_mode);
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    void ProcessEvent(UTL_DRIVER_EVENT event);
    void init();

    static int hwTypeDD1096_32;
    static int hwTypeDD1096_64;
};

///////////////////////////////////////////////////////////////////////////////
// Local propetry
class START_CHANNEL: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    START_CHANNEL(int maxChannels);
    static START_CHANNEL* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class STOP_CHANNEL: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    STOP_CHANNEL(int maxChannels);
    static STOP_CHANNEL* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// TMU.Wait()
class WAIT: public UTL_PROPERTY_BOOL_PM1D
{
public:
    WAIT(int maxChannels);
    void Read(const utl_IPinML& pins, BoolM1D& value);
    static WAIT* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// Local propetry
class CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
{
public:
    CONNECT_PATH(int maxChannels);
    static CONNECT_PATH* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// TMU.Connect()
class CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    CONNECT_SETUP(int maxChannels);

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    static CONNECT_SETUP* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// TMU.GetTriggerType()
class TRIGGER_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_TYPE>
{
public:
    TRIGGER_TYPE(int maxChannels);
    static TRIGGER_TYPE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// Local propetry
class MEASURE_RESULT: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    MEASURE_RESULT(int maxChannels);
    static MEASURE_RESULT* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// TMU.SetInvalidMeasureValue()
class INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    INVALID_MEASURE_VALUE(int maxChannels);
    static INVALID_MEASURE_VALUE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class MEASURE_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_TYPE>
{
public:
    MEASURE_TYPE(int maxChannels);
    static MEASURE_TYPE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class START_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    START_EDGE(int maxChannels);
    static START_EDGE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class STOP_EDGE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_EDGE_TYPE>
{
public:
    STOP_EDGE(int maxChannels);
    static STOP_EDGE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class MEASURE_TRIGGER_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_TRIGGER_MODE>
{
public:
    MEASURE_TRIGGER_MODE(int maxChannels);
    static MEASURE_TRIGGER_MODE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DIGITAL_FREQ_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DIGITAL_FREQ_COUNT(int maxChannels);
    virtual void GetConstraints(unsigned int & min, unsigned int & max) const;
    virtual void Read(const utl_IPinML& pins, UnsignedM1D& invalue);
    static DIGITAL_FREQ_COUNT* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class READ_GATE_TIME: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    READ_GATE_TIME(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
    static READ_GATE_TIME* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class READ_RESOLUTION: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    READ_RESOLUTION(int maxChannels);
    virtual void GetConstraints(double& min, double& max) const;
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
    static READ_RESOLUTION* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    TIMEOUT(int maxChannels);
    virtual void GetConstraints(double& min, double& max) const;
    static TIMEOUT* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class TRIGGER_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    TRIGGER_SETUP(int maxChannels);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static TRIGGER_SETUP* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    MEASURE_SETUP(int maxChannels);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static MEASURE_SETUP* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class START: public UTL_PROPERTY_INT_PINML
{
public:
    START(int maxChannels);
    virtual bool Validate(const utl_IPinML& pins, const int& value) const;
    virtual void Write(const utl_IPinML& pins, const int& value);
    static START* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class READ_MEASURE_AVERAGE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    READ_MEASURE_AVERAGE(int maxChannels);
    virtual void Read(const utl_IPinML& pins, FloatM1D& invalue);
    static READ_MEASURE_AVERAGE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// TMU.GetStatus()
class READ_STATUS: public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_STATUS>
{
public:
    READ_STATUS(int maxChannels);
    virtual void Read(const utl_IPinML& pins, TMUStatusM1D& invalue);
    static READ_STATUS* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    MEASURE_COUNT_SETUP(int maxChannels);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static MEASURE_COUNT_SETUP* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    INITIALIZE(int maxChannels);
    virtual void Write(const utl_IPinML& pins, const int& value);
    static INITIALIZE* ptr;
};

}
