#include "SpecAn_440X.h"
//#include "PlotWrapper.h"
#include "UnisonDiag.h"
#include "UnisonIncludeDiag.h"



GpibSpecAn  GPIBSPECAN;

GpibSpecAn::GpibSpecAn()
{

 // char bufferstring[MAX_STRING_LEN];
 // bufferstring[MAX_STRING_LEN]  = "*RST";

}

GpibSpecAn::~GpibSpecAn()
{
   

}


void GpibSpecAn::ClearSpecAn()
{
	 GPIB.Talk	(GPIB_Addr_SpecAn, "*RST" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetCenterFreq  ( FloatS center_freq )
{
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:CENT " + center_freq.GetText() + "Hz" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetFreqSpan  ( FloatS freq_span )
{
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:SPAN " + freq_span.GetText() + "Hz" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetFreqBW  ( FloatS freq_bw )
{
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:BAND:BWIDTH:RES:AUTO OFF" );
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:BAND:BWIDTH:RES " + freq_bw.GetText() + "Hz" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetFreqRange  ( FloatS start_freq , FloatS stop_freq )
{
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:STAR " + start_freq.GetText() + "Hz" );
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:STOP " + stop_freq.GetText()  + "Hz" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetRefLevel  ( FloatS ref_level )
{
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":DISP:WIND:TRAC:Y:RLEV " + ref_level.GetText() + "dBm" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetupSpecAn  ( FloatS center_freq , FloatS freq_span , FloatS ref_level )
{

    SetCenterFreq    ( center_freq );
    SetFreqSpan      ( freq_span );
    SetRefLevel      ( ref_level );

}

FloatS GpibSpecAn::SetMeasSpecAn   ( FloatS center_freq , FloatS ref_level ) 
{

    GPIB.Talk        (GPIB_Addr_SpecAn, "*RST" );
	 TIME.Wait	        (1.0);

    SetRefLevel      ( ref_level );
    SetFreqSpan      ( 2000000.0 );
    SetCenterFreq    ( center_freq );
    SetFreqBW        ( 1000.0 );
    
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:CONT 1 "   );    //do single sweep
	 TIME.Wait	(0.005);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":UNIT:POW DBM "  );   //wait for sweep completion
	 TIME.Wait	(0.005);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:IMM:*WAI " );  //wait for sweep completion
	 TIME.Wait	(1.000);

 // GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
 // TIME.Wait	(0.005);

	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
	 TIME.Wait	(0.005);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT ON " );  //perform a max search
	 TIME.Wait	(0.005);


	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	 TIME.Wait	(0.005);

    StringS specan_sting_return = GPIB.Listen(GPIB_Addr_SpecAn, 32);
    FloatS  meas_data           = CONV.StringToFloat(specan_sting_return);
    if (true)
    {
        printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq/1.0MHz), double(ref_level), double(meas_data));
    }

    if ( false ) 
  //if ( meas_data <= -5.0 ) 
    {
    
	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
        TIME.Wait	(0.005);

        GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
        TIME.Wait	(0.005);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:X? "  );   //read marker amplitude
	     TIME.Wait	(0.005);

        StringS specan_debug_sting_return1 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug1     = CONV.StringToFloat(specan_debug_sting_return1);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	     TIME.Wait	(0.005);

        StringS specan_debug_sting_return2 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug2     = CONV.StringToFloat(specan_debug_sting_return2);

        if (true)
        {
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq), double(ref_level), double(meas_data));
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]  Frequency Error:  = %16.5f[Hz]\n", double(meas_data_debug1), double(ref_level), double(meas_data_debug2), double(meas_data_debug1-center_freq));
        }
    
    
    }


    
 // GPIB.Talk   (GPIB_Addr_SpecAn, "*RST" );
	 TIME.Wait	   (GPIB_wait_time);

    return(FloatS(specan_sting_return));

}


void GpibSpecAn::InventorySpecAn  ()
{
    TIME.Wait (GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, "*IDN?" );
	 GPIB.Talk	(GPIB_Addr_SpecAn, "IP;SNGLS;TS;" );
	 GPIB.Talk	(GPIB_Addr_SpecAn, "IP;SNGLS;" );
	 GPIB.Talk	(GPIB_Addr_SpecAn, "TS;" );
	 GPIB.Talk	(GPIB_Addr_SpecAn, "CF 300MHZ;SP 1MHZ;" );

    StringS specan_sting_return = GPIB.Listen(GPIB_Addr_SpecAn, 80);
    printf("Found SpecAn: \n"+specan_sting_return);

/*
    string_pos = pos("E4401B", response_string)
    string_pos = pos("E4407B", response_string)
    
    if string_pos <> 0 then
        sa_list = true
    endif
*/

}

