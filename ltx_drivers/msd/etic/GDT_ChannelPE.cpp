#include <time.h>

#ifndef GDT_INSTRUMENT_HXX
    #include <GDT_Instrument.hxx>
#endif

#include <etic/EVe_Levels.hxx>
#include <etic/EVe_PinMode.hxx>
#include <etic/EVe_VoltagePmu.hxx>
#include <etic/EVe_CurrentPmu.hxx>
#include <GDT_ChannelPE.h>
#include <EVm_Control.h>
#include <MsdPinControl.h>
#include <PatSetup.hxx>
#include <EVm_FailProc.h>
#include <WFTid.hxx>
#include <expr.hxx>
#include <evIterator.hxx>
#include <etic/EVe_Sites.hxx>
#include <etic/EVe_ReadFloat.hxx>
#include <etic/EVe_WriteFloat.hxx>
#include <etic/EVe_ReadInt.hxx>
#include <etic/EVe_WriteInt.hxx>
#include <etic/EVe_Connect.hxx>
#include <FX1_tester_specific.hxx>
#include "UTLErrorHandler.hxx"

//trigger modes
const char GDT_ChannelPE::GDT_ARM_IMMEDIATELY[]    = "Immediate";
const char GDT_ChannelPE::GDT_ARM_ON_START[]       = "Start";
const char GDT_ChannelPE::GDT_ARM_ON_STOP[]        = "Stop";
const char GDT_ChannelPE::GDT_ON_DIRECT_TRIGGER [] = "Direct Pin";
const char GDT_ChannelPE::GDT_ON_DIGITAL_CHANNEL[] = "Digital Pin";
const char GDT_ChannelPE::GDT_ON_PATTERN_TRIGGER[] = "Pattern";


int GDT_ChannelPE::IsPinIdValid ( int pinid )  // report if PinId resolves to a usable instrument
{
    return EVx_DPInstance(pinid) != EV_NULL_RESOURCE;
}

// Properties have been updated with new data, do required actions
int GDT_ChannelPE::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
    if ( pins.get_num() == 0 ) return 1; // take no action 114358

    SetPinState(pins);
    SetLevels(pins);
    SetRelays(pins);
    SetPPMUState(pins);
    SetTiming(pins);

	TMUSetLevels(pins);
	TMUSetRangeAndFilter(pins);
	TMUSetComparatorSetting(pins);
	TMUSetSlopeSetting(pins);
	TMUSetMeasurementSetting(pins);
    return 0;
}

// method to capture the current state of the instrument
int GDT_ChannelPE::GetProperties(const EVD_GDTPinIdArray &pins)  
{
    if ( pins.get_num() == 0 ) return 1; // take no action 114358

    GetPinState(pins);
    GetLevels(pins);
    GetRelays(pins);
    GetPPMUState(pins);
    GetTiming(pins);

	//UpdateFXTMURelay(pins);
	GetConnectedTMUPins(pins);
	TMUGetLevels(pins);
	TMUGetRangeAndFilter(pins);
	TMUGetComparatorSetting(pins);
	TMUGetSlopeSetting(pins);
	TMUGetMeasurementSetting(pins);
    return 0;
}

// perform requested operation
int GDT_ChannelPE::DoOperation( int which, const EVD_GDTPinIdArray &pins ) 
{
    if ( pins.get_num() == 0 ) return 1; // take no action 114358

    switch ( which )
    {
	case 0: PPMUMeasure (pins); break;
	case 1: EVm_TMUStart (); break;
	case 2: ReadTMUMeasurements(pins); break;
    default: break;
    }
    return 0;
} 

void GDT_ChannelPE::SetProperty_Editable(const char* propName, bool value)
{
    EVD_GDTProperty *propx = get_property (propName);
    if (propx)
    {
	if (value)
	    propx->set_state(PROPERTY_STATE_EDITABLE);
	else
	    propx->reset_state(PROPERTY_STATE_EDITABLE);
    }
}

void GDT_ChannelPE::SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units)
{
    char text[40];
    CXProperty::MakeFloatString (text, value, units, 1, 1);  /////	

    EVD_GDTProperty *propx = get_property(propName);
    if (propx)
	propx->change_property_string(pinIndex, text);
}

float GDT_ChannelPE::GetProperty_Float(int pinIndex, const char* propName, STI_UNITS units)
{
    float result = TR_NO_FLOAT;
    EVD_GDTProperty *propx = get_property (propName);
    if (propx)
    {
	const char* strValue = propx->get_property_string(pinIndex);
	result = CXProperty::ConvertFloatString(strValue, units);
    }
    return result;
}

void GDT_ChannelPE::PPMUMeasure(const EVD_GDTPinIdArray& pins)
{   
    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx) {
            EV_Pgid pinId = pinx->get_pgid();
            int site = pinx->get_site();

	    if (PPMUMeasureAverages < 1 || PPMUMeasureAverages > 1000)
	       PPMUMeasureAverages = 1;
//	    ev_SiteInfo &LoadedSites = EV_CURTP -> GetLoadedSites ();
	    int singlePin;
	    evPinIterator pin_iter( pinId );
	    while ((singlePin = pin_iter.Next()) >= 0) {
//	    for () { // iterate over channel
//	       evChannelIterator TrPinChIter (tr_pin, TRUE, &LoadedSites);
//	       while ((TrPinTCh = TrPinChIter.Next ()) != TR_NULL_PIN) {
		ev_multi_float result;
		int32 ppmucr =  read_int (PPMUCR, (EV_Pgid)singlePin);
		bool measureVoltage = (ppmucr & 0x1000);
		float i_range = GetIRange ((ppmucr >> 8) & 0x7);
                float v_range = TR_AUTO_RANGE;
                if (measureVoltage) {
                   result = measure_voltage_ppmu(singlePin, v_range, PPMUMeasureAverages, PPMUMeasureDelay, OO_NC);
		   PPMUMeasureResult[singlePin] = result[site];
		   MeasureVoltage[singlePin] = 1;
                } else {
		   result = measure_current_ppmu(singlePin, i_range, PPMUMeasureAverages, PPMUMeasureDelay, OO_NC);
		   PPMUMeasureResult[singlePin] = result[site];
		   MeasureVoltage[singlePin] = 0;
                }
	    }
        }
    }
}

void GDT_ChannelPE::SetLevels(const EVD_GDTPinIdArray &pins) 
{
    EV_Pgid pinId = -1;
    int site = -1;
    EVD_GDTProperty *propx = NULL;

    for (int pin = 0; pin < pins.get_num(); pin++ )
    {
        float vih = TR_NO_FLOAT, vil = TR_NO_FLOAT, voh = TR_NO_FLOAT, vol = TR_NO_FLOAT, tch = TR_NO_FLOAT;
	float tcl = TR_NO_FLOAT, vref = TR_NO_FLOAT, vtt = TR_NO_FLOAT, ioh = TR_NO_FLOAT, iol = TR_NO_FLOAT;
        // Properties without new values get TR_NO_FLOAT. This prevents them from being written when they haven't changed
	if ((propx = get_property("VIH")))
	    vih = propx ->has_new_values(pin) ? GetProperty_Float(pin, "VIH",  U_V) : TR_NO_FLOAT;
	if ((propx = get_property("VIL")))
	    vil =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "VIL",  U_V) : TR_NO_FLOAT;
	if ((propx = get_property("VOH")))
	    voh =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "VOH",  U_V) : TR_NO_FLOAT; 
	if ((propx = get_property("VOL")))
	    vol =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "VOL",  U_V) : TR_NO_FLOAT;
	if ((propx = get_property("TCH")))
	    tch =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "TCH",  U_V) : TR_NO_FLOAT; 
	if ((propx = get_property("TCL")))
	    tcl =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "TCL",  U_V) : TR_NO_FLOAT;
	if ((propx = get_property("VREF")))
	    vref = propx->has_new_values(pin) ? GetProperty_Float(pin, "VREF", U_V) : TR_NO_FLOAT; 
	if ((propx = get_property("VTT")))
	    vtt =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "VTT",  U_V) : TR_NO_FLOAT;
	if ((propx = get_property("IOH")))
	    ioh =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "IOH",  U_A) : TR_NO_FLOAT;
	if ((propx = get_property("IOL")))
	    iol =  propx-> has_new_values(pin) ? GetProperty_Float(pin, "IOL",  U_A) : TR_NO_FLOAT;

        const EVD_GDTPinId *pinx = pins.get_pin(pin);
        if (pinx)
	{
            pinId = pinx->get_pgid();
	    site = pinx->get_site();
	}
        else
            continue; // pin not found, error

        ev_multi_int32 dclcr = read_int (DCLCR, pinId);
	bool vtt_mode = (dclcr[site] & 0x80) ? true : false;
	bool hvtt_mode = (dclcr[site] & 0x1000000) ? true : false;
 	if (vtt_mode || hvtt_mode)
 	    vref = vtt;

        // Don't call levels statement unless at least one value has changed
        if (vih != TR_NO_FLOAT || vil != TR_NO_FLOAT || voh != TR_NO_FLOAT || vol != TR_NO_FLOAT || tch != TR_NO_FLOAT ||
            tcl != TR_NO_FLOAT || vref != TR_NO_FLOAT || ioh != TR_NO_FLOAT || iol != TR_NO_FLOAT)
            levels(pinId, vil, vih, vol, voh, TR_NO_FLOAT, iol, iol, ioh, ioh, vref, tcl, tch );
    }
}

void GDT_ChannelPE::GetLevels(const EVD_GDTPinIdArray &pins)
{
    EVD_GDTProperty *propx = NULL;

    float vih = TR_NO_FLOAT, vil = TR_NO_FLOAT, voh = TR_NO_FLOAT, vol = TR_NO_FLOAT, tch = TR_NO_FLOAT;
    float tcl = TR_NO_FLOAT, vref = TR_NO_FLOAT, vtt = TR_NO_FLOAT, ioh = TR_NO_FLOAT, iol = TR_NO_FLOAT;
    float iohrange = TR_NO_FLOAT, iolrange = TR_NO_FLOAT;

    EV_Pgid pinId = -1;
    ev_SiteInfo sites_sav = EV_CURTP->GetActiveSites();

    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx)
            pinId = pinx->get_pgid();
        else
            continue;

	int site = pinx->get_site();

	set_active_sites ((ev_SiteNumber)site); // set active sites to pinx->get_site()

        ev_multi_int32 dclcr = read_int (DCLCR, pinId);
	bool vtt_mode = (dclcr[site] & 0x80) ? true : false;
	bool hvtt_mode = (dclcr[site] & 0x1000000) ? true : false;

        get_levels(pinId, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, tcl, tch);

        // PAR - help, how to tell if Clamps or Load are currently in control?
        bool load_on = true; // true if loads are programmed and turned on
        bool clamp_on = true;// true if clamps are programmed and turned on

        SetProperty_Float(pinIndex, "VIH", vih, U_V); 
        SetProperty_Float(pinIndex, "VIL", vil, U_V); 
        SetProperty_Float(pinIndex, "VOH", voh, U_V); 
        SetProperty_Float(pinIndex, "VOL", vol, U_V); 
        SetProperty_Editable("VREF", load_on);           // gray out edit box if loads are off
        SetProperty_Float(pinIndex, "TCL", tcl, U_V); 
        SetProperty_Editable("TCH", clamp_on);           // gray out edit box if clamps are off
        SetProperty_Float(pinIndex, "TCH", tch, U_V);
        SetProperty_Editable("TCL", clamp_on);           // gray out edit box if clamps are off
        SetProperty_Float(pinIndex, "IOH", ioh, U_A);
        SetProperty_Editable("IOH", load_on);           // gray out edit box if loads are off
        SetProperty_Float(pinIndex, "IOL", iol, U_A);
        SetProperty_Editable("IOL", load_on);           // gray out edit box if loads are off
	
	if ((propx = get_property("VREF")))
	{
	    if (!(vtt_mode || hvtt_mode))
		SetProperty_Float(pinIndex, "VREF", vref, U_V); 
	    else
		propx->change_property_string (pinIndex, "N/A");
	}
	if ((propx = get_property("VTT")))
	{
	    if ((vtt_mode || hvtt_mode))
		SetProperty_Float(pinIndex, "VTT", vref, U_V); 
	    else
		propx->change_property_string (pinIndex, "N/A");
	}
    }
    set_active_sites (sites_sav);// set active sites to sites_sav
}

//
// relay reads are done with register reads of the PERLY and PECAL registers
void GDT_ChannelPE::GetRelays_Common(const EVD_GDTPinIdArray & pins, const getRelayStruct *relays, int relayCount)
{
    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx)
        {
            EV_Pgid pinId = pinx->get_pgid();
            int site = pinx->get_site();
            ev_multi_int32 perly = read_int (PERLY, pinId);
            ev_multi_int32 pecal = read_int (PECAL, pinId);

            for (int idx = 0; idx < relayCount; idx++)
            {
                EVD_GDTProperty *propx = NULL;
                if ((propx = get_property (relays[idx].propertyName))) {
                    int32 registerValue = ((relays[idx].relay == GDT_PERLY) ? perly[site] : pecal[site]);
		    char closed = (registerValue & relays[idx].registerMask) ? 1 : 0;
                    propx->change_property_boolean(pinIndex, closed);
                }
            }
        }
    }
}

//
// relay writes are done using the connect etic
void GDT_ChannelPE::SetRelays_Common(const EVD_GDTPinIdArray &pins, const setRelayStruct *relays, int relayCount)
{
    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx)
        {
            EV_Pgid pinId = pinx->get_pgid();

            for (int idx = 0; idx < relayCount; idx++)
            {
                EVD_GDTProperty *propx = NULL; 
                if ((propx = get_property (relays[idx].propertyName))) {
                    if (propx->has_new_values(pinIndex))
                    {
                        bool closed = propx->get_property_boolean(pinIndex);
                        if (relays[idx].relay == CAL_RELAY) // connect etic does not support CAL (BUS) relay
                            write_int (PERLY, pinId, closed ?  EVr_CALBUS_HI_RELAY_ON : EVr_CALBUS_HI_RELAY_OFF);
			else if (relays[idx].relay == ABUS1_RELAY)
                            write_int (PECAL, pinId, closed ?  EVr_PMU_RELAY_ON : EVr_PMU_RELAY_OFF);
			else if (relays[idx].relay == ABUS3_RELAY)
                            write_int (PECAL, pinId, closed ?  EVr_ABUS3_RELAY_ON : EVr_ABUS3_RELAY_OFF);
                        else if (closed)
                            connect_pins (pinId, relays[idx].relay, 0);
                        else
                            disconnect_pins (pinId, relays[idx].relay, 0);
                    }
                }
            }
        }
    }
}

static EV_Pgid GetPgidFromChannel (int channel, int site)
{
    for (int ii = 0; ii < MAX_PINS; ii++)
       if (EV_CURTP -> GetPinLog (ii, site) == channel)
	   return EV_Pgid(ii);
    return TCH(channel);
}

