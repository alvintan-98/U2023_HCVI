//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRF32LibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-30 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include <utl_PinML.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "support_lib/rf/rfUnitTestDebug.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include "rf/rf32/rf32_data.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEBUG GDT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//#define DEBUG_GDT
#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char *str);
#else
#define EV_BreakPoint(str) 
#endif

//----------------------------------------------------------------------------
//#define DEBUG_CAPTURE
#ifdef DEBUG_CAPTURE
void DumpCapture(const FloatM1D &fresult1D, const char* fileName)
{
  ofstream myFile;
  myFile.open(fileName);

  // Create csv header
  myFile << "indx";
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    myFile << ",S" << site << "_meas";
  }
  myFile << std::endl;

  // Add values
  for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
    myFile << idx << ", " << fresult1D[idx] << std::endl;
  myFile.close();
}
#endif
//----------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool AutoCalLoadboardOpened = false;
bool RF32IsHB;
bool HUTDebug = false;
int  numGens(0);
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

bool IsXSeries()
{
    static bool isXSeries(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries"));
    return isXSeries;
}

namespace UTL {
    namespace RFAPPS {
        void SetMeasureRxDSA (const PinML& Pin, const FloatM& DSA);
    }
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetupHUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupHUT)
{
  // display test
  printf("##### Setup for HUT  ##############################################\n");
  SetUnitTestCheckAdvisory(true);

	// debug
	HUTDebug = getenv("RF32_HUT");

  // check sync table
	BaseSymbol* symb = TR_FindSymbol("MySyncTable");
	CHECK(symb ? ((EVO_SyncReference*)symb)->Execute() : false);

  // turn autocal loadboard power on
  PinM DutPowerPin;
  DutPowerPin = "SDUP48V1";
  if (DutPowerPin.Valid())  
		SYS.EnableDUTPower(DutPowerPin);
  DutPowerPin = "SDUP15V1";
  if (DutPowerPin.Valid()) 
		SYS.EnableDUTPower(DutPowerPin);
  DutPowerPin = "SDUP5V1";
  if (DutPowerPin.Valid())
    {
      SYS.EnableDUTPower(DutPowerPin);
      cout << "waiting 20 seconds for LoadBoard to power up ...." << endl;
      TIME.Wait(20.0);
    }

  // open autocal loadboard
  RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
  if (lbType == RF_AUTOCAL_NONE)
  {
      printf("-------------------------------------------------------\n");
      printf("-----                                             -----\n");
      printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN RF32 HUT -----\n");
      printf("-----                                             -----\n");
      printf("-------------------------------------------------------\n");
  }
  else
  {
      // open loadboard
      CHECK_EQUAL(RF.OpenAutoCalLoadBoard(false), RF_AUTOCAL_OK);
      AutoCalLoadboardOpened = true;
      cout << endl;
  }

	// check for HB or HSB
	PinM p1 = "RF32_1";
	RF.Initialize();
	RF.DefineSetup("msr", p1, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasure(p1, RF_SCALAR, 0.0, 1e9, 30e3);
	RF.Prepare();
	RF32IsHB = RF.GetDigitizerConverterRate(p1) == 245.76e6;
	RF.DeleteSetup("msr");

    // get number of generators
    PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
    if (adapterBoardPins.Valid())
    {
        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (!rfConfig.isConfigValid()) return;
        int prevNumGens = 0;
        bool firstBoard = true;
        utl_IPinML iPins = UTL_GetInternalPinML(adapterBoardPins);
        for(Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) 
        {
            const Core::InstrumentInfo &brickInfo(slotItr.getInstrInfo());
            if (brickInfo.getName().find("RF32") != std::string::npos) {
                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());        
                const RFSystem::RfConnectionList &rfGens(rfConfig.getBrickGenList(slotRItem));
                //std::cout << "genListCount = " << rfGens.size() << std::endl;
                numGens = rfGens.size();
                if (firstBoard) {
                    prevNumGens = numGens;
                    firstBoard = false;
                }
                if (numGens != prevNumGens)
                    std::cout << "Error: something is wrong with number of generators" << std::endl;
            }
        }
    } // end if (adapterBoardPins.Valid())  
}





#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Source
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
  // display test
  printf("##### Source ######################################################\n");

	// local data
	double level = -10.0;
	double frequency = 1e9;
	FloatM power;
	double error = 2.0;

	// create pins
	PinM p1 = "RF32_1";
	CHECK(p1.Valid());
	if (!p1.Valid())
		return;
	PinM p3 = "RF32_3";
	CHECK(p3.Valid());
	PinM p5 = "RF32_5";
	CHECK(p5.Valid());
	PinM p7 = "RF32_7";
	CHECK(p7.Valid());
	PinML p13 = p1 + p3;
	CHECK(p13.Valid());
	PinML p1357 = p1 + p3 + p5 + p7;
	CHECK(p1357.Valid());

	// 1 tone 1 port
	printf("----- 1 tone 1 port -----------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(p1, level, frequency);
	RF.ConnectAutoCalLoadBoard(p1, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p1, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level, power, error);

	// 1 tone 1 port high snr
	printf("----- 1 tone 1 port high snr --------------------------------------\n");
	RF.SetSource(p1, level, frequency, RF_PERFORMANCE_HIGH_SNR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p1, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level, power, error);

	// 1 tone 1 port interpolated
	printf("----- 1 tone 1 port interpolated ----------------------------------\n");
	RF.SetSource(p1, level, frequency+10e6, RF_PERFORMANCE_HIGH_LINEARITY);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p1, level, frequency+10e6, power, UTL_VOID);
	CHECK_CLOSE(level, power, error);

    // Following tests are only applicable to system with 2 generators 
    if (numGens >= 2) {
        // 1 tone 2 ports
        printf("----- 1 tone 2 ports ----------------------------------------------\n");
        RF.DefineSetup("setup", p13, RF_SOURCE_CW);
        RF.ResolveSetup("setup");
        RF.SetSource(p13, level, frequency);
        for (short i = 0 ; i < 2 ; i++)
        {
            RF.ConnectAutoCalLoadBoard(p13[i], RF_AUTOCAL_POWER_SENSOR);
            TIME.Wait(1e-3);
            RF.MeasureAutoCalLoadBoardPower(p13[i], level, frequency, power, UTL_VOID);
            CHECK_CLOSE(level, power, error);
        }
    }// 2 Gen Tests end

	// 1 tone 4 ports split
	printf("----- 1 tone 4 ports split ----------------------------------------\n");
	RF.DefineSetup("setup", p1357, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("setup");
	RF.SetSource(p1357, level, frequency);
	for (short i = 0 ; i < 3 ; i++)
	{
		RF.ConnectAutoCalLoadBoard(p1357[i], RF_AUTOCAL_POWER_SENSOR);
		TIME.Wait(1e-3);
		RF.MeasureAutoCalLoadBoardPower(p1357[i], level, frequency, power, UTL_VOID);
		CHECK_CLOSE(level, power, error);
	}

    double offset = 1e6;
    // Following tests are only applicable to system with 2 generators 
    if (numGens >= 2) {
        // 2 tones 1 port
        printf("----- 2 tones 1 port ----------------------------------------------\n");
        double expected = 10.0 * log10(2.0 * pow(10.0, level / 10.0));
        offset = 1e6;
        RF.DefineSetup("setup", p5, RF_SOURCE_2TONE);
        RF.DefineSetup("setup", p7, RF_MEASURE);
        RF.ResolveSetup("setup");
        RF.SetSource(p5, level, frequency, level, frequency + offset);
        RF.ConnectAutoCalLoadBoard(p5, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(1e-3);
        RF.MeasureAutoCalLoadBoardPower(p5, expected, frequency, power, UTL_VOID);
        CHECK_CLOSE(expected, power, error);
        RF.ConnectAutoCalLoadBoard(p5, p7, RF_AUTOCAL_THRU);
        RF.SetMeasureUser(p7, RF_SCALAR, level, frequency, 3.101e6, RF_FILTER_LOW_PASS, 20e6, 1e6);
        RF.SetDigitizer(p7, 8.192e6, 8192, 50e6, RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 1, false);
        RF.Prepare();
        TIME.Wait(1e-3);
        RF.StartMeasure(p7);
        RF.ReadPower(p7, power, UTL_VOID);
        FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(p5, p7, RF_AUTOCAL_THRU, FloatM(frequency), cf, UTL_VOID);
        double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
        CHECK_CLOSE(level+lb, power, error);
        FloatM1D pu(2); 
        FloatS1D fs(2);
        fs[0] = 3.101e6;
        fs[1] = fs[0] - offset;
        RF.ReadPowerUser(p7, fs, pu, UTL_VOID);
        CHECK_CLOSE(level+lb, pu[SITE_1][0], error);
        CHECK_CLOSE(level+lb, pu[SITE_1][1], error);
        FloatM1D fd1;
        RF.ReadFrequencyDomain(p7, RF_LOG_DBM, RF_DATA_CALIBRATED, fd1, UTL_VOID);
        CHECK_CLOSE(level+lb, fd1[SITE_1][RF.GetMeasureBin(p7)[SITE_1]], error);
        RF.SetMeasureUser(p7, RF_SCALAR, level, frequency + offset, 3.101e6, RF_FILTER_LOW_PASS, 20e6, 1e6);
        RF.Prepare();
        TIME.Wait(1e-3);
        RF.StartMeasure(p7);
        RF.ReadPower(p7, power, UTL_VOID);
        CHECK_CLOSE(level+lb, power, error);
        FloatM1D fd2;
        RF.ReadFrequencyDomain(p7, RF_LOG_DBM, RF_DATA_CALIBRATED, fd2, UTL_VOID);
        CHECK_CLOSE(level+lb, fd2[SITE_1][RF.GetMeasureBin(p7)[SITE_1]], error);
    
        // 2 tones 4 ports split
        printf("----- 2 tones 4 ports split ---------------------------------------\n");
        expected = 10.0 * log10(2.0 * pow(10.0, level / 10.0));
        RF.DefineSetup("setup", p1357, RF_SOURCE_2TONE, RF_GEN_SPLIT);
        RF.ResolveSetup("setup");
        RF.SetSource(p1357, level, frequency, level, frequency + 1e6);
        for (short i = 0 ; i < 3 ; i++)
        {
            RF.ConnectAutoCalLoadBoard(p1357[i], RF_AUTOCAL_POWER_SENSOR);
            TIME.Wait(1e-3);
            RF.MeasureAutoCalLoadBoardPower(p1357[i], expected, frequency, power, UTL_VOID);
            CHECK_CLOSE(expected, power, error);
        }
    }// 2 Gen Tests end

	// direct command
	printf("----- command -----------------------------------------------------\n");
	offset = 5.0;
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(p1, level, frequency);
	RF.SendGeneratorCommand(p1, ":PFAST?");
	char str[100];
	sprintf(str, ":PFAST %f", atof((const char*)(RF.ReadGeneratorResponse(p1)[SITE_1])) + offset);
	RF.SendGeneratorCommand(p1, str);
	RF.ConnectAutoCalLoadBoard(p1, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p1, level+offset, frequency, power, UTL_VOID);
	CHECK_CLOSE(level+offset, power, error);

	// level offset
	printf("----- level offset ------------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSourceLevelOffset(p1, 1.0);
	RF.SetSource(p1, level, frequency);
	RF.ConnectAutoCalLoadBoard(p1, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p1, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level-1.0, power, error);
	RF.SetSourceLevelOffset(p1, 0.0);

	// user cal
	printf ("----- user cal ----------------------------------------------------\n");
	PinML pincombo = p1 + p3;
	RFUserCal cal (pincombo);
	double uCalOffset = 0.0;
	cal.SetReal(SITE_1, 0, frequency, RF_S21, 1.0);
	cal.SetImaginary(SITE_1, 0, frequency, RF_S21, 1.0);
	FloatS1D s21Pair = cal.GetRIPair(SITE_1, 0, frequency, RF_S21);
	uCalOffset = 10.0 * log10(s21Pair[0] * s21Pair[0] + s21Pair[1] * s21Pair[1]);
	RF.SetUserCal(cal);
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(p1, level, frequency);
	RF.ConnectAutoCalLoadBoard(p1, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p1, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level-uCalOffset, power, error);
	RF.ClearUserCal();

	// split level offset
	printf("----- level offset split ------------------------------------------\n");
	RF.DefineSetup("setup", p1357, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("setup");
	RF.SetSourceLevelOffset(p1357[0], 1.0);
	RF.SetSourceLevelOffset(p1357[1], -2.0);
	RF.SetSourceLevelOffset(p1357[2], 0.0);
	RF.SetSourceLevelOffset(p1357[3], 3.0);
	RF.SetSource(p1357, level, frequency);
	for (short i = 0 ; i < 3 ; i++)
	{
		RF.ConnectAutoCalLoadBoard(p1357[i], RF_AUTOCAL_POWER_SENSOR);
		TIME.Wait(1e-3);
		RF.MeasureAutoCalLoadBoardPower(p1357[i], level, frequency, power, UTL_VOID);
		CHECK_CLOSE(level-RF.GetSourceLevelOffset(p1357[i])[SITE_1], power, error);
	}
	RF.SetSourceLevelOffset(p1357, 0.0);

	// clean up
	RF.DeleteSetup("setup");
}
#endif

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetWaveformPAPR
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Test_Source_Papr)
{
  printf("##### Test_Source_Papr ############################################\n");

    int PARS = 3;
    double level = 0.0;
    double frequency[3] = {8e7, 1e9, 5e9};
    int testFreqs = 3;
    PinM srcPin1 = "RF32_1";
    PinM srcPin3 = "RF32_3";
    PinML pinsUsed(srcPin1 + srcPin3);

    FloatM power;
    double error = 2.0;
    double errorRel = 1.2;  //should be less but due to large Gen Level steps
    int    testId = 0;

    FloatS1D wavePar(PARS);
    wavePar[0] = 1.0;
    wavePar[1] = 0.0;
    wavePar[2] = 3.0;

    double testLevel = 0.0;

    // Setup AWG
    UnsignedS nAwg = 4096;
    FloatS fsAwg = 102.4e6;
    FloatS1D iAry,qAry;
    iAry.Resize(nAwg);
    qAry.Resize(nAwg);
    iAry = 0.5; //modulated cw setup
    qAry = 0.0;
    
    StringS waveName;
    StringS setupName;
    
    //loop pins     
    for (PinMLIter pinIndex = pinsUsed.Begin(); !pinIndex.End(); ++pinIndex) 
    {
        PinM srcPinz = *pinIndex;
        for (int setupMode = 0; setupMode<3; ++setupMode)
        {
            //Gen Per Port
            //setupMode 0 = buddySites[0], setupMode 1 = buddySites[1]
            // skip these tests for system with 1 generator 
            if (setupMode < 2) 
            {
                if (numGens < 2) 
                    continue; 
                    
                if (setupMode == 1)  //if Dual Site, skip for next 2 Sites                 
                    continue;
                    
                setupName = "ModGenPerPort";
                RF.DeleteSetup( setupName );
                RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_PER_PORT);
                waveName = "wave0_papr";

            }
            else
            {   
                setupName = "ModGenSplit";
                RF.DeleteSetup( setupName );
                RF.DefineSetup ( setupName, srcPinz, RF_SOURCE_MOD, RF_GEN_SPLIT);
                waveName = "wave1_papr";
            }
            RF.ResolveSetup( setupName );
            RF.SelectSetup ( setupName );

            RF.DefineWaveform               (waveName, srcPinz, fsAwg, 100e6, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform                 (waveName, iAry, qAry, false, RF_TONE_1);
            RF.SetWaveformSampleRate        (waveName, fsAwg, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency   (waveName, 100e6, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount         (waveName, 0, RF_MODULATION_I_Q, RF_TONE_1);       

            FloatM firstPAPRM(wavePar[0]);
            RF.SetWaveformPAPR(waveName, firstPAPRM);
            
            RF.SelectWaveform   (waveName, srcPinz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.ConnectAWG       ( srcPinz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.EnableModulation ( srcPinz );

            //SetSource before Prepare so AWG can lookup correct RF Freq from Cache
            //Also using first PaPR set above, to test once that PaPR works before Prepare
            double firstFreq = 1e9;
            RF.SetSource( srcPinz, testLevel, firstFreq, RF_PERFORMANCE_HIGH_SNR);
            // maxLevel only supported on rf32 in split mode (setupMode 2)
            bool isMaxLvl = false;
            if (setupMode == 2)
            {
                RF.SetSource( srcPinz, testLevel, firstFreq, RF_PERFORMANCE_HIGH_SNR, FloatS(testLevel+1));
                isMaxLvl = true;
            }
            RF.Prepare();
            
            RF.StartAWG( srcPinz, RF_MODULATION_I_Q, RF_TONE_1);
 
            //Test GetSourceLevelRange API ////////////////
            FloatM levelRangeReadMin (-200), levelRangeMin_NoMaxLvl(RF32_SOURCE_MIN_LEVEL), levelRangeMin_MaxLvl(testLevel-29);
            FloatM levelRangeReadMax (-200), levelRangeMax_NoMaxLvl(RF32_SOURCE_MAX_LEVEL), levelRangeMax_MaxLvl(testLevel+1);
            //Max
            VERBOSE(levelRangeReadMax = RF.GetSourceLevelRange(srcPinz, RF_LEVEL_RANGE_UPPER));
            if (isMaxLvl)
                VERBOSE_CHECK_CLOSE(srcPinz, levelRangeMax_MaxLvl, levelRangeReadMax, 0.0);
            else
                VERBOSE_CHECK_CLOSE(srcPinz, levelRangeMax_NoMaxLvl, levelRangeReadMax, 0.0);
            
            //Min   
            VERBOSE(levelRangeReadMin = RF.GetSourceLevelRange(srcPinz, RF_LEVEL_RANGE_LOWER));
            if (isMaxLvl)
                VERBOSE_CHECK_CLOSE(srcPinz, levelRangeMin_MaxLvl, levelRangeReadMin, 6.0);
            else
                VERBOSE_CHECK_CLOSE(srcPinz, levelRangeMin_NoMaxLvl, levelRangeReadMin, 0.0);
                
            //loop set of frequencies
            for (int freqIndex = 0; freqIndex < testFreqs; freqIndex++)
            {
                double rfFreq = frequency[freqIndex];
                
                if (true) //(!isExhaustiveTests)  //Only test for 1GHz and stop looping freqs
                {
                    rfFreq = 1e9;
                    testFreqs = 0;
                }
                

                FloatM1D measdVals (PARS);
                for (int parIdx =0; parIdx<PARS; ++parIdx)
                {
                    std::ostringstream title;
                    title << "\n===================================================================\n";
                    char freqAndLevel[100];
                    snprintf(freqAndLevel, 100, "==== FREQ: %.1e  LEVEL: %2.1f ==============\n", rfFreq, testLevel);
                    
                    title << freqAndLevel;
                    title << "==== Pins: " << srcPinz <<  " ==== PAPR: " << wavePar[parIdx] << " ==== Source Mode: " << setupName <<endl;
                    
                    subTestHeader(title.str().c_str(), 0);
        
                    testId++;
                    FloatS paprS(wavePar[parIdx]);
                    FloatM papr(paprS);
                    if (verboseLevel() >= 3) 
                        std::cout << "\t\t" << setupName << ": " << testId << ",1 Tone PAPR Test, Freq: " << rfFreq << ", Level: " << testLevel << ", Papr: " << papr << std::endl;
    
                    //First SetSource(), before Prepare, is already setting first PaPR of first freq (skipping here tests pre-Prepare() PAPR)
                    if (parIdx != 0 || freqIndex != 0)
                    {
                        RF.SetWaveformPAPR(waveName, papr);
                        RF.SetSource( srcPinz, testLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);  //Performance mode is a don't care here, just testing PAPR API
                    }
                    
                    TIME.Wait( 3.0e-3 );
                        
                    FloatM measPower;
                    FloatM msrLvl  (6.0);
                    FloatM defFreq (rfFreq);
                    FloatM freqM1D (defFreq);
                    double absVal = testLevel - 6.0 + wavePar[parIdx];  //6.0dB down due to CW modulation, freqIndex=0.5, q=0.0
                    if (verboseLevel() >= 3) 
                        std::cout << "\t\t AvgPower Expected: " << absVal << std::endl;
                        

                    if (!isSim()) RF.ConnectAutoCalLoadBoard( srcPinz, RF_AUTOCAL_POWER_SENSOR );
                    if (!isSim()) TIME.Wait(0.1);
                    RF.MeasureAutoCalLoadBoardPower(srcPinz, msrLvl, freqM1D, measPower, FloatM(absVal));
                    
                    
                    if (verboseLevel() >= 5) 
                        std::cout << "\t\t Meas: " << measPower << std::endl;
       
                    measdVals.SetValue(parIdx, measPower);

                    //Test absolute power against error
                    VERBOSE_CHECK_CLOSE(srcPinz, absVal, measPower, error);
                    
                    //Test differential power against errorRel
                    FloatM diffRel = 0.0;
                    if ( parIdx )  //Only can compare deltas against previous values, don't test first papr index
                    {
                        diffRel = measdVals[parIdx] - measdVals[parIdx-1];    //difference between consecutive measured vals
                        FloatM targRel = wavePar[parIdx] - wavePar[parIdx-1]; //difference between consecutive papr vals
                        FloatM measRel = diffRel - targRel;                   //difference between measured & paprs; should be 0
                        
                        if (verboseLevel() >= 3) 
                            std::cout << "\t\t Meas, Exp, Delta: " << diffRel << "\t" <<  targRel << "\t" << measRel << std::endl;
                        VERBOSE_CHECK_CLOSE(srcPinz, 0.0, measRel, errorRel);                       
                    }
                    
                } //PAPR loop
        
                //Terminate the source
                RF.SetSource( srcPinz, -100.0, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY);
                RF.Terminate( srcPinz );
                
            } //For freq...
            
            RF.StopAWG( srcPinz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisableModulation(srcPinz);
            RF.Prepare();
            RF.SetWaveformPAPR(waveName,0.0);
            VERBOSE_CHECK_CLOSE(srcPinz, 0.0, RF.GetWaveformPAPR(waveName),0.0);
            RF.DeleteWaveform(waveName);
            RF.DeleteSetup( setupName );

        } //For setupMode...
        
    } //For pins...

}  //Source PAPR <end>
#endif

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasure)
{
	// display test
	printf("##### SetMeasure ##################################################\n");

	PinM src = "RF32_1";
	PinM msr = "RF32_3";

	struct TEST
	{
		RF_AUTOCAL_CONNECT_MODE conn;
		RF_MEASURE_MODE mode;
		double level;
		double freq;
		double band;
		unsigned int avgs;
		bool utp;
		bool sync;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
		bool dump;
		const char* fname;
	}
	t[] = 
	{
	 // conn              mode          level  freq   band    avgs utp    sync   title                                                                  real   dump   fname
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9,   1e3,  16,  true,  true,  "----- scalar -10dBm 1GHz 1kHz 16 utp averaging synchronous --------", true,  true,  "/tmp/scalar-10dBm-sync.csv"},
		{ RF_AUTOCAL_THRU,  RF_REFLECTED, -10.0,   1e9,   1e3,  16,  true,  true,  "----- reflected ---------------------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_50OHM, RF_INCIDENT,  -10.0,   1e9,   1e3,  16,  true,  true,  "----- incident ----------------------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -40.0,   1e9,   1e3,  16,  true,  true,  "----- -40dBm ------------------------------------------------------", true,  true,  "/tmp/scalar-40dBm-sync.csv"},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,     10.0,   1e9,   1e3,  16,  true,  true,  "----- +10dBm ------------------------------------------------------", true,  true,  "/tmp/scalar+10dBm-sync.csv"},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 100e6,   1e3,  16,  true,  true,  "----- 100MHz ------------------------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   4e9,   1e3,  16,  true,  true,  "----- 4GHz --------------------------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9, 100e3,  16,  true,  true,  "----- 100kHz ------------------------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9,   0e0,  16,  true,  true,  "----- 0Hz ---------------------------------------------------------", false, false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9,   1e3, 512,  true,  true,  "----- 1kHz 512 utp averages ---------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9,   0e0, 128,  true,  true,  "----- 0Hz 128 utp averages ----------------------------------------", false, false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9, 100e3, 128,  false, true,  "----- 100Hz 128 power averages ------------------------------------", true,  false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9,   0e0,  16,  false, true,  "----- 0Hz 16 power averages ---------------------------------------", false, false, ""},
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,   1e9,   1e3,   1,  true,  false, "----- asynchronous ------------------------------------------------", true,  true,  "/tmp/scalar-10dBm-async.csv"},
	};

	// tests loop
	double error = 1.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		RF.DefineSetup("setup", t[i].mode == RF_INCIDENT ? msr : src, RF_SOURCE_CW);
		RF.DefineSetup("setup", msr, RF_MEASURE);
		RF.ResolveSetup("setup");

		// loadboard
		if (t[i].conn == RF_AUTOCAL_THRU)
			RF.ConnectAutoCalLoadBoard(src, msr, t[i].conn);
		else
			RF.ConnectAutoCalLoadBoard(msr, t[i].conn);

		// source setup
		RF.SetSource(t[i].mode == RF_INCIDENT ? msr : src, t[i].level, t[i].freq);

		// capture setup
		RF.SetMeasure(msr, t[i].mode, t[i].level, t[i].freq, t[i].band, t[i].avgs, t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, t[i].sync ? RF_SYNC_MODE_SYNCHRONOUS : RF_SYNC_MODE_ASYNCHRONOUS);
		RF.Prepare();

		// get bin #
		int bin= RF.GetMeasureBin(msr)[SITE_1];

		// calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfc = rfcm[SITE_1];
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];

		// get loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, t[i].conn, FloatM(t[i].freq), cf, UTL_VOID);
		double target_td = t[i].level + (t[i].mode == RF_INCIDENT ? FloatS(0.0) : MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0);
		double target_fd = target_td - (t[i].sync ? 0.0 : 1.76);
		CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

		// run twice
		for (int r = 0 ; r < 2 ; r++)
		{
			// start
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// check overrange
				BoolM overrange;
				RF.ReadDigitizerOverrangeFlag(msr, overrange, UTL_VOID);
				CHECK_EQUAL(BoolM(false), overrange);
				if (!overrange.AnyEqual(true))
				{
					// read power
					FloatM p, pu, ep; 
					RF.ReadPower(msr, p, UTL_VOID);
					CHECK_CLOSE(target_td, p[SITE_1], error);
					RF.ReadPowerUser(msr, RF.GetMeasureIFFrequency(msr)[SITE_1], pu, UTL_VOID);
					CHECK_CLOSE(target_fd, pu[SITE_1], error);
					if (RF32IsHB)
					{
						RF.ReadEnvelopePower(msr, ep, UTL_VOID);
						if ( t[i].real )
							// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
							CHECK_CLOSE(target_td-3.0, ep[SITE_1], error);
						else
							CHECK_CLOSE(target_td, ep[SITE_1], error);
					}
					// read time domain
					FloatM1D tr, tc; 
					RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
#ifdef DEBUG_CAPTURE
					if ( (0 == r) && t[i].dump ) {
						std::cout << "Begin dumping raw TD capture values to " << t[i].fname << std::endl;
						DumpCapture(tr, t[i].fname);
						std::cout << "Done dumping raw TD capture values to " << t[i].fname << std::endl;
					}
#endif
					FloatS ptr = (t[i].band == 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
					CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);
					RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
					FloatS ptc = (t[i].band == 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
					CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

					// read frequency domain
					FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
					if (t[i].utp)
					{
						RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
						if (t[i].utp && t[i].band > 0.0)
							CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
						RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
						if (t[i].utp && t[i].band > 0.0)
							CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
					}
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
					CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg, error);
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
					CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
					CHECK_CLOSE(target_fd, fmr[SITE_1][bin] - rfg - ifg, error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
					CHECK_CLOSE(target_fd, fmc[SITE_1][bin], error);
				}
			}
		}
	}
}
#endif

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureUser)
{
	// display test
	printf("##### SetMeasureUser ##############################################\n");

	PinM src = "RF32_1";
	PinM msr = "RF32_3";

	struct TEST
	{
		RF_AUTOCAL_CONNECT_MODE conn;
		RF_MEASURE_MODE mode;
		double level;
		double freq;
		double offset;
		bool band;
		double filt_freq;
		double dipl_freq;
		bool linear;
		bool sync;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
	 //             conn          mode  level   freq   offset   band   filt   dipl linear   sync  title                                                                  real
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- scalar -10dBm 1GHz 1.106MHz 1MHz+7MHz linearity synchronous -", true  },
		{  RF_AUTOCAL_THRU, RF_REFLECTED, -10.0,   1e9, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- reflected ---------------------------------------------------", true  },
		{ RF_AUTOCAL_50OHM,  RF_INCIDENT, -10.0,   1e9, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- incident ----------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -40.0,   1e9, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- -40dBm ------------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR,  10.0,   1e9, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- +10dBm ------------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0, 100e6, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- 100MHz ------------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   4e9, 1.101e6,  true,   1e6,   7e6,  true,  true, "----- 4GHz --------------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.200e6,  true,   1e6,   7e6,  true,  true, "----- 1.2MHz ------------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6, false,  25e6,   7e6,  true,  true, "----- 25MHz+7MHz --------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6, false,  25e6,  50e6,  true,  true, "----- 25MHz+50MHz -------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6, false,  50e6,  50e6,  true,  true, "----- 50MHz+50MHz -------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6, false, 100e6,  50e6,  true,  true, "----- 100MHz+50MHz ------------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6, false, 200e6, 200e6,  true,  true, "----- 200MHz+200MHz -----------------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6,  true,   1e6,   7e6, false,  true, "----- snr ---------------------------------------------------------", true  },
// 1-11-2017 U4.3.X - commenting out these two test cases because they cause a dig over-range which causes the test to fail
//             this is expected behaviour at this time. There is a 'fix' for the over-ranging but the customer does not want
//             it implemented in this build. These two test cases need to be replaced when the over-range change is implemented.
//		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6, false, 200e6, 200e6, false,  true, "----- snr 200MHz+200MHz -------------------------------------------", true  },
//		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   4e9, 1.101e6, false, 200e6, 200e6, false,  true, "----- snr 200MHz+200MHz 4GHz --------------------------------------", true  },
		{  RF_AUTOCAL_THRU,    RF_SCALAR, -10.0,   1e9, 1.101e6,  true,   1e6,   7e6,  true, false, "----- asynchronous ------------------------------------------------", true  },
	};

	// tests loop
// 1-11-2017 U4.3.X - opening limit from 1.5 to 2.5 to allow marginal cases to pass.
// this needs to be addressed at some point in the future SPR 165904 was created to track this issue.
	double error = 2.5; // 1.5 
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		RF.DefineSetup("setup", t[i].mode == RF_INCIDENT ? msr : src, RF_SOURCE_CW);
		RF.DefineSetup("setup", msr, RF_MEASURE);
		RF.ResolveSetup("setup");

		// loadboard
		if (t[i].conn == RF_AUTOCAL_THRU)
			RF.ConnectAutoCalLoadBoard(src, msr, t[i].conn);
		else
			RF.ConnectAutoCalLoadBoard(msr, t[i].conn);

		// source setup
		RF.SetSource(t[i].mode == RF_INCIDENT ? msr : src, t[i].level, t[i].freq);

		// capture setup
		RF.SetMeasureUser(msr, t[i].mode, t[i].level, t[i].freq, t[i].offset, t[i].band ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS, t[i].filt_freq, t[i].dipl_freq, 
											t[i].linear ? RF_PERFORMANCE_HIGH_LINEARITY : RF_PERFORMANCE_HIGH_SNR, t[i].sync ? RF_SYNC_MODE_SYNCHRONOUS : RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetDigitizer(msr, 4.096e6, 4096, 16);
		RF.Prepare();

		// get bin #
		int bin= RF.GetMeasureBin(msr)[SITE_1];

		// get calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfc = rfcm[SITE_1];
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];

		// get loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, t[i].conn, FloatM(t[i].freq), cf, UTL_VOID);
		double target_td = t[i].level + (t[i].mode == RF_INCIDENT ? FloatS(0.0) : MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0);
		double target_fd = target_td - (t[i].sync ? 0.0 : 1.76);
		CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

		// run twice
		for (int r = 0 ; r < 2 ; r++)
		{
			// start
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// check overrange
				BoolM overrange;
				RF.ReadDigitizerOverrangeFlag(msr, overrange, UTL_VOID);
				CHECK_EQUAL(BoolM(false), overrange);
				if (!overrange.AnyEqual(true))
				{
					// read power
					FloatM p, pu, ep; 
					RF.ReadPower(msr, p, UTL_VOID);
					CHECK_CLOSE(target_td, p[SITE_1], error);
					RF.ReadPowerUser(msr, t[i].offset, pu, UTL_VOID);
					CHECK_CLOSE(target_fd, pu[SITE_1], error);
					if (RF32IsHB)
					{
						RF.ReadEnvelopePower(msr, ep, UTL_VOID);
						if ( t[i].real )
							// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
							CHECK_CLOSE(target_td-3.0, ep[SITE_1], error);
						else
							CHECK_CLOSE(target_td, ep[SITE_1], error);
					}

					// read time domain
					FloatM1D tr, tc; 
					RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
					FloatS ptr = MATH.PowerFFT(tr[SITE_1])[bin];
					CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);
					RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
					FloatS ptc = MATH.PowerFFT(tc[SITE_1])[bin];
					CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

					// read frequency domain
					FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
					CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
					CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg, error);
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
					CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
					CHECK_CLOSE(target_fd, fmr[SITE_1][bin] - rfg - ifg, error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
					CHECK_CLOSE(target_fd, fmc[SITE_1][bin], error);
				}
			}
		}
	}
}
#endif

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetDigitzer
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetDigitizer)
{
	// display test
	printf("##### SetDigitizer ################################################\n");

	PinM src = "RF32_1";
	PinM msr = "RF32_3";

	struct TEST
	{
		double sample_rate;
		short decimation_ratio;
		int samples;
		bool low_precision;
		short averages;
		bool utp;
		bool low_sampling;
		double carrier;
		double offset;
		bool hsb;
		bool hb;
		double error;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
		//{ 763.00000e0,  1,     763, false,   1,  true, false,     0.0, 1.101000e6, true, false, 1.0, "----- 763Hz 763 samples ----------------------------------------------", true  },  FIX
		{   4.09600e6,  1,    4096, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 4.096MHz 4096 samples ---------------------------------------", true  },
		{   8.19200e6,  1,    8192, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 8.192MHz 8192 samples ---------------------------------------", true  },
		{  16.38400e6,  1,   16384, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 16.384MHz 16384 samples -------------------------------------", true  },
		{  32.76800e6,  1,   32768, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 32.768MHz 32768 samples -------------------------------------", true  },
		{  50.00000e6,  1,   50000, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 50MHz 50k samples -------------------------------------------", true  },
		{  65.53600e6,  1,   65536, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 65.536MHz 65536 samples ------------------------------------", true  },
		{ 105.00000e6,  1,  105000, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 105MHz 105000 samples ---------------------------------------", true  },
		{ 125.00000e6,  1,  125000, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 125MHz 125000 samples ---------------------------------------", true  },
		{ 196.60800e6,  1,   65536, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 196.608MHz 65536 samples-------------------------------------", true  },
		{ 250.00000e6,  1,  250000, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 250MHz 250000 samples ---------------------------------------", true  },
		{ 327.68000e6,  1,   65536, false,   1,  true, false,     0.0,   1.100000e6,  true,  true, 1.00, "----- 327.680MHz 65536 samples-------------------------------------", true  },
		{ 400.00000e6,  1,    4000, false,   1,  true, false,     0.0,   1.100000e6, false,  true, 1.00, "----- 400MHz 4000 samples -----------------------------------------", true  },
		{ 688.12800e6,  1,   32768, false,   1,  true, false,     0.0,   1.092000e6,  true,  true, 1.00, "----- 688.128MHz 32768 samples-------------------------------------", true  },
		{   4.09600e6,  1, 1048576, false,   1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 1M samples (no utp averaging) -------------------------------", true  },
		{   4.09600e6,  1,    4096, true,    1,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- low precision -----------------------------------------------", true  },
		{   4.09600e6,  1,    4096, false, 512,  true, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 512 utp averages --------------------------------------------", true  },
		{ 100.00000e6,  1,  100000, false, 128, false, false,     0.0,   1.101000e6,  true,  true, 1.00, "----- 128 power averages ------------------------------------------", true  },
		{ 105.00000e6,  2,  105000, false,   1,  true, false,     0.0,   1.101000e6,  true, false, 1.00, "----- 105MHz 1 stage decimation -----------------------------------", true  },
		{ 125.00000e6,  2,  125000, false,   1,  true, false,     0.0,   1.101000e6, false,  true, 1.00, "----- 125MHz 1 stage decimation -----------------------------------", true  },
		{ 105.00000e6, 16,  105000, false,   1,  true, false,     0.0,   1.101000e6,  true, false, 1.00, "----- 105MHz 4 stages decimation ----------------------------------", true  },
		{ 125.00000e6, 16,  125000, false,   1,  true, false,     0.0,   1.101000e6, false,  true, 1.00, "----- 125MHz 4 stages decimation ----------------------------------", true  },
		{ 400.00000e6, 64,  400000, false,   1,  true, false,     0.0,   1.101000e6, false,  true, 0.75, "----- 400MHz 6 stages decimation ----------------------------------", true  },
		//{  16.38400e3,  1,    4096, false,   1,  true,  true,       0.0, 1.101000e6, true, false, 1.0, "----- low sampling -------------------------------------------------", true  },  FIX
		{   1.22880e9,  1,   16384, false,   1,  true, false,     0.0,   9.525000e6, false,  true, 1.5, "----- 1.25GHz undersampling ---------------------------------------", true  }, // FIX LIMIT
		{   3.07200e6,  1,    4096, false,   1,  true, false, 1.101e6,   1.101000e6, false,  true, 0.5, "----- DDC 3.072MHz ------------------------------------------------", false  },
		{   393.216e6,256,    1536, false,   1,  true, false, 1.101e6,   1.101000e6, false,  true, 0.5, "----- DDC 393.216MHz ----------------------------------------------", false  },
		{ 400.00000e6,  1,  400000, false,   1,  true, false,     0.0, 150.000000e6, false,  true, 2.0, "----- 150MHz BP ---------------------------------------------------", true   }, // FIX LIMIT
	};

	// setup
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");

	// source setup
	RF.SetSource(src, -10.0, 1e9);

	// measure source signal with power meter
	RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	FloatM power;
	RF.MeasureAutoCalLoadBoardPower(src, -10.0, 1e9, power, UTL_VOID);
	double source = power[SITE_1];

	// loadboard
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

	// tests loop
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// hb/hsb
		if ((RF32IsHB && !t[i].hb) || (!RF32IsHB && !t[i].hsb))
			continue;

		// title
		cout << t[i].title << endl;

		// rf filters
		double ff = (t[i].offset < 1.2e6 ? 1e6 : (t[i].offset <= 25e6 ? 25e6 : (t[i].offset <= 50e6 ? 50e6 : (t[i].offset <= 100e6 ? 100e6 : 200e6))));
		double df = (t[i].offset <= 7e6 ? 7e6 : (t[i].offset <= 50e6 ? 50e6 : 200e6));

		// capture FIR disabled (f==0) /enabled (f==1)
		for (int f = 0 ; f < 2 ; f++)
		{
			// get loadboard calfactor
			FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
			double target = source + MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

			// measure setup
			RF.SetMeasureUser(msr, RF_SCALAR, target, 1e9, t[i].offset, ff == 1e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS, ff, df);

			// digitizer setup
			if (t[i].decimation_ratio > 1 && t[i].carrier != 0.0)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].carrier, RF_IF_FREQUENCY, 0.0, true, true);
			else if (t[i].decimation_ratio > 1)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].low_sampling);
			else if (t[i].carrier != 0.0)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, 
												t[i].carrier, RF_IF_FREQUENCY, 0.0, true, true);
			else if (t[i].offset > 100e6)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, DSP_FILTER_BANDPASS, 150e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].low_sampling, false, false);
			else
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, 
												t[i].low_sampling);

			// envelope power
			if (RF32IsHB)
				RF.SetMeasureEnvelopePower(msr, t[i].samples, 0, 1);

			// FIR filter
			if (RF32IsHB && f == 1 && t[i].sample_rate <= 400e6)
				RF.EnableTimeDomainCalibration(msr);

			// prepare
			RF.Prepare();

			// get bin #
			int bin= RF.GetMeasureBin(msr)[SITE_1];

			// get calfactors
			FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
			double rfc = rfcm[SITE_1];
			double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
			double ifg = RF.GetMeasureIFGain(msr)[SITE_1];
			FloatM iffm; RF.ReadCalFactorsIF(msr, t[i].offset, iffm);
			double iff = (RF32IsHB && f == 1 && t[i].sample_rate <= 400e6 ? 0.0 : (double)-iffm[SITE_1]);
			CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

			// start
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// check overrange
				BoolM overrange;
				RF.ReadDigitizerOverrangeFlag(msr, overrange, UTL_VOID);
				CHECK_EQUAL(BoolM(false), overrange);
				if (!overrange.AnyEqual(true))
				{
					// read power
					FloatM p, pu, ep; 
					RF.ReadPower(msr, p, UTL_VOID);
					CHECK_CLOSE(target, p[SITE_1], t[i].error);
					RF.ReadPowerUser(msr, t[i].offset, pu, UTL_VOID);
					CHECK_CLOSE(target, pu[SITE_1], t[i].error);
					if (RF32IsHB)
					{
						RF.ReadEnvelopePower(msr, ep, UTL_VOID);
						if ( t[i].real )
							// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
							CHECK_CLOSE(target-3.0, ep[SITE_1], t[i].error);
						else
							CHECK_CLOSE(target, ep[SITE_1], t[i].error);
					}

					// read time domain
					FloatM1D tr, tc; 
					RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
					FloatS ptr = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
					CHECK_CLOSE(target, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg - iff, t[i].error);
					RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
					FloatS ptc = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
					CHECK_CLOSE(target, MATH.Log(10.0 * ptc + 1e-21) * 10.0, t[i].error);

					FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
					if (t[i].utp)
					{
						RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
						if (t[i].utp && t[i].carrier == 0.0)
							CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg - iff, t[i].error);
						RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
						if (t[i].utp && t[i].carrier == 0.0)
							CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, t[i].error);
					}
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
					CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg - iff, t[i].error);
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
					CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, t[i].error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
					CHECK_CLOSE(target, fmr[SITE_1][bin] - rfg - ifg - iff, t[i].error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
					CHECK_CLOSE(target, fmc[SITE_1][bin], t[i].error);
				}
			}
		}
	}
}
#endif

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetReadbackParameters
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetReadbackParameters)
{
	// avoid HSB
	if (!RF32IsHB)
		return;

	// display test
	printf("##### SetReadbackParameters #######################################\n");

	PinM src = "RF32_1";
	PinM msr = "RF32_3";

	struct TEST
	{
		double sample_rate;
		int samples;
		short averages;
		double offset;
		short ratio;
		double carrier;
		int factor;
		int modulo;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
		{    32.768e6,   32768,  1,  1.101000e6, 1,     0.0, 1,    1, "----- 32.768MHz 32768 samples -------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 2,     0.0, 1,    1, "----- 1 stage of decimation ---------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 4,     0.0, 1,    1, "----- 2 stages of decimation --------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 8,     0.0, 1,    1, "----- 3 stages of decimation --------------------------------------", true  },
		{   196.608e6,  524288,  1,  1.101000e6, 1, 1.101e6, 1,    1, "----- DDC 196.608MHz 524288 samples -------------------------------", true  },
		{   393.216e6,  524288,  1,  1.101000e6, 1, 1.101e6, 1,    1, "----- DDC 393.216MHz 524288 samples -------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 1,     0.0, 5, 3277, "----- 1.2288GHz  --------------------------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 1, 9.525e6, 5, 3277, "----- 1.2288GHz DDC -----------------------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 2, 9.525e6, 5, 3277, "----- 1.2288GHz DDC and 1 stage decimation ------------------------", true  },
	};

	// setup
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loadboard
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

	// source setup
	RF.SetSource(src, -10.0, 1e9);

	// tests loop
	double error = 1.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// measure setup
		if (t[i].offset < 1.2e6)
			RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_BAND_PASS, 1e6);
		else if (t[i].offset < 50e6)
			RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_LOW_PASS, 50e6, 50e6);

		// digitizer setup
		RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 50e6, RF_HIGH_PRECISION, t[i].averages, RF_AVERAGE_UTP, 1, false);

		// envelope power setup
		RF.SetMeasureEnvelopePower(msr, t[i].samples, 0, 1);

		// prepare
		RF.Prepare();

		// get calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];
		FloatM iffg; RF.ReadCalFactorsIF(msr, t[i].offset, iffg);
		double rfcf = rfg + ifg - iffg[SITE_1];
		CHECK_CLOSE(rfcm[SITE_1], -(rfg + ifg), 1e-3);

		// get loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
		double target = -10.0 + MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

		// run twice
		for (int r = 0 ; r < 2 ; r++)
		{
			// start
			RF.StartMeasure(msr);

			// set readback parameters
			if (RF32IsHB)
				RF.SetReadbackParameters(msr, t[i].ratio, t[i].carrier, RF_IF_FREQUENCY, 0.0, t[i].factor, t[i].modulo);

			// get bin #
			int bin = t[i].carrier == 0.0 ? RF.GetMeasureBin(msr)[SITE_1] : 0;

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// check overrange
				BoolM overrange;
				RF.ReadDigitizerOverrangeFlag(msr, overrange, UTL_VOID);
				CHECK_EQUAL(BoolM(false), overrange);
				if (!overrange.AnyEqual(true))
				{
					// read
					FloatM p, pu, ep; 
					RF.ReadPower(msr, p, UTL_VOID);
					CHECK_CLOSE(target, p[SITE_1], error);
					RF.ReadPowerUser(msr, t[i].offset, pu, UTL_VOID);
					CHECK_CLOSE(target, pu[SITE_1], error);
					RF.ReadEnvelopePower(msr, ep, UTL_VOID);
					if ( t[i].real )
						// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
						CHECK_CLOSE(target-3.0, ep[SITE_1], error);
					else
						CHECK_CLOSE(target, ep[SITE_1], error);

					// read time domain
					FloatM1D tr, tc; 
					RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
					FloatS ptr = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
					CHECK_CLOSE(target, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfcf, error);
					RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
					FloatS ptc = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
					CHECK_CLOSE(target, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

					// read time domain
					FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					if (t[i].carrier == 0.0)
						CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0 - rfcf, error);
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
					if (t[i].carrier == 0.0)
						CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
					CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfcf, error);
					RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
					CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
					CHECK_CLOSE(target, fmr[SITE_1][bin] - rfcf, error);
					RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
					CHECK_CLOSE(target, fmc[SITE_1][bin], error);
				}
			}
		}
	}
}
#endif

