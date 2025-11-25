#include "UnisonDiag.h"
#include "DetectorCalfactor.h"
#include "ModDemodMath.h"
#include "PlotWrapper.h"
#include "NightHawkBox.h"
#include "PowerMeter.h"
#include "NomRxGain.h"
#include <unistd.h>
//#include <sys/stat.h>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"

#include "FactoryCal.h"
#include "Agilent34401A.h"

#include "LimitEngine.h"

// SGS Generator
#include "rssgs.h"
#include "rf_generator.h"

//#include "rfnh_data.h"

#include <vector>
#include <map>

#include "relayBoard.h"

//80-110
//300-440
//470-920(8)
//1.2-1.6
//2.1-2.5
//4.2-6

#define DEBUGGIN if(0)

#define USE_SMATE false		//Set to true if the SMATE generator is to be used for calibration
#if USE_SMATE
	#define CAL_GEN_ADDR 10     //GPIB Address of the calibration generator
#endif

#define USE_SGS_6G_ATN true   //Set to true if the SGS_12G generator is to be used for calibration
#if USE_SGS_6G_ATN
RFS::GENERATOR* sgs6GGen;
#endif

#define USE_VAUNIX false		// Set to true if only the RF Autocal Loadboard generator is present. Nighthawk cannot be calibrated with the VAUNIX. This is for SW development only.

extern USB_RELAY_BOARD *pRelayBoard;
extern int SgsSerialNum;
extern int GeneratorPadValue;

CalDmm hpDmm(true);
 
void SetGeneratorToLevelAndFreq(double frequency ,double dbmValue);
TMResultM CalibrateRxPath(unsigned thePort, GainPath path, double frequency, double ifFreq,  double gen_power, double source_gen_calfactor,   double min_if_dsa, LimitPair &limitz); 
TMResultM CalibrateIfDsa(unsigned thePort, double frequency, double gen_power, double gen_correct, double ifFreq, GainPath path);
TMResultM CalibrateIfResponse(unsigned thePort, MsrIfFilter ifFilter, double frequeny );

std::string GetCalDataPath(std::string filename);

//NightHawkCalTable newCaltable;      //Caltable for the Nighthawk Instrument
std::map<double, double> sourceGenCalfactor;    //Caltable for the calibration generator

void SetIoDelays()
{

    RF.DriverCommand("IO_DELAY_ON");
    DSP.DriverCommand("IO_DELAY_ON");

}
 
void GetSourceGenLimits(const FloatS &freq, FloatS &LLIM, FloatS &HLIM)
{
    FloatS offset = 7.5dB;
    FloatS slope = 3dB/5.9GHz;
    
    LLIM = freq*slope + offset;
    HLIM = LLIM + 3.5;
    
    HLIM+=2.0;
    LLIM-=2.0;

} 
IntS CheckForCalGenerator(StringS &idstring)
{

	#if USE_SMATE
		GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );
		if(!GPIB.Detect(CAL_GEN_ADDR))
		{
			fprintf(stderr, "ERROR --> Generator Not Found on GPIB Address %u\n", CAL_GEN_ADDR);
			return(-1);
		}

		StringS generator_id;
		GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
		generator_id = GPIB.Listen(CAL_GEN_ADDR);
		
		printf("Calibration Generator Found: %s\n", ((std::string)generator_id).c_str());

		idstring = generator_id;

		//Setup generator
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR EXT");       //Using the external reference output of the Nighthawk
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:EXT:FREQ 10MHz");
		return(0);
	#endif

	#if USE_SGS_6G_ATN
		printf("Looking for SGS GEN \n");

		char name[100];
		sprintf(name, "PCIE::0x162F::0x132E::%d::INSTR", SgsSerialNum );

		// probe generator (status = 0 is good)
		//
		ViSession handle = 0;
		ViStatus status = rssgs_init(name, 1, 0, &handle);

		if ( 0 == status )
		{
		 printf("SGT_6G_ATN Generator Found; serial %d\n", SgsSerialNum);
		 sgs6GGen = new RFS::SGS100A_6G_ATN_MOD(handle, SgsSerialNum);
		}

		if (NULL != sgs6GGen)
		{
			printf("SGS_6G_ATN Calibration Generator connected\n");
		}
		else
		{
			printf("---- ERROR --- Cannot find SGS_6G_ATN Generator\n");
			return(-1);
		}

		idstring = "SGS_6G_ATN";

		//Setup generator
		sgs6GGen->Initialize();
		return(0);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSourceOn();
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
		return(0);	//Vaunix is present on the Autocal loadboard
	#endif

    return(-1);
}
 
TMResultM CalibrateSourceGenNewBox(BoolS reducedFreq, BoolS cellularFreq)
{
    TMResultM testResult = TM_PASS; 
	FloatM meterReading;
	FloatM level = 0;

    //Check for gen
    StringS generator_id;
    IntS ret = CheckForCalGenerator(generator_id);
    if(ret<0)return(TM_FAIL);
    
    
    sourceGenCalfactor.clear();

    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
		// printf("Port\n");
        //Set to RX mode, Crank up DSA, set to GAIN/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);
    }
    RFNH.SYNTH.ProgramMsr(1GHz, POW_LVL_3);
    double measure_power = 0.0;
    
    std::vector<double> freqlist = newCaltable.BuildFreqList(true, true, true, true, true, true, reducedFreq, cellularFreq);
    double gen_power = 0.0;

	//printf("Before Generator\n"); 
	#if USE_SMATE
		StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[0]));
		GPIB.Talk(CAL_GEN_ADDR, gen_string);
		gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power+(freqlist[0]*1.9e-9)));
		GPIB.Talk(CAL_GEN_ADDR, gen_string);
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(freqlist[0], gen_power+(freqlist[0]*1.9e-9));
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[0] < 5e9)? 5e9 : ((freqlist[0] > 10e9)? 10e9 :freqlist[0]));
	#endif

	 TIME.Wait(10ms);
     //printf("After Generator\n");

	 //Attach Gen to Power Sensor via Autocal Loadboard
	 RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //rf pin is only used to specify RFNH driver. Pin number is irrelevant as long as it is a valid RFNH pin
	 TIME.Wait(1e-3);


     //Check to see if meter is attached
     //measure_power = meter.MeasurePowerDbm(freqlist[0], gen_power);
	 RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freqlist[0], meterReading, UTL_VOID);
	 measure_power = meterReading[SITE_1]; // don't need NH cable loss

	 // printf("after Measure port\n"); 
     if(measure_power <-10.0-GeneratorPadValue)
     {
		printf("Error: Power meter reading of %f for RF Generator is below acceptable limit of %f!\n", measure_power, -10.0-GeneratorPadValue);
		return TM_FAIL;
     }


    //Calibrate Source Generator at 0dBm
 
   
    measure_power = 0.0;
    double cal_factor = 0.0;
    FloatS LLIM, HLIM;
    for(unsigned findex = 0; findex<freqlist.size(); findex++)
    {
    
		double maxPin = nom_max_pin[FREQINDEX(freqlist[findex])][0];
     
		#if USE_SMATE
			gen_power = maxPin+4.0;  // SMATE has a ~10dB pad on the cable and want to hit the RX at 6dB from the maxPin, this is where the 4 comes from    // - 6.0 + sourceGenCalfactor[freqlist[findex]];
		#else
			gen_power = maxPin-6.0+GeneratorPadValue; // Other generators need to reduce power by 6dB to hit target.
		#endif
		//   printf("*********************************Freq = %f  MaxPin = %f    GenPower = %f\n", freqlist[findex], maxPin, gen_power);
    
		#if USE_SMATE
			StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[findex]));
			GPIB.Talk(CAL_GEN_ADDR, gen_string);
			gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power+(freqlist[findex]*1.9e-9)));
			GPIB.Talk(CAL_GEN_ADDR, gen_string);
		#endif

		#if USE_SGS_6G_ATN
      //printf("Setting SGS level: %0.3f , freq: %f\n", gen_power+(freqlist[findex]*1.9e-9), freqlist[findex]);
			sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power+(freqlist[findex]*1.9e-9));
		#endif

		#if USE_VAUNIX
			RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
		#endif

		TIME.Wait(10ms);

        //measure_power = meter.MeasurePowerDbm(freqlist[findex], gen_power);
		RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", gen_power, freqlist[findex], meterReading, UTL_VOID);
		measure_power = meterReading[SITE_1];

    //printf("Measured Power: %0.3f\n", measure_power);
		cal_factor = (gen_power+(freqlist[findex]*1.9e-9)) - measure_power; 
    //printf("Calfactor: %0.3f\n", cal_factor);
        sourceGenCalfactor[freqlist[findex]] = cal_factor;
        
        GetSourceGenLimits(FloatS(freqlist[findex]), LLIM, HLIM);
        
		#if USE_SMATE
			testResult |= DLOG.Value(UTL_VOID, FloatS(cal_factor), LLIM ,HLIM, "dB", "RX Cal: Generator Calfactor for Freq: "+CONV.FloatToString(FloatS(freqlist[findex])), "FAIL", UTL_VOID);
		#else
			testResult |= DLOG.Value(UTL_VOID, FloatS(cal_factor), LLIM-10+GeneratorPadValue ,HLIM-10+GeneratorPadValue, "dB", "RX Cal: Generator Calfactor for Freq: "+CONV.FloatToString(FloatS(freqlist[findex])), "FAIL", UTL_VOID);
		#endif

    }

	#if USE_SMATE
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    //Save the data somewhere
    FILE *calfile = NULL;
   // std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal.dat";
    //    std::string filename = "../DATA/ReceiverFactory_CableGenCal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal.dat");

    calfile = fopen(filename.c_str(), "wb");
    if(!calfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
        return(TM_FAIL);
    }

    std::map<double, double>::iterator it;
    for(it = sourceGenCalfactor.begin(); it!=sourceGenCalfactor.end(); it++)
    {
        double freq = (*it).first;
        double calf = (*it).second;
        fwrite(&freq, 1, sizeof(freq), calfile);
        fwrite(&calf, 1, sizeof(calf), calfile);

    }

    fclose(calfile);
    calfile = NULL;

    return(TM_PASS);


}

IntS VerifySourceGen()
{

	FloatM meterReading;
	FloatM level = 0;

    //Check for gen
	#if USE_SMATE
		GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );
		if(!GPIB.Detect(CAL_GEN_ADDR))
		{
			fprintf(stderr, "ERROR::VerifySourceGen() --> Generator Not Found on GPIB Address %u\n", CAL_GEN_ADDR);
			return(-1);
		}


		StringS generator_id;
		GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
		generator_id = GPIB.Listen(CAL_GEN_ADDR);

		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    sourceGenCalfactor.clear();


    /*0pen the file for reading bytes*/

    FILE *calfile = NULL;
    //    std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal.dat");
    calfile = fopen (filename.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(stderr, "Error opening calfile!!\n");
        return(CAL_FILE_ERROR);
    }
    fpos_t  current_fpos;
    long	file_size;
    int sts = 0;
    unsigned result;
    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    sts = fsetpos(calfile, &current_fpos);
    unsigned long bytes_read = 0;

    while(!feof(calfile))
    {

        if(bytes_read+sizeof(double)*2  > file_size)
        {
           // printf("BREAK1\n");
            break;

        }

        double freq, calfactor;
        //Get the entry type
        result = fread(&freq, 1,sizeof(freq),calfile);
        if(result != sizeof(freq))
        {
            fprintf(stderr, "ERROR reading\n");
            return(-1);
        }


        result = fread(&calfactor, 1,sizeof(calfactor),calfile);
        if(result != sizeof(calfactor))
        {
            fprintf(stderr, "ERROR reading\n");
            return(CAL_FILE_ERROR);
        }
        bytes_read += (sizeof(double)*2);
        sourceGenCalfactor[freq] = calfactor;

       // printf("Freq = %f   Calf = %f Bytes Read = %lu  file size = %lu  \n", freq, calfactor, bytes_read, file_size);

    }

    fclose(calfile);
    calfile = NULL;




    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
        //Set to RX mode, Crank up DSA, set to GAIn/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }
    RFNH.SYNTH.ProgramMsr(1GHz, POW_LVL_3);


    //std::string message = "Please connect power meter to RF Generator Cable using SMA thru\n";
    //int returnval;  // = system( message.c_str());
    //PromptUserForOk(message);
	RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);	// using Slot216_RF_1 here as I think any Nighthawk pin would suffice.
	TIME.Wait(1e-3);


    //Calibrate Source Generator at 0dBm
    std::vector<double> freqlist = newCaltable.BuildFreqList();
    double gen_power = 0.0;
    double measure_power = 0.0;
    double error_factor = 0.0;
    double cal_factor;
    for(unsigned findex = 0; findex<freqlist.size(); findex++)
    {
		#if USE_SMATE
			StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[findex]));
			GPIB.Talk(CAL_GEN_ADDR, gen_string);
			gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
			GPIB.Talk(CAL_GEN_ADDR, gen_string);
		#endif

		#if USE_SGS_6G_ATN
			sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
		#endif

		#if USE_VAUNIX
			RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
		#endif

		TIME.Wait(10ms);

        //measure_power = meter.MeasurePowerDbm(freqlist[findex], gen_power);
		RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", gen_power, freqlist[findex], meterReading, UTL_VOID);
		measure_power = meterReading[SITE_1];

        measure_power +=sourceGenCalfactor[freqlist[findex]];
        error_factor = gen_power - measure_power ;
     //   printf("Freq = %f  Level = %f   Measured = %f   Error Factor = %f\n", freqlist[findex], gen_power, measure_power, error_factor);



    }

	#if USE_SMATE
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    return(0);

}


 

void SetGeneratorToLevelAndFreq(double frequency ,double dbmValue)
{

	#if USE_SMATE
		StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(frequency));          
		GPIB.Talk(CAL_GEN_ADDR, gen_string);
		gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(dbmValue));
		
	   // printf(" Generator String = %s\n", ((std::string)(gen_string)).c_str());
		
		GPIB.Talk(CAL_GEN_ADDR, gen_string);
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(frequency, dbmValue);
	#endif

	#if USE_VAUNIX
		if (dbmValue < -35.0) dbmValue = -35.0;
		if (dbmValue >  10.0) dbmValue =  10.0;
		if (frequency > 10e9) frequency = 10e9;
		if (frequency < 5e9) frequency = 5e9;

		RF.SetAutoCalLoadBoardExternalSource (dbmValue, frequency);
	#endif

	TIME.Wait(20ms);
}


TMResultM CalibrateRxPath(unsigned thePort, GainPath path, double frequency, double ifFreq,  double gen_power, double source_gen_calfactor, double min_if_dsa, LimitPair &limitz)
{
    TMResultM testResult = TM_PASS;
  
  
    //Load the limits out of file 

  
  
    SetGeneratorToLevelAndFreq( frequency ,gen_power);
    
    RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(thePort), MSR_DSA_IF, min_if_dsa); 
    RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(thePort),  MSR_DSA_RX, 0.0);
    
    if(frequency<200MHz)
        RFNH.SYNTH.ProgramMsr(frequency+ifFreq, POW_LVL_3);
    else
        RFNH.SYNTH.ProgramMsr(frequency-ifFreq, POW_LVL_3);
    
   DEBUGGIN  printf("Calibrating %f\n", frequency);
    
    StringS basename = "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(thePort))+"; ";
    basename+=SetupReceiverPath( thePort, frequency,   path, 0.0, min_if_dsa);
   
    if(CheckForOverrange((DigChannel) thePort))
        printf("***!*!*!*!*!*!*!*!DIGITIZER IS CLIPPING!!!****!*!*!*!*!*!*!*!\n");

     
    double dsasetting;
    double calfactor;
    unsigned powerAverages = 1;
    for( dsasetting = 0; dsasetting<32; dsasetting++)
    {

        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(thePort), MSR_DSA_RX,  dsasetting);
        TIME.Wait(40ms);
        calfactor = MeasureRxCalfactor((DigChannel) thePort,  gen_power - source_gen_calfactor, (unsigned)(dsasetting*1.20)+1,powerAverages, ifFreq);
        DEBUGGIN printf("    %f  %f: %f     :   %f\n", dsasetting, gen_power, gen_power - source_gen_calfactor,  calfactor);
              
        newCaltable.Receiver[thePort-1].AddCalfactor(frequency, newCaltable.Receiver[thePort-1].MakeRxKey(path, dsasetting), calfactor);
       
		FloatS hlim = limitz.high + FloatS(dsasetting);
		FloatS llim = limitz.low  + FloatS(dsasetting);
 
        testResult |= DLOG.Value(UTL_VOID, calfactor, llim ,hlim, "dB", basename+CONV.FloatToString(FloatS(dsasetting))+";Freq "+CONV.FloatToString(FloatS(frequency)), "FAIL", UTL_VOID);
    }
    return(testResult);

}
 