void GDT_ChannelPE::GetPinState_Common(const EVD_GDTPinIdArray& pins)
{
    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx)
        {
            EVD_GDTProperty *propx = NULL; 
            ev_RTLS_driver_mode driver_mode;
            ev_RTLS_strobe_mode strobe_mode;
            ev_RTLS_pin_mode load_mode;
            EV_Pgid pinId = pinx->get_pgid();
            int site = pinx->get_site();
            //
            // strings for the DriveData / DriveIO fields.
            static const char *DRIVER_HIGH = "High";
            static const char *DRIVER_LOW = "Low";
            static const char *DRIVER_ON = "On";
            static const char *DRIVER_OFF = "Off";
            static const char *DRIVER_BUSY = "Busy";
            static const char *DRIVER_UNKNOWN = "Unknown";

            get_pin_mode(pinId, driver_mode, strobe_mode, load_mode);
            int channel = pinId.GetTCNum(site);
	    bool odd_channel = (channel & 0x1) ? true : false;

            ev_multi_int32 fafmtmd = read_int (FAFMTMD, pinId);
            ev_multi_int32 pemode = read_int (PEMODE, pinId);
            ev_multi_int32 tssmode = read_int (TSSMODE, pinId);
            ev_multi_int32 dclcr = read_int (DCLCR, pinId);
            ev_multi_int32 tgmode = read_int (TGMODE, pinId);
            ev_multi_int32 pstmux = read_int (PSTMUX, pinId);
            bool pat_running = ((tssmode[1] & 0x2000001) != 0); // check busy and keep-alive busy bits
            bool simulation = ((tr_sp != NULL) && (tr_sp -> execute_mode != EVx_USING_HW));
	    bool drive_mux = (tgmode[site] & 0x400000) ? true : false;
	    bool drive_quad_mux = (pstmux[site] & 0x10000000) ? true : false;
	    bool drive_diff = (dclcr[site] & 0x100000) ? true : false;
	    bool strobe_mux = (tgmode[site] & 0x300000) ? true : false;
	    bool strobe_quad_mux = (pstmux[site] & 0x40000000) ? true : false;
	    bool strobe_diff = (dclcr[site] & 0x10000) ? true : false;
	    bool vtt_mode = (dclcr[site] & 0x80) ? true : false;
	    bool hvtt_mode = (dclcr[site] & 0x1000000) ? true : false;

            if ((propx = get_property("VTTMode"))) {
		if (hvtt_mode)
		    propx->change_property_string (pinIndex, GDT_VTT_MODE_HIGH);
		else if (vtt_mode)
		    propx->change_property_string (pinIndex, GDT_VTT_MODE_NORMAL);
		else
		    propx->change_property_string (pinIndex, GDT_VTT_MODE_OFF);
            }
	    // the editable field is not changable per channel, if it ever becomes so, we can uncomment this code.
// 	    SetProperty_Editable("VREF", !(vtt_mode || hvtt_mode));     // gray out edit box if vref
// 	    SetProperty_Editable("VTT", (vtt_mode || hvtt_mode));   // gray out edit box if not vref

            if ((propx = get_property("DriveData"))) {
                const char *data_state = NULL;
                if ((fafmtmd[site] & 0xc) == 0xc)      // static high
                    data_state = DRIVER_HIGH;
                else if ((fafmtmd[site] & 0xc) == 0x8) // static low
                    data_state = DRIVER_LOW;
                else if (pat_running)            // pattern is running, cannot read
                    data_state = DRIVER_BUSY;
                else if (simulation)             // simulation mode, cannot read
                    data_state = DRIVER_UNKNOWN;
                else                             // read state of tg output formatters
                    data_state = (fafmtmd[site] & 0x1000) ? DRIVER_HIGH : DRIVER_LOW;

                if (data_state)
                    propx->change_property_string(pinIndex, data_state);
            }
            if ((propx = get_property("DriveIO"))) {
                const char *io_state = NULL;
                if ((fafmtmd[site] & 0x3) == 0x3)      // static on
                    io_state = DRIVER_ON;
                else if ((fafmtmd[site] & 0x3) == 0x2) // static off
                    io_state = DRIVER_OFF;
                else if (pat_running)            // pattern is running, cannot read
                    io_state = DRIVER_BUSY;
                else if (simulation)             // simulation mode, cannot read
                    io_state = DRIVER_UNKNOWN;
                else                             // read state of tg output formatters
                    io_state = (fafmtmd[site] & 0x2000) ? DRIVER_ON : DRIVER_OFF;

                if (io_state)
                    propx->change_property_string(pinIndex, io_state);
            }

            // this mapping of register values to driver modes is inexact. The hardware 
            // shouldn't ever be programmed into some of these states. But if the current 
            // programmed value acts like a particular mode, I display it as that mode.
            if ((propx = get_property("DriverMode")))
            {
                const char *driver_mode = GDT_DRIVER_MODE_UNKNOWN;

                switch (fafmtmd[site] & 0xf) {
                case 0x0: // pattern data, pattern I/O
                case 0x1: // pattern data, invalid I/O
                case 0x4: // invalid data, pattern I/O
                case 0x5: // invalid data, invalid I/O
                    driver_mode = GDT_DRIVER_MODE_PATTERN; break;
                case 0x2: // pattern data, static off
                case 0x6: // invalid data, static off
                case 0xa: // static low, static off
                case 0xe: // static high, static off
                    driver_mode = GDT_DRIVER_MODE_STATIC_OFF; break;
                case 0x3: // pattern data, static on
                case 0x7: // invalid data, static on
                    driver_mode = GDT_DRIVER_MODE_STATIC_ON; break;
                case 0xb: // static low, static on
                    driver_mode = GDT_DRIVER_MODE_STATIC_LOW; break;
                case 0xf: // static high, static on
                    driver_mode = GDT_DRIVER_MODE_STATIC_HIGH; break;
                case 0x8: // static low, pattern I/O
                case 0x9: // static low, invalid
                case 0xc: // static high, pattern I/O
                case 0xd: // static high, invalid
                default:  driver_mode = GDT_DRIVER_MODE_UNKNOWN; break;
                }
                propx->change_property_enum(pinIndex, driver_mode);
            }

            if ((propx = get_property("DriveMux")))
            {
		if (drive_quad_mux) {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_QUAD);
		} else if (drive_mux) {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_MUX);
		} else {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_NOMUX);
		}
		// PAR - help, editable is not settable on a per-channel basis
		// set VIH/VIL/VT editable based on mux/diff mode
		//	       int editable = (drive_mux && odd_channel) ? 0 : 1;
		//	       printf ("chan%d, odd_chan%d drivemux %d editable %d\n", channel, odd_channel, drive_mux, editable);
		//	       if ((propx = get_property("VIH")))
		//		  propx->set_editable (editable);
		//	       if ((propx = get_property("VIL")))
		//		  propx->set_editable (editable);
		//	       if ((propx = get_property("VT")))
		//		  propx->set_editable (editable);
	    }
	    if ((propx = get_property("DriveDiff")))
            {
		if (drive_diff) {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_DIFF);
		} else {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_NODIFF);
		} 
	    }
	    
            if ((propx = get_property("DriveMasterSlave")))
	    {
		if ((drive_quad_mux && ((channel % 4) == 2)) || ((drive_mux || drive_diff) && ((channel % 2) == 0)))
		    propx->change_property_string(pinIndex, "Master to:");
		else if (drive_quad_mux || drive_mux || drive_diff)
		    propx->change_property_string(pinIndex, "Slave to:");
		else
		    propx->change_property_string(pinIndex, "");
	    }
            if ((propx = get_property("DriveMuxText")))
	    {
		char buff[80] = "";
		char tt_buff[256] = "";
		if (drive_quad_mux) {
		    int base_chan = channel & ~0x3;
		    if (channel != (base_chan + 2))
			sprintf (buff, "%s", GetPgidFromChannel(base_chan + 2, site).GetName());
		    else
			sprintf (buff, "%s, %s, %s", 
				 GetPgidFromChannel(base_chan + 0, site).GetName(), 
				 GetPgidFromChannel(base_chan + 1, site).GetName(), 
				 GetPgidFromChannel(base_chan + 3, site).GetName());
		    strncpy (tt_buff, buff, 255);
		    //		  if (strlen (buff) > 20)
		    //		     sprintf (buff+20, "...");
		} else if (drive_mux || drive_diff) {
		    int other_chan = channel ^ 0x1;
		    EV_Pgid other_pin = GetPgidFromChannel(other_chan, site);
		    sprintf (buff, "%s", other_pin.GetName());
		    strncpy (tt_buff, buff, 255);
		    //		  if (strlen (buff) > 20)
		    //		     sprintf (buff+20, "...");
		}
		propx->change_property_string(pinIndex, buff);
		//	       propx->set_tooltip (tt_buff); // PAR HELP: need this to be per-channel
	    }

            if ((propx = get_property("CmpMode")))
                set_property_enum_int (propx, pinIndex, strobe_mode);

            if ((propx = get_property("StrobeMux")))
            {
		if (strobe_quad_mux) {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_QUAD);
		} else if (strobe_mux) {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_MUX);
		} else {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_NOMUX);
		}
		// PAR - help, editable is not settable on a per-channel basis
		// set VOH/VOL editable based on mux / diff mode
		//	       int editable = (strobe_mux && odd_channel) ? 0 : 1;
		//	       if ((propx = get_property("VOH")))
		//		  propx->set_editable (editable);
		//	       if ((propx = get_property("VOL")))
		//		  propx->set_editable (editable);
	    }

            if ((propx = get_property("StrobeDiff")))
            {
		if (strobe_diff) {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_DIFF);
		} else {
		    propx->change_property_string (pinIndex, GDT_MUX_MODE_NODIFF);
		} 
	    }

            if ((propx = get_property("StrobeMasterSlave")))
	    {
		if ((strobe_quad_mux && ((channel % 4) == 2)) || ((strobe_mux || strobe_diff) && ((channel % 2) == 0)))
		    propx->change_property_string(pinIndex, "Master to:");
		else if (strobe_quad_mux || strobe_mux || strobe_diff)
		    propx->change_property_string(pinIndex, "Slave to:");
		else
		    propx->change_property_string(pinIndex, "");
	    }
            if ((propx = get_property("StrobeMuxText")))
	    {
		char buff[80] = "";
		char tt_buff[256] = "";
		if (strobe_quad_mux) {
		    int base_chan = channel & ~0x3;
		    if (channel != (base_chan + 2))
			sprintf (buff, "%s", GetPgidFromChannel(base_chan + 2, site).GetName());
		    else
			sprintf (buff, "%s, %s, %s", 
				 GetPgidFromChannel(base_chan + 0, site).GetName(), 
				 GetPgidFromChannel(base_chan + 1, site).GetName(), 
				 GetPgidFromChannel(base_chan + 3, site).GetName());
		    strncpy (tt_buff, buff, 255);
		    //		  if (strlen (buff) > 20)
		    //		     sprintf (buff+20, "...");
		} else if (strobe_mux || strobe_diff) {
		    int other_chan = channel ^ 0x1;
		    EV_Pgid other_pin = GetPgidFromChannel(other_chan, site);
		    sprintf (buff, "%s",other_pin.GetName());
		    strncpy (tt_buff, buff, 255);
		    //		  if (strlen (buff) > 20)
		    //		     sprintf (buff+20, "...");
		}
		propx->change_property_string(pinIndex, buff);
		//	       propx->set_tooltip (tt_buff); // PAR HELP: need this to be per-channel
	    }

            if ((propx = get_property("CmpDiffChannel"))) {
		char buff[80] = "";	      
		int other_chan = channel ^ 0x1;
		EV_Pgid other_pin = GetPgidFromChannel(other_chan, site);
		sprintf (buff, "%s", other_pin.GetName());
		propx->change_property_string(pinIndex, buff);

	    }

            if ((propx = get_property("CmpDiffMode"))) {
                propx->change_property_string(pinIndex, (strobe_diff ? "On" : "Off"));
            }

            if ((propx = get_property("LoadMode")))
            {
                const char *load_state = "";
                switch (pemode[site] & 0x300) {
                case 0x000: load_state = GDT_LOAD_MODE_NORMAL; break;
                case 0x100: load_state = GDT_LOAD_MODE_ON; break;
                case 0x200: load_state = GDT_LOAD_MODE_OFF; break;
                }
                propx->change_property_enum(pinIndex, load_state);
            }
            if ((propx = get_property("ClampStatus")))
	    {
		propx->change_property_string (pinIndex, (dclcr & 0x40000000) ? "Disabled" : "Enabled");
	    }
            if ((propx = get_property("TerminationMode")))
                set_property_enum_int (propx, pinIndex, load_mode);

            ev_multi_int32 failCount;
            EVm_ReadFailCount(pinId, &failCount);
            if ((propx = get_property("FailCountValue")))
                propx->change_property_int(pinIndex, failCount[site]);
            //
            // Get the DCL Active/Passive state
            if ((propx = get_property("DCLState"))) {
                int pepinfun = read_int (PEPINFUN, pinId);
                bool DCLActive = (pepinfun & 0x200);
                propx->change_property_string(pinIndex, (DCLActive ? "DCL: Active" : "DCL: Passive"));
            }
        }
    }
}

void GDT_ChannelPE::SetPinState_Common(const EVD_GDTPinIdArray& pins)
{
    const EVD_GDTProperty *propx = NULL; 

    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx)
        {
           ev_RTLS_driver_mode driver_mode = EV_DRIVER_NC;
           ev_RTLS_strobe_mode strobe_mode = EV_STROBE_NC;
           ev_RTLS_pin_mode load_mode = PM_NC;
           EV_Pgid pinId = pinx->get_pgid();
           int site = pinx->get_site();

           propx = get_property("DriverMode");
           if (propx && propx->has_new_values(pinIndex))
               driver_mode = (ev_RTLS_driver_mode)get_property_enum_int(propx, pinIndex);


            propx = get_property("CmpMode");
            if (propx && propx->has_new_values(pinIndex))
                strobe_mode = (ev_RTLS_strobe_mode)get_property_enum_int(propx, pinIndex);

            propx = get_property("TerminationMode");
            if (propx && propx->has_new_values(pinIndex))
            {
               const char* termModeValue = propx->get_property_enum(pinIndex);
               load_mode = (ev_RTLS_pin_mode)get_property_enum_int(propx, pinIndex);
            }

            if (driver_mode != EV_DRIVER_NC || strobe_mode != EV_STROBE_NC || load_mode != PM_NC) {
                pin_mode(pinId, driver_mode, strobe_mode, load_mode);
            }
        }
    }
}