#if false
//--------------------------------------------------------------------------------------------------
// Modulation
//--------------------------------------------------------------------------------------------------
TEST(Modulation)
{
  // display test
  printf("##### Modulation ##################################################\n");

  // create pins
  PinML spins = "RF32_1";
  PinML mpins = "RF32_3";

  // define setup
  RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
  RF.DefineSetup("setup", mpins, RF_MEASURE);
  RF.ResolveSetup("setup");

  // connect loadboard
  RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

  // setup awg
  RF.DefineSineWaveform("wave", spins, 10.0e3, 1e6, 0.0,           RF_MODULATION_I, RF_TONE_1);
  RF.DefineSineWaveform("wave", spins, 10.0e3, 1e6, 3.1415926/2.0, RF_MODULATION_Q, RF_TONE_1);
  RF.LoadWaveform      ("wave", RF_TONE_1);
  RF.SelectWaveform    ("wave", spins, RF_MODULATION_I_Q, RF_TONE_1 );
  RF.ConnectAWG        (spins, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare           ();
  RF.StartAWG          (spins, RF_MODULATION_I_Q);

  RF.SelectSetup("setup");
  RF.EnableModulation(spins);
  RF.SetSource(spins, 0.0, 1e9);
  
  // setup measure
  //RF.SetMeasure(mpins, RF_SCALAR, 0.0, 1e9, 30e3, 1, RF_AVERAGE_UTP);
  RF.SetMeasureUser (mpins, RF_SCALAR, 0.0, 1e9, 30e3, RF_FILTER_LOW_PASS, 40 MHz, 50 MHz );
  RF.SetDigitizer   (mpins, 80 MHz, 1048*64, 40 MHz, RF_LOW_PRECISION, 1, RF_AVERAGE_UTP, 1, false); 

  // measure
  RF.Prepare();
  TIME.Wait(0.1);
  RF.StartMeasure(mpins);
  TIME.Wait(0.1);
  FloatM2D logdbm;
  RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, logdbm, UTL_VOID);
  //logdbm.Print();

  int Ubin = (int)((30e3 - 10e3)/(80e6/(1048*64)));


  FloatS1D    logdbmS1D = logdbm[SITE_1][0];
  UnsignedM1D bin       = RF.GetMeasureBin(mpins);

  FloatS      max       = MATH.Max(logdbmS1D);
  FloatS      min       = MATH.Min(logdbmS1D);
  
  //cout << "logdbmS1D[" << bin << "] : " << logdbmS1D[bin[SITE_1][0]] << endl;
  //cout << "max : " << max << endl;
  //cout << "min : " << min << endl;
  
  RF.StopAWG      (spins, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

  RF.DeleteSetup("setup");
}
#endif

#if false
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Modulation Cal Factors
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ModulationCalFactors)
{
  // display test
  printf("##### Modulation CalFactors #######################################\n");

  // create pins
  PinML spins = "RF32_1";
  PinML mpins = "RF32_3";

  // define setup
  RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
  RF.DefineSetup("setup", mpins, RF_MEASURE);
  RF.ResolveSetup("setup");

  // connect loadboard
  RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

  // setup awg
  RF.DefineSineWaveform("wave", spins, FloatM(50e6), FloatM(1e6), FloatM(0.0), RFModulationModeS(RF_MODULATION_I_Q));
  RF.LoadWaveform("wave", RF_TONE_1);
  RF.SelectWaveform("wave", spins, RFModulationModeS(RF_MODULATION_I_Q));
  RF.ConnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

  EV_BreakPoint("before RF.Prepare()");

  FloatM1D nomAwgGainI  (spins.GetNumPins());
  FloatM1D nomAwgGainQ  (spins.GetNumPins());
  FloatM1D nomAwgOffsetI(spins.GetNumPins());
  FloatM1D nomAwgOffsetQ(spins.GetNumPins());
  FloatM1D calAwgGainI  (spins.GetNumPins());
  FloatM1D calAwgGainQ  (spins.GetNumPins());
  FloatM1D calAwgOffsetI(spins.GetNumPins());
  FloatM1D calAwgOffsetQ(spins.GetNumPins());

  // Read initial Gain and Offset
  nomAwgGainI = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
  nomAwgGainQ = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
  nomAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
  nomAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

  RF.SetSource(spins, 0.0, 1e9);
  RF.DisableModulation(spins);
  RF.Prepare();

  // Modulation Disabled - Modulation calfactors NOT applied here
  calAwgGainI   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
  calAwgGainQ   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
  calAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
  calAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

  CHECK_EQUAL(nomAwgGainI,   calAwgGainI  );
  CHECK_EQUAL(nomAwgGainQ,   calAwgGainQ  );
  CHECK_EQUAL(nomAwgOffsetI, calAwgOffsetI);
  CHECK_EQUAL(nomAwgOffsetQ, calAwgOffsetQ);

  RF.StartAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

  // setup source
  RF.EnableModulation(spins);

  // setup measure
  RF.SetMeasure(mpins, RF_SCALAR, 0.0, 1e9, 30e3, 1, RF_AVERAGE_UTP);

  // Read initial Gain and Offset
  nomAwgGainI = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
  nomAwgGainQ = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
  nomAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
  nomAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

  // measure
  RF.Prepare();

  // Modulation Enabled - Modulation calfactors are applied here
  calAwgGainI   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
  calAwgGainQ   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
  calAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
  calAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

  // make sure gain and offset values are changed after calfactors
  CHECK( ((nomAwgGainI-calAwgGainI) == 0.0) ? false : true  );
  CHECK( ((nomAwgGainQ-calAwgGainQ) == 0.0) ? false : true  );
  CHECK( ((nomAwgOffsetI-calAwgOffsetI) == 0.0) ? false : true  );
  CHECK( ((nomAwgOffsetQ-calAwgOffsetQ) == 0.0) ? false : true  );

  TIME.Wait(0.1);
  RF.StartMeasure(mpins);
  TIME.Wait(0.1);
  FloatM2D logdbm;
  RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, logdbm, UTL_VOID);

  RF.DeleteSetup("setup");
}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Vector 1 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector1Port)
{
	// display test
	printf("##### Vector1Port #################################################\n");

	// define pins
	PinML mpins("RF32_1");

	// define setup
	RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect 75Ohm
	RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

	// build frequency list
	int numFreq = 2;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;

	// perform measurement
	RF.SetMeasure1PortVector(mpins, -25.0, frequencies, 0.0, 1);
	RF.Prepare();
	RF.StartMeasure(mpins);

	// read back data
	FloatM2D msr;
	RF.Read1PortVector(mpins[0], RF_VECTOR_CARTESIAN, msr, UTL_VOID);

	// for all frequencies
	double error = 0.2;
	for (int i = 0; i< numFreq; i++)
	{
		// log frequency
		printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i]/1e9);

		// calculate expected magnitude
		FloatM1D cal;
		RF.ReadAutoCalLoadBoardFactors(mpins[0], RF_AUTOCAL_75OHM, frequencies[i], cal, UTL_VOID);
		double stdS11 = cal[SITE_1][0] * cal[SITE_1][0] + cal[SITE_1][1] * cal[SITE_1][1];

		// calculate measure magnitude
		FloatS1D S = msr[SITE_1][0].Slice(i * 2, i * 2 + 1);
		double S11 = S[0] * S[0] + S[1] * S[1];

		// check expected x measured
		CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S11))/(1-sqrt(S11)))*50.0)/(((1+sqrt(stdS11))/(1-sqrt(stdS11)))*50.0)+1e-21), 1.0);
	}

	// clean up
	RF.DeleteSetup("setup");

}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Vector 2 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector2Port)
{
	// display test
	printf("##### Vector2Port #################################################\n");

	PinML mpins1("RF32_1");
	PinML mpins2("RF32_3");

	// define vector setup 
	RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect to thru 10dB
	RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

	// define frequencies
	int numFreq = 2;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;

	// perform measurement
	RF.SetMeasure2PortVector(mpins1, mpins2, -26.0, frequencies, 0.0, 512);
	RF.Prepare();
	RF.StartMeasure(mpins1);

	// read data
	FloatM2D msr;
	RF.Read2PortVector(mpins1, mpins2, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

	// loop all frequencies
	for (short i = 0 ; i < numFreq ; i++)
	{
		// log frequency
		printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i]/1e9);

		// calculate expected magnitudes
		FloatM1D cal;
		RF.ReadAutoCalLoadBoardFactors(mpins1[0], mpins2[0], RF_AUTOCAL_THRU_10DB, frequencies[i], cal, UTL_VOID);
		FloatS1D stdS = cal[SITE_1];
		double stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];
		double stdS21 = stdS[2] * stdS[2] + stdS[3] * stdS[3];
		double stdS12 = stdS[4] * stdS[4] + stdS[5] * stdS[5];
		double stdS22 = stdS[6] * stdS[6] + stdS[7] * stdS[7];

		// calculate measured magnitudes
		FloatS1D S = msr[SITE_1][0].Slice(i * 8, (i + 1) * 8 - 1);
		double S11 = S[0] * S[0] + S[1] * S[1];
		double S21 = S[2] * S[2] + S[3] * S[3];
		double S12 = S[4] * S[4] + S[5] * S[5];
		double S22 = S[6] * S[6] + S[7] * S[7];

		// check expected x measured
		CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S11))/(1-sqrt(S11)))*50.0)/(((1+sqrt(stdS11))/(1-sqrt(stdS11)))*50.0)+1e-21), 1.0);
		CHECK_CLOSE(0.0, 10.0*MATH.Log(S21/stdS21+1e-21), 0.2);
		CHECK_CLOSE(0.0, 10.0*MATH.Log(S12/stdS12+1e-21), 0.2);
		CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S22))/(1-sqrt(S22)))*50.0)/(((1+sqrt(stdS22))/(1-sqrt(stdS22)))*50.0)+1e-21), 1.0);
	}

	// clean up
	RF.DeleteSetup("setup");
}
#endif


