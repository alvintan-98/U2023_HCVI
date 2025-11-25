//==============================================================================
// APPS_MOD.cpp (User function)
//
//	void NEW_FUNC_user_init(test_function& func)
//	void NEW_FUNC(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

// !!!! User #includes and externs can be placed between the comments
// !!!!
//#include <PrivateLib.h>

#include "APPS_MOD.h"
// *************************************************************************

//int		ActiveSites[256];

char module_project_path[180]	= "";
char module_pattern_dir[40]		= {"Data_Files\\Patterns\\"};
char module_pattern_path[220]	= "";
char module_savefile_dir[40]	= {"Data_Files\\SaveFile_Dir\\"};

double PI = 3.14159265359;

TimeMarker_t	tstart0, tstart1, tstart2; 
TimeValue_t		tdelta0, tdelta1, tdelta2;
double 	cummtimer0, cummtimer1, cummtimer2;

void InitializeDeviceNumber()
{
long temp;
SYSTEMTIME lt;
GetLocalTime(&lt);
	temp = lt.wDay*10e3 + lt.wHour*100 + lt.wMinute;
	START_SERIALIZATION
		UF.DataLog.SetSerialNumber(SiteI, temp++); // for verify, set device serial number from tester
	END_SERIALIZATION
}
int GetActiveSiteCount()
{
	int		NumActiveSites = 0;


	START_SERIALIZATION;
		NumActiveSites++;
	END_SERIALIZATION

	return(NumActiveSites);

}

// *************************************************************************
void GetActiveSites(int ActiveSites[256] )
{
	int		NumActiveSites = 0,
			SiteCount	= 0;
	int		Sites[256] = {0};

	UF.Site.GetSiteCount(SiteCount);	// Get Total Site count in RM

	START_SERIALIZATION;
		NumActiveSites++;
		ActiveSites[SiteI-1] = SiteI;
		Sites[SiteI-1] = SiteI;
		//ActiveSites.set_site_pin_sample_value(SiteI, pin.VDD_ANAF, SiteI, &temp_hi);
	END_SERIALIZATION

	
	//return(Sites);

}
// ************************************************************************* 
void PrintBinary(long Val)
{
	long	num, rem, base = 1, bin =0, num1s = 0;

	num = Val;
	
	while ( num > 0)
	{
		rem = num % 2;
		if (rem == 1)		// To count number of 1's
			num1s++;
		bin = bin + rem * base;
		num = num / 2;
		base = base * 10;	// Increment to next location binary value
	}

	printf("\n %d %x %ld %i\n", Val, Val, bin, num1s);

}
// ************************************************************************* 
void SaveFile(char filename[32], msDouble& DataArray)
{

	char		savefile_path[220]		= "";
	char		savefile_name[250]		= "";

	UF.FlowManagement.GetProjectDirectoryLocation(module_project_path, 180);
	strcpy(savefile_path, module_project_path);
	strcat(savefile_path, module_savefile_dir);

	strcat(savefile_name, savefile_path);
	strcat(savefile_name, filename);

	DataArray.SaveToFile(savefile_name);

}
// ************************************************************************* 
void SaveFileMSWave(char filename[32], msWaveForm &WaveDataArray)
{

	char		savefile_path[220]		= "";
	char		savefile_name[250]		= "";

	UF.FlowManagement.GetProjectDirectoryLocation(module_project_path, 180);
	strcpy(savefile_path, module_project_path);
	strcat(savefile_path, module_savefile_dir);

	strcat(savefile_name, savefile_path);
	strcat(savefile_name, filename);

	WaveDataArray.SaveToFile(savefile_name);

}
// *************************************************************************
void Load_WaveformFile(int load_pins, UINT32 NUM_Samples, char waveform_name[80])
{
//	int ppg = pin_group.HR_P_CH1_CH2;  // pin_group.HR_P_CH1_CH2 or pin.HR_CH1P or pin.HR_CH2P
	bool rc;
	char err[256];

	msWaveForm mswf(load_pins, NUM_Samples, RRECT, "waveform");

	if ( load_pins < 0 ) {
		int pin;

		// load the waveform into each member of the group
		for ( int site = FIRST_SITE; site <= LAST_SITE; ++site ) {
			for(unsigned int PinIndx = 0; PinIndx < mswf.get_pin_count(); PinIndx++) {
				rc = mswf.GetPinIDByPinIndex(PinIndx, pin);
				if ( false == rc ) {
					ms_Get_Last_Error(err, sizeof(err));
					MessageBox(0, err, "Load Waveform Error", 0);
				} else {
					rc = mswf.LoadFromFile(site, pin, waveform_name);
					if ( false == rc ) {
						ms_Get_Last_Error(err, sizeof(err));
						MessageBox(0, err, "Load Waveform Error", 0);
					}
				}
			}
		}
	} else {
		// load the waveform for the specified pin
		for ( int site = FIRST_SITE; site <= LAST_SITE; ++site ) {
			rc = mswf.LoadFromFile(site, load_pins, waveform_name);
			if ( false == rc ) {
				ms_Get_Last_Error(err, sizeof(err));
				MessageBox(0, err, "Load Waveform Error", 0);
			}
		}
	}

	hw.awg->load_waveform(load_pins, mswf);
}
// *************************************************************************
void DigitizerNotComplete(int TestPins, msUInt captured_results)
{


	char Name[256], TName[256];
	unsigned int Samples;
	int ChanCheck, NumPins;	
	
	for(int site = FIRST_SITE; site <= LAST_SITE; site++){
			if(UF.Site.IsSiteActive(site)){
				UF.Common.GetGroupPinCount(TestPins, NumPins);
				for (int pinloop = 0; pinloop<NumPins; pinloop++){
					UF.Common.GetGroupPinMemberIndex(TestPins,pinloop,ChanCheck);
					UF.Common.GetPinName(ChanCheck,16,Name);
					sprintf(TName, " %s:  Digitizer capture not complete",Name);
					UF.Common.InfoMessage(TName);
					captured_results.get_site_pin_sample_value(site, ChanCheck, 0, &Samples);
					printf("\n %s %d \n", "Digitizer capture not complete; Samples remaining =", Samples);
				}
			}
		}
}
// *************************************************************************
void StartPrintTimer(bool startit, int timernum, char testname[128], bool printit)
{

	double printdelta, printcumm;

	//tstart0 = UF.Timer.GetTimeMarker(0);	// Start timer 
	//tdelta0  = UF.Timer.ElapsedTime(tstart1);

	if (startit){
		if (timernum == 1){
			tstart1 = UF.Timer.GetTimeMarker(1);	// Start timer 1
			cummtimer1 = 0.0;
		}
		else if (timernum == 2){
			tstart2 = UF.Timer.GetTimeMarker(2);	// Start timer 2
			cummtimer2 = 0.0;
		}
		else if (timernum == 0){
			tstart0 = UF.Timer.GetTimeMarker(0);	// Start timer 0
			cummtimer0 = 0.0;
		}
		else{
			if (printit) {
				printf("\n %s \n", testname);		// Flush the printscreen with you title
			}
		}
	}
	else{

		if (timernum == 1){
			tdelta1  = UF.Timer.ElapsedTime(tstart1);
			printdelta = tdelta1 + timernum;
			cummtimer1 = cummtimer1 + printdelta;
			printcumm = cummtimer1;
			tstart1 = UF.Timer.GetTimeMarker(1);	// Start timer 1 
		}
		else if (timernum == 2){
			tdelta2  = UF.Timer.ElapsedTime(tstart2);
			printdelta = tdelta2 + timernum;
			cummtimer2 = cummtimer2 + printdelta;
			printcumm = cummtimer2;
			tstart2 = UF.Timer.GetTimeMarker(2);	// Start timer 2
		}
		else {
			tdelta0  = UF.Timer.ElapsedTime(tstart0);
			printdelta = tdelta0;
			cummtimer0 = cummtimer0 + printdelta;
			printcumm = cummtimer0;
			tstart0 = UF.Timer.GetTimeMarker(0);	// Start timer 0
		}

		if (printit) {
			printf("\n %s %d %s %s %f %s %f \n", "Timer #", timernum, testname, " = ", printdelta, "cummulative = ",printcumm);
		}
	}
}
// *************************************************************************