void GDT_ChannelPE::GetPPMUState_Common(const EVD_GDTPinIdArray& pins)
{
    const EVD_GDTProperty *propx = NULL; 
    int pinIndex = 0;
    int numPins = pins.get_num();
    const EVD_GDTPinId *pinx = NULL;

    for ( pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        pinx = pins.get_pin(pinIndex);
        if (pinx)
        {
        	EV_Pgid pinId = pinx->get_pgid();
        	int site = pinx->get_site();
            ev_multi_float forceValue = TR_NO_FLOAT;
            EVD_GDTProperty *propx = NULL; 
            float range = TR_NO_FLOAT;
            ev_multi_float clampLow = TR_NO_FLOAT;
            ev_multi_float clampHigh = TR_NO_FLOAT;
            float delay = TR_NO_FLOAT;
            ev_RTLS_on_off state(OO_NC);
            STI_UNITS forceUnits;


            int32 perly =  read_int (PERLY, pinId);
            int32 ppmucr =  read_int (PPMUCR, pinId);
            int32 pepinfun =  read_int (PEPINFUN, pinId);
            bool forceVoltage = !(ppmucr & EVr_FX1_PPMU_VFORCE_BIT);
            bool measureVoltage = (ppmucr & 0x1000);
	    
            bool enabled = (ppmucr & EVr_PPMU_MASK);
	    bool ppmuHiZ = pepinfun & 0x400;
            // both ppmu and meas relays must be closed
            bool connected = (perly & EVr_MEAS_RELAY_MASK) && (perly & EVr_PPMU_RELAY_MASK);
	    clampLow = read_float (PEPPCL, pinId);
	    clampHigh = read_float (PEPPCH, pinId);
            if (forceVoltage)
            {
                get_voltage_ppmu(pinId, forceValue, range, state, delay );
                forceUnits = U_V;
            }
            else
            {
		float dummy1, dummy2;
                get_current_ppmu(pinId, forceValue, range, dummy1, dummy2, state, delay );
                forceUnits = U_A;
            }
            if ((propx = get_property ("PPMUForceMode")))
            {
		int ppmuForceMode;
		if (ppmuHiZ)
		    ppmuForceMode = MSD_PPMU_FORCE_N;
		else
		    ppmuForceMode = (forceVoltage) ? MSD_PPMU_FORCE_V : MSD_PPMU_FORCE_I;

		set_property_enum_int (propx, pinIndex, ppmuForceMode);
            }
            if ((propx = get_property ("PPMUMeasureMode")))
            {
		PPMUMeasureMode = (measureVoltage) ? MSD_PPMU_MEASURE_V : MSD_PPMU_MEASURE_I;
                set_property_enum_int (propx, pinIndex, PPMUMeasureMode);
            }
            if ((propx = get_property ("PPMUMeasureAverages")))
            {
                char buff[10];
                sprintf (buff, "%d", PPMUMeasureAverages);
                 propx->change_property_string (pinIndex, buff);
            }
            SetProperty_Float(pinIndex, "PPMUClampHigh", clampHigh[site], U_V);
            SetProperty_Float(pinIndex, "PPMUClampLow", clampLow[site], U_V);
	    if ((propx = get_property ("PPMUForceValue")))
	    {
		if (ppmuHiZ)
		    propx->change_property_string(pinIndex, "");
		else
		    SetProperty_Float(pinIndex, "PPMUForceValue",forceValue[site], forceUnits);
	    }
            SetProperty_PPMUIRange(pinIndex, range);
            if ((propx = get_property ("PPMUMeasureDelay")))
            {
                SetProperty_Float(pinIndex, "PPMUMeasureDelay", PPMUMeasureDelay, U_s);
            }
            if ((propx = get_property ("PPMUAction")))
            {   //
                // mapping the etic function return into the action button. This is weird because
                // the states returned don't match the states that were set. For example, when doing a set, 
                // power up means power up the PPMU , but when doing a get it means that the PPMU is powered
                // up and disconnected. There is also a cadence-envision mapping going on here.
                // The term "connected" in the cadence language means the same as "apply" in envision
// PAR - ideally we should be using ppmu get for this, but it doesn't give the right answers.
//                 switch (state)
//                 {
//                 case APPLY: propx->change_property_enum(pinIndex, GDT_PPMU_ACTION_CONN); break;
//                 case POWER_UP: propx->change_property_enum (pinIndex, GDT_PPMU_ACTION_POWER_UP); break;
//                 case CONN: propx->change_property_enum (pinIndex, GDT_PPMU_ACTION_POWER_DOWN); break;
//                 default: propx->change_property_enum (pinIndex, GDT_PPMU_ACTION_DISCONN); break;
//                 }

	       ev_RTLS_relays connect;
	       const EV_Pgid pgid = pinId;
	       float delay = 0;
	       
	       boolean temp_connect = get_connect_pins (pgid, connect, delay);
	       int temp_int = (connect & (MEAS_RELAY)) ? 2 : 0;
	       temp_int |= ((ppmucr & EVr_PPMU_MASK) && (connect & (PPMU_RELAY))) ? 1 : 0;

	       switch(temp_int) 
	       {
		  case 0x2 : propx->change_property_enum (pinIndex, GDT_PPMU_ACTION_POWER_DOWN); break;
		  case 0x3 : propx->change_property_enum(pinIndex, GDT_PPMU_ACTION_CONN); break;
		  case 0x1 : propx->change_property_enum (pinIndex, GDT_PPMU_ACTION_POWER_UP); break;	
		  default  : propx->change_property_enum (pinIndex, GDT_PPMU_ACTION_DISCONN); break;
	       }
	    }

            if ((propx = get_property ("PPMUStatus")))
            {
                // check HiZ bit
                const char *force = "";
		if (ppmuHiZ)
		    force = "FZ";
		else if (!enabled)
		    force = "FN";
		else if (forceVoltage)
		    force = "FV";
		else
		    force = "FI";
                const char *meas = (measureVoltage) ? "MV" : "MI";
                char buff[80];
                sprintf (buff, "%s/%s", force, meas);
                propx->change_property_string (pinIndex, buff);
            }
            if ((propx = get_property ("PPMUEnableState")))
            {
                propx->change_property_string (pinIndex, (enabled) ? "Enabled" : "Disabled");
            }
            if ((propx = get_property ("PPMUClampStatus")))
            {
                bool clamps_enabled =  (ppmucr & 0x40); // check the clamp enable bit
                propx->change_property_string (pinIndex, clamps_enabled ? "Enabled" : "Disabled");
            }
            if ((propx = get_property("PPMUState")))
            {
                int pepinfun = read_int (PEPINFUN, pinId);
                bool PPMUActive = (pepinfun & 0x100);
                propx->change_property_string(pinIndex, (PPMUActive ? "PPMU: Active" : "PPMU: Passive"));
            }
	    if (PPMUMeasureResult[pinId] != TR_NO_FLOAT)
	       SetProperty_Float(pinIndex, "PPMUMeasureResult", PPMUMeasureResult[pinId], (MeasureVoltage[pinId] == 1) ? U_V : U_A);
        }
    }
}

void GDT_ChannelPE::SetPPMUState_Common(const EVD_GDTPinIdArray& pins)
{
    const EVD_GDTProperty *propx = NULL; 
    for (int pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (pinx == NULL)
            continue;

        bool forceModeDirty = false, measureModeDirty = false, forceValueDirty = false, iRangeDirty = false, 
	    clampLowDirty = false, clampHighDirty = false, stateDirty = false; 

        ev_RTLS_on_off state(OO_NC);        // sets forcing values without changing state
        int forceMode = -1, measureMode = -1;
        ev_multi_float forceValue = TR_NO_FLOAT;
        float i_range = TR_NO_FLOAT, clampLow = TR_NO_FLOAT, clampHigh = TR_NO_FLOAT;
        float delay = 0;
        EV_Pgid pinId = pinx->get_pgid();
        //
        // Now see if the state has changed
        if ((propx = get_property ("PPMUAction")))
        {
            // PAR - SPR123553 - Don't use the CAD_SET action because it doesn't support HiZ mode
            stateDirty = propx->has_new_values(pinIndex);
            // if the user wants to change the state, overwrite the CAD_SET action with the user action
	    //            if (stateDirty)
	    state = (ev_RTLS_on_off)get_property_enum_int(propx, pinIndex);
        }
        if ((propx = get_property("PPMUForceMode")))
        {
            forceModeDirty = propx->has_new_values(pinIndex);
            forceMode = GetProperty_PPMUForceMode(pinIndex);
        }
        if ((propx = get_property("PPMUMeasureMode")))
        {
            measureModeDirty = propx->has_new_values(pinIndex);
            measureMode = GetProperty_PPMUMeasureMode(pinIndex);
            if (measureModeDirty)
		write_int (PPMUCR, pinId, (measureMode == MSD_PPMU_MEASURE_V) ?  0x3000 : 0x2000);
        }
        if ((propx = get_property ("PPMUMeasureAverages")))
        {
            if (propx->has_new_values(pinIndex))
            {
                const char *avgStr = propx->get_property_string(pinIndex);
                sscanf (avgStr, "%d", &PPMUMeasureAverages);
            }
        }
        if ((propx = get_property ("PPMUMeasureDelay")))
        {
            if (propx->has_new_values(pinIndex))
                PPMUMeasureDelay = GetProperty_Float(pinIndex, "PPMUMeasureDelay",  U_s);
        }
        if ((propx = get_property("PPMUForceValue")))
        {
            if ((forceValueDirty = propx->has_new_values(pinIndex)))
            {
                STI_UNITS unit = (forceMode == MSD_PPMU_FORCE_V) ? U_V : U_A;
                forceValue = GetProperty_Float (pinIndex, "PPMUForceValue", unit);
            }
        }
        if ((propx = get_property("PPMUIRange")))
        {
            if ((iRangeDirty = propx->has_new_values(pinIndex)))
                i_range = get_property_enum_float (propx, pinIndex);
        }
        if ((propx = get_property("PPMUClampLow")))
        {
            if ((clampLowDirty = propx->has_new_values(pinIndex)))
	    {
		clampLow = GetProperty_Float (pinIndex, "PPMUClampLow", U_V);
		write_float (PEPPCL, pinId, clampLow);
	    }
        }
        if ((propx = get_property("PPMUClampHigh")))
        {
            if ((clampHighDirty = propx->has_new_values(pinIndex)))
	    {
		clampHigh = GetProperty_Float (pinIndex, "PPMUClampHigh", U_V);
		write_float (PEPPCH, pinId, clampHigh);
	    }
        }
        if (forceMode == MSD_PPMU_FORCE_V && (forceModeDirty || forceValueDirty || iRangeDirty || stateDirty))
        {
            if (state == OO_NC)
                voltage_ppmu(EVe_VoltagePmu::CAD_SET, pinId, forceValue, i_range, state, delay);
            else
                voltage_ppmu (pinId, forceValue, i_range, state, delay);
        }
        else if (forceMode == MSD_PPMU_FORCE_I && (forceModeDirty || iRangeDirty || forceValueDirty || stateDirty))
        {
            if (state == OO_NC)
                current_ppmu (EVe_CurrentPmu::CAD_SET, pinId, forceValue, i_range, TR_NO_FLOAT, TR_NO_FLOAT, state, delay);
            else
                current_ppmu (pinId, forceValue, i_range, TR_NO_FLOAT, TR_NO_FLOAT, state, delay);
        }
	else if (forceMode == MSD_PPMU_FORCE_N && (forceModeDirty || iRangeDirty || forceValueDirty || stateDirty))
	{
	    if (forceModeDirty)
	    {
                current_ppmu (pinId, 0.0, i_range, TR_NO_FLOAT, TR_NO_FLOAT, state, delay);
	    }
	    else
	    {
		int32 ppmucr =  read_int (PPMUCR, pinId);
		bool forceVoltage = !(ppmucr & EVr_FX1_PPMU_VFORCE_BIT);
		if (forceVoltage)
		    voltage_ppmu (pinId, forceValue, i_range, state, delay);
		else
		    current_ppmu (pinId, forceValue, i_range, TR_NO_FLOAT, TR_NO_FLOAT, state, delay);
	    }	
	}
    }   
}

enum timesetDisplay_columns
{
    Timeset_col, 
    Pin_col, 
    Site_col, 
    T0_col, 
    C0_col, 
    Format_col, 
    Format2_col, 
    On_col, 
    Off_col, 
    Precede_col, 
    Data_col, 
    Return_col, 
    column_max
};
const char *columnTitles[] = {
    "Timeset", 
     "Pin", 
     "Site", 
     "T0", 
     "C0", 
     "", 
     "Format", 
     "On", 
     "Off", 
     "Precede", 
     "Data", 
     "Return"
};
enum TSDisplayColumns
{
    TSWftn_col, 
    TSAlias_col, 
    TSWfc_col, 
    TSPeriod_col, 
    TSSyncPeriod_col, 
    TSEvent1_col, 
    TSTime1_col, 
    TSEvent2_col, 
    TSTime2_col, 
    TSEvent3_col, 
    TSTime3_col, 
    TSEvent4_col, 
    TSTime4_col, 
    TSEvent5_col, 
    TSTime5_col, 
    TSEvent6_col, 
    TSTime6_col, 
    TSEvent7_col, 
    TSTime7_col, 
    TSEvent8_col, 
    TSTime8_col, 
    TSMaxColumn
};
const char *TSDisplayTitles[] = {
    "WFTRef",
    "Alias", 
    "Waveform_Cell", 
    "Period", 
    "SyncClockPeriod", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
    "Event", 
    "Time", 
};
enum timesetDisplay_rows
{
    drive_row,
    compare_row,
    row_max
};