TMResultM CalibrateIfDsa(unsigned thePort, double frequency, double gen_power, double gen_correct, double ifFreq, GainPath path)
{


    TMResultM testResult = TM_PASS;
    
    //Get the limits
    ReceiverIfDsaLimits limitsIfDsa;
    GenericLimits limitsIfDsaStep;
    limitsIfDsa.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_IFDSA.txt");
    limitsIfDsaStep.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_IFDSASTEP.txt");
    
    
  
    SetGeneratorToLevelAndFreq( frequency ,gen_power);
    
    RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(thePort), MSR_DSA_IF, 0.0); 
    RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(thePort),  MSR_DSA_RX, 0.0);
    RFNH.SYNTH.ProgramMsr(frequency-ifFreq, POW_LVL_3);
    
    DEBUGGIN  printf("Calibrating IF dsa at %f\n", frequency);
    
    StringS basename = "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(thePort))+"; ";
    SetupReceiverPath( thePort, frequency,   path, 0.0, 0.0);
    basename+="IF DSA; DSA";
   
    if(CheckForOverrange((DigChannel) thePort))
        printf("***!*!*!*!*!*!*!*!DIGITIZER IS CLIPPING!!!****!*!*!*!*!*!*!*!\n");
    double dsasetting;
    double calfactor;
    double rxCalfactor = 0.0;
    double previousValue = 0.0;
    unsigned powerAverages = 1;
    std::vector<double> stepsz;
    int sts;

	rxCalfactor = newCaltable.Receiver[thePort-1].GetCalfactor(frequency, newCaltable.Receiver[thePort-1].MakeRxKey(path, 0.0), sts);
	//printf("GenPower %f, SourceFactor %f, rxCalFactor %f\n", gen_power, gen_correct, rxCalfactor);

	for( dsasetting = 0; dsasetting<32; dsasetting++)
    {
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(thePort), MSR_DSA_IF,  dsasetting);
        TIME.Wait(4ms);

        calfactor = MeasureRxCalfactor((DigChannel) thePort, gen_power - gen_correct - rxCalfactor, 
									   (unsigned)(dsasetting*6.0)+1,powerAverages, ifFreq);

        newCaltable.Receiver[thePort-1].AddIfCalfactor( newCaltable.Receiver[thePort-1].MakeIfKey( dsasetting), calfactor);

        LimitPair limit = limitsIfDsa.GetLimits(dsasetting);

        FloatS hlim = limit.high; //FloatS(dsasetting) +1.0;
        FloatS llim = limit.low; //FloatS(dsasetting) -1.0;

  
        testResult |= DLOG.Value(UTL_VOID, calfactor, llim ,hlim, "dB", basename+CONV.FloatToString(FloatS(dsasetting))+";Freq "+CONV.FloatToString(FloatS(frequency)), "FAIL", UTL_VOID);
       
       stepsz.push_back(previousValue - calfactor); 
       previousValue = calfactor;
            
    }
    
    LimitPair limit = limitsIfDsaStep.GetLimits(1.0);
    for( dsasetting = 1; dsasetting<32; dsasetting++)
    {
        //testResult |= DLOG.Value(UTL_VOID, stepsz[(unsigned)dsasetting], FloatS(-1.5) ,FloatS(-0.5), "dB", basename+CONV.FloatToString(FloatS(dsasetting))+"; STEP ;Freq "+CONV.FloatToString(FloatS(frequency)), "FAIL", UTL_VOID);
        testResult |= DLOG.Value(UTL_VOID, stepsz[(unsigned)dsasetting], FloatS(limit.low) ,FloatS(limit.high), "dB", basename+CONV.FloatToString(FloatS(dsasetting))+"; STEP ;Freq "+CONV.FloatToString(FloatS(frequency)), "FAIL", UTL_VOID);
    
    }
    
    
    return(testResult);




 
}
TMResultM CalibrateIfResponse(unsigned thePort, MsrIfFilter ifFilter, double frequency )
{

 
    TMResultM testResult = TM_PASS;

   // double frequency =  2.45GHz;
   
   //Get the band
    NH_FREQUENCY_CAL_BANDS band = newCaltable.Receiver[thePort-1].GetCalibrationBand(frequency);
   
   
    double fStep;
    double fStart;
    double fStop ;
    
    IfResponse *ifTable;
    
    GenericLimits limits;
    
    if(ifFilter == MSR_IF_FILTER_200MHz)
    {      
        printf("Calibrating 200MHz Filter \n");
    
    
        limits.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_IFFlatness_200MHzFilter.txt");
 
// NH_FM_BAND=0, NH_300_440_BAND, NH_470_920_BAND, NH_1p2_1p6_BAND, NH_2p1_2p5_BAND, NH_4p2_6_BAND       
        switch(band)
        {
            case(NH_FM_BAND):           //What to do for this one??????????
                fStep =  1000KHz;
                fStart = -224.5MHz;    
                fStop =  +224.5MHz;   
            
                break;
            case(NH_300_440_BAND):
                fStep =  1000KHz;
                fStart = -114.5MHz;    
                fStop =  +114.5MHz;   
            
                break;
        
            default:
                fStep =  1000KHz;
                fStart = -224.5MHz;   
                fStop =  +224.5MHz;   
                break;
        
        
        }
        
        
 
        ifTable = newCaltable.Receiver[thePort-1].GetIf200MHzResponsePointer(frequency);
  
  
    }else   //65MHz
    {
        printf("Calibrating 65MHz Filter \n");
        
        limits.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_IFFlatness_65MHzFilter.txt");
 
        
        fStep =  1000KHz;
        fStart = -80.5MHz;   // -240MHz-500KHz;
        fStop =  +80.5MHz;   //240MHz+500KHz;
 
        ifTable = newCaltable.Receiver[thePort-1].GetIf65MHzResponsePointer(frequency);
  
    }
    ifTable->SetTableParameters(fStart, fStop, fStep);
    
    int N = (int)(fabs(fStop-fStart)/fStep)+1;
  
	#if USE_SMATE
		SetGeneratorToLevelAndFreq( frequency ,-12.0);
	#else
		SetGeneratorToLevelAndFreq( frequency ,-22.0 + GeneratorPadValue);
	#endif
    
    RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(thePort), MSR_DSA_IF, 0.0); 
    RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(thePort),  MSR_DSA_RX, 0.0);
    
    
    DEBUGGIN  printf("Calibrating IF response  \n");
    
    StringS basename = "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(thePort))+"; ";
    SetupReceiverPath( thePort, frequency,   NH_THRU_THRU, 0.0, 0.0);
    
    
    //First Make a measurement at 41MHz IF, 65MHz filter, which is the default
    RFNH.SYNTH.ProgramMsr(frequency-41MHz, POW_LVL_3);
    double refmeasure = MeasureRxCalfactor((DigChannel) thePort, 0.0, 1,10, 41MHz)*-1.0;
    double refPower = pow(10.0, refmeasure/10.0);
     
    printf("RefMeasure = %f  %f\n", refmeasure, refPower);
   
    //Now Sweep
    RFNH.SYNTH.ProgramMsr(frequency-fStart, POW_LVL_3);
    MsrFilter filter = MSR_FILTER_BYPASS;
    if(frequency>1.6GHz)
        filter = MSR_FILTER_1P6;
    if(frequency>4GHz)
        filter = MSR_FILTER_3P1;
    RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(thePort), BYPASS, filter, BYPASS, ifFilter);
   
    basename+="IF Flatness;";
    if(ifFilter ==MSR_IF_FILTER_65MHz)
        basename+= " 65MHz Filter; ";
    else
        basename+= " 200MHz Filter; ";
        
     basename += "RF Freq "+CONV.FloatToString(FloatS(frequency))+"; ";
   
    if(CheckForOverrange((DigChannel) thePort))
        printf("***!*!*!*!*!*!*!*!DIGITIZER IS CLIPPING!!!****!*!*!*!*!*!*!*!\n");
    double calPowerDb;
    double calPower;
    double calfactor;
    
    FloatS llim, hlim;
    llim = -1.0;
    hlim = 1.0;
  
    double freq;
   // std::vector<double> calf;
    unsigned i=0;
    FloatS1D data(N);
    for( freq=fStart;freq<=fStop;freq+=fStep)
    {
      

        RFNH.SYNTH.ProgramMsr(frequency+freq, POW_LVL_3);
   
        TIME.Wait(4ms);
      
        calPowerDb =  MeasurePowerReal((DigChannel) thePort, 1,1, (freq));
        calPower = pow(10.0, calPowerDb/10.0);
        calfactor =  refPower/calPower;

		//printf("%u  %f  %f  %f %f\n",i , freq,  calfactor, calPower, 10.0*log10(calfactor));  
      
        ifTable->AddCalfactor(freq, calfactor);
                
        LimitPair limit;
        limit = limits.GetLimits(freq);
        
        
        testResult |= DLOG.Value(UTL_VOID,10.0*log10(calfactor), FloatS(limit.low) ,FloatS(limit.high), "dB", basename+CONV.FloatToString(FloatS(freq)) , "FAIL", UTL_VOID);
    
      
       // calf.push_back(calfactor);
        data[i] = 10.0*log10( 1/calfactor);
        i++;
            
    }
    
    
    

    
    StringS st="200MHz";
    if(ifFilter ==MSR_IF_FILTER_65MHz)
        st = "65MHz";
      
        
 
    //PLOT.TimeArray("IFResp", "Filters"+st, CONV.UnsignedToString(UnsignedS(thePort)), data);
    

    return(testResult);

}

 
TMResultM LogTemperatures()
{
    TMResultM testPass = TM_PASS;





    return(testPass);
}
bool CheckDuplicateSet(std::set<StringS> &theSet, StringS theString)
{
    unsigned theSize = theSet.size();
    theSet.insert(theString);
    if(theSet.size()==theSize)
    {
        fprintf(stderr, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        fprintf(stderr, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        fprintf(stderr, "!!!!!!!!!!ERROR ERROR ERROR: DUPLICATE MODULE INFO FOUND IN UNIT :ERROR ERROR ERROR!!!!!!!!!!\n");
        fprintf(stderr, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        fprintf(stderr, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        return(true);
    }

    return (false);
}

TMResultM LogInfo(BoolM &runExtendedFreqListOut)
{

    StringS  PartNumber;
    StringS  SerialNumber;
    StringS  Revision;
    
    
    std::set<StringS> SerialNumberSet;
    std::set<StringS> PartNumberSet;
    bool notOkToCal = false;
    
    
    RFDIAG.GetNighthawkUnitInfo(RF_BRICK_1, PartNumber, SerialNumber, Revision);
    printf("********Read  Unit Info********\n");
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print();   
    newCaltable.SetUnitInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    
    
    
    std::vector<std::string> tkns =  MD_MATH.split_pn((std::string)PartNumber);    
    int baseline = 0;
    if(tkns.size()>=3)
       baseline = MD_MATH.string_to_int(tkns[2]);
    
    runExtendedFreqListOut = true;	//Make this the default, not the exception
   
    if(baseline==1) //Baseline 1 boxes do not get extended frequency list. 
    {
        runExtendedFreqListOut = false;
        newCaltable.SetCalTableVersion(3);
    }
    
    // SPR 157711 The 979-1455-02 (NH box) and 974-1455-03 (Main board)have the same serial number now. No need to add box serial number to set.
    // notOkToCal|=CheckDuplicateSet(SerialNumberSet, SerialNumber); 
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
    
    
    RFDIAG.GetNighthawkBaseBoardInfo(RF_BRICK_1, PartNumber, SerialNumber, Revision);
    printf("********Read Baseboard Info********\n");
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print();   
    newCaltable.SetBaseboardInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|= CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
 
   
   
    printf("********Read Source Part Number********\n");
    RFDIAG.GetNighthawkSrcBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print(); 
    newCaltable.SetSourceInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|= CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
  
    
     
    printf("********Read Receive Part Number********\n");
    RFDIAG.GetNighthawkRecvBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print(); 
    newCaltable.SetReceiveInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|=CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
 
    
    
   
    printf("********Read Synth Part Number********\n");
    RFDIAG.GetNighthawkSynBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print(); 
    newCaltable.SetSynthesizerInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|= CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
   
   
    printf("********Read DIG Part Number********\n");
    RFDIAG.GetNighthawkDigBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print(); 
    newCaltable.SetDigitizerInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|= CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
 
    
    
      
    printf("********Read AWG Part Number********\n");
    RFDIAG.GetNighthawkAWGBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print(); 
    newCaltable.SetAwgInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|=CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
    
    
    printf("********Read LED Part Number********\n");
    RFDIAG.GetNighthawkLEDBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    PartNumber.Print();
    SerialNumber.Print();
    Revision.Print(); 
    newCaltable.SetLedInfo((std::string)PartNumber, (std::string)SerialNumber,(std::string) Revision);
    notOkToCal|=CheckDuplicateSet(SerialNumberSet, SerialNumber);
    notOkToCal|=CheckDuplicateSet(PartNumberSet, PartNumber);
  
    if(notOkToCal)
    {
        fprintf(stdout, "\n\nWARNING: this unit contains duplicate module info programmed in EEPROM\n");
        fprintf(stdout, "   All duplicate information (serial number, part number, etc) should be corrected\n");
        fprintf(stdout, "   before calibration!!!!!!!!\n\n");

    }
  
  

    StringS generator_id;
    if(CheckForCalGenerator(generator_id)==0 )
    {
        printf("Setting Generator Id\n");
        newCaltable.SetCalGeneratorIdString((std::string)generator_id);
   
    }
    
    
    //Read the temperature of the source and log it
    double tempC = RFNH.SRC.ReadTemperature();
    newCaltable.SetTemperature(tempC);
    
   // printf("Temperature is %f\n", tempC);
    
    TMResultM result = TM_PASS;
    result |= DLOG.Value(UTL_VOID, FloatS(tempC), 25.0,50.0, "DegC",  "Module Temperature", "FAIL", UTL_VOID);
    result |= DLOG.Value(UTL_VOID, FloatS((double)notOkToCal), 0.0,0.0, "Bools",  "Duplicate Info Check", "FAIL", UTL_VOID);
   
    
     return( result);
   
    


}
TMResultM LogStartTime()
{
  

    newCaltable.SetStartTime(); //Stamp the start time of calibration
    std::string theTime = newCaltable.GetStartDateTime();

    printf("Calibration Start Time: %s\n", theTime.c_str());
    
    return(TM_PASS);

}
TMResultM LogStopTime()
{
  

    newCaltable.SetStopTime(); //Stamp the stoptime of calibration
    std::string theTime = newCaltable.GetStopDateTime();

    printf("Calibration Stop Time: %s\n", theTime.c_str());
     return(TM_PASS);

}
TMResultM CalibrateDigitizerIfDc()
{

    TMResultM testResult = TM_PASS;
    
    RFNH.DIG.Calibrate();
    
    double ch1null = RFNH.DIG.GetDcNullVoltage(DIG_CHAN_1);
    double ch2null = RFNH.DIG.GetDcNullVoltage(DIG_CHAN_2);
    double ch3null = RFNH.DIG.GetDcNullVoltage(DIG_CHAN_3);
    double ch4null = RFNH.DIG.GetDcNullVoltage(DIG_CHAN_4);
    
    unsigned ch1DacNullVal = int(ch1null/8.192*65535+32768+0.5);
    unsigned ch2DacNullVal = int(ch2null/8.192*65535+32768+0.5);
    unsigned ch3DacNullVal = int(ch3null/8.192*65535+32768+0.5);
    unsigned ch4DacNullVal = int(ch4null/8.192*65535+32768+0.5);
    
     
    newCaltable.Digitizer.SetIfPathDcNull(0, ch1DacNullVal);
    newCaltable.Digitizer.SetIfPathDcNull(1, ch2DacNullVal);
    newCaltable.Digitizer.SetIfPathDcNull(2, ch3DacNullVal);
    newCaltable.Digitizer.SetIfPathDcNull(3, ch4DacNullVal);


    
    testResult |= DLOG.Value(UTL_VOID, FloatS(ch1DacNullVal), 30000,40000, "code",  "DIG Cal: IF PATH DC NULL CODE: CHAN1", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(ch2DacNullVal), 30000,40000, "code",  "DIG Cal: IF PATH DC NULL CODE: CHAN2", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(ch3DacNullVal), 30000,40000, "code",  "DIG Cal: IF PATH DC NULL CODE: CHAN3", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(ch4DacNullVal), 30000,40000, "code",  "DIG Cal: IF PATH DC NULL CODE: CHAN4", "FAIL", UTL_VOID);
  
    


    return(testResult);

}

TMResultM CalibrateDigitizerBBPath(const unsigned &channel, const DIG_CAL_PATH &path, const DIG_TERM &termination, DigBBCalfactors &calfactors)
{
    TMResultM testResult = TM_PASS;
    
    StringS baseName = "DIG CAL: BB Chan "+CONV.UnsignedToString(UnsignedS(channel))+" :Path " +PathToString(path)+":Term "+TermToString(termination)+": ";
    
    
    unsigned nonZeroBasedChannel = channel+1;
    FloatS voltHigh, voltLow, voltNullMeas;
    FloatS voltMeterHigh, voltMeterLow;
    FloatS gainValue, offsetValue;
    FloatS gainCodePerVolt, offsetCode;
    unsigned offsetNullCode;
        
    RFNHDigBBGainS gain = PathToGain(path);;
    RFNHDigBBImpedanceS impedance = TermToImpedance(termination);
    
    //Setup codes for V+ and V-
    unsigned zeroCode  = 32767;
    unsigned deltaCode = 2048;   //4096;
    if(path == PATH_16)
        deltaCode/=16;
    if(path == PATH_4)
        deltaCode/=4;
        
        
    //Offset DAC Calibration
    RFDIAG.ConnectNighthawkDigCalBBOffset(gain, impedance, nonZeroBasedChannel);
    
    RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode+deltaCode);TIME.Wait(10ms);
    voltHigh = MeasureDcWithDig(nonZeroBasedChannel);
  
    
    RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode-deltaCode);TIME.Wait(10ms);
    voltLow = MeasureDcWithDig(nonZeroBasedChannel);
    
    gainValue   =  (voltHigh-voltLow)/(deltaCode*2)*65536/8.192; 
    offsetValue =  (gainValue*(deltaCode)*8.192/65536 - voltHigh)/gainValue; 
    
    gainCodePerVolt = (deltaCode*2)/(voltHigh-voltLow);    //Codes/Volt
    offsetCode= (deltaCode) - ( voltHigh * gainCodePerVolt); //Code
    offsetNullCode = MATH.Round(offsetCode);
    //printf("OffsetV = %f    %f\n", offsetCode.GetScalarValue(), MATH.Round(offsetCode).GetScalarValue());
    
    calfactors.oDacGain = gainValue;
    calfactors.oDacIntercept = offsetValue;
    calfactors.oDacGainCodePerVolt = gainCodePerVolt;
    calfactors.oDacNullCode = zeroCode+offsetNullCode;
 
     
    //Check DC Null
   // RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode+((int)(offsetValue/8.192*65536)));TIME.Wait(10ms);
    RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode+offsetNullCode);TIME.Wait(10ms);
    voltNullMeas = MeasureDcWithDig(nonZeroBasedChannel);
    DEBUGGIN printf("Offset Cal --> Channel %u      Path %u     Load = %u   Vhigh = %f  Vlow = %f  Gain = %f   Offset = %f     NullCheck = %f ", nonZeroBasedChannel, path, termination, voltHigh.GetScalarValue(), voltLow.GetScalarValue(), gainValue.GetScalarValue(), offsetValue.GetScalarValue(), voltNullMeas.GetScalarValue());
   
    
     //Measure Path Gains
     FloatS pathGain;
     FloatS pathOffset;
     RFDIAG.ConnectNighthawkDigCalBBGain(gain , nonZeroBasedChannel);
    
     if(termination != TERM_50OHM)
        RFDIAG.WriteNighthawkDigReg(RF_BRICK_1,  0x017,0x0AA);
     else
     {  
        RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x017, 0x0FF);  //Set the 50OHM term. 
        //For the 50Ohm case, the termination loads down the DAC and the voltage measured is not what is expected ideally. 
        //To compensate for this we will force a connection to the DUT site and measure the voltage with the meter. 
       
     }
     RFDIAG.WriteNighthawkDigReg(RF_BRICK_1, 0x016, 0x0FF); //Force connection to the outside world for DMM measure

     unsigned calDacChannel = 2; //This is zero based
     if(channel & 0x2)
        calDacChannel = 1; //Also zero based
     unsigned nonZeroBasedCalDacChannel = calDacChannel+1;  
     
     RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode+offsetNullCode);  //Redundant, done above in the null check
     RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedChannel, zeroCode+((int)(offsetValue/8.192*65536)));   
     RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedCalDacChannel, zeroCode+deltaCode); TIME.Wait(1ms);
     voltHigh = MeasureDcWithDig(nonZeroBasedChannel);
     voltMeterHigh = hpDmm.MeasureV(5);
     
     RFDIAG.SetNighthawkDigCalDac(RF_BRICK_1, DIG_2704_DAC, nonZeroBasedCalDacChannel, zeroCode-deltaCode); TIME.Wait(1ms);
     voltLow = MeasureDcWithDig(nonZeroBasedChannel);
     voltMeterLow = hpDmm.MeasureV(5);
         
    // if(termination != TERM_50OHM)
    //    pathGain = (voltHigh-voltLow)/(deltaCode*2)*65536/8.192;
    // else
     pathGain = (voltHigh-voltLow)/(voltMeterHigh-voltMeterLow);
               
               // Dig_Cald_Offset_Calc[bbGainPath][DigChan] = (BBGain_G2[bbGainPath][DigChan]*4096/65536*8.192 - BBv1[DigChan])/BBGain_G2[bbGainPath][DigChan];
          
     calfactors.pathGain = pathGain;
     
    
        
     DEBUGGIN printf(" Path Cal --> Vhi = %f   Vlo = %f PathGain = %f\n", voltHigh.GetScalarValue(), voltLow.GetScalarValue(), pathGain.GetScalarValue()); 
 
     DigBBLimits limz = GetDigBBLimits(path, termination);
 
     testResult |= DLOG.Value(FloatS( ((int)(offsetValue/8.192*65536))), -800.0, +800.0,  "code", baseName + "Offset DAC NullCode", "FAIL");  
     testResult |= DLOG.Value(gainValue, limz.bbOffsetGainLlim , limz.bbOffsetGainHlim,  "V/V", baseName + "Offset DAC Gain", "FAIL");  
     testResult |= DLOG.Value(offsetValue, limz.bbOffsetOffsetLlim , limz.bbOffsetOffsetHlim,  "V", baseName + "Offset DAC Offset", "FAIL");  
     testResult |= DLOG.Value(voltNullMeas, limz.bbOffsetCheckLlim , limz.bbOffsetCheckHlim,  "mV", baseName + "Offset DAC Null Check", "FAIL");  
     testResult |= DLOG.Value(pathGain, limz.bbPathGainLlim , limz.bbPathGainHlim,  "V/V", baseName + "Path Gain", "FAIL");  
   
 

    return(testResult);
}

 
TMResultM CalibrateDigitizerBB()
{
    TMResultM testResult = TM_PASS;
    unsigned startChannel = 0;
    unsigned stopChannel = 3;
    
    hpDmm.InitMeter();
    
    RFNH.DIG.Initialize();
	PinML digPin = "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4";
    for(unsigned DigChannel = startChannel;DigChannel<=stopChannel;DigChannel++)
    {
        DEBUGGIN printf("\n");
        //std::string message = "Please connect DMM to Digitizer Channel "+(std::string)CONV.UnsignedToString(DigChannel+1);
        //PromptUserForOk(message);   
		pRelayBoard->ConnectionMake((RF_DMM_SELECTOR)(DIG1_DMM+DigChannel));
		TIME.Wait(0.5);

		for(unsigned path = (unsigned)PATH_16;path<PATH_END;path++)
        {
            DigBBCalfactors calf;
            
            testResult |= CalibrateDigitizerBBPath(DigChannel, (DIG_CAL_PATH)path, TERM_HIZ, calf);
            newCaltable.Digitizer.SetBBCalfactor(DigChannel, path,TERM_HIZ, calf);
            
            testResult |= CalibrateDigitizerBBPath(DigChannel, (DIG_CAL_PATH)path, TERM_50OHM, calf);
            newCaltable.Digitizer.SetBBCalfactor(DigChannel, path,TERM_50OHM, calf);
           
            
            DigBBCalfactors checkCalf;
            newCaltable.Digitizer.GetBBCalfactor(DigChannel, path, TERM_50OHM, checkCalf);
            
            DEBUGGIN{
            printf("%f  %f\n", checkCalf.oDacGain, calf.oDacGain);
            printf("%f  %f\n", checkCalf.oDacIntercept, calf.oDacIntercept);
            printf("%f  %f\n", checkCalf.oDacGainCodePerVolt, calf.oDacGainCodePerVolt);
            printf("%f  %f\n", checkCalf.oDacNullCode, calf.oDacNullCode);
            printf("%f  %f\n", checkCalf.pathGain, calf.pathGain);
            }
 
        }
    } 
	pRelayBoard->ConnectionMake(NO_CONNECT);
	TIME.Wait(0.5);

    return(testResult);

}

 

