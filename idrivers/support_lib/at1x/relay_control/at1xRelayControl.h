#pragma  once

#include <UnisonDriver.h>
#include <dev/UTLDriverSupport.h>
#include <XDB/Phoenix/derived/registers/PHX_AT1x.h>

namespace AT1x_RELAY_CONTROL
{

enum SUBSYSTEMS
{
    SUBSYS_NONE = 0x0000,
    SUBSYS_TMU = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_TMU_WFMS,
    SUBSYS_LIN_DCL = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_DIGITAL_LIN,
    SUBSYS_CAN_DCL = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_DIGITAL_CAN,
    SUBSYS_DIGITAL = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_MATRIX_DIGITAL,
    SUBSYS_DC = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_MATRIX_DC,
    SUBSYS_VI = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_VI_BDMS,
    SUBSYS_DISCHARGE = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_VI_DISCHARGE,
    SUBSYS_TRANSIENT = LTXC::PHX_AT1x::SEG1::CHEZ::SW_DUT_CONNECT_VI_TRANSIENT
};

////////////////////////////////////////////////////////////////////////////////
//
class RelayControl: public UTL_PROPERTY_UNSIGNED_PM1D
{

public:

    static RelayControl* getInstance();

    void markForConnect(const utl_PinSRec* srec, int subSystem);

    void markForDisconnect(const utl_IPinML& pins, int subSystem, bool instrToMatrixOnly);
    void markForDisconnect(const utl_PinSRec* srec, int subSystem, bool instrToMatrixOnly);

    bool Validate(const utl_PinSRec* srec, int subSystem);
    void Connect(const utl_IPinML& pins, int subSystem);
    void Disconnect(const utl_IPinML& pins, int subSystem, bool instrToMatrixOnly);

    void syncRelays(const utl_IPinML& pins);
    void Read(const utl_IPinML& pins, UnsignedM1D& value);
    unsigned int Read(LTXC::Core::HWContext &hwc) const;

private:
    RelayControl(int maxChannels);
    RelayControl();
    RelayControl(RelayControl&);
    void Wait(const utl_IPinML& pins);

public:
    static std::map<uint32_t, uint32_t> andMask;
    static std::map<uint32_t, uint32_t> orMask;
    static std::map<uint32_t, uint32_t> subsysWeBits;
    std::vector<uint32_t> weBits;
};

}