void GDT_ChannelPE::SetTiming(const EVD_GDTPinIdArray& pins)
{
    int rows = 0;    // find out how many rows the display has
    int columns = 0; // find out how many columns it has

    EVO_MSD *LocMsd = EV_CURTP->GetActiveMSD ();   // valid only for FX1 and later
    EVO_PSeq *LocSeq = EV_CURTP->GetActivePSeq ();
    EVO_PatSetup *LocPatSetup = EV_CURTP->GetActivePatSetup ();

    if (!LocPatSetup)  // eventually we will add cases for MSD and VLSI modes
        return;

    EVD_GDTProperty *propx = get_property ("timingDisplay");
    if (!propx)
        return;

    // 
    // Iterate over GDT pins
    int numPins = pins.get_num();
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (!pinx) continue;

        EV_Pgid pinId = pinx->get_pgid();
        int site = pinx->get_site();

        rows = propx->num_property_table_rows(pinIndex);
        columns = propx->num_property_table_cols(pinIndex);
        //
        // Iterate over the rows in the 2d display
        for (int rowIndex = 1; rowIndex < rows; rowIndex++)
        {
            // each timeset is 2 rows, some data exist only on the first row of the two
            int home_row = rowIndex - ((rowIndex-1) % 2); // 0 is the title row, 1&2 map to 1, 3&4 map to 3, etc

            ev_multi_float times[column_max]; // variables for passing floating point params to patsetup
            bool valueChanged = false;        // flag for whether there were any user modified values
            bool periodValueChanged = false;
            //
            // Iterate over the columns in the display
            for (int colIndex = 0; colIndex < columns; colIndex++)
            {
                times[colIndex] = TR_NO_FLOAT; // initialize params
                //
                // check cell for new user values
                GdtTableCell *cell = propx->get_property_tablecell(pinIndex, rowIndex, colIndex);
                if (cell && !cell->GetApplied())
                    continue;

                //
                // these are the only legal values for users to modify
                switch (colIndex)
                {
                case T0_col:
                case C0_col:
                case On_col:
                case Off_col:
                case Precede_col:
                case Data_col:
                case Return_col:
                    {
                        ExprType etype("s");
                        double value;
                        EV_String timeStr = propx->get_property_tablestr (pinIndex, rowIndex, (int)colIndex);
                        // use InstantExpr to convert string to double.
                        if (timeStr.length() > 0) {
                            InstantExpr((const char *)timeStr, ExprType("s"), value);
                            if (value != TR_NO_FLOAT) {
                                times[colIndex][site] = value; 
                                if (colIndex == T0_col || colIndex == C0_col)
                                    periodValueChanged = true; 
                                else
                                    valueChanged = true;
                            }
                        }
                        break;
                    }
                };
            }
            // 
            // User has modified a value, pass it to the patsetup object
            if (valueChanged || periodValueChanged)
            {
                // get the timeset name out of the property
                EV_String tsetName = propx->get_property_tablestr (pinIndex, home_row, (int)Timeset_col);
                if (!tsetName.hasString())
                    continue;

                // this value live in a different column depending on whether it's drive or compare
//                 if (valueChanged) {
//                     EV_TS_Component format_type = ((rowIndex-1) % 2) ? EV_TS_CMP : EV_TS_DRV; // first row is drive, second is compare
//                     ev_multi_float onOff = (format_type == EV_TS_DRV) ? times[On_col] : times[Off_col];
//                     LocPatSetup->UpdateTimingException (pinId, format_type, (const char *)tsetName,
//                                                         onOff, times[Precede_col], times[Data_col], times[Return_col]);
//                 }
//                 if (periodValueChanged) {
//                     LocPatSetup->UpdatePeriodException ((const char *)tsetName, times[T0_col], times[C0_col]);
//                 }
            }
        }
    }
}

void GDT_ChannelPE::GetTiming(const EVD_GDTPinIdArray& pins)
{
    int numPins = pins.get_num();

    EVO_MSD *LocMsd = EV_CURTP->GetActiveMSD ();   // valid only for FX1 and later
    EVO_PSeq *LocSeq = EV_CURTP->GetActivePSeq ();
    EVO_PatSetup *LocPatSetup = EV_CURTP->GetActivePatSetup ();

    EVD_GDTProperty *propx = get_property ("timingDisplay");
    if (!propx)
        return;

    //
    // Clear contents of table
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        int rows = propx->num_property_table_rows(pinIndex);
        int columns = propx->num_property_table_cols(pinIndex);
	for (int row_idx = 0; row_idx < rows; row_idx++)
	   for (int col_idx = 0; col_idx < columns; col_idx++)
	      propx->change_property_tableall (pinIndex, "", 0, row_idx,  col_idx);
    }
	if (LocMsd)
    {
	    propx->change_property_tableall (0, "Timeset display not available in MSD mode.", 0, 0, Timeset_col);
	    return;
    }
    if (LocSeq)
    {
	    GetTimingFromPatSeq(pins, LocSeq);
		return;
    }
    if (LocPatSetup) 
    {
	    GetTimingFromPatSetup(pins, LocPatSetup);
	    return;
    }
	propx->change_property_tableall (0, "Timeset display requires a current test context.", 0, 0, Timeset_col);
}

void GDT_ChannelPE::GetTimingFromPatSetup(const EVD_GDTPinIdArray& pins, const EVO_PatSetup *patSetup)
{
    int numPins = pins.get_num();

    EVD_GDTProperty *propx = get_property ("timingDisplay");
    if (!propx)
        return;

    if(!patSetup)
        return;

    //
    // iterate over GDT pins
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {	      
        // set up the column titles in row 0
        for (int columnIndex = 0; columnIndex < column_max; columnIndex++)
            propx->change_property_tableall (pinIndex, columnTitles[columnIndex], GDT_TCELL_HEADER, 0, columnIndex);

        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        if (!pinx) continue;

        EV_Pgid pinId = pinx->get_pgid();
        int site = pinx->get_site();

        const char *pinName = pinId.GetName();
        if (!pinName) continue;
        //
        // iterate over timesets in the current patsetup object
        int num_timesets = patSetup->GetNumTimeSets();
        propx->property_table_presize (pinIndex, num_timesets * 2 + 1, (int)column_max);

        for (int timesetIndex = 0; timesetIndex < num_timesets; timesetIndex++)
        {
            int rowIndex = timesetIndex * 2 + 1; // each timeset takes 2 rows and row 0 is the column headers
            ev_multi_float drv_times[column_max];// return variables for the columns that use floating point
            ev_multi_float cmp_times[column_max];
            ev_multi_double T0 = TR_NO_FLOAT;
            ev_multi_double C0 = TR_NO_FLOAT;
            ev_multi_double return_error;
            EV_String formatDrv, formatCmp;      // format return variables

            //
            // get the name of the timeset
            EV_String tsetName = "";//patSetup->GetTimeSetCellString (EV_TS_USER_NAME, timesetIndex);
            if (!tsetName.hasString()) continue;
            //
            // initialize return variable values
            for (int columnIndex = 0; columnIndex < column_max; columnIndex++)
            {
                drv_times[columnIndex] = TR_NO_FLOAT;
                cmp_times[columnIndex] = TR_NO_FLOAT;
            }
            formatDrv = "";
            formatCmp = "";
            //
            // get data on this timeset from the PatSetup object
//             patSetup->GetPinTiming (pinId, EV_TS_DRV, (const char *)tsetName, &(drv_times[On_col]), &(drv_times[Precede_col]),
//                                        &(drv_times[Data_col]), &(drv_times[Return_col]));
//             patSetup->GetPinTiming (pinId, EV_TS_CMP, (const char *)tsetName, &(cmp_times[Off_col]), &(cmp_times[Precede_col]),
//                                        &(cmp_times[Data_col]), &(cmp_times[Return_col]));
//             patSetup->GetPinFormat (pinId, EV_TS_DRV, (const char *)tsetName, &formatDrv);
//             patSetup->GetPinFormat (pinId, EV_TS_CMP, (const char *)tsetName, &formatCmp);
//             patSetup->GetPeriodTiming ((const char *)tsetName, EV_PS_PERIOD_T0, pinId, T0, return_error);
//             patSetup->GetPeriodTiming ((const char *)tsetName, EV_PS_PERIOD_C0, pinId, C0, return_error);
            drv_times[T0_col] = T0;
            drv_times[C0_col] = C0;
            // 
            // get the data from the return values and format it into strings that get passed into
            // the GDT 2d property
            for (int columnIndex = 0; columnIndex < column_max; columnIndex++)
            {
                bool non_editable_drv = true;
                bool non_editable_cmp = true;
                char drv_buffer[128];
                char cmp_buffer[128];
                Expr expression;

                switch (columnIndex)
                {
                case T0_col:       
                case C0_col:
                    if (drv_times[columnIndex][site] == TR_NO_FLOAT)
                         strcpy (drv_buffer, "");
                     else
                     {
                         non_editable_drv = false;
                         // Hack: Period can be programmed in frequency or time but the PatSetup object doesn't
                         // tell us which it is. It just returns the number. So, if value is > 1 assume
                         // that it represents frequency and < 1 assume that it represents time.
                        if (drv_times[columnIndex][site] < 1.0) {
                            // floating point value represents time
                            sprintf (drv_buffer, "%.3fnS", drv_times[columnIndex][site]*1e9);
                            expression.Change (drv_buffer);
                            strncpy (drv_buffer, expression.GetValue(ENGINEERING), 128);
                        }
                        else {
                            // floating point value represents frequency
                            sprintf (drv_buffer, "%.3fHz", drv_times[columnIndex][site]);
                            expression.Change (drv_buffer);
                            strncpy (drv_buffer, expression.GetValue(ENGINEERING), 128);
                        }
                    }
                     break;

                case On_col:
                case Off_col:
                case Precede_col:
                case Data_col:
                case Return_col:
                    if (drv_times[columnIndex][site] == TR_NO_FLOAT)
                        strcpy (drv_buffer, "");
                    else
                    {
                        sprintf (drv_buffer, "%.3fnS", drv_times[columnIndex][site]*1e9);
                        expression.Change (drv_buffer);
                        strncpy (drv_buffer, expression.GetValue(ENGINEERING), 128);
                        non_editable_drv = false;
                    }
                    if (cmp_times[columnIndex][site] == TR_NO_FLOAT)
                        strcpy (cmp_buffer, "");
                    else
                    {
                        sprintf (cmp_buffer, "%.3fnS", cmp_times[columnIndex][site]*1e9);
                        expression.Change (cmp_buffer);
                        strncpy (cmp_buffer, expression.GetValue(ENGINEERING), 128);
                        non_editable_cmp = false;
                    }
                    break;
                case Timeset_col:  
                    sprintf (drv_buffer, "%s", EV_NS(tsetName.getSafeString()));
                    strcpy (cmp_buffer, "");
                    break;
                case Pin_col:      
                    sprintf (drv_buffer, "%s", EV_NS(pinId.GetName())); 
                    strcpy (cmp_buffer, "");
                    break;
                case Site_col:     
                    sprintf (drv_buffer, "%d", site); 
                    strcpy (cmp_buffer, "");
                    break;
                case Format_col:   
                    sprintf (drv_buffer, "DRV");
                    sprintf (cmp_buffer, "CMP");
                    break;
                case Format2_col:  
                    sprintf (drv_buffer, "%s", EV_NS(formatDrv.getSafeString()));
                    sprintf (cmp_buffer, "%s", EV_NS(formatCmp.getSafeString()));;
                    break;
                }
                int attribute_drv = (non_editable_drv) ? GDT_TCELL_READONLY : 0;
                int attribute_cmp = (non_editable_cmp) ? GDT_TCELL_READONLY : 0;
                propx->change_property_tableall(pinIndex, drv_buffer, attribute_drv, rowIndex, columnIndex); 
                propx->change_property_tableall (pinIndex, cmp_buffer, attribute_cmp, rowIndex+1, columnIndex);
            }
        }
    }
}

void GDT_ChannelPE::GetTimingFromPatSeq(const EVD_GDTPinIdArray& pins, const EVO_PSeq *patSeq)
{
        UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
//     int numPins = pins.get_num();

//     EVD_GDTProperty *propx = get_property ("timingDisplay");
//     if (!propx)
//         return;

//     if(!patSeq)
//         return;

//     // iterate over GDT pins
//     EV_GDTTimingInfoArray timingInfoArray;
//     for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
//     {	      
//         // set up the column titles in row 0
//         for (int columnIndex = 0; columnIndex < TSMaxColumn; columnIndex++)
//             propx->change_property_tableall (pinIndex, TSDisplayTitles[columnIndex], GDT_TCELL_HEADER, 0, columnIndex);

//         const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
//         if (!pinx) continue;

//         EV_Pgid pinId = pinx->get_pgid();
//         int site = pinx->get_site();

//         const char *pinName = pinId.GetName();
//         if (!pinName) continue;

//         timingInfoArray.Zap();
//         patSeq->GetGDTTimingInfoArray(pinId, site, timingInfoArray);
//         //timingInfoArray.DebugDump();

//         for(int row = 1; row <= timingInfoArray.GetSize(); row++)
//         {
//             EV_GDTTimingInfoOneRow &ti = timingInfoArray[row-1];
//             if(!ti.Valid()) break;

//             propx->change_property_tableall (pinIndex, EV_NS(ti.GetAlias()), GDT_TCELL_READONLY, row, TSAlias_col);
//             propx->change_property_tableall (pinIndex, EV_NS(EV_WFTNameId (ti.GetWFTNameId()).GetName()), GDT_TCELL_READONLY, row, TSWftn_col);
//             propx->change_property_tableall (pinIndex, ti.GetWFCell()->GetFullName()  , GDT_TCELL_READONLY, row, TSWfc_col);
//             char buffer[128];
//             double period = ti.GetPeriod();
//             if(period != TR_NO_FLOAT)
//                  sprintf(buffer, "%ss",feng(period,4));
//             else
//                 buffer[0]='\0';
//             propx->change_property_tableall (pinIndex, buffer, GDT_TCELL_READONLY, row, TSPeriod_col);
//             period = ti.GetSyncClockPeriod();
//             if(period != TR_NO_FLOAT)
//                 sprintf(buffer, "%ss",feng(period,4));
//             else
//                 buffer[0]='\0';
//             propx->change_property_tableall (pinIndex, buffer, GDT_TCELL_READONLY, row, TSSyncPeriod_col);
//             for(int col = TSEvent1_col, idx = 0; col < TSMaxColumn; col++, idx++)
//             {
//                 EV_GDTEventTimePair *etp = ti.GetEventTimePair(idx);
//                 if(etp == NULL) continue;
//                 double time = etp->GetTime();
//                 propx->change_property_tableall (pinIndex, (time != TR_NO_FLOAT)? EV_NS(EVW_StateName(etp->GetEvent())):"", GDT_TCELL_READONLY, row, col++);
//                 if(time != TR_NO_FLOAT)
//                     sprintf(buffer, "%ss",feng(time,4));
//                 else
//                     buffer[0]='\0';
//                 propx->change_property_tableall (pinIndex, buffer, GDT_TCELL_READONLY, row, col);
//             }
//         }
//     }
}

//FXTMU