//How to run this calibration!!!!!!!!!
//1: Run Calibrate Source Gen to calibrate the source generator/cable/attenuator. Requires 10dB pad
//2: Run VerifySourceGen to verify the generator calibration
//3: Run CalibrateReceiver to calibrate the nighthawk.

TMResultM CalibrateReceiverNewBox(BoolS reducedFreq, BoolS cellularFreq)
{
 
 
    TMResultM testResult = TM_PASS;
    
    
    ReceiverPathLimits limitz[4]; // idx 0 = TT, 1=GT, 2 = TG (not used), 3 = GG
  
    limitz[0].LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_ThruThru.txt");
    limitz[1].LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_GainThru.txt");
    //limitz[2].LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_ThruGain.txt");
    limitz[3].LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ReceiverLimits_GainGain.txt");
    

    sourceGenCalfactor.clear();


    FloatS syn_temp = RFNH.SYNTH.ReadTemperature();
    FloatS src_temp = RFNH.SRC.ReadTemperature();
    //FloatS fem_temp = RFNH.FEM.ReadTemperature(MSR_TSENSE1);
    testResult |= DLOG.Value(UTL_VOID, syn_temp, 20.0 ,60.0, "degC", "RX Cal:Syn Temperature", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, src_temp, 20.0 ,60.0, "degC", "RX Cal:Src Temperature", "FAIL", UTL_VOID);
   // testResult |= DLOG.Value(UTL_VOID, fem_temp, 20.0 ,60.0, "degC", "RX Cal:Fem Temperature", "FAIL", UTL_VOID);

    /*0pen the file for reading bytes*/
    FILE *calfile = NULL;
  //  std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal.dat";
    //    std::string filename = "../DATA/ReceiverFactory_CableGenCal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal.dat");
    calfile = fopen (filename.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(stderr, "Error opening calfile!!\n");
        return(TM_FAIL);
    }
    fpos_t  current_fpos;
    long	file_size;
    int sts = 0;
    unsigned result;
    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    sts = fsetpos(calfile, &current_fpos);
    unsigned long bytes_read = 0;

    while(!feof(calfile))
    {

        if(bytes_read+sizeof(double)*2  > file_size)
        {
            //printf("BREAK1\n");
            break;

        }

        double freq, calfactor;
        //Get the entry type
        result = fread(&freq, 1,sizeof(freq),calfile);
        if(result != sizeof(freq))
        {
            fprintf(stderr, "ERROR reading\n");
            return(TM_FAIL);
        }


        result = fread(&calfactor, 1,sizeof(calfactor),calfile);
        if(result != sizeof(calfactor))
        {
            fprintf(stderr, "ERROR reading\n");
            return(TM_FAIL);
        }
        bytes_read += (sizeof(double)*2);
        sourceGenCalfactor[freq] = calfactor;

       // printf("Freq = %f   Calf = %f Bytes Read = %lu  file size = %lu  \n", freq, calfactor, bytes_read, file_size);

    }

    fclose(calfile);
    calfile = NULL;

    //Check for gen   
    StringS generator_id;
    if(CheckForCalGenerator(generator_id)<0)
    {
        return(TM_FAIL); 
    }
    
 

    //caltable.ClearTable();
    //caltable.clear();
    newCaltable.ClearReceiverCalfactors();
    newCaltable.SetCalGeneratorIdString((std::string)generator_id);
    

    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
        //Set to RX mode, Crank up DSA, set to GAIn/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);
        

    }
    RFNH.SYNTH.ProgramMsr(1GHz, POW_LVL_3);


    //bool BandFM, bool Band300_440, bool Band470_920, bool Band1p2_1p6, bool Band2p1_2p5, bool Band4p2_6 )
  

    std::vector<double> freqlist = newCaltable.BuildFreqList(true, true, true, true, true, true, reducedFreq, cellularFreq);


    unsigned start_port = 1;
    unsigned stop_port = 4;
    unsigned port;
    int numPorts = (stop_port-start_port) +1;
    //printf("NUM_PORTS = %i\n", numPorts);
    