// *************************************************************************

msDouble DDPMeasFreq(int TestPin, double aptime, double expfreq, char patternfile[250], char startlabel[32], char stoplabel[32], int stoplabeloffset, double tmutimeout, msInt& dtmustatus)
{

	msDouble		MeasuredFreq(TestPin);
	int				active_sites[4 + 1],
					site;
	START_SERIALIZATION
		active_sites[SiteI] = UF.Site.IsSiteActive(SiteI);
	END_SERIALIZATION

	DTMU_ARM_HANDLE	hDTMU_Arm;

	//fixes FBGAIN osc from being loaded. enable() tristates i2c bus and that causes FBGAIN to be loaded
	//hw.ddp->set_pin_control(pin_group.I2C_PINS,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);	//site 3 FBGAIN good

	START_SERIALIZATION; 
	//UF.Site.EnableAllSites();//re-establish for each site loop
	for (site = 1; site <= 4; site++)
		if (active_sites[site] == 1) {
			UF.Site.EnableSite(site);
		}
		hw.ddp->enable();			//disables masking of failures on mapped pins.
		UF.Site.DisableSite(SiteI);
		hw.ddp->disable();			//will apply to active ddp sites - mask fails, hiz, load state off
		UF.Site.EnableSite(SiteI);
		if (SiteI == 1){
			UF.Site.DisableSite(2);
			UF.Site.DisableSite(3);
			UF.Site.DisableSite(4);
		}else if (SiteI == 2){
			UF.Site.DisableSite(1);
			UF.Site.DisableSite(3);
			UF.Site.DisableSite(4);
		}else if (SiteI == 3){
			UF.Site.DisableSite(1);
			UF.Site.DisableSite(2);
			UF.Site.DisableSite(4);
		}else if (SiteI == 4){
			UF.Site.DisableSite(1);
			UF.Site.DisableSite(2);
			UF.Site.DisableSite(3);
		}
		hw.ddp->enable(); //will apply to active ddp sites 

		//dtmustatus = hw.ddp->reset_dtmu();

		//7. meas freq ---------------
		aptime = 100e-6;//sys calcs # of pulses (100us/100ns = 100)pulses expected over aperture (gate) time
		hw.ddp->dtmu_arm_immediate(hDTMU_Arm); 
		//hw.ddp->start_pattern(patternfile,startlabel);
		hw.ddp->dtmu_measure_frequency(TestPin,aptime,expfreq,hDTMU_Arm,patternfile,startlabel,stoplabel,stoplabeloffset,tmutimeout,MeasuredFreq,dtmustatus);
		UF.Timer.Delay(0);
		//////////////////////////////////////////////////////////////////////////////////////////////////
		//0  DTMU_NOT_AVAILABLE  Measured time values are not available.  
		//1  DTMU_MEASUREMENT_OK = DTMU_NO_ERROR_DETECTED  No timeout has occurred: the results are valid.  
		//2  DTMU_NOT_ARMED  No ARM has occurred: gets 0.0 for the results.  
		//3  DTMU_NOT_STARTED  No START has occurred: gets 0.0 for the results.  
		//4  DTMU_NOT_STOPPED  No STOP has occurred: gets 999.999 for the results.  
		//5  DTMU_OVERFLOW  Measured time values overflow.  
		//6  DTMU_UNDERFLOW  Measured time values underflow.  
		//////////////////////////////////////////////////////////////////////////////////////////////////
		//set up for next site
		for (site = 1; site <= 4; site++){
			if (active_sites[site] == 1) 
				UF.Site.EnableSite(site);
		}
			//UF.Site.EnableAllSites();
		//hw.ddp->set_pin_control(pin_group.I2C_PINS,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);	//site 3 FBGAIN good
		hw.ddp->enable();
			
	END_SERIALIZATION	// Next site

	return (MeasuredFreq);
}
// ************************************************************************* 
msDouble DDPMeasPropDelay(int StartTestPin, int StopTestPin, double maxtime, double expfreq, char patternfile[250], char startlabel[32], char stoplabel[32], int stoplabeloffset, double tmutimeout, msInt& dtmustatus)
{

	int				active_sites[4 + 1],
					site;	
	msDouble		MeasuredDelay(StartTestPin);

	double			stop_holdoff;
	DTMU_ARM_HANDLE			hDTMU_Arm;
	DTMU_TRIGGER_HANDLE		hDTMU_Start;
	DTMU_TRIGGER_HANDLE		hDTMU_Stop;
	COMPARATOR_ID_e			cID = VOH; //enums available: VOH (high comparator), VOL (low comparator)
	SLOPE_e					slope = SLOPE_POSITIVE;

	START_SERIALIZATION
		active_sites[SiteI] = UF.Site.IsSiteActive(SiteI);
	END_SERIALIZATION

	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_start(StartTestPin, cID, slope, hDTMU_Start); //HI COMP (VOH) to start
	slope = SLOPE_NEGATIVE;
	hw.ddp->dtmu_stop(StopTestPin, cID, slope, hDTMU_Stop); //HI COMP (VOH) to start

	stop_holdoff = 0e-6;

/*	hw.ddp->set_drive_timing(pin.SCL,patternfile,"gd_i2c_leadin",2010e-2, 12000e-2);
	hw.ddp->set_drive_timing(pin.SCL,patternfile,"gd_i2c_stop",0e-9, 12000e-2);
	hw.ddp->set_pin_control(pin_group.I2C_PINS,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	hw.ddp->set_pin_control(pin.FBSENSE,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
*/	
	START_SERIALIZATION;          
		for (site = 1; site <= 4; site++)
			if (active_sites[site] == 1) 
				UF.Site.EnableSite(site);
		//UF.Site.EnableAllSites();//re-establish for each site loop
		hw.ddp->enable();		 //disables masking of failures on mapped pins.
		UF.Site.DisableSite(SiteI);
		hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
		UF.Site.EnableSite(SiteI);
		if (SiteI == 1){
			UF.Site.DisableSite(2);
			UF.Site.DisableSite(3);
			UF.Site.DisableSite(4);
		}else if (SiteI == 2){
			UF.Site.DisableSite(1);
			UF.Site.DisableSite(3);
			UF.Site.DisableSite(4);
		}else if (SiteI == 3){
			UF.Site.DisableSite(1);
			UF.Site.DisableSite(2);
			UF.Site.DisableSite(4);
		}if (SiteI == 4){
			UF.Site.DisableSite(1);
			UF.Site.DisableSite(2);
			UF.Site.DisableSite(3);
		}
		hw.ddp->enable(); //will apply to active ddp sites 
/*		hw.ddp->set_drive_timing(pin.SCL,patternfile,"gd_i2c_leadin",2010e-2, 12000e-2);
		hw.ddp->set_drive_timing(pin.SCL,patternfile,"gd_i2c_stop",0e-9, 12000e-2);
		hw.ddp->set_pin_control(pin_group.I2C_PINS,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
		hw.ddp->set_pin_control(pin.FBSENSE,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
*/

		dtmustatus = hw.ddp->reset_dtmu();
//		aptime = 100e-6;//sys calcs # of pulses (100us/100ns = 100)pulses expected over aperture (gate) time
		hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
		hw.ddp->dtmu_measure_interval(hDTMU_Start,hDTMU_Stop,stop_holdoff,maxtime,hDTMU_Arm,patternfile,startlabel,stoplabel,stoplabeloffset,tmutimeout,MeasuredDelay,dtmustatus);
		UF.Timer.Delay(0);
					//////////////////////////////////////////////////////////////////////////////////////////////////
					//0  DTMU_NOT_AVAILABLE  Measured time values are not available.  
					//1  DTMU_MEASUREMENT_OK = DTMU_NO_ERROR_DETECTED  No timeout has occurred: the results are valid.  
					//2  DTMU_NOT_ARMED  No ARM has occurred: gets 0.0 for the results.  
					//3  DTMU_NOT_STARTED  No START has occurred: gets 0.0 for the results.  
					//4  DTMU_NOT_STOPPED  No STOP has occurred: gets 999.999 for the results.  
					//5  DTMU_OVERFLOW  Measured time values overflow.  
					//6  DTMU_UNDERFLOW  Measured time values underflow.  
					//////////////////////////////////////////////////////////////////////////////////////////////////

		//set up for next site
		for (site = 1; site <= 4; site++)
			if (active_sites[site] == 1) 
				UF.Site.EnableSite(site);
		//UF.Site.EnableAllSites();
		hw.ddp->enable();
 
	END_SERIALIZATION	// Next site

	return (MeasuredDelay);

}
// ************************************************************************* 
msDouble DDPMeasRiseFall(int TestPin, RiseFallTime RiseFall, double aptime, double exptime, char patternfile[250], char startlabel[32], char stoplabel[32], int stoplabeloffset, double tmutimeout, msInt& dtmustatus)
{

	int				active_sites[4 + 1],
					site;	
	msDouble		MeasuredRiseFall(TestPin);
	double			max_time, stop_holdoff;

//	msBool			cState(pin.SDA); 

 	PATTERN_EXECUTION_STATE_e	exec;
	DTMU_ARM_HANDLE				hDTMU_Arm;
	DTMU_TRIGGER_HANDLE			hDTMU_Start;
	DTMU_TRIGGER_HANDLE			hDTMU_Stop;

	SLOPE_e						dtmu_slope_p;
	SLOPE_e						dtmu_slope_n;
	COMPARATOR_ID_e				cID; //enums available: VOH (high comparator), VOL (low comparator)

	START_SERIALIZATION
		active_sites[SiteI] = UF.Site.IsSiteActive(SiteI);
	END_SERIALIZATION

		START_SERIALIZATION;          
		for (site = 1; site <= 4; site++)
			if (active_sites[site] == 1) 
				UF.Site.EnableSite(site);
				//UF.Site.EnableAllSites();//re-establish for each site loop
				hw.ddp->enable();		 //disables masking of failures on mapped pins.
				UF.Site.DisableSite(SiteI);
				hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
				UF.Site.EnableSite(SiteI);
				if (SiteI == 1){
					UF.Site.DisableSite(2);
					UF.Site.DisableSite(3);
					UF.Site.DisableSite(4);
				}else if (SiteI == 2){
					UF.Site.DisableSite(1);
					UF.Site.DisableSite(3);
					UF.Site.DisableSite(4);
				}else if (SiteI == 3){
					UF.Site.DisableSite(1);
					UF.Site.DisableSite(2);
					UF.Site.DisableSite(4);
				}else if (SiteI == 4){
					UF.Site.DisableSite(1);
					UF.Site.DisableSite(2);
					UF.Site.DisableSite(3);
				}

				hw.ddp->enable(); //will apply to active ddp sites 
				dtmustatus = hw.ddp->reset_dtmu();
				max_time = 50e-9;//1e-3;//800e-9;//80e-9;

				hw.ddp->stop();//jic
				hw.ddp->get_pattern_execution_state(exec);//just check'n

				if (RiseFall == RISETIME){
					hw.ddp->dtmu_arm_pattern(hDTMU_Arm); 
					hw.ddp->dtmu_measure_rise_time(TestPin,max_time,hDTMU_Arm,patternfile,startlabel,stoplabel,stoplabeloffset,tmutimeout,MeasuredRiseFall,dtmustatus);
					hw.ddp->get_pattern_execution_state(exec);
				}else{//FALLTIME
					hw.ddp->dtmu_arm_pattern(hDTMU_Arm); 
					MeasuredRiseFall.set_site_pin_sample_value(SiteI,TestPin,0,0);//init MeasuredRiseFall for debug
					hw.ddp->dtmu_measure_fall_time(TestPin,max_time,hDTMU_Arm,patternfile,startlabel,stoplabel,stoplabeloffset,tmutimeout,MeasuredRiseFall,dtmustatus);
					hw.ddp->get_pattern_execution_state(exec);
				}
				//----------------------------------------------------
				//---------- Building Block DTMU Methods -------------
				//----------------------------------------------------
				//measure rise time arm pattern
				double			p_time = 1e-6*100;//pattern run time 
				dtmu_slope_p	= SLOPE_POSITIVE;
				dtmu_slope_n	= SLOPE_NEGATIVE;
				stop_holdoff	= 0;

				max_time	 = 50e-9;
				stop_holdoff = 0;//100e-9;//10e-9;

				if (RiseFall == RISETIME){
					hw.ddp->dtmu_arm_pattern(hDTMU_Arm); 

					cID = VOL; //use the high comparator to drive dtmu
					hw.ddp->dtmu_start(TestPin, cID, dtmu_slope_p, hDTMU_Start); //use LO COMP (VOL) to start

					cID = VOH;//hi comparator
					hw.ddp->dtmu_stop (TestPin, cID, dtmu_slope_p, hDTMU_Stop);  //use HI COMP (VOH) to stop

					hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_time,stop_holdoff);

					hw.ddp->start_pattern(patternfile,startlabel); 
					hw.ddp->dtmu_read(p_time,MeasuredRiseFall,dtmustatus);
				}else{ //FALLTIME arm pattern =================
					cID = VOH;//hi comparator
					hw.ddp->dtmu_start(TestPin, cID, dtmu_slope_n, hDTMU_Start);  //use HI COMP (VOH) to start

					cID = VOL;//low comparator
					hw.ddp->dtmu_stop (TestPin, cID, dtmu_slope_n, hDTMU_Stop);   //use LO COMP (VOL) to stop

					hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_time,stop_holdoff);
					hw.ddp->dtmu_arm_pattern(hDTMU_Arm); 

					hw.ddp->start_pattern(patternfile,startlabel); 
					hw.ddp->dtmu_read(p_time, MeasuredRiseFall, dtmustatus);
					//MeasuredRiseFall.set_site_pin_sample_value(SiteI, TestPin, 0,0);
				}
				UF.Timer.Delay(0e-3);

				UF.Timer.Delay(0);
				//set up for next site
				for (site = 1; site <= 4; site++)
					if (active_sites[site] == 1) 
						UF.Site.EnableSite(site);
				//UF.Site.EnableAllSites();
				hw.ddp->enable();
 			END_SERIALIZATION	// Next site
			//////////////////////////////////////////////////////////////////////////////////////////////////
			//0  DTMU_NOT_AVAILABLE  Measured time values are not available.  
			//1  DTMU_MEASUREMENT_OK = DTMU_NO_ERROR_DETECTED  No timeout has occurred: the results are valid.  
			//2  DTMU_NOT_ARMED  No ARM has occurred: gets 0.0 for the results.  
			//3  DTMU_NOT_STARTED  No START has occurred: gets 0.0 for the results.  
			//4  DTMU_NOT_STOPPED  No STOP has occurred: gets 999.999 for the results.  
			//5  DTMU_OVERFLOW  Measured time values overflow.  
			//6  DTMU_UNDERFLOW  Measured time values underflow.  
			//////////////////////////////////////////////////////////////////////////////////////////////////

	return (MeasuredRiseFall);

}
// *************************************************************************

