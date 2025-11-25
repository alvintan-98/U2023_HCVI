/******************************************************************************

    Created:  Sandeep Sharma
    
    Module: FX1_EVe_Frequency.cxx

    History:
    
    04-26-05 SS Created the file.
    
*****************************************************************************/

#include <etic/EVe_Frequency.hxx>
#include <rtts_macros.h>
#include <etic/EVe_Fifo.hxx>
#include <evIterator.hxx>
#include <etic/EVe_Validate.hxx>
#include <math.h>

#if defined(TPA)

struct EVe_FrequencyLookupT {
    float range;
    int32 sync_bits;
    int32 async_bits;
};

#define EVe_GATE_ACTIVE         0x200000
#define EVe_MEASURE_OVERFLOW    0x100000
#define EVe_MEASURE_VALID_BITS  0xFFFFF

#define EVe_FREQ_RESET          0x80000
#define EVe_FREQ_SYNC_ENABLE    0x60
#define EVe_FREQ_ASYNC_ENABLE   0x3000

// Prescaler bit is in SETUP register as "DIV" not in TSFREQM.
// DCOMP bit should be turned on together 
// so the data is 0x16000 instead of 0x14000.
#define EVe_FREQ_PRESCALER_ON   0x16000
#define EVe_FREQ_PRESCALER_OFF  0x12000
#define EVe_FREQ_PRESCALER_F    200e6
#define EVe_FREQ_PRESCALER_V    8

static struct EVe_FrequencyLookupT EVe_FrequencyLookup[] = {
    {   10e-6,         0x80860, 0x80840 },
    {   100e-6,        0x80960, 0x80940 },
    {   1e-3,          0x80A60, 0x80A40 },
    {   10e-3,         0x80B60, 0x80B40 },
    {   100e-3,        0x80C60, 0x80C40 },
    {   1000e-3,       0x80D60, 0x80D40 }
};

