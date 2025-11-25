#ifndef GDT_FXHSChannelPE_H
#define GDT_FXHSChannelPE_H

#ifndef GDT_INSTRUMENT_HXX
    #include <GDT_Instrument.hxx>
#endif

#include "GDT_ChannelPE.h"
#include "EVm_Include.h"
#include "rtls_bit_codes.h"
#include "CXPropertySet.h"

// Example instrument code
class GDT_FXHSChannelPE : public GDT_ChannelPE
{
public :
    int Initialize();      // create properties, enumerations, operations, links
    int PropertyCheck(const EVD_GDTPinIdArray &pins); // to evaluate apply settings are correct 
    float GetIRange (int i_range_field); // convert the ppmucr irange field to a float
private:
    GDT_ChannelPEType GetPEType() { return GDT_FXHSChannelPEType; };
    //    void SetLevels(const EVD_GDTPinIdArray &pins);
    //    void GetLevels(const EVD_GDTPinIdArray &pins);
    void GetRelays(const EVD_GDTPinIdArray & pins);
    void SetRelays(const EVD_GDTPinIdArray &pins) ;
    void GetPinState(const EVD_GDTPinIdArray& pins);
    void SetPinState(const EVD_GDTPinIdArray& pins);
    void GetPPMUState(const EVD_GDTPinIdArray& pins);
    void SetPPMUState(const EVD_GDTPinIdArray& pins);
    void SetProperty_AllRelays(int pinIndex, unsigned32 relayValue, unsigned32 relayMask);
    unsigned32 GetProperty_AllRelays(int pinIndex);
    void UpdateRelayStatus(int pinIndex); // called when connection mode was changed to reflect corresponding


	EVD_GDTGraphicTag DCLForeground;
    EVD_GDTGraphicTag DCLBackground;
    EVD_GDTGraphicTag PPMUForeground;
    EVD_GDTGraphicTag PPMUBackground;


    static const unsigned32 PE_RELAY;
    static const unsigned32 ATTEN_ON_A_RELAY;
    static const unsigned32 ATTEN_ON_B_RELAY;
    static const unsigned32 ATTEN_BYPASS_RELAY;
};

#endif
