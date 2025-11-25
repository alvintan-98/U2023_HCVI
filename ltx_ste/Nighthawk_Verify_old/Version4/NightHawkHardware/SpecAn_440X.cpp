#include "SpecAn_440X.h"
#include "Unison.h"
#include "UnisonIncludeDiag.h"
//#include "ModDemodMath.h"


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
//	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:CENT " + center_freq.GetText() );  //  + "Hz" );
    char dummy_buff [256];
    snprintf ( dummy_buff , 256 , "%5.19f", center_freq.GetScalarValue());
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:CENT " + StringS(dummy_buff)+ "Hz" );

    
    bufferstring.Print();
    
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetFreqSpan  ( FloatS freq_span )
{
    StringS bufferstring; //[MAX_STRING_LEN];
//	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:SPAN " + freq_span.GetText() + "Hz" );//
 // GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:SPAN " + StringS(VSA.Math.double_to_string(freq_span).c_str())+ "Hz" );
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:FREQ:SPAN " + StringS(CONV.FloatToString ( freq_span))+ "Hz" );
	 TIME.Wait	(GPIB_wait_time);
}

void GpibSpecAn::SetFreqBW  ( FloatS freq_bw )
{
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:BAND:RES:AUTO OFF" );
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":SENS:BAND:RES " + freq_bw.GetText() + "Hz" );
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
         
FloatS GpibSpecAn::SetMeasSpecAn   ( FloatS center_freq , FloatS ref_level , IntS extra_wait) 
{

    ProfileTT::SnapProfileTTimeDetail("SpecAn_StartMeasure");

    SetRefLevel      ( ref_level );
    SetFreqSpan      ( 1000.0 );
    SetCenterFreq    ( center_freq );
    SetFreqBW        ( 10.0 );
    
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:CONT 1 "   );    //do single sweep
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":UNIT:POW DBM "  );   //wait for sweep completion
	 TIME.Wait	(GPIB_wait_time);
  	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:IMM:*WAI " );  //wait for sweep completion
	 TIME.Wait	(1.2);
    if (extra_wait == 0)
    {
        TIME.Wait(1.2);
    }
    

 // GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
 // TIME.Wait	(0.005);

	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT ON " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);


	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	 TIME.Wait	(GPIB_wait_time);

    StringS specan_sting_return = GPIB.Listen(GPIB_Addr_SpecAn, 32);
    FloatS  meas_data           = CONV.StringToFloat(specan_sting_return);
    printf("Measure SpecAn Freq");
    specan_sting_return.Print();
    if (false)
    {
        printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq/1.0MHz), double(ref_level), double(meas_data));
    }

    if ( false ) 
  //if ( meas_data <= -5.0 ) 
    {
    
	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

        GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:X? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return1 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug1     = CONV.StringToFloat(specan_debug_sting_return1);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return2 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug2     = CONV.StringToFloat(specan_debug_sting_return2);

        if (true)
        {
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq), double(ref_level), double(meas_data));
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]  Frequency Error:  = %16.5f[Hz]\n", double(meas_data_debug1), double(ref_level), double(meas_data_debug2), double(meas_data_debug1-center_freq));
        }
    
    
    }

    ProfileTT::SnapProfileTTimeDetail("SpecAn_SetupMeasure");    
	 TIME.Wait	   (GPIB_wait_time);
    ProfileTT::SnapProfileTTimeDetail("SpecAn_MeasWait");

    ProfileTT::SnapProfileTTime("SpecAn_Measurement");
    return(FloatS(specan_sting_return));

}

FloatS GpibSpecAn::SetMeasSpecAn3   ( FloatS center_freq , FloatS ref_level , IntS extra_wait, FloatS &meas_freq ) 
{

    ProfileTT::SnapProfileTTimeDetail("SpecAn_StartMeasure");

    SetCenterFreq    ( center_freq );
    SetRefLevel      ( ref_level );
    SetFreqSpan      ( 10000.0 );
    SetFreqBW        ( 10.0 );
    
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:CONT 2 "   );    //do single sweep
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":UNIT:POW DBM "  );   //wait for sweep completion
	 TIME.Wait	(GPIB_wait_time);
  	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:IMM:*WAI " );  //wait for sweep completion
	 TIME.Wait	(1.2);
    if (extra_wait == 0)
    {
        TIME.Wait(1.2);
    }
    

 // GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
 // TIME.Wait	(0.005);

	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT ON " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);


	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	 TIME.Wait	(GPIB_wait_time);

    StringS specan_sting_return = GPIB.Listen(GPIB_Addr_SpecAn, 32);
    FloatS  meas_data           = CONV.StringToFloat(specan_sting_return);
    printf("Measure SpecAn Freq");
    specan_sting_return.Print();
    if (false)
    {
        printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq/1.0MHz), double(ref_level), double(meas_data));
    }

    if ( true ) 
  //if ( meas_data <= -5.0 ) 
    {
    
	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

        GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:X? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return1 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug1     = CONV.StringToFloat(specan_debug_sting_return1);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return2 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug2     = CONV.StringToFloat(specan_debug_sting_return2);

        if (true)
        {
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq), double(ref_level), double(meas_data));
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]  Frequency Error:  = %16.5f[Hz]\n", double(meas_data_debug1), double(ref_level), double(meas_data_debug2), double(meas_data_debug1-center_freq));
        }
    
        meas_freq           = meas_data_debug1;
        specan_sting_return = specan_debug_sting_return2;
    }

    ProfileTT::SnapProfileTTimeDetail("SpecAn_SetupMeasure");    
	 TIME.Wait	   (GPIB_wait_time);
    ProfileTT::SnapProfileTTimeDetail("SpecAn_MeasWait");

    ProfileTT::SnapProfileTTime("SpecAn_Measurement");
    return(FloatS(specan_sting_return));

}