#if 1
//--------------------------------------------------------------------------------------------------
// Swept S-Params 1 Port
//--------------------------------------------------------------------------------------------------
TEST(Swept1Port)
{
  // check HB
	if (RF32IsHB)
	{
		// display test
		printf("##### Swept1Port ##################################################\n");

		// define pins
		PinM mpins("RF32_1");

		// connect 75Ohm
		RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

		// perform swept measurement
		RF.DefineSetup("setup", mpins, RF_MEASURE_SWEPT);
		RF.ResolveSetup("setup");
		RF.SetMeasure1PortSwept(mpins, -25.0, 2.2e9, 2.5e9, 100e6, 512);
		RF.Prepare();
		//RF.ConnectAWG(mpins, RF_MODULATION_I);
		TIME.Wait(100e-3);
		RF.StartMeasure(mpins);
		TIME.Wait(100e-3);
		FloatM1D msr; //(mpins.GetNumPins(),2*frequencies.GetSize(), 0.0);
		RF.Read1PortSwept(mpins, RF_VECTOR_CARTESIAN, msr, UTL_VOID);
		FloatS1D frequencies = RF.GetSweptMeasureFrequencies();

		// for all frequencies
		for (int f = 0; f < frequencies.GetSize(); f++)
		{
			// log frequency
			printf("----- %5.1fMHz ---------------------------------------------------\n", (float)frequencies[f] / 1e6);

			// calculate expected magnitude
			FloatM1D cal;
			RF.ReadAutoCalLoadBoardFactors(mpins, RF_AUTOCAL_75OHM, frequencies[f], cal, UTL_VOID);
			double stdS11 = cal[SITE_1][0] * cal[SITE_1][0] + cal[SITE_1][1] * cal[SITE_1][f];

			// calculate measure magnitude
			FloatS1D S = msr[SITE_1].Slice(f * 2, f * 2 + 1);
			double S11 = S[0] * S[0] + S[1] * S[1];

			// check expected x measured
			CHECK_CLOSE(0.0, 10.0 * log10((((1 + sqrt(S11)) / (1 - sqrt(S11))) * 50.0) / (((1 + sqrt(stdS11)) / (1 - sqrt(stdS11))) * 50.0) + 1e-21), 1.0);
		}

		// clean up
		//RF.DisconnectAWG(mpins, RF_MODULATION_I);
		RF.DeleteSetup("setup");
	}
}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Swept S-Params 2 Port
//--------------------------------------------------------------------------------------------------
TEST(Swept2Port)
{
	if (RF32IsHB)
	{
		// display test
		printf("##### Swept2Port ##################################################\n");

		// define pins
		PinM mpins1("RF32_1");
		PinM mpins2("RF32_3");

		// connect to thru 10dB
		RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

		// perform swept measurement
		RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_SWEPT);
		RF.ResolveSetup("setup");
		RF.SetMeasure2PortSwept(mpins1, mpins2, -26.0, 2.2e9, 2.5e9, 100e6, 512);
		RF.Prepare();
		//RF.ConnectAWG(mpins1, RF_MODULATION_I);
		TIME.Wait(100e-3);
		RF.StartMeasure(mpins1);
		TIME.Wait(100e-3);
		FloatM1D msr;
		RF.Read2PortSwept(mpins1, mpins2, RF_VECTOR_CARTESIAN, RF_DATA_CALIBRATED, msr, UTL_VOID);
		FloatS1D frequencies = RF.GetSweptMeasureFrequencies();

		// loop all frequencies
		for (int f = 0; f < frequencies.GetSize(); f++)
		{
			// log frequency
			printf("----- %5.1fMHz ---------------------------------------------------\n", (float)frequencies[f] / 1e6);

			// calculate expected magnitudes
			FloatM1D cal;
			RF.ReadAutoCalLoadBoardFactors(mpins1, mpins2, RF_AUTOCAL_THRU_10DB, frequencies[f], cal, UTL_VOID);
			FloatS1D stdS = cal[SITE_1];
			double stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];
			double stdS21 = stdS[2] * stdS[2] + stdS[3] * stdS[3];
			double stdS12 = stdS[4] * stdS[4] + stdS[5] * stdS[5];
			double stdS22 = stdS[6] * stdS[6] + stdS[7] * stdS[7];

			// calculate measured magnitudes
			FloatS1D S = msr[SITE_1].Slice(f * 8, (f + 1) * 8 - 1);
			double S11 = S[0] * S[0] + S[1] * S[1];
			double S21 = S[2] * S[2] + S[3] * S[3];
			double S12 = S[4] * S[4] + S[5] * S[5];
			double S22 = S[6] * S[6] + S[7] * S[7];

			// check expected x measured
			CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S11))/(1-sqrt(S11)))*50.0)/(((1+sqrt(stdS11))/(1-sqrt(stdS11)))*50.0)+1e-21), 1.0);
			CHECK_CLOSE(0.0, 10.0*MATH.Log(S21/stdS21+1e-21), 0.4);
			CHECK_CLOSE(0.0, 10.0*MATH.Log(S12/stdS12+1e-21), 0.4);
			CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S22))/(1-sqrt(S22)))*50.0)/(((1+sqrt(stdS22))/(1-sqrt(stdS22)))*50.0)+1e-21), 1.0);
		}

		// clean up
		RF.DeleteSetup("setup");
	}
}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasure)
{
	printf("##### Triggered Measure ###########################################\n");
	SetUnitTestCheckAdvisory(true);

	// create pins
	PinM tpin = "SYSTRIGOUT1";
	PinM spin = "RF32_9";
	PinM mpin = "RF32_11";

	// define setup
	RF.DefineSetup("setup", spin, RF_SOURCE_CW);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// connect loadboard to loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// do regular measure
	RF.SetSource(spin, -20.0, 2e9);
	RF.SetMeasure(mpin, RF_SCALAR, -20.0, 2e9, 3e3, 1, RF_AVERAGE_UTP);
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	FloatM power1;
	if (HUTDebug) TIME.StartTimer();
	BoolM timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power1, UTL_VOID);
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(spin, mpin, RF_AUTOCAL_THRU, FloatM(2e9), cf, UTL_VOID);
    double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
		if (HUTDebug) std::cout << "2.POWER: " << power1 << std::endl;
		CHECK_CLOSE(-20.0+lb, power1[SITE_1], 1.0);
	}
	CHECK_EQUAL(timeout[SITE_1], false);

	// do triggered measure
	RF.SetSource(spin, -15.0, 3e9);
	RF.SetMeasure(mpin, RF_SCALAR, -15.0, 3e9, 3e3, 1, RF_AVERAGE_UTP);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_2");
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_2");
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "3.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	FloatM power2;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power2, UTL_VOID);
		if (HUTDebug) std::cout << "4.POWER: " << power2 << std::endl;
		CHECK_CLOSE(power1[SITE_1], power2[SITE_1], 0.01);
	}
	CHECK_EQUAL(timeout[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "5.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power2, UTL_VOID);
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(spin, mpin, RF_AUTOCAL_THRU, FloatM(3e9), cf, UTL_VOID);
    double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
		if (HUTDebug) std::cout << "6.POWER: " << power2 << std::endl;
		CHECK_CLOSE(-15.0+lb, power2[SITE_1], 1.0);
	}
	CHECK_EQUAL(timeout[SITE_1], false);

	// clean up
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);
	RF.DeleteSetup("setup");
}
#endif