msDouble DCVI_lsearch(int InputTestPin, int OutputTestPin, double SourcePinClamp, char patternfile[250], char startlabel[32], bool DCVIMode, double st, double sp, double stp, double WaitTime, double WaitTimeFirstStep, bool restore) 
{
/*Public Function DCVI_lsearch(tpin As String, PATT As String, label As String, ByVal mode As tlDCVIMode, st As Variant, sp As Variant, stp As Double, _
                             Optional Restore As Boolean = False, Optional WAIT_TIME As Double = 0.001, Optional WaitTimeFirstStep As Double = 0.05) As PinListData*/

	char			module_pattern_path[220] = "";
	char			module_pattern_file[250] = "";
	bool			inc;
	int				loop_count,
					NumActiveSites	= 0,
					SitesDone		= 0,
					SiteNotFinished	= 0,
					Pass			= true;
	unsigned int	FailCount		= 99;
	double			seeker			= 0;

	msInt			f_flag(OutputTestPin),
					SiteStatus;
	msUInt			fcount(OutputTestPin);
	msDouble		SearchResult(InputTestPin);

	// inc = IIf(stp > 0, True, False)
	if (stp > 0)
		inc = true;
	else
		inc = false;

	NumActiveSites = GetActiveSiteCount();	//how many sites are active
   
    //thehdw.Digital.Patterns.Pat(PATT).Load
	UF.FlowManagement.GetProjectDirectoryLocation(module_project_path, 180);
	// For Patterns
	strcat(module_pattern_path, module_project_path);
	strcat(module_pattern_path, module_pattern_dir);

	strcpy(module_pattern_file, module_pattern_path);
	strcat(module_pattern_file, patternfile);

	seeker = st;
    loop_count = 0;

	do {
		if (DCVIMode){		// Current Mode
			hw.vi->set_dc(InputTestPin, SourcePinClamp, SourcePinClamp,  seeker, sp * 1.1);
			//hw.vi->set_dc(InputTestPin, SourcePinClamp, SourcePinClamp, st + (loop_count*stp) , sp * 2.0);
		}else{				// Voltage Mode
			hw.vi->set_dc(InputTestPin, seeker, sp * 2.0, SourcePinClamp, SourcePinClamp);
		}
        if (loop_count == 0)
			UF.Timer.Delay(WaitTimeFirstStep);	// Wait longer on first setup because this may be a big voltage jump        
	
		UF.Timer.Delay(WaitTime);

        if (restore){								// Restore DCVI to search start value
			UF.Timer.Delay(WaitTime);
        }	// End If restore
		
		hw.ddp->run_pattern(module_pattern_file,startlabel, 1e-3);
		hw.ddp->get_pin_fail_count(fcount);		// Pattern Fail count

        START_SERIALIZATION;	// For Each site In TheExec.Sites
			SiteStatus.get_site_pin_sample_value(SiteI,pin.DummyPin, 0, &SiteNotFinished);//-->
			//MeasFreq.set_site_pin_sample_value(2, pin.FBGAIN, 0, 9e6);

			if (SiteNotFinished == false){	 			
				fcount.get_site_pin_sample_value(SiteI, OutputTestPin, 0, &FailCount);//-->
				//FailCount =0;
				if (FailCount == 0)	{ // (Pass)
					UF.Timer.Delay(0);
					// Threshold not found, so keep searching
					if (inc == true){
						UF.Timer.Delay(0);
						//seeker = seeker + stp;
					}else{
						UF.Timer.Delay(0);
						// seeker = IIf((seeker + stp) > sp, seeker + stp, sp)
 						//seeker = seeker + stp;
					}
				}else{		// threshold found
 					SearchResult.set_site_value(SiteI, seeker);//<--
 					SiteStatus.set_site_value(SiteI, true);//<--
					SitesDone++;
				}
			}
		END_SERIALIZATION	// Next site
		seeker = seeker + stp;
        loop_count = loop_count + 1;
	}
	while ((SitesDone < NumActiveSites) && (fabs(seeker) <= fabs(sp)));	    // Loop While not_done                   

    // Set DCVI_lsearch = seeker 
	return(SearchResult);

/*
	inc = IIf(stp > 0, True, False)
    
    Pass = GetActiveSites(not_done)   '' TRUE for every active site
	NumActiveSites = GetActiveSiteCount();	//how many sites are active
   
    thehdw.Digital.Patterns.Pat(PATT).Load
       
    loop_count = 0
    Do
        For Each site In TheExec.Sites
            If mode = tlDCVIModeVoltage Then
                thehdw.DCVI.PINS(tpin).Voltage = seeker
            Else
                thehdw.DCVI.PINS(tpin).Current = seeker
            End If
        Next site

        If loop_count = 0 Then thehdw.Wait (WaitTimeFirstStep) 'Wait longer on first setup because this may be a big voltage jump
        thehdw.Wait (WAIT_TIME)

        If Restore Then 'Restore DCVI to search start value
            For Each site In TheExec.Sites
                If mode = tlDCVIModeVoltage Then
                    thehdw.DCVI.PINS(tpin).Voltage = st
                Else
                    thehdw.DCVI.PINS(tpin).Current = st
                End If
            Next site
            thehdw.Wait (WAIT_TIME)
        End If

        thehdw.Digital.Patterns.Pat(PATT).Run (label)

        For Each site In TheExec.Sites
            Pass = thehdw.Digital.Patgen.PatternBurstPassed(site)

            not_done = IIf((seeker = sp) And CInt(not_done Or 2 ^ CInt(site)), CInt(not_done And Not 2 ^ CInt(site)), CInt(not_done Or 2 ^ CInt(site)))
            
            If ((Pass) And CInt(not_done Or 2 ^ CInt(site))) Then
                'Threshold not found, so keep searching
                If (inc) Then
                    seeker = IIf((seeker + stp) < sp, seeker + stp, sp)
                Else
                    seeker = IIf((seeker + stp) > sp, seeker + stp, sp)
                End If
            Else    'threshold found
                not_done = not_done And Not 2 ^ CInt(site)
                seeker = seeker - (stp * 0.5)   'Set final value to midpoint between last pass and fail values
            End If
        Next site
        loop_count = loop_count + 1
    Loop While not_done

    Set DCVI_lsearch = seeker
End Function*/
//	return(SearchResult);
}
// *************************************************************************