/**********************************************************************

Calibrate Receiver Front End paths


*************************************************************************/
    int status;
    double IF_FREQ = 41MHz;
    double sig_power_in;
    double sig_power_msr;
    double gen_power = 0.0;
    double calf_tt;
    double calf_gt;
    double calf_gg;
    double calf_tg;
    unsigned powerAverages=1;
    double correctionFactor;
    double rxCalfactor;
    LimitPair limits;
	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
    for(port = start_port; port<=stop_port; port++)
    {

       // caltable.resize(port);

        //Calibrate THRU THRU
        // TIME.StartTimer();
        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port),MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 0.0);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);

        //std::string message = "Please connect RF Generator Cable to port "+(std::string)CONV.UnsignedToString(UnsignedS(port))+"\n";
        //int returnval = system( message.c_str());
        //PromptUserForOk(message);
		RF.ConnectAutoCalLoadBoard(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE);

		TIME.Wait(1e-3);


		RFNH.SYNTH.ProgramSrc(35MHz, POW_LVL_0, AUTO_SEL, false);
        RFNH.AWG.SetSampleRate(123.456MHz);
        
        double ifDsaSetting = 0.0;

        
       DEBUGGIN  printf("\n");
       DEBUGGIN  printf("***************PORT = %u***************\n", port);
        for(unsigned findex = 0; findex<freqlist.size(); findex++)
        {
        
        
            if(freqlist[findex]<200MHz)
            {
                ifDsaSetting = MIN_FM_IF_DSA;
            
            
            }
            else
            {
                ifDsaSetting = MIN_IF_DSA;
            
            
            }
        
			FloatM1D lbCalf; RF.ReadAutoCalLoadBoardFactors(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freqlist[findex]), lbCalf, UTL_VOID);
			//printf("CalibrateReceiverNewBox: Read LB calfactors %0.6f %0.6f ", lbCalf[SITE_1][2], lbCalf[SITE_1][3]);
			double lbGain = MATH.Log(FloatS(lbCalf[SITE_1][2]*lbCalf[SITE_1][2] + lbCalf[SITE_1][3]*lbCalf[SITE_1][3] + 1e-21)) * 10.0;
			//printf("; Computed LB Gain as %0.2f\n", lbGain);
			double sourceCorrect = sourceGenCalfactor[freqlist[findex]] - GetCableLoss(port, freqlist[findex]) - lbGain;

            //Calibrate Thru Thru
            double maxPin = nom_max_pin[FREQINDEX(freqlist[findex])][0];
			#if USE_SMATE
				gen_power = maxPin +4.0;
			#else
				gen_power = maxPin-6.0+GeneratorPadValue;
			#endif 
            limits = limitz[0].GetLimits(freqlist[findex]); //Represents the limits for DSA values of MINIMUM
//            testResult |=CalibrateRxPath(port, NH_THRU_THRU, freqlist[findex], IF_FREQ,   gen_power, sourceGenCalfactor[freqlist[findex]], ifDsaSetting, limits);
			testResult |=CalibrateRxPath(port, NH_THRU_THRU, freqlist[findex], IF_FREQ,   gen_power, sourceCorrect, ifDsaSetting, limits);
 
            //Reset DSA's  
          //  TIME.StartTimer();
            RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF,  ifDsaSetting); 
           // RFDIAG.SetNighthawkRecvDsa(IF_DSA,2, unsigned(ifDsaSetting*4.0));
          //  FloatS timerz = TIME.StopTimer();
           // printf("time %f\n", timerz.GetScalarValue()/1us);
            RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);

            DEBUGGIN   printf("\n");
            //****************************************************************************
            //Calibrate Gain Thru
            //First Recalibrate source at a lower level on previous range
            //rxCalfactor = caltable[port-1].GetCalfactor(freqlist[findex], RFNH.MakeRxKey(NH_THRU_THRU, 0.0));
            rxCalfactor = newCaltable.Receiver[port-1].GetCalfactor(freqlist[findex], newCaltable.Receiver[port-1].MakeRxKey(NH_THRU_THRU, 0.0), status);
            
            maxPin = nom_max_pin[FREQINDEX(freqlist[findex])][1]; //Gain Thru
			#if USE_SMATE
				gen_power = maxPin +4.0;
			#else
				gen_power = maxPin-6.0+GeneratorPadValue;
			#endif 
            limits = limitz[1].GetLimits(freqlist[findex]); //Represents the limits for DSA values of MINIMUM
            SetGeneratorToLevelAndFreq(freqlist[findex] ,gen_power);
            correctionFactor = MeasureRxCalfactor((DigChannel)port, gen_power, 10, 10, IF_FREQ)-rxCalfactor;
           // correctionFactor = MeasureRxCalfactor((DigChannel)port, gen_power, 1, 1, IF_FREQ)-rxCalfactor;
   
//            testResult |= DLOG.Value(UTL_VOID, FloatS(sourceGenCalfactor[freqlist[findex]]-correctionFactor), -0.4,0.4, "dB",  "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(port))+"; TT-GT Correction; Freq "+CONV.FloatToString(FloatS(freqlist[findex])), "FAIL", UTL_VOID);
			testResult |= DLOG.Value(UTL_VOID, FloatS(sourceCorrect-correctionFactor), -0.4,0.4, "dB",  "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(port))+"; TT-GT Correction; Freq "+CONV.FloatToString(FloatS(freqlist[findex])), "FAIL", UTL_VOID);
 
            DEBUGGIN printf("correction Factor = %f  rxCalfactor = %f  genPower = %f sourceGenDeltaFactor = %f  sourceCorrection = %f  SourceGenCalfactor = %f lbGain %f\n", 
							 correctionFactor, rxCalfactor, gen_power, 
							 sourceCorrect-correctionFactor, 
							 sourceCorrect,
							 sourceGenCalfactor[freqlist[findex]], 
							 lbGain);

            //Calibrate Gain Thru
            // testResult |= CalibrateRxPath(port, NH_GAIN_THRU, freqlist[findex], IF_FREQ,   gen_power, sourceGenCalfactor[freqlist[findex]] - correctionFactor, ifDsaSetting);
             testResult |= CalibrateRxPath(port, NH_GAIN_THRU, freqlist[findex], IF_FREQ,   gen_power,   correctionFactor, ifDsaSetting, limits);
            
            //Reset DSA's back to zero
            RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF,  ifDsaSetting);
            RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);
 
            //**********************************************************************************
 
            //Calibrate Gain Gain
            //First Recalibrate source at a lower level on previous range
            //rxCalfactor = caltable[port-1].GetCalfactor(freqlist[findex], RFNH.MakeRxKey(NH_GAIN_THRU, 0.0));
            rxCalfactor = newCaltable.Receiver[port-1].GetCalfactor(freqlist[findex], newCaltable.Receiver[port-1].MakeRxKey(NH_GAIN_THRU, 0.0), status);
            maxPin = nom_max_pin[FREQINDEX(freqlist[findex])][3]; //Gain GAIN
			#if USE_SMATE
				gen_power = maxPin +4.0;
			#else
				gen_power = maxPin-6.0+GeneratorPadValue;
			#endif 
            limits = limitz[3].GetLimits(freqlist[findex]);
            SetGeneratorToLevelAndFreq(freqlist[findex] ,gen_power);
            correctionFactor = MeasureRxCalfactor((DigChannel)port, gen_power, 10, 10, IF_FREQ)-rxCalfactor;
   
//            testResult |= DLOG.Value(UTL_VOID, FloatS(sourceGenCalfactor[freqlist[findex]]-correctionFactor), -0.4,0.4, "dB",  "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(port))+"; GT-GG Correction; Freq "+CONV.FloatToString(FloatS(freqlist[findex])), "FAIL", UTL_VOID);
			testResult |= DLOG.Value(UTL_VOID, FloatS(sourceCorrect-correctionFactor), -0.4,0.4, "dB",  "RX Cal: Port"+CONV.UnsignedToString(UnsignedS(port))+"; GT-GG Correction; Freq "+CONV.FloatToString(FloatS(freqlist[findex])), "FAIL", UTL_VOID);
 
           DEBUGGIN  printf("GG correction Factor = %f  rxCalfactor = %f  genPower = %f sourceGenDeltaFactor = %f\n", correctionFactor, rxCalfactor, gen_power, sourceCorrect-correctionFactor);

            //Calibrate Gain GAIN
           //  testResult |= CalibrateRxPath(port, NH_GAIN_GAIN, freqlist[findex], IF_FREQ,   gen_power, sourceGenCalfactor[freqlist[findex]] -correctionFactor,ifDsaSetting);
            testResult |= CalibrateRxPath(port, NH_GAIN_GAIN, freqlist[findex], IF_FREQ,   gen_power,  correctionFactor,ifDsaSetting, limits);


           //Reset DSA's back to zero
            RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF,  ifDsaSetting);
            RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);

 
            //*****************************************************************************************
         DEBUGGIN    printf("\n");

          
//
//            printf(" %f  %f :  %f  %f  :  %f  \n", gen_power, sig_power_in, MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), calf_gg);
//            fprintf(datfile, " %f  %f :  %f  %f  :  %f  \n", gen_power, sig_power_in, MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), calf_gg);
//
//
//           // printf("Freq[%u] = %f  %f  %f   %f  %f     %f        :  %f   %f  %f  %f\n",findex, freqlist[findex], sourceGenCalfactor[freqlist[findex]] ,sig_power_in, sig_power_msr,   MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), -calf_tt, -calf_gt, -calf_tg, -calf_gg);
//            //fprintf(datfile, "Freq[%u] = %f  %f  %f   %f  %f     %f        :  %f   %f  %f  %f\n",findex, freqlist[findex], sourceGenCalfactor[freqlist[findex]] ,sig_power_in, sig_power_msr,   MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), -calf_tt, -calf_gt, -calf_tg, -calf_gg);
//                  // PLOT.Basic("RX Calf", "Capturedasfds", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());
//

        }

        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);
        
        ///////////////////////////////////////////////////////////////////////////////
        //Calibrate IF dsa
        //////////////////////////////////////////////////////////////////////////////
        double maxPin = nom_max_pin[FREQINDEX(2.45GHz)][0];
		#if USE_SMATE
			gen_power = maxPin +4.0;
		#else
			gen_power = maxPin-6.0+GeneratorPadValue;
		#endif 

        
		FloatM1D lbCalf; RF.ReadAutoCalLoadBoardFactors(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(2.45GHz), lbCalf, UTL_VOID);
		double lbGain = MATH.Log(FloatS(lbCalf[SITE_1][2]*lbCalf[SITE_1][2] + lbCalf[SITE_1][3]*lbCalf[SITE_1][3] + 1e-21)) * 10.0;

		int sourceGenCFIndex = 0;
		while (freqlist[sourceGenCFIndex] <= 2.45GHz && sourceGenCFIndex < freqlist.size())
		{
			sourceGenCFIndex++;
		}

		//printf("GenFactor %f, lbFactor %f, cableCF %f\n", sourceGenCalfactor[freqlist[sourceGenCFIndex]], lbGain);
		double genCorrect = sourceGenCalfactor[freqlist[sourceGenCFIndex]] - GetCableLoss(port, 2.45GHz) - lbGain ;

        testResult |= CalibrateIfDsa(port, 2.45GHz, gen_power, genCorrect, IF_FREQ, NH_THRU_THRU); 
       // testResult |= CalibrateIfDsa(port, 0.110GHz,gen_power, IF_FREQ, NH_THRU_THRU); 
        
        ///////////////////////
        //Calibrate IF Flatness
        ///////////////////////
   
    //for(freq=76MHz; freq<=110MHz; freq+=1MHz)
   // for(freq=300MHz; freq<=440MHz; freq+=10MHz)
   // for(freq=470MHz; freq<=920MHz; freq+=10MHz)
   // for(freq=1.2GHz; freq<=1.6GHz; freq+=10MHz)
   // for(freq=2.1GHz; freq<=2.5GHz; freq+=10MHz)
    //for(freq=4.2GHz; freq<=6GHz; freq+=10MHz)
    
    //93MHz, 370MHz, 700MHz, 1400MHz,  2300MHz, 5100MHz
    
        //FM Band......Need to do something different here. 
         //testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_65MHz, 93MHz );   //65MHz Filter
         //testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_200MHz, 93MHz );  //200MHz Filter   
         
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_65MHz, 370MHz );   //65MHz Filter
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_200MHz, 370MHz );  //200MHz Filter   
         
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_65MHz, 700MHz );   //65MHz Filter
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_200MHz, 700MHz );  //200MHz Filter   
        
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_65MHz, 1400MHz );   //65MHz Filter
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_200MHz, 1400MHz );  //200MHz Filter   
        
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_65MHz, 2300MHz );   //65MHz Filter
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_200MHz, 2300MHz );  //200MHz Filter   
       
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_65MHz, 5100MHz );   //65MHz Filter
         testResult |= CalibrateIfResponse(port, MSR_IF_FILTER_200MHz,5100MHz );  //200MHz Filter   
       
        
       // newCaltable.WriteToFile((std::string)(SYS.GetProgramPath() + "/CalData/Debug_RxCalfactors_Factory_RF_Port"+CONV.UnsignedToString(UnsignedS(port))+".cal"));



     //   caltable[port-1].WriteCalfactors((std::string)(SYS.GetProgramPath() + "/CalData/RxCalfactors_Factory_RF_Port"+CONV.UnsignedToString(UnsignedS(port))+".cal"));

    }

//    StringS PartNumber, SerialNumber, Revision;
//    RFDIAG.GetNighthawkBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
//    newCaltable.WriteToFile((std::string)(SYS.GetProgramPath() + "/CalData/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));

// newCaltable.ReadFromFile((std::string)(SYS.GetProgramPath() + "/CalData/Debug_RxCalfactors_Factory_RF_Port"+CONV.UnsignedToString(UnsignedS(1))+".cal"));