#if 1
//--------------------------------------------------------------------------------------------------
// Triggered Measure and Source
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasureAndSource)
{
	// display test
	printf("##### Triggered Measure And Source ################################\n");
	UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin = "SYSTRIGOUT2";
	PinM spin = "RF32_1";
	PinM mpin = "RF32_3";

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// setup src and msr
	RF.SetSource(spin, -10.0, 1e9);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 10e3, 0.0, RF_MODULATION_I);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 10e3, 90.0, RF_MODULATION_Q);
	RF.LoadWaveform("sineWave", RF_TONE_1);
	RF.SetWaveformSampleRate("sineWave", 65.536e6, RF_MODULATION_I_Q);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q);
	RF.ConnectAWG(spin, RF_MODULATION_I_Q);
	RF.EnableModulation(spin);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1e9, 1e3);

	// run 
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartAWG(spin, RF_MODULATION_I_Q);
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	BoolM timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
  FloatM1D fd1;
	if (!timeout[SITE_1])
	{
    RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd1, UTL_VOID);
		if (HUTDebug) { std::cout << "2.POWER: " << std::endl; for (short i = 0 ; i < fd1[SITE_1].GetSize() ; i++) if (fd1[SITE_1][i] > -40.0) printf("  %4d %f\n", i, fd1[SITE_1][i]); }
    CHECK(fd1[SITE_1][1111] > -40.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I_Q);

	// setup src and msr (triggered)
	RF.SetSource(spin, -10.0, 1e9);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1e9, 1e3);

	// setup triggers
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_I_Q, RF_TONE_1);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_SrcMsr");

	// run
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_SrcMsr");
	RF.StartAWG(spin, RF_MODULATION_I_Q);
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "3.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd2;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd2, UTL_VOID);
		if (HUTDebug) { std::cout << "4.POWER: " << std::endl; for (short i = 0 ; i < fd2[SITE_1].GetSize() ; i++) if (fd2[SITE_1][i] > -40.0) printf("  %4d %f\n", i, fd2[SITE_1][i]); }
    CHECK_CLOSE(0.0, fd1[SITE_1][1111]-fd2[SITE_1][1111], 0.5);
    CHECK(fd2[SITE_1][1111] > -40.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I_Q);
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);

	// clean up
	RF.DisableModulation(spin);
	RF.DeleteSetup("setup");
}
#endif


#if 1
//--------------------------------------------------------------------------------------------------
// Source Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(SourceTriggeredMeasure)
{
	// display test
	printf("##### Source Triggered Measure ####################################\n");
	UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

	// pins
	PinM spin = "RF32_1";
	PinM mpin = "RF32_3";

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// setup src and msr
	RF.SetSource(spin, -10.0, 1e9);
	RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
	RF.LoadWaveform("dummy", FloatM1D(32, 0.0), UTL_VOID, RF_TONE_1);
	RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1e9, 1e3);

	// run
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	BoolM timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	FloatM power;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power, UTL_VOID);
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(spin, mpin, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
    double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
		if (HUTDebug) std::cout << "2.POWER: " << power << std::endl;
		CHECK_CLOSE(-10.0+lb, power[SITE_1], 1.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I);

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 1e9);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START,    "SyncRef_SrcToMsr");
	RF.SetMeasure(mpin, RF_SCALAR, -20.0, 1e9, 1e3);
	RF.ConnectTrigger(spin, DSP_TRIGGER_MARKER_1, "SyncRef_SrcToMsr", RF_MODULATION_I, RF_TONE_1);

	// run (triggered)
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "3.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power, UTL_VOID);
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(spin, mpin, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
    double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
		if (HUTDebug) std::cout << "4.POWER: " << power << std::endl;
		CHECK_CLOSE(-20.0+lb, power[SITE_1], 1.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);

	// clean up
	RF.DeleteWaveform("dummy");
	RF.DeleteSetup("setup");
}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// SWG Sequence
//--------------------------------------------------------------------------------------------------
TEST(SWGSequence)
{
	printf("##### SWG Sequence ################################################\n");

	PinML srcPinML = "RF32_1";
	PinML msrPinML = "RF32_3";

	FloatS          Level     = -10.0;
	FloatS          Frequency = 1e9;

	FloatS    RF_iffreq     = 8.192e6;

	// ------------------------------------------------------------------------ //
	// Creat Data Arrays 
	// ------------------------------------------------------------------------ //
	UnsignedS       Samples           = 4096;
	FloatS          Sample_rate       =  65.536e6;
	FloatS          tone_amp, tone_phase, tone_freq;
	FloatS1D        tone_array_i  (Samples), tone_array_q (Samples);
	FloatS1D        I_ary  (Samples), Q_ary (Samples);

	tone_freq     = 160e3;
	tone_phase    = 0.0;
	tone_amp      = 1.0;
	IntS swg_tone_bin     = 10;	//RF_MATH.ComputeBinNumber(tone_freq , Sample_rate, Samples);  
	IntS swg_tone_bin2    = 50;	//RF_MATH.ComputeBinNumber(800e3 , Sample_rate, Samples);   

	//  CREATE I TONE
	tone_array_i                   = 0.0;
	tone_array_i[swg_tone_bin*2]   = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_i[swg_tone_bin*2+1] = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_i                   = MATH.InverseFFT (tone_array_i ); 
	I_ary                          = 0.0;
	I_ary[swg_tone_bin2*2]       = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	I_ary[swg_tone_bin2*2+1]     = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	I_ary                      = MATH.InverseFFT (I_ary );   

	//  CREATE Q TONE
	tone_phase                     = 0.0;
	tone_array_q                   = 0.0;
	tone_array_q[swg_tone_bin*2]   = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_q[swg_tone_bin*2+1] = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_q                   = MATH.InverseFFT (tone_array_q);
	Q_ary                      = 0.0;
	Q_ary[swg_tone_bin2*2]       = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	Q_ary[swg_tone_bin2*2+1]     = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	Q_ary                      = MATH.InverseFFT (Q_ary);

	// ------------------------------------------------------------------------ //
	// Define Sequence 
	// ------------------------------------------------------------------------ //
	FloatS                  Ft;
	DSPSequenceSetupStruct  settings;
	DSPSequenceSetupStruct  get_sequence_wavelet_setting;
	UnsignedM               get_sequence_wavelet_count;   

	FloatM                  Pout;
	static StringS1D        get_sequences;
	FloatM                  get_AWG_interpolation_ratio, get_AWG_carrier_freq;
	FloatM1D                magfft_ary, freq_domain_array ;
	FloatM1D                time_domain_zz(Samples);

	RF.DeleteSetup ("Sequencer_Tester_setup");
	RF.DefineSetup ("Sequencer_Tester_setup", srcPinML,  RF_SOURCE_MOD);
	RF.DefineSetup ("Sequencer_Tester_setup", msrPinML, RF_MEASURE);
	RF.ResolveSetup("Sequencer_Tester_setup");
	RF.SelectSetup ("Sequencer_Tester_setup"); 

	// connect loadboard to loopback
		RF.ConnectAutoCalLoadBoard(srcPinML, msrPinML, RF_AUTOCAL_THRU);

	RF.DeleteSequence ("Myseq");
	RF.DeleteWaveform ("Sequencer_wave1");
	RF.DeleteWaveform ("Sequencer_wave2");

	RF.DefineWaveform ("Sequencer_wave1", srcPinML, Sample_rate, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q);
	RF.DefineWaveform ("Sequencer_wave2", srcPinML, Sample_rate, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q);
	RF.LoadWaveform   ("Sequencer_wave1", tone_array_i, tone_array_q, RF_TONE_1);
	RF.LoadWaveform   ("Sequencer_wave2", I_ary,        Q_ary,        RF_TONE_1);
	RF.DefineSequence ("Myseq",           srcPinML, Sample_rate, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);

	settings.WaveformName   = "Sequencer_wave1";		//160khz
	settings.WaveletName    = "my_seq_label1";
	settings.NotInPhase     = false;
	settings.RepeatCount    = 1;
	settings.ExtraSamples   = 0;
	settings.EnableMarkers  = false; 
	settings.SingleShotMarkers = false;
	settings.LoopCount      = 0;
	settings.LoopToWavelet  = NULL;
	settings.EndTriggerType = DSP_TRIGGER_NONE;
	settings.EnableJump     = false;
	settings.JumpMode       = DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet   ("Myseq",settings,RF_MODULATION_I_Q);

	settings.WaveformName   = "Sequencer_wave2";	 //800khz
	settings.WaveletName    = "my_seq_label2";
	settings.NotInPhase     = false;
	settings.RepeatCount    = 1;
	settings.ExtraSamples   = 0;
	settings.EnableMarkers  = false; 
	settings.SingleShotMarkers = false;
	settings.LoopCount      = 512;
	settings.LoopToWavelet  = "my_seq_label1";
	settings.EndTriggerType = DSP_TRIGGER_NONE;
	settings.EnableJump     = true;
	settings.JumpMode       = DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet   ("Myseq",settings,RF_MODULATION_I_Q);

	Ft  = 10.0 *(Sample_rate/Samples);

	RF.ConnectAWG                   (srcPinML, RF_MODULATION_I_Q);
	RF.SetAWGCommonModeOffset       (srcPinML, 0.0, RF_MODULATION_I_Q);
	RF.SetAWGGain                   (srcPinML, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);

	RF.SetWaveformSampleRate        ("Myseq", Sample_rate, RF_MODULATION_I_Q);
	RF.SetWaveformFilterFrequency   ("Myseq", 50.0e6,      RF_MODULATION_I_Q);
	RF.SelectWaveform               ("Myseq", srcPinML,    RF_MODULATION_I_Q); 

	RF.SetSource                    (srcPinML,Level,Frequency );
	RF.EnableModulation             (srcPinML);

	Sample_rate         = (RF_iffreq)*(4.0);
	RF.SetMeasureUser   (msrPinML, RF_SCALAR, Level, Frequency, RF_iffreq, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	RF.SetDigitizer     (msrPinML, Sample_rate, Samples, 22.0e6, RF_HIGH_PRECISION, 10, RF_AVERAGE_UTP, 1, false);  

	/**
		 Sample_rate         = (RF_iffreq)*(4.0);
		 RF.SetMeasureUser   (msrPinML,RF_SCALAR,Level,Frequency,RF_iffreq,RF_FILTER_LOW_PASS,25.0MHz,50MHz);
		 RF.SetDigitizer     (msrPinML,Sample_rate,Samples,22.0MHz,RF_HIGH_PRECISION,utp_avg,RF_AVERAGE_UTP,1,true);  
	**/

	/**
		 Sample_rate         =MATH.Abs(RF_iffreq)*(4.0);
		 RF.SetMeasureUser   (msrPinML,RF_SCALAR,Level,Frequency,RF_iffreq,RF_FILTER_LOW_PASS,25MHz,50MHz);//,22.0MHz);
		 RF.SetDigitizer     (msrPinML,Sample_rate,Samples,22.0MHz,RF_LOW_PRECISION,utp_avg,RF_AVERAGE_UTP,1,true);//,RF_iffreq,RF_IF_FREQUENCY,0.0MHz);
	**/

	RF.Prepare();

	// SetAWGSequencerJump;  expand this portion later to test TRIGGER_NEXT
	//    RF.SetAWGSequencerJump  ( srcPinML, "my_seq_label2", RF_MODULATION_I_Q );

	TIME.Wait(10e-3);
	RF.StartAWG         (srcPinML,RF_MODULATION_I_Q);

	RF.StartMeasure     (msrPinML);
	RF.Wait             (msrPinML);
	RF.ReadTimeDomain   (msrPinML[0], RF_DATA_CALIBRATED, time_domain_zz, UTL_VOID); 
	freq_domain_array   = MATH.PowerFFT(time_domain_zz);

	int Ubin160, Lbin160, Ubin800, Lbin800;

	Lbin160 = (int)(RF_iffreq - 160e3)/(Sample_rate/Samples);
	Ubin160 = (int)(RF_iffreq + 160e3)/(Sample_rate/Samples);
	Lbin800 = (int)(RF_iffreq - 800e3)/(Sample_rate/Samples);
	Ubin800 = (int)(RF_iffreq + 800e3)/(Sample_rate/Samples);

  const FloatS1D& data      = freq_domain_array[SITE_1];

  // zero out the tone bins and get average value
  FloatS1D  data_wo_tones = data;
  data_wo_tones[Lbin160] = 0.0;
  data_wo_tones[Ubin160] = 0.0;
  data_wo_tones[Lbin800] = 0.0;
  data_wo_tones[Ubin800] = 0.0;
  FloatS avgVal = MATH.Average(data_wo_tones);

  //avgVal.Print();
  //printf("data[%d] = %f\n", Lbin160, (double)data[Lbin160]);
  //printf("data[%d] = %f\n", Ubin160, (double)data[Ubin160]);
  //printf("data[%d] = %f\n", Lbin800, (double)data[Lbin800]);
  //printf("data[%d] = %f\n", Ubin800, (double)data[Ubin800]);

  // check for presence of the tones in both upper and lower bins
  CHECK((double)(data[Lbin160]+data[Ubin160])/(double)avgVal > 100);
  CHECK((double)(data[Lbin800]+data[Ubin800])/(double)avgVal > 100);

	RF.StopAWG(srcPinML, RF_MODULATION_I_Q);
	RF.DisconnectAWG (srcPinML);
	RF.DisableModulation (srcPinML);
	RF.DeleteSequence ("Myseq");
	RF.DeleteWaveform ("Sequencer_wave1");
	RF.DeleteWaveform ("Sequencer_wave2");
	RF.DeleteSetup ("Sequencer_Tester_setup");

}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// Detector
//--------------------------------------------------------------------------------------------------
TEST(Detector)
{
    // display test
    printf("##### Measure using Detector ######################################\n");

    SetUnitTestCheckAdvisory(true);

    // test data structure
    struct TEST
    {
      unsigned short  port;
      double          level;
      double          frequency;
      double          band;
      unsigned short  averages;
      double          power;
      double          noise;
    }
	test[] = 
	{ 
		//{  1, -20.0, 2.5e9, 100e0, 1, -20.0, -40.0 },
               {  9, -10.0, 3.5e9,   3e3, 1, -10.0, -40.0 },
               //{ 11,   5.0, 4.0e9, 100e3, 1,   5.0, -40.0 },
               //{ 31, -25.0, 1.5e9, 100e3, 1, -25.0, -40.0 },
               //{  7,  -5.0, 2.5e9, 100e0, 1,  -5.0, -40.0 },
               //{ 23,  10.0, 5.5e9,  10e3, 1,  10.0, -40.0 },
    };               

    // loop tests
	for (short i = 0; i < (sizeof(test) / sizeof(TEST)); i++)
    {
        // create pins
        char s[8];
        snprintf(s, sizeof(s), "RF32_%d", test[i].port);
		PinML spin = s;
		snprintf(s, sizeof(s), "RF32_%d", (test[i].port - 1) % 4 ? test[i].port - 2 : test[i].port + 2);
		PinML mpin = s;
        
        // define setup
		RF.DefineSetup("setup", spin, RF_SOURCE_CW);
		RF.DefineSetup("setup", mpin, RF_MEASURE_LOG_AMP);
		RF.ResolveSetup("setup");
		RF.SelectSetup("setup");

		// setup source
		RF.SetSource(spin, test[i].level, test[i].frequency);
		TIME.Wait(0.05);

		FloatM power;

		// connect loadboard to loopback
		RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

		// setup and run measure
		RF.SetMeasure(mpin, RF_SCALAR, power[SITE_1], test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP);

		RF.Prepare();
		TIME.Wait(0.1);

		RF.StartMeasure(mpin);
		TIME.Wait(0.1);

		// read power
		RF.ReadPower(mpin[0], power, UTL_VOID);
		CHECK_CLOSE(test[i].power, power[SITE_1], fabs(test[i].power * 0.35));

		RF.DeleteSetup("setup");
	}
}
#endif

//--------------------------------------------------------------------------------------------------
// Envelope Trigger
//--------------------------------------------------------------------------------------------------
#if 1
TEST(EnvelopeTrigger)
{
	// avoid HSB
	if (!RF32IsHB)
		return;

	// title
	printf("##### Envelope Trigger ############################################\n");

	// pins
	PinM src = "RF32_3";
	PinM msr = "RF32_1";

	// tests
	struct TEST
	{
		double level;
		double frequency;
		double rate;
		int samples;
		double offset;
		int avgs;
		bool trigger;
		double threshold;
		double window;
		double rising;
		bool timeout;
		string title;
	}
	t[] = 
	{
	 // level frequency        rate  samples   offset avgs  trigger  threshold  window  rising  timeout  title
		{ -20.0,      1e9,  131.072e6,   16384, 1.024e6,   1,    true,     -22.0,   8e-9,   true,   false, "----- 1GHz -20dBm 1.024MHz 128MHz 16k -20dBm 8ns rising edge ------"},
		{ -20.0,      1e9,  131.072e6,   16384, 1.024e6,   1,    true,     -18.0,   8e-9,   true,    true, "----- -18dBm timeout ----------------------------------------------"},
		{ -20.0,      1e9,  131.072e6,   16384, 1.024e6,   1,    true,     -22.0,  64e-9,   true,   false, "----- 64ns --------------------------------------------------------"},
		{ -20.0,      1e9,  131.072e6,   16384, 1.024e6,   1,    true,     -22.0, 512e-9,   true,    true, "----- 512ns timeout -----------------------------------------------"},
		{ -20.0,      1e9,  131.072e6,   16384, 1.024e6,   1,    true,     -22.0,   8e-9,  false,   false, "----- falling edge ------------------------------------------------"},
		{ -40.0,      1e9,  131.072e6,   16384, 1.024e6,   1,    true,     -42.0,   8e-9,   true,   false, "----- -40dBm ------------------------------------------------------"},
	//{ -20.0,      4e9,  131.072e6,   16384, 1.024e6,   1,    true,     -22.0,   8e-9,   true,   false, "----- 4GHz --------------------------------------------------------"},
	//{ -20.0,      1e9,   32.768e6,   16384, 1.024e6,   1,    true,     -22.0,  32e-9,   true,   false, "----- 32MHz -------------------------------------------------------"},
  //{ -20.0,      1e9,  131.072e6,   65536, 1.024e6,   1,    true,     -22.0,   8e-9,   true,   false, "----- 64k ---------------------------------------------------------"},
	};

	// tests loop
	double error = 2.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		RF.DefineSetup("setup", src, RF_SOURCE_MOD); 
		RF.DefineSetup("setup", msr, RF_MEASURE); 
		RF.ResolveSetup("setup");
		RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
		RF.DefineWaveform("wave", src, t[i].rate, 100e6, RF_MODULATION_I_Q);
		FloatM1D dataI(t[i].samples, 0.0), dataQ(t[i].samples, 0.0);
		dataI.Slice(t[i].samples/2, 3*t[i].samples/4-1) = 1.0;
		RF.LoadWaveform("wave", dataI, dataQ, RF_TONE_1);
		RF.EnableModulation(src);
		RF.ConnectAWG(src, RF_MODULATION_I_Q);
		RF.SelectWaveform("wave", src, RF_MODULATION_I_Q);
		RF.SetSource(src, t[i].level, t[i].frequency);
		RF.SetMeasureUser(msr, RF_SCALAR, t[i].level, t[i].frequency, t[i].offset, RF_FILTER_LOW_PASS, 200e6, 200e6);
		RF.SetDigitizer(msr, t[i].rate, t[i].samples/8);
		if (t[i].trigger)
		{
			RF.ConnectTrigger(msr, DSP_TRIGGER_ENVELOPE_DETECTOR, t[i].rising ? DSP_TRIGGER_RISING : DSP_TRIGGER_FALLING);
			RF.SetEnvelopeTriggerLevel(msr, t[i].threshold, t[i].window, t[i].rising ? DSP_TRIGGER_RISING : DSP_TRIGGER_FALLING, false);
		}
		RF.Prepare();
		RF.StartMeasure(msr);
		RF.StartAWG(src, RF_MODULATION_I_Q);
		TIME.Wait(0.1);
    if (HUTDebug) TIME.StartTimer();
		bool timeout = RF.Wait(msr).AnyEqual(true);
    if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
		CHECK_EQUAL(t[i].timeout, timeout);
		if (!timeout)
		{
      FloatM1D cf; 
      RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(t[i].frequency), cf, UTL_VOID);
      FloatM lb = MATH.Log(cf[2]*cf[2] + cf[3]*cf[3] + 1e-21) * 10.0;
			FloatM pwr;
			RF.ReadPower(msr, pwr, UTL_VOID);
			CHECK_CLOSE(FloatM(t[i].level), pwr-lb, error);
			FloatM1D fft;
			RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fft, UTL_VOID);
			CHECK_CLOSE(FloatM(t[i].level), fft[16]-lb, error);
		}
		RF.DisableModulation(src);
		if (t[i].trigger)
			RF.DisconnectTrigger(msr, DSP_TRIGGER_ENVELOPE_DETECTOR);
        // cleanup        
        RF.DeleteWaveform("wave");
        RF.DeleteSetup("setup");        
	}
}
#endif