void GDT_ChannelPE::initializeFXTMU_GDT (int ii)
{
 //                                         Name of Property, d        ata type,                unitstr ed,          tooltip,    
  insert_property ( ii++,  new EVD_GDTProperty ("MeasureFunction",        GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartDigitalPathSelCmp", GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StopDigitalPathSelCmp",  GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartDirectPathSelCmp",  GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));   
  insert_property ( ii++,  new EVD_GDTProperty ("StopDirectPathSelCmp",   GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("TMUMuxMode",             GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("prescalerValue",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("digitizeAbsRel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));

  insert_property ( ii++,  new EVD_GDTProperty ("trSlopeSel",             GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++,  new EVD_GDTProperty ("StartSlopeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopSlopeSel",           GDT_PROPERTY_TYPE_ENUM,  NULL, 1,   NULL  ));

//Filter range settings
  insert_property ( ii++, new EVD_GDTProperty ("TrigFilterSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartFilterSel",        GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopFilterSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigRangeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartRangeSel",         GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopRangeSel",          GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigDirectPathSel",     GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartDirectPathSel",    GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopDirectPathSel",     GDT_PROPERTY_TYPE_ENUM,  NULL, 1,  NULL  ));


  insert_property ( ii++, new EVD_GDTProperty ("StartVHyst",             GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VStart",                 GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopVHyst",              GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VStop",                  GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TrigVHyst",              GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("VTrig",                  GDT_PROPERTY_TYPE_STRING,   "V", 1,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("MyDigitalStartPin",     GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDirectStartPin",      GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDigitalStopPin",      GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDirectStopPin",       GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  	));
  insert_property ( ii++, new EVD_GDTProperty ("MyDigitalTrigPin",      GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("MyDirectTrigPin",       GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));

  insert_property ( ii++, new EVD_GDTProperty ("numSamples",            GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numEvents",             GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));


  //set relays as not editable... the driver will set these according to the type of pin connected
  insert_property ( ii++, new EVD_GDTProperty ("StartDigitalSel",      GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StartDirectSel",       GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopDigitalSel",       GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("StopDirectSel",        GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TriggerPathSelDigital",GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("TriggerPathSelDirect", GDT_PROPERTY_TYPE_BOOLEAN,   " ", 0,  NULL  ));
  


  insert_property ( ii++, new EVD_GDTProperty ("MeasureResult",       GDT_PROPERTY_TYPE_STRING,   " ", 0,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numEventSkip",        GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("numTimeDelay",        GDT_PROPERTY_TYPE_STRING,   " ", 1,  NULL  ));
  insert_property ( ii++, new EVD_GDTProperty ("ArmMode",             GDT_PROPERTY_TYPE_ENUM,     " ", 1,  NULL  ));

  EVD_GDTProperty *epropx = get_property ("MeasureFunction" );
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
      epropx->change_enum_int ( 1, GDT_MEASURE_FREQUENCY, 	1 ); 
      epropx->change_enum_int ( 2, GDT_MEASURE_PERIOD, 		2 );
      epropx->change_enum_int ( 3, GDT_MEASURE_PULSEWIDTH, 	3 ); 
	  epropx->change_enum_int ( 4, GDT_MEASURE_DELAY, 		4 );
      epropx->change_enum_int ( 5, GDT_MEASURE_RISETIME, 	5 );
      epropx->change_enum_int ( 6, GDT_MEASURE_FALLTIME, 	6 );
      epropx->change_enum_int ( 7, GDT_MEASURE_DIGITIZE, 	7 );
      epropx->change_enum_int ( 8, GDT_MEASURE_DUTYCYCLE, 	8 ); 
  }
  
  epropx = get_property ("ArmMode" );
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
      epropx->change_enum_int ( 1, GDT_ARM_IMMEDIATELY, 	1 ); 
      epropx->change_enum_int ( 2, GDT_ARM_ON_START, 	    2 );
      epropx->change_enum_int ( 3, GDT_ARM_ON_STOP, 	    3 ); 
	  epropx->change_enum_int ( 4, GDT_ON_DIRECT_TRIGGER, 	4 );
      epropx->change_enum_int ( 5, GDT_ON_DIGITAL_CHANNEL, 	5 );
      epropx->change_enum_int ( 6, GDT_ON_PATTERN_TRIGGER, 	6 );
  }
  
  epropx = get_property ("StartDigitalPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 );
  }

  epropx = get_property ("StopDigitalPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 );
  }
  epropx = get_property ("StartDirectPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 );
  }

  epropx = get_property ("StopDirectPathSelCmp");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_CMP_HIGH, 1 );
	  epropx->change_enum_int ( 2, GDT_CMP_LOW, 2 ); 
  }

  epropx = get_property ("TMUMuxMode");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_FALSE, 0 );
	  epropx->change_enum_int ( 1, GDT_TRUE, 1 ); 
  }

  epropx = get_property ("prescalerValue");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_PRESCALER_ONE, 0 );
	  epropx->change_enum_int ( 1, GDT_PRESCALER_TWO, 1 ); 
	  epropx->change_enum_int ( 2, GDT_PRESCALER_FOUR, 2 );
	  epropx->change_enum_int ( 3, GDT_PRESCALER_EIGHT, 3 );
	  epropx->change_enum_int ( 4, GDT_PRESCALER_SIXTEEN, 4 );
  }

  epropx = get_property ("digitizeAbsRel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RELATIVE, 1 );
	  epropx->change_enum_int ( 2, GDT_ABSOLUTE, 2 ); 
  }

  epropx = get_property ("trSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE, 1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 );  
  }

  epropx = get_property ("StartSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE, 1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 ); 
  }

  epropx = get_property ("StopSlopeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_RISING_EDGE, 1 );
	  epropx->change_enum_int ( 2, GDT_FALLING_EDGE, 2 ); 
  }

  epropx = get_property ("TrigFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

//filter range path

  epropx = get_property ("StartFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }

  epropx = get_property ("StopFilterSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_FILTER_100KHZ, 1 );
	  epropx->change_enum_int ( 2, GDT_FILTER_1MHZ  , 2 );
	  epropx->change_enum_int ( 3, GDT_FILTER_10MHZ , 3 );
  }


  epropx = get_property ("TrigRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("StartRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("StopRangeSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_25V_BUFFERED_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_100V_BUFFERED_PATH, 2 ); 
  }

  epropx = get_property ("TrigDirectPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }

  epropx = get_property ("StartDirectPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }

  epropx = get_property ("StopDirectPathSel");
  if (epropx) 
  {
	  epropx->change_enum_int ( 0, GDT_BYPASS, 0 );
	  epropx->change_enum_int ( 1, GDT_DIRECT_PATH, 1 );
	  epropx->change_enum_int ( 2, GDT_INDIRECT_PATH, 2 ); 
	  epropx->change_enum_int ( 3, GDT_BUFFERED_PATH, 3 );
  }
   
}//initialize fxtmu


//***************************GDT FX1TMU wrapper functions********************//



void GDT_ChannelPE::GetMasterArrays(int start_pin_arr[MAX_NUM_TMUS],int stop_pin_arr[MAX_NUM_TMUS], int trig_pin_arr[MAX_NUM_TMUS], bool master_pin_arr[MAX_NUM_TMUS])
{
	FXInstrumentShadow& shadow = fx_inst_shadow();

	shadow.System().GetTMUMasterPinArrayTrig(trig_pin_arr);
	shadow.System().GetTMUMasterPinArray(start_pin_arr);
	shadow.System().GetTMUMasterPinArrayStop(stop_pin_arr);
	shadow.System().GetTMUMasterArray(master_pin_arr);
}



 #define MAX_NUM_DIG_PINS 2048
///displays connected pins on GDT panel
void GDT_ChannelPE::GetConnectedTMUPins(const EVD_GDTPinIdArray &pins )
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propxdig = NULL;
	EVD_GDTProperty *propxdir = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
	pinx = pins.get_pin(pinIndex);
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num;
  
    if(pinx)
    {
	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

		SetProperty_Boolean(pinIndex, "StartDigitalSel", 0);
		SetProperty_Boolean(pinIndex, "StartDirectSel", 0);        
 		SetProperty_Boolean(pinIndex, "StopDigitalSel", 0);
		SetProperty_Boolean(pinIndex, "StopDirectSel", 0);       
		SetProperty_Boolean(pinIndex, "TriggerPathSelDigital", 0);
		SetProperty_Boolean(pinIndex, "TriggerPathSelDirect", 0);
		//SetProperty_Boolean(pinIndex, "ConnectFXTMU", 0);        
        SetProperty_String(pinIndex, "MyDigitalStartPin", "" );
        SetProperty_String(pinIndex, "MyDirectStartPin", "" );
        SetProperty_String(pinIndex, "MyDigitalStopPin", "" );
        SetProperty_String(pinIndex, "MyDirectStopPin", "" );
        SetProperty_String(pinIndex, "MyDigitalTrigPin", "" );
        SetProperty_String(pinIndex, "MyDirectTrigPin", "" );
    
    
		for(master_num = 0; master_num < 4; master_num ++)
		{
			int tmu_chan;
			int resoure_num;
			tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
			resoure_num = pinx->get_resource();
			char pinString[20];
			//pgid pinx->get_pgid();

			//setting the relays to digital or direct pins
			if(master_pin_arr[master_num] && ((start_pin_arr[master_num] == resoure_num ||stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num)) )
			{	
			   if(start_pin_arr[master_num] < 2048)
			   {
				   if(start_pin_arr[master_num] > -1) 
                   {
                       //connect digital path
                       SetProperty_Interger(pinIndex, "MyDigitalStartPin", start_pin_arr[master_num] );
                       SetProperty_Boolean(pinIndex, "StartDigitalSel", 1);
                       //SetProperty_Boolean(pinIndex, "ConnectFXTMU", 1);     
                   }
				   else SetProperty_String(pinIndex, "MyDigitalStartPin", "" );
                   
 				   //disconnect direct path   
				   SetProperty_Boolean(pinIndex, "StartDirectSel", 0);

			   }
			   else
			   {
				   convertAFEChanToString(start_pin_arr[master_num],pinString );
				   SetProperty_String(pinIndex, "MyDirectStartPin", pinString );
				   //disconnect digital path
				   SetProperty_Boolean(pinIndex, "StartDigitalSel", 0);
 				   //connect direct path  
				   SetProperty_Boolean(pinIndex, "StartDirectSel", 1);				   
			   }
	
			   if(stop_pin_arr[master_num] < 2048)
			   {
				   if(stop_pin_arr[master_num] > -1) 
                   {
                       //connect digital path
                       SetProperty_Interger(pinIndex, "MyDigitalStopPin", stop_pin_arr[master_num] );
                       SetProperty_Boolean(pinIndex, "StopDigitalSel", 1);
                       //SetProperty_Boolean(pinIndex, "ConnectFXTMU", 1);     
                   }
				   else SetProperty_String(pinIndex, "MyDigitalStopPin", "" );				   
 				   //disconnect direct path   
				   SetProperty_Boolean(pinIndex, "StopDirectSel", 0);	
			   }
			   else
			   {
				   convertAFEChanToString(stop_pin_arr[master_num], pinString );
				   SetProperty_String(pinIndex, "MyDirectStopPin", pinString );
				   //disconnect digital path
				   SetProperty_Boolean(pinIndex, "StopDigitalSel", 0);
 				   //connect direct path   
				   SetProperty_Boolean(pinIndex, "StopDirectSel", 1);   
			   }

			   if(trig_pin_arr[master_num] < 2048)
			   {
				   if(trig_pin_arr[master_num] > -1) 
                   {
                       //connect digital path
                       SetProperty_Interger(pinIndex, "MyDigitalTrigPin", trig_pin_arr[master_num] );
                       SetProperty_Boolean(pinIndex, "TriggerPathSelDigital", 1);
                       //SetProperty_Boolean(pinIndex, "ConnectFXTMU", 1);     
                   }				   
				   else SetProperty_String(pinIndex, "MyDigitalTrigPin", "" );
 				   //disconnect direct path   
				   SetProperty_Boolean(pinIndex, "TriggerPathSelDirect", 0);
			   }
			   else
			   {
				   convertAFEChanToString(trig_pin_arr[master_num],pinString ); 
				   SetProperty_String(pinIndex, "MyDirectTrigPin", pinString );
				   //disconnect digital path
				   SetProperty_Boolean(pinIndex, "TriggerPathSelDigital", 0);
				   //dconnect direct path   
				   SetProperty_Boolean(pinIndex, "TriggerPathSelDirect", 1);			   
			   } //else
			   //if analog pin				   
			}//if(master_pin_arr[master_num] .....
		}//for(master_num = 0;
    }//if pinx
	}///for (int pinIndex = 0
}//void GDT_FX1TMU::GetConnectedTMUPins


void GDT_ChannelPE::TMUSetLevels(const EVD_GDTPinIdArray &pins) 
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (int pin = 0; pin < numPins; pin++ )
	{
	// iterate thru pin-property data 
	    double StartVHyst =  get_property("StartVHyst")-> has_new_values(pin) ? GetProperty_Float(pin, "StartVHyst",  U_V) : TR_NO_FLOAT; 
	    double VStart     =  get_property("VStart")    -> has_new_values(pin) ? GetProperty_Float(pin, "VStart"    ,  U_V) : TR_NO_FLOAT;
	    double StopVHyst  =  get_property("StopVHyst") -> has_new_values(pin) ? GetProperty_Float(pin, "StopVHyst" ,  U_V) : TR_NO_FLOAT; 
	    double VStop      =  get_property("VStop")     -> has_new_values(pin) ? GetProperty_Float(pin, "VStop"     ,  U_V) : TR_NO_FLOAT;
	    double TrigVHyst  =  get_property("TrigVHyst") -> has_new_values(pin) ? GetProperty_Float(pin, "TrigVHyst" ,  U_V) : TR_NO_FLOAT; 
	    double VTrig      =  get_property("VTrig")     -> has_new_values(pin) ? GetProperty_Float(pin, "VTrig    " ,  U_V) : TR_NO_FLOAT;

	    pinx = pins.get_pin(pin);

		if (pinx) 
		{
			int tmu_chan;
			int resoure_num;
			tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
			resoure_num = pinx->get_resource();

			for(master_num = 0; master_num < 4; master_num ++)
			{
				if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{ // the pin was used in a measurement we need to set that tmu up with the corresponding changes

					if(EVm_IsTMUSignal(start_pin_arr[master_num]))
					{
						//int startChanIdx;
						//GetTMUChan(start_pin_arr[master_num], &startChanIdx);
						if( get_property("StartVHyst")-> has_new_values(pin))
							shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).SetVohHyst(StartVHyst);
						if(get_property("VStart")    -> has_new_values(pin))
							shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).SetVoh(VStart);
						if( get_property("StartVHyst")-> has_new_values(pin) ||get_property("VStart") -> has_new_values(pin) )
							EVm_ApplyTMUSignalLevels(TCH(start_pin_arr[master_num]));
					}

					if(EVm_IsTMUSignal(stop_pin_arr[master_num]))
					{
						//int stopChanIdx;
						//GetTMUChan(stop_pin_arr[master_num], &stopChanIdx);
						if(get_property("StopVHyst") -> has_new_values(pin))
							shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).SetVolHyst(StopVHyst);
						if(get_property("VStop")     -> has_new_values(pin))
							shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).SetVol(VStop);
						if(get_property("StopVHyst") -> has_new_values(pin) ||get_property("VStop") -> has_new_values(pin) )
							EVm_ApplyTMUSignalLevels(TCH(stop_pin_arr[master_num]));
					}
			
					if(EVm_IsTMUSignal(trig_pin_arr[master_num]))
					{
						//int trigChanIdx;
						//GetTMUChan(trig_pin_arr[master_num], &trigChanIdx);
						if(get_property("TrigVHyst") -> has_new_values(pin))
							shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetVTrigHyst(TrigVHyst);
						if(get_property("VTrig")     -> has_new_values(pin))
							shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetVTrig(VTrig);
						if(get_property("TrigVHyst") -> has_new_values(pin) || get_property("VTrig") -> has_new_values(pin))
							EVm_ApplyTMUTriggerLevels(TCH(trig_pin_arr[master_num]));
					}
				}//if(master_pin_arr[master_num] &&
			}//for(master_num = 0; master_num < 4; master_num ++)	
		}//if (pinx)
	}//pinidx loop
}

//This function takes the new level settings from GDT and updates the driver 
void GDT_ChannelPE::TMUGetLevels(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ ){
		pinx = pins.get_pin(pinIndex);

		if(pinx)
		{
			int chanIndex = pinx->get_resource() - FXTMU1_A + 1;
			int resoure_num = pinx->get_resource();

			for(master_num = 0; master_num < 4; master_num ++)
			{
				if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{			
					if(EVm_IsTMUTrigger(trig_pin_arr[master_num]))
					{
						double          VTrig 		= shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).GetVTrig();
						double  	    TrigVHyst 	= shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).GetVTrigHyst();
						SetProperty_Float(pinIndex, "TrigVHyst", TrigVHyst, U_V); 
						SetProperty_Float(pinIndex, "VTrig", VTrig, U_V); 

					}///if is tmu trigger

					if(EVm_IsTMUSignal(start_pin_arr[master_num]))
					{
						double  		VStart 		= shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).GetVoh();
						double  		StartVHyst 	= shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).GetVohHyst();			
						SetProperty_Float(pinIndex, "StartVHyst", StartVHyst, U_V); 
						SetProperty_Float(pinIndex, "VStart", VStart, U_V); 
					}///if is tmu start


					if(EVm_IsTMUSignal(stop_pin_arr[master_num]))
					{
						double  		VStop 		= shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).GetVol();
						double  		StopVHyst 	= shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).GetVolHyst();
						SetProperty_Float(pinIndex, "StopVHyst", StopVHyst, U_V); 
						SetProperty_Float(pinIndex, "VStop", VStop, U_V); 
					}///if is tmu stop
				}//if masterpin
			}//for master
		}
	}
}

//applys news range and filter settings to the driver
void GDT_ChannelPE::TMUSetRangeAndFilter(const EVD_GDTPinIdArray &pins) 
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num, pin;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];

	//this function may need to change based on which connection is made:
	// start A stop A 
	// start A stop B
	// start B stop A
	// start B stop B

	for ( pin = 0; pin < numPins; pin++ )
	{
	// iterate thru pin-property data 
		pinx = pins.get_pin(pin);
		if (pinx == NULL) continue;
		int chanIndex = pinx->get_resource() - FXTMU1_A + 1;
		int resoure_num = pinx->get_resource();
		MSD_TMU_PATH trigRange, StartRange,StopRange;
		MSD_TMU_FILTER trigFilter = MSD_TMU_FILTER_NONE, StartFilter = MSD_TMU_FILTER_NONE, StopFilter = MSD_TMU_FILTER_NONE;

		GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

    	for(master_num = 0; master_num < 4; master_num ++)
    	{
    		if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
    		{

    			if(get_property("TrigFilterSel")-> has_new_values(pin))
    			{
    				const char* TrigFilterSel = get_property("TrigFilterSel")->get_property_enum(pin);
    				trigFilter = PropertyToFilter(TrigFilterSel);
    				shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetFilter(trigFilter);
    			}
    	
    			if(get_property("TrigRangeSel")-> has_new_values(pin) || get_property("TrigDirectPathSel")-> has_new_values(pin))
    			{
    				const char* TrigRangeSel = get_property("TrigRangeSel")->get_property_enum(pin);
    				const char* TrigDirectPathSel = get_property("TrigDirectPathSel")->get_property_enum(pin);
    				trigRange = PropertyToPath(TrigDirectPathSel, TrigRangeSel);
					shadow.Tmu(trig_pin_arr[master_num]- FXTMU1_A).SetConnectedPath(trigRange );
                    ConnectTMUPath((trig_pin_arr[master_num]- FXTMU1_A) , trigRange,trigFilter);
				}


    			if(get_property("StartFilterSel")-> has_new_values(pin))
    			{
    				const char* StartFilterSel = get_property("StartFilterSel")->get_property_enum(pin);
    				StartFilter = PropertyToFilter(StartFilterSel);
    				shadow.Tmu(start_pin_arr[master_num] - FXTMU1_A).SetFilter(StartFilter);
    			}
    	
    	
    			if(get_property("StartRangeSel")-> has_new_values(pin) || get_property("StartDirectPathSel")-> has_new_values(pin))
    			{
    				const char* StartRangeSel = get_property("StartRangeSel")->get_property_enum(pin);
    				const char* StartDirectPathSel = get_property("StartDirectPathSel")->get_property_enum(pin);
    				StartRange = PropertyToPath(StartDirectPathSel, StartRangeSel);	
					shadow.Tmu(start_pin_arr[master_num]- FXTMU1_A).SetConnectedPath(StartRange );
					ConnectTMUPath((start_pin_arr[master_num]- FXTMU1_A) , StartRange,StartFilter);
    			}

    			if(get_property("StopFilterSel")-> has_new_values(pin))
    			{
    				const char* StopFilterSel = get_property("StopFilterSel")->get_property_enum(pin);
    				StopFilter = PropertyToFilter(StopFilterSel);
    				shadow.Tmu(stop_pin_arr[master_num] - FXTMU1_A).SetFilter(StopFilter);
    			}
    	
    			if(get_property("StopRangeSel")-> has_new_values(pin) || get_property("StopDirectPathSel")-> has_new_values(pin))
    			{
    				const char* StopRangeSel = get_property("StopRangeSel")->get_property_enum(pin);
    				const char* StopDirectPathSel = get_property("StopDirectPathSel")->get_property_enum(pin);
    				StopRange = PropertyToPath(StopDirectPathSel, StopRangeSel);
					shadow.Tmu(stop_pin_arr[master_num]- FXTMU1_A).SetConnectedPath(StopRange );
					ConnectTMUPath((stop_pin_arr[master_num]- FXTMU1_A) , StopRange,StopFilter);
    			}
			}//if(master
			//EVm_ConnectTMUBufferedPath(const EV_Pgid& pgid, MSD_TMU_FILTER filterValue, float minVolt, float maxVolt

		}//for master_num
	
      }//pinx loop
}//set range and filter

//This function updates GDT with the driver values
void GDT_ChannelPE::TMUGetRangeAndFilter(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	EVD_GDTProperty *propx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int master_num;
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];	 

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if(pinx)
		{
			
            //initialize
            propx = get_property("TrigFilterSel");    
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StartFilterSel");   
            propx->change_property_enum(pinIndex, GDT_BYPASS    );     
            propx = get_property("StopFilterSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );      
            propx = get_property("TrigRangeSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StartRangeSel"); 
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StopRangeSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );              
            propx = get_property("TrigDirectPathSel"); 
            propx->change_property_enum(pinIndex, GDT_BYPASS    );     
            propx = get_property("StartDirectPathSel");  
            propx->change_property_enum(pinIndex, GDT_BYPASS    );       
            propx = get_property("StopDirectPathSel");               
             propx->change_property_enum(pinIndex, GDT_BYPASS    );           
            
            
            int chanIndex = pinx->get_resource() - FXTMU1_A + 1;
			int chan = pinx->get_resource();

			for(master_num = 0; master_num < 4; master_num ++)
			{
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();
				char pinString[20];
		
				if(master_pin_arr[master_num] && (start_pin_arr[master_num] == resoure_num || stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{
					propx = get_property("TrigFilterSel");
					if(EVm_IsTMUTrigger(trig_pin_arr[master_num]))
					{
						int trigChanIdx;
						GetTMUChan(trig_pin_arr[master_num], &trigChanIdx);
						switch (shadow.Tmu(trigChanIdx).GetFilter()) 
						{
						case MSD_TMU_FILTER_100KHZ:   propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ   );  break;
						case MSD_TMU_FILTER_1MHZ:     propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ     );  break;
						case MSD_TMU_FILTER_10MHZ:    propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ    );  break;
						default:                      propx->change_property_enum(pinIndex, GDT_BYPASS          );  break;
						}
		
						propx = get_property("TrigRangeSel");
						switch (shadow.Tmu(trigChanIdx).GetConnectedPath())
						{
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH     );  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH    );  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
					
	
						propx = get_property("TrigDirectPathSel");
						switch (shadow.Tmu(trigChanIdx).GetConnectedPath())
						{
						case MSD_TMU_DIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH   		);  break;
						case MSD_TMU_INDIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH   		);  break;
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH     	);  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						case MSD_TMU_BUFFERED_PATH:    		propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
					}//if(EVm_IsTMUTrigger(trig_pin_arr[])[master_num])

					if(EVm_IsTMUSignal(start_pin_arr[master_num]))
					{
						int startChanIdx;
						GetTMUChan(start_pin_arr[master_num], &startChanIdx);
						propx = get_property("StartFilterSel");
						switch (shadow.Tmu(startChanIdx).GetFilter()) 
						{
						case MSD_TMU_FILTER_100KHZ:   propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ   );  break;
						case MSD_TMU_FILTER_1MHZ:     propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ     );  break;
						case MSD_TMU_FILTER_10MHZ:    propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ    );  break;
						default:                      propx->change_property_enum(pinIndex, GDT_BYPASS          );  break;
						}
			
						propx = get_property("StartRangeSel");
						switch (shadow.Tmu(startChanIdx).GetConnectedPath())
						{
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH     );  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH    );  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
			
						propx = get_property("StartDirectPathSel");
						switch (shadow.Tmu(startChanIdx).GetConnectedPath())
						{
						case MSD_TMU_DIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH   		);  break;
						case MSD_TMU_INDIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH   		);  break;
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH     	);  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						case MSD_TMU_BUFFERED_PATH:    		propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS    			);  break;
						}
					}//if(EVm_IsTMUSignal(start_pin_arr[])[master_num]

					if(EVm_IsTMUSignal(stop_pin_arr[master_num]))
					{
						int stopChanIdx;
						GetTMUChan(stop_pin_arr[master_num], &stopChanIdx);
						propx = get_property("StopFilterSel");
						switch (shadow.Tmu(stopChanIdx).GetFilter()) 
						{
						case MSD_TMU_FILTER_100KHZ:   propx->change_property_enum(pinIndex, GDT_FILTER_100KHZ   );  break;
						case MSD_TMU_FILTER_1MHZ:     propx->change_property_enum(pinIndex, GDT_FILTER_1MHZ     );  break;
						case MSD_TMU_FILTER_10MHZ:    propx->change_property_enum(pinIndex, GDT_FILTER_10MHZ    );  break;
						default:                      propx->change_property_enum(pinIndex, GDT_BYPASS          );  break;
						}
			
						propx = get_property("StopRangeSel");
						switch (shadow.Tmu(stopChanIdx).GetConnectedPath()) 
						{
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_25V_BUFFERED_PATH     );  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_100V_BUFFERED_PATH    );  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS			    );  break;
						}
			
						propx = get_property("StopDirectPathSel");
						switch (shadow.Tmu(stopChanIdx).GetConnectedPath()) 
						{
						case MSD_TMU_DIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_DIRECT_PATH   		);  break;
						case MSD_TMU_INDIRECT_PATH:   		propx->change_property_enum(pinIndex, GDT_INDIRECT_PATH   		);  break;
						case MSD_TMU_BUFFERED_PATH_25V:     propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH     	);  break;
						case MSD_TMU_BUFFERED_PATH_100V:    propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						case MSD_TMU_BUFFERED_PATH:    		propx->change_property_enum(pinIndex, GDT_BUFFERED_PATH    		);  break;
						default:                      		propx->change_property_enum(pinIndex, GDT_BYPASS			    );  break;
						}
					}//if(EVm_IsTMUSignal(stop_pin_arr[])[master_num])
				}//if the pin is in the master array
				
			}//master loop
    }//if pinx
	}//for pinindex
}//GetRangeAndFilter

