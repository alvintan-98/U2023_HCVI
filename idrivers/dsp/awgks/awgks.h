#pragma once

#include <UnisonDriver.h>
#include "UTLWaveformManager.h"
#include "UTLDelayManager.h"
#include "UTLPropertyManager.h"
#include "M9336A_globals.h"
#include "scpi/SCPI.h"

namespace AWGKS {

#define  DRIVER_NAME UTL_M9336A_HWTYPE
#define  HWTYPE      UTL_M9336A_HWTYPE
#define  BOARD_NAME  UTL_M9336A_NAME

#if 0
////////////////////////////////////////////////////////////////////////////////
//
template<typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& value)
{
    out << "vec [";
    for (const auto& item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}
//////////////////////////////////////////////////////////////////////////////
template<typename T>
std::ostream& operator<<(std::ostream& out, const std::set<T>& value)
{
    out << "set [";
    for (const auto& item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}

//////////////////////////////////////////////////////////////////////////////
template<typename TypeA, typename TypeB>
std::ostream& operator<<(std::ostream& out, std::map<TypeA, TypeB> data)
{
    out << "map {\n";
    for (const auto& item : data)
    {
        out << item.first << " : " << item.second << "\n";
    }
    out << "}\n";
    return out;
}

///////////////////////////////////////////////////////////////////////////////
//
template<typename Type, unsigned N, unsigned Last>
struct tuple_printer
{

    static void print(std::ostream& out, const Type& value)
    {
        out << std::get < N > (value) << ", ";
        tuple_printer<Type, N + 1, Last>::print(out, value);
    }
};

template<typename Type, unsigned N>
struct tuple_printer<Type, N, N>
{

    static void print(std::ostream& out, const Type& value)
    {
        out << std::get < N > (value);
    }

};

template<typename ... Types>
std::ostream& operator<<(std::ostream &out, const std::tuple<Types...> &value)
{
    out << "tup (";
    tuple_printer<std::tuple<Types...>, 0, sizeof...(Types) - 1>::print(out, value);
    out << ")";
    return out;
}
#endif

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTimeout(), DSP.SetTimeout()
class DSP_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
{
public:
    DSP_PR_TIMEOUT();
    virtual void GetConstraints(double& mini, double& maxi) const;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_LOOPCOUNT)
class DSP_PR_LOOP_COUNT: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DSP_PR_LOOP_COUNT(int cacheSize);
    void GetConstraints(unsigned int& min, unsigned int& max) const;
    static DSP_PR_LOOP_COUNT* ptr;

    void Write(const utl_IPinML& pins, const UnsignedM1D& value) override; 
};

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_POINTS)
class DSP_PR_POINTS: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DSP_PR_POINTS(int cacheSize);
    void GetConstraints(unsigned int& min, unsigned int& max) const;
    static DSP_PR_POINTS* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_SAMPLE_RATE)
class DSP_PR_SAMPLE_RATE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_SAMPLE_RATE(int cacheSize);
    void GetConstraints(double& min, double& max) const;
    static DSP_PR_SAMPLE_RATE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_SAMPLE_RATE)
class DSP_PR_MARKER_DELAY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_MARKER_DELAY(int cacheSize);
    static DSP_PR_MARKER_DELAY* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_MARKER1_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:
    DSP_PR_MARKER1_STATE(int cacheSize);
    static DSP_PR_MARKER1_STATE* ptr;
};

class DSP_PR_MARKER2_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:
    DSP_PR_MARKER2_STATE(int cacheSize);
    static DSP_PR_MARKER2_STATE* ptr;
};

class DSP_PR_MARKER_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:
    DSP_PR_MARKER_STATE(int cacheSize);
    static DSP_PR_MARKER_STATE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadMarkers()