msDouble DCVI_bsearch(int InputTestPin, int OutputTestPin, double SourcePinClamp, char patternfile[250], char startlabel[32], bool DCVIMode, double st, double sp, long NumBits, double WaitTime, double FailedSearchVal, bool restore) 
{
// msDouble DCVI_lsearch(int InputTestPin, int OutputTestPin, double SourcePinClamp, char patternfile[250], char startlabel[32], bool DCVIMode, double st, double sp, double stp, double WaitTime, double WaitTimeFirstStep, bool restore) 

	//Public Function DCVI_bsearch(tpin As String, PATT As String, label As String, ByVal mode As tlDCVIMode, ByVal st As Double, ByVal sp As Double, ByVal num_bits As Long, _
	//Restore As Boolean = False, Optional ByVal WAIT_TIME As Double = 0.001, Optional FailedSearchVal As Double = 0) As PinListData

	char		module_pattern_path[220]		= "";
	char		module_pattern_file[250]		= "";

	int 	PassDetect	= false,
			FailDetect	= false;

	int		loop_count,
			siteindex		= 0,
			NumActiveSites	= 0,
			SiteNotFinished	= 0,
			Pass			= true;

	long	bit_index;

	unsigned int	FailCount	= 99;

	double		seeker[5];

	msInt		f_flag(OutputTestPin),
				SiteStatus(OutputTestPin);
	msUInt		fcount(OutputTestPin);
	msDouble	SearchResult(InputTestPin);

	msBool		PassFound(OutputTestPin), //	= false,
				FailFound(OutputTestPin); //	= false;

/*
    Dim PassFound As New SiteBoolean
    Dim FailFound As New SiteBoolean

    Dim seeker As New PinListData
    Dim Pass As New SiteBoolean
    seeker.AddPin (tpin) */
	NumActiveSites = GetActiveSiteCount();	//how many sites are active
   
    //thehdw.Digital.Patterns.Pat(PATT).Load
	UF.FlowManagement.GetProjectDirectoryLocation(module_project_path, 180);
	// For Patterns
	strcat(module_pattern_path, module_project_path);
	strcat(module_pattern_path, module_pattern_dir);

	strcpy(module_pattern_file, module_pattern_path);
	strcat(module_pattern_file, patternfile);

	SiteStatus	= true;
	PassFound	= false;
	FailFound	= false;
	for (siteindex=1; siteindex<=4; siteindex++)
		seeker[siteindex] = st;
    loop_count = 0;
/*    
    thehdw.Digital.Patterns.Pat(PATT).Load
    PassFound = False
    FailFound = False
*/
    for (bit_index = 1; bit_index <= NumBits; bit_index++)
	{
        START_SERIALIZATION;	// For Each site In TheExec.Sites
//			SiteStatus.get_site_pin_sample_value(SiteI,pin.DummyPin, 0, &SiteNotFinished);//-->
//			if (SiteNotFinished == false){
			SiteStatus.get_site_pin_sample_value(SiteI,OutputTestPin, 0, &Pass);//-->
			if (Pass) // == true)
			{
                seeker[SiteI] = seeker[SiteI] + ((sp - st) / pow(2.0,bit_index));	// 2 ^ CDbl(bit_idx))
 				PassFound.set_site_value(SiteI, true);
			}
            else		// failed
			{
                seeker[SiteI] = seeker[SiteI] - ((sp - st) / pow(2.0,bit_index));
				FailFound.set_site_value(SiteI, true);
			}
			if (DCVIMode)		// Voltage Mode
				if (seeker[SiteI] < 1.0)
				{
					hw.vi->set_dc(InputTestPin, seeker[SiteI], 1.0,  SourcePinClamp, SourcePinClamp * 1.1);
				}
				else if (seeker[SiteI] < 3.0)
				{
					hw.vi->set_dc(InputTestPin, seeker[SiteI], 3.0,  SourcePinClamp, SourcePinClamp * 1.1);
				}
				else if (seeker[SiteI] < 5.0)
				{
					hw.vi->set_dc(InputTestPin, seeker[SiteI], 5.0,  SourcePinClamp, SourcePinClamp * 1.1);
				}
				else if (seeker[SiteI] < 10.0)
				{
					hw.vi->set_dc(InputTestPin, seeker[SiteI], 10.0,  SourcePinClamp, SourcePinClamp * 1.1);
				}
			else
			{
				hw.vi->set_dc(InputTestPin, SourcePinClamp, SourcePinClamp * 1.1,  seeker[SiteI], seeker[SiteI] * 1.1);
			}
		END_SERIALIZATION	// Next site

 		UF.Timer.Delay(WaitTime);

//        thehdw.Digital.Patterns.Pat(PATT).Run (label)
		hw.ddp->run_pattern(module_pattern_file,startlabel, 1e-3);
		hw.ddp->get_pin_fail_count(fcount);		// Pattern Fail count

        if (restore)
		{
 			if (DCVIMode)		// Voltage Mode
                //thehdw.DCVI.PINS(tpin).Voltage = st
				hw.vi->set_dc(InputTestPin, st, 5.0,  SourcePinClamp, SourcePinClamp * 1.1);
            else
 				hw.vi->set_dc(InputTestPin, SourcePinClamp, SourcePinClamp * 1.1,  st, st * 1.1);

  			UF.Timer.Delay(WaitTime);
		}
        
        START_SERIALIZATION;	// For Each site In TheExec.Sites
			fcount.get_site_pin_sample_value(SiteI, OutputTestPin, 0, &FailCount);//-->
			if (FailCount == 0) // (Pass)
			{
 				SiteStatus.set_site_value(SiteI, true);
			}
			else
 				SiteStatus.set_site_value(SiteI, false);
 			SearchResult.set_site_value(SiteI, seeker[SiteI]);
		END_SERIALIZATION	// Next site
    }	// Next bit_idx

   
    // Set seeker to dummy value if search failed
    START_SERIALIZATION;	// For Each site In TheExec.Sites
		PassFound.get_site_pin_sample_value(SiteI, OutputTestPin, 0, &PassDetect);
		FailFound.get_site_pin_sample_value(SiteI, OutputTestPin, 0, &FailDetect);
		if (!PassDetect || !FailDetect)
		{
           seeker[SiteI] = FailedSearchVal;
		}
	END_SERIALIZATION	// Next site   
    // Set DCVI_bsearch = seeker

	// End Function

// Original Code
/*    
    seeker = st
    Pass = GetActiveSites   '' TRUE for every active site. Required for initial setup.

    thehdw.Digital.Patterns.Pat(PATT).Load
    PassFound = False
    FailFound = False

    For bit_idx = 1 To num_bits
        For Each site In TheExec.Sites
            If Pass Then
                seeker = seeker + ((sp - st) / 2 ^ CDbl(bit_idx))
                PassFound = True
            Else    'failed
                seeker = seeker - ((sp - st) / 2 ^ CDbl(bit_idx))
                FailFound = True
            End If
            If mode = tlDCVIModeVoltage Then
                If seeker.PINS(tpin).Value < 0.5 Then
                    If thehdw.DCVI.PINS(tpin).VoltageRange <> 0.5 Then
                        thehdw.DCVI.PINS(tpin).Voltage = 0
                        thehdw.DCVI.PINS(tpin).VoltageRange = 0.5
                    End If
                ElseIf seeker.PINS(tpin).Value < 1 Then
                    If thehdw.DCVI.PINS(tpin).VoltageRange <> 1 Then
                        thehdw.DCVI.PINS(tpin).Voltage = 0
                        thehdw.DCVI.PINS(tpin).VoltageRange = 1
                    End If
                ElseIf seeker.PINS(tpin).Value < 2 Then
                    If thehdw.DCVI.PINS(tpin).VoltageRange <> 2 Then
                        thehdw.DCVI.PINS(tpin).Voltage = 0
                        thehdw.DCVI.PINS(tpin).VoltageRange = 2
                    End If
                ElseIf seeker.PINS(tpin).Value < 5 Then
                    If thehdw.DCVI.PINS(tpin).VoltageRange <> 5 Then
                        thehdw.DCVI.PINS(tpin).Voltage = 0
                        thehdw.DCVI.PINS(tpin).VoltageRange = 5
                    End If
                 ElseIf seeker.PINS(tpin).Value < 10 Then
                    If thehdw.DCVI.PINS(tpin).VoltageRange <> 10 Then
                        thehdw.DCVI.PINS(tpin).Voltage = 0
                        thehdw.DCVI.PINS(tpin).VoltageRange = 10
                    End If
               End If
                thehdw.DCVI.PINS(tpin).Voltage = seeker
            Else
                thehdw.DCVI.PINS(tpin).Current = seeker
            End If
        Next site
        
        thehdw.Wait (WAIT_TIME)
        
        thehdw.Digital.Patterns.Pat(PATT).Run (label)

        If Restore Then
            If mode = tlDCVIModeVoltage Then
                thehdw.DCVI.PINS(tpin).Voltage = st
            Else
                thehdw.DCVI.PINS(tpin).Current = st
            End If

            thehdw.Wait (WAIT_TIME)
        End If
        
        For Each site In TheExec.Sites
            Pass = thehdw.Digital.Patgen.PatternBurstPassed(site)
        Next site
    Next bit_idx
    
    'Set seeker to dummy value if search failed
    For Each site In TheExec.Sites
        If Not PassFound Or Not FailFound Then
            seeker = FailedSearchVal
        End If
    Next site
    
    Set DCVI_bsearch = seeker

End Function */
 	return(SearchResult);
}