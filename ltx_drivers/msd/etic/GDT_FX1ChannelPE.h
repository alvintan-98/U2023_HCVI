#ifndef GDT_FX1CHANNELPE_H
#define GDT_FX1CHANNELPE_H

#ifndef GDT_INSTRUMENT_HXX
    #include <GDT_Instrument.hxx>
#endif

#include "GDT_ChannelPE.h"
#include "EVm_Include.h"
#include "rtls_bit_codes.h"
#include "CXPropertySet.h"


// Example instrument code
class GDT_FX1ChannelPE : public GDT_ChannelPE
{
public :
    int Initialize();      // create properties, enumerations, operations, links
    int PropertyCheck(const EVD_GDTPinIdArray &pins); // to evaluate apply settings are correct 
    float GetIRange (int i_range_field); // convert the ppmucr irange field to a float
private:
    GDT_ChannelPEType GetPEType() { return GDT_FX1ChannelPEType; };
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
    //relay status changes
//FXTMU
	void GetMasterArrays(int start_pin_arr[MAX_NUM_TMUS],int stop_pin_arr[MAX_NUM_TMUS], int trig_pin_arr[MAX_NUM_TMUS], bool master_pin_arr[MAX_NUM_TMUS]);

	void GetConnectedTMUPins(const EVD_GDTPinIdArray &pins );
	void TMUSetLevels(const EVD_GDTPinIdArray &pins);
	void TMUGetLevels(const EVD_GDTPinIdArray &pins);
	void TMUSetRangeAndFilter(const EVD_GDTPinIdArray &pins);
	void TMUGetRangeAndFilter(const EVD_GDTPinIdArray &pins);
	void TMUGetMeasurementSetting(const EVD_GDTPinIdArray &pins);
	void TMUSetMeasurementSetting(const EVD_GDTPinIdArray &pins);
	void TMUGetComparatorSetting(const EVD_GDTPinIdArray &pins);
	void TMUSetComparatorSetting(const EVD_GDTPinIdArray &pins);
	void TMUGetSlopeSetting(const EVD_GDTPinIdArray &pins);
	void TMUSetSlopeSetting(const EVD_GDTPinIdArray &pins);



};

#endif