class DSP_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_MARKER(int cacheSize);

    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write    (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static DSP_PR_MARKER* ptr;
    std::map<std::string, std::map<int,int> > markerLocation;

};

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
class DSP_PR_TRIGGER_STATUS_MARKER_1: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

    DSP_PR_TRIGGER_STATUS_MARKER_1(int cacheSize);
    static DSP_PR_TRIGGER_STATUS_MARKER_1* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
class DSP_PR_TRIGGER_STATUS_MARKER_2: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

    DSP_PR_TRIGGER_STATUS_MARKER_2(int cacheSize);
    static DSP_PR_TRIGGER_STATUS_MARKER_2* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//  DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
class DSP_PR_TRIGGER_STATUS_START: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    DSP_PR_TRIGGER_STATUS_START(int cacheSize);
    static DSP_PR_TRIGGER_STATUS_START* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//  support. keeps syncline numbers
class DSP_PR_TRIG_SYNCLINE: public UTL_PROPERTY_INT_PM1D
{
public:
    DSP_PR_TRIG_SYNCLINE(int cacheSize);
    static DSP_PR_TRIG_SYNCLINE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//  support. keeps syncline numbers
class DSP_PR_MARKER_SYNCLINE: public UTL_PROPERTY_INT_PM1D
{
public:
    DSP_PR_MARKER_SYNCLINE(int cacheSize);
    static DSP_PR_MARKER_SYNCLINE* ptr;
};


///////////////////////////////////////////////////////////////////////////////
// DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
class DSP_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:

    // constructor
    DSP_PR_TRIGGER_CONNECT(int cacheSize);

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    std::map<int,int> markerChannel;
    static DSP_PR_TRIGGER_CONNECT* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//  DSP.Initialize();
class DSP_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    DSP_PR_INITIALIZE(int cacheSize);

    virtual void Write(const utl_IPinML& pins, const int& value);

    static DSP_PR_INITIALIZE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.Prepare()
class DSP_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{
public:
    DSP_PR_PREPARE(int cacheSize);virtual bool Validate(const utl_IPinML& pins, const int& value) const;

    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    virtual void Write(const utl_IPinML& pins, const int& value);
    std::map<int, std::tuple<std::string, double, unsigned>>  waveformParams;
    std::map<int, double>  markerDelay;
    // <wavename, <channel, instance>>
    std::map<int, std::pair<int, int>> channelMap;
    static DSP_PR_PREPARE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.Start()
class DSP_PR_START: public UTL_PROPERTY_INT_PINML
{
public:
    DSP_PR_START(int cachSize);
    virtual bool Validate(const utl_IPinML& pins, const int& value) const;
    virtual void Write(const utl_IPinML& pins, const int& value);

    static DSP_PR_START* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// Local Status Cache
class DSP_PR_STATUS: public UTL_PROPERTY_INT_PM1D
{
public:
    DSP_PR_STATUS(int cacheSize);
    static DSP_PR_STATUS* ptr;
};


///////////////////////////////////////////////////////////////////////////////
// DSP.Stop()
class DSP_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_STOP(int cacheSize);
    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    static DSP_PR_STOP* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_STATE_COAX1: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    DSP_PR_CONNECT_STATE_COAX1(int cacheSize);
    static DSP_PR_CONNECT_STATE_COAX1* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_MODE_COAX1: public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    DSP_PR_CONNECT_MODE_COAX1(int cacheSize);
    static DSP_PR_CONNECT_MODE_COAX1* ptr;
};


///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_STATE_COAX2: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    DSP_PR_CONNECT_STATE_COAX2(int cacheSize);
    static DSP_PR_CONNECT_STATE_COAX2* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_MODE_COAX2: public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    DSP_PR_CONNECT_MODE_COAX2(int cacheSize);
    static DSP_PR_CONNECT_MODE_COAX2* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_STATE_COAX3: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    DSP_PR_CONNECT_STATE_COAX3(int cacheSize);
    static DSP_PR_CONNECT_STATE_COAX3* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_MODE_COAX3: public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    DSP_PR_CONNECT_MODE_COAX3(int cacheSize);
    static DSP_PR_CONNECT_MODE_COAX3* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_STATE_COAX4: public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
public:
    DSP_PR_CONNECT_STATE_COAX4(int cacheSize);
    static DSP_PR_CONNECT_STATE_COAX4* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CONNECT_MODE_COAX4: public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>
{
public:

    DSP_PR_CONNECT_MODE_COAX4(int cacheSize);
    static DSP_PR_CONNECT_MODE_COAX4* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
class DSP_PR_ANALOG_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_ANALOG_GAIN(int cacheSize);
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    static DSP_PR_ANALOG_GAIN* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
class DSP_PR_AUTO_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_AUTO_GAIN(int cacheSize);
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    static DSP_PR_AUTO_GAIN* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
class DSP_PR_DIGITAL_GAIN: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_DIGITAL_GAIN(int cacheSize);
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    static DSP_PR_DIGITAL_GAIN* ptr;
};



///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
class DSP_PR_GAIN: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_GAIN(int cacheSize);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static DSP_PR_GAIN* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.SetCommonModeOffset(); DSP.GetCommonModeOffset(); DSP_CONSTR_OFFSET
class DSP_PR_OFFSET: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_OFFSET(int cacheSize);