//    fclose(datfile);

 


    return(testResult);

}



 
void DebugCalfactors()
{

    BoolS RXCAL = false;
    BoolS IFCAL = false;
    BoolS DIGCAL = true;
    BoolS AWGCAL = false;
    BoolS DCNULLCAL = true;
    BoolS MODCAL = false;
    BoolS RMSCAL = false;
    BoolS SRCCAL = false;
    
    int sts;

    NightHawkCalTable dbgCalTable;
   
    StringS PartNumber, SerialNumber, Revision;
    RFDIAG.GetNighthawkBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    
    //dbgCalTable.ReadFromFile((std::string)(SYS.GetProgramPath() + "/CalData/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));
    dbgCalTable.ReadFromFile((std::string)("/opt/ltx_nic/calfiles/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));
    
     
    std::string dataDirectoryPath = (std::string)(SYS.GetProgramPath() + "/CalData/CALSUMMARY_SN"+SerialNumber);
    std::string command = "mkdir "+dataDirectoryPath;
    system(command.c_str());
    
    
//TTTTTTTTTTTT
//      dbgCalTable.SetStopTime();
//     std::string datetime = dbgCalTable.GetStopDateTime();
//     printf("Date and Time = %s\n", datetime.c_str());
//      dbgCalTable.WriteToFile((std::string)(SYS.GetProgramPath() + "/CalData/Debug_RxCalfactors_Factory_RF.cal"));
//    
/////    

    std::string filename;
    
    ////////////////////////////
    //Write summary data
    ////////////////////////////
    filename = dataDirectoryPath+ "/SummaryData.txt";       
    FILE *summarydatafile = NULL;
    summarydatafile  = fopen(filename.c_str(), "w");
    if(!summarydatafile )
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  
    
    std::string datetimex = dbgCalTable.GetStartDateTime();
    printf("\n\n$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n\n");
    printf("Calibration Start Time: %s", datetimex.c_str());
    fprintf(summarydatafile,"Calibration Start Time: %s", datetimex.c_str());
    datetimex = dbgCalTable.GetStopDateTime();
    printf("Calibration Stop Time: %s", datetimex.c_str());
    fprintf(summarydatafile,"Calibration Stop Time: %s", datetimex.c_str());
    printf("Calibration Duration: %f seconds\n\n", difftime(dbgCalTable.GetStopTime(), dbgCalTable.GetStartTime()));
    fprintf(summarydatafile,"Calibration Duration: %f seconds\n\n", difftime(dbgCalTable.GetStopTime(), dbgCalTable.GetStartTime()));
    
    
    std::string pn, sn, rv;
    
    dbgCalTable.GetBaseboardInfo(pn, sn, rv);
    printf("Baseboard   PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    fprintf(summarydatafile,"Baseboard   PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    
    dbgCalTable.GetSourceInfo(pn, sn, rv);
    printf("Source      PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    fprintf(summarydatafile,"Source      PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    
    dbgCalTable.GetReceiveInfo(pn, sn, rv);
    printf("FEM         PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    fprintf(summarydatafile,"FEM         PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    
    dbgCalTable.GetSynthesizerInfo(pn, sn, rv);
    printf("SYNTH       PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    fprintf(summarydatafile,"SYNTH       PN:%s  SN:%s  REV:%s\n", pn.c_str(), sn.c_str(), rv.c_str());
    
    dbgCalTable.GetDigitizerInfo(pn, sn, rv);
    printf("DIGITIZER   PN:%s  SN:%s  REV:%s\n\n", pn.c_str(), sn.c_str(), rv.c_str());
    fprintf(summarydatafile,"DIGITIZER   PN:%s  SN:%s  REV:%s\n\n", pn.c_str(), sn.c_str(), rv.c_str());
    
    
    sn = dbgCalTable.GetCalGeneratorIdString();
    printf("Calibration Generator: %s\n", sn.c_str());
    fprintf(summarydatafile,"Calibration Generator: %s\n", sn.c_str());
    
    double temper = dbgCalTable.GetTemperature();
    printf("Instrument Temperature = %f\n", temper);
    fprintf(summarydatafile, "Instrument Temperature = %f\n", temper);
    
    fflush(summarydatafile);
    fclose(summarydatafile);
   
    double calfactor;
    double ifDsaCalfactor;
   
    
 if(RXCAL)
 {

    std::vector<double> calFreqs = dbgCalTable.BuildFreqList(true, true, true, true, true, true);
    
 
    
    GainPath pathToUse = NH_THRU_THRU;
    double rxDsaToUse;
    
    for(unsigned path = 0;path<4;path++)
    {
    
        //RX Gain Paths
        pathToUse = (GainPath)path;
        for(rxDsaToUse = 0.0;rxDsaToUse<32.0;rxDsaToUse++)
        {
            //filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverPlotData_VsFreq_";
            filename = dataDirectoryPath+ "/ReceiverPlotData_VsFreq_";
            filename+="_RxDsa_"+CONV.FloatToString(FloatS(rxDsaToUse));
        
            filename+="_PATH_";
            switch(pathToUse)
            {
                case(NH_THRU_THRU):
                    filename+="THRU_THRU";            
                    break;
                case(NH_THRU_GAIN):
                    filename+="THRU_GAIN";
                    break;
                case(NH_GAIN_THRU):
                    filename+="GAIN_THRU";           
                    break;
                case(NH_GAIN_GAIN):
                    filename+="GAIN_GAIN";           
                    break;
                default:
                    filename+="THRU_THRU";
                    break;       
            }
            filename+=".dat";
    
            FILE *datafile = NULL;
            datafile = fopen(filename.c_str(), "w");
            if(!datafile)
            {
                fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
                return;
            }  
    
            int sts;
            for(unsigned findex = 0;findex<calFreqs.size();findex++)
            {
                fprintf(datafile,"%f ", calFreqs[findex]);
                for(unsigned port = 0;port<4; port++)
                {
       
                    calfactor = dbgCalTable.Receiver[port].GetCalfactor(calFreqs[findex], dbgCalTable.Receiver[port].MakeRxKey(pathToUse, rxDsaToUse), sts);
                    fprintf(datafile,"%f ", calfactor );
    
                }
                fprintf(datafile, "\n");
            }
            fclose(datafile);
        }    
        
    }
    
}


if(IFCAL)
{   
    
    for(unsigned band = 1;band<NH_NUM_BANDS;band++) //sip fm for now
    {
    //IF Response 65MHz
        
    double  stepFreq, cStep; 
    double  startFreq, cStart; 
    double  stopFreq, cStop; 
    IfResponse *ifptr;
    
    ifptr = dbgCalTable.Receiver[0].GetIf65MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
    
    //cStep = dbgCalTable.Receiver[0].ifResponse65MHz.GetFreqStep();
    //cStop = dbgCalTable.Receiver[0].ifResponse65MHz.GetFreqStop();
    //cStart = dbgCalTable.Receiver[0].ifResponse65MHz.GetFreqStart();
    
    cStep = ifptr->GetFreqStep();
    cStop = ifptr->GetFreqStop();
    cStart = ifptr->GetFreqStart();
    
    printf("Band %u  Step %f Start %f Stop %f\n", band, cStep, cStart, cStop);
    
    for(unsigned port=1;port<4;port++)
    {
        ifptr = dbgCalTable.Receiver[port].GetIf65MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
    
    
        stepFreq    = ifptr->GetFreqStep();
        stopFreq    = ifptr->GetFreqStop();
        startFreq   = ifptr->GetFreqStart();
        
        if((stepFreq!=0)&&(stopFreq!=0)&&(startFreq!=0))
        {
            if((stepFreq!=cStep)||(stopFreq!=cStop)||(startFreq!=cStart))
            {
                printf("ERROR: Start, Stop or Step Freqs are not the same across ports!\n");
                return;
            }
        }
    
    }
    
     if((cStep==0))
     {
        fprintf(stderr, "ERROR: Step Freq is Zero!\n");
        continue;
     
     }
    
    filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverPlotData_IfResponse_65MHzFilter_band"+(std::string)CONV.UnsignedToString(UnsignedS(band))+".dat";
    filename = dataDirectoryPath+ "/ReceiverPlotData_IfResponse_65MHzFilter_band"+(std::string)CONV.UnsignedToString(UnsignedS(band))+".dat";
    FILE *datafile = NULL;
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  

// cStep = 0.1MHz;
    for(double freq = cStart;freq<=cStop;freq+=cStep)
    {
        fprintf(datafile, "%f   ", freq);
        for(unsigned port = 0;port<4;port++)
        {
            ifptr = dbgCalTable.Receiver[port].GetIf65MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
            ifptr->GetCalfactor(freq, calfactor); 
            fprintf(datafile, "%f   ", calfactor);
        }
        fprintf(datafile, "\n");
    }
    fclose(datafile);
        
        
    
    //IF Response 200MHz
    ifptr = dbgCalTable.Receiver[0].GetIf200MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
    
    cStep = ifptr->GetFreqStep();
    cStop = ifptr->GetFreqStop();
    cStart = ifptr->GetFreqStart();
    
    for(unsigned port=1;port<4;port++)
    {
    
        ifptr = dbgCalTable.Receiver[port].GetIf200MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
    
        stepFreq    = ifptr->GetFreqStep();
        stopFreq    = ifptr->GetFreqStop();
        startFreq   = ifptr->GetFreqStart();
        
        if((stepFreq!=0)&&(stopFreq!=0)&&(startFreq!=0))
        {
            if((stepFreq!=cStep)||(stopFreq!=cStop)||(startFreq!=cStart))
            {
                printf("ERROR: Start, Stop or Step Freqs are not the same across ports!\n");
                return;
            }
        }
    
    }
    
     if((cStep==0))
     {
        fprintf(stderr, "ERROR: Step Freq is Zero!\n");
        continue;
     
     }
    
    //filename =(std::string)SYS.GetProgramPath() + "/CalData/ReceiverPlotData_IfResponse_200MHzFilter_band"+(std::string)CONV.UnsignedToString(UnsignedS(band))+".dat";
    filename =dataDirectoryPath+ "/ReceiverPlotData_IfResponse_200MHzFilter_band"+(std::string)CONV.UnsignedToString(UnsignedS(band))+".dat";
    datafile = NULL;
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  

  //cStep = 0.1MHz;
    for(double freq = cStart;freq<=cStop;freq+=cStep)
    {
        fprintf(datafile, "%f   ", freq);
        for(unsigned port = 0;port<4;port++)
        {
            ifptr = dbgCalTable.Receiver[port].GetIf200MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
            ifptr->GetCalfactor(freq, calfactor); 
            fprintf(datafile, "%f   ", calfactor);
        }
        fprintf(datafile, "\n");
    }
    fclose(datafile);
    
    }

}

if(DIGCAL)
{
    filename =dataDirectoryPath+ "/DigitizerDCNullCode_IfPath.dat";
    FILE *datafile = NULL;
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  
    unsigned calfactor;
    for(unsigned chan = 0;chan<4;chan++)
    {   
         calfactor = dbgCalTable.Digitizer.GetIfPathDcNull(chan);
        fprintf(datafile, "Chan %u      0x%x\n", chan, calfactor);
    
    }
    fprintf(datafile, "***************************************\n");
    for(unsigned chan = 0;chan<4;chan++)
    {
    
        for(unsigned path = 0;path<3;path++)
        {
            for(unsigned impedance = 0;impedance<2;impedance++)
            {
                DigBBCalfactors calf;
                dbgCalTable.Digitizer.GetBBCalfactor(chan, path, impedance,  calf);
                       
                fprintf(datafile, "Chan %u Path %u Impedance %u oDacGain %f oDacIntercept %f    oDacGainCodePerVolt %f  oDacNullCode %f pathGain %f pathOffset %f\n",chan, path, impedance, calf.oDacGain, calf.oDacIntercept, calf.oDacGainCodePerVolt, calf.oDacNullCode, calf.pathGain, calf.pathOffset);
            
            }
        }
    }
    
    
    
    fclose(datafile);

}
if(AWGCAL)
{
    filename =dataDirectoryPath+ "/AwgDcCal.dat";
    FILE *datafile = NULL;
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  
    
    fprintf(datafile, "#Chan    mDacOffsetSlope mDacOffsetIntercept mDacAmpSlope    mDacAmpIntercept     oDacSlope oDacIntercept\n");
    fprintf(stdout, "#Chan    mDacOffsetSlope mDacOffsetIntercept mDacAmpSlope    mDacAmpIntercept     oDacSlope oDacIntercept\n");
    double mDacOffsetSlope, mDacOffsetIntercept, mDacAmpSlope, mDacAmpIntercept, oDacSlopez, oDacInterceptz;
    for(unsigned chan = 0;chan<4;chan++)
    {   
    
        dbgCalTable.Awg.GetCalFactors(chan,mDacOffsetSlope,  mDacOffsetIntercept, 
                                        mDacAmpSlope   ,  mDacAmpIntercept, 
                                           oDacSlopez,    oDacInterceptz);
 
        fprintf(datafile, "%u   %e  %f  %f  %f  %f  %f\n", chan, mDacOffsetSlope, mDacOffsetIntercept, mDacAmpSlope, mDacAmpIntercept, oDacSlopez, oDacInterceptz);
        fprintf(stdout, "%u   %e  %f  %f  %f  %f  %f\n", chan, mDacOffsetSlope, mDacOffsetIntercept, mDacAmpSlope, mDacAmpIntercept, oDacSlopez, oDacInterceptz);
     
    
    }
    fclose(datafile);

}

if(DCNULLCAL)
{

    filename =dataDirectoryPath+ "/DcNullCal.dat";
    FILE *datafile = NULL;
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  
    

    DcNull getNull;
    DcNull getNullBypass;
    std::vector<double> freqz = dbgCalTable.BuildFreqList(true, true, true, true, true, true);
    for(int i = 0;i<freqz.size();i++)
    {
    
        getNull         = dbgCalTable.Mod.GetDcNull(freqz[i], false, sts);    //filter not bypassed
        getNullBypass   = dbgCalTable.Mod.GetDcNull(freqz[i], true, sts);    //filter not bypassed
        
        fprintf(datafile, "%f   %f  %f      %f  %f\n", freqz[i], getNull.inull, getNull.qnull, getNullBypass.inull, getNullBypass.qnull);
        fflush(datafile);   
    }
    
    fclose(datafile);
        

}
if(MODCAL)
{

    filename =dataDirectoryPath+ "/ModCal.dat";
    FILE *datafile = NULL;
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return;
    }  
    

    ModCalfactor zFactorz;
    
    std::vector<double> freqz = dbgCalTable.BuildFreqList(true, true, true, true, true, true);
    for(int i = 0;i<freqz.size();i++)
    {
    
        zFactorz         = dbgCalTable.Mod.GetModCalfactor(freqz[i], sts);   
        fprintf(datafile, "%f   %f %f  %e  %f  %f  %e\n", freqz[i],zFactorz.gainImbalance, zFactorz.quadPhaseError,zFactorz.iqSkew ,zFactorz.gainImbalanceBypass, zFactorz.quadPhaseErrorBypass,zFactorz.iqSkewBypass );
        fflush(datafile);   
    }
    
    fclose(datafile);
        

}


if(RMSCAL)
{

    
    FILE *datafile = NULL;
    
    
    
    
    for(unsigned port = 0;port<4;port++)
    {
        filename = dataDirectoryPath+"/RmsCalPort"+(std::string)CONV.UnsignedToString(UnsignedS(port+1))+".dat";
    
        datafile = fopen(filename.c_str(), "w");
        if(!datafile)
        {
            fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
            return;
        }  
 
        dbgCalTable.Detectors[port].WriteDebugToFile(datafile); 
        fclose(datafile);

    }



}

if(SRCCAL)
{

    FILE *datafile = NULL;
    
    
    std::vector<double> calfreqs = dbgCalTable.BuildFreqList(true, true, true, true, true, true);
    
    for(int i=0;i<calfreqs.size();i++)
    {
        filename = dataDirectoryPath+"/SourceCal"+(std::string)CONV.FloatToString(FloatS(calfreqs[i]))+".dat";
    
        datafile = fopen(filename.c_str(), "w");
        if(!datafile)
        {
            fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
            return;
        }  
        double dsa1, dsa2;
        double cgg, ctg, ctt;
        for(double totalatten = 0; totalatten<63; totalatten+=1.0) //1dB steps
        {


                if(totalatten  < 31.75)
                {    dsa1 = totalatten;
                   dsa2 = 0.0;


                } else
                {
                    dsa2 = totalatten- dsa1;

                }
   
            unsigned long Key = dbgCalTable.Source.MakeRangeKey(NH_THRU_THRU, dsa1, dsa2);
         
            cgg = dbgCalTable.Source.GetCalfactor(calfreqs[i], dbgCalTable.Source.MakeRangeKey(NH_GAIN_GAIN, dsa1, dsa2), sts);
            ctg = dbgCalTable.Source.GetCalfactor(calfreqs[i], dbgCalTable.Source.MakeRangeKey(NH_THRU_GAIN, dsa1, dsa2), sts);
            ctt = dbgCalTable.Source.GetCalfactor(calfreqs[i], dbgCalTable.Source.MakeRangeKey(NH_THRU_THRU, dsa1, dsa2), sts);

       
            fprintf(datafile, "%f   %f  %f  %f\n", totalatten, cgg, ctg, ctt);
        
        
        }
 
 
  
        fclose(datafile);

    }

   
     ///Write plots over frequency
        double dsa1, dsa2;
        double cgg, ctg, ctt;
        for(double totalatten = 0; totalatten<63; totalatten+=1.0) //1dB steps
        {


                if(totalatten  < 31.75)
                {    dsa1 = totalatten;
                   dsa2 = 0.0;


                } else
                {
                    dsa2 = totalatten- dsa1;

                }
                
                
        filename = dataDirectoryPath+"/SourceCalOverFreqAtten"+(std::string)CONV.FloatToString(FloatS(totalatten))+".dat";
    
        datafile = fopen(filename.c_str(), "w");
        if(!datafile)
        {
            fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
            return;
        }  
                
                for(int i=0;i<calfreqs.size();i++)
            {
            unsigned long Key = dbgCalTable.Source.MakeRangeKey(NH_THRU_THRU, dsa1, dsa2);
            int sts;
            cgg = dbgCalTable.Source.GetCalfactor(calfreqs[i], dbgCalTable.Source.MakeRangeKey(NH_GAIN_GAIN, dsa1, dsa2), sts);
            ctg = dbgCalTable.Source.GetCalfactor(calfreqs[i], dbgCalTable.Source.MakeRangeKey(NH_THRU_GAIN, dsa1, dsa2), sts);
            ctt = dbgCalTable.Source.GetCalfactor(calfreqs[i], dbgCalTable.Source.MakeRangeKey(NH_THRU_THRU, dsa1, dsa2), sts);

       
            fprintf(datafile, "%f   %f  %f  %f\n", calfreqs[i], cgg, ctg, ctt);
            
            }
         fclose(datafile);

        }
 
 
  
     




}

    command = "zip -r " + dataDirectoryPath +" "+dataDirectoryPath;
    system(command.c_str());

}





IntS CalibrateSourceGenNominal()
{

	FloatM meterReading;
	FloatM level = 0;

    //Check for gen

	#if USE_SMATE
		GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );
		if(!GPIB.Detect(CAL_GEN_ADDR))
		{
			fprintf(stderr, "ERROR::CalibrateSourceGen() --> Generator Not Found on GPIB Address %u\n", CAL_GEN_ADDR);
			return(-1);
		}

		StringS generator_id;
		GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
		generator_id = GPIB.Listen(CAL_GEN_ADDR);

		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    sourceGenCalfactor.clear();

    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
        //Set to RX mode, Crank up DSA, set to GAIn/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }
    RFNH.SYNTH.ProgramMsr(1GHz, POW_LVL_3);


    //std::string message = "Please connect power meter to RF Generator Cable using SMA thru";
    //PromptUserForOk(message);
	RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);	// using Slot216_RF_1 here as I think any Nighthawk pin would suffice.
	TIME.Wait(1e-3);


    //Calibrate Source Generator at 0dBm
    //std::vector<double> freqlist = RFNH.BuildFreqList();

    std::vector<double> freqlist;

    double start_freq =  100MHz;
    double stop_freq  =  6GHz;
    double step_freq  =  100MHz;

    for(double freq = start_freq; freq<=stop_freq; freq+=step_freq)
       freqlist.push_back(freq);
        
        
    // for(double freq = start_freq; freq<=300MHz; freq+=10MHz)
    //    freqlist.push_back(freq);

    double gen_power = 0.0;
    double measure_power = 0.0;
    double cal_factor = 0.0;
    for(unsigned findex = 0; findex<freqlist.size(); findex++)
    {

		#if USE_SMATE
			StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[findex]));
			GPIB.Talk(CAL_GEN_ADDR, gen_string);
			gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
			GPIB.Talk(CAL_GEN_ADDR, gen_string);
		#endif

		#if USE_SGS_6G_ATN
			sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
		#endif

		#if USE_VAUNIX
			RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
		#endif

		TIME.Wait(10ms);
        //measure_power = meter.MeasurePowerDbm(freqlist[findex], gen_power);
		RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freqlist[findex], meterReading, UTL_VOID);
		measure_power = meterReading[SITE_1];

        cal_factor = gen_power - measure_power;
        printf("Freq = %f  Level = %f   Measured = %f   Cal Factor = %f\n", freqlist[findex], gen_power, measure_power, cal_factor);

        sourceGenCalfactor[freqlist[findex]] = cal_factor;

    }


	#if USE_SMATE
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    //Save the data somewhere
    FILE *calfile = NULL;
    //    std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal_Nominal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal_Nominal.dat");
    calfile = fopen(filename.c_str(), "wb");
    if(!calfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
        return(-1);
    }

    std::map<double, double>::iterator it;
    for(it = sourceGenCalfactor.begin(); it!=sourceGenCalfactor.end(); it++)
    {
        double freq = (*it).first;
        double calf = (*it).second;
        fwrite(&freq, 1, sizeof(freq), calfile);
        fwrite(&calf, 1, sizeof(calf), calfile);

    }

    fclose(calfile);
    calfile = NULL;

    return(0);


}