//This function takes the new measurement settings from the driver shadow and updates the GDT  
void GDT_ChannelPE::TMUGetMeasurementSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	EVD_GDTProperty *propx2 = NULL;    
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();

		 //		EVm_ReadPinState(pinx->get_pgid(), &drvState, &strobeState, &loadState, &isStatic);
	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
			MSD_TMU_MEASURE meas_type = shadow.System().GetTMUMeasureType();
			propx = get_property("MeasureFunction");
			switch (meas_type) 
			{
			case MSD_TMU_FREQUENCY_MEASURE:  propx->change_property_enum(pinIndex, GDT_MEASURE_FREQUENCY  );  break;
			case MSD_TMU_PERIOD_MEASURE:     propx->change_property_enum(pinIndex, GDT_MEASURE_PERIOD     );  break;
			case MSD_TMU_PULSEWIDTH_MEASURE: propx->change_property_enum(pinIndex, GDT_MEASURE_PULSEWIDTH );  break;
			case MSD_TMU_DELAY_MEASURE:      propx->change_property_enum(pinIndex, GDT_MEASURE_DELAY      );  break;
			case MSD_TMU_RISETIME_MEASURE:   propx->change_property_enum(pinIndex, GDT_MEASURE_RISETIME   );  break;
			case MSD_TMU_FALLTIME_MEASURE:   propx->change_property_enum(pinIndex, GDT_MEASURE_FALLTIME   );  break;
			case MSD_TMU_DIGITIZED_MEASURE:  propx->change_property_enum(pinIndex, GDT_MEASURE_DIGITIZE   );  break;
			case MSD_TMU_DUTYCYCLE_MEASURE:  propx->change_property_enum(pinIndex, GDT_MEASURE_DUTYCYCLE  );  break;
			default:                         propx->change_property_enum(pinIndex, GDT_BYPASS             );  break;
			}

            MSD_TMU_ARM arm_type = shadow.System().GetTMUArmMode();
			propx = get_property("ArmMode");
			switch (arm_type) 
			{
			case MSD_TMU_ARM_IMMEDIATELY:         propx->change_property_enum(pinIndex, GDT_ARM_IMMEDIATELY    );  break;
			case MSD_TMU_ARM_ON_START:            propx->change_property_enum(pinIndex, GDT_ARM_ON_START       );  break;
			case MSD_TMU_ARM_ON_STOP:             propx->change_property_enum(pinIndex, GDT_ARM_ON_STOP        );  break;
			case MSD_TMU_ARM_ON_DIRECT_TRIGGER:   propx->change_property_enum(pinIndex, GDT_ON_DIRECT_TRIGGER  );  break;
			case MSD_TMU_ARM_ON_DIGITAL_CHANNEL:  propx->change_property_enum(pinIndex, GDT_ON_DIGITAL_CHANNEL );  break;
			case MSD_TMU_ARM_ON_PATTERN_TRIGGER:  propx->change_property_enum(pinIndex, GDT_ON_PATTERN_TRIGGER );  break;
			default:                              propx->change_property_enum(pinIndex, GDT_BYPASS             );  break;
			}
			
			propx = get_property("TMUMuxMode");
			propx2 = get_property("prescalerValue");			
            switch(meas_type)
            {
            case MSD_TMU_FREQUENCY_MEASURE:
			case MSD_TMU_DUTYCYCLE_MEASURE: 
            case MSD_TMU_PERIOD_MEASURE:
			case MSD_TMU_DIGITIZED_MEASURE:                                   
                if(shadow.System().GetTMUMuxMode())            
			        propx->change_property_enum(pinIndex, GDT_TRUE  );		
			    else
			        propx->change_property_enum(pinIndex, GDT_FALSE  );
 			    switch (shadow.System().GetTMUPrescaler())
			    {
			    case 2  : propx2->change_property_enum(pinIndex, GDT_PRESCALER_TWO      );  break;
			    case 4  : propx2->change_property_enum(pinIndex, GDT_PRESCALER_FOUR     );  break;
			    case 8  : propx2->change_property_enum(pinIndex, GDT_PRESCALER_EIGHT    );  break;
			    case 16 : propx2->change_property_enum(pinIndex, GDT_PRESCALER_SIXTEEN  );  break;
			    default : propx2->change_property_enum(pinIndex, GDT_PRESCALER_ONE      );  break;
			    }               
                
            break;
            default:  
                    propx->change_property_enum(pinIndex, GDT_BYPASS  ); 
                    propx2->change_property_enum(pinIndex, GDT_PRESCALER_ONE );
             break;
            }

			propx = get_property("digitizeAbsRel");
			switch(shadow.System().GetTMUDigType())
			{
			case MSD_TMU_RELATIVE: 
				if(MSD_TMU_DIGITIZED_MEASURE == meas_type) propx->change_property_enum(pinIndex, GDT_RELATIVE  ); 
				else propx->change_property_enum(pinIndex, GDT_BYPASS); 
				break;
			case MSD_TMU_ABSOLUTE: 
				if(MSD_TMU_DIGITIZED_MEASURE == meas_type)  propx->change_property_enum(pinIndex, GDT_ABSOLUTE  );  
				else propx->change_property_enum(pinIndex, GDT_BYPASS);
				break;
 			default : propx->change_property_enum(pinIndex, GDT_BYPASS);  break;   			 
			}

			switch(meas_type)
			{
			case MSD_TMU_DIGITIZED_MEASURE: 
				SetProperty_Interger(pinIndex, "numEvents", shadow.System().GetTMUTEDEvents()); 
				SetProperty_Interger(pinIndex, "numSamples", 1);
				break;
 
			case MSD_TMU_DUTYCYCLE_MEASURE:
			case MSD_TMU_FREQUENCY_MEASURE:
			case MSD_TMU_PERIOD_MEASURE:
				SetProperty_Interger(pinIndex, "numEvents", shadow.System().GetTMUFrequencyPeriods());
				SetProperty_Interger(pinIndex, "numSamples", 1);
				break;
			default: 
				SetProperty_Interger(pinIndex, "numEvents",1);
				SetProperty_Interger(pinIndex, "numSamples", shadow.System().GetTMUSamples());//auto retrigger singleshot measurements only
				break;
			}//switch meas_type


			//unsigned GetTMUEventDelay()
			SetProperty_Interger(pinIndex, "numEventSkip", shadow.System().GetTMUEventDelay());
			SetProperty_Float   (pinIndex, "numTimeDelay", shadow.System().GetTMUTimeDelay());
        }//if pinx
	}//pinindex loop
}//GetMeasurementSetting