    void GetConstraints(double& min, double& max) const;
    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const;
    void Write(const utl_IPinML& pins, const FloatM1D& value);
    static DSP_PR_OFFSET* ptr;
};

///////////////////////////////////////////////////////////////////////////////
// DSP.SetOffsetMode(); DSP.GetOffsetMode()
class DSP_PR_OFFSET_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE>
{
public:
    DSP_PR_OFFSET_MODE(int cacheSize);
    static DSP_PR_OFFSET_MODE* ptr;
};

///////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_DUT_IMPEDANCE: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_DUT_IMPEDANCE(int cacheSize);
    static DSP_PR_DUT_IMPEDANCE* ptr;
};
///////////////////////////////////////////////////////////////////////////////
// DSP.Connect()
class DSP_PR_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_CONNECT(int cacheSize);virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    static DSP_PR_CONNECT* ptr;
};



///////////////////////////////////////////////////////////////////////////////
// DSP.LoadWaveform(); DSP.LoadWaveformFromFile()
class DSP_PR_WAVEFORM: public UTL_PROPERTY_STRUCT
{

public:
    DSP_PR_WAVEFORM(int cacheSize);
    virtual void Write(const UTL_GENERIC_STRUCT& value);
    static DSP_PR_WAVEFORM* ptr;
};


///////////////////////////////////////////////////////////////////////////////
// DSP.LoadWaveform(); DSP.LoadWaveformFromFile()
class DSP_PR_WAVEFORM_LOAD: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_WAVEFORM_LOAD(int cacheSize);

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const; //
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    static DSP_PR_WAVEFORM_LOAD* ptr;

private:
    template <class DATA, class RANGE>
    DATA normalize(const DATA& data, const RANGE& range = UTL_VOID);
};

///////////////////////////////////////////////////////////////////////////////
// DSP.
class DSP_PR_WAVEFORM_SETUP_READ: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_WAVEFORM_SETUP_READ(int cacheSize);

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);

    static DSP_PR_WAVEFORM_SETUP_READ* ptr;
};



//////////////////////////////////////////////////////////////////////////////
// RF GDT property. No mutable
class  DSP_PR_FILTER: public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
public:
    DSP_PR_FILTER(int cacheSize);
};


//////////////////////////////////////////////////////////////////////////////
// RF GDT property. No mutable
class  DSP_PR_FILTER_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_FILTER_FREQUENCY(int cacheSize);
    virtual void GetConstraints(double& minValue, double& maxValue) const;
};


//////////////////////////////////////////////////////////////////////////////
// RF GDT property. No mutable
class  DSP_PR_OUTPUT_CLOCK_FREQUENCY: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_OUTPUT_CLOCK_FREQUENCY(int cacheSize);
    virtual void GetConstraints(double& minValue, double& maxValue) const;
};