IntS BuildNomGainLookup()
{


    TMResultM testResult = TM_PASS;

    sourceGenCalfactor.clear();

    /*0pen the file for reading bytes*/
    FILE *calfile = NULL;
    //    std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal_Nominal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal_Nominal.dat");
    calfile = fopen (filename.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(stderr, "Error opening calfile!!\n");
        return(CAL_FILE_ERROR);
    }
    fpos_t  current_fpos;
    long	file_size;
    int sts = 0;
    unsigned result;
    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    sts = fsetpos(calfile, &current_fpos);
    unsigned long bytes_read = 0;

    while(!feof(calfile))
    {

        if(bytes_read+sizeof(double)*2  > file_size)
        {
//            printf("BREAK1\n");
            break;

        }

        double freq, calfactor;
        //Get the entry type
        result = fread(&freq, 1,sizeof(freq),calfile);
        if(result != sizeof(freq))
        {
            fprintf(stderr, "ERROR reading\n");
            return(-1);
        }


        result = fread(&calfactor, 1,sizeof(calfactor),calfile);
        if(result != sizeof(calfactor))
        {
            fprintf(stderr, "ERROR reading\n");
            return(CAL_FILE_ERROR);
        }
        bytes_read += (sizeof(double)*2);
        sourceGenCalfactor[freq] = calfactor;

        printf("Freq = %f   Calf = %f Bytes Read = %lu  file size = %lu  \n", freq, calfactor, bytes_read, file_size);

    }

    fclose(calfile);
    calfile = NULL;

    //Check for gen

	#if USE_SMATE
		GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );

		StringS generator_id;
		GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
		generator_id = GPIB.Listen(CAL_GEN_ADDR);

		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR INT");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR EXT");
		
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:EXT:FREQ 10MHz");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
        //Set to RX mode, Crank up DSA, set to GAIn/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }
    RFNH.SYNTH.ProgramMsr(1.2345GHz, POW_LVL_3);
    RFNH.AWG.SetSampleRate(123.456MHz);


    std::vector<double> freqlist;

    //double start_freq = 100MHz;
   // double stop_freq  = 6GHz;
   // double step_freq  = 100MHz;
    
    double start_freq =  100MHz;
    double stop_freq  =  6GHz;
    double step_freq  =  100MHz;

  

     for(double freq = start_freq; freq<=stop_freq; freq+=step_freq)
         freqlist.push_back(freq);
   // for(double freq = start_freq; freq<=300MHz; freq+=10MHz)
   //      freqlist.push_back(freq);
// freqlist.clear();
// freqlist.push_back(2.4GHz);

    unsigned start_port = 1;
    unsigned stop_port = 4;
    unsigned port;
    double IF_FREQ = 41MHz;   //20.08MHz;  //20.48MHz;
    double gen_power = 0.0;
    double FS = 81.92MHz;
    unsigned N = 8192;  //1024;
    unsigned AVGS = 1;
    UnsignedS bin = MD_MATH.BinNumberReal(IF_FREQ, FS, N);

    FloatS1D cap(N);
    FloatS1D fd(N/2+1);
    FloatS1D fdb(N/2+1);

    double sig_power_in;
    double sig_power_msr;
    double calf_tt;
    double calf_gt;
    double calf_gg;
    double calf_tg;


	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
    for(port = start_port; port<=stop_port; port++)
    {
        //Calibrate THRU THRU
        // TIME.StartTimer();
        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port),MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 0.0);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);

//   RFNH.DIG.SetTestPattern(DIG_CHAN_1, DIG_NORMAL);
//   RFNH.DIG.SetTestPattern(DIG_CHAN_2, DIG_NORMAL);
//   RFNH.DIG.SetTestPattern(DIG_CHAN_3, DIG_NORMAL);
//   RFNH.DIG.SetTestPattern(DIG_CHAN_4, DIG_NORMAL);

        //std::string message = "Please connect RF Generator Cable to port "+(std::string)CONV.UnsignedToString(UnsignedS(port))+"\n";
        //int returnval = system( message.c_str());
        //PromptUserForOk(message);
		RF.ConnectAutoCalLoadBoard(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE);	
		TIME.Wait(1e-3);

        printf("\n");
        printf("***************PORT = %u***************\n", port);
        for(unsigned findex = 0; findex<freqlist.size(); findex++)
        {

           float max_tt, min_tt, max_tg, min_tg, max_gt, min_gt;
           if(!sourceGenCalfactor.count(freqlist[findex]))
                printf("*******Source Gen Calfactor not found!\n");

            //THRU THRU
            gen_power = -25.0;  //-15.0;

			#if USE_SMATE
				StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[findex]));
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            
            if(freqlist[findex] == 120MHz)
                TIME.Wait(0ms);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);
            max_tt = MATH.Max(cap);
            min_tt = MATH.Min(cap);

            //    printf("TT Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());

			FloatM1D lbCalf; RF.ReadAutoCalLoadBoardFactors(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freqlist[findex]), lbCalf, UTL_VOID);
			double lbGain = MATH.Log(FloatS(lbCalf[SITE_1][2]*lbCalf[SITE_1][2] + lbCalf[SITE_1][3]*lbCalf[SITE_1][3] + 1e-21)) * 10.0;
            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_tt = sig_power_in - sig_power_msr;

    //PLOT.Basic("RX Calf", "Capture", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());
    //PLOT.Basic("RX Calf", "CaptureSpec", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), fdb, PLOT.GetConfigLine());


            ///////GT
            gen_power = -35.0;  //-25.0;

			#if USE_SMATE
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]-IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);
            max_gt = MATH.Max(cap);
            min_gt = MATH.Min(cap);
            //    printf("GT Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());


            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_gt = sig_power_in - sig_power_msr;

            ///////TG
            gen_power = -35.0;  //-25.0;

			#if USE_SMATE
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, PATH_ON, MSR_IF_FILTER_65MHz);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]-IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);

            max_tg = MATH.Max(cap);
            min_tg = MATH.Min(cap);

            //  printf("TG Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());


            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_tg = sig_power_in - sig_power_msr;


            ///////GG
            gen_power = -48.0;  //-45.0;

			#if USE_SMATE
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				gen_power = -35.0; // as low as you can go.
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_BYPASS, PATH_ON, MSR_IF_FILTER_65MHz);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]-IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);

            //     printf("GG Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());
            //PLOT.Basic("RX Calf", "Capture", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());


            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
			fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_gg = sig_power_in - sig_power_msr;


            printf("Freq[%u] = %f  %f  %f   %f  %f  %f  %f  %f  %f %f  %f     %f        :  %f   %f  %f  %f\n",findex, freqlist[findex], sourceGenCalfactor[freqlist[findex]] ,sig_power_in, sig_power_msr, max_tt, min_tt, max_gt, min_gt, max_tg, min_tg,  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), -calf_tt, -calf_gt, -calf_tg, -calf_gg);
            // PLOT.Basic("RX Calf", "Capturedasfds", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());
            //  PLOT.Basic("RX Calf", "CaptureSpec", "Spec"+CONV.FloatToString(FloatS(freqlist[findex])), fdb, PLOT.GetConfigLine());


        }

        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }



    return(0);
}
IntS BuildNomGainLookupNewBox()
{


    TMResultM testResult = TM_PASS;

    sourceGenCalfactor.clear();

    /*0pen the file for reading bytes*/
    FILE *calfile = NULL;
    //    std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal_Nominal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal_Nominal.dat");
    calfile = fopen (filename.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(stderr, "Error opening calfile!!\n");
        return(CAL_FILE_ERROR);
    }
    fpos_t  current_fpos;
    long	file_size;
    int sts = 0;
    unsigned result;
    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    sts = fsetpos(calfile, &current_fpos);
    unsigned long bytes_read = 0;

    while(!feof(calfile))
    {

        if(bytes_read+sizeof(double)*2  > file_size)
        {
//            printf("BREAK1\n");
            break;

        }

        double freq, calfactor;
        //Get the entry type
        result = fread(&freq, 1,sizeof(freq),calfile);
        if(result != sizeof(freq))
        {
            fprintf(stderr, "ERROR reading\n");
            return(-1);
        }


        result = fread(&calfactor, 1,sizeof(calfactor),calfile);
        if(result != sizeof(calfactor))
        {
            fprintf(stderr, "ERROR reading\n");
            return(CAL_FILE_ERROR);
        }
        bytes_read += (sizeof(double)*2);
        sourceGenCalfactor[freq] = calfactor;

        printf("Freq = %f   Calf = %f Bytes Read = %lu  file size = %lu  \n", freq, calfactor, bytes_read, file_size);

    }

    fclose(calfile);
    calfile = NULL;

    //Check for gen

	#if USE_SMATE
		GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );

		StringS generator_id;
		GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
		generator_id = GPIB.Listen(CAL_GEN_ADDR);

		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR INT");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR EXT");
		
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:EXT:FREQ 10MHz");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
        //Set to RX mode, Crank up DSA, set to GAIn/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }
    RFNH.SYNTH.ProgramMsr(1.2345GHz, POW_LVL_3);
    RFNH.AWG.SetSampleRate(123.456MHz);


    std::vector<double> freqlist;

    //double start_freq = 100MHz;
   // double stop_freq  = 6GHz;
   // double step_freq  = 100MHz;
    
    double start_freq =  100MHz;
    double stop_freq  =  6GHz;
    double step_freq  =  100MHz;

  

     for(double freq = start_freq; freq<=stop_freq; freq+=step_freq)
         freqlist.push_back(freq);
   // for(double freq = start_freq; freq<=300MHz; freq+=10MHz)
   //      freqlist.push_back(freq);
// freqlist.clear();
// freqlist.push_back(2.4GHz);

    unsigned start_port = 1;
    unsigned stop_port = 4;
    unsigned port;
    double IF_FREQ = 41MHz;   //20.08MHz;  //20.48MHz;
    double gen_power = 0.0;
    double FS = 81.92MHz;
    unsigned N = 8192;  //1024;
    unsigned AVGS = 1;
    UnsignedS bin = MD_MATH.BinNumberReal(IF_FREQ, FS, N);

    FloatS1D cap(N);
    FloatS1D fd(N/2+1);
    FloatS1D fdb(N/2+1);

    double sig_power_in;
    double sig_power_msr;
    double calf_tt;
    double calf_gt;
    double calf_gg;
    double calf_tg;

	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
    for(port = start_port; port<=stop_port; port++)
    {
        //Calibrate THRU THRU
        // TIME.StartTimer();
        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port),MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 0.0);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);