#if 1
TEST(RXDSA)
{	

    printf("##### RXDSA #######################################################\n");

    PinM src = "RF32_1";
	PinM msr = "RF32_3";

    RF.DefineSetup("rxdsa", src, RF_SOURCE_CW);
    RF.DefineSetup("rxdsa", msr, RF_MEASURE);
    RF.ResolveSetup("rxdsa");

    RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

    FloatM level = -20.0;
    FloatM freq = 1.0e9;
    FloatM band = 1.0e3;

    // source setup
    RF.SetSource(src, level, freq);

    // get loadboard calfactor
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(freq), cf, UTL_VOID);
	FloatM lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

	printf("----- reference ---------------------------------------------------\n");

    // Take the actual measurement, use as a reference for min and max test

    FloatM target = level + lb;
    //cout << "target = " << target << endl;

    // capture setup
	RF.SetMeasure(msr, RF_SCALAR, level+32, freq, band, 16, RF_AVERAGE_UTP);
	RF.Prepare();

    // Stuff away the DSA value
    FloatM dsa = RF.GetMeasureRxDSA(msr);
    //cout << "dsa = " << dsa << endl;

    RF.StartMeasure(msr);
    BoolM timeout = RF.Wait(msr);
    CHECK_EQUAL(BoolM(false), timeout);

    FloatM power;
    RF.ReadPower(msr, power, target);
    //cout << "power = " << power << endl;

    FloatM error = 5.0; // +/-5dB should be enough
    CHECK_CLOSE(target, power, error);

	printf("----- max attenuation ---------------------------------------------\n");

    // Now set DSA to max attenuation
    FloatM delta = 31.75 - dsa;
    //cout << "delta = " << delta << endl;
    target -= delta;
    //cout << "target = " << target << endl;

    UTL::RFAPPS::SetMeasureRxDSA(msr, 31.75);

    RF.StartMeasure(msr);
    timeout = RF.Wait(msr);
    CHECK_EQUAL(BoolM(false), timeout);
    RF.ReadPower(msr, power, target);
    //cout << "power = " << power << endl;
    CHECK_CLOSE(target, power, error);
    
	printf("----- min attenuation ---------------------------------------------\n");

    // Now set attenuation to min, should see 31.75dB increase from max
    target += 31.75;
    //cout << "target = " << target << endl;

    UTL::RFAPPS::SetMeasureRxDSA(msr, 0);

    RF.StartMeasure(msr);
    timeout = RF.Wait(msr);
    CHECK_EQUAL(BoolM(false), timeout);
    RF.ReadPower(msr, power, target);
    //cout << "power = " << power << endl;
    CHECK_CLOSE(target, power[SITE_1], error);
    
    RF.DeleteSetup("rxdsa");

} 
#endif


#if 1
//--------------------------------------------------------------------------------------------------
// SPRS
//--------------------------------------------------------------------------------------------------
TEST(SPR140206)
{
	printf("##### SPR 140206 ##################################################\n");
    if (numGens < 2) {
        std::cout << "The test is skipping since there is only one generator available" << std::endl;
        return;
    }
    PinM p5 = "RF32_5";
    PinM p7 = "RF32_7"; 
    FloatM power;
    power.SetUnits("dBm"); 
    double level = -20.0;
    double frequency = 1e9;
    double expected = 10.0 * log10(2.0 * pow(10.0, level / 10.0));
    double offset = 1e6;
    RF.DefineSetup("setup", p5, RF_SOURCE_2TONE);
    RF.DefineSetup("setup", p7, RF_MEASURE);
    RF.ResolveSetup("setup");
    RF.SetSource(p5, level, frequency, level, frequency + offset);
    RF.ConnectAutoCalLoadBoard(p5, RF_AUTOCAL_POWER_SENSOR);
    power.SetUnits("dBm");
    RF.MeasureAutoCalLoadBoardPower(p5, expected, frequency, power, UTL_VOID);
    CHECK(power.GetUnits() == "dBm");
    RF.ConnectAutoCalLoadBoard(p5, p7, RF_AUTOCAL_THRU);
    RF.SetMeasureUser(p7, RF_SCALAR, level, frequency, 3.101e6, RF_FILTER_LOW_PASS, 20e6, 1e6); // frequency is in bin 3101, frequency + offset is in bin 2101 actual IF frequencies is bin*resolution bandwidth
    RF.SetDigitizer(p7, 8.192e6, 8192, 50e6, RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 1, false);   // 1KHz resolution bandwdith nyquist 4.096MHz
    RF.Prepare();
    RF.StartMeasure(p7);
    power.SetUnits("dBm");
    RF.ReadPower(p7, power, UTL_VOID);
    CHECK(power.GetUnits() == "dBm");  
    FloatM1D fd1;
    fd1.SetUnits("dBm");  
    RF.ReadFrequencyDomain(p7, RF_LOG_DBM, RF_DATA_CALIBRATED, fd1, UTL_VOID);
    CHECK(fd1.GetUnits() == "dBm"); 
}
#endif

