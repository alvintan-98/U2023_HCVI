/* *****************************************************************************
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: evHWP.cxx                                                            **
**                                                                               **
**  Created:               01/25/95                                              **
**                                                                               **
**  Purpose:  Write and read hardware registers.                                 **
**                                                                               **
**  History:  Rev   Date     Intls  Comments                                     **
**            ---   ------   -----  -------------------------------------------- **
**            R5.4  01/08/96 DHJ    SPR 0490:  Use Epsilon for values of evRead. **
**            R5.4  02/08/96 DHJ    SPR 0490:  Change 0 to 0.0 for floationg pt. **
**  06-17-97   vas   Revised for improved register R/W handling (SPR LTXtr11584) **
**  11-30-04 niraj Moved #define EV_HWP_PIN_LOOP and EV_HWP_DIG_PIN_LOOP to      **
**                 $ms/include/hwp.h (SPR : 95686)                               **
**                                                                               **
   ***************************************************************************** */

#include <hwp.h>
#include <STSupport.hxx>

// ---------------------------------------------------------------------------

static void	// HELP : Should declare it static?
evWrite(reg_names reg_name, int Pgid, ev_multi_float &value, ev_multi_int32 &range)
{
	RTTS_TRACE2(TR_WRITE_F,"evWrite [ev_multi_float] (%-12s) pgid = %d", reg_info[reg_name].name, Pgid);

	void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
	int32 bvalue = 0;
	int32 channel = 0;
	TPAChannelIterator Loop (Pgid, reg_info[reg_name].mapped);
	while ((channel = Loop.Next ()) != TR_NULL_PIN) {
		ev_SiteNumber site = Loop.Site ();
		bvalue = reg_info[reg_name].write_cal(reg_name,channel,value[site],range[site]); 
		routine ( reg_name, channel, bvalue );
	}
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, ev_multi_int32 &range)
{
	evWrite(reg_name, (int32) Pgid, value, range);
}

// void	// HELP : Not declared in header file.
// evWriteDigital(reg_names reg_name, const evPin &Pgid, ev_multi_unsigned_int &value, digital_select pin_select)
// {
// 	evWriteDigital(reg_name, (int32) Pgid.Get(), value,  pin_select);
// }

// ---------------------------------------------------------------------------

// void
// evWrite(reg_names reg_name, const evTestCh &Pgid, ev_multi_unsigned_int &value)
// {
// 	// HELP : Needs clarification. evTestCh should define TCH and hence no need to treat it as Pgid.
// 	evWrite(reg_name, (int32) Pgid, value);
// }

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, int32 Pgid, tr_float_t value, int32 range)
{
	RTTS_TRACE3(TR_WRITE_F,"evWrite [float] (%-12s) value = %g pgid = %d", reg_info[reg_name].name, value, Pgid);
	void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
	int32 binary_value = 0;

	int32 channel = 0;
	TPAChannelIterator Loop (Pgid, reg_info[reg_name].mapped);
	while ((channel = Loop.Next ()) != TR_NULL_PIN) {
		binary_value = reg_info[reg_name].write_cal(reg_name, channel, value, range);
		routine ( reg_name, channel, binary_value);
	}
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value, int32 range)
{
	evWrite(reg_name, (int32) Pgid, value, range);
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const evTestCh &Channel, tr_float_t value, int32 range)
{
	RTTS_TRACE3(TR_WRITE_F,"evWrite [float] (%-12s) channel = %d value = %g", reg_info[reg_name].name, Channel.Get(), value);
	int32 binary_value = 0;

	if (Channel != TR_NULL_PIN) {
		binary_value = reg_info[reg_name].write_cal(reg_name, Channel, value, range);
		evReg.Write ( reg_name, Channel, binary_value);
	}
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, int32 Pgid, tr_float_t value) /* no range, no cal */
{
	RTTS_TRACE3(TR_WRITE_F,"evWrite [float] NC (%-12s) value = %g pgid = %d", reg_info[reg_name].name, value, Pgid);
	void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
	int32 binary_value = wr_std_cal(reg_name, 0, value, 0); /* Convert floating point to binary */

	int32 channel = 0;
	TPAChannelIterator Loop (Pgid, reg_info[reg_name].mapped);
	while ((channel = Loop.Next ()) != TR_NULL_PIN) {
		routine ( reg_name, channel, binary_value);
	}
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value) /* no range, no cal */
{
	evWrite(reg_name, (int32) Pgid, value);
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const evTestCh &Channel, tr_float_t value) /* no range, no cal */
{
	RTTS_TRACE3(TR_WRITE_F,"evWrite [float] NC (%-12s) channel = %d value = %g", reg_info[reg_name].name, Channel.Get(), value);
	int32 binary_value = wr_std_cal(reg_name, 0, value, 0); /* Convert floating point to binary */

	if (Channel != TR_NULL_PIN) {
		evReg.Write ( reg_name, Channel, binary_value);
	}
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, int32 Pgid, int32 value)
{
	RTTS_TRACE3(TR_WRITE_B,"evWrite [int] (%-12s) value = 0x%08x pgid = %d", reg_info[reg_name].name, value, Pgid);
	void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);

	int32 channel = 0;
	TPAChannelIterator Loop (Pgid, reg_info[reg_name].mapped);
	while ((channel = Loop.Next ()) != TR_NULL_PIN) {
		routine ( reg_name, channel, value);
	}
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const EV_Pgid &Pgid, int32 value)
{
	evWrite(reg_name, (int32) Pgid, value);
}