//   RFNH.DIG.SetTestPattern(DIG_CHAN_1, DIG_NORMAL);
//   RFNH.DIG.SetTestPattern(DIG_CHAN_2, DIG_NORMAL);
//   RFNH.DIG.SetTestPattern(DIG_CHAN_3, DIG_NORMAL);
//   RFNH.DIG.SetTestPattern(DIG_CHAN_4, DIG_NORMAL);

        //std::string message = "Please connect RF Generator Cable to port "+(std::string)CONV.UnsignedToString(UnsignedS(port))+"\n";
        //int returnval = system( message.c_str());
        //PromptUserForOk(message);
		RF.ConnectAutoCalLoadBoard(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE);	
		TIME.Wait(1e-3);

        printf("\n");
        printf("***************PORT = %u***************\n", port);
        for(unsigned findex = 0; findex<freqlist.size(); findex++)
        {

           float max_tt, min_tt, max_tg, min_tg, max_gt, min_gt;
           if(!sourceGenCalfactor.count(freqlist[findex]))
                printf("*******Source Gen Calfactor not found!\n");

            //THRU THRU
            gen_power = -25.0;  //-15.0;
			
			#if USE_SMATE
				//StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[findex]));
				//GPIB.Talk(CAL_GEN_ADDR, gen_string);
				//gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				//GPIB.Talk(CAL_GEN_ADDR, gen_string);
				StringS gen_string;
			#endif 

			SetGeneratorToLevelAndFreq(freqlist[findex] ,gen_power);

          //  RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
          //  RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);
            
            SetupReceiverPath(port, freqlist[findex], NH_THRU_THRU, 0.0, 15.0);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            
            if(freqlist[findex] == 120MHz)
                TIME.Wait(0ms);

            TIME.Wait(10ms);
            
           
            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);
            max_tt = MATH.Max(cap);
            min_tt = MATH.Min(cap);

            //    printf("TT Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());

			FloatM1D lbCalf; RF.ReadAutoCalLoadBoardFactors(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freqlist[findex]), lbCalf, UTL_VOID);
			double lbGain = MATH.Log(FloatS(lbCalf[SITE_1][2]*lbCalf[SITE_1][2] + lbCalf[SITE_1][3]*lbCalf[SITE_1][3] + 1e-21)) * 10.0;
            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_tt = sig_power_in - sig_power_msr;

    //PLOT.Basic("RX Calf", "Capture", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());
    //PLOT.Basic("RX Calf", "CaptureSpec", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), fdb, PLOT.GetConfigLine());


            ///////GT
            gen_power = -35.0;  //-25.0;

			#if USE_SMATE
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

           // RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
           // RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);
            
            SetupReceiverPath(port, freqlist[findex], NH_GAIN_THRU, 0.0, 15.0);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);
            max_gt = MATH.Max(cap);
            min_gt = MATH.Min(cap);
            //    printf("GT Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());


            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_gt = sig_power_in - sig_power_msr;

            ///////TG
            gen_power = -35.0;  //-25.0;

			#if USE_SMATE
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            //RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
            //RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, PATH_ON, MSR_IF_FILTER_65MHz);
            
            SetupReceiverPath(port, freqlist[findex], NH_THRU_GAIN, 0.0, 15.0);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);

            max_tg = MATH.Max(cap);
            min_tg = MATH.Min(cap);

            //  printf("TG Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());


            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_tg = sig_power_in - sig_power_msr;


            ///////GG
            gen_power = -48.0;  //-45.0;

			#if USE_SMATE
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				gen_power = -35.0;  // as low as you can go
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            //RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 15.0);
            //RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_BYPASS, PATH_ON, MSR_IF_FILTER_65MHz);
            
            SetupReceiverPath(port, freqlist[findex], NH_GAIN_GAIN, 0.0, 15.0);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);

            TIME.Wait(10ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);

            //     printf("GG Min Max = %f  %f   \n",  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue());
            //PLOT.Basic("RX Calf", "Capture", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());


            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_gg = sig_power_in - sig_power_msr;


            printf("Freq[%u] = %f  %f  %f   %f  %f  %f  %f  %f  %f %f  %f     %f        :  %f   %f  %f  %f\n",findex, freqlist[findex], sourceGenCalfactor[freqlist[findex]] ,sig_power_in, sig_power_msr, max_tt, min_tt, max_gt, min_gt, max_tg, min_tg,  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), -calf_tt, -calf_gt, -calf_tg, -calf_gg);
            // PLOT.Basic("RX Calf", "Capturedasfds", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());
            //  PLOT.Basic("RX Calf", "CaptureSpec", "Spec"+CONV.FloatToString(FloatS(freqlist[findex])), fdb, PLOT.GetConfigLine());


        }

        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }










    return(0);
}

IntS RxP1Sweep()
{

    sourceGenCalfactor.clear();

    /*0pen the file for reading bytes*/
    FILE *calfile = NULL;
    //    std::string filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverFactory_CableGenCal_Nominal.dat";
    std::string filename = GetCalDataPath("NightHawk_ReceiverFactory_CableGenCal_Nominal.dat");
    calfile = fopen (filename.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(stderr, "Error opening calfile!!\n");
        return(CAL_FILE_ERROR);
    }
    fpos_t  current_fpos;
    long	file_size;
    int sts = 0;
    unsigned result;
    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    sts = fsetpos(calfile, &current_fpos);
    unsigned long bytes_read = 0;

    while(!feof(calfile))
    {

        if(bytes_read+sizeof(double)*2  > file_size)
        {
//            printf("BREAK1\n");
            break;

        }

        double freq, calfactor;
        //Get the entry type
        result = fread(&freq, 1,sizeof(freq),calfile);
        if(result != sizeof(freq))
        {
            fprintf(stderr, "ERROR reading\n");
            return(-1);
        }


        result = fread(&calfactor, 1,sizeof(calfactor),calfile);
        if(result != sizeof(calfactor))
        {
            fprintf(stderr, "ERROR reading\n");
            return(CAL_FILE_ERROR);
        }
        bytes_read += (sizeof(double)*2);
        sourceGenCalfactor[freq] = calfactor;

        printf("Freq = %f   Calf = %f Bytes Read = %lu  file size = %lu  \n", freq, calfactor, bytes_read, file_size);

    }

    fclose(calfile);
    calfile = NULL;
    
    
    
    
    
    
    FILE *datafile = NULL;
    filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverP1Sweep_512avg_THRU_THRU_R3.dat";

    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return(-1);
    }
    
 
   FILE *cxfile = NULL;
    filename = (std::string)SYS.GetProgramPath() + "/CalData/ReceiverP1Data_THRU_THRU_R3.dat";

    cxfile = fopen(filename.c_str(), "w");
    if(!cxfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!  !!!!\n");
        return(-1);
    }
    
    

    //Check for gen
	#if USE_SMATE
		GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );

		StringS generator_id;
		GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
		generator_id = GPIB.Listen(CAL_GEN_ADDR);

		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:FREQ 1GHz");
		GPIB.Talk(CAL_GEN_ADDR, "SOUR1:POW -110dBm");
		GPIB.Talk(CAL_GEN_ADDR, "OUTPUT1:STAT ON");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR INT");
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:SOUR EXT");
		
		GPIB.Talk(CAL_GEN_ADDR, "ROSC:EXT:FREQ 10MHz");
	#endif

	#if USE_SGS_6G_ATN
		sgs6GGen->SetFrequencyAndLevel(1e9, -110);
	#endif

	#if USE_VAUNIX
		RF.SetAutoCalLoadBoardExternalSource (-30.0, 5e9);
	#endif

    RFNH.Initialize();
    for (unsigned i = 0; i<RFNH_PORTS; i++)
    {
        //Set to RX mode, Crank up DSA, set to GAIn/GAIN with HPF
        //Set measure LO in the stopband of the filter
        RFNH.FEM.SetFeMode(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.ZeroBasedIndexToPort(i), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.ZeroBasedIndexToPort(i), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }
    RFNH.SYNTH.ProgramMsr(1.2345GHz, POW_LVL_3);
    RFNH.AWG.SetSampleRate(123.456MHz);


    std::vector<double> freqlist;

    //double start_freq = 100MHz;
   // double stop_freq  = 6GHz;
   // double step_freq  = 100MHz;
    
    double start_freq =  100MHz;
    double stop_freq  =  6GHz;
    double step_freq  =  100MHz;

  

     for(double freq = start_freq; freq<=stop_freq; freq+=step_freq)
         freqlist.push_back(freq);


  unsigned start_port = 1;
    unsigned stop_port = 1;
    unsigned port;
    double IF_FREQ = 41MHz;   //20.08MHz;  //20.48MHz;
    double gen_power = 0.0;
    double FS = 81.92MHz;
    unsigned N = 8192;  //1024;
    unsigned AVGS = 512;
    UnsignedS bin = MD_MATH.BinNumberReal(IF_FREQ, FS, N);

    FloatS1D cap(N);
    FloatS1D fd(N/2+1);
    FloatS1D fdb(N/2+1);

    double sig_power_in;
    double sig_power_msr;
    double calf_tt;
    double calf_gt;
    double calf_gg;
    double calf_tg;
    double ssig_gain;

	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
    for(port = start_port; port<=stop_port; port++)
    {
        //Calibrate THRU THRU
        // TIME.StartTimer();
        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port),MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 0.0);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 0.0);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);



        //std::string message = "Please connect RF Generator Cable to port "+(std::string)CONV.UnsignedToString(UnsignedS(port))+"\n";
        //int returnval = system( message.c_str());
        //PromptUserForOk(message);
		RF.ConnectAutoCalLoadBoard(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE);	
		TIME.Wait(1e-3);

        printf("\n");
        printf("***************PORT = %u***************\n", port);
        for(unsigned findex = 0; findex<freqlist.size(); findex++)
        {

           float max_tt, min_tt, max_tg, min_tg, max_gt, min_gt;
           if(!sourceGenCalfactor.count(freqlist[findex]))
                printf("*******Source Gen Calfactor not found!\n");
            ssig_gain = 0.0;
            bool cfound = false;
           // for(gen_power = -60.0;gen_power<0.0;gen_power+=0.25)
            for(gen_power = -60.0;gen_power<20.0;gen_power+=0.25)
            {
             
           // gen_power = -25.0;  //-15.0;

			#if USE_SMATE
				StringS gen_string = "SOUR1:FREQ " + CONV.FloatToString(FloatS(freqlist[findex]));
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
				gen_string = "SOUR1:POW "+CONV.FloatToString(FloatS(gen_power));;
				GPIB.Talk(CAL_GEN_ADDR, gen_string);
			#endif

			#if USE_SGS_6G_ATN
				sgs6GGen->SetFrequencyAndLevel(freqlist[findex], gen_power);
			#endif

			#if USE_VAUNIX
				RF.SetAutoCalLoadBoardExternalSource (gen_power, (freqlist[findex] < 5e9)? 5e9 : ((freqlist[findex] > 10e9)? 10e9 :freqlist[findex]));
			#endif

            RFNH.FEM.SetDsa (RFNH.FEM.IndexToPort(port), MSR_DSA_IF, 0.0);
           // RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), BYPASS, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);
          //  RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_BYPASS, PATH_ON, MSR_IF_FILTER_65MHz);
          // RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_BYPASS, BYPASS, MSR_IF_FILTER_65MHz);
          
            SetupReceiverPath(port, freqlist[findex], NH_THRU_THRU, 0.0, 0.0);
            //SetupReceiverPath(port, freqlist[findex], NH_GAIN_THRU, 0.0, 0.0);
          // SetupReceiverPath(port, freqlist[findex], NH_GAIN_GAIN, 0.0, 0.0);

            RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            //RFNH.SYNTH.ProgramMsr(freqlist[findex]+IF_FREQ, POW_LVL_3);
            
            if(freqlist[findex] == 120MHz)
                TIME.Wait(0ms);

            TIME.Wait(15ms);

            RFNH.DIG.CaptureCW((DigChannel)port, FS, N, AVGS, cap);
            max_tt = MATH.Max(cap);
            min_tt = MATH.Min(cap);

         
			FloatM1D lbCalf; RF.ReadAutoCalLoadBoardFactors(rfpin[port-1], RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freqlist[findex]), lbCalf, UTL_VOID);
			double lbGain = MATH.Log(FloatS(lbCalf[SITE_1][2]*lbCalf[SITE_1][2] + lbCalf[SITE_1][3]*lbCalf[SITE_1][3] + 1e-21)) * 10.0;
            sig_power_in = gen_power - sourceGenCalfactor[freqlist[findex]] + GetCableLoss(port, freqlist[findex]) + lbGain;
            fd = MATH.PowerFFT(cap)+1e-18;
            fdb = CONV.VoltsTodBm(MATH.Sqrt(fd/2.0), 50.0); //Debug

            sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
            calf_tt = sig_power_in - sig_power_msr;         //This is RX gain
    if(ssig_gain == 0.0)
        ssig_gain = calf_tt;
        
        fprintf(datafile, "%f %f %f %f\n", freqlist[findex], sig_power_in, max_tt, -calf_tt);
        fflush(datafile);
        
        if((fabs(calf_tt-ssig_gain) > 1.0)&&!cfound)
        {
            fprintf(cxfile, "%f  %f  %f  %f %f\n", freqlist[findex], sig_power_in, max_tt, calf_tt, ssig_gain);
            fflush(cxfile);
            cfound = true;
        }
        
            printf("Freq[%u] = %f  %f  %f   %f  %f  %f  %f  %f  %f %f  %f     %f        :  %f   %f  %f  %f\n",findex, freqlist[findex], sourceGenCalfactor[freqlist[findex]] ,sig_power_in, sig_power_msr, max_tt, min_tt, max_gt, min_gt, max_tg, min_tg,  MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), -calf_tt, -calf_gt, -calf_tg, -calf_gg);
            // PLOT.Basic("RX Calf", "Capturedasfds", "CAP"+CONV.FloatToString(FloatS(freqlist[findex])), cap, PLOT.GetConfigLine());
            //  PLOT.Basic("RX Calf", "CaptureSpec", "Spec"+CONV.FloatToString(FloatS(freqlist[findex])), fdb, PLOT.GetConfigLine());

            }
             printf("\n");
            if(!cfound)
            {
               fprintf(cxfile, "%f  %f  %f  %f %f\n", freqlist[findex], sig_power_in, max_tt, calf_tt, ssig_gain);
                fflush(cxfile);
                }
        }


        RFNH.FEM.SetFeMode(RFNH.FEM.IndexToPort(port), MSR_FE_MEASURE);
        RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(port), MSR_DSA_RX, 31.75);
        RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(port), PATH_ON, MSR_FILTER_3P1, PATH_ON, MSR_IF_FILTER_65MHz);


    }


    fclose(cxfile);

    fclose(datafile);





    return(0);
}


void TestWinstonRx()
{
    RFNH.LoadCalfactors();

    double cfreq =2.432GHz;  // 6GHz; // 2.432GHz;
    double iffreq = 41MHz;
    double calfactor = 10.508;   //11.72;   //10.508;
    SetGeneratorToLevelAndFreq(cfreq ,0.0);
    FloatSL error;
  
    for(double gen_power = 0.0;gen_power>-80.0dBm;gen_power-=0.25)
    {

        SetGeneratorToLevelAndFreq(cfreq ,gen_power+calfactor);
        double calf = RFNH.SetupReceiver(NH_P1, cfreq, iffreq, gen_power+3.0, true);
        TIME.Wait(10ms);
        if(CheckForOverrange(DIG_CHAN_1))
            printf("*****OVERRANGE\n");
        double power =  MeasurePower(DIG_CHAN_1, 10, 3, iffreq);
        
        error.PushBack(power+calf-gen_power);
        
        printf("                        Power = %f   %f     %f\n", power+calf, gen_power, power+calf-gen_power);
        
        
    }


    //PLOT.TimeArray("RxTest", "Loop", "error", error);


}
 

void MeasureTemp()
{
double measurementvalue = RFNH.SRC.ReadAdcVoltage(IQ_LOG_DET,1 );
printf("measure = %f\n", measurementvalue);
 measurementvalue =RFNH.SRC.ReadAdcVoltage(P3P3V, 1);
printf("measure = %f\n", measurementvalue);
 measurementvalue =RFNH.SRC.ReadAdcVoltage(P5V_PA2_MONITOR, 1);
printf("measure = %f\n", measurementvalue);
 measurementvalue =RFNH.SRC.ReadAdcVoltage(P8V_LNA2_MONITOR, 1);
printf("measure = %f\n", measurementvalue);
    double temper = RFNH.SRC.ReadTemperature();

    printf("temperature = %f\n", temper);


}

void TestSource()
{
    RFNH.LoadCalfactors();
    std::vector<unsigned> ports;
    std::vector<double> levels;
    
    ports.push_back(1);
      ports.push_back(2);
    levels.push_back(10.0);
   levels.push_back(0.0);
   double freq = 1020MHz;
   
   
   SetAwgCalfactors();
   
    RFNH.SetSourceLevel( ports, freq,  levels); 
    int sts;
    
        //Must set these
        DcNull nullz =  newCaltable.Mod.GetDcNull(freq, false, sts);
        ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(freq,sts);
    
    
      

        RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
        RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
        RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
        RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);
        
        
        
        


}