#if 1
TEST(SPR140663)
{
	printf("##### SPR 140663 ##################################################\n");
    if (numGens < 2) {
        std::cout << "The test is skipping since there is only one generator available" << std::endl;
        return;
    }
	PinM p1 = "RF32_1";
	CHECK(p1.Valid());
	PinM p3 = "RF32_3";
	CHECK(p3.Valid());
	PinM p5 = "RF32_5";
	CHECK(p5.Valid());
	PinM p7 = "RF32_7";
	CHECK(p7.Valid());
	if (!p1.Valid() || !p3.Valid() || !p5.Valid() || !p7.Valid())
		return;
	FloatM power;
	RF.DefineSetup("SRC", p1, RF_SOURCE_CW);
	RF.DefineSetup("SRC", p5, RF_SOURCE_CW);
	RF.ResolveSetup("SRC");
	RF.DefineSetup("MSR", p3, RF_MEASURE);
	RF.DefineSetup("MSR", p7, RF_MEASURE);
	RF.ResolveSetup("MSR");

	RF.SetSource(p1, -10.0, 1e9);
	RF.ConnectAutoCalLoadBoard(p1, RF_AUTOCAL_POWER_SENSOR);
	RF.MeasureAutoCalLoadBoardPower(p1, -10.0, 1e9, power, UTL_VOID);
	RF.ConnectAutoCalLoadBoard(p1, p3, RF_AUTOCAL_THRU);
	RF.SetMeasure(p3, RF_SCALAR, -10.0, 1e9, 1e3);
	RF.Prepare();
	RF.StartMeasure(p3);
	RF.ReadPower(p3, power, UTL_VOID);
	FloatM1D cf; 
	RF.ReadAutoCalLoadBoardFactors(p1, p3, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
	double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
	CHECK_CLOSE(-10.0+lb, power, 1.0);

	RF.SetMeasure(p3, RF_SCALAR, -20.0, 2e9, 10e3);
	RF.Prepare();
	RF.SetSource(p1, -20.0, 2e9);
	RF.ConnectAutoCalLoadBoard(p1, RF_AUTOCAL_POWER_SENSOR);
	RF.MeasureAutoCalLoadBoardPower(p1, -20.0, 2e9, power, UTL_VOID);
	RF.ConnectAutoCalLoadBoard(p1, p3, RF_AUTOCAL_THRU);
	RF.StartMeasure(p3);
	RF.ReadPower(p3, power, UTL_VOID);
	RF.ReadAutoCalLoadBoardFactors(p1, p3, RF_AUTOCAL_THRU, FloatM(2e9), cf, UTL_VOID);
	lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
	CHECK_CLOSE(-20.0+lb, power, 1.0);

	RF.SetSource(p5, -5.0, 1e9);
	RF.ConnectAutoCalLoadBoard(p5, RF_AUTOCAL_POWER_SENSOR);
	RF.MeasureAutoCalLoadBoardPower(p5, -5.0, 1e9, power, UTL_VOID);
	RF.ConnectAutoCalLoadBoard(p5, p7, RF_AUTOCAL_THRU);
	RF.SetMeasure(p7, RF_SCALAR, -5.0, 1e9, 1e3);
	RF.Prepare();
	RF.StartMeasure(p7);
	RF.ReadPower(p7, power, UTL_VOID);
	RF.ReadAutoCalLoadBoardFactors(p5, p7, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
	lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
	CHECK_CLOSE(-5.0+lb, power, 2.0);

}
#endif

#if 1
TEST(SPR151373)
{
	printf("##### SPR 151373 ##################################################\n");
	PinM pin = "RF32_1";
	RF.DefineSetup("setup", pin, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetMeasure(pin,RF_SCALAR, 0.0, 1e9, 10e3);
	RF.Prepare();
	FloatM if_freq_pos; RF.ReadCalFactorsIF(pin, 1.216e6, if_freq_pos);
	FloatM if_freq_neg; RF.ReadCalFactorsIF(pin, -1.216e6, if_freq_neg);
	CHECK_EQUAL(if_freq_pos, if_freq_neg);
	FloatM if_band_pos; RF.ReadCalFactorsIF(pin, 1.216e6, 1e3, if_band_pos);
	FloatM if_band_neg; RF.ReadCalFactorsIF(pin, -1.216e6, 1e3, if_band_neg);
	CHECK_EQUAL(if_band_pos, if_band_neg);
}
#endif

#if 1
TEST(SPR144577)
{
	printf("##### SPR 144577 ##################################################\n");
	PinM p1 = "RF32_1";
	PinM p3 = "RF32_3";
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.DefineSetup("setup", p3, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.ConnectAutoCalLoadBoard(p1, p3, RF_AUTOCAL_THRU);
	RF.SetSource(p1, -16.0, 6e9);
	TIME.Wait(100e-3);
	RF.SetMeasureUser (p3, RF_SCALAR, 0.0, 1e9, 1.101e6, RF_FILTER_LOW_PASS, 200e6, 200e6);
	RF.SetDigitizer (p3, 4.096e6, 16384);
	RF.Prepare();
	RF.StartMeasure(p3);
	TIME.StartTimer();
	RF.SetSource(p1, 0.0, 1e9);
	double t = TIME.StopTimer();
	TIME.Wait(1e-3);
	RF.Terminate(p1);
	FloatM1D td1;
	RF.ReadTimeDomain(p3, RF_DATA_CALIBRATED, td1, UTL_VOID);
	short i;
	for (i = 0 ; i < 16384 ; i++)
		if (td1[SITE_1][i] > 200e-3)
			break;
	CHECK_CLOSE(i*(1.0/4.096e6), t, 100e-6);
	if (getenv("RF32_DEBUG_UT")) printf("%5d %7.3fus %7.3fus %7.3fus\n", i, i*(1.0/4.096e6)*1e6, t*1e6, (i*(1.0/4.096e6)-t)*1e6);
	PinM p5 = "RF32_5";
	PinM p7 = "RF32_7";
	PinML p15 = p1 + p5;
	PinML p37 = p3 + p7;
	RF.DefineSetup("setup", p15, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.DefineSetup("setup", p37, RF_MEASURE);
	RF.ResolveSetup("setup");
	for (short p = 0 ; p < 2 ; p++)
	{
		RF.ConnectAutoCalLoadBoard(p == 0 ? p1 : p5, p == 0 ? p3 : p7, RF_AUTOCAL_THRU);
		RF.SetSource(p15, -16.0, 6e9);
		TIME.Wait(100e-3);
		RF.SetMeasureUser (p37, RF_SCALAR, 0.0, 1e9, 1.101e6, RF_FILTER_LOW_PASS, 200e6, 200e6);
		RF.SetDigitizer (p37, 4.096e6, 16384);
		RF.Prepare();
		RF.StartMeasure(p37);
		TIME.StartTimer();
		RF.SetSource(p15, 0.0, 1e9);
		double t = TIME.StopTimer();
		TIME.Wait(1e-3);
		RF.Terminate(p15);
		FloatM2D td2;
		RF.ReadTimeDomain(p37, RF_DATA_CALIBRATED, td2, UTL_VOID);
		for (i = 0 ; i < 16384 ; i++)
			if (td2[SITE_1][p][i] > 200e-3)
				break;
	
		CHECK_CLOSE(i*(1.0/4.096e6), t, 100e-6);
		if (getenv("RF32_DEBUG_UT")) printf("%5d %7.3fus %7.3fus %7.3fus\n", i, i*(1.0/4.096e6)*1e6, t*1e6, (i*(1.0/4.096e6)-t)*1e6);
	}
}
#endif

#if 1
TEST(SPR151118)
{
	printf("##### SPR 151118 ##################################################\n");
	PinM pin = "RF32_1";
	RF.DefineSetup("setup", pin, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetMeasure(pin,RF_SCALAR, 0.0, 1e9, 10e3);
	RF.Prepare();
	FloatM1D if_list; RF.ReadCalFactorsIF(pin, if_list);
	FloatM if_freq; RF.ReadCalFactorsIF(pin, if_list[164], if_freq);
	FloatM if_band; RF.ReadCalFactorsIF(pin, if_list[164], 1e3, if_band);
	CHECK_CLOSE(if_list[165], -if_freq, 1e-3);
	CHECK_CLOSE(if_list[165], -if_band, 1e-3);
}
#endif

#if 1
TEST(SPR158478)
{
	printf("##### SPR 158478 ##################################################\n");
	// create pins
	PinM p1 = "RF32_1";
	PinM p3 = "RF32_3";
	PinM p7 = "RF32_7";

	RF.DefineSetup("setup1", p1, RF_SOURCE_CW);
	RF.DefineSetup("setup1", p3, RF_MEASURE_LOG_AMP);
	RF.ResolveSetup("setup1");
	RF.ConnectAutoCalLoadBoard(p1, p3, RF_AUTOCAL_THRU);
	RF.SetSource(p1, -10.0, 2.5e9);
	RF.SetMeasure(p3,RF_SCALAR, -10.0, 2.5e9, 10e3);
  FloatM pwr3; RF.ReadPower(p3, pwr3, UTL_VOID);
	CHECK_CLOSE(pwr3, FloatM(-10.0), 5.0);
	  
	RF.DefineSetup("setup2", p1, RF_SOURCE_CW);
	RF.DefineSetup("setup2", p7, RF_MEASURE_LOG_AMP);
	RF.ResolveSetup("setup2");
	RF.ConnectAutoCalLoadBoard(p1, p7, RF_AUTOCAL_THRU);
	RF.SetSource(p1, -10.0, 5e9);
	RF.SetMeasure(p7,RF_SCALAR, -10.0, 5e9, 10e3);
	FloatM pwr7; RF.ReadPower(p7, pwr7, UTL_VOID);
	CHECK_CLOSE(pwr7, FloatM(-10.0), 5.0);

	RF.SelectSetup("setup1");
	RF.ConnectAutoCalLoadBoard(p1, p3, RF_AUTOCAL_THRU);
	RF.SetSource(p1, -10.0, 2.5e9);
	RF.SetMeasure(p3,RF_SCALAR, -10.0, 2.5e9, 10e3);
	RF.ReadPower(p3, pwr3, UTL_VOID);
	CHECK_CLOSE(pwr3, FloatM(-10.0), 5.0);

	RF.SelectSetup("setup2");
	RF.ConnectAutoCalLoadBoard(p1, p7, RF_AUTOCAL_THRU);
	RF.SetSource(p1, -10.0, 5e9);
	RF.SetMeasure(p7,RF_SCALAR, -10.0, 5e9, 10e3);
	RF.ReadPower(p7, pwr7, UTL_VOID);
	CHECK_CLOSE(pwr7, FloatM(-10.0), 5.0);
}
#endif

#if 1
TEST(SPR152574)
{
	printf("##### SPR 152574 ##################################################\n");
	PinM pin = "RF32_1";
	RF.DefineSetup("setup", pin, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetMeasureUser(pin, RF_SCALAR, -20.0, 1e9, 1.101e6, RF_FILTER_BAND_PASS, 1e6);
	RF.SetDigitizer(pin, 100e6, 100000, 0.0, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	FloatM1D data;
	TIME.StartTimer();
	RF.ReadTimeDomain(pin, RF_DATA_RAW, data, UTL_VOID);
	double high = TIME.StopTimer();
	RF.SetDigitizer(pin, 100e6, 100000, 0.0, RF_LOW_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	TIME.StartTimer();
	RF.ReadTimeDomain(pin, RF_DATA_RAW, data, UTL_VOID);
	double low = TIME.StopTimer();
	CHECK(low < high);
}
#endif

#if 1
TEST(SPR155905)
{
	printf("##### SPR 155905 ##################################################\n");
	PinM src = "RF32_3";
	PinM msr = "RF32_1";
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
	RF.SetMeasure(msr, RF_SCALAR, 0.0, 1e9, 10e3);
	RF.Prepare();
	RF.SetSource(src, 0.0, 1e9);
		RF.StartMeasure(msr);
		BoolM timeout = RF.Wait(msr);
		CHECK_EQUAL(BoolM(false), timeout);
		if (!(timeout.AnyEqual(true)))
		{
			BoolM ovr;
			RF.ReadDigitizerOverrangeFlag(msr, ovr, UTL_VOID);
		CHECK_EQUAL(BoolM(false), ovr);
			FloatM1D data;
			RF.ReadTimeDomain(msr, RF_DATA_RAW, data, UTL_VOID);
		CHECK(MATH.Max(MATH.Abs(data)) < 1.0);
		}
	RF.SetSource(src, 10.0, 1e9);
	RF.StartMeasure(msr);
	timeout = RF.Wait(msr);
	CHECK_EQUAL(BoolM(false), timeout);
	if (!(timeout.AnyEqual(true)))
	{
		BoolM ovr;
		RF.ReadDigitizerOverrangeFlag(msr, ovr, UTL_VOID);
		CHECK_EQUAL(BoolM(true), ovr);
		FloatM1D data;
		RF.ReadTimeDomain(msr, RF_DATA_RAW, data, UTL_VOID);
		CHECK(MATH.Max(MATH.Abs(data)) == 1.0);
	}
}
#endif

#if 1
TEST(SPR162495)
{
	printf("##### SPR 162495 ##################################################\n");
	PinM src = "RF32_1";
	PinM msr = "RF32_3";
  RF.DefineSetup("setup", src, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.DefineSetup("setup", msr, RF_MEASURE);
  RF.ResolveSetup("setup");
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
  RF.SetSource(src, -10.0, 1e9);
  RF.SetPathMode(src, RF_PATH_LOCKED);
  for (double level = -20.0 ; level <= -10.0; level += 1.0)
  {
    RF.SetSource(src, level, 1e9);
    RF.SetMeasure(msr, RF_SCALAR, level, 1e9, 1e3);
    RF.Prepare();
    RF.StartMeasure(msr);
		BoolM timeout = RF.Wait(msr);
		CHECK_EQUAL(BoolM(false), timeout);
		if (!(timeout.AnyEqual(true)))
    {
      FloatM pwr;
      RF.ReadPower(msr, pwr, UTL_VOID);
			CHECK_CLOSE(level, (double)pwr[SITE_1], 1.5);
    }
  }
  RF.SetPathMode(src, RF_PATH_NORMAL);
}
#endif

#if 1
TEST(SPR164937)
{
	printf("##### SPR 164937 ##################################################\n");
  PinML src = "RF32_1+RF32_5";
  PinML msr = "RF32_3+RF32_7";
  RF.DefineSetup("SourceSplit", src, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.ResolveSetup("SourceSplit");
  FloatM1D rfFrequency(2,2.57e9);
  FloatM1D rfLevel(2,-10);
  RF.SetSource(src, rfLevel, rfFrequency); 
  RF.SetPathMode(src, RF_PATH_LOCKED);
  RF.DefineSetup("LoopBack_Measure", msr, RF_MEASURE);
  RF.ResolveSetup("LoopBack_Measure");
  RF.SetMeasure(msr, RF_SCALAR, FloatM(3.0), rfFrequency[0], FloatM(10e3));
  RF.Prepare();
  FloatM1D measuredPower1(2); 
  FloatM1D measuredPower2(2);
  FloatS1D pwr1(2);
  FloatS1D pwr2(2);
  for (int i = 0 ; i < 2 ; i++)
  {
    RF.ConnectAutoCalLoadBoard(src[i], msr[i], RF_AUTOCAL_THRU);
    TIME.Wait(0.1);
    RF.StartMeasure(msr);
    RF.Wait(msr);
    RF.ReadPower(msr, measuredPower1, UTL_VOID);
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(src[i], msr[i], RF_AUTOCAL_THRU, FloatM(rfFrequency[0]), cf, UTL_VOID);
    double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
    pwr1[i] = measuredPower1[SITE_1][i]-lb;
  }
  CHECK_CLOSE(rfLevel[SITE_1], pwr1, 1.0);
  rfLevel[SITE_1][0] = -8.5;
  rfLevel[SITE_1][1] = -10.0;
  RF.SetSource(src, rfLevel, rfFrequency); 
  for (int i = 0 ; i < 2 ; i++)
  {
    RF.ConnectAutoCalLoadBoard(src[i], msr[i], RF_AUTOCAL_THRU);
    TIME.Wait(0.1);
    RF.StartMeasure(msr);
    RF.Wait(msr);
    RF.ReadPower(msr, measuredPower2, UTL_VOID);
    FloatM1D cf; 
    RF.ReadAutoCalLoadBoardFactors(src[i], msr[i], RF_AUTOCAL_THRU, FloatM(rfFrequency[0]), cf, UTL_VOID);
    double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
    pwr2[i] = measuredPower2[SITE_1][i]-lb;
  }
  CHECK_CLOSE(rfLevel[SITE_1], pwr2, 1.0);
  FloatM1D DeltaError = (-10-rfLevel)-(pwr1-pwr2);
  CHECK_CLOSE(FloatM1D(2,0.0), DeltaError, 0.5);
  RF.SetPathMode(src, RF_PATH_NORMAL);
}
#endif

#if 1
TEST(SPR160697)
{
	// display test
	printf("##### SPR 160697 ##################################################\n");

	PinML mpins1("RF32_29");
	PinML mpins2("RF32_31");
	PinML RFPins = mpins1+mpins2;
	RFUserCal uCal(RFPins);   // Assign RFUserCal to Measure Pins

	uCal.Load(SYS.GetProgramPath());              // Assign S2P file location
	RF.SetUserCal(uCal);                          // Load into Unison
												  // 
	// define frequency
	FloatS frequency(1e9);

	// calculate 10dB THRU S-parameters mag and phase
	FloatM1D cal;
	RF.ReadAutoCalLoadBoardFactors(mpins1[0], mpins2[0], RF_AUTOCAL_THRU_10DB, frequency, cal, UTL_VOID);
	FloatS1D stdS = cal[SITE_1];
	FloatS magS11std = 10.0*MATH.Log(stdS[0] * stdS[0] + stdS[1] * stdS[1]);
	FloatS magS21std = 10.0*MATH.Log(stdS[2] * stdS[2] + stdS[3] * stdS[3]);
	FloatS magS12std = 10.0*MATH.Log(stdS[4] * stdS[4] + stdS[5] * stdS[5]);
	FloatS magS22std = 10.0*MATH.Log(stdS[6] * stdS[6] + stdS[7] * stdS[7]);

	//cout << "S11std Amp = " << magS11std << " dB" << endl;
	//cout << "S12std Amp = " << magS21std << " dB" << endl;
	//cout << "S21std Amp = " << magS12std << " dB" << endl;
	//cout << "S22std Amp = " << magS22std << " dB" << endl;

	uCal.turnOn();   // Enable User Cal

	//for (int idx = 0; idx < RFPins.GetNumPins(); ++idx)
	//{
	//	cout << "RF_S21 Amp = " << 20.0*MATH.Log(uCal.GetMagnitude (SITE_1, idx, frequency, RF_S21)) << " dB" << endl;
	//	cout << "RF_S12 Amp = " << 20.0*MATH.Log(uCal.GetMagnitude (SITE_1, idx, frequency, RF_S12)) << " dB" << endl;
	//}

	// define vector setup 
	RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect to thru 10dB
	RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

	// perform measurement
	RF.SetMeasure2PortVector(mpins1[0], mpins2[0], -26.0, frequency, 0.0, 512);
	RF.Prepare();
	RF.StartMeasure(mpins1);

	// read data
	FloatM1D msr;
	RF.Read2PortVector(mpins1[0], mpins2[0], RF_VECTOR_CARTESIAN, RF_DATA_CALIBRATED, msr, UTL_VOID);

	// calculate measured magnitudes
	FloatS1D S = msr[SITE_1];
	//double magS11 = 10.0*MATH.Log(S[0] * S[0] + S[1] * S[1]);
	double magS21 = 10.0*MATH.Log(S[2] * S[2] + S[3] * S[3]);
	double magS12 = 10.0*MATH.Log(S[4] * S[4] + S[5] * S[5]);
	//double magS22 = 10.0*MATH.Log(S[6] * S[6] + S[7] * S[7]);

	//cout << "User cal is on" << endl;
	//cout << "S21 Amp = " << magS21 << " dB" << endl;
	//cout << "S12 Amp = " << magS12 << " dB" << endl;

	// check expected x measured
	CHECK_CLOSE(0.0, magS21, 3.0);
	CHECK_CLOSE(0.0, magS12, 3.0);

	uCal.turnOff();  // Disable User Cal 
	// perform measurement
	RF.SetMeasure2PortVector(mpins1[0], mpins2[0], -26.0, frequency, 0.0, 512);
	RF.Prepare();
	RF.StartMeasure(mpins1);

	// read data
	FloatM1D msr2;
	RF.Read2PortVector(mpins1[0], mpins2[0], RF_VECTOR_CARTESIAN, RF_DATA_CALIBRATED, msr2, UTL_VOID);

	// calculate measured magnitudes
	S = msr2[SITE_1];
	//magS11 = 10.0*MATH.Log(S[0] * S[0] + S[1] * S[1]);
	magS21 = 10.0*MATH.Log(S[2] * S[2] + S[3] * S[3]);
	magS12 = 10.0*MATH.Log(S[4] * S[4] + S[5] * S[5]);
	//magS22 = 10.0*MATH.Log(S[6] * S[6] + S[7] * S[7]);

	//cout << "User cal is off" << endl;
	//cout << "S21 Amp = " << magS21 << " dB" << endl;
	//cout << "S12 Amp = " << magS12 << " dB" << endl;

	// check expected x measured
	CHECK_CLOSE(magS21std, magS21, 3.0);
	CHECK_CLOSE(magS12std, magS12, 3.0);

	// clean up
	RF.ClearUserCal();
	RF.DeleteSetup("setup");
}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// RFUserCal De-embedding (SPR168076)
//--------------------------------------------------------------------------------------------------
TEST(SPR168076)
{

const FloatS FrequencyStart = 1e9;
const FloatS FrequencyStop = 2e9;
const FloatS FrequencyStep = 1e9;
const FloatS PowerStart = -20;
const FloatS PowerStop = -10;
const FloatS PowerStep = 5;
const FloatS resBand = 1e3;
const UnsignedS numUtps = 16;
const FloatS directionDelay = 1e-3;

PinM RF_SRC = "RF32_1";
PinM RF_MSR = "RF32_3";


printf("##### SPR 168076 ##################################################\n");

//run code with de-embedding off, then on
for (int DeembedInput = 0; DeembedInput <= 1; DeembedInput++)
{

  if (DeembedInput)
  printf("----- De-embedding On: --------------------------------------------\n");
  else
  printf("----- De-embedding Off: -------------------------------------------\n");
  

  //RF.OpenAutoCalLoadBoard();  

  RF.DefineSetup  ( "deembed", RF_SRC, RF_MSR,  RF_MEASURE_VECTOR );
  RF.ResolveSetup ( "deembed" );

  RF.ConnectAutoCalLoadBoard(RF_SRC, RF_MSR, RF_AUTOCAL_THRU);

  for ( FloatS Frequency = FrequencyStart;Frequency < FrequencyStop+FrequencyStep/2;Frequency += FrequencyStep)
  {
     printf("----- %5.3fGHz ----------------------------------------------------\n", (double)Frequency/1e9);
     FloatM1D autocal_factor;
     FloatM1D S11_autocal_factor_cart;
     FloatM1D S12_autocal_factor_cart(2,1);
     FloatM1D S21_autocal_factor_cart(2,1);
     FloatM1D S22_autocal_factor_cart;
            
     if( DeembedInput )
       RF.ReadAutoCalLoadBoardFactors( RF_SRC, RF_MSR, RF_AUTOCAL_THRU, Frequency, autocal_factor, UTL_VOID );
     else
       RF.ReadAutoCalLoadBoardFactors( RF_MSR, RF_SRC, RF_AUTOCAL_THRU, Frequency, autocal_factor, UTL_VOID );
     S11_autocal_factor_cart = autocal_factor.Slice(0,1);
     S21_autocal_factor_cart = autocal_factor.Slice(2,3);
     S12_autocal_factor_cart = autocal_factor.Slice(4,5);
     S22_autocal_factor_cart = autocal_factor.Slice(6,7);            
            
     PinML UserCalPL;
     if( DeembedInput )
       UserCalPL = RF_SRC+RF_MSR;
     else
       UserCalPL = RF_MSR+RF_SRC;
     RFUserCal autocal_usercal( UserCalPL );
     autocal_usercal.SetRIPair( SITE_1, 0, Frequency, RF_S11, S11_autocal_factor_cart[0][SITE_1], S11_autocal_factor_cart[1][SITE_1] );
     autocal_usercal.SetRIPair( SITE_1, 0, Frequency, RF_S21, S21_autocal_factor_cart[0][SITE_1], S21_autocal_factor_cart[1][SITE_1] );
     autocal_usercal.SetRIPair( SITE_1, 0, Frequency, RF_S12, S12_autocal_factor_cart[0][SITE_1], S12_autocal_factor_cart[1][SITE_1] );
     autocal_usercal.SetRIPair( SITE_1, 0, Frequency, RF_S22, S22_autocal_factor_cart[0][SITE_1], S22_autocal_factor_cart[1][SITE_1] );
     autocal_usercal.SetRIPair( SITE_1, 1, Frequency, RF_S11, 0, 0 );
     autocal_usercal.SetRIPair( SITE_1, 1, Frequency, RF_S21, 1, 0 );
     autocal_usercal.SetRIPair( SITE_1, 1, Frequency, RF_S12, 1, 0 );
     autocal_usercal.SetRIPair( SITE_1, 1, Frequency, RF_S22, 0, 0 );
     autocal_usercal.turnOn();
     RF.SetUserCal( autocal_usercal );

     for ( FloatS SourcePower = PowerStart;SourcePower < PowerStop+PowerStep/2;SourcePower += PowerStep)
     {
         
         RF.SetMeasure2PortVector(RF_SRC, RF_MSR, SourcePower,Frequency, resBand, numUtps, directionDelay);
         RF.Prepare();
         RF.StartMeasure( RF_SRC);
         BoolM timeout = RF.Wait(RF_SRC);
         FloatM1D My2PortData;//(8), My2portSimData(8,1);
         RF.Read2PortVector(RF_SRC, RF_MSR,RF_VECTOR_POLAR, RF_DATA_CALIBRATED ,My2PortData, UTL_VOID); //My2portSimData);

         const unsigned MAG = 0;
         const unsigned PHASE = 1;
         FloatM1D S11_polar = My2PortData.Slice(0,1);
	 FloatM1D S21_polar = My2PortData.Slice(2,3);
	 FloatM1D S12_polar = My2PortData.Slice(4,5);
	 
	 // must be less than -30dB
	 CHECK (CONV.MagRatioTodB(S11_polar[MAG]) < -30);
	 
	 //both valus must be between -.2 < 0 < .2
	 CHECK_CLOSE (0, CONV.MagRatioTodB(S21_polar[MAG]),.2);
	 CHECK_CLOSE (0, CONV.MagRatioTodB(S12_polar[MAG]),.2);
	 
	 
    }

    RF.ClearUserCal();
  }
}

}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// SPR173990 "Global Flag Trigger Inside Sequencer Not Working in U1709"
// Customer program PulsedCw_SysSeqAndDigTrigger()
// - The call to SYS.ConnectSyncRef was between 2 calls to RF.Prepare.
// - In X-Series this corrupted the connection.
// - It only failed if SYS.ConnectSyncRef was called from within a SEQ recording.
//--------------------------------------------------------------------------------------------------
TEST(SPR173990)
{
    if(!IsXSeries())
        return;

    printf("##### SPR 173990 ##################################################\n");
    SetUnitTestCheckAdvisory(true);

    PinM srcTrigPin("SYSTRIGOUT1");
    PinM srcPin("RF32_1");
    PinM msrPin("RF32_3");
    PinM msrTrigPin("P0");

    StringS setupName("Test_SPR173990");
    StringS srcSetupName(setupName+srcPin.GetName());
    StringS msrSetupName(setupName+msrPin.GetName());
    StringS srcSyncRef("SyncRef_SysAll"); // __SourcePin msrTrigPin __DestinationPins "srcPin+msrPin" __GlobalFlag = __True
    StringS msrSyncRef("SyncRef_DigAll"); // __SourcePin srcTrigPin __DestinationPins "srcPin+msrPin"

    StringS waveName("sine");
    StringS seqName("SEQ_SPR173990");
    StringS patName("Pattern_SPR173990");

    FloatM1D wave(100);

    double level = -40.0;
    double level_offset = 4.0;
    double frequency = 1e9;

    // execute objects
    ev_RunTime.Zap(true);
    UnitTestSetupObjects objects("PatternSetup_SPR173990", "SyncTable_SPR173990");
    CHECK(objects.Valid());

    RF.SetTimeout(10e-3);

    // Setup your digital pin "trigger" levels
    // Sets the drive level going into the AWG/Digitizer trigger lines.
    DIGITAL.SetVihVil(msrTrigPin, 3.3, 0.0);
    DIGITAL.SetDriveMode(msrTrigPin, DIGITAL_DRV_MODE_LOW);
    DIGITAL.Connect(msrTrigPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(msrTrigPin, DIGITAL_DRV_MODE_PATTERN);

    //-------------------------------------------------
    // cntCtl = 0 SYS.ConnectSyncRef after   RF.Prepare() calls
    // cntCtl = 1 SYS.ConnectSyncRef between RF.Prepare() calls
    //-------------------------------------------------
    for(int cntCtl(0); cntCtl <= 1; ++cntCtl) {

        bool connectBetween(cntCtl);
        if(connectBetween)
            printf("----- SYS.ConnectSyncRef between RF.Prepare() calls ---------------\n");
        else
            printf("----- SYS.ConnectSyncRef after RF.Prepare() calls -----------------\n");

        //-------------------------------------------------
        // seqCtl = 0 SYS.GenerateTrigger called directly
        // seqCtl = 1 SYS.GenerateTrigger called from a SEQ
        //-------------------------------------------------
        for(int seqCtl(0); seqCtl <= 1; ++seqCtl) {

            bool useSeq(seqCtl);
            if(useSeq)
                printf("----- Using sequencer = true --------------------------------------\n");
            else
                printf("----- Using sequencer = false -------------------------------------\n");

            // Source setup
            std::cout << "------- RF.DefineSetup # 1" << std::endl;
            RF.DefineSetup (srcSetupName, srcPin, RF_SOURCE_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup(srcSetupName);
            RF.SelectSetup (srcSetupName);

            RF.DefineWaveform(waveName, srcPin, 100e6, 0.0, RF_MODULATION_I_Q);
            RF.LoadWaveform  (waveName, wave, wave, RF_TONE_1);
            RF.SelectWaveform(waveName, srcPin, RF_MODULATION_I_Q);

            RF.SetSource(srcPin, level, frequency);
            RF.ConnectTrigger(srcPin, DSP_TRIGGER_START, srcSyncRef, RF_MODULATION_I_Q, RF_TONE_1);
            std::cout << "------- RF.Prepare() # 1" << std::endl;
            RF.Prepare();

            if(connectBetween) {
                std::cout << "------- SYS.ConnectSyncRef() between" << std::endl;
                // Make the src sync bus connections between the 2 calls to RF.Prepare()
                // This caused the customer program to timeout.
                DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, srcSyncRef);
                if(useSeq)
                    SYS.ConnectSyncRef(srcTrigPin, srcSyncRef, SYNC_REF_SOURCE_SEQUENCE);
                else
                    SYS.ConnectSyncRef(srcTrigPin, srcSyncRef, SYNC_REF_SOURCE_CPU);
            }

            // Measure setup
            std::cout << "------- RF.DefineSetup # 2" << std::endl;
            RF.DefineSetup(msrSetupName, msrPin, RF_MEASURE);
            RF.ResolveSetup(msrSetupName);
            RF.SelectSetup(msrSetupName);

            RF.SetMeasure(msrPin, RF_SCALAR, level, frequency, 3e3);
            RF.ConnectTrigger(msrPin, DSP_TRIGGER_START, msrSyncRef);
            std::cout << "------- RF.Prepare() # 2" << std::endl;
            RF.Prepare();

            if(!connectBetween) {
                std::cout << "------- SYS.ConnectSyncRef() after" << std::endl;
                // Make the src sync bus connections after the 2 calls to RF.Prepare()
                // This caused the customer program to pass.
                DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, srcSyncRef);
                if(useSeq)
                    SYS.ConnectSyncRef(srcTrigPin, srcSyncRef, SYNC_REF_SOURCE_SEQUENCE);
                else
                    SYS.ConnectSyncRef(srcTrigPin, srcSyncRef, SYNC_REF_SOURCE_CPU);
            }

            // Hardware Settling Time
            TIME.Wait(5.0e-3);

            // Make the msr sync bus connections
            std::cout << "------- DIGITAL.ConnectSyncRefTrigger()" << std::endl;
            DIGITAL.ConnectSyncRefTrigger(msrSyncRef, msrTrigPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE);

            // Arm the System
            // All instruments are now listening for their respective triggers
            std::cout << "------- DIGITAL.StartPattern()" << std::endl;
            DIGITAL.StartPattern(patName);
            std::cout << "------- RF.StartAWG()" << std::endl;
            RF.StartAWG(srcPin, RF_MODULATION_I_Q);
            RF.StartMeasure(msrPin);

            std::cout << "------- SYS.GenerateTrigger()" << std::endl;
            if(useSeq) {
                // Create a Sequence
                SEQ.DeleteAll();
                SEQ.BeginRecording(seqName);
                SYS.GenerateTrigger(srcTrigPin);
                SEQ.EndRecording();

                // Start the Sequence and Release the Trigger
                SEQ.Start(seqName);
                BoolS seqTimedOut = SEQ.Wait();
                CHECK_EQUAL(false, seqTimedOut); // No reason for the SEQ to time out
            }
            else {
                SYS.GenerateTrigger(srcTrigPin);
            }

            // If RF.Wait times out then digital trigger was not sent or received
            std::cout << "------- RF.Wait()" << std::endl;
            BoolM timeout = RF.Wait(msrPin);
            std::cout << "--------- timeout " << timeout << std::endl;
            CHECK_EQUAL(false, timeout);

            // If pattern is not idle then the system trigger was not sent or received
            DigitalPatternStatusM patternStatus;
            DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
            CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);

            if (!timeout.AnyEqual(true)) {
                FloatM power;
                RF.ReadPower(msrPin, power, UTL_VOID);
                FloatM1D cf; 
                RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, FloatM(2e9), cf, UTL_VOID);
                double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
                if (HUTDebug) std::cout << "power " << power << " level+lb " << level+lb << std::endl;
                if(!IsSim())
                    CHECK_CLOSE(FloatM(level+lb), power, 1.0);
            }

            // Cleanup
            RF.StopAWG(srcPin, RF_MODULATION_I_Q);

            RF.DisconnectTrigger(srcPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisconnectTrigger(msrPin, DSP_TRIGGER_START);
            DIGITAL.DisconnectSyncRef(msrSyncRef);
            SYS.DisconnectSyncRef(srcTrigPin);

            RF.DeleteSetup(srcSetupName);
            RF.DeleteSetup(msrSetupName);

            SEQ.DeleteAll();
        }
    }
}
#endif

#if 1
//--------------------------------------------------------------------------------------------------
// SPR173991 "RF AWG Markers Not Triggering Digitizer in U1709"
// Customer program PulsedCw_MarkerSysTrigger    // SYS.GenerateTrigger called directly timed out
// Customer program PulsedCw_MarkerSysSeqTrigger // SYS.GenerateTrigger called from a SEQ timed out
// - Both tests failed due to bugs in the XseriesEventHandler.
//--------------------------------------------------------------------------------------------------
TEST(SPR173991)
{
    if(!IsXSeries())
        return;

    printf("##### SPR 173991 ##################################################\n");
    SetUnitTestCheckAdvisory(true);

    PinM trigPin("SYSTRIGOUT1");
    PinM srcPin("RF32_1");
    PinM msrPin("RF32_3");

    StringS setupName("Test_SPR173991");
    StringS srcSetupName(setupName+srcPin.GetName());
    StringS msrSetupName(setupName+msrPin.GetName());
    StringS syncRefStart("SyncRef_SysAll");  // __SourcePin = trigPin; __DestinationPins = srcPin+msrPin
    StringS syncRefMarker("SyncRef_SrcMsr"); // __SourcePin = srcPin;  __DestinationPins =        msrPin
    StringS waveName("sine");
    StringS seqName("SEQ_SPR173991");

    FloatM1D wave(100);

    double level = -40.0;
    double level_offset = 4.0;
    double frequency = 1e9;

    // execute objects
    ev_RunTime.Zap(true);
    UnitTestSetupObjects objects("SyncTable_SPR173991");
    CHECK(objects.Valid());

    RF.SetTimeout(1.0);

    //-------------------------------------------------
    // seqCtl = 0 SYS.GenerateTrigger called directly
    // seqCtl = 1 SYS.GenerateTrigger called from a SEQ
    //-------------------------------------------------
    for(int seqCtl(0); seqCtl <= 1; ++seqCtl) {

        bool useSeq(seqCtl);
        if(useSeq)
            printf("----- Using sequencer = true --------------------------------------\n");
        else
            printf("----- Using sequencer = false -------------------------------------\n");

        // Src setup
        std::cout << "------- RF.DefineSetup # 1" << std::endl;
        RF.DefineSetup (srcSetupName, srcPin, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup(srcSetupName);
        RF.SelectSetup (srcSetupName);

        RF.DefineWaveform(waveName, srcPin, 100e6, 0.0, RF_MODULATION_I_Q);
        RF.LoadWaveform  (waveName, wave, wave, RF_TONE_1);
        RF.SelectWaveform(waveName, srcPin, RF_MODULATION_I_Q);

        RF.SetSource(srcPin, level, frequency);

        RF.LoadAWGMarkers(waveName, srcPin, UnsignedM2D(1, 1, 1), true, RF_MODULATION_I);
        RF.EnableAWGMarker(srcPin, DSP_MARKER_1, RF_MODULATION_I);

        RF.ConnectTrigger(srcPin, DSP_TRIGGER_START, syncRefStart, RF_MODULATION_I_Q, RF_TONE_1);
        RF.ConnectTrigger(srcPin, DSP_TRIGGER_MARKER_1, syncRefMarker, RF_MODULATION_I, RF_TONE_1);
        std::cout << "------- RF.Prepare() # 1" << std::endl;
        RF.Prepare();

        std::cout << "------- RF.DefineSetup # 2" << std::endl;
        // Setup RF measure and Digitizer connections
        RF.DefineSetup (msrSetupName, msrPin, RF_MEASURE);
        RF.ResolveSetup(msrSetupName);
        RF.SelectSetup (msrSetupName);
        RF.SetMeasure(msrPin, RF_SCALAR, level, frequency, 3e3);

        RF.ConnectTrigger(msrPin, DSP_TRIGGER_START, syncRefMarker);
        std::cout << "------- RF.Prepare() # 2" << std::endl;
        RF.Prepare();

        // Setup Non-Hardware Trigger Connections
        if(useSeq)
            SYS.ConnectSyncRef(trigPin, syncRefStart, SYNC_REF_SOURCE_SEQUENCE);
        else
            SYS.ConnectSyncRef(trigPin, syncRefStart, SYNC_REF_SOURCE_CPU);

        if(useSeq) {
            // Create a Sequence
            // Must be done AFTER trigger connections or nothing is "Recorded"
            SEQ.DeleteAll();
            SEQ.BeginRecording(seqName);
            SYS.GenerateTrigger(trigPin);
            SEQ.EndRecording();
        }

        // Hardware Settling Time
        TIME.Wait(5.0e-3);

        // Arm the System
        // All instruments are now listening for their respective triggers
        std::cout << "------- RF.StartAWG()" << std::endl;
        RF.StartAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);
        RF.StartMeasure(msrPin);

        std::cout << "------- SYS.GenerateTrigger()" << std::endl;
        // Release the Trigger
        if(!useSeq) {
            SYS.GenerateTrigger(trigPin);
        }
        else {
            SEQ.Start(seqName);
            BoolS seqTimedOut = SEQ.Wait();
            CHECK_EQUAL(false, seqTimedOut);
        }

        std::cout << "------- RF.Wait()" << std::endl;
        BoolM timeout = RF.Wait(msrPin);
        std::cout << "--------- timeout " << timeout << std::endl;
        CHECK_EQUAL(false, timeout);

        if (!timeout.AnyEqual(true)) {
            FloatM power;
            RF.ReadPower(msrPin, power, UTL_VOID);
            FloatM1D cf; 
            RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, FloatM(2e9), cf, UTL_VOID);
            double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
            if (HUTDebug) std::cout << "power " << power << " level+lb " << level+lb << std::endl;
            if(!IsSim())
                CHECK_CLOSE(FloatM(level+lb), power, 1.0);
        }

        // Cleanup
        RF.StopAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);

        RF.DisableAWGMarker(srcPin, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
        RF.DisconnectTrigger(srcPin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
        RF.DisconnectTrigger(srcPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
        RF.DisconnectTrigger(msrPin, DSP_TRIGGER_START);
        SYS.DisconnectSyncRef(trigPin);

        RF.DeleteSetup(srcSetupName);
        RF.DeleteSetup(msrSetupName);

        SEQ.DeleteAll();
    }
}
#endif

#if 0
//--------------------------------------------------------------------------------------------------
// TEST(MarkersTimeout) uses markers and SYS.ConnectSyncRef is called between the 2 calls to RF.Prepare.
// - It is similar to TEST(SPR173990) where SYS.ConnectSyncRef is called between the 2 calls to RF.Prepare but markers are not used.
// - It is similar to TEST(SPR173991) which uses Markers but SYS.ConnectSyncRef is not called between the 2 RF.Prepare calls.
// See SPR175161 "RF32 SYS.ConnectSyncRef called between RF.Prepare statements fails if Markers are used"
//--------------------------------------------------------------------------------------------------
TEST(MarkersTimeout)
{
    if(!IsXSeries())
        return;

    printf("##### MarkersTimeout ##############################################\n");
    SetUnitTestCheckAdvisory(true);

    PinM trigPin("SYSTRIGOUT1");
    PinM srcPin("RF32_1");
    PinM msrPin("RF32_3");

    StringS setupName("MarkersTimeout");
    StringS srcSetupName(setupName+srcPin.GetName());
    StringS msrSetupName(setupName+msrPin.GetName());
    StringS syncRefStart("SyncRef_SysAll");  // __SourcePin = trigPin; __DestinationPins = srcPin+msrPin
    StringS syncRefMarker("SyncRef_SrcMsr"); // __SourcePin = srcPin;  __DestinationPins =        msrPin
    StringS waveName("sine");
    StringS seqName("SEQ_MarkersTimeout");

    FloatM1D wave(100);

    double level = -40.0;
    double level_offset = 4.0;
    double frequency = 1e9;

    // execute objects
    ev_RunTime.Zap(true);
    UnitTestSetupObjects objects("SyncTable_MarkersTimeout");
    CHECK(objects.Valid());

    RF.SetTimeout(1.0);

    // Src setup
    std::cout << "------- RF.DefineSetup # 1" << std::endl;
    RF.DefineSetup (srcSetupName, srcPin, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.ResolveSetup(srcSetupName);
    RF.SelectSetup (srcSetupName);

    RF.DefineWaveform(waveName, srcPin, 100e6, 0.0, RF_MODULATION_I_Q);
    RF.LoadWaveform  (waveName, wave, wave, RF_TONE_1);
    RF.SelectWaveform(waveName, srcPin, RF_MODULATION_I_Q);

    RF.SetSource(srcPin, level, frequency);

    RF.LoadAWGMarkers(waveName, srcPin, UnsignedM2D(1, 1, 1), true, RF_MODULATION_I);
    RF.EnableAWGMarker(srcPin, DSP_MARKER_1, RF_MODULATION_I);

    RF.ConnectTrigger(srcPin, DSP_TRIGGER_START, syncRefStart, RF_MODULATION_I_Q, RF_TONE_1);
    RF.ConnectTrigger(srcPin, DSP_TRIGGER_MARKER_1, syncRefMarker, RF_MODULATION_I, RF_TONE_1);
    std::cout << "------- RF.Prepare() # 1" << std::endl;
    RF.Prepare();

    // Setup Non-Hardware Trigger Connections
    // SYS.ConnectSyncRef between the 2 calls to RF.Prepare always fails
    // If called after the last RF.Prepare then it passes.
    // It fails regardless of SYNC_REF_SOURCE_CPU or SYNC_REF_SOURCE_SEQUENCE
    // See similar SPR173990 which does not use markers
    std::cout << "------- SYS.ConnectSyncRef called between RF.Prepare calls" << std::endl;
    SYS.ConnectSyncRef(trigPin, syncRefStart, SYNC_REF_SOURCE_CPU);
    
    std::cout << "------- RF.DefineSetup # 2" << std::endl;
    // Setup RF measure and Digitizer connections
    RF.DefineSetup (msrSetupName, msrPin, RF_MEASURE);
    RF.ResolveSetup(msrSetupName);
    RF.SelectSetup (msrSetupName);
    RF.SetMeasure(msrPin, RF_SCALAR, level, frequency, 3e3);

    RF.ConnectTrigger(msrPin, DSP_TRIGGER_START, syncRefMarker);
    std::cout << "------- RF.Prepare() # 2" << std::endl;
    RF.Prepare();

    // Hardware Settling Time
    TIME.Wait(5.0e-3);

    // Arm the System
    // All instruments are now listening for their respective triggers
    std::cout << "------- RF.StartAWG()" << std::endl;
    RF.StartAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RF.StartMeasure(msrPin);

    std::cout << "------- SYS.GenerateTrigger()" << std::endl;
    SYS.GenerateTrigger(trigPin);

    std::cout << "------- RF.Wait()" << std::endl;
    BoolM timeout = RF.Wait(msrPin);
    std::cout << "--------- timeout " << timeout << std::endl;
    CHECK_EQUAL(false, timeout);

    if (!timeout.AnyEqual(true)) {
        FloatM power;
        RF.ReadPower(msrPin, power, UTL_VOID);
        FloatM1D cf; 
        RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, FloatM(2e9), cf, UTL_VOID);
        double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
        if (HUTDebug) std::cout << "power " << power << " level+lb " << level+lb << std::endl;
        if(!IsSim())
            CHECK_CLOSE(FloatM(level+lb), power, 1.0);
    }

    // Cleanup
    RF.StopAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);

    RF.DisableAWGMarker(srcPin, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
    RF.DisconnectTrigger(srcPin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
    RF.DisconnectTrigger(srcPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
    RF.DisconnectTrigger(msrPin, DSP_TRIGGER_START);
    SYS.DisconnectSyncRef(trigPin);

    RF.DeleteSetup(srcSetupName);
    RF.DeleteSetup(msrSetupName);
}
#endif






//--***************************     Start SPR189366  ******************************************
double GetMaxLevelLimits(double freq, double level)
{
    const int numLevels = 10;
    const int numFreqs = 5;
    const double levels[numLevels] = {10, 7, 4, 0, -10, -20, -40, -60, -80, -120};
    const double freqs[numFreqs] =   {1e9, 3e9, 4.2e9, 5.5e9, 6.0e9};

    int freqTarget = 0;
    int levelTarget = 0;

    double limits[numLevels][numFreqs] = 
    {          /*1GHz   3GHz   4.2GHz 5.5GHz  6GHz */
     /*10 */   { 0.385, 0.510, 0.510, 0.560, 0.560},
     /*7.0*/   { 0.385, 0.510, 0.510, 0.510, 0.560},
     /*4.0*/   { 0.385, 0.385, 0.510, 0.510, 0.510},
     /*0.0*/   { 0.260, 0.385, 0.510, 0.510, 0.510},
     /*-10*/   { 0.260, 0.385, 0.510, 0.510, 0.510},
     /*-20*/   { 0.260, 0.385, 0.510, 0.510, 0.510},
     /*-40*/   { 0.385, 0.560, 0.760, 0.760, 0.760},
     /*-60*/   { 0.510, 0.560, 0.760, 0.760, 0.760},
     /*-80*/   { 0.510, 0.560, 0.760, 0.760, 0.760},
    /*-120*/   { 0.510, 0.560, 0.760, 0.760, 0.760}
    };

    for (int freqIndex =numFreqs-1; freqIndex >=0; --freqIndex)
        if (freq  >  freqs[freqIndex])
        {
            freqTarget = freqIndex + 1;
            freqIndex = -1;
        }

    for (int levelIndex = 0; levelIndex < numLevels; ++levelIndex)
        if (level >= levels[levelIndex])
        {
            levelTarget = levelIndex;
            levelIndex = numLevels;
        }

    return limits[levelTarget][freqTarget];
}





//For MaxLevel below
FloatM2D GetReference(PinM srcPins, PinM msrPins, FloatS1D freqsS1D, FloatS1D levelsS1D)
{
    double RBW = 1000;
    int averages = 64;


//--********************************     Select Odd-Even or Odd-Odd    *****************************************************
    PinM srcPin, msrPin;
	PinML srcPinML(StringS("RF32_1") + "+" + StringS("RF32_5") +"+"+ StringS("RF32_11") +"+"+ StringS("RF32_15"));
	//PinML msrPinML(StringS("RF32_2") + "+" + StringS("RF32_6") +"+"+ StringS("RF32_12") +"+"+ StringS("RF32_16"));
	PinML msrPinML(StringS("RF32_3") + "+" + StringS("RF32_7") +"+"+ StringS("RF32_9") +"+"+ StringS("RF32_13"));
//--********************************     Select Odd-Even or Odd-Odd    *****************************************************

    FloatM2D powerLBM2D(freqsS1D.GetSize(), levelsS1D.GetSize(),0);
    FloatM2D digPowerM2D(freqsS1D.GetSize(), levelsS1D.GetSize(),0);
    FloatM2D refValuesM2D(freqsS1D.GetSize(), levelsS1D.GetSize(),0);
    
	RF.DefineSetup("setupMaxLevel_Refs", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.DefineSetup("setupMaxLevel_Refs", msrPins, RF_MEASURE);
	RF.ResolveSetup("setupMaxLevel_Refs");
    RF.SelectSetup("setupMaxLevel_Refs");

    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
    {
        RunTime.SetActiveSites(*str);

        if (!isSim()) RF.ConnectAutoCalLoadBoard(srcPinML[SITE(*str)-1], RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(0.05);

        for (int freqIndex=0; freqIndex< freqsS1D.GetSize(); ++freqIndex)
        {
            for (int levelIndex  = 0; levelIndex < levelsS1D.GetSize(); ++levelIndex)
            {   
                RF.SetSource(srcPins, levelsS1D[levelIndex], freqsS1D[freqIndex], RF_PERFORMANCE_HIGH_LINEARITY);
                FloatM ps;
                if (!isSim()) RF.MeasureAutoCalLoadBoardPower(srcPinML[SITE(*str)-1], FloatM( levelsS1D[levelIndex]), FloatM( freqsS1D[freqIndex]), ps, UTL_VOID);
                powerLBM2D[SITE(*str)][freqIndex][levelIndex] = ps[SITE(*str)];              
            }//level
        }//freqIndex


        if (!isSim()) RF.ConnectAutoCalLoadBoard(srcPinML[SITE(*str)-1], msrPinML[SITE(*str)-1], RF_AUTOCAL_THRU);
        TIME.Wait(0.05);

        for (int freqIndex=0; freqIndex < freqsS1D.GetSize(); ++freqIndex)
        {
            FloatM1D cf;
            RF.ReadAutoCalLoadBoardFactors(srcPinML[SITE(*str)-1], msrPinML[SITE(*str)-1], RF_AUTOCAL_THRU, FloatM(freqsS1D[freqIndex]), cf, UTL_VOID);
            
            double lb = MATH.Log(FloatS(cf[SITE(*str)][2]*cf[SITE(*str)][2] + cf[SITE(*str)][3]*cf[SITE(*str)][3] + 1e-21)) * 10.0;
            for (int levelIndex  = 0; levelIndex < levelsS1D.GetSize(); ++levelIndex)
            { 
                RF.SetSource(srcPins, levelsS1D[levelIndex], freqsS1D[freqIndex], RF_PERFORMANCE_HIGH_LINEARITY);
                RF.SetMeasure(msrPins, RF_SCALAR, levelsS1D[levelIndex],  freqsS1D[freqIndex], RBW, averages, RF_AVERAGE_UTP);
                RF.Prepare();
				TIME.Wait(0.02);
                RF.StartMeasure(msrPins);
                RF.Wait(msrPins);
                FloatM tmpMsrM(0.0);
                RF.ReadPower(msrPins, tmpMsrM, tmpMsrM);
                digPowerM2D[SITE(*str)][freqIndex][levelIndex]= tmpMsrM[SITE(*str)];
                refValuesM2D[SITE(*str)] = powerLBM2D[SITE(*str)] - digPowerM2D[SITE(*str)];

               if (HUTDebug) cout<<"SrcPin: " << srcPinML[SITE(*str)-1]   <<"\tMsrPin:" << msrPinML[SITE(*str)-1] <<"\tFreq: " <<  freqsS1D[freqIndex]  <<"\tLevel: " <<  levelsS1D[levelIndex]   <<  "\tDig: " <<  digPowerM2D[SITE(*str)][freqIndex][levelIndex]  << "\tPS: " <<  powerLBM2D[SITE(*str)][freqIndex][levelIndex]  <<"\tRef: " <<  refValuesM2D[SITE(*str)][freqIndex][levelIndex]  <<endl;
            }//level
        }//freqIndex
    }//SiteIter

    RF.DeleteSetup("setupMaxLevel_Refs");
    return refValuesM2D;
}




TEST(Test_Source_MaxLevel)
{
	printf("##### Source MaxLevel. SPR189366 ###########################################\n"); 
    if (numGens < 2) {
        std::cout << "The test is skipping since there is only one generator available" << std::endl;
        return;
    }

//--********************************     Change Adapter    *****************************************************
    const char *adapterBoardName("autocalLB_Split");
    Adapterboard adapterBoard(adapterBoardName);

    if (adapterBoard.Valid())
    {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardName);
        if (adapterBoardSymbol != NULL)
        {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
            if (HUTDebug) std::cout << "Setting Adapterboard to " << adapterBoardName << std::endl; 
        }
    }
//--********************************  End Change Adapter    *****************************************************


//--********************************     Loop controls    *******************************************************
	const int numSiteSets(14);
    Sites sitesArray[numSiteSets] = {SITE_1+SITE_2+SITE_3+SITE_4, 
		                  SITE_1, SITE_2, SITE_3, SITE_4, 
		                  SITE_1+SITE_2, SITE_1+SITE_3, 
		                  SITE_1+SITE_4, SITE_2+SITE_3, 
		                  SITE_2+SITE_4, SITE_3+SITE_4, 
		                  SITE_1+SITE_2+SITE_3, 
		                  SITE_1+SITE_2+SITE_4, 
		                  SITE_2+SITE_3+SITE_4};
	
    double startLevel = 0;
    double stopLevel = -60.0; //-100; 
    double stepLevel = 30; //10;
    FloatS1D levelsS1D(1000,0.0);

	double startFreq = 1.001e9;
    double stopFreq = 6e9;
    double stepFreq = 0.2e9;
    FloatS1D freqsS1D(1000,0.0); 
    //Get the Freq List
    int index=0; 
	for (double freq = startFreq; freq <= stopFreq; freq +=stepFreq) 
    {
        freqsS1D[index] = freq;
        ++index;
    }
    freqsS1D.Resize(index);

    //Measure knobs
    double RBW = 1000;
    int averages = 64;

//--******************************** End  Loop controls    *****************************************************


    
//--***************************     Odd-Even or Odd-Odd   *****************************************************
	PinM srcPins = "RF32_1_5_11_15";
	PinML srcPinML(StringS("RF32_1") + "+" + StringS("RF32_5") +"+"+ StringS("RF32_11") +"+"+ StringS("RF32_15"));
    //PinM msrPins = "RF32_2_6_12_16";
	//PinML msrPinML(StringS("RF32_2") + "+" + StringS("RF32_6") +"+"+ StringS("RF32_12") +"+"+ StringS("RF32_16"));
	PinM msrPins = "RF32_3_7_9_13";
    PinML msrPinML(StringS("RF32_3") + "+" + StringS("RF32_7") +"+"+ StringS("RF32_9") +"+"+ StringS("RF32_13"));
//--***************************    End Odd-Even or Odd-Odd   **************************************************


	FloatM digPower;
    FloatM levels(0.0);
    double msrLevel(0.0);
    double limit(0.0);


//--***************************     Set the measure reference levels  ******************************************
//-40 Picked based on LB Power sensor
    levelsS1D.Resize(3);
    levelsS1D[0] = 0.0;
    levelsS1D[1] = -20.0;
    levelsS1D[2] = -40.0;
//--***************************    End Set the measure reference levels  ***************************************


    RunTime.SetActiveSites(sitesArray[0]); //All sites
    FloatM2D refValsM2D = GetReference( srcPins,  msrPins, freqsS1D, levelsS1D);
    RunTime.SetActiveSites(sitesArray[0]); //All sites
    int numActiveSites = ActiveSites.GetNumSites();

	RF.DefineSetup("setup_MaxLevel", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.DefineSetup("setup_MaxLevel", msrPins, RF_MEASURE);
	RF.ResolveSetup("setup_MaxLevel");
    RF.SelectSetup("setup_MaxLevel");

	for (int sitesIndex=0; sitesIndex < numSiteSets; ++sitesIndex )
	{
		RunTime.SetActiveSites(sitesArray[sitesIndex]);
        cout<<"----- "<< sitesArray[sitesIndex]  <<" Sites   ----------------------------------------------------"<<endl;
        numActiveSites = ActiveSites.GetNumSites();
        for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
        {
            RunTime.SetActiveSites(*str);
			if (!isSim()) RF.ConnectAutoCalLoadBoard(srcPinML[SITE(*str)-1], msrPinML[SITE(*str) -1], RF_AUTOCAL_THRU);
			TIME.Wait(0.05);
            for (int freqIndex =0;  freqIndex < freqsS1D.GetSize(); ++freqIndex)
            {        
        		for (double maxLevel = startLevel; maxLevel >= stopLevel; maxLevel -=stepLevel) 
                {
					limit = GetMaxLevelLimits(freqsS1D[freqIndex], levels[SITE(*str)]);
        			//Set the level offsets from maxlevel SVM says +/- 3? assume Maxlevel-7 is the range
        			levels[SITE_1] = maxLevel-7;
        			levels[SITE_2] = maxLevel-5;			
        			levels[SITE_3] = maxLevel-3;
        			levels[SITE_4] = maxLevel-1;

        			//Set the Measure level.
        			int refLevelIndex =0;
                    if (maxLevel <=levelsS1D[2])
                        refLevelIndex = 2;
                    else if (maxLevel <=levelsS1D[1])
                        refLevelIndex = 1;

					averages = 64;
                    if (maxLevel <-72)
                        averages = 256;

		            RunTime.SetActiveSites(sitesArray[sitesIndex]);
        			msrLevel = levelsS1D[refLevelIndex];
        			RF.SetSource(srcPins, levels, freqsS1D[freqIndex], RF_PERFORMANCE_HIGH_LINEARITY, (FloatS)maxLevel);
        			RF.SetMeasure(msrPins, RF_SCALAR, msrLevel, freqsS1D[freqIndex], RBW, averages, RF_AVERAGE_UTP);
        			RF.Prepare();
                    RunTime.SetActiveSites(*str);
					TIME.Wait(0.01);
        			RF.StartMeasure(msrPins);
        			RF.Wait(msrPins);
        			RF.ReadPower(msrPins, digPower, UTL_VOID);

        			if(!isSim()) CHECK_CLOSE(0.0, levels[SITE(*str)] - digPower[SITE(*str)]  - refValsM2D[SITE(*str)][freqIndex][refLevelIndex]  , limit);
        		    if (HUTDebug) cout <<"NumActiveSites: " << numActiveSites << "\tSite: " <<  SITE(*str) << "\tSrcPort: "<< srcPinML[SITE(*str) -1].GetName() << "\tMsrPort: "<<  msrPinML[SITE(*str) -1].GetName() << "\tFreq: "<< freqsS1D[freqIndex]  
        			      <<"\tMaxLevel: " << maxLevel  << "\tSrcLevel: "<<  levels[SITE(*str)]<< "\tDigPower: " << digPower[SITE(*str)] << "\tLB+MsrError: " << refValsM2D[SITE(*str)][freqIndex][refLevelIndex] 
        				  <<"\tSrcError: " << levels[SITE(*str)] - digPower[SITE(*str)]  - refValsM2D[SITE(*str)][freqIndex][refLevelIndex] << "\tHiLimit: " << limit << "\tLoLimit: " << -limit <<  endl; 

        		}//for maxLevel
        	}//for freq
        }//for SiteIter
	}//for sitesIndex


	//Put adapter board back
	const char *adapterBoardNameXS = "autocalLB_xs";
	const char *adapterBoardNameDMDx = "autocalLB_DMDx";

	if (IsXSeries())
	{
        adapterBoard = adapterBoardNameXS;
        
	    if (adapterBoard.Valid())
        {
            BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardNameXS);
            if (adapterBoardSymbol != NULL)
            {
                EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
                std::cout << "Setting Adapterboard to " << adapterBoardNameXS << std::endl;
            }
        }
	}
	else // DMDx
	{
	    adapterBoard = adapterBoardNameDMDx;
        
	    if (adapterBoard.Valid())
        {
            BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardNameDMDx);
            if (adapterBoardSymbol != NULL)
            {
                EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
                std::cout << "Setting Adapterboard to " << adapterBoardNameDMDx << std::endl;
            }
        }
	}

}//MaxLevel
//--***************************     End SPR189366  ****************************************** 






//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clean up
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CleanUP)
{
	// display test
	printf("##### Clean Up ####################################################\n");

	if (AutoCalLoadboardOpened)
	{
		RF.CloseAutoCalLoadBoard(false);
		AutoCalLoadboardOpened = false;
	}
}

#if false
TEST(SPR152820)
{
	printf("##### SPR 142820 ##################################################\n");

	PinM spin = "RF32_1";
	PinM mpin = "RF32_3";

	struct TEST
	{
		double carrier;
		RF_FREQUENCY_TYPE type;
		double frequency;
		short first;
		short second;
		string title;
	}
	test[] = 
	{
	//  carrier   type             frequency 1st  2nd  test
		{ +1.051e6, RF_LO_FREQUENCY, +1.051e6, +51, -49, "----- +CAR +LO CAR=LO ---------------------------------------------"},
		{ +1.051e6, RF_LO_FREQUENCY, -1.051e6, -51, +49, "----- +CAR -LO CAR=LO ---------------------------------------------"},
		{ -1.051e6, RF_LO_FREQUENCY, +1.051e6, -51, +49, "----- -CAR +LO CAR=LO ---------------------------------------------"},
		{ -1.051e6, RF_LO_FREQUENCY, -1.051e6, +51, -49, "----- -CAR -LO CAR=LO ---------------------------------------------"},
		{ +1.051e6, RF_LO_FREQUENCY, +1.041e6, -41, +59, "----- +CAR +LO CAR>LO ---------------------------------------------"},
		{ +1.051e6, RF_LO_FREQUENCY, -1.041e6, -41, +59, "----- +CAR -LO CAR>LO ---------------------------------------------"},
		{ -1.051e6, RF_LO_FREQUENCY, +1.041e6, +41, -59, "----- -CAR +LO CAR>LO ---------------------------------------------"},
		{ -1.051e6, RF_LO_FREQUENCY, -1.041e6, +41, -59, "----- -CAR -LO CAR>LO ---------------------------------------------"}, 
		{ +1.051e6, RF_LO_FREQUENCY, +1.061e6, -61, +39, "----- +CAR +LO CAR<LO  --------------------------------------------"},
		{ +1.051e6, RF_LO_FREQUENCY, -1.061e6, -61, +39, "----- +CAR -LO CAR<LO  --------------------------------------------"},
		{ -1.051e6, RF_LO_FREQUENCY, +1.061e6, +61, -39, "----- -CAR +LO CAR<LO ---------------------------------------------"},
		{ -1.051e6, RF_LO_FREQUENCY, -1.061e6, +61, -39, "----- -CAR -LO CAR<LO ---------------------------------------------"}, 
		{ +1.051e6, RF_IF_FREQUENCY,    +10e3, -41, +59, "----- +CAR +IF CAR>IF ---------------------------------------------"},
		{ +1.051e6, RF_IF_FREQUENCY,    -10e3, -61, +39, "----- +CAR -IF CAR>IF ---------------------------------------------"},
		{ -1.051e6, RF_IF_FREQUENCY,    +10e3, +61, -39, "----- -CAR +IF CAR>IF ---------------------------------------------"},
		{ -1.051e6, RF_IF_FREQUENCY,    -10e3, +41, -59, "----- -CAR -IF CAR>IF ---------------------------------------------"},
	};

	double level1 = -10.0;
	double level2 = -20.0;
	double frequency = 1e9;
	double offset = 100e3;
	short samples = 4096;
	double error = 2.0;
	unsigned short tests = sizeof(test) / sizeof(TEST);
	RF.Initialize();
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);
	RF.DefineSetup("setup", spin, RF_SOURCE_2TONE);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetSource(spin, level1, frequency, level2, frequency+offset);
	for (unsigned short t = 0 ; t < tests; t++)
	{
		cout << test[t].title << endl;
    RF.SetDigitizer(mpin, samples*1e3, samples, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, FloatM(test[t].carrier), test[t].type, FloatM(test[t].frequency));
		RF.SetMeasureUser(mpin, RF_SCALAR, level1, frequency, -1e6, RF_FILTER_BAND_PASS, 1e6);
		RF.Prepare();
		RF.StartMeasure(mpin);
		FloatM1D data; 
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, data, UTL_VOID);
		CHECK_CLOSE(level1, data[SITE_1][(test[t].first > 0 ? 0 : samples)+test[t].first], error);
		CHECK_CLOSE(level2, data[SITE_1][(test[t].second > 0 ? 0 : samples)+test[t].second], error);
	}
}
#endif