//////////////////////////////////////////////////////////////////////////////
// RF GDT property. Set only by rf specific driver. Get only by RF generic GDT
class  DSP_PR_SELECTED_PATTERN_NAME: public UTL_PROPERTY_STRING_PM1D
{
public:
    DSP_PR_SELECTED_PATTERN_NAME(int cacheSize);
};


//////////////////////////////////////////////////////////////////////////////
// RF GDT property. No mutable
class  DSP_PR_CARRIER: public UTL_PROPERTY_FLOAT_PM1D
{
public:
    DSP_PR_CARRIER(int cacheSize);
    virtual void GetConstraints(double& minValue, double& maxValue) const;
};

//////////////////////////////////////////////////////////////////////////////
// RF GDT property. No mutable
class DSP_PR_INTERPOLATION_RATIO_SW : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DSP_PR_INTERPOLATION_RATIO_SW(int maxResources);
    virtual void GetConstraints(double& minValue, double& maxValue) const;
};

//////////////////////////////////////////////////////////////////////////////
// RF GDT property. No mutable
class DSP_PR_INTERPOLATION_RATIO_HW : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
    DSP_PR_INTERPOLATION_RATIO_HW(int maxResources);
    virtual void GetConstraints(double& minValue, double& maxValue) const;
};

//////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_INTERPOLATION_MODE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    DSP_PR_INTERPOLATION_MODE(int cacheSize);
    virtual bool Validate(const utl_IPinML& pins, const BoolM1D& value) const;
    virtual void Write(const utl_IPinML& pins, const BoolM1D& value);

    static DSP_PR_INTERPOLATION_MODE* ptr;
};

//////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_LOW_SAMPLING_MODE: public UTL_PROPERTY_BOOL_PM1D
{
public:
    DSP_PR_LOW_SAMPLING_MODE(int cacheSize);
    virtual bool Validate(const utl_IPinML& pins, const BoolM1D& value) const;
    virtual void Write(const utl_IPinML& pins, const BoolM1D& value);

    static DSP_PR_LOW_SAMPLING_MODE* ptr;
};


//////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_UPCONVERSION_STATUS: public UTL_PROPERTY_BOOL_PM1D
{
public:
    DSP_PR_UPCONVERSION_STATUS(int cacheSize);
    virtual bool Validate(const utl_IPinML& pins, const BoolM1D& value) const;
    virtual void Write(const utl_IPinML& pins, const BoolM1D& value);

    static DSP_PR_UPCONVERSION_STATUS* ptr;
};


//////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_UPCONVERSION: public UTL_PROPERTY_STRUCT_PINML
{
public:
    DSP_PR_UPCONVERSION();
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    static DSP_PR_UPCONVERSION* ptr;
};

//////////////////////////////////////////////////////////////////////////////
//
class DSP_PR_CLEANUP_RF_AWGS : public UTL_PROPERTY_INT_S
{
public:
    DSP_PR_CLEANUP_RF_AWGS();
    void Write(const IntS& value);
    static DSP_PR_CLEANUP_RF_AWGS* ptr;
};

//////////////////////////////////////////////////////////////////////////////
// AWGKS_DRIVER
class AWG_DRIVER: public UTL_DRIVER
{
public:

    AWG_DRIVER();
    ~AWG_DRIVER();

    virtual void Initialize(UTL_DRIVER_MODE driver_mode);                                 // create and register resource and properties
    virtual void ProcessEvent(UTL_DRIVER_EVENT driver_event);                             // event handler
    virtual void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &ok_to_unload); // set board IDs

    void Reset();
    void InitializeAllBoards();
    void InitializeEntirePropertyCache();
    bool IsDiag();                                                                        // returns true if it is diag program

    static AWG_DRIVER *ptr;
    int hwType;  // hardware type
};

} // namespace