//This function takes the new measurement settings from the driver shadow and updates GDT
void GDT_ChannelPE::TMUSetMeasurementSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();

		 //		EVm_ReadPinState(pinx->get_pgid(), &drvState, &strobeState, &loadState, &isStatic);
	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{

			if(get_property("MeasureFunction")-> has_new_values(pinIndex))
			{
				const char* measFunc = get_property("MeasureFunction")->get_property_enum(pinIndex);
				shadow.System().SetTMUMeasureType(PropertyToMeasurementType(measFunc  ));
			}

			if(get_property("TMUMuxMode")-> has_new_values(pinIndex))
			{
				const char* muxVal = get_property("TMUMuxMode")->get_property_enum(pinIndex);
				shadow.System().SetTMUMuxMode(PropertyToBoolean(muxVal));
			}

			if(get_property("prescalerValue")-> has_new_values(pinIndex))
			{
				const char* prescaleVal = get_property("prescalerValue")->get_property_enum(pinIndex);
				shadow.System().SetTMUPrescaler(PropertyToPrescaleInt(prescaleVal  ));
			}

			if(get_property("digitizeAbsRel")-> has_new_values(pinIndex))
			{
				const char* digitizeRead = get_property("digitizeAbsRel")->get_property_enum(pinIndex);
				shadow.System().SetTMUDigType(PropertyToDigType(digitizeRead  ));
			}

			if(get_property("numEventSkip")-> has_new_values(pinIndex))
			{
				shadow.System().SetTMUEventDelay(GetProperty_Integer(pinIndex, "numEventSkip" ));
			}

			if(get_property("numTimeDelay")-> has_new_values(pinIndex))
			{
				shadow.System().SetTMUTimeDelay(GetProperty_Float(pinIndex, "numTimeDelay" ));
			}


			switch(shadow.System().GetTMUMeasureType())
			{
				case MSD_TMU_FREQUENCY_MEASURE:
				case MSD_TMU_PERIOD_MEASURE:
				case MSD_TMU_DUTYCYCLE_MEASURE:
					if(get_property("numEvents")-> has_new_values(pinIndex))
					{
						shadow.System().SetTMUFrequencyPeriods(GetProperty_Integer(pinIndex, "numEvents" ));
					}
				break;


				case  MSD_TMU_DIGITIZED_MEASURE:
					if(get_property("numEvents")-> has_new_values(pinIndex))
					{
						shadow.System().SetTMUTEDEvents(GetProperty_Integer(pinIndex, "numEvents" ));
					}
					break;
				case MSD_TMU_RISETIME_MEASURE:    
				case MSD_TMU_FALLTIME_MEASURE:
				case MSD_TMU_DELAY_MEASURE:
				case MSD_TMU_PULSEWIDTH_MEASURE:
					if(get_property("numSamples")-> has_new_values(pinIndex))
					{
						shadow.System().SetTMUSamples(GetProperty_Integer(pinIndex, "numSamples" ));
					}
					break;
			}//switch MeasureType()
			
            if(get_property("ArmMode")-> has_new_values(pinIndex))
			{
				const char* armMode = get_property("ArmMode")->get_property_enum(pinIndex);
				shadow.System().SetTMUArmMode(PropertyToArmMode(armMode ));
			}  
        }//if pinx
	}//pinindex loop
}//SetMeasurementSetting




//updaates the GDT panel with the driver comparater settings
void GDT_ChannelPE::TMUGetComparatorSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];	 
	int master_num;

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
                //initialize values
            propx = get_property("StartDigitalPathSelCmp");
            propx->change_property_enum(pinIndex, GDT_BYPASS    );
            propx = get_property("StopDigitalPathSelCmp");
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
            propx = get_property("StartDirectPathSelCmp");
            propx->change_property_enum(pinIndex, GDT_BYPASS    );        
            propx = get_property("StopDirectPathSelCmp"); 
            propx->change_property_enum(pinIndex, GDT_BYPASS    );    
  
			GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);


			for(master_num = 0; master_num < 4; master_num ++)
			{
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();
				char pinString[20];
		
				if( (stop_pin_arr[master_num] == resoure_num || start_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num))
				{			
					if(start_pin_arr[master_num] < 2048)
					{
						propx = get_property("StartDigitalPathSelCmp");
						switch (shadow.System().GetTMUStartCmp()) 
						{
						case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
						case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
						default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
						}

						propx = get_property("StartDirectPathSelCmp");
						propx->change_property_enum(pinIndex, GDT_BYPASS    );
					}//if(start_pin_arr[master_num] < 2048)
					else
					{
						propx = get_property("StartDirectPathSelCmp");
						switch (shadow.System().GetTMUStartCmp()) 
						{
						case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
						case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
						default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
						}

						propx = get_property("StartDigitalPathSelCmp");
						propx->change_property_enum(pinIndex, GDT_BYPASS    );
					}//else
				//stop pin
					if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
						if(stop_pin_arr[master_num] < 2048)
						{
							propx = get_property("StopDigitalPathSelCmp");
							switch (shadow.System().GetTMUStopCmp()) 
							{
							case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
							case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
							default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
							}
	
							propx = get_property("StopDirectPathSelCmp");
							propx->change_property_enum(pinIndex, GDT_BYPASS    );
						}// if(stop_pin_arr[master_num] < 2048)  		
						else
						{
							propx = get_property("StopDirectPathSelCmp");
							switch (shadow.System().GetTMUStopCmp()) 
							{
							case MSD_TMU_CMPHI_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_HIGH  );  break;
							case MSD_TMU_CMPLO_INPUT:  propx->change_property_enum(pinIndex, GDT_CMP_LOW   );  break;
							default:                   propx->change_property_enum(pinIndex, GDT_BYPASS    );  break;
							}//switch
	
							propx = get_property("StopDigitalPathSelCmp");
							propx->change_property_enum(pinIndex, GDT_BYPASS    );
						}//else
				}//if(master_pin_arr[master_num] && (start_pin_arr[master_num] ))
			}//for(master_num = 0; master_num < 4; master_num ++)
		}//if (pinx)
	}//for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//GetComparatorSetting



//This function takes the new cmp settings from GDT and updates the driver shadow
void GDT_ChannelPE::TMUSetComparatorSetting(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num;

	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{

			GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);


			for(master_num = 0; master_num < 4; master_num ++)
			{
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();
				char pinString[20];
				MSD_TMU_INPUT comparaterSel;

				if(master_pin_arr[master_num] && ((start_pin_arr[master_num] == resoure_num ||stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num)) )
				{			
					const char* StartDigitalPathSelCmp = get_property("StartDigitalPathSelCmp")->get_property_enum(pinIndex);
					const char* StartDirectPathSelCmp = get_property("StartDirectPathSelCmp")->get_property_enum(pinIndex);
					
					if(start_pin_arr[master_num] < 2048)
					{
						if(get_property("StartDigitalPathSelCmp")-> has_new_values(pinIndex))
						{
							comparaterSel = PropertyToCmp(StartDigitalPathSelCmp);
							shadow.System().SetTMUStartCmp(comparaterSel);
						}
					}
					else
					{
						if(get_property("StartDirectPathSelCmp")-> has_new_values(pinIndex))
						{
							comparaterSel = PropertyToCmp(StartDirectPathSelCmp);
							shadow.System().SetTMUStartCmp(comparaterSel);
						}//if get_property("StartDirectPathSelCmp")-> has_new_values(pinIndex))
					}//else

					if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
					{

						const char* StopDigitalPathSelCmp = get_property("StopDigitalPathSelCmp")->get_property_enum(pinIndex);
						const char* StopDirectPathSelCmp  = get_property("StopDirectPathSelCmp")->get_property_enum(pinIndex);
	
						if(stop_pin_arr[master_num] < 2048)
						{
							if(get_property("StopDigitalPathSelCmp")-> has_new_values(pinIndex))
							{
								comparaterSel = PropertyToCmp(StopDigitalPathSelCmp);
								shadow.System().SetTMUStopCmp(comparaterSel);
							}
						}
						else
						{
							if(get_property("StopDirectPathSelCmp")-> has_new_values(pinIndex))
							{
								comparaterSel = PropertyToCmp(StopDirectPathSelCmp);
								shadow.System().SetTMUStopCmp(comparaterSel);
							}//if get_property("StopDigitalPathSelCmp")-> has_new_values(pinIndex))
						}//else

					}//if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
				}//if(master_pin_arr[master_num
			}//for(master_num = 0; master_num < 4; master_num ++)
        } //if (pinx)
	}//for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//SetComparatorSetting


//This function gets the slope settings from the driver and updates GDT
void GDT_ChannelPE::TMUGetSlopeSetting(const EVD_GDTPinIdArray &pins)
{
    int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num,pinIndex,  resoure_num;

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
			resoure_num = pinx->get_resource();
			for(master_num = 0; master_num < 4; master_num ++)
			{

					propx = get_property("StartSlopeSel");
					switch (shadow.System().GetTMUStartEdge()) 
					{
					case MSD_TMU_RISING_EDGE:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
					case MSD_TMU_FALLING_EDGE:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
					default:                    propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
					}//switch

				    if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
				    {
					    propx = get_property("StopSlopeSel");
					    switch (shadow.System().GetTMUStopEdge()) 
					    {
					    case MSD_TMU_RISING_EDGE:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
					    case MSD_TMU_FALLING_EDGE:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
					    default: 					propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
					    }
					
				    }//if( MSD_TMU_DELAY_MEASURE ==   shadow.System().GetTMUMeasureType())
                    else
                    {
                        propx = get_property("StopSlopeSel");
                        propx->change_property_enum(pinIndex, GDT_BYPASS ); 
                    }
                    
					propx = get_property("trSlopeSel");
                    if( MSD_TMU_ARM_ON_DIRECT_TRIGGER ==  shadow.System().GetTMUArmMode() || MSD_TMU_ARM_ON_DIGITAL_CHANNEL ==  shadow.System().GetTMUArmMode())
                    {
                        switch (shadow.System().GetTMUArmEdge()) 
					    {
					    case MSD_TMU_RISING_EDGE:   propx->change_property_enum(pinIndex, GDT_RISING_EDGE  );  break;
					    case MSD_TMU_FALLING_EDGE:  propx->change_property_enum(pinIndex, GDT_FALLING_EDGE );  break;
					    default:                    propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;
					    }
                    }
                    else
                        propx->change_property_enum(pinIndex, GDT_BYPASS       );  break;

			}//for(master_num = 0; master_num < 4; master_num ++
		}//	if (pinx)
	}//	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//GetSlopeSetting


//This function takes the new slope settings from GDT and updates the driver shadow
//the actual slope doesnt get set until tmu start
void GDT_ChannelPE::TMUSetSlopeSetting(const EVD_GDTPinIdArray &pins)
{
    int numPins = pins.get_num();
	EVD_GDTProperty *propx = NULL;
	const EVD_GDTPinId *pinx = NULL;
	FXInstrumentShadow& shadow = fx_inst_shadow();
	int start_pin_arr[MAX_NUM_TMUS];
	int stop_pin_arr[MAX_NUM_TMUS];
	int trig_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr[MAX_NUM_TMUS];
	bool master_pin_arr_dir[MAX_NUM_TMUS];
	int master_num,pinIndex,  resoure_num;

	GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);

	for (pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{
		pinx = pins.get_pin(pinIndex);
		if (pinx)
		{
			resoure_num = pinx->get_resource();
			for(master_num = 0; master_num < 4; master_num ++)
			{
				if(  get_property("StartSlopeSel")-> has_new_values(pinIndex))
				{
					//check to see if its start pin 			
					 const char* startSlopeSetting = get_property("StartSlopeSel")->get_property_enum(pinIndex);
					 MSD_TMU_EDGE startSlope = PropertyToSlope(startSlopeSetting);
					 shadow.System().SetTMUStartEdge(startSlope);
				}
				if(  get_property("StopSlopeSel")-> has_new_values(pinIndex))
				{
					//check to see if its stop pin 
					 const char* stopSlopeSetting = get_property("StopSlopeSel")->get_property_enum(pinIndex);
					 MSD_TMU_EDGE stopSlope = PropertyToSlope(stopSlopeSetting);
					 shadow.System().SetTMUStopEdge(stopSlope); 
				}

				if(  get_property("trSlopeSel")-> has_new_values(pinIndex))
				{
					//check to see if its trig pin 
					 const char* trigSlopeSetting = get_property("trSlopeSel")->get_property_enum(pinIndex);
					 MSD_TMU_EDGE trigSlope = PropertyToSlope(trigSlopeSetting);
					 shadow.System().SetTMUArmEdge(trigSlope);
				}
			}//for(master_num = 0; master_
		}//if (pinx)
	}//for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
}//SetSlopeSetting