// ---------------------------------------------------------------------------

void
evWrite(reg_names reg_name, const evTestCh &Channel, int32 value)
{
	RTTS_TRACE3(TR_WRITE_B,"evWrite [int] (%-12s) channel = %d value = 0x%08x", reg_info[reg_name].name, Channel.Get(), value);

	if (Channel != TR_NULL_PIN) {
		evReg.Write ( reg_name, Channel, value);
	}
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static void	// HELP : Should be made static?
evRead(reg_names reg_name, int32 Pgid, ev_multi_float &value, ev_multi_int32 &range)
{

	RTTS_TRACE1(TR_READ_F,"evRead [ev_multi_float] (%-12s)", reg_info[reg_name].name);
	TPAChannelIterator Loop(Pgid, reg_info[reg_name].mapped);

	ev_multi_float FirstVal, DifVal, Epsilon;
	for(int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		FirstVal[cnt] = TR_NO_FLOAT;
		value[cnt] = TR_NO_FLOAT;
                //
                //  The accuracy is +-.5LSB + tr_float_LSB (calibration accuracy +
                //  floating point accuracy for the value)
                //  Save Epsilon, use twice the epsilon since we just compare to the
                //  first value
                //
                Epsilon[cnt] = reg_info[reg_name].rd_default_cal.cal_data1 +
                               reg_info[reg_name].rd_default_cal.cal_data1;
                if (Epsilon[cnt] < 0.0)
                    Epsilon[cnt] = -Epsilon[cnt]; 
	}

	volatile int32 binary_value = 0;
	int32 channel = 0;
        while((channel = Loop.Next()) != TR_NULL_PIN) {
	        int reg_range = evRegSupport::GetRegisterRangeStart(reg_name, channel);
		binary_value = evReg.Read ( reg_name, channel) & 
								~reg_info[reg_name + reg_range].extend_bits;
		if (binary_value & reg_info[reg_name + reg_range].sign_bit) {
			binary_value = binary_value | reg_info[reg_name + reg_range].extend_bits;
		}
		value[Loop.Site()]=reg_info[reg_name].read_cal(reg_name,channel,binary_value,range[Loop.Site()]);
                //
                //  Just compare to first value for speed, but we need to double
                //  the epsilon.
                //
                if (FirstVal[Loop.Site()] != TR_NO_FLOAT) {
                    DifVal[Loop.Site()] = FirstVal[Loop.Site()] - value[Loop.Site()];
                    //
                    // Return TR_MULTI if difference between Max, Min is greater
                    // than Epsilon
                    //
                    if (DifVal[Loop.Site()] < 0.0)
                        DifVal[Loop.Site()] = -DifVal[Loop.Site()];
                    if (DifVal[Loop.Site()] > Epsilon[Loop.Site()])
                        value[Loop.Site()] = TR_MULTI_FLOAT;
                        
                }
                else {
                    //
   		    // Initialize first value found
                    //
                    FirstVal[Loop.Site()] = value[Loop.Site()];
                }
	}
}


void
evRead(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, ev_multi_int32 &range)
{
	evRead(reg_name, (int32) Pgid, value, range);
}

// void
// evRead(reg_names reg_name, const evTestCh &Pgid, ev_multi_float &value, ev_multi_int32 &range)
// {
// 	// HELP : Needs clarification. evTestCh should define TCH and hence no need to treat it as Pgid.
// 	evRead(reg_name, (int32) Pgid, value, range);
// }

static void	// HELP : Should be made static?
evRead(reg_names reg_name, int32 Pgid, ev_multi_float &value)
{
	RTTS_TRACE1(TR_READ_F,"evRead [ev_multi_float] NC (%-12s)", reg_info[reg_name].name);

	TPAChannelIterator Loop(Pgid, reg_info[reg_name].mapped);

	ev_multi_float FirstVal, DifVal, Epsilon;
	for(int cnt = 0; cnt <= ev_MaxSite; cnt++) {
   		FirstVal[cnt] = TR_NO_FLOAT;
		value[cnt] = TR_NO_FLOAT;
                //
                //  The accuracy is +-.5LSB + tr_float_LSB (calibration accuracy +
                //  floating point accuracy for the value)
                //  Save Epsilon, use twice the epsilon since we just compare to the
                //  first value
                //
                Epsilon[cnt] = reg_info[reg_name].rd_default_cal.cal_data1 +
                               reg_info[reg_name].rd_default_cal.cal_data1;
                if (Epsilon[cnt] < 0.0)
                    Epsilon[cnt] = -Epsilon[cnt]; 
	}

	volatile int32 binary_value = 0;
	int32 channel = 0;
	
	while((channel = Loop.Next()) != TR_NULL_PIN) {
	        int reg_range = evRegSupport::GetRegisterRangeStart(reg_name, channel);
		binary_value = evReg.Read ( reg_name, channel) & 
								~reg_info[reg_name + reg_range].extend_bits;
		if (binary_value & reg_info[reg_name + reg_range].sign_bit) {
			binary_value = binary_value | reg_info[reg_name].extend_bits;
		}
		value[Loop.Site()] = rd_std_cal(reg_name, channel, binary_value, 0);
                //
                //  Just compare to first value for speed, but we need to double
                //  the epsilon.
                //
                if (FirstVal[Loop.Site()] != TR_NO_FLOAT) {
                    DifVal[Loop.Site()] = FirstVal[Loop.Site()] - value[Loop.Site()];
                    //
                    // Return TR_MULTI if difference between Max, Min is greater
                    // than Epsilon
                    //
                    if (DifVal[Loop.Site()] < 0.0)
                        DifVal[Loop.Site()] = -DifVal[Loop.Site()];
                    if (DifVal[Loop.Site()] > Epsilon[Loop.Site()])
                        value[Loop.Site()] = TR_MULTI_FLOAT;
                        
                }
                else {
                    //
   		    // Initialize first value found
                    //
                    FirstVal[Loop.Site()] = value[Loop.Site()];
                }
	}
}

void
evRead(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value)
{
	evRead(reg_name, (int32) Pgid, value);
}

// void
// evRead(reg_names reg_name, const evTestCh &Pgid, ev_multi_unsigned_int &value)
// {
// 	// HELP : Needs clarification. evTestCh should define TCH and hence no need to treat it as Pgid.
// 	evRead(reg_name, (int32) Pgid, value);
// }

tr_float_t
evRead(reg_names reg_name, int32 Pgid, tr_float_t &value, int32 range)
{

	RTTS_TRACE3(TR_READ_F,"evRead [float] (%-12s) pgid=%d range=0x%x", reg_info[reg_name].name, Pgid, range);
	volatile int32 binary_value = 0;
	TPAChannelIterator Loop(Pgid, reg_info[reg_name].mapped);
	int32 channel     = Loop.Next();
        tr_float_t FirstVal = TR_NO_FLOAT; 
        tr_float_t DifVal, Epsilon;
        value = TR_NO_FLOAT; 
        
	if (channel != TR_NULL_PIN ) {
	        int reg_range = evRegSupport::GetRegisterRangeStart(reg_name, channel);
		binary_value = evReg.Read ( reg_name, channel) & 
								~reg_info[reg_name + reg_range].extend_bits;
		if (binary_value & reg_info[reg_name + reg_range].sign_bit) {
			binary_value = binary_value | reg_info[reg_name + reg_range].extend_bits;
		}
		value = FirstVal = reg_info[reg_name].read_cal(reg_name, channel, binary_value, range);
	}
        //
        //  The accuracy is +-.5LSB + tr_float_LSB (calibration accuracy +
        //  floating point accuracy for the value)
        //  Save Epsilon, use twice the epsilon since we just compare to the
        //  first value
        //
        Epsilon = reg_info[reg_name].rd_default_cal.cal_data1 +
                  reg_info[reg_name].rd_default_cal.cal_data1;
        if (Epsilon < 0.0)
                  Epsilon = -Epsilon; 
	while((channel = Loop.Next()) != TR_NULL_PIN) {
	        int reg_range = evRegSupport::GetRegisterRangeStart(reg_name, channel);
		binary_value = evReg.Read ( reg_name, channel) & 
								~reg_info[reg_name + reg_range].extend_bits;
		if (binary_value & reg_info[reg_name + reg_range].sign_bit) {
			binary_value = binary_value | reg_info[reg_name + reg_range].extend_bits;
		}
		value = reg_info[reg_name].read_cal(reg_name, channel, binary_value, range);
		RTTS_TRACE2(TR_READ_F,"		evRead [float]  channel = %d value = %g", channel, value);

                //
                // Return TR_MULTI if difference is greater than epsilon
                //
                DifVal = FirstVal - value;
                if (DifVal < 0.0)
                    DifVal = -DifVal; 
                if (DifVal > Epsilon) {
                    value = TR_MULTI_FLOAT;
                    break;
                }
 
        }
         RTTS_TRACE1(TR_READ_F,"evRead [float]  value = %g", value);
	return value;
}

tr_float_t
evRead(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value, int32 range)
{
	return evRead(reg_name, (int) Pgid, value, range);
}

tr_float_t
evRead(reg_names reg_name, const evTestCh &Channel, tr_float_t &value, int32 range)
{

	RTTS_TRACE3(TR_READ_F,"evRead [float] (%-12s) channel=%d range=0x%x", reg_info[reg_name].name, Channel.Get(), range);
	volatile int32 binary_value = 0;
	if (Channel != TR_NULL_PIN ) {
	        int reg_range = evRegSupport::GetRegisterRangeStart(reg_name, Channel);
		binary_value = evReg.Read ( reg_name, Channel) & 
								~reg_info[reg_name + reg_range].extend_bits;
		if (binary_value & reg_info[reg_name + reg_range].sign_bit) {
			binary_value = binary_value | reg_info[reg_name + reg_range].extend_bits;
		}
		value = reg_info[reg_name].read_cal(reg_name, Channel, binary_value, range);
		RTTS_TRACE2(TR_READ_F,"	evRead [float] channel = %d  value = %g", Channel.Get(), value);
	} else value = TR_NO_FLOAT;

	RTTS_TRACE1(TR_READ_F,"evRead [float]  value = %g", value);
	return value;
}

tr_float_t
evReadDigital(reg_names reg_name, const evTestCh &Channel, tr_float_t &value, int32 range)
{

	RTTS_TRACE3(TR_READ_F,"evRead [float] (%-12s) channel=%d range=0x%x", reg_info[reg_name].name, Channel.Get(), range);
	volatile int32 binary_value = 0;
	if (Channel != TR_NULL_PIN ) {
	    if((Channel >= 0) && (Channel < EV_NUM_LOGIC_PINS)) {
	        int reg_range = evRegSupport::GetRegisterRangeStart(reg_name, Channel);
		binary_value = evReg.Read ( reg_name, Channel) & 
		    ~reg_info[reg_name + reg_range].extend_bits;
		if (binary_value & reg_info[reg_name + reg_range].sign_bit) {
		    binary_value = binary_value | reg_info[reg_name + reg_range].extend_bits;
		}
		value = reg_info[reg_name].read_cal(reg_name, Channel, binary_value, range);
		RTTS_TRACE2(TR_READ_F,"	evRead [float] channel = %d  value = %g", Channel.Get(), value);
	    }
	} else value = TR_NO_FLOAT;

	RTTS_TRACE1(TR_READ_F,"evRead [float]  value = %g", value);
	return value;
}

int32 
evRead(reg_names reg_name, int32 Pgid, int32 &value)
{
	RTTS_TRACE2(TR_READ_B,"evRead [int] (%-12s) pgid = %d", reg_info[reg_name].name, Pgid);

	TPAChannelIterator Loop(Pgid, reg_info[reg_name].mapped);
	int32 channel = Loop.Next();
	int32 FirstInt=(channel != TR_NULL_PIN ? evReg.Read(reg_name,channel) : TR_NO_INT);
	value = FirstInt;

	RTTS_TRACE2(TR_READ_F,"	evRead [int] channel=%d  value=0x%08x", channel, value);
	while((channel = Loop.Next()) != TR_NULL_PIN) {
		value = evReg.Read ( reg_name, channel);
	        RTTS_TRACE2(TR_READ_F,"	evRead [int] channel=%d  value=0x%08x", channel, value);
		if (FirstInt != value) {
			value = TR_MULTI_INT;
			break;
		}
	}
		
	RTTS_TRACE1(TR_READ_F,"evRead [int]  value=0x%08x", value);
	return value;
}


int32 
evReadDigital(reg_names reg_name, int32 Pgid, int32 &value)
{
	RTTS_TRACE2(TR_READ_B,"evReadDigital [int] (%-12s) pgid = %d", reg_info[reg_name].name, Pgid);

	boolean first_value = TRUE;
	boolean non_dig_pin = FALSE;
	int32 channel, FirstInt;
	TPAChannelIterator Loop(Pgid, reg_info[reg_name].mapped);

	while((channel = Loop.Next())  != TR_NULL_PIN){
	    if((channel >= 0) && (channel < EV_NUM_LOGIC_PINS)) {
		if(first_value){
		    FirstInt = evReg.Read(reg_name,channel);
		    value = FirstInt;
		    RTTS_TRACE2(TR_READ_F,"	evReadDigital [int] channel=%d  value=0x%08x", channel, value);
		    
		    first_value = FALSE;
		}
		else{		    
		    value = evReg.Read ( reg_name, channel);
		    RTTS_TRACE2(TR_READ_F,"	evReadDigital [int] channel=%d  value=0x%08x", channel, value);

		    if (FirstInt != value) {
			value = TR_MULTI_INT;
			break;
		    }
		}
	    }
	    else
		non_dig_pin = TRUE;		
	}
	
	if(first_value){
	    if(non_dig_pin) value = 0;
	    else
		value = TR_NO_INT;
	}

	RTTS_TRACE1(TR_READ_F,"evReadDigital [int]  value=0x%08x", value);
	return value;
}

int32 
evRead(reg_names reg_name, const EV_Pgid &Pgid, int32 &value)
{
	return evRead(reg_name, (int32) Pgid, value);
}

int32 
evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, int32 &value)
{
	return evReadDigital(reg_name, (int32) Pgid, value);
}

int32 
evRead(reg_names reg_name, const evTestCh &Channel, int32 &value)
{
	RTTS_TRACE2(TR_READ_B,"evRead [int] (%-12s) channel=%d", reg_info[reg_name].name, Channel.Get());


	if (Channel != TR_NULL_PIN) {
		value = evReg.Read ( reg_name, Channel);
	} else value = TR_NO_INT;
		
	RTTS_TRACE2(TR_READ_F,"evRead [int] channel=%d  value=0x%08x", Channel.Get(), value);
	return value;
}


int32 
evReadDigital(reg_names reg_name, const evTestCh &Channel, int32 &value)
{
	RTTS_TRACE2(TR_READ_B,"evRead [int] (%-12s) channel=%d", reg_info[reg_name].name, Channel.Get());


	if (Channel != TR_NULL_PIN){
	    if ((Channel >= 0) && (Channel < EV_NUM_LOGIC_PINS))
		value = evReg.Read ( reg_name, Channel);	
	    else 
		value = 0;
	} else
		value = TR_NO_INT;
	
	RTTS_TRACE2(TR_READ_F,"evRead [int] channel=%d  value=0x%08x", Channel.Get(), value);
	return value;
}