FloatS GpibSpecAn::SetMeasSpecAn   ( FloatS center_freq , FloatS ref_level ) 
{

    ProfileTT::SnapProfileTTimeDetail("SpecAn_StartMeasure");

    SetRefLevel      ( ref_level );
    SetFreqSpan      ( 10000.0 );
    SetCenterFreq    ( center_freq );
    SetFreqBW        ( 10.0 );
    
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:CONT 1 "   );    //do single sweep
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":UNIT:POW DBM "  );   //wait for sweep completion
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:IMM:*WAI " );  //wait for sweep completion
	 TIME.Wait	(1.2);

 // GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
 // TIME.Wait	(0.005);

	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT ON " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);


	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	 TIME.Wait	(GPIB_wait_time);

    StringS specan_sting_return = GPIB.Listen(GPIB_Addr_SpecAn, 32);
    FloatS  meas_data           = CONV.StringToFloat(specan_sting_return);
    printf("Measure SpecAn Freq");
    specan_sting_return.Print();
    if (true)
    {
        printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq/1.0MHz), double(ref_level), double(meas_data));
    }

    if ( false ) 
  //if ( meas_data <= -5.0 ) 
    {
    
	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

        GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:X? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return1 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug1     = CONV.StringToFloat(specan_debug_sting_return1);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return2 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug2     = CONV.StringToFloat(specan_debug_sting_return2);

        if (true)
        {
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]\n", double(center_freq), double(ref_level), double(meas_data));
            printf("Measure SpecAn Freq: %16.9f[MHz]     MaxLevel: %7.3f[dBm]   Result:  = %7.3f[dBm]  Frequency Error:  = %16.5f[Hz]\n", double(meas_data_debug1), double(ref_level), double(meas_data_debug2), double(meas_data_debug1-center_freq));
        }
    
    
    }

    ProfileTT::SnapProfileTTimeDetail("SpecAn_SetupMeasure");    
	 TIME.Wait	   (GPIB_wait_time);
    ProfileTT::SnapProfileTTimeDetail("SpecAn_MeasWait");

    ProfileTT::SnapProfileTTime("SpecAn_Measurement");
    return(FloatS(specan_sting_return));

}

FloatS GpibSpecAn::SetMeasSpecAn2   ( FloatS center_freq , FloatS ref_level ) 
{

 // GPIB.Talk        (GPIB_Addr_SpecAn, "*RST" );
 // TIME.Wait	        (1.0);

    SetRefLevel      ( ref_level );
    SetFreqSpan      ( 500.0 );
    SetCenterFreq    ( center_freq );
    SetFreqBW        ( 3.0 );
    
    StringS bufferstring; //[MAX_STRING_LEN];
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:CONT 1 "   );    //do single sweep
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":UNIT:POW DBM "  );   //wait for sweep completion
	 TIME.Wait	(GPIB_wait_time);
	// GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":INIT:IMM:*WAI " );  //wait for sweep completion
	 TIME.Wait	(2);

 // GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
 // TIME.Wait	(0.005);

	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT OFF " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);
	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK1:STAT ON " );  //perform a max search
	 TIME.Wait	(GPIB_wait_time);


	 GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	 TIME.Wait	(GPIB_wait_time);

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
        TIME.Wait	(GPIB_wait_time);

        GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:MAX " );  //perform a max search
        TIME.Wait	(GPIB_wait_time);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:X? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

        StringS specan_debug_sting_return1 = GPIB.Listen(GPIB_Addr_SpecAn, 32);
        FloatS  meas_data_debug1     = CONV.StringToFloat(specan_debug_sting_return1);

	     GPIB.Talk	(GPIB_Addr_SpecAn, bufferstring = ":CALC:MARK:Y? "  );   //read marker amplitude
	     TIME.Wait	(GPIB_wait_time);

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