void GDT_ChannelPE::GetTMUChan(int chan, int *tmu_chan)
{
    if(tmu_chan != NULL)
    {
        if(chan == FXTMU1_A || chan == FXTMU1_B || chan == FXTMU1_TRIG)
            *tmu_chan = 0;
        else if(chan == FXTMU2_A || chan == FXTMU2_B || chan == FXTMU2_TRIG)
            *tmu_chan = 1;
        else if(chan == FXTMU3_A || chan == FXTMU3_B || chan == FXTMU3_TRIG)
            *tmu_chan = 2;
        else if(chan == FXTMU4_A || chan == FXTMU4_B || chan == FXTMU4_TRIG)
            *tmu_chan = 3;  
    }
    return ;
}


MSD_TMU_EDGE GDT_ChannelPE::PropertyToSlope(const char* slopeVal)
{
	if (strcmp(GDT_RISING_EDGE, slopeVal) == 0)
		return MSD_TMU_RISING_EDGE;
	else if (strcmp(GDT_FALLING_EDGE, slopeVal) == 0)
		return MSD_TMU_FALLING_EDGE;
	else 
		return MSD_TMU_RISING_EDGE;
}

MSD_TMU_INPUT GDT_ChannelPE::PropertyToCmp(const char* cmpVal)
{
	if (strcmp(GDT_CMP_HIGH, cmpVal) == 0)
		return MSD_TMU_CMPHI_INPUT;
	else if (strcmp(GDT_CMP_LOW, cmpVal) == 0)
		return MSD_TMU_CMPLO_INPUT;
	else 
		return MSD_TMU_CMPHI_INPUT;
}

MSD_TMU_MEASURE GDT_ChannelPE::PropertyToMeasurementType(const char* MeasType)
{
	if (strcmp(GDT_MEASURE_FREQUENCY, MeasType) == 0)
		return MSD_TMU_FREQUENCY_MEASURE;
	else if (strcmp(GDT_MEASURE_PERIOD, MeasType) == 0)
		return MSD_TMU_PERIOD_MEASURE;
	if (strcmp(GDT_MEASURE_PULSEWIDTH, MeasType) == 0)
		return MSD_TMU_PULSEWIDTH_MEASURE;
	else if (strcmp(GDT_MEASURE_DELAY, MeasType) == 0)
		return MSD_TMU_DELAY_MEASURE;
	if (strcmp(GDT_MEASURE_RISETIME, MeasType) == 0)
		return MSD_TMU_RISETIME_MEASURE;
	else if (strcmp(GDT_MEASURE_FALLTIME, MeasType) == 0)
		return MSD_TMU_FALLTIME_MEASURE;
	if (strcmp(GDT_MEASURE_DIGITIZE, MeasType) == 0)
		return MSD_TMU_DIGITIZED_MEASURE;
	else if (strcmp(GDT_MEASURE_DUTYCYCLE, MeasType) == 0)
		return MSD_TMU_DUTYCYCLE_MEASURE;
	else 
		return MSD_TMU_FREQUENCY_MEASURE;
}

bool GDT_ChannelPE::PropertyToBoolean(const char* gdtVal)
{
	if (strcmp(GDT_FALSE, gdtVal) == 0)
		return false;
	else if (strcmp(GDT_TRUE, gdtVal) == 0)
		return true;
}


int GDT_ChannelPE::PropertyToPrescaleInt(const char* MeasType)
{
	if (strcmp(GDT_PRESCALER_ONE, MeasType) == 0)
		return 1;

	else if (strcmp(GDT_PRESCALER_TWO, MeasType) == 0)
		return 2;

	if (strcmp(GDT_PRESCALER_FOUR, MeasType) == 0)
		return 4;

	else if (strcmp(GDT_PRESCALER_EIGHT, MeasType) == 0)
		return 8;

	if (strcmp(GDT_PRESCALER_SIXTEEN, MeasType) == 0)
		return 16;
}

MSD_TMU_DIGITIZE GDT_ChannelPE::PropertyToDigType(const char* gdtVal)
{
	if (strcmp(GDT_RELATIVE, gdtVal) == 0)
		return MSD_TMU_RELATIVE;
	else if (strcmp(GDT_ABSOLUTE, gdtVal) == 0)
		return MSD_TMU_ABSOLUTE;
}


//other local functions
void GDT_ChannelPE::convertAFEChanToString(int chan, char chanString[20])
{

    strcpy(chanString , "Unknown");
    
    if(chan == FXTMU1_A) 
       strcpy(chanString , "FXTMU1_A");        
    if(chan == FXTMU1_B) 
        strcpy(chanString , "FXTMU1_B");      
    if(chan == FXTMU1_TRIG)
        strcpy(chanString , "FXTMU1_TRIG");
    if(chan == FXTMU2_A) 
         strcpy(chanString , "FXTMU2_A");     
    if(chan == FXTMU2_B) 
         strcpy(chanString , "FXTMU2_B");       
    if(chan == FXTMU2_TRIG)       
        strcpy(chanString , "FXTMU2_TRIG");
    if(chan == FXTMU3_A)   
        strcpy(chanString , "FXTMU3_A");   
    if(chan == FXTMU3_B)  
        strcpy(chanString , "FXTMU3_B");   
    if( chan == FXTMU3_TRIG)
        strcpy(chanString , "FXTMU3_TRIG");
    if(chan == FXTMU4_A) 
        strcpy(chanString , "FXTMU4_A");      
    if(chan == FXTMU4_B)  
        strcpy(chanString , "FXTMU4_B");      
    if( chan == FXTMU4_TRIG)
        strcpy(chanString , "FXTMU4_TRIG");
}


void GDT_ChannelPE::SetProperty_Float(int pinIndex, const char* propName, double value)
{
	char text[40];
	CXProperty::MakeFloatString (text, value );  	

	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_ChannelPE::SetProperty_Interger(int pinIndex, const char* propName, int value)
{
	char text[40];
	CXProperty::MakeIntString(text, value );
	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_ChannelPE::SetProperty_String(int pinIndex, const char* propName, const char text[40])
{
	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_string(pinIndex, text);
	propx->change_property_applied(pinIndex, 1);
}

void GDT_ChannelPE::SetProperty_Boolean(int pinIndex, const char* propName, unsigned32 value)
{
	EVD_GDTProperty *propx = get_property(propName);
	propx->change_property_boolean(pinIndex, value);
	propx->change_property_applied(pinIndex, 1);

}


float GDT_ChannelPE::GetProperty_Float(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	double result = CXProperty::ConvertFloatString(strValue);
	
	return result;
}

int GDT_ChannelPE::GetProperty_Integer(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	int result = CXProperty::ConvertIntString(strValue, U_NULL);
	
	return result;
}

//property to ennumeration
MSD_TMU_FILTER GDT_ChannelPE::PropertyToFilter(const char* filterVal)
{
	if (strcmp(GDT_FILTER_100KHZ, filterVal) == 0)
		return MSD_TMU_FILTER_100KHZ;
	else if (strcmp(GDT_FILTER_1MHZ, filterVal) == 0)
		return MSD_TMU_FILTER_1MHZ;
	else if (strcmp(GDT_FILTER_10MHZ, filterVal) == 0)
		return MSD_TMU_FILTER_10MHZ;
	else 
		return MSD_TMU_FILTER_NOT_SPECIFIED;
}

MSD_TMU_PATH GDT_ChannelPE::PropertyToPath(const char* pathVal, const char* rangeVal)
{
	if (strcmp(GDT_25V_BUFFERED_PATH, rangeVal) == 0 && strcmp(GDT_BUFFERED_PATH, pathVal) == 0 )
		return MSD_TMU_BUFFERED_PATH_25V;
	else if (strcmp(GDT_100V_BUFFERED_PATH, rangeVal) == 0 && strcmp(GDT_BUFFERED_PATH, pathVal) == 0 )
		return MSD_TMU_BUFFERED_PATH_100V;
	else if (strcmp(GDT_DIRECT_PATH, pathVal) == 0 )
		return MSD_TMU_DIRECT_PATH;
	else if (strcmp(GDT_INDIRECT_PATH, pathVal) == 0)
		return MSD_TMU_INDIRECT_PATH;
	else 
		return MSD_TMU_DISCONNECTED_PATH;
}

MSD_TMU_ARM GDT_ChannelPE::PropertyToArmMode(const char* armMode)
{
	if (strcmp(GDT_ARM_IMMEDIATELY, armMode) == 0)
		return MSD_TMU_ARM_IMMEDIATELY;
    
	else if (strcmp(GDT_ARM_ON_START, armMode) == 0)
		return MSD_TMU_ARM_ON_START;
    
	else if (strcmp(GDT_ARM_ON_STOP, armMode) == 0)
		return MSD_TMU_ARM_ON_STOP;
    
	else if (strcmp(GDT_ON_DIRECT_TRIGGER, armMode) == 0)
		return MSD_TMU_ARM_ON_DIRECT_TRIGGER;
    
	else if (strcmp(GDT_ON_DIGITAL_CHANNEL, armMode) == 0)
		return MSD_TMU_ARM_ON_DIGITAL_CHANNEL;
    
	else if (strcmp(GDT_ON_PATTERN_TRIGGER, armMode) == 0)
		return MSD_TMU_ARM_ON_PATTERN_TRIGGER;
    
	else 
		return MSD_TMU_ARM_IMMEDIATELY;
}

void GDT_ChannelPE::ConnectTMUPath(int pin , MSD_TMU_PATH pathVal,MSD_TMU_FILTER filterVal )
{
//EVm_DisconnectTMUPath //do i need to disconnect 
	//SetMaxVolt(double maxVolt)
	switch( pathVal)
	{
		case MSD_TMU_BUFFERED_PATH_25V:
			EVm_ConnectTMUBufferedPath(TCH(pin), filterVal, -5.0, 25.0);  //TMP_MIN_BUFFERED_PATH_25V_VOLTAGE, TMP_MAX_BUFFERED_PATH_25V_VOLTAGE);
		break;
		case MSD_TMU_BUFFERED_PATH_100V:
			EVm_ConnectTMUBufferedPath(TCH(pin), filterVal, -15.0, 100.0);//TMP_MIN_BUFFERED_PATH_100V_VOLTAGE, TMP_MAX_BUFFERED_PATH_100V_VOLTAGE);
		break;
		case MSD_TMU_DIRECT_PATH:
			EVm_ConnectTMUDirectPath(TCH(pin), filterVal, -2.5, 2.5); //TMP_MIN_DIRECT_PATH_VOLTAGE,TMP_MAX_DIRECT_PATH_VOLTAGE);
		break;
		case MSD_TMU_INDIRECT_PATH:
			EVm_ConnectTMUBufferedPath(TCH(pin), filterVal, -2.5, 2.5); //TMP_MIN_DIRECT_PATH_VOLTAGE, TMP_MAX_DIRECT_PATH_VOLTAGE);

		break;
	default:
		break;
	}
}

//Read the measurements from hardware 
void GDT_ChannelPE::ReadTMUMeasurements(const EVD_GDTPinIdArray &pins)
{
	int numPins = pins.get_num();
	const EVD_GDTPinId *pinx = NULL;
	int sts = 0; 
	int samples, arraysize;
	sts = EVm_GetTMUSamples(&samples);
	FXInstrumentShadow& shadow = fx_inst_shadow();
	ev_multi_float *farr = NULL;


	for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
	{		
		pinx = pins.get_pin(pinIndex);
		pinx = pins.get_pin(pinIndex);
		int start_pin_arr[MAX_NUM_TMUS];
		int stop_pin_arr[MAX_NUM_TMUS];
		int trig_pin_arr[MAX_NUM_TMUS];
		bool master_pin_arr[MAX_NUM_TMUS];
		bool master_pin_arr_dir[MAX_NUM_TMUS];
		int master_num;

		if (pinx)
		{

			for(master_num = 0; master_num < 4; master_num ++)
			{	
				int tmu_chan;
				int resoure_num;
				tmu_chan = pinx->get_resource() - FXTMU1_A + 1;
				resoure_num = pinx->get_resource();


				GetMasterArrays(start_pin_arr,stop_pin_arr , trig_pin_arr, master_pin_arr);
			
				if(master_pin_arr[master_num] && ((start_pin_arr[master_num] == resoure_num ||stop_pin_arr[master_num] == resoure_num || trig_pin_arr[master_num] == resoure_num)) )
				{	
					switch (shadow.System().GetTMUMeasureType()) 
					{
					case MSD_TMU_RISETIME_MEASURE:
					case MSD_TMU_FALLTIME_MEASURE:
					case MSD_TMU_PULSEWIDTH_MEASURE:
					case MSD_TMU_DELAY_MEASURE:
					case MSD_TMU_FREQUENCY_MEASURE:
					case MSD_TMU_PERIOD_MEASURE:
					case MSD_TMU_DUTYCYCLE_MEASURE:
		
					//farr = new ev_multi_float [samples];

					if(start_pin_arr[master_num] < 2048)
						SetProperty_Float(pinIndex, "MeasureResult", (float)shadow.Channel(start_pin_arr[master_num]).GetTMUMeasurement()); 
					else
						SetProperty_Float(pinIndex, "MeasureResult", (float)shadow.Tmu(tmu_chan).GetMeasurementResult() );
		
					break;

					case MSD_TMU_DIGITIZED_MEASURE:
					sts = EVm_GetTMUEvents(&arraysize);

					//farr = new ev_multi_float [arraysize];

					for (int pinIndex = 0; pinIndex < numPins; pinIndex++ )
					{		
						pinx = pins.get_pin(pinIndex);
						if (pinx)
						{
							//sts =  EVm_GetTMUMeasurements(pinx->get_pgid(), farr );
						}
					}
			
					break;
			
					default:
						break;
					}
				}//if(master_pin_arr[master_num] && (
			}//for(master_num = 0; ma
		}//if(pinx)
	}//for(pin index

	delete [] farr;
}