//########################################################
void EVe_Frequency::
Execute() {

    double        RangeScaler = 1.0;
    int32         counter = 0;
    int32         arraySize = sizeof(EVe_FrequencyLookup) / sizeof(EVe_FrequencyLookupT);
    int32         timeout_counter = 0;
    int           wait_value = 0;
    tr_float_t    low_limit = 0.0;
    tr_float_t    high_limit = 0.0;
    int           Pin;
    evTestCh      TestPin, Channel;
    int           TSEQ_chan = 0;
    float         MeasInterval;
    int           jj = 0;
    int32         TesterSampleNo = 0;     // used for overflow calc.
    boolean       UsePrescaler = FALSE;   // Prescaler is only used in new implementation

    Region_Timer rt( "EVe_Frequency::Execute", __FILE__, __LINE__, this );

    TR_DEBUG5(MEASURE_FREQUENCY, BIT_16, 0, 
	      "EVe_Frequency::Execute(PinDef = %d, PatternIndex = %d, OverrideFails = %d, Interval(Max Freq) = %g, PeriodMode = %d",
	      (int)PinDef, PatternIndex, OverrideFails, Interval, PeriodMode);

    RangeScaler = (ev_conf.GetBasePeriod()/1e-9)*2.0;
    double FreqScale = 1.0 / RangeScaler; 

    // MeasInterval determined on base of Interval(MaxFreq).
    // Legacy mode or Old mode = SampleSize is not specified.
    if( SampleSize == TR_NO_INT ) {
	if (Interval == TR_NO_FLOAT || Interval > (12.5e6 * FreqScale))
	    MeasInterval = (800e-6 * RangeScaler);
	else if (Interval > (125e3 * FreqScale)) 
	    MeasInterval = (8e-3 * RangeScaler);
	else if (Interval > (12.5e3 * FreqScale))
	    MeasInterval = ( 80e-3 * RangeScaler);
	else
	    MeasInterval = (800e-3 * RangeScaler);

	for (counter = 0; counter < arraySize; counter++)
	    if (MeasInterval < (EVe_FrequencyLookup[counter].range * RangeScaler))
		break;
	// debug purpose shmem bit
	TR_DEBUG3(MEASURE_FREQUENCY, BIT_12, 0, "EVe_Frequency::Execute(Max freq = %g, MeasInterval = %g, counter = %d", Interval, MeasInterval, counter);
    }
    // Advanced mode (User can select best resolution vs fast test time)
    else {
	UsePrescaler = ( Interval > EVe_FREQ_PRESCALER_F ? TRUE : FALSE );
	// select the range to use
	for (counter = arraySize; counter > 0;) {
	    counter--;   // decrement first to set index value to max[arraySize - 1]
	    TesterSampleNo = ( UsePrescaler ? (int32)(Interval * EVe_FrequencyLookup[counter].range * RangeScaler * 0.8 / EVe_FREQ_PRESCALER_V)
                                            : (int32)(Interval * EVe_FrequencyLookup[counter].range * RangeScaler * 0.8) );
	    if ((SigDuration >= EVe_FrequencyLookup[counter].range) && (TesterSampleNo < (int32)pow(2.0,20)))
		break;
	}
	// assign range value for freq calc.
	MeasInterval = EVe_FrequencyLookup[counter].range * RangeScaler * 0.8;
	// debug purpose shmem bit
	TR_DEBUG6(MEASURE_FREQUENCY, BIT_12, 0, 
		  "EVe_Frequency::Execute(Max freq = %g, SampleSize = %d, SigDuration = %g, TesterSampleNo = %d, counter = %d, MeasInterval = %g",
		  Interval, SampleSize, SigDuration, TesterSampleNo, counter, MeasInterval);
    }

    // Return Gate time and Resolution
    GateTime = MeasInterval; Resolution = 1 / MeasInterval;

    // Select the dcomp as well as prescaler if selected
    evReg.Write (CBALL, 0, 3);
    evReg.Write (TSFREQM, 0, EVe_FREQ_RESET);
    (UsePrescaler) ? evReg.Write (SETUP, 0, EVe_FREQ_PRESCALER_ON) : evReg.Write (SETUP, 0, EVe_FREQ_PRESCALER_OFF);
    evReg.Write (CBALL, 0, 2);

    ev_FreqPhaseT Sort;
    Sort.Init();
    TPAPinIterator PLoop(PinDef);
    while((Pin = PLoop.Next()) != TR_NULL_PIN){
	TPASinglePinIterator SLoop(Pin);
	while((Channel = SLoop.Next()) != TR_NULL_PIN){	
	    if (Channel < MAX_TESTER_PINS)
		Sort.Add ((int)Channel, (int)SLoop.GetSite());
	}
    }

    if (Sort.NPhases >= EVe_MAX_NUM_PHASES)
	Sort.ReSort();

    for (int phase = 0; phase < Sort.NPhases; phase++) {   /* program DCOMP */
    	if (Sort.NPhases >= EVe_MAX_NUM_PHASES) {
	    evReg.Write (CBALL, 0, 3);
	    evReg.Write (TSFREQM, 0,  ((0x10) | (phase & 3)));
	    evReg.Write (CBALL, 0, 2);
    	}
    	else {
	    for (jj = 0; jj < Sort.Num[phase]; jj++) {
		evReg.Write (TSFREQM, Sort.Arr[phase][jj].TPin,  ((0x10) | (Sort.Arr[phase][jj].TPin & 0x3)));	
	    }
    	}

	if (PeriodMode == EXTERNAL) {   /* make an all pin measurement for this phase */
	    TR_DEBUG2 (MEASURE_FREQUENCY, BIT_8, 0, "EVe_Frequency::Execute: ASync phase %d, bits 0x%X", phase, EVe_FrequencyLookup[counter].async_bits);
	    // Start measurement, not triggered by pattern:
	    evReg.Write (CBALL, 0, 3);
	    evReg.Write (TSFREQM, 0, EVe_FrequencyLookup[counter].async_bits);
	    evReg.Write (TSFREQM, 0, EVe_FREQ_ASYNC_ENABLE);
	    evReg.Write (CBALL, 0, 2);
	    ev_delay (EVe_FrequencyLookup[counter].range * RangeScaler);
	}
	else {
	    TR_DEBUG2 (MEASURE_FREQUENCY, BIT_8, 0, "EVe_Frequency::Execute: Sync phase %d, bits 0x%X", phase, EVe_FrequencyLookup[counter].sync_bits);
	    // Execute Pattern
	    evReg.Write (CBALL, 0, 3);
	    evReg.Write (TSFREQM, 0, EVe_FrequencyLookup[counter].sync_bits);
	    evReg.Write (CBALL, 0, 2);
		
	    unsigned32 pmdg_value = EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF;
	    unsigned tssmode_value = OverrideFails ? EVr_SET_IGN_ALL_FAIL : EVr_RST_IGN_ALL_FAIL;
	    ev_ExecutePatterns (pmdg_value, EV_MAX_LOG_SIZE_VALID, tssmode_value);
	    ev_ResolveBusyLoop ();
	    while ((evReg.Read (IGTSMD, 0) & EVr_AC_CONT_FLAG) && !ev_tpa_pause_flag) {
		ev_delay (EVe_FrequencyLookup[counter].range * RangeScaler);
		evReg.Write (IGTSMD, 0, EVr_AC_RESET_CONT_FLAG); // for hardware compatibility
		ev_ResolveBusyLoop ();
	    }
	}
	    
  	for (jj = 0; jj < Sort.Num[phase]; jj++) {
	    NumberOfPulses = evReg.Read (TSFREQC, Sort.Arr[phase][jj].TPin);
	    if (NumberOfPulses & EVe_GATE_ACTIVE) {
		while (((NumberOfPulses & EVe_GATE_ACTIVE) == EVe_GATE_ACTIVE) && 
		       ((NumberOfPulses & EVe_MEASURE_OVERFLOW) != EVe_MEASURE_OVERFLOW) && 
		       !ev_tpa_pause_flag)
		    NumberOfPulses = evReg.Read (TSFREQC, Sort.Arr[phase][jj].TPin);
	    }
	    
	    TR_DEBUG3 (MEASURE_FREQUENCY, BIT_4, 0, "EVe_Frequency::Execute: Channel %3d, Count %d, Number of pulses = %d", 
		       Sort.Arr[phase][jj].TPin, evReg.Read (TSTCA, 0), NumberOfPulses);
	    
	    if (tr_sp->hwp_to_reg_sim) {
	        MeasVal[Sort.Arr[phase][jj].TPin] = EVe_simulated_user_result;
	    }
	    else {
	      if ((NumberOfPulses & EVe_MEASURE_OVERFLOW) != 0)   // Overflow
		  MeasVal[Sort.Arr[phase][jj].TPin] = TR_NO_FLOAT;
	      else {
		  NumberOfPulses &= EVe_MEASURE_VALID_BITS;
		  if (NumberOfPulses < 3)   // Underflow
		      MeasVal[Sort.Arr[phase][jj].TPin] = 0.0;
		  else {
		      NumberOfPulses = (UsePrescaler ? NumberOfPulses * EVe_FREQ_PRESCALER_V : NumberOfPulses);
		      MeasVal[Sort.Arr[phase][jj].TPin] = NumberOfPulses / MeasInterval;
		      PulseData[Sort.Arr[phase][jj].TPin] = NumberOfPulses;  // for debug return value
		  }
	      }
	    }
	    Measurement[Sort.Arr[phase][jj].Site] = MeasVal[Sort.Arr[phase][jj].TPin];
	    
	    TR_DEBUG2 (MEASURE_FREQUENCY, BIT_4, 0, "EVe_Frequency::Execute: Channel = %d, Measurement = %g", 
		       Sort.Arr[phase][jj].TPin, MeasVal[Sort.Arr[phase][jj].TPin]);
	    
	    if (Action == TEST) { // Make Pass/Fail decisions on individual channels
		// get the parameters for this site
		low_limit  = Lo_Lim.GetValue(Sort.Arr[phase][jj].Site);
		high_limit = Hi_Lim.GetValue(Sort.Arr[phase][jj].Site);
		
		ResultAttr[Sort.Arr[phase][jj].TPin] = TRUE; // default to PASS
		if (F_SPECIFIED(low_limit))
		    if (Measurement[Sort.Arr[phase][jj].Site] < low_limit) {
			ResultAttr[Sort.Arr[phase][jj].TPin] = FALSE;
		    }
		if (F_SPECIFIED(high_limit))                   
		    if (Measurement[Sort.Arr[phase][jj].Site] > high_limit) {
			ResultAttr[Sort.Arr[phase][jj].TPin] = FALSE;
		    }
	    }  // end if TEST		
	} // end of for(jj = 0; ...) loop
    }
    // Update the site Pass/Fail information based on each channels.
    // This update is out of the phase loop to handle the case
    // that all sites share the same channel.
    PLoop.SetPgid(PinDef);
    while((Pin = PLoop.Next()) != TR_NULL_PIN){
	TPASinglePinIterator SLoop(Pin);
	while((Channel = SLoop.Next()) != TR_NULL_PIN){	
	    if (Channel < MAX_TESTER_PINS) {
		if (ResultAttr[Channel] == FALSE)
		    Result[(int)SLoop.GetSite()] = FALSE;
	    }
	}
    }

    evReg.Write (CBALL, 0, 3);
    evReg.Write (TSFREQM, 0, EVe_FREQ_RESET);
    evReg.Write (SETUP, 0, 0x10000); // Turn DCOMP bit OFF
    evReg.Write (CBALL, 0, 2);

    RTTS_TRACE0(MEASURE_FREQUENCY,"EVe_Frequency::Execute() complete");

} // End of Execute
#endif  //  TPA