void TestDigitizerRead()
{
    unsigned port = 1;
    double IF_FREQ = 5MHz;
    unsigned N = 8192;
    FloatS1D wave;
    UnsignedS1D waveU;
    
       
    RFNH.SetSource(NH_P1, 800MHz, 10, 0, 10, NH_GAIN_GAIN);
    
     RFNH.SetupReceiver(NH_P1, 800MHz, IF_FREQ, 5.0, true);
           
    RFNH.FEM.SetFeMode(NH_P1, MSR_FE_LPBK);
    
    RFNH.DIG.SetSampleRate(80MHz);
    RFNH.DIG.StartCapture(N, 1, 1.0);
    
    RFNH.DIG.ReadWaveform(DIG_CHAN_1, N, wave);
    RFNH.DIG.ReadWaveformRaw(DIG_CHAN_1, N, waveU);
    
     //PLOT.TimeArray("Wave", "Testing", "blah", wave);
     //PLOT.TimeArray("Wave", "TestingUns", "blah", waveU);
    // unsigned flip=0x80000000;
     
       waveU=waveU>>16;
      //waveU|=0x80000000;
     //flip=flip>>1;
    // waveU^=flip;
    
    IntS1D b(waveU.GetSize());
    for(int i = 0;i<waveU.GetSize();i++)
        b[i]=(short)waveU[i];
     
       
//PLOT.TimeArray("Wave", "TestingUns", "blaha", waveU);
//PLOT.TimeArray("Wave", "TestingUns", "blaha", b);
     

}
void Test900Filter2()
{

     RFNH.LoadCalfactors();
     std::vector<unsigned> ports;
     std::vector<double> levels;
    
    ports.push_back(1);
     ports.push_back(2);
    levels.push_back(0.0);
     levels.push_back(0.0);
    double freq = 1020MHz;
   
	FloatM meterReading;
	FloatM level = 0;

    IntS ret;
	SetAwgCalfactors();

	double power = 0;
	FloatML powervals;
   
   
     printf("\n\nFreq = %f\n", freq);
   
        RFNH.SetSourceLevel( ports, freq,  levels); 
        int sts;
    
        //Must set these
        DcNull nullz =  newCaltable.Mod.GetDcNull(freq, false, sts);
        ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(freq,sts);
    
    
    

        RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
        RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
        RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
        RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);

  

       // RFNH.SRC.FilterSelect(SRC_FILT_2P5GHZ);
        
          TIME.Wait(10ms);

        //power = meter.MeasurePowerDbm(freq);
		RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freq, meterReading, UTL_VOID);
		power = meterReading[SITE_1] - GetCableLoss(1, freq);

        powervals.PushBack(power);
        
        printf("%f\n", power);
        
    

  //  PLOT.TimeArray("PowerVals", "FilterTest", "900", powervals);

}
void CompressionSweep()
{


//for(double frequency = 80MHz;frequency<=6.3GHz;frequency+=10MHz)
//{
//
// unsigned index = FREQINDEXMINDSA(frequency);
//printf("Frequency %f    %u\n", frequency, index);
//}
//return;


RFNH.LoadCalfactors();
 SetAwgCalfactors();
 FloatM meterReading;
 FloatM level = 0;
 double power;
 FloatSL compressionpoints;
 FloatSL powerAtCompression;
    for(double frequency = 80MHz;frequency<=6GHz;frequency+=10MHz)
    {
        FloatSL powout;
        FloatSL dsavals;
        printf("\n\n%f\n", frequency);
        FloatS slope, inter;
        for(double dsavalue = 31.0;dsavalue>=0.0; dsavalue--)
        {
            RFNH.SetSource(NH_P1, frequency, dsavalue, 0.0, 10.0, NH_GAIN_GAIN);
			RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_POWER_SENSOR);

            TIME.Wait(10ms);
            //power = meter.MeasurePowerDbm(frequency);
			RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, frequency, meterReading, UTL_VOID);
			power = meterReading[SITE_1] - GetCableLoss(1, frequency);

            //  printf("    %f  %f\n", dsavalue, power);
            powout.PushBack(power);
            dsavals.PushBack(dsavalue);
            if(dsavalue >= 26.0)
            {
            
                FloatS1D p(powout.GetSize());
                FloatS1D d(dsavals.GetSize());
                
                for(int i = 0;i<powout.GetSize();i++)
                {
                    p[i] = powout[i];
                    d[i] = dsavals[i];
                
                }
               
                MD_MATH.LeastSquaresFit(  p   ,  d, slope, inter);
            
              //  slope.Print();
              //  inter.Print();
            
            }else
            {
                double ideal = dsavalue*slope + inter;
                double error = power-ideal;
                
                printf("    DSA = %f   Idel = %f    Power = %f     Error = %f", dsavalue, ideal, power, error);
            
                if(fabs(error)>1.0)
                {
                    printf("    *******");
                    compressionpoints.PushBack(dsavalue);
                    powerAtCompression.PushBack(power);
                 printf("\n");
                    dsavalue = -99;
                    continue;
                }
                
                        if(dsavalue == 0.0)
            {
            
                printf("    $$$$$$$$$");
                    compressionpoints.PushBack(dsavalue);
                    powerAtCompression.PushBack(power);
                 printf("\n");
             dsavalue = -99;
                    continue;
            
            }
                
                printf("\n");
                
                
            
            }
    
                
            
            
        }
        //PLOT.TimeArray("Pout", "grid1", "F"+CONV.FloatToString(frequency), powout);
    
    
     
    
    }


 //PLOT.TimeArray("Compressionpoints", "grid2", "F" ,  compressionpoints);
 //PLOT.TimeArray("Compressionpoints", "grid3", "Power" ,  powerAtCompression);
    
 FloatS1D comp(compressionpoints.GetSize());
 FloatS1D powAtComp(powerAtCompression.GetSize());
 
 for(int i = 0;i<compressionpoints.GetSize();i++)
 {
    comp[i] = compressionpoints[i];
    powAtComp[i] = powerAtCompression[i];
 
 
 }

 MD_MATH.WriteFloatArray("/u/jkondel/compression.txt", Ascii, comp);
 MD_MATH.WriteFloatArray("/u/jkondel/power.txt", Ascii, powAtComp);


}
void Test900Filter()
{

double temperature = RFNH.SRC.ReadTemperature();

FloatSL maxpout;
for(double frequency = 70MHz;frequency<110MHz;frequency+=1MHz)
{
    double maxpoutdsa;
     if(frequency<3.7GHz) 
            {
            //mindsaval = round(freq*-4.52108e-9 + 15.77039 +3);
              maxpoutdsa =   round((pow(frequency/1e6, 5.0)*1.8948e-16) + (powf(frequency/1e6, 4.0)*-2.69697e-12)+(powf(frequency/1e6, 3.0)*1.31706e-8)+(powf(frequency/1e6, 2.0)*-2.63757e-5)+((frequency/1e6)*0.014890935)+17.57245736);
           
           }
           else
           {
                 if((frequency>5.2GHz))  //Commented Fri Mar29, 2013
                    maxpoutdsa = 4.0;
                else 
                    maxpoutdsa = 0.0;
            
           }
    maxpout.PushBack(maxpoutdsa);
    
    printf("Freq = %f   p = %f\n", frequency, maxpoutdsa);
}
//PLOT.TimeArray("P", "out", "array", maxpout);
//return;
     RFNH.LoadCalfactors();
     std::vector<unsigned> ports;
     std::vector<double> levels;
    
    ports.push_back(1);
  //  ports.push_back(2);
    levels.push_back(5.0);   //1.0);
   // levels.push_back(0.0);
    double freq = 1000MHz;
   
   SetAwgCalfactors();
   
   double power = 0;
   FloatML powervals;
   
   printf("Temp = %f\n", temperature);
   for(freq = 300MHz;freq<=6000MHz;freq+=10MHz)
   {
   
     printf("\n\nFreq = %f\n", freq);
   
      //  RFNH.SetSourceLevel( ports, freq,  levels); 
        
          SetGeneratorToLevelAndFreq(freq ,levels[0]);
        int sts;
    
        //Must set these
        DcNull nullz =  newCaltable.Mod.GetDcNull(freq, false, sts);
        ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(freq,sts);
    
    
    

        RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
        RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
        RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
        RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);

 //  RFNH.SetSource(NH_P1, freq, 7, 0, 0, NH_GAIN_GAIN);

       // RFNH.SRC.FilterSelect(SRC_FILT_2P5GHZ);
        
          TIME.Wait(10ms);

 //    power = meter.MeasurePowerDbm(freq);
      
       double calf = RFNH.SetupReceiver(NH_P2, freq, 41MHz, levels[0], true, true);
   
  #if 1 
   double rxdsa = 30.0;
     double ifdsa = 15.0;
       float rfcalf =  newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].GetCalfactor(freq, newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].MakeRxKey(NH_GAIN_THRU, rxdsa), sts);
 //      float ifcalf = rxcaltable[FEM.PortToNum(port)-1].GetIfCalfactor(CarrierFreq, MakeIfKey(ifdsa));
       float ifcalf = newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].GetIfCalfactor( newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].MakeIfKey(ifdsa ));
//        
          calf = rfcalf+ifcalf;
        
        
        RFNH.SetupReceiver(NH_P2, freq, 41MHz,NH_GAIN_THRU, rxdsa, ifdsa, true);
   
   #endif
   
   TIME.Wait(10ms);
      double maxv;
      if(CheckForOverrange(DIG_CHAN_2, maxv))
      {
        printf("OVERAGENGEAESDFDAFCD\n");
      
      
      }
      power = MeasureRxCalfactor(DIG_CHAN_2, 0.0, 1, 2, 41MHz)*-1.0;
   power+=calf ;
        
        if(!newCaltable.Source.IsValidCalFreq(freq))
        {
            power = NAN;
            printf("INVALID!!!!!!!!!!!!!!!!\n");
            }
        
        powervals.PushBack(power );
        
        printf("%f\n", power );
        
     }

    //PLOT.TimeArray("PowerVals", "FilterTest", "900", powervals);

}
void Test900Filterzzzz()
{

double temperature = RFNH.SRC.ReadTemperature();

FloatSL maxpout;
for(double frequency = 70MHz;frequency<110MHz;frequency+=1MHz)
{
    double maxpoutdsa;
     if(frequency<3.7GHz) 
            {
            //mindsaval = round(freq*-4.52108e-9 + 15.77039 +3);
              maxpoutdsa =   round((pow(frequency/1e6, 5.0)*1.8948e-16) + (powf(frequency/1e6, 4.0)*-2.69697e-12)+(powf(frequency/1e6, 3.0)*1.31706e-8)+(powf(frequency/1e6, 2.0)*-2.63757e-5)+((frequency/1e6)*0.014890935)+17.57245736);
           
           }
           else
           {
                 if((frequency>5.2GHz))  //Commented Fri Mar29, 2013
                    maxpoutdsa = 4.0;
                else 
                    maxpoutdsa = 0.0;
            
           }
    maxpout.PushBack(maxpoutdsa);
    
    printf("Freq = %f   p = %f\n", frequency, maxpoutdsa);
}
//PLOT.TimeArray("P", "out", "array", maxpout);
//return;
     RFNH.LoadCalfactors();
     std::vector<unsigned> ports;
     std::vector<double> levels;
    
    ports.push_back(1);
  //  ports.push_back(2);
    levels.push_back(0.0);   //1.0);
   // levels.push_back(0.0);
    double freq = 1000MHz;
   
	FloatM meterReading;
	FloatM level = 0;

   SetAwgCalfactors();
   
   double power = 0;
   FloatML powervals;
   
   printf("Temp = %f\n", temperature);
   for(freq = 300MHz;freq<300MHz;freq+=1MHz)
   {
   
     printf("\n\nFreq = %f\n", freq);
   double offset;
    if(freq>4.4GHz)
        offset =  0.09*(temperature - newCaltable.GetTemperature());
    else
    offset =  0.03*(temperature - newCaltable.GetTemperature());
   // offset = 0.0; 
     std::vector<double> levelssave = levels;
    for(int i = 0;i<levels.size();i++)levels[i]+=offset;
   
       RFNH.SetSourceLevel( ports, freq,  levels ); 
    levels = levelssave;    
       SetGeneratorToLevelAndFreq(freq ,levels[0]);
        int sts;
    
        //Must set these
        DcNull nullz =  newCaltable.Mod.GetDcNull(freq, false, sts);
        ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(freq,sts);
    
    
    

        RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
        RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
        RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
        RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);

 //  RFNH.SetSource(NH_P1, freq, 7, 0, 0, NH_GAIN_GAIN);

       // RFNH.SRC.FilterSelect(SRC_FILT_2P5GHZ);
        
          TIME.Wait(10ms);

    //power = meter.MeasurePowerDbm(freq);
	RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freq, meterReading, UTL_VOID);
	power = meterReading[SITE_1] - GetCableLoss(1, freq);

       double calf = RFNH.SetupReceiver(NH_P4, freq, 41MHz, levels[0], true, true);
   
  #if 0 
   double rxdsa = 30.0;
     double ifdsa = 15.0;
       float rfcalf =  newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].GetCalfactor(freq, newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].MakeRxKey(NH_GAIN_THRU, rxdsa), sts);
 //      float ifcalf = rxcaltable[FEM.PortToNum(port)-1].GetIfCalfactor(CarrierFreq, MakeIfKey(ifdsa));
       float ifcalf = newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].GetIfCalfactor( newCaltable.Receiver[RFNH.FEM.PortToNum(NH_P2)-1].MakeIfKey(ifdsa ));
//        
          calf = rfcalf+ifcalf;
        
        
        RFNH.SetupReceiver(NH_P2, freq, 41MHz,NH_GAIN_THRU, rxdsa, ifdsa, true);
   
   #endif
   
   TIME.Wait(10ms);
      double maxv;
      if(CheckForOverrange(DIG_CHAN_4, maxv))
      {
        printf("OVERAGENGEAESDFDAFCD\n");
      
      
      }
//     power = MeasureRxCalfactor(DIG_CHAN_4, 0.0, 10, 4, 41MHz)*-1.0;
//    power+=calf ;
        
        if(!newCaltable.Source.IsValidCalFreq(freq))
        {
            power = NAN;
            printf("INVALID!!!!!!!!!!!!!!!!\n");
            }
        
        powervals.PushBack(power );
        
        printf("%f\n", power );
        
     }

    //PLOT.TimeArray("PowerVals", "FilterTest", "900", powervals);
    
    
  
    RFNH.AWG.Connect(DAC_DUT);
    RFNH.AWG.SetAwgMode(DAC_DC);
 RFNH.AWG.SetPeakOutputVoltagePoly(DAC_I, 200mV);
 RFNH.AWG.SetFullscaleCode(DAC_I_CORR, 0);
 RFNH.AWG.SetOffsetVoltage(DAC_I_CORR, 0.0);
    RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0);
    
    
    RFNH.AWG.SetStaticOutput(DAC_I, 1.0);
    
    

}

void TestAwg2()
{

     //RFNH.AWG.Calibrate();
  //  RFNH.AWG.CalibrateWDmm();
  
  
    SetAwgCalfactors();

    CalDmm meter;
//  
    double mc = 200mV;
    RFNH.AWG.SetPeakOutputVoltagePoly(DAC_I, mc);
    RFNH.AWG.SetFullscaleCode(DAC_I_CORR, 0);
     
    RFNH.AWG.Connect(DAC_DUT);
//    
//    
    RFNH.AWG.SetStaticOutput(DAC_I_CORR, 0.0);
    RFNH.AWG.SetStaticOutput(DAC_I, 0.0);
    
    for(double dcout = 0;dcout<=1.0;dcout+=0.01)
    {
           RFNH.AWG.SetStaticOutput(DAC_I, dcout);
           TIME.Wait(2ms);
          // double voltage = RFNH.AWG.ReadADCVoltage(DAC_CH1);
           double voltage = meter.MeasureV(3);
           printf("%f   %f   %f  %fmV\n",dcout,  mc*dcout, voltage, (voltage - mc*dcout)/1mV);
    }
//RFNH.DIG.StartDigitizer(32MHz, 204800, 1);
//
//FloatS1D wave(204800);
//RFNH.DIG.ReadWaveform(DIG_CHAN_1, 204800, wave);
//
//



}
 


void WriteCalToFile()
{
    WriteCalFile();
}

void LoadCalFromFile()
{
	LoadCaltable(true);
}

// Return the full path to the calfile given its name
std::string GetCalDataPath(std::string filename)
{
    std::string name = getenv( "CUSTOMER_DIR" );
    name.append("/testers/");
    name.append(getenv("LTX_TESTER"));
    name.append("/calfiles/"); 
    name.append(filename);
    return(name);
}
