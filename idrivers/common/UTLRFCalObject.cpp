//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_cal_object.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-04-02 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <math.h>
//#include "dev/UTLCalFactors.h"
#include "dev/UTLRFCalObject.h"
#include "corelib/caldata/CalFile.h" 
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/file/FileUtil.h"
#include "stdio.h"
#include "string.h"
#include "strings.h"
#include "std_cal.h"
#include "dev/UTLFocusFrequencySupport.h"
#include <stdio.h>
#include "dev/UTLRFConnectionMap.h"

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"
#include "dev/UTLCalfile.h"
#include <climits>
#include <stdint.h>
#include <cstdlib>
#include <cstdio>

#include <time.h>
#include <sys/stat.h>
#include <string>
#include <iterator> // ostream_iterator
#include <limits.h>
#include "UnisonPlugin.h"

#ifdef _WINDOWS
	#define getErrNum() errno
#else
	#include <errno.h>
	#define getErrNum() errno
#endif


#define DEBUG_MODE  false
#define CAL_RESOLUTION 1e6

using namespace std;
using namespace LTXC;
using Core::CalData;

string calfilenameForNewSet;

namespace UTL
{
	UTL_CAL_FACTORS cal;

	enum RF_VOID
	{
		___ = -1
	};

	RF32_BOARD_SLOT_MAP calBoardSlot;
	RF32_BOARD_SLOT_MAP installedBoardSlot;

	//	rf connection map to HSBs
	extern	UTL_RF_CONNECTION_MAP	*rfConnMap;

	bool fileExist(const std::string &fileName)
	{
		struct stat dmyData;
		int result = stat (fileName.c_str(), &dmyData);
		return result == 0;
	}
	
	//function parses version numbers using the '.', and compares with left number taking priority
	//this function will only work with 2 part versions that only use numbers (1.1, 2.5, 10.2, 1.12, etc)
	std::string getLatestVersion (const std::string dir)
	{
		std::vector<string> dirlist = Plugin::GetDirListing(dir);
		
		if (dirlist.size() <= 0)
		{
			return "Error: No folders found";
		}
		else if (dirlist.size() == 1)
			return dirlist[0];
		else
		{
		
			string latest = dirlist[0];
			for (int i = 1; i < dirlist.size(); i++)
			{
				//major and minor latest, major and minor current loop instance
				int majorLat = -1, minorLat = -1, majorCur = -1, minorCur = -1;
				
				sscanf(latest.c_str(), "%d.%d", &majorLat, &minorLat);
				sscanf(dirlist[i].c_str(), "%d.%d", &majorCur, &minorCur);
			
				if (majorLat == -1 || minorLat == -1 || majorCur == -1 || minorCur == -1)
				{
					return "Error: Folders not in the right format";
				}
				
				if (majorCur > majorLat)
				{
					latest = dirlist[i];
					continue;
				}
				else if (majorCur < majorLat)
					continue;
				else //major version is the same
				{
					if (minorCur > minorLat)
					{
					latest = dirlist[i];
					}
					else if (minorCur < minorLat)
					continue;	
				}	
				
			}
		
			return latest;
		}
	
	}

	UTL_RF_CAL_OBJECT* UTL_RF_CAL_OBJECT::Instance = NULL;
	RFCalData* RFCalData::Instance = NULL;


	// returns a pointer to this object
    UTL_RF_CAL_OBJECT* UTL_RF_CAL_OBJECT::GetRFCalObject(const unsigned short num_generators, const unsigned short num_bricks, const unsigned num_awgs, const unsigned num_dig_chans, const bool source_only, const bool odd_brick_only)
	{  
        return(Instance ? Instance : Instance = new UTL_RF_CAL_OBJECT(num_generators, num_bricks, num_awgs, num_dig_chans, source_only, odd_brick_only)); 
	}

    UTL_RF_CAL_OBJECT::UTL_RF_CAL_OBJECT(const unsigned short num_generators, const unsigned short num_bricks, const unsigned num_awgs, const unsigned num_dig_chans, const bool source_only, const bool odd_brick_only) : NumGenerators(num_generators), NumBricks(num_bricks), NumAWGs(num_awgs), NumDIGChans(num_dig_chans), SourceOnly(source_only), OddBrickOnly(odd_brick_only)
	{
		// add cal factor info
		cal.AddFactor(UTL_CAL_FACTOR(4,   1, "RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(5,   1, "RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(1, 128, "RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(5,   1, "RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(2,   4, "RF32_NOISE_MEASURE"));
		cal.AddFactor(UTL_CAL_FACTOR(3,   2, "RF32_NOISE_SOURCE_AND_MEASURE"));
		cal.AddFactor(UTL_CAL_FACTOR(1,   3, "RF32_NOISE_SOURCE"));
		cal.AddFactor(UTL_CAL_FACTOR(3,   1, "RF32_SCALAR_MEASURE_RF_PATH_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(5,   1, "RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(4,   2, "RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(7,   2, "RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(2,   2, "RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET"));
		cal.AddFactor(UTL_CAL_FACTOR(4,   2, "RF32_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET"));
		cal.AddFactor(UTL_CAL_FACTOR(2,   6, "RF32_VECTOR_ONE_PORT_ERROR_TERM"));
		cal.AddFactor(UTL_CAL_FACTOR(4,  12, "RF32_VECTOR_TWO_PORT_ERROR_TERM"));
		cal.AddFactor(UTL_CAL_FACTOR(3,   4, "RF32_AWG_MODULATION"));
		cal.AddFactor(UTL_CAL_FACTOR(3,   1, "RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(3, 256, "RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(2,   1, "RF32_SCALAR_MEASURE_INCIDENT_COUPLER_PATH_GAIN"));
		cal.AddFactor(UTL_CAL_FACTOR(2,   6, "RF32_SWEPT_ONE_PORT_ERROR_TERM"));
		cal.AddFactor(UTL_CAL_FACTOR(4,  12, "RF32_SWEPT_TWO_PORT_ERROR_TERM"));
                cal.AddFactor(UTL_CAL_FACTOR(3,  1,  "RF32_MODULATION_CW_CORRECTION"));
                cal.AddFactor(UTL_CAL_FACTOR(3,  4000,  "RF32_MODULATION_CW_MSR_CORRECTION"));
        cal.AddFactor(UTL_CAL_FACTOR(1,  3003,  "RF32_SOURCE_GEN_STEP_ERROR"));     // [0] = StartLevel; [1] = LevelStep; [2] = numLevels; [4..N] = genStepCalfactors



		//cout << "inside UTL_RF_CAL_OBJECT constructor"<< endl;
		//fffMap myFocusFreqMap;
        // system("top -b -n 1 |grep utlrt >> /u/kgraham/ConstructMemUsage.log");
		myCalDataObject = RFCalData::GetRFCalData();
        // system("top -b -n 1 |grep utlrt >> /u/kgraham/ConstructMemUsage.log");
        myCalDataObject->LoadingFile = false;
		char     *customerDir = getenv( "CUSTOMER_DIR" ); 
		const char *testerDir = "/testers/";  
		char     *testerVar   = getenv( "LTX_TESTER" );
		const char *calfileDir  = "/calfiles";
//		const char *calfilename = "/RF32Calibration.xml";
		const char *binarycalfilename = "/RF32Calibration";

		std::stringstream binaryConfigPath;

		binaryConfigPath << customerDir << testerDir;
		if ( (testerVar == NULL) || (strlen( testerVar ) < 1) )
			binaryConfigPath << " : ";
		else
			binaryConfigPath << testerVar << calfileDir << binarycalfilename;

		struct stat binstat, xmlstat;
		int binstatres = stat (binaryConfigPath.str().c_str(), &binstat);
		myCalDataObject->calfilename = binaryConfigPath.str();
		if (!binstatres)
			myCalDataObject->ReadBinaryCalData(myCalDataObject->calfilename);
	}//constructor


	// returns the digitizer index based on instance
	int UTL_RF_CAL_OBJECT::GetDIGIndexR(int resource) 
	{ 
		static  int         digResources[ 8 ] = {    -1,     -1,     -1,     -1,     -1,     -1,     -1,     -1};
		static  bool        digInstCoax [ 8 ] = { false,  false,  false,  false,  false,  false,  false,  false};
		static  bool      setDigInstances = true;
		if ( setDigInstances )
		{
			if ( rfConnMap != NULL )
				for ( int idx = 0; idx < 8; idx++ )
				{
					int res = rfConnMap->GetRF32DIGConnectionResource( idx, digInstCoax[ idx ] );
                    // Ignore connections for the second brick of another RF option, e.g Raven:
					digResources[ idx ] = (res >= 0 && OddBrickOnly && rfConnMap->GetDIGMSBNum(idx) == 2) ? -1: res;
					if ( digResources[ idx ] < 0 )
					{
						bool resourceNotUsedAlready = true;
						int res = rfConnMap->GetRF32DIGConnectionResource( idx + 8, digInstCoax[ idx ] );
                        if (res >= 0 && (!OddBrickOnly || rfConnMap->GetDIGMSBNum(idx+8) != 2))
                        {
                            for ( int check = 0; check < idx; check++ )
                            {
                                if ( digResources[ check ] == res )
                                {
                                    resourceNotUsedAlready = false;
                                    break;
                                }
                            }
                            if ( resourceNotUsedAlready )
                                digResources[ idx ] = res;
                        }
					}
				}
			setDigInstances = false;
		}
		for ( int dig = 0; dig < 8; dig++ )
			if ( resource == digResources[ dig ] )
				return( dig );
		return 0;
	}


  bool UTL_RF_CAL_OBJECT::CalFileExists()
	{
		return fileExist(myCalDataObject->calfilename);
	}



	// -----------------------------------------------------------------
	// Source Calibration factors
	// -----------------------------------------------------------------

	// Set function for Stage 0 - InternalDSA4LLSBRelativeGain
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFModuleS MuxModule, const FloatS Frequency, const FloatS Value)
	{
		RF_BRICK RFBrick = BrickNum;
		RF_MODULE RFPortModule = PortModule;
		RF_MODULE RFMuxModule = MuxModule;
		const double frequency = Frequency;
		calFactorList calValue(1, Value);
		myCalDataObject->Set(FactorType, RFPortModule, RFBrick, RFMuxModule, 0, 0, 0, 0, 0, frequency, calValue);  
	}

	// Set functions for Source cal:  
	// Stage 1 - PrimaryRefPathGain:
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports,  const FloatM1D Frequency,  const RFSourceSetupModeS ToneMode,   const RFGeneratorM1D Generator,  const RFAdjacentPortModuleS AdjPort,  const FloatM1D CalValue)
	{

		//this function can update the array maps and when a save is called we can dump that information to the file.

		utl_IPinMLIter piter;
		utl_IREnumM1DIter     genIter  (Generator, piter);
		utl_IRFloatM1DIter    calIter  (CalValue, piter);
		utl_IRFloatM1DIter    freqIter (Frequency, piter);

		// I need a iterator to get the port number
		int port;
		const int numPins(Ports.GetNumPins());
		utl_IPinML iPorts = UTL_GetInternalPinML(Ports);

		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			RF_SOURCE_SETUP_MODE toneMode = ToneMode;
			RF_ADJACENT_PORT_MODULE adjPort = AdjPort;      
			calFactorList calValue(1, *calIter);

			//Call set to store cal value in the map
			// fmap PrimaryRefPathGain[RF_MAX_NUM_PORTS][RF_MAX_NUM_TONES][RF_MAX_NUM_GEN][RF_MAX_NUM_OPTIONS];
			myCalDataObject->Set(FactorType, channel, toneMode, *genIter, adjPort, 0, 0, 0, 0, *freqIter, calValue);
		}//piter

	}

	// Stage 2 - SecondayRefPathGain:  // Stage 4 Input Circuit Path Relative Gain:
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports, const RFSrcPathS Path,  const FloatM1D Frequency, const RFSourceSetupModeS ToneMode, const RFGeneratorM1D Generator, const RFAdjacentPortModuleS AdjPortMod, const FloatM1D CalValue)
	{

		utl_IPinMLIter piter;
		utl_IREnumM1DIter     genIter  (Generator, piter);
		utl_IRFloatM1DIter    calIter  (CalValue, piter);
		utl_IRFloatM1DIter    freqIter (Frequency, piter);

		// I need a iterator to get the port number
		int port;
		const int numPins(Ports.GetNumPins());
		utl_IPinML iPorts = UTL_GetInternalPinML(Ports);
		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			RF_SRC_PATH path = Path;  
			RF_SOURCE_SETUP_MODE toneMode = ToneMode; 
			RF_ADJACENT_PORT_MODULE adjPort = AdjPortMod; 
			calFactorList calValue(1, *calIter);

			//Call set to store cal value in the map
			// fmap SecondayRefPathRelativeGainCW[RF_MAX_NUM_PORTS][RF_SRC_PATH_NUM][RF_MAX_NUM_TONES][RF_MAX_NUM_GEN][RF_MAX_NUM_OPTIONS];
			// fmap SecondayRefPathRelativeGain2Tone[RF_MAX_NUM_PORTS][RF_SRC_PATH_NUM][RF_MAX_NUM_TONES][RF_MAX_NUM_GEN][RF_MAX_NUM_OPTIONS];
			// fmap PAInputCircuitPathRelativeGainCW[RF_MAX_NUM_PORTS][RF_SRC_PATH_NUM][RF_MAX_NUM_TONES][RF_MAX_NUM_GEN][RF_MAX_NUM_OPTIONS];
			// fmap PAInputCircuitPathRelativeGain2Tone[RF_MAX_NUM_PORTS][RF_SRC_PATH_NUM][RF_MAX_NUM_TONES][RF_MAX_NUM_GEN][RF_MAX_NUM_OPTIONS];
			myCalDataObject->Set(FactorType, channel, path, toneMode, *genIter, adjPort, 0, 0, 0, *freqIter, calValue);
		}//piter

	}



	// Stage 3 - Output DSA Relative Gain:  See Noise Source below for this API


	// Stage 4 Input Circuit Path Relative Gain:  See Stage 2 for this one
	// void Set(RFFactorTypeS FactorType, PinML Ports, RFSrcPathS Path,  FloatM1D Frequency, RFToneS ToneMode, RFGeneratorM1D Generator, FloatM1D CalValue){}

	// Stage 5 PowerAmplifierRelativeGain:
	// Here is a new set function where the calibration will pass the PAGainCode values in the FloatM2D 
	static const unsigned short RF_STAGE_5_NUM_LEVELS  = 7;
	static const float RF_STAGE_5_LEVELS[] = {-10.0, -5.0, -2.0, 1.0, 4.0, 7.0, 10.0};
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const RFModuleS PortModule,  const RFBrickS BrickNum, const FloatS Level, const FloatS Frequency, const FloatS1D CalValues)
	{
		RF_BRICK RFBrick = BrickNum;
		RF_MODULE RFPortModule = PortModule;
		const double frequency = Frequency;
		calFactorList calValue;
		for ( int i = 0; i < PA_GAIN_CODE_NUM; i++ )
		{
			calValue.push_back(CalValues[i]);
		}//loop through the different factors being passed in

		// find level index
		unsigned short level_index;
		for (level_index = 1 ; level_index <= RF_STAGE_5_NUM_LEVELS ; level_index++)
			if ((double)Level == RF_STAGE_5_LEVELS[level_index-1])
				break;
		if( level_index > RF_STAGE_5_NUM_LEVELS ) level_index = RF_STAGE_5_NUM_LEVELS;

		// Call set to store cal value in the map
		// fmap PowerAmplifierRelativeGain[RF_MAX_NUM_PORT_MODULES][RF_BRICK][PA_GAIN_CODE_NUM];
		myCalDataObject->Set(FactorType, RFPortModule, BrickNum, level_index, 0, 0, 0, 0, 0, frequency, calValue);
	}


	// ScalarMeasureIncidentCouplerPathGain[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM/*we only use 8-10*/];
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const FloatM1D Frequency, const FloatM1D CalValue)
	{
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter    freqIter (Frequency, piter);
		utl_IRFloatM1DIter    calIter  (CalValue, piter);
		// I need a iterator to get the port number
		int port;
		const int numPins(Ports.GetNumPins());
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		RF_RCV_PATH path = Path;  
		for ( piter = iPin.Begin();  !piter.End(); piter++ )
		{
			SITE site = (*piter).GetSite();
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx = (*piter).GetPinIndex();

			calFactorList calValue(1, *calIter);

			if ( 0 )
			{

				cout << "  From vector calValue size = " <<calValue.size();
				calFactorList::const_iterator p1;
				cout << "  inside noise set calValue = " ;
				for ( p1 = calValue.begin(); p1 != calValue.end(); p1++ )
					cout  << *p1 <<"  "   ;
				cout << endl;
				cout << " call set Factor type = " << FactorType << "  chan = "<< channel <<  " Path = " << Path << " Freq = " << *freqIter << endl;
			}
			// Call set to store cal value in the map
			// ScalarMeasureIncidentCouplerPathGain[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM/*we only use 8-10*/];
			myCalDataObject->Set(FactorType, channel, Path , 0, 0, 0, 0, 0, 0, *freqIter, calValue);

		}//piter
	}

	// -----------------------------------
	// Get function for above set
	// -----------------------------------
	FloatM1D UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const FloatM1D Frequency )
	{
		const int numPins(Ports.GetNumPins());
		FloatM1D CalValues(numPins,1);
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter freqIter (Frequency, piter);
		utl_IRWFloatM1DIter calFactorIter (CalValues, piter);
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		RF_RCV_PATH path = Path;  
		FACTOR_TYPE* calFactor;

		for ( piter = iPin.Begin();  !piter.End(); piter++ )
		{
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			// vector<double>& Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const double Frequency);
			// ScalarMeasureIncidentCouplerPathGain[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM/*we only use 8-10*/];
			calFactor = Get(FactorType, channel, path, 0, 0, 0, 0, 0, 0, *freqIter); 
			for (short i = 0 ; i < cal.NumValues(FactorType); i++)
			{
				*calFactorIter = calFactor[i];
			}
		}
		return CalValues;
	}


	// ------------------------------------------------------------------
	// Measure Calibration factors
	// ------------------------------------------------------------------
	// 	
	//Set functions for RF Meas cal - Gain and offset:
	// 	CalValues[0] = RF32_SCALAR_MEASURE_RF_PATH_GAIN  
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const RFPortDiscriminatorS Discriminator, const FloatM1D Frequency, const FloatM1D CalValue)
	{
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter    freqIter (Frequency, piter);
		utl_IRFloatM1DIter    calIter  (CalValue, piter);
		// I need a iterator to get the port number
		int port;
		const int numPins(Ports.GetNumPins());
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		RF_RCV_PATH path = Path;  
		RF_PORT_DISCRIMINATOR discriminator = Discriminator;
		for ( piter = iPin.Begin();  !piter.End(); piter++ )
		{
			SITE site = (*piter).GetSite();
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx = (*piter).GetPinIndex();

			calFactorList calValue(1, *calIter);

			if ( 0 )
			{

				cout << "  From vector calValue size = " <<calValue.size();
				calFactorList::const_iterator p1;
				cout << "  inside noise set calValue = " ;
				for ( p1 = calValue.begin(); p1 != calValue.end(); p1++ )
					cout  << *p1 <<"  "   ;
				cout << endl;
				cout << " call set Factor type = " << FactorType << "  chan = "<< channel <<  " Path = " << Path <<" discriminator = "  <<discriminator << " Freq = " << *freqIter << endl;
			}
			// Call set to store cal value in the map
			// fmap ScalarMeasurePathGain[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM][RF_PORT_DISCRIMINATOR_NUM];
			myCalDataObject->Set(FactorType, channel, Path ,discriminator , 0, 0, 0, 0, 0, *freqIter, calValue);

		}//piter
	}


	// -----------------------------------
	// Get function for above set
	// -----------------------------------
	FloatM1D UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const RFPortDiscriminatorS Discriminator, const FloatM1D Frequency )
	{
		const int numPins(Ports.GetNumPins());
		FloatM1D CalValues(numPins,1);
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter    freqIter (Frequency, piter);
		utl_IRWFloatM1DIter    calFactorIter (CalValues, piter);
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		RF_RCV_PATH path = Path;  
		RF_PORT_DISCRIMINATOR discriminator = Discriminator;

		for ( piter = iPin.Begin();  !piter.End(); piter++ )
		{
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			// vector<double>& Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const double Frequency);
			// fmap ScalarMeasurePathGain[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM][RF_PORT_DISCRIMINATOR_NUM];
			FACTOR_TYPE* calFactor = Get(FactorType, channel, path, discriminator, 0, 0, 0, 0, 0, *freqIter); 
			for (short i = 0 ; i < cal.NumValues(FactorType); i++)
			{
				if ( DEBUG_MODE )
					cout << calFactor[i] << endl;
				*calFactorIter = calFactor[i];
			}
		}
		return CalValues;
	}



	// Set functions for IF CW cal IFDSADeltaGain:
	// void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFDSAS DSACode, const RFPortFilterS Filter, const FloatS CalValue);
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFDSAS DSACode, const RFPortFilterS Filter, const FloatS CalValue)
	{
		RF_MODULE RFPortModule = PortModule;
		RF_BRICK RFBrick = BrickNum;
		RF_PORT_DIPLEXER diplexer = Diplexer;
		RF_DSA dsaCode = DSACode;
		RF_PORT_FILTER filter = Filter;

		calFactorList calValue(1, CalValue);

		// fmap ScalarMeasureIFDSADeltaGain[RF_MAX_NUM_PORT_MODULES][RF_BRICK][RF_PORT_DIPLEXER_NUM][RF_MAX_NUM_DSAS][RF_PORT_FILTER_NUM];  //NO FREQUENCY
		myCalDataObject->Set(FactorType, RFPortModule, RFBrick, diplexer , dsaCode, filter, 0, 0, 0, 0.0, calValue);


	}


	// Set functions for IF CW cal IFDigitizeDeltaGain:
	// void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const PinML DigitizerPin, const FloatS CalValue);
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const RFModuleS PortModule, const RFBrickS BrickNum, const RFIFAmpSelectionS Amp,  const PinML DigitizerPin, const FloatS SampleFrequency, const FloatS CalValue)
	{
		RF_MODULE RFPortModule = PortModule;
		RF_BRICK RFBrick = BrickNum;
		RF_IF_AMP_SELECTION ampSel = Amp;
		calFactorList calValue;
		utl_IPinMLIter digpiter;
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		for ( digpiter = idigPin.Begin();  !digpiter.End();  digpiter++ )
		{
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);
			//fmap ScalarMeasureIFDigitizeDeltaGain[RF_MAX_NUM_PORT_MODULES][RF_BRICK_NUM][RF_DIG_INSTANCE_NUM];  // no frequency
			if (SampleFrequency <= 250e6)
			{
				calValue.push_back(CalValue);
				calValue.push_back(0.0);
			}
			else
			{
				double* cf = myCalDataObject->Get(FactorType, RFPortModule, RFBrick, ampSel, digIndex, 0, 0, 0, 0, 0.0);
				calValue.push_back(cf[0]);
				calValue.push_back(CalValue);
			}
			myCalDataObject->Set(FactorType, RFPortModule, RFBrick, ampSel, digIndex, 0, 0, 0, 0, 0.0, calValue);
		}
	}


	// Set functions for IF Freq Response cal  IFFreqResponseDeltaGain:
	// void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFPortFilterS Filter, const PinML DigitizerPin, const FloatS IFrequency, const FloatS CalValue);
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer,  const RFPortFilterS Filter, 
															const RFIFAmpSelectionS Amp,  const PinML DigitizerPin, const FloatS FilterFrequency, const FloatS SampleFrequency, const FloatS IFrequency, const FloatS CalValue)
	{
		RF_PORT_FILTER filter = Filter;
		RF_PORT_DIPLEXER diplexer = Diplexer;
		RF_MODULE RFPortModule = PortModule;
		RF_BRICK RFBrick = BrickNum;
		RF_IF_AMP_SELECTION ampSel = Amp;
		const double frequency = IFrequency;
		calFactorList calValue;

		int dig_filter = (FilterFrequency == 150e6 ? 1 : (FilterFrequency == 300e6 ? 2 : 0));
		utl_IPinMLIter digpiter;
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);

		for ( digpiter = idigPin.Begin(); !digpiter.End(); digpiter++ )
		{
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);
			// fmap ScalarMeasureIFFrequencyResponseDeltaGain[RF_MAX_NUM_PORT_MODULES][RF_BRICK_NUM][RF_PORT_DIPLEXER_NUM][RF_PORT_FILTER_NUM][RF_MAX_NUM_OPTIONS/*ampsel*/][RF_DIG_INSTANCE_NUM]; //IF Freq
			if (SampleFrequency <= 250e6)
			{
				calValue.push_back(CalValue);
				calValue.push_back(0.0);
			}
			else
			{
				double* cf = myCalDataObject->Get(FactorType, PortModule, RFBrick, diplexer, filter,  ampSel, digIndex, dig_filter, 0, frequency);
				calValue.push_back(cf[0]);
				calValue.push_back(CalValue);
			}
			myCalDataObject->Set(FactorType, PortModule, RFBrick, diplexer, filter,  ampSel, digIndex, dig_filter, 0, frequency, calValue);
		}
	}


	//Set functions for IF CW Meas Cal- IF Detector Gain and Offset : (one detector per port module)
	// Stage 0 - InternalDSA4LLSBRelativeGain:
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const FloatS firstFloatValue, const FloatS secondFloatValue)
	{
		//RF_MODULE RFPortModule = PortModule;
		//RF_BRICK RFBrick = BrickNum;
		//calFactorList calValue;
		//calValue.push_back(firstFloatValue);  // gainCalValue
		//calValue.push_back(secondFloatValue);  //offsetCalValue
		// ScalarMeasureIFDetectorGainOffest[RF_MAX_NUM_PORT_MODULES][RF_BRICK]; //gain and offset are stored as a vector
		//myCalDataObject->Set(FactorType, RFPortModule, RFBrick, 0 , 0, 0, 0,  0.0, calValue);
		switch ( FactorType )
		{
			case RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN:
				{
					RF_BRICK RFBrick = BrickNum;
					RF_MODULE RFPortModule = PortModule;
					const double frequency = firstFloatValue;
					calFactorList calValue(1, secondFloatValue);

					//Call set to store cal value in the map
					// fmap InternalDSA4LLSBRelativeGain[RF_MAX_NUM_PORT_MODULES][RF_BRICK];
					myCalDataObject->Set(FactorType, RFPortModule, RFBrick, RF_GENERATOR_1, 0, 0, 0, 0, 0, frequency, calValue);  
					break;
				}
			case RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET:
				{
					RF_MODULE RFPortModule = PortModule;
					RF_BRICK RFBrick = BrickNum;
					calFactorList calValue;
					calValue.push_back(firstFloatValue);  // gainCalValue
					calValue.push_back(secondFloatValue);  //offsetCalValue

					// ScalarMeasureIFDetectorGainOffest[RF_MAX_NUM_PORT_MODULES][RF_BRICK]; //gain and offset are stored as a vector
					myCalDataObject->Set(FactorType, RFPortModule, RFBrick, 0 , 0, 0, 0, 0, 0, 0.0, calValue);
					break;
				}
		}
	}

	//Set functions for IF CW Meas Cal- IF Detector Frequency Response Delta Gain and Offset : (one detector per port module)
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFPortFilterS Filter, const FloatS IFrequency, const FloatS gainCalValue, const FloatS offsetCalValue)
	{
		const double frequency = IFrequency;
		RF_MODULE RFPortModule = PortModule;
		RF_PORT_DIPLEXER diplexer = Diplexer;
		RF_PORT_FILTER filter = Filter;
		RF_BRICK RFBrick = BrickNum;
		calFactorList calValue;
		calValue.push_back(gainCalValue);
		calValue.push_back(offsetCalValue);

		// ScalarMeasureIFDetectorFrequencyResponseDeltaGainOffset[RF_MAX_NUM_PORT_MODULES][RF_BRICK][RF_PORT_DIPLEXER_NUM][RF_PORT_FILTER_NUM];//IF Freq  //gain and offset are stored as a vector
		myCalDataObject->Set(FactorType, RFPortModule, RFBrick, Diplexer , Filter, 0, 0, 0, 0, frequency, calValue);

	}


	// -----------------------------------------------------------------
	// Noise Calibration factors
	// -----------------------------------------------------------------

	// Set functions for Noise Recv cal ENR:
	// 	The calibration factors will be an array
	// 	CalFactorArray[0] = RF32_RECEIVE_NOISE_HOT  
	// 	CalFactorArray[1] = RF32_RECEIVE_NOISE_COLD 
	// 	CalFactorArray[2] = RF32_RECEIVE_NOISE_YCAL
	// 	CalFactorArray[3] = RF32_RECEIVE_NOISE_NFSys
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues)
	{
		utl_IPinMLIter msrpiter, digpiter;
		utl_IRFloatM1DIter    freqIter (Frequency, msrpiter);

		// I need a iterator to get the port number
		int port;
		const int numPins(MsrPorts.GetNumPins());
		utl_IPinML imsrPin = UTL_GetInternalPinML(MsrPorts);
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		for ( msrpiter = imsrPin.Begin(),digpiter = idigPin.Begin();  !msrpiter.End(),!digpiter.End(); msrpiter++, digpiter++ )
		{
			SITE site = (*msrpiter).GetSite();
			unsigned int channel = (*msrpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx = (*msrpiter).GetPinIndex();
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);
			calFactorList calValue;
			for ( int i = 0; i < 4; i++ )
			{
				calValue.push_back(CalValues[site][pinIdx][i]);
			}//loop through the different factors being passed in

			if ( 0 )
			{
				cout << "  From vector calValue size = " <<calValue.size();
				calFactorList::const_iterator p1;
				cout << "  inside noise set calValue = " ;
				for ( p1 = calValue.begin(); p1 != calValue.end(); p1++ )
					cout  << *p1 <<"  "   ;
				cout << endl;
				cout << " call set Factor type = " << FactorType << "  chan = "<< channel <<" digInstance =" << digIndex << " Freq = " << *freqIter << endl;
			}

			// Call set to store cal value in the map
			// fmap NoiseMeasure[RF_MAX_NUM_PORTS][RF_DIG_INSTANCE_NUM];
			myCalDataObject->Set(FactorType, channel, digIndex, 0, 0, 0, 0, 0, 0, *freqIter, calValue);

		}//piter

	}//Set(

	// Noise Source Cal
	// 	The calibration factors will be an array
	// RF32CalObj->Set(RF32_NOISE_SOURCE_AND_MEASURE,    pinSrc,   pinMsr,   Digitizer,     Frequency,     CalFactorArray[5]);
	// CalFactorArray[0] = Noise_Cold_Power_50ohm
	// CalFactorArray[1] = Noise_Hot_Power_50ohm
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML SrcPorts, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues)
	{
//NoiseSource
		utl_IPinMLIter srcpiter, msrpiter, digpiter;
		utl_IRFloatM1DIter    freqIter (Frequency, srcpiter);

		// I need a iterator to get the port number
		int port;
		const int numPins(SrcPorts.GetNumPins());
		utl_IPinML isrcPin = UTL_GetInternalPinML(SrcPorts);
		utl_IPinML imsrPin = UTL_GetInternalPinML(MsrPorts);
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		for ( srcpiter = isrcPin.Begin(), msrpiter = imsrPin.Begin(),digpiter = idigPin.Begin(); !srcpiter.End(), !msrpiter.End(),!digpiter.End();   srcpiter++, msrpiter++, digpiter++ )
		{
			SITE site = (*srcpiter).GetSite();
			unsigned int srcChannel = (*srcpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx     = (*srcpiter).GetPinIndex();
			unsigned int msrChannel = (*msrpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);
			calFactorList calValue;

			//add check to to make sure the user passes in 5 CalValues
			for ( int i = 0; i < 2; i++ )
			{
				calValue.push_back(CalValues[site][pinIdx][i]);
			}//loop through the different factors being passed in
			// Call set to store cal value in the map
			// fmap NoiseSourceAndMeasure[RF_MAX_NUM_PORTS][RF_MAX_NUM_PORTS][RF_DIG_INSTANCE_NUM];
			myCalDataObject->Set(FactorType, srcChannel, msrChannel, digIndex, 0, 0, 0, 0, 0, *freqIter, calValue);
		}//piter

	}

	//  RF32CalObj->Set(RF32_NOISE_SOURCE,    pinSrc,  Frequency,     CalFactorArray[5]);
	// CalFactorArray[0] = RF32_SOURCE_NOISE_ENR_SOURCE_PORT_dB;
	// CalFactorArray[1] = RF32_SOURCE_NOISE_SOURCE_PORT_DSA;   
	// CalFactorArray[2] = SOURCE_NOISE_ENRrx_TC_over_T0;
	// 
	// Stage 3 - Output DSA Relative Gain:
	// fmap OutputDSARelativeGain[RF_MAX_NUM_PORTS];
	// CalFactorArray[1-128] = RF32_OutputDSARelativeGain;
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML SrcPorts, const FloatM1D Frequency, const FloatM2D CalValues)
	{
		utl_IPinMLIter srcpiter;
		utl_IRFloatM1DIter    freqIter (Frequency, srcpiter);

		// I need a iterator to get the port number
		int port;
		const int numPins(SrcPorts.GetNumPins());
		utl_IPinML isrcPin = UTL_GetInternalPinML(SrcPorts);

		for ( srcpiter = isrcPin.Begin(); !srcpiter.End();   srcpiter++ )
		{
			SITE site = (*srcpiter).GetSite();
			unsigned int srcChannel = (*srcpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx     = (*srcpiter).GetPinIndex();

			calFactorList calValue;

			if ( FactorType == RF32_NOISE_SOURCE )
			{
				//add check to to make sure the user passes in 3 CalValues
				for ( int i = 0; i < 3; i++ )
				{
					calValue.push_back(CalValues[site][pinIdx][i]);
				}// loop through the different factors being passed in
				// Call set to store cal value in the map
				// fmap NoiseSource[RF_MAX_NUM_PORTS]; 
				myCalDataObject->Set(FactorType, srcChannel, 0, 0, 0, 0, 0, 0, 0, *freqIter, calValue);
			}
			// both the noise and souce cal have the same parameters for this set function so I was forced to combine them
			if ( FactorType == RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN )
			{

				for ( int i = 0; i < RF_MAX_NUM_DSAS; i++ )
				{
					calValue.push_back(CalValues[site][pinIdx][i]);
				}//loop through the different factors being passed in

				// Call set to store cal value in the map
				// fmap OutputDSARelativeGain[RF_MAX_NUM_PORTS];
				myCalDataObject->Set(FactorType, srcChannel, 0 , 0, 0, 0, 0, 0, 0, *freqIter, calValue);
			}

		}//piter


	}

	// Set functions for Modulation  
	// 	The calibration factors will be  an array
	//  CalFactorArray[0] = RF32_AWG_I_GAIN
	//  CalFactorArray[1] = RF32_AWG_Q_GAIN
	//  CalFactorArray[2] = RF32_AWG_I_OFFSET
	//  CalFactorArray[3] = RF32_AWG_Q_OFFSET
	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports, const RFGeneratorM1D Generator, const RFAwgFilterS AwgFilter, const FloatM1D FrequencyModulation, const FloatM2D CalValues)
	{ 
		utl_IPinMLIter piter;
		utl_IRFloatM1DIter    freqIter (FrequencyModulation, piter);
		utl_IREnumM1DIter     genIter  (Generator, piter);
		RF_AWG_FILTER awgFilter = AwgFilter;
		calFactorList calValue;  


		const int numPins(Ports.GetNumPins());
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);

		for ( piter = iPin.Begin(); !piter.End();   piter++ )
		{
			SITE site = (*piter).GetSite();
			unsigned int srcChannel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx     = (*piter).GetPinIndex();

			//add check to to make sure the user passes in 4 CalValues
			for ( int i = 0; i < 4; i++ )
			{
				calValue.push_back(CalValues[site][pinIdx][i]);
			}//loop through the different factors being passed in
			//Call set to store cal value in the map
			// fmap AWGModulation[RF_MAX_NUM_PORTS][RF_MAX_NUM_GEN][RF_AWG_FILTER_NUM];
			myCalDataObject->Set(FactorType, srcChannel, *genIter, awgFilter, 0, 0, 0, 0, 0, *freqIter, calValue);
		}//piter	  

	}


	// -----------------------------------------------------------------
	// Noise Get Calibration factors
	// -----------------------------------------------------------------

	// RF32CalObj->Set(RF32_NOISE_MEASURE,  ....
	FloatM2D  UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency)
	{
		const int numPins(MsrPorts.GetNumPins());
		utl_IPinMLIter msrpiter, digpiter;
		FloatM2D CalValues(numPins, 4 );
		utl_IRFloatM1DIter    freqIter (Frequency, msrpiter);
		utl_IPinML imsrPin = UTL_GetInternalPinML(MsrPorts);
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		for ( msrpiter = imsrPin.Begin(),digpiter = idigPin.Begin();  !msrpiter.End(),!digpiter.End(); msrpiter++, digpiter++ )
		{
			SITE site = (*msrpiter).GetSite();
			unsigned int channel = (*msrpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx = (*msrpiter).GetPinIndex();
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);

			// fmap NoiseMeasure[RF_MAX_NUM_PORTS][RF_DIG_INSTANCE_NUM];
			FACTOR_TYPE* calFactor = Get(FactorType, channel, digIndex, 0, 0, 0, 0, 0, 0, *freqIter); 
			vector <double>::const_iterator p1;
			for (short i = 0 ; i < cal.NumValues(FactorType); i++)
			{
				if ( DEBUG_MODE )
					cout << calFactor[i] << endl;
				CalValues[site][pinIdx][i] = calFactor[i];
			}
		}
		return CalValues;
	}


	// RF32CalObj->Set(RF32_NOISE_SOURCE_AND_MEASURE,.....
	FloatM2D  UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const PinML SrcPorts, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency)
	{
		const int numPins(SrcPorts.GetNumPins());
		utl_IPinMLIter srcpiter, msrpiter, digpiter;
		FloatM2D CalValues(numPins,2 );
		utl_IPinML isrcPin = UTL_GetInternalPinML(SrcPorts);
		utl_IPinML imsrPin = UTL_GetInternalPinML(MsrPorts);
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		utl_IRFloatM1DIter    freqIter (Frequency, srcpiter);
		for ( srcpiter = isrcPin.Begin(), msrpiter = imsrPin.Begin(),digpiter = idigPin.Begin(); !srcpiter.End(), !msrpiter.End(),!digpiter.End();   srcpiter++, msrpiter++, digpiter++ )
		{
			SITE site = (*srcpiter).GetSite();
			unsigned int srcChannel = (*srcpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx     = (*srcpiter).GetPinIndex();
			unsigned int msrChannel = (*msrpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);


			// fmap NoiseSourceAndMeasure[RF_MAX_NUM_PORTS][RF_MAX_NUM_PORTS][RF_DIG_INSTANCE_NUM];
			FACTOR_TYPE* calFactor = Get(FactorType, srcChannel, msrChannel, digIndex, 0, 0, 0, 0, 0, *freqIter); 
			for (short i = 0 ; i < cal.NumValues(FactorType); i++)
			{
				if ( DEBUG_MODE )
					cout << calFactor[i] << endl;
				CalValues[site][pinIdx][i] = calFactor[i];
			}
		}


		return CalValues;
	}

	// RF32CalObj->Get(RF32_NOISE_SOURCE, ...
	FloatM2D  UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const PinML SrcPorts, const FloatM1D Frequency)
	{
		const int numPins(SrcPorts.GetNumPins());
		FloatM2D CalValues(numPins, 3 );
		utl_IPinMLIter srcpiter;

		utl_IPinML isrcPin = UTL_GetInternalPinML(SrcPorts);
		utl_IRFloatM1DIter    freqIter (Frequency, srcpiter);
		for ( srcpiter = isrcPin.Begin(); !srcpiter.End();   srcpiter++ )
		{
			SITE site = (*srcpiter).GetSite();
			unsigned int srcChannel = (*srcpiter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx     = (*srcpiter).GetPinIndex();

			// fmap NoiseSource[RF_MAX_NUM_PORTS]; 
			FACTOR_TYPE* calFactor = Get(FactorType, srcChannel, 0, 0, 0, 0, 0, 0, 0, *freqIter);  
			for (short i = 0 ; i < cal.NumValues(FactorType); i++)
			{
				if ( DEBUG_MODE )
					cout << calFactor[i] << endl;
				CalValues[site][pinIdx][i] = calFactor[i];
			}
		}

		return CalValues;
	}

	// Get functions for Modulation 
	FloatM2D  UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const PinML Ports, const RFGeneratorM1D Generator, const RFAwgFilterS AwgFilter, const FloatM1D FrequencyModulation)
	{
		const int numPins(Ports.GetNumPins());
		FloatM2D CalValues(numPins, 4 );

		utl_IPinMLIter piter;

		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		utl_IRFloatM1DIter    freqIter (FrequencyModulation, piter);
		utl_IREnumM1DIter     genIter  (Generator, piter);
		RF_AWG_FILTER awgFilter = AwgFilter;

		for ( piter = iPin.Begin(); !piter.End();   piter++ )
		{
			SITE site = (*piter).GetSite();
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx  = (*piter).GetPinIndex();

			// fmap AWGModulation[RF_MAX_NUM_PORTS][RF_MAX_NUM_GEN][RF_AWG_FILTER_NUM]; 
			FACTOR_TYPE* calFactor = Get(FactorType, channel, *genIter, awgFilter, 0, 0, 0, 0, 0, *freqIter);  
			for (short i = 0 ; i < cal.NumValues(FactorType); i++)
			{
				if ( DEBUG_MODE )
					cout << calFactor[i] << endl;
				CalValues[site][pinIdx][i] = calFactor[i];
			}
		}



		return CalValues;
	}






	// -----------------------------------------------------------------
	// Vector Calibration factors
	// -----------------------------------------------------------------
	// Set functions for Vector cal:
	// one port error terms
	// 	RF32_VECTOR_ONE_PORT_ERROR_TERM,
	// 1) CalValues[0] = Directivity, Real
	// 2) CalValues[1] = Directivity, Img
	// 3) CalValues[2] = Port Match, Real
	// 4) CalValues[3] = Port Match, Img
	// 5) CalValues[4] = Reflection Tracking, Real
	// 6) CalValues[5] = Reflection Tracking, Img
	// Keys: Port, RF Measure Range (1/2/3), Generator (1/2/3/4), Generator Mode (Split - one generator sourcing multiple ports or Single - one generator per port), Digitizer, Frequency
	// 	fmap VectorOnePortErrorTerm[RF_MAX_NUM_PORTS][RF_MAX_NUM_PATHS/*we only use 8-10*/][RF_GENERATOR_NUM][RF_MAX_NUM_OPTIONS/*genMode*/][RF_DIG_BOARD_NUM][RF_DIG_BOARD_CHAN_NUM];

	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS MeasureRange, const FloatM1D Frequency, const FloatM2D CalValues)
	{
		utl_IPinMLIter piter, digpiter;
		//utl_IREnumM1DIter     genIter  (Generator, piter);
		utl_IRFloatM1DIter    freqIter (Frequency, piter);

		RF_RCV_PATH path = MeasureRange;
		//RF_RESOURCE_MODE genMode = GenMode;

		// I need a iterator to get the port number
		int port;
		const int numPins(Ports.GetNumPins());
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		//utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		for ( piter = iPin.Begin()/*,digpiter = idigPin.Begin()*/;  !piter.End()/*,!digpiter.End()*/; piter++/*, digpiter++*/ )
		{
			SITE site = (*piter).GetSite();
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx = (*piter).GetPinIndex();
			//int resource = digpiter->GetResource();
			//int digIndex = GetDIGIndexR(resource);

			calFactorList calValue;
			int numCalFactors = 6;
			//if ( FactorType == RF32_VECTOR_TWO_PORT_ERROR_TERM ) numCalFactors = 12;

			for ( int i = 0; i < numCalFactors; i++ )
			{
				calValue.push_back(CalValues[site][pinIdx][i]);
			}//loop through the different factors being passed in

			if ( 0 )
			{
				cout << "  From vector calValue size = " <<calValue.size();
				calFactorList::const_iterator p1;
				cout << "  inside noise set calValue = " ;
				for ( p1 = calValue.begin(); p1 != calValue.end(); p1++ )
					cout  << *p1 <<"  "   ;
				cout << endl;
				cout << " call set Factor type = " << FactorType << "  chan = "<< channel << /*" digIndex= "<< digIndex  <<*/ " Freq = " << *freqIter << endl;
			}
			// Call set to store cal value in the map
			// fmap VectorOnePortErrorTerm[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM/*we only use 8-10*/][RF_GENERATOR_NUM][RF_MAX_NUM_OPTIONS/*genMode*/][RF_DIG_INSTANCE_NUM];
			myCalDataObject->Set(FactorType, channel, path, 0, 0, 0, 0, 0, 0, *freqIter, calValue);  


		}
	} 

    // RF32_SOURCE_GEN_STEP_ERROR
    void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const int gen_id, const double freq, std::vector<double> calFactor)
    {
        myCalDataObject->Set(FactorType, gen_id, 0, 0, 0, 0, 0, 0, 0, freq, calFactor);  
    }

	// two port error terms
	// RF32_VECTOR_TWO_PORT_ERROR_TERM,
	//  1) CalValues[0]  = Port-1 Leakage, Real
	//  2) CalValues[1]  = Port-1 Leakage, Img
	//  3) CalValues[2]  = Port-2 Leakage, Real
	//  4) CalValues[3]  = Port-2 Leakage, Img
	//  5) CalValues[4]  = Port-2 Match w.r.t. Port-1, Real
	//  6) CalValues[5]  = Port-2 Match w.r.t. Port-1, Img
	//  7) CalValues[6]  = Transmission Tracking w.r.t. Port-1, Real
	//  8) CalValues[7]  = Transmission Tracking w.r.t. Port-1, Img
	//  9) CalValues[8]  = Port-1 Match w.r.t. Port-2, Real
	// 10) CalValues[9]  = Port-1 Match w.r.t. Port-2, Img
	// 11) CalValues[10] = Transmission Tracking w.r.t. Port-2, Real
	// 12) CalValues[11] = Transmission Tracking w.r.t. Port-2, Img
	// fmap VectorTwoPortErrorTerm[RF_MAX_NUM_PORTS][RF_MAX_NUM_PATHS/*we only use 8-10*/][RF_GENERATOR_NUM][RF_MAX_NUM_OPTIONS/*genMode*/][RF_DIG_BOARD_NUM][RF_DIG_BOARD_CHAN_NUM];

	void UTL_RF_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const PinML Ports, const PinML Ports2, const RFRcvPathS MeasureRange, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues)
	{
		utl_IPinMLIter piter, piter2, digpiter;
		//utl_IREnumM1DIter     genIter  (Generator, piter);
		utl_IRFloatM1DIter    freqIter (Frequency, piter);

		RF_RCV_PATH path = MeasureRange;
		//RF_RESOURCE_MODE genMode = GenMode;

		// I need a iterator to get the port number
		int port;
		const int numPins(Ports.GetNumPins());
		utl_IPinML iPin = UTL_GetInternalPinML(Ports);
		utl_IPinML iPin2 = UTL_GetInternalPinML(Ports2);
		utl_IPinML idigPin = UTL_GetInternalPinML(DigitizerPin);
		for ( piter = iPin.Begin(), piter2 = iPin2.Begin(), digpiter = idigPin.Begin();  !piter.End()/*,!digpiter.End()*/; piter++, piter2++, digpiter++ )
		{
			SITE site = (*piter).GetSite();
			unsigned int channel = (*piter).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int channel2 = (*piter2).GetBoardChannel(); // GetBoardChannel() gets the port for pin, we do not want the board channel for slot that GetBoardChannel() does
			unsigned int pinIdx = (*piter).GetPinIndex();
			int resource = digpiter->GetResource();
			int digIndex = GetDIGIndexR(resource);

			calFactorList calValue;
			int numCalFactors = 12;

			for ( int i = 0; i < numCalFactors; i++ )
			{
				calValue.push_back(CalValues[site][pinIdx][i]);
			}//loop through the different factors being passed in

			if ( 0 )
			{
				cout << "  From vector calValue size = " <<calValue.size();
				calFactorList::const_iterator p1;
				cout << "  inside noise set calValue = " ;
				for ( p1 = calValue.begin(); p1 != calValue.end(); p1++ )
					cout  << *p1 <<"  "   ;
				cout << endl;
				cout << " call set Factor type = " << FactorType << "  chan = "<< channel << " digIndex= "<< digIndex  << " Freq = " << *freqIter << endl;
			}
			// Call set to store cal value in the map
			// fmap VectorTwoPortErrorTerm[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM/*we only use 8-10*/][RF_GENERATOR_NUM][RF_MAX_NUM_OPTIONS/*genMode*/][RF_DIG_INSTANCE_NUM];
			myCalDataObject->Set(FactorType, channel, channel2, path, digIndex, 0, 0, 0, 0, *freqIter, calValue);  


		}
	} 


	void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS MeasureRange, const RFGeneratorM1D Generator, const RFResourceModeS GenMode, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues)
	{
	}

// ----------------------------------End of Set functions for DCV use ------------------------------------------ //





	// retrieve a calfactor from its map
	FACTOR_TYPE* UTL_RF_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
																			const double Frequency, const bool Interpolate, FACTOR_TYPE* Offset, int* Factors)
	{
		return myCalDataObject->Get(FactorType, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency, Interpolate, Offset, Factors);
	}

// ----------------------------------End of Get functions for calfactors ------------------------------------------ //

	// get pointer to frequency map
	void UTL_RF_CAL_OBJECT::DumpCalfactorMaps()
	{
		myCalDataObject->DumpCalfactorMaps();
	}


	//This function is used by the driver program to create a new calibration object. 
	void UTL_RF_CAL_OBJECT::CreateCalObject(){} 

	//The function  is used by the calibration to load specific data to the Cal Object. The list of ports that the calibration wants 
	//to run or the ports and tests specified by the user CalScope is RunAll, Resume, IncrementalCal.  When the calibration calls 
	//LoadCalScope and passes in the calMode the object will determine the invalid cal factors and if full cal is specified it will 
	//invalidate all cal factors.  If the calibration calls this with resume and we cannot resume this function will return false. The return value can also
	// be false if any other failures occur that would prevent cal from working.
	BoolS UTL_RF_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS calScope, PinML portList, BoolS useServiceFFF, BoolS useDefaultFFF /*, RFFactorTypeS testList*/){ //removed testlist per discussion with Chuck and Denny
		BoolS flag = false; 
		// read in the focus freq information and create the maps for the port lists
		// 
		// 
		switch ( calScope )
		{
			case RF_CALIBRATION_FULL_CAL:
			{
					myCalDataObject->ClearCalData();
					break;
			}
			case RF_CALIBRATION_SMART_CAL:
      {
					flag = fileExist(myCalDataObject->calfilename);
					break;
			}
			case RF_CALIBRATION_RESUME_CAL:
      {
					if ( fileExist(myCalDataObject->calfilename_tmp) )
					{
						myCalDataObject->ReadBinaryCalData( myCalDataObject->calfilename_tmp); //this popluates the maps with the calfactors that were set in the temp Cal file
						flag = true;
					}
					else
						flag = false;  //forces user to select full calibration so they know resume is not an option
					break;
			}
		}

		// Now read the frequency files either user specified or default file
		createFFFMaps( useServiceFFF, useDefaultFFF );

		return flag;
	} 

	// this is were we can specify cal the calmode smart or regular
	//void LoadCalScope(RFCalibrationModeS calScope){}

	//this API is for the calibration to help determine if they can resume a cal
	BoolS UTL_RF_CAL_OBJECT::IsResumeAvailable()
	{ 
		return false;
	}

	//engCalMode is a diag use only option for using parallel measurements or running everything in serial mode. 
	void UTL_RF_CAL_OBJECT::LoadEngineeringCalMode(RFEngineeringCalibrationModeS engCalMode)
  {
    myCalDataObject->CalibrationMode = (RF_ENG_CAL_MODE)engCalMode;
  } 
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RF_CAL_OBJECT::AddExtraRecord()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    void UTL_RF_CAL_OBJECT::addExtraRecord(string name, string value)
    {
        if (name.empty())
        {
            cout << "Invalid name passed to AddExtraRecord!" << endl;
            return;
        }
        cout << "Name passed to AddExtraRecord!" << endl;
        myCalDataObject->extraRecords[name] = value;
    }

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RF_CAL_OBJECT::getExtraRecord()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    string  UTL_RF_CAL_OBJECT::getExtraRecord(string name)
    {
        if (name.empty())
        {
            cout << "Invalid name passed to getExtraRecord!" << endl;
            return("");
        }
		return myCalDataObject->extraRecords[name];
    }

    //Save current calibration object to files.  This is a temporary file that will be used if resume is selected.	 
    void UTL_RF_CAL_OBJECT::Save(BoolS isEndOfTest,  BoolS calPassed, BoolS saveIfCalFails )
    {
        // The set functions will update the array maps and this function will dump the necessary information to the temp calibration file unless the Endoftest is set and 
        // in that case  we can move the file from a temp and save it as  the updated cal file. 
        // if its the end of test we can copy the temp cal into the new file
        char     *customerDir = getenv( "CUSTOMER_DIR" ); 
        const char *testerDir = "/testers/";  
        char     *testerVar   = getenv( "LTX_TESTER" );
        const char *calfileDir  = "/calfiles";
        const char *calfilename_tmp = "/RF32Calibration_Temp";
        const char *calfilename_back = "/RF32Calibration_Backup";
        const char *calfilename_old = "/RF32Calibration.xml";
        const char *calfilename_fail= "/RF32Calibration_Failed";

        std::stringstream stream, streamBak, streamOld, streamFail;
        stream << customerDir << testerDir;
        if( (testerVar == NULL) || (strlen( testerVar ) < 1) )
        {
            stream << " : ";
        }
        else
        {
            stream << testerVar << calfileDir;
            streamBak << stream.str() << calfilename_back;  //creating backup string
            streamOld << stream.str() << calfilename_old;
            streamFail << stream.str() << calfilename_fail;
            stream << calfilename_tmp;
        }
        myCalDataObject->calfilename_tmp = stream.str();
        calfilenameForNewSet = stream.str();
        myCalDataObject->calfilename_back = streamBak.str();
        myCalDataObject->calfilename_fail = streamFail.str();

        //update the tmp calfile  
        myCalDataObject->UpdateBinaryCalData(myCalDataObject->calfilename_tmp); 
        //cout << "myCalDataObject->calfilename_tmp = "<< myCalDataObject->calfilename_tmp <<endl;

        if( isEndOfTest )
        {
            if( calPassed==true || saveIfCalFails==true )
            {
                // backup the calfile if it exists and rename the tmp file to the calfile
                myCalDataObject->calfilename_back = streamBak.str();
                if( fileExist(myCalDataObject->calfilename_tmp) ) // if there is a temp cal file lets save it
                {
                    if( fileExist(myCalDataObject->calfilename) ) // if there is a current cal file back it up
                    {
                        rename(myCalDataObject->calfilename.c_str(), myCalDataObject->calfilename_back.c_str());
                        //cout << "backing up cal file  = "<< myCalDataObject->calfilename_back <<endl;
                    }
 
                    rename(myCalDataObject->calfilename_tmp.c_str(), myCalDataObject->calfilename.c_str()); 
                    //cout << "cal file  = "<< myCalDataObject->calfilename <<endl;
                }
            }
            else // cal failed, but save to a failing file name
            {
                // rename the tmp file to the failing file name and leave the existing calfile alone
                myCalDataObject->calfilename_fail = streamFail.str();
                if( fileExist(myCalDataObject->calfilename_tmp) ) // if there is a temp cal file lets save it to the failing file name
                {
                    rename(myCalDataObject->calfilename_tmp.c_str(), myCalDataObject->calfilename_fail.c_str()); 
                    //cout << "fail cal file  = "<< myCalDataObject->calfilename_fail <<endl;
                }
            }

//            if( getenv("RF32_SAVE_XML_CALFILE") )
//            {
//                myCalDataObject->UpdateCalData(myCalDataObject->calfilename_old);
//                // cout << "myCalDataObject->calfilename_old = "<< myCalDataObject->calfilename_old <<endl;
//
//            }         
        }

        if( getenv("RF32_DEBUG_CALOBJECT") )DumpCalfactorMaps();

    } 


	//Backs up the specified calibration file. This will backup the previous cal file if it was there and make the temporary 
	void UTL_RF_CAL_OBJECT::Backup()
	{
		if ( fileExist(myCalDataObject->calfilename) )
		{
			// myCalDataObject->ReadCalData(myCalDataObject->calfilename);
			//     myCalDataObject->ReadCalData(myCalDataObject->calfilename);
			//			cout << " Creating backup of file" << endl;
			myCalDataObject->UpdateBinaryCalData((myCalDataObject->calfilename + "_bak"));
			myCalDataObject->ClearCalData( );     
		}
		if ( getenv("RF32_DEBUG_CALOBJECT") )DumpCalfactorMaps();

	} 
	//For each factor type the calibration factor will void Set the temperature at which the calibration was taken place.  The //void SetCalFactorContraints allows the calibration to void Set the expiration time and temperature tolerance for a RF Calibration factor //type.	
	void UTL_RF_CAL_OBJECT::SetTemperature(RFFactorTypeS , FloatS temp){} 
	void UTL_RF_CAL_OBJECT::SetCalFactorContraints(RFFactorTypeS , UnsignedM1D expirationTime, UnsignedM1D temperatureTolerance){} 


	int GetPortPair(int sourcePort, int numBricks)
	{
		return sourcePort + (numBricks == 1 ? ((sourcePort + 1) % 4) * 2 - 2 : (sourcePort % 2) * 2 - 1);
	}

	int Get2PortPair(int sourcePort, int option)
	{
		//                           1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32
		int port_pairs[6][32] = { {  3,  4,  1,  2,  7,  8,  5,  6, 11,  9,  9, 11, 15, 13, 13, 15, 19, 20, 17, 18, 23, 24, 21, 22, 27, 25, 25, 27, 31, 29, 29, 31},
								  {  2,  1,  2,  1,  6,  5,  6,  5, 10,  1, 12,  3, 14,  5, 16,  7, 18,  1, 18,  3, 22,  5, 22,  7, 26,  1, 28,  3, 30,  5, 32,  7},
								  {  4,  3,  4,  3,  8,  7,  8,  7,  0,  0,  0,  0,  0,  0,  0,  0, 20, 17, 20, 17, 24, 21, 24, 21,  0, 17,  0, 19,  0, 21,  0, 23},
								  { 10,  0, 12,  0, 14,  0, 16,  0,  0,  0,  0,  0,  0,  0,  0,  0, 26, 19, 28, 19, 30, 23, 32, 23,  0,  0,  0,  0,  0,  0,  0,  0},
								  { 18,  0, 20,  0, 22,  0, 24,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}, 
								  { 26,  0, 28,  0, 30,  0, 32,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}};

		return port_pairs[option-1][sourcePort-1];
	}


	int GetAdjPort(int sourcePort)	//based on the Calibration teams input
	{
		//                    1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32
		int adj_port[32] = { 11, 12,  9, 10, 15, 16, 13, 14,  3,  4,  1,  2,  7,  8,  5,  6, 27, 28, 25, 26, 31, 32, 29, 30, 19, 20, 17, 18, 23, 24, 21, 22};
		return adj_port[sourcePort-1];
	}

//#define DEBUG_MODE true
	int convertStringToSetupMode( string modeFromFreqFile)
	{
		if ( modeFromFreqFile == "RF_SETUP_SOURCE" )
			return 1;
		if ( modeFromFreqFile == "RF_SETUP_MEASURE" )
			return 2;
		if ( modeFromFreqFile == "RF_SETUP_NOISE" )
			return 3;
		if ( modeFromFreqFile == "RF_MEASURE_1PORT_VECTOR" ||  modeFromFreqFile == "RF_SETUP_VECTOR" || modeFromFreqFile == "RF_MEASURE_2PORT_VECTOR")
			return 4;
		if ( modeFromFreqFile == "RF_SETUP_SWEPT")
			return 6;
		return 0;
	}



	bool UTL_RF_CAL_OBJECT::AddToMap ( int Port, double Freq, int mode, int Port2 )
	{
		bool insertedToSet = false;
		fffMapIter mapiter;
		freqIter myfreqIter;
		switch ( mode )
		{
			case 1:	// RF_SETUP_SOURCE and all others
			case 2:	// RF_SETUP_MEASURE
			case 3:	// RF_SETUP_NOISE
			case 4:	// RF_MEASURE_1PORT_VECTOR  
			case 5:	// RF_MEASURE_2PORT_VECTOR
			case 6: // RF_SETUP_SWEPT 1 Port
		    case 7: // RF_SETUP_SWEPT 2 Port

				mapiter = FFFMap[mode-1].find(pair<int,int>(Port,Port2));	// we store i not currentport since that is equal to zero.
				// here we found the port  so lets populate it with the freq

				if ( mapiter != FFFMap[mode-1].end() )
				{
					mapiter->second.insert(Freq);  // we only calibrate in 1MHz resolution so i am removing redundancies here

					//datamapiter->second.push_back(Freq);  // we only calibrate in 1MHz resolution so i am removing redundancies here
					insertedToSet = true;
					if ( DEBUG_MODE ) cout << '\n' << " Port: "    << Port << "  Freq: "<< Freq << "  Mode: "<< mode << (insertedToSet ? " was" : "was not **  " ) << " inserted to list";
				}
				else
				{  //port isnt stored yet so lets do it 
					doubleSet myFreqList;
					myFreqList.insert(Freq);
					insertedToSet = true;
					if ( DEBUG_MODE ) cout << '\n' <<  " Port: "    << Port << "  Freq: "<< Freq << "  Mode: "<< mode << (insertedToSet ? " was" : "was not **  " ) << " inserted to set";
					FFFMap[mode-1][pair<int,int>(Port,Port2)] = myFreqList;  
				}//else

				break;

			default:
				{
					if ( DEBUG_MODE ) cout << "The mode was not valid" << endl;
					break;
				}

		}
		return insertedToSet;
	}

    // Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated
    PinM UTL_RF_CAL_OBJECT::GetGabPin(IntS port)
    {
        StringS newPinName("Slot");
        bool isOdd = port%2 == 1 ? true : false;

        std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
        if( systemType.compare("PHX") == 0 )
        {
            newPinName += isOdd ? "20_" : "21_";
        }
        else
        {
            newPinName += isOdd ? "228_" : "229_";
        }
        StringS pinNameSuffix = "RF_" + port.GetText();
        newPinName += pinNameSuffix;
        PinM gabPin(newPinName);
        return (gabPin);
    }


// ----------------------------------------------------------------------------------------------------------------------------------
//           Support Class to remove redundancies from the Focus Frequency list
// ----------------------------------------------------------------------------------------------------------------------------------

	class is_near
	{
	public:
		bool operator() (double first, double second)
		{ return(fabs(first-second)< 1e6);}
	};

#include <fstream>
#include <ios>
// ----------------------------------------------------------------------------------------------------------------------------------
//           Function to create default focus frequency file if it doesnt exist
// 			     /ltx/testers/<the name of the tester>/calfiles/DEFAULT_RFCALCFG.csv
// ----------------------------------------------------------------------------------------------------------------------------------
  void DefaultFFFileExists()
  {
    const char *testerEnv = getenv("LTX_TESTER");
    if (testerEnv && *testerEnv != '\0')
    {
      std::string defaultFileDest = "/ltx/testers/";
      defaultFileDest += testerEnv;
      defaultFileDest += "/calfiles/DEFAULT_RFCALCFG.csv";
	  
      std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rf32");
      std::string defaultFile = diagTaskPaths[0];
      defaultFile += "/DEFAULT_RFCALCFG.csv";   	  	  
		  
      if (!fileExist(defaultFileDest ))
      {
       // the file doesnt exist lets copy it to the tester.
      std::ifstream infile(defaultFile.c_str(), std::ios_base::binary);
      std::ofstream outfile(defaultFileDest.c_str(), std::ios_base::binary);

      outfile << infile.rdbuf();

      }
    }
            
  }

// ----------------------------------------------------------------------------------------------------------------------------------
//           Function to create service focus frequency file if it doesnt exist
// 			     /ltx/testers/<the name of the tester>/calfiles/SERVICE_RFCALCFG.csv
// ----------------------------------------------------------------------------------------------------------------------------------
    void ServiceFFFileExists()
    {
        const char *testerEnv = getenv("LTX_TESTER");
        if( testerEnv && *testerEnv != '\0' )
        {
            std::string serviceFileDest = "/ltx/testers/";
            serviceFileDest += testerEnv;
            serviceFileDest += "/calfiles/SERVICE_RFCALCFG.csv";
	    
	    std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rf32");
	    std::string serviceFile = diagTaskPaths[0];
	    serviceFile += "/SERVICE_RFCALCFG.csv";    
	    
            if( !fileExist(serviceFileDest ) )
            {
                // the file doesnt exist lets copy it to the tester.
                std::ifstream infile(serviceFile.c_str(), std::ios_base::binary);
                std::ofstream outfile(serviceFileDest.c_str(), std::ios_base::binary);
                outfile << infile.rdbuf();
            }
        }
    }

// ----------------------------------------------------------------------------------------------------------------------------------
//           Function to create all FFFMaps by reading in the FFFfile and parsing the data
// 			 
// ----------------------------------------------------------------------------------------------------------------------------------
	void UTL_RF_CAL_OBJECT::createFFFMaps( BoolS useServiceFFF, BoolS useDefaultFFF )
 {
        // Empty the FFFMaps
        for (unsigned short mode = 1 ; mode <= 5 ; mode++)
            if ( !FFFMap[mode-1].empty() )
                FFFMap[mode-1].clear();

        // Create default focus frequency file if it doesn't exist
        DefaultFFFileExists(); 
    
        // Create service focus frequency file if it doesn't exist
        ServiceFFFileExists();

        // Diagnostics FFFile	
	std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rf32");
	std::string DiagFile = diagTaskPaths[0];
	DiagFile += "/RF32Calibration_RFCALCFG.csv";  
			

        // Service and Default FFFiles
        const char *testerEnv = getenv("LTX_TESTER");
        static const char *ltxTester = "/ltx/testers/";
        string serviceFile = ltxTester; 
        string defaultFile = ltxTester; 
        string defaultFFF = "DEFAULT_RFCALCFG.csv"; 
        if (testerEnv && *testerEnv != '\0')
        {
            serviceFile += testerEnv;
            serviceFile += "/calfiles/SERVICE_RFCALCFG.csv";
            defaultFile += testerEnv;
            defaultFile += "/calfiles/";
            defaultFile += defaultFFF;
        }

        // Read the focused frequency files
		int numFF = 0;
        if( useServiceFFF==false && useDefaultFFF==false )
        {
            // NORMAL USER MODE
            // first read the user focus frequency files.  If no user focus frequency files then read the default focus frequency file.
            numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, defaultFFF.c_str(), true);

            // next read the diagnostic frequencies.  numFF is updated.
            numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, defaultFFF.c_str(), true, DiagFile.c_str());
        }
        else
        {
            // SPECIAL OPTIONS
            bool clearFFDataFirst=true;
            if( useDefaultFFF )
            {
                // first read the default frequencies
                numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, defaultFFF.c_str(), true, defaultFile.c_str(), clearFFDataFirst);

                // next read the diagnostic frequencies.  numFF is updated.
                numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, defaultFFF.c_str(), true, DiagFile.c_str()); 

            }
            if( useServiceFFF )
            {
                // only read the service frequencies.
                numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, defaultFFF.c_str(), true, serviceFile.c_str(), clearFFDataFirst);
            }
        }

        bool DEBUG_FFFMAPS = false;
        if ( getenv("RF32_DEBUG_FFFMAPS") )	DEBUG_FFFMAPS = true;

		if( DEBUG_FFFMAPS) 
    {
		  string thefile = getenv("HOME");
		  thefile += "/FocusFreqFileDump.log";
		  FILE* log = fopen(thefile.c_str(), "w");
      UTLFocusFrequencySupport::DebugDump(log, 0);
      fclose(log);
    }

        // Populate the focus frequency maps with data read from the files      
		for ( int arryIdx = 0 ; arryIdx < numFF; arryIdx++ )
		{
			UTLFocusFrequencySupport::UTLFocusFrequencyStruct *data = UTLFocusFrequencySupport::GetFocusFreqData(arryIdx);
			int currentMode = convertStringToSetupMode(data->mode);
			double freq = data->frequency;

			if ( (freq >= 10e6) && (freq <= 8e9) )	// we only support frequencies betweeen 10MHz and 8GHz
			{
				int removeDecimals = (int)(freq/1e6);
				double freqToStore = (removeDecimals*1e6);
				double freqToStoreForInterpolation = (freqToStore+1e6);
				int currentPort = data->port;
				bool needsInterpolation = ( ((freq-freqToStore) != 0) ? true : false);

				// skip all measure related cals if 'SourceOnly' (ie. LO Generator doesn't exist)
				// skip currentModes RF_SETUP_MEASURE(2), RF_MEASURE_1PORT_VECTOR(4), and RF_MEASURE_2PORT_VECTOR(4), and RF_MEASURE_SWEPT (6)  if 'SourceOnly'
				if ( ( SourceOnly ) 
					 && ( (currentMode == 2) || (currentMode == 4) || (currentMode == 6)) )
					continue;	// skip to next line in csv file

				// skip even ports in single brick systems
				if (currentPort > 0 && currentPort%2 == 0 && NumBricks ==1)
					continue;	// skip to next line in csv file

				// loop all or just the current port
				int port_start = (currentPort ? currentPort : 1);
				int port_end = (currentPort ? currentPort : 32);
				for ( int i = port_start ; i <= port_end; i += (3 - NumBricks) )
				{
					if (currentMode == 6)	//swept measure 1 and 2 port
					{
						//Need to map the specified freq range into pre-defined 200MHz freq bands
						// Bands start at 0 MHz and go to 6000 MHz
						// We will add the center freq for each band used to the FFFMap for this port pair
						double startFreq = data->frequency;
						double stopFreq = data->optStopFrequency;

						//compute start and stop bands, where band 0 = 0 to 199MHz, band 1 = 200MHz to 399MHz, etc.
						unsigned startBand = (unsigned)(startFreq/200e6);
						unsigned stopBand = (unsigned)(stopFreq/200e6);

						//Except for the last band where band 29 = 5800MHz to 6000MHz
						if (stopBand > 29)
						{
							stopBand = 29;
						}

						//printf("Start Freq: %0.3f MHz, Band: %d, Stop Freq: %0.3f MHz, Band: %d\n", startFreq/1e6, startBand, stopFreq/1e6, stopBand);
						for (unsigned band = startBand; band <= stopBand; ++band)
						{
							double centerFreq = (band * 200e6) + 100e6;
							AddToMap(i ,centerFreq, currentMode);
							AddToMap(i ,centerFreq, 1);	// add source cal for center freq
							if (data->optPort != 9999 )
							{
								for (int option = 1 ; option <= 6 ; option++) // two port swept
								{
									int port = Get2PortPair(i, option);
									if( data->optPort != 0 &&  data->optPort != port) continue;     // if the focus freq data for the optional port is not "ALL", do not add all port options 

									if (port != 0 && ((NumBricks == 2) || ((NumBricks == 1) && ((port % 2) != 0))))
									{
										AddToMap(i ,centerFreq, currentMode+1, port);
										if( data->optPort != 0 )    // if the focus freq data for the optional port is not "ALL" we need to add the opposite orientation to the 2-port swept map
											AddToMap(port ,centerFreq, currentMode+1, i);

										AddToMap(port ,centerFreq, currentMode); // requires 1 port swept to be calibrated for optional_port of the 2-port swept
										AddToMap(port ,centerFreq, 1);	// add source cal for center freq
									}
								}
							}
						}
					}
					else
					{
					AddToMap(i ,freqToStore, currentMode);
					if ( needsInterpolation )
						AddToMap(i ,freqToStoreForInterpolation, currentMode);

					if (data->optPort != 9999 )
                    {
                        for (int option = 1 ; option <= 6 ; option++) // two port vector
                        {
                            int port = Get2PortPair(i, option);
                            if( data->optPort != 0 &&  data->optPort != port) continue;     // if the focus freq data for the optional port is not "ALL", do not add all port options 

                            if (port != 0 && ((NumBricks == 2) || ((NumBricks == 1) && ((port % 2) != 0))))
                            {
                                AddToMap(i ,freqToStore, currentMode+1, port);
                                if( data->optPort != 0 )    // if the focus freq data for the optional port is not "ALL" we need to add the opposite orientation to the 2-port vector map
                                    AddToMap(port ,freqToStore, currentMode+1, i);

								AddToMap(port ,freqToStore, currentMode); // requires 1 port vector to be calibrated for optional_port of the 2-port vector
                                if ( needsInterpolation )
                                {
                                    AddToMap(i ,freqToStoreForInterpolation, currentMode+1, port);
                                    if( data->optPort != 0 )    // if the focus freq data for the optional port is not "ALL" we need to interpolate the opposite orientation for the 2-port vector
                                        AddToMap(port ,freqToStoreForInterpolation, currentMode+1, i);

									AddToMap(port ,freqToStoreForInterpolation, currentMode);// requires 1 port vector to be interpolated for optional_port of the 2-port vector

                                }
                            }
                        }
                    }
					if ( currentMode == 2 )
						//  RF_SETUP_MEASURE calfactors require the source to be calibrated so lets call add with the source option
					{
						AddToMap(i ,freqToStore, 1);
						if ( needsInterpolation )
							AddToMap(i ,freqToStoreForInterpolation, 1);
					}
					}

				}//port loop
			} // if(freq => 10e6 && freq => 8e9)  // we only support frequencies betweeen 10MHz and 8GHz
		}//for 

		if ( DEBUG_FFFMAPS )
		{
            freqIter myfreqIter;
			for (unsigned short mode = 1 ; mode <= 7 ; mode++)
				for ( int i = 1; i <= 32; i+=(3-NumBricks) )
				{
					myfreqIter = FFFMap[mode-1][pair<int,int>(i, 0)].begin();
					if (myfreqIter != FFFMap[mode-1][pair<int,int>(i, 0)].end())
					{
						cout << "FFFMap[" << mode << "][" << i << "]";
						for ( ; myfreqIter != FFFMap[mode-1][pair<int,int>(i, 0)].end(); myfreqIter++ )
							cout << " " << *myfreqIter;
						cout <<  endl;
					}
                    if(mode < 5 || mode == 6)
                    {
                        myfreqIter = FFFMap[mode-1][pair<int,int>(i, GetPortPair(i, NumBricks))].begin();
                        if (myfreqIter != FFFMap[mode-1][pair<int,int>(i, GetPortPair(i, NumBricks))].end())
                        {
                            cout << "FFFMap[" << mode << "][" << i << "]";
                            for ( ; myfreqIter != FFFMap[mode-1][pair<int,int>(i, GetPortPair(i, NumBricks))].end(); myfreqIter++ )
                                cout << " " << *myfreqIter;
                            cout <<  endl;
                        }
                    }
                    else   // dump for mode == 5 (2-port vector) or mode == 7 (2-port swept)
                    {
                        for (int option = 1 ; option <= 6 ; option++) // two ports
                        {
                            int port_opt = Get2PortPair(i, option);
                            if (port_opt != 0 && ((NumBricks == 2) || ((NumBricks == 1) && ((port_opt % 2) != 0))))
                            {
                                myfreqIter = FFFMap[mode-1][pair<int,int>(i, port_opt)].begin();
                                if (myfreqIter != FFFMap[mode-1][pair<int,int>(i, port_opt)].end())
                                {
                                    cout << "FFFMap[" << mode << "][" << i << "][" << port_opt << "]";
                                    for ( ; myfreqIter != FFFMap[mode-1][pair<int,int>(i, port_opt)].end(); myfreqIter++ )
                                        cout << " " << *myfreqIter;
                                    cout <<  endl;
                                }
                            }
                        }
                    }
				}
		}
	}//createFFFMaps



    struct Cal2PortGroup
    {
	int A;
	int B;
    };
    struct Cal4PortGroup
    {
	int A;
	int B;
	int C;
	int D;
    };

    struct Cal2PortGroup  PortGroupSized2[16] =       { {  1,  7 }, {  3,  5 }, {  9, 15 }, { 11, 13 }, { 17, 23 }, { 19, 21 }, { 25, 31 }, { 27, 29 }, 
							{  2,  8 }, {  4,  6 }, { 10, 16 }, { 12, 14 }, { 18, 24 }, { 20, 22 }, { 26, 32 }, { 28, 30 }   };

    struct Cal2PortGroup  PortGroupSized2_2Tone[16] = { {  1,  8 }, {  2,  7 }, {  3,  6 }, {  4,  5 }, {  9, 16 }, { 10, 15 }, { 11, 14 }, { 12, 13 }, 
							{ 17, 24 }, { 18, 23 }, { 19, 22 }, { 20, 21 }, { 25, 32 }, { 26, 31 }, { 27, 30 }, { 28, 29 }   };

    struct Cal4PortGroup  PortGroupSized4[8] =        { {  1,  2,  7,  8 }, {  3,  4,  5,  6 }, {  9, 10, 15, 16 }, { 11, 12, 13, 14 }, 
							{ 17, 18, 23, 24 }, { 19, 20, 21, 22 }, { 25, 26, 31, 32 }, { 27, 28, 29, 30 } };

    
    struct Cal2PortGroup GetCal2PortGroup(int index, RFSetupModeS Mode)  
    {
	if ( RF_SOURCE_2TONE == Mode ) 
	    return PortGroupSized2_2Tone[index];
	else
	    return PortGroupSized2[index];
    }

    struct Cal4PortGroup GetCal4PortGroup(int index)  
    {
	return PortGroupSized4[index];
    }

    unsigned short GetMaxPortGroupSize (RFSetupModeS Mode, unsigned short numBricks, unsigned short numGenerators, unsigned short numDIGChans, RFAutoCalConnectModeS CalLoadboardMode, RFResourceModeS GenMode)
    {
	unsigned short groupSize = 1;

	//
	// Assumed for now RF_GEN_PER_PORT 
	//
	if ( RF_GEN_PER_PORT == GenMode )
	{
	    if ( 1 == numBricks )
	    {
		switch (numGenerators)
		{
		    case 1: groupSize = 1; break;
		    case 2: groupSize = 2; break;
		    case 3: groupSize = 1; break;   // this configurations should not exists
		    case 4: groupSize = 1; break;   // this configurations should not exists
		}
	    }
	    else // ( 2 == numBricks )
	    {
		switch (numGenerators)
		{
		    case 1: groupSize = 1; break;
		    case 2: groupSize = 2; break;
		    case 3: groupSize = 2; break; 
		    case 4: groupSize = 4; break; 
		}
	    }
	}

	// for 2 tones, the goupSize is halved for RF_GEN_PER_PORT
	if (groupSize > 1)
	{
	    groupSize = ( RF_SOURCE_2TONE == Mode ) ? (groupSize/2) : (groupSize); 
	}

	// determine AutoCalLoadboard connection limitation
	unsigned short configLimit = 1;
	switch (CalLoadboardMode)
	{
	    case RF_AUTOCAL_NOISE_SOURCE:                                            
	    case RF_AUTOCAL_EXTERNAL_SOURCE: 
		configLimit = 1;                     
		break;
	    case RF_AUTOCAL_POWER_SENSOR:    
		configLimit = 2;                     
		break;
	    case RF_AUTOCAL_OPEN:
	    case RF_AUTOCAL_SHORT:
	    case RF_AUTOCAL_50OHM:
	    case RF_AUTOCAL_75OHM:
		configLimit = (numBricks*2);         
		// we are using digitizer under these connection
		// make sure we don't exceed the digitizer number.
		configLimit = (configLimit > numDIGChans) ? numDIGChans : configLimit;
		break;
	    case RF_AUTOCAL_THRU:                                                    
	    case RF_AUTOCAL_THRU_10DB:       
		configLimit = numBricks;             
		break;      
	}

	// compare groupSize to configLimit; if groupSize is larger, clip to configLimit
	groupSize =  (groupSize > configLimit) ? configLimit : groupSize;

	return groupSize;
    }

// ----------------------------------------------------------------------------------------------------------------------------------
//                                            GetPortList
// 	This function parses the FFFMaps and creates the parallel port / frequecy lists for DCV.  DCV can manually modify the
//  FFFMap using the optional function pointer.  This modification will be done before the parallel algorithm is called
// ----------------------------------------------------------------------------------------------------------------------------------
	//used when the coupler is not available freq < 100MHz this will also allow the caller to specify same freq per port or different per port.
	RFCalPortFreqList*  UTL_RF_CAL_OBJECT::GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode, RFPortListRestrictionS  FreqRestriction,   fffMap (*myFuncPtr)(fffMap myFFFMap))
	{
//                createFFFMaps();
		PinML pins, adjPins, buddyPins;
		char portString[64];
		FloatM1D FreqM1D;
		///doubleList myFreqList;
		doubleSet myFreqList;

		fffMap workingFFFMap;
		fffMap::iterator  myMapIter;
		//fffMap workingFFFMap = SourceFFFMap;  //based on Mode we can select the correct map.

		// TODO: this is a bit of a hack for now - do we need to do this for source, measure, and noise modes?
		if ( Mode == RF_MEASURE_VECTOR )
		{
			if ( CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB )
				workingFFFMap = FFFMap[4]; // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_2PORT_VECTOR
			else
				workingFFFMap = FFFMap[3]; // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_1PORT_VECTOR
		}
		else if ( Mode == RF_SOURCE_NOISE )	  workingFFFMap = FFFMap[2];
		else if ( Mode == RF_MEASURE ) workingFFFMap = FFFMap[1];
		else if ( Mode == RF_MEASURE_SWEPT)
		{
			if ( CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB )
				workingFFFMap = FFFMap[6]; // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_2PORT_SWEPT
			else
				workingFFFMap = FFFMap[5]; // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_1PORT_SWEPT
		}
		else workingFFFMap = FFFMap[0];		 //based on Mode we can select the correct map.  


		//createFFFMaps was called in the constructor.  If the user passes a function pointer otherwise we use the Default maps
		switch ( Mode )
		{
		case RF_SETUP_NONE:
			break;
		default :
			{
				myCalPortFreqList.clear(); 
				if ( !workingFFFMap.empty() )
				{
					if ( myFuncPtr !=NULL )
						//workingFFFMap = myFuncPtr(SourceFFFMap);
						//workingFFFMap = myFuncPtr(FFFMap[0]); 
						// TODO: this is a bit of a hack for now - do we need to do this for source, measure, and noise modes?
						if ( Mode == RF_MEASURE_VECTOR )
						{
							if ( CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB )
								workingFFFMap = myFuncPtr(FFFMap[4]); // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_2PORT_VECTOR
							else
								workingFFFMap = myFuncPtr(FFFMap[3]); // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_1PORT_VECTOR
						}
						else if ( Mode == RF_SOURCE_NOISE )	  workingFFFMap = myFuncPtr(FFFMap[2]);
						else if ( Mode == RF_MEASURE ) workingFFFMap = myFuncPtr(FFFMap[1]);
						else if ( Mode == RF_MEASURE_SWEPT)
						{
							if ( CalLoadboardMode == RF_AUTOCAL_THRU || CalLoadboardMode == RF_AUTOCAL_THRU_10DB )
								workingFFFMap = myFuncPtr(FFFMap[6]); // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_2PORT_SWEPT
							else
								workingFFFMap = myFuncPtr(FFFMap[5]); // based on Mode and RFAutoCalConnectModeS we can select the correct map for RF_MEASURE_1PORT_SWEPT
						}
						else workingFFFMap = myFuncPtr(FFFMap[0]);			 //based on Mode we can select the correct map.

					// determine maxPortGroupSize
					// NOTE: Second parameter to GetMaxPortGroupSize() will eventually be passed in
					//       as an argument to GetPortList(); currently hardcoded to RF_GEN_PER_PORT. 
					//       Resolve() needs to be modified to handle generator options correctly before 
					//       RF_GEN_SPLIT can be used.
					unsigned short maxPortGroupSize = 1;
					if ( myCalDataObject->CalibrationMode == RF_ENG_CAL_SERIAL )
					{
						// serial, so, always one port at a time
						maxPortGroupSize = 1;
					}
					else
					{
						maxPortGroupSize = GetMaxPortGroupSize(Mode, NumBricks, NumGenerators, NumDIGChans, CalLoadboardMode, RF_GEN_PER_PORT);  
					}

					if ( maxPortGroupSize > 1 )
					{
						int i = 0;

						// groups of 2
						if ( maxPortGroupSize == 2 )
						{
							unsigned short numPortPairs = (NumBricks == 1) ? 8 : 16;
							for ( unsigned short idx = 0;  idx < numPortPairs; idx++ )
							{
								struct Cal2PortGroup cal2Ports = GetCal2PortGroup(idx, Mode);
								//sprintf(portString, "RF32_%d+RF32_%d", cal2Ports.A, cal2Ports.B) ;
								//if (  getenv("RF32_DEBUG_GETPORTLIST" ))	cout << "Port: " << portString ;
								//pins = portString;
                                pins =  GetGabPin(cal2Ports.A) + GetGabPin(cal2Ports.B);
								//sprintf(portString, "RF32_%d+RF32_%d", GetPortPair(cal2Ports.A, NumBricks), GetPortPair(cal2Ports.B, NumBricks));
								//if (  getenv("RF32_DEBUG_GETPORTLIST" ))	cout << "     Buddy Port: " << portString << endl;
								//buddyPins = portString;
                                buddyPins =  GetGabPin(GetPortPair(cal2Ports.A, NumBricks)) + GetGabPin(GetPortPair(cal2Ports.B, NumBricks));
								//sprintf(portString, "RF32_%d+RF32_%d", GetAdjPort(cal2Ports.A), GetAdjPort(cal2Ports.B));                 
                                //adjPins = portString;
                                adjPins = GetGabPin(GetAdjPort(cal2Ports.A)) + GetGabPin(GetAdjPort(cal2Ports.B));

								doubleSet            freqSuperSet;
								doubleSet            freqList;
								doubleSet::iterator  myFreqIter;

								freqSuperSet.clear(); 

								for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
								{
									// create superset of freq for ports A & B
									if ( ((*myMapIter).first.first == cal2Ports.A) 
										 || ((*myMapIter).first.first == cal2Ports.B) )
									{
										freqList = (*myMapIter).second;
										for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
										{
											freqSuperSet.insert(*myFreqIter);

										}
									}
								}

								if (freqSuperSet.size())
								{
									FreqM1D.Resize(freqSuperSet.size());
									for ( i = 0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
									{
										FreqM1D[SITE_1][i] = *myFreqIter;
										if (  getenv("RF32_DEBUG_GETPORTLIST" ))		cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << endl;
										i++;
									}

									TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
									myCalPortFreqList.push_back(myStruct);
								}
							}
						}
						else if ( maxPortGroupSize == 4 )
						{
							for ( unsigned short idx = 0;  idx < 8; idx++ )
							{
								struct Cal4PortGroup cal4Ports = GetCal4PortGroup(idx);
								//sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", cal4Ports.A, cal4Ports.B, cal4Ports.C, cal4Ports.D) ;
								//pins = portString;
                                pins =  GetGabPin(cal4Ports.A) + GetGabPin(cal4Ports.B) + GetGabPin(cal4Ports.C) + GetGabPin(cal4Ports.D);
								//if (  getenv("RF32_DEBUG_GETPORTLIST" ))	cout << "Port: "<< portString ;
								//sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", GetPortPair(cal4Ports.A, NumBricks), GetPortPair(cal4Ports.B, NumBricks), GetPortPair(cal4Ports.C, NumBricks), GetPortPair(cal4Ports.D, NumBricks));
								//if (  getenv("RF32_DEBUG_GETPORTLIST" ))	cout << "     Buddy Port: " << portString << endl;
								//buddyPins = portString;
                                buddyPins =  GetGabPin(GetPortPair(cal4Ports.A, NumBricks)) + GetGabPin(GetPortPair(cal4Ports.B, NumBricks)) + GetGabPin(GetPortPair(cal4Ports.C, NumBricks)) + GetGabPin(GetPortPair(cal4Ports.D, NumBricks));
								//sprintf(portString, "RF32_%d+RF32_%d+RF32_%d+RF32_%d", GetAdjPort(cal4Ports.A), GetAdjPort(cal4Ports.B), GetAdjPort(cal4Ports.C), GetAdjPort(cal4Ports.D));
								//adjPins = portString;
                                adjPins = GetGabPin(GetAdjPort(cal4Ports.A)) + GetGabPin(GetAdjPort(cal4Ports.B)) + GetGabPin(GetAdjPort(cal4Ports.C)) + GetGabPin(GetAdjPort(cal4Ports.D));

								doubleSet            freqSuperSet;
								doubleSet            freqList;
								doubleSet::iterator  myFreqIter;

								for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
								{
									// create superset of freq for ports A, B, C & D
									if ( ((*myMapIter).first.first == cal4Ports.A) 
										 || ((*myMapIter).first.first == cal4Ports.B)
										 || ((*myMapIter).first.first == cal4Ports.C) 
										 || ((*myMapIter).first.first == cal4Ports.D) )
									{
										freqList = (*myMapIter).second;
										for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
										{
											freqSuperSet.insert(*myFreqIter);
										}
									}
								}

								if ( freqSuperSet.size() )
								{
									FreqM1D.Resize(freqSuperSet.size());

									for ( i=0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
									{
										FreqM1D[SITE_1][i] = *myFreqIter;
										if (  getenv("RF32_DEBUG_GETPORTLIST" ))	cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << endl;
										i++;
									}

									TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);
									myCalPortFreqList.push_back(myStruct);
								}
							}
						}

					}
					else
					{
						// iterate thru FFFMap
						for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end(); myMapIter++)
						{
							pins =  GetGabPin(myMapIter->first.first);
							if (getenv("RF32_DEBUG_GETPORTLIST"))	cout << "Port: " << pins;
							if (myMapIter->first.second == 0) 
								buddyPins =  GetGabPin(GetPortPair(myMapIter->first.first, NumBricks));
							else 
								buddyPins =  GetGabPin(myMapIter->first.second);
							if (  getenv("RF32_DEBUG_GETPORTLIST" ))	cout << "     Buddy Port: " << buddyPins << endl;
							adjPins =  GetGabPin(GetAdjPort(myMapIter->first.first));

							// now we can convert from a set to a vector to be stored in the TestFreqPortStructure

							//myFreqList = (*myMapIter).second; 
							myFreqList = myMapIter->second; 
							//doubleList::iterator myFreqIter;
							doubleSet::iterator myFreqIter;
							int i = 0;

							if (myFreqList.size())
							{
								FreqM1D.Resize(myFreqList.size());
								//FreqM2D.Resize(myFreqList.size(), 1);
								for (myFreqIter = myFreqList.begin(); myFreqIter != myFreqList.end(); myFreqIter++)
								{
									FreqM1D[SITE_1][i] = *myFreqIter;
									//FreqM2D[SITE_1][i][0] = *doubleCalListIter;
									if (getenv("RF32_DEBUG_GETPORTLIST"))	 cout << "FreqM1D[SITE_1][" << i << "] = " << *myFreqIter << endl;
									i++;
								}

								TestFreqPortStructure myStruct(pins, FreqM1D, buddyPins, adjPins);

								myCalPortFreqList.push_back(myStruct);
							}
						} //mapiter loop
					}
				}//if SourceFFFMap != empty
				break;
			}//default case
		}//switch


		return &myCalPortFreqList;
	}


// ----------------------------------------------------------------------------------------------------------------------------------
//                                            CalData Code
// ----------------------------------------------------------------------------------------------------------------------------------

	class IstreamFile : public Cosmos::XmlParser::InFile 
	{
		std::ifstream _ifile;

	public:
		IstreamFile(const std::string &name): InFile(name), _ifile(name.c_str()) {}
		~IstreamFile() {}
		operator bool() const { return static_cast<bool>(_ifile); }	 // Return true if file is ready to use after open.
		operator std::istream&() { return _ifile;}
		char get() { return _ifile.get();}
		void clear() { _ifile.clear();}
		int rdstate() { return _ifile.rdstate();}
		void putback(char c) { _ifile.putback(c);}
	private:
		IstreamFile(const IstreamFile&);
		IstreamFile &operator=(const IstreamFile&);
	}; 

	class PrivCalFile : public CalData::Container
	{
		virtual ~PrivCalFile() {} // Only deletable by baseclass destroy method.
		const std::string _fname;
	public:
		PrivCalFile(const std::string &n): _fname(n) 
		{

		}

		Cosmos::XmlParser::InFile *openInFile() {
			//return new Cosmos::XmlParser::FullFileBuffer(_fname);
			return new IstreamFile(_fname);
		}

		std::ostream *openOutFile() {
			std::ofstream *ofile(new std::ofstream);
			ofile->clear();
			ofile->open(std::string(_fname).c_str(), std::ios::out);
			return ofile;
		}

	private: // Disallow copies of any kind.
		PrivCalFile(const PrivCalFile&);
		PrivCalFile &operator=(const PrivCalFile&);
	};
	typedef Core::CalFile UseCalFile;




// ----------------------------------------------------------------------------------------------------------------------------------
//                                             RFCalData function definitions
// ----------------------------------------------------------------------------------------------------------------------------------

    // returns a pointer to this object
	RFCalData* RFCalData::GetRFCalData(){  return(Instance ? Instance : Instance = new RFCalData());}

	RFCalData:: ~RFCalData() {
		//needs loops through all the maps and clear them ********
	    ClearCalData();
	};

//----------------------------------------------------------------------------------
//We could either have the portList passed in or in the constructor we could call the inventory function to check what is installed

	RFCalData::RFCalData()
	{
	}

	std::string doubleToString(double myVal)
	{
		std::string myString;
		std::stringstream stream;
		double removedDec = floor(myVal);
		stream  << (unsigned long long)(removedDec) ;	 // we use the floor function to remove decimals
		myString +=  stream.str();
		return myString;
	}


// -----------------------------------------------------------------------------------------------------------------------
//                                                 CalData access
// -----------------------------------------------------------------------------------------------------------------------
	namespace {
		const Cosmos::KeyToken *_calDataKeyNames[NUM_CAL_FACTORS];
		const Cosmos::KeyToken *_calTokData(0);
		const Cosmos::KeyNameToken *_calAttFreq(0);
		const Cosmos::KeyNameToken *_calAttMode(0);

	} //end namespace

	bool RFCalData::ReadBinaryCalData(string calfile)
	{
		LoadingFile = true;
		UTL_CALFILE* f = new UTL_CALFILE (calfile.c_str(), 2, 0, UTL_CALFILE_MODE_READ);
		if (f->GetErrorFlag()) return false;

		Cosmos::CpuTickTime startTime;
		int     keyloop[MAX_NUM_KEYS];
		uint16_t  arr_size;
		double    calfreq;

		const UTL_CALFILE_REC*        rec;
		const UTL_CALFILE_DOUBLE_ARRAY_REC* arr_rec;
		const UTL_CALFILE_UNSIGNED_REC*   uint_rec;

		for ( int cf = 0; cf < NUM_CAL_FACTORS; ++cf )
		{
			if (f->FindScope(cal.Name(cf).c_str()))
			{
				// Loop the mode records (scopes): 
				rec = f->NextRecord();  
				while (rec && rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE_END)
				{
					if (rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE)
					{
						return false;
					}

					// Extract the keyloop from the mode (scope record name):
					const char *modeKey = rec->GetName();
					char c(1);
					memset(keyloop,0,sizeof(keyloop)); // Extract the key values from the mode attribute.
					for (int i(0); c!=0 && i<MAX_NUM_KEYS; ++i) {
						int d(0);
						while (((c = *modeKey++) != 0) && (isdigit(c))) {
							d *= 10;
							d += c-'0';
						}
						keyloop[i] = d;
					}

					// Read the double array records for the current mode:
					rec = f->NextRecord();  
					while (rec && rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE_END)
					{
						if (rec->GetType() != UTL_CALFILE_REC_TYPE_DOUBLE_ARRAY)
						{
							return false;
						}
						arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
						calfreq = strtod(arr_rec->GetName(), NULL); 
						// Stuff the cal data into the Runtime Table. 
						//int freqMult = frequencyMultiplier[cf];
						cal.Add(CAL_KEY((UTL::RF_CALIBRATION_COEFFICIENT_TYPE)cf, keyloop[0], keyloop[1], keyloop[2], keyloop[3], keyloop[4], keyloop[5], keyloop[6], keyloop[7], calfreq), arr_rec->GetArray(arr_size));
						rec = f->NextRecord();
					}
					rec = f->NextRecord();
				}    
			}

		}//for ( int cf = 0

		if (f->FindScope("RF32_SERIAL_NUMBERS"))
		{
			rec = f->NextRecord();	// Get board scope record
			while (rec && rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE_END)
			{
				if (rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE)
					return false;
				std::string name = rec->GetName();
				uint_rec = (const UTL_CALFILE_UNSIGNED_REC*)f->NextRecord(); // Get PN/SN record
				if (uint_rec)
				{
					if (uint_rec->GetType() != UTL_CALFILE_REC_TYPE_UNSIGNED)
					{
						return false;	// board/slot name		PN				SN
					}
					AddBoardSlotToCalMap( name.c_str(), uint_rec->GetName(), uint_rec->GetValue() );
				}
				if (!f->FindEndOfScope())	
				{
					return false;
				}
				rec = f->NextRecord();
			}
		}

        // new calfile has string records for Build/Tester/ any other extra recs user has added
		// Tester and Build are always saved in new cal, load any other records found so they're not
		// lost if incremental cal
    	if (rec = f->FindRecord("Build")) 
        {
            while (rec)
            {
                //if scope, get out of it, global string records only
                if (rec->GetType() == UTL_CALFILE_REC_TYPE_SCOPE)
                {
                    if (!f->FindEndOfScope())    
                    {
                        break;
                    }
                }

                if (rec->GetType() == UTL_CALFILE_REC_TYPE_STRING)
                {
                    const UTL_CALFILE_STRING_REC * strRec = (const UTL_CALFILE_STRING_REC *)rec;
                    string key = strRec->GetName();
                    if (key != "Build" && key != "Tester")
                        extraRecords[key] = strRec->GetValue();
                }
                rec = f->NextRecord();
            }	
        }

		delete f;

		Cosmos::CpuTickTime endTime;


		if ( DEBUG_MODE )
			cout << "Read and process calfile: "<<Cosmos::SecondsValue(endTime.time(startTime)) <<std::endl;
		LoadingFile = false;
		cal.Sort();
		return true;
	}

	bool RFCalData::UpdateBinaryCalData(string calfile, bool usecalboardmap)
	{
		Cosmos::CpuTickTime startTime;

		UTL_CALFILE* f = new UTL_CALFILE (calfile.c_str(), 2, 0, UTL_CALFILE_MODE_WRITE);
		if (f->GetErrorFlag()) return false;



		// Environment Info about how calfile was built
		string buildStr = Cosmos::FileUtil::getTargetName();
		buildStr += " (Id " + Cosmos::FileUtil::getBuildNumber() + ")";
		const char * build = buildStr.c_str();
        if (!f->AddRecord (UTL_CALFILE_STRING_REC("Build", build)))
                return false;

        const char * tester = getenv("LTX_TESTER");
        if (tester)
            if (!f->AddRecord (UTL_CALFILE_STRING_REC("Tester", tester)))
                return false;

        //Now add any other Extra Records passed to the Cal Obj
        for (const auto &curRec : extraRecords)
        {
            if (!f->AddRecord (UTL_CALFILE_STRING_REC(curRec.first.c_str(), curRec.second.c_str())))
                return false;
        }
		// end env info

		char keyBuff[24];
		cal.Sort();
		for (short factor = 0 ; factor < NUM_CAL_FACTORS ; factor++)
		{
			unsigned int elements = cal.Elements((RF_CALIBRATION_COEFFICIENT_TYPE)factor);
			if (elements)
			{
				bool mode_scope_open = false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(cal.Name(factor).c_str())))
					return false;
				string last_keys("");
				for (unsigned int i = 0 ; i < elements ; i++)
				{
					CAL_KEY key = cal.Key((RF_CALIBRATION_COEFFICIENT_TYPE)factor, i);
					string keys = key.Keys(cal.NumKeys(factor));
					if (keys != last_keys)
						if (mode_scope_open)
						{
							if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
								return false;
							mode_scope_open = false;
						}
					unsigned int index = cal.Index((RF_CALIBRATION_COEFFICIENT_TYPE)factor, i);
					if (!mode_scope_open)
					{ 
						if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(keys.c_str())))
							return false;
						mode_scope_open = true;
					}
					if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC(doubleToString(key.Frequency()).c_str(), cal.NumValues(factor), cal.Factors(factor, index))))
						return false;
					last_keys = keys;
				}
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
			}
		}

		if (!f->AddRecord (UTL_CALFILE_SCOPE_REC("RF32_SERIAL_NUMBERS")))
			return false;

		if (usecalboardmap)	 // needed when translating xml to binary
			for ( bdSlotIter bdIter = calBoardSlot.begin(); bdIter != calBoardSlot.end(); bdIter++ )
			{
				if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(bdIter->first.c_str())))	// board name
					return false;
				if (!f->AddRecord (UTL_CALFILE_UNSIGNED_REC(bdIter->second.first.c_str(), bdIter->second.second))) // PN, SN
					return false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
			}
		else
			for ( bdSlotIter bdIter = installedBoardSlot.begin(); bdIter != installedBoardSlot.end(); bdIter++ )
			{
				if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(bdIter->first.c_str())))	// board name
					return false;
				if (!f->AddRecord (UTL_CALFILE_UNSIGNED_REC(bdIter->second.first.c_str(), bdIter->second.second))) // PN, SN
					return false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
			}

		if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
			return false;

		delete f;

		Cosmos::CpuTickTime endTime;
		if ( DEBUG_MODE )
			cout << "Update and save calfile: "<<Cosmos::SecondsValue(endTime.time(startTime)) <<std::endl;

		return true;
	} 



// ----------------------------------------------------------------------------------------------------------------------------------------------------------------
//                                                 ClearCalData
// ----------------------------------------------------------------------------------------------------------------------------------------------------------------


	bool RFCalData::ClearCalData()
	{
		cal.Clear();
		return true;
	} 


	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------    Set  as vector ----------------------------------------------------------
	//--------------------------------------------------------------------------------------------------------------------------------------------------------------------


	// save a calfactor in its map
	//template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
	void RFCalData::Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
											const double Frequency, vector<double>& CalValue, bool append)
	{
		FACTOR_TYPE factors[CalValue.size()];
		for (short i = 0 ; i < CalValue.size() ; i++)
			factors[i] = CalValue[i];
		//int freqMult = cal.GetFreqMultForCalFactor(FactorType);
		//if (DEBUG_MODE) cout << "RFCalData::Set FactorType: "<<FactorType<<" with freqMult: "<<freqMult<<endl;
		cal.Store(CAL_KEY(FactorType, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency), factors, append);
	}

	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------    Set as array  ----------------------------------------------------------
	//--------------------------------------------------------------------------------------------------------------------------------------------------------------------
//here we have a set function to convert from DoubleArray from cosmos to the maps
	void RFCalData::Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
											const double Frequency,  const double FactorsToStore[])
	{
		//int freqMult = cal.GetFreqMultForCalFactor(FactorType);
		//if (DEBUG_MODE) cout << "RFCalData::Set FactorType: "<<FactorType<<" with freqMult: "<<freqMult<<endl;
		cal.Store(CAL_KEY(FactorType, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency), FactorsToStore);
	}

	static vector <double> InvalidCalFactor;
	static vector <double> InterpolatedCalFactor;
	class x
	{
	private:
		double f1;
	public:
		x(const double& f) : f1(f) 
		{
		}

		bool operator () (pair<const double, CalFactorData> elem)
		{
			return elem.first >= f1;
		} 
	};


//--------------------------------Interpolation -----------------------------------------------//

//void phaseUnwrap2pt ( int numFactors, FACTOR_TYPE* inValues1,  FACTOR_TYPE* inValues2, FACTOR_TYPE* outValues)
//{
//// this function operates on two points so we need to re initialize the K vaule inside the loop.  It will loop through 
//// multiple calibration points for example 1 port vector has Directivity, Port Match and Reflection so it will loop 3 times
//
//    for ( long i = 0 ; i < numFactors ; i++ )
//		{
//      int k = 0;
//      int phaseSign;
//			double phaseDelta = inValues2[i] - inValues1[i];
//			phaseSign = int(phaseDelta/fabs(phaseDelta));
//			if (fabs(phaseDelta)>M_PI) k = k-phaseSign;
//			outValues[i] = inValues2[i]+(2.0*M_PI*(double)k);
//    }
//}
//void cartesianToPolar (const FACTOR_TYPE* inValues, int numFactors, FACTOR_TYPE* mag, FACTOR_TYPE* phase)
//{
//    int k = 0;
//		for ( unsigned short i = 0 ; i < numFactors ; i+=2 )
//		{      
//      mag[k] = sqrt((inValues[i] * inValues[i]) + (inValues[i+1] * inValues[i+1]));
//      phase[k] = atan2(inValues[i+1] , inValues[i]);
//      k++;
//    } 
//}




	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------    Get Function    ----------------------------------------------------------
	//--------------------------------------------------------------------------------------------------------------------------------------------------------------------

	// retrieve a calfactor from its map
	FACTOR_TYPE* RFCalData::Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
															const double Frequency, const bool Interpolate, FACTOR_TYPE* Offset, int* Factors)
	{
		//int freqMult = cal.GetFreqMultForCalFactor(FactorType);
		return cal.Get(CAL_KEY(FactorType, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency), Interpolate, Offset, Factors);
	}


	void RFCalData::DumpCalfactorMaps()
	{
		cal.DumpData();
	}
	const std::type_info&  _RF_NOMINAL_CAL_FACTOR = typeid(RF_NOMINAL_CAL_FACTOR);




	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT Methods
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::UTL_CAL_OBJECT()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	UTL_CAL_OBJECT::UTL_CAL_OBJECT(const std::string calObjectName, const int numCalFactors, const int factorTypeEnumOffset): myCalObjectName(calObjectName), myNumCalFactors(numCalFactors), 
		myRFFactorTypeOffset(factorTypeEnumOffset)
	{
		myCalFactorDescriptors.resize(numCalFactors);
	};

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::fileExist()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	bool UTL_CAL_OBJECT::fileExist(const std::string& fileName)
	{
        return UTL::fileExist(fileName);
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::AddExtraRecord()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    void UTL_CAL_OBJECT::addExtraRecord(string name, string value)
    {
        if (name.empty())
        {
            cout << "Invalid name passed to AddExtraRecord!" << endl;
            return;
        }
        
        myCalDataObject->extraRecords[name] = value;
    }

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::getExtraRecord()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    string  UTL_CAL_OBJECT::getExtraRecord(string name)
    {
        if (name.empty())
        {
            cout << "Invalid name passed to getExtraRecord!" << endl;
            return("");
        }
		return myCalDataObject->extraRecords[name];
    }

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::Save()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    void UTL_CAL_OBJECT::Save(BoolS isEndOfTest,  BoolS calPassed, BoolS saveIfCalFails)
    {
        // The set functions will update the array maps and this function will dump the necessary information to the temp calibration file unless the Endoftest is set and 
        // in that case  we can move the file from a temp and save it as  the updated cal file. 
        // if its the end of test we can copy the temp cal into the new file
		char* customerDir = getenv("CUSTOMER_DIR");
		const char* testerDir = "/testers/";
		char* testerVar = getenv("LTX_TESTER");
		const char* calfileDir = "/calfiles";

		std::string tmpString;
		tmpString = "/" + myCalObjectName + "Calibration";
		const char* calfilename = tmpString.c_str();

		std::string tmpString1;
        tmpString1 = "/" + myCalObjectName + "Calibration_Temp";
		const char* calfilename_tmp = tmpString1.c_str();
        
        std::string tmpString2;
        tmpString2 = "/" + myCalObjectName + "Calibration_Backup";
		const char* calfilename_back = tmpString2.c_str();
        
		std::string tmpString3;
        tmpString3 = "/" + myCalObjectName + "Calibration.xml";
		const char* calfilename_old = tmpString3.c_str();
        
		std::string tmpString4;
		tmpString4 = "/" + myCalObjectName + "Calibration_Failed";
		const char* calfilename_fail = tmpString4.c_str();

        char  configPath[ 2048 ];
		char  configPathTmp[ 2048 ];
        char  configPathbak[ 2048 ];
        char  configPathOld[ 2048 ];
        char  configPathFail[ 2048 ];
		strcpy(configPath, customerDir);
		strcat(configPath, testerDir);
		if ((testerVar == NULL) || (strlen(testerVar) < 1))
        {
			strcat(configPath, " : ");
		}
		else
		{
			strcat(configPath, testerVar);
			strcat(configPath, calfileDir);
			strcpy(configPathTmp, configPath);  //creating backup strings
			strcpy(configPathbak, configPath);
			strcpy(configPathOld, configPath);
			strcpy(configPathFail, configPath);

			strcat(configPath, calfilename);
			strcat(configPathTmp, calfilename_tmp);
			strcat(configPathbak, calfilename_back);
			strcat(configPathOld, calfilename_old);
			strcat(configPathFail, calfilename_fail);
        }
        std::stringstream stream, streamTmp, streamBak, streamFail;
        stream  << configPath;
		myCalDataObject->calfilename = stream.str();
		streamTmp  << configPathTmp;
        myCalDataObject->calfilename_tmp = streamTmp.str();
        streamBak  << configPathbak;
        myCalDataObject->calfilename_back = streamBak.str();
        streamFail  << configPathFail;
        myCalDataObject->calfilename_fail = streamFail.str();

        //update the tmp calfile  
        myCalDataObject->UpdateBinaryCalData(myCalDataObject->calfilename_tmp);
		if (DEBUG_MODE)
			cout << "myCalDataObject->calfilename_tmp = " << myCalDataObject->calfilename_tmp << endl;

		if (isEndOfTest)
		{
			if (calPassed == true || saveIfCalFails == true)
            {
                // backup the calfile if it exists and rename the tmp file to the calfile
                myCalDataObject->calfilename_back = streamBak.str();
				if (fileExist(myCalDataObject->calfilename_tmp)) // if there is a temp cal file lets save it
                {
					if (fileExist(myCalDataObject->calfilename)) // if there is a current cal file back it up
                    {
                        rename(myCalDataObject->calfilename.c_str(), myCalDataObject->calfilename_back.c_str());
						if (DEBUG_MODE)
							cout << "backing up cal file  = " << myCalDataObject->calfilename_back << endl;
                    }
 
                    rename(myCalDataObject->calfilename_tmp.c_str(), myCalDataObject->calfilename.c_str()); 
					if (DEBUG_MODE)
						cout << "cal file  = " << myCalDataObject->calfilename << endl;
                }
            }
            else // cal failed, but save to a failing file name
            {
                // rename the tmp file to the failing file name and leave the existing calfile alone
                myCalDataObject->calfilename_fail = streamFail.str();
				if (fileExist(myCalDataObject->calfilename_tmp)) // if there is a temp cal file lets save it to the failing file name
                {
                    rename(myCalDataObject->calfilename_tmp.c_str(), myCalDataObject->calfilename_fail.c_str()); 
					if (DEBUG_MODE)
						cout << "fail cal file  = " << myCalDataObject->calfilename_fail << endl;
                }
            }
        }

		if (getenv("RF32_DEBUG_CALOBJECT")) DumpCalfactorMaps();

    } 

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::Backup()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    void UTL_CAL_OBJECT::Backup()
	{
		if (fileExist(myCalDataObject->calfilename))
		{
			myCalDataObject->UpdateBinaryCalData((myCalDataObject->calfilename + "_bak"));
			myCalDataObject->ClearCalData();
		}
		if (getenv("RF32_DEBUG_CALOBJECT")) DumpCalfactorMaps();
	} 

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::GetCalObjectName()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	std::string UTL_CAL_OBJECT::GetCalObjectName()
	{
		return myCalObjectName;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::GetRFFactorTypeOffset()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	int UTL_CAL_OBJECT::GetRFFactorTypeOffset()
	{
		return myRFFactorTypeOffset;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::GetCalFactorNumValues()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	int UTL_CAL_OBJECT::GetCalFactorNumValues(RFFactorTypeS FactorType)
	{
		int factorIndex = FactorType - myRFFactorTypeOffset;
		if (factorIndex < myNumCalFactors)
			return (myCalFactorDescriptors[factorIndex].numValues);
		return 0;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::Backup()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	int UTL_CAL_OBJECT::GetNumOfKeys(RFFactorTypeS FactorType)
	{
		int factorIndex = FactorType - myRFFactorTypeOffset;
		if (factorIndex < myNumCalFactors)
			return (myCalFactorDescriptors[factorIndex].numOfKeys);
		return 0;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::GetCalFactorName()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	std::string UTL_CAL_OBJECT::GetCalFactorName(RFFactorTypeS FactorType)
	{
		int factorIndex = FactorType - myRFFactorTypeOffset;
		if (factorIndex < myNumCalFactors)
			return myCalFactorDescriptors[factorIndex].name;
		return NULL;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::GetCalFactorDescriptor()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	const CALIBRATION_FACTOR_DESCRIPTOR* UTL_CAL_OBJECT::GetCalFactorDescriptor(RFFactorTypeS FactorType)
	{
		int factorIndex = FactorType - myRFFactorTypeOffset;
		if (factorIndex < myNumCalFactors)
			return ((const CALIBRATION_FACTOR_DESCRIPTOR*)&myCalFactorDescriptors[factorIndex]);
		return NULL;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::GetCalFactorDescriptors()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	const std::vector<CALIBRATION_FACTOR_DESCRIPTOR> UTL_CAL_OBJECT::GetCalFactorDescriptors(void)
	{
		return (const std::vector<CALIBRATION_FACTOR_DESCRIPTOR>)myCalFactorDescriptors;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::LoadEngineeringCalMode()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_OBJECT::LoadEngineeringCalMode(RFEngineeringCalibrationModeS engCalMode)
	{
		myCalDataObject->CalibrationMode = (RF_ENG_CAL_MODE)engCalMode;
	}


	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::IsResumeAvailable()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	BoolS UTL_CAL_OBJECT::IsResumeAvailable() 
	{
		return false;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::Get()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	FACTOR_TYPE* UTL_CAL_OBJECT::Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
					const double Frequency, const bool Interpolate, FACTOR_TYPE* Offset, int* Factors)
	{
		unsigned factorIndex = FactorType - myRFFactorTypeOffset;
		return myCalDataObject->Get(factorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency, Interpolate, Offset, Factors);
	}
    
    // --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::HasFactors()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    bool UTL_CAL_OBJECT::HasFactors(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8,
                         const double Frequency)
    {
        unsigned factorIndex = FactorType - myRFFactorTypeOffset;
		return myCalDataObject->HasFactors(factorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency);
    }
    
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::Set()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
													 const double Frequency, std::vector<double>& CalValue)
	{
		unsigned factorIndex = FactorType - myRFFactorTypeOffset;
		myCalDataObject->Set(factorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency, CalValue);
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::Set()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_OBJECT::Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
													 const double Frequency, const double FactorsToStore[])
	{
		unsigned factorIndex = FactorType - myRFFactorTypeOffset;
		myCalDataObject->Set(factorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency, FactorsToStore);
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECT::DumpCalfactorMaps()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_OBJECT::DumpCalfactorMaps()
	{
		myCalDataObject->DumpCalfactorMaps();
	}




	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECTS_LIST Methods
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // this is necessary here to resolve an "undefined symbol" error
	std::vector<CAL_OBJECT_DESCRIPTOR> UTL_CAL_OBJECTS_LIST::calObjectList;
    
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECTS_LIST::GetCalObject()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    UTL_CAL_OBJECT* UTL_CAL_OBJECTS_LIST::GetCalObject(std::string calObjectName)
    {
		for (std::vector<CAL_OBJECT_DESCRIPTOR>::iterator it = UTL_CAL_OBJECTS_LIST::calObjectList.begin(); it != UTL_CAL_OBJECTS_LIST::calObjectList.end(); ++it)
			if (calObjectName == (*it).name)
                return (*it).pCalObject;
		return 0;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECTS_LIST::GetCalObject()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    void UTL_CAL_OBJECTS_LIST::RegisterCalObject(std::string calObjectName, UTL_CAL_OBJECT* pCalObject)
    {
		// create a new CalObject Descriptor for the CalObject being registered, and add it to our list
        CAL_OBJECT_DESCRIPTOR NewObj;
        NewObj.name = calObjectName;
        NewObj.pCalObject = pCalObject;
        UTL_CAL_OBJECTS_LIST::calObjectList.push_back(NewObj);
    }

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_OBJECTS_LIST::GetCalObject()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_OBJECTS_LIST::DeRegisterCalObject(std::string calObjectName)
	{
		// erase the element (CalObject Descriptor pointer) from the list
		for(std::vector<CAL_OBJECT_DESCRIPTOR>::iterator it = calObjectList.begin(); it != calObjectList.end(); ++it)
			if(calObjectName == (*it).name)
				calObjectList.erase(it);
			}




	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA Methods
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::~UTL_CAL_DATA()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Unlike the RF_CAL_DATA methods that use the global "UTL_CAL_FACTORS cal" object. The UTL_CAL_DATA class has it's own UTL_CAL_FACTORS myCalDataRepository attribute. This allows additional 
	// calibration data  repositories to be created.
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	UTL_CAL_DATA::UTL_CAL_DATA(int numCalFactors, UTL_CAL_OBJECT* calObject, std::string serial_title) : serialTitle(serial_title)
    {
        myNumCalfactors = numCalFactors;
        myCalObjectPtr = calObject;
		for (int i = 0; i < numCalFactors; i++)
        {
            std::string nameStr;
			nameStr = myCalObjectPtr->GetCalFactorName((RFFactorTypeS)(i + myCalObjectPtr->GetRFFactorTypeOffset()));
			myCalDataRepository.AddFactor(UTL_CAL_FACTOR(myCalObjectPtr->GetNumOfKeys((RFFactorTypeS)(i + myCalObjectPtr->GetRFFactorTypeOffset())),                  // # of keys
																									 myCalObjectPtr->GetCalFactorNumValues((RFFactorTypeS)(i + myCalObjectPtr->GetRFFactorTypeOffset())), // # of values
																									 nameStr));						 																																							// name
		}
        
        LoadingFile = false;
		char* customerDir = getenv("CUSTOMER_DIR");
		const char* testerDir = "/testers/";
		char* testerVar = getenv("LTX_TESTER");
		const char* calfileDir = "/calfiles";
		std::string calFileNameBinary = "/" + myCalObjectPtr->GetCalObjectName() + "Calibration";
		std::string calFileNameXML = calFileNameBinary + ".xml";
		const char* calfilename = calFileNameXML.c_str();
		const char* binarycalfilename = calFileNameBinary.c_str();

		char configPath[1024];
		char binaryConfigPath[1024];

		strcpy(configPath, customerDir);
		strcat(configPath, testerDir);

		if ((testerVar == NULL) || (strlen(testerVar) < 1))
		{
			strcat(configPath, " : ");
			strcpy(binaryConfigPath, configPath);

		}
		else
		{
			strcat(configPath, testerVar);
			strcat(configPath, calfileDir);
			strcpy(binaryConfigPath, configPath);

			strcat(configPath, calfilename);
			strcat(binaryConfigPath, binarycalfilename);
		}
		struct stat binstat;
        int binstatres = stat (binaryConfigPath, &binstat);
		if (!binstatres)
			ReadBinaryCalData(binaryConfigPath);
	}; 
        
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::~UTL_CAL_DATA()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    UTL_CAL_DATA::~UTL_CAL_DATA()
    {
	    ClearCalData();
    };

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::ReadBinaryCalData()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	bool UTL_CAL_DATA::ReadBinaryCalData(string calfile)
	{
		LoadingFile = true;
		UTL_CALFILE* f = new UTL_CALFILE (calfile.c_str(), 2, 0, UTL_CALFILE_MODE_READ);
		if (f->GetErrorFlag()) return false;

		Cosmos::CpuTickTime startTime;
		int     keyloop[MAX_NUM_KEYS];
		uint16_t  arr_size;
		double    calfreq;

		const UTL_CALFILE_REC*        rec;
		const UTL_CALFILE_DOUBLE_ARRAY_REC* arr_rec;
		const UTL_CALFILE_UNSIGNED_REC*   uint_rec;

		for ( int cf = 0; cf < myNumCalfactors; ++cf )
		{
			if (f->FindScope(myCalDataRepository.Name(cf).c_str()))
			{
				// Loop the mode records (scopes): 
				rec = f->NextRecord();  
				while (rec && rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE_END)
				{
					if (rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE)
					{
						return false;
					}

					// Extract the keyloop from the mode (scope record name):
					const char *modeKey = rec->GetName();
					char c(1);
					memset(keyloop,0,sizeof(keyloop)); // Extract the key values from the mode attribute.
					for (int i(0); c!=0 && i<MAX_NUM_KEYS; ++i) {
						int d(0);
						while (((c = *modeKey++) != 0) && (isdigit(c))) {
							d *= 10;
							d += c-'0';
						}
						keyloop[i] = d;
					}

					// Read the double array records for the current mode:
					rec = f->NextRecord();  
					while (rec && rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE_END)
					{
						if (rec->GetType() != UTL_CALFILE_REC_TYPE_DOUBLE_ARRAY)
						{
							return false;
						}
						arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
						calfreq = strtod(arr_rec->GetName(), NULL); 
						// Stuff the cal data into the Runtime Table. 
						//int freqMult = myCalDataRepository.GetFreqMultForCalFactor(cf);
						myCalDataRepository.Add(CAL_KEY((UTL::RF_CALIBRATION_COEFFICIENT_TYPE)cf, keyloop[0], keyloop[1], keyloop[2], keyloop[3], keyloop[4], keyloop[5], keyloop[6], keyloop[7], calfreq), 
																		arr_rec->GetArray(arr_size));
						rec = f->NextRecord();
					}
					rec = f->NextRecord();
				}    
			}

		}//for ( int cf = 0

		if (f->FindScope(serialTitle.c_str()))
		{
			rec = f->NextRecord();	// Get board scope record
			while (rec && rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE_END)
			{
				if (rec->GetType() != UTL_CALFILE_REC_TYPE_SCOPE)
					return false;
				std::string name = rec->GetName();
				uint_rec = (const UTL_CALFILE_UNSIGNED_REC*)f->NextRecord(); // Get PN/SN record
				if (uint_rec)
				{
					if (uint_rec->GetType() != UTL_CALFILE_REC_TYPE_UNSIGNED)
					{
						return false;	// board/slot name		PN				SN
					}
					AddBoardSlotToCalMap( name.c_str(), uint_rec->GetName(), uint_rec->GetValue() );
				}
				if (!f->FindEndOfScope())	
				{
					return false;
				}
				rec = f->NextRecord();
			}
		}
		
		// new calfile has string records for Build/Tester/ any other extra recs user has added
		// Tester and Build are always saved in new cal, load any other records found so they're not
		// lost if incremental cal
    		if (rec = f->FindRecord("Build")) 
        {
            while (rec)
            {
                //if scope, get out of it, global string records only
                if (rec->GetType() == UTL_CALFILE_REC_TYPE_SCOPE)
                {
                    if (!f->FindEndOfScope())    
                    {
                        break;
                    }
                }

                if (rec->GetType() == UTL_CALFILE_REC_TYPE_STRING)
                {
                    const UTL_CALFILE_STRING_REC * strRec = (const UTL_CALFILE_STRING_REC *)rec;
                    string key = strRec->GetName();
                    if (key != "Build" && key != "Tester")
                        extraRecords[key] = strRec->GetValue();
                }
                rec = f->NextRecord();
            }	
        }

		delete f;

		Cosmos::CpuTickTime endTime; 

		if ( DEBUG_MODE )
			cout << "Read and process calfile: "<<Cosmos::SecondsValue(endTime.time(startTime)) <<std::endl;
		LoadingFile = false;
		myCalDataRepository.Sort();
		return true;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::UpdateBinaryCalData()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	bool UTL_CAL_DATA::UpdateBinaryCalData(string calfile, bool usecalboardmap)
	{
		Cosmos::CpuTickTime startTime;

		UTL_CALFILE* f = new UTL_CALFILE (calfile.c_str(), 2, 0, UTL_CALFILE_MODE_WRITE);
		if (f->GetErrorFlag()) return false;

		// Environment Info about how calfile was built
		string buildStr = Cosmos::FileUtil::getTargetName();
		buildStr += " (Id " + Cosmos::FileUtil::getBuildNumber() + ")";
		const char * build = buildStr.c_str();
        if (!f->AddRecord (UTL_CALFILE_STRING_REC("Build", build)))
                return false;

        const char * tester = getenv("LTX_TESTER");
        if (tester)
            if (!f->AddRecord (UTL_CALFILE_STRING_REC("Tester", tester)))
                return false;

        //Now add any other Extra Records passed to the Cal Obj
        for (const auto &curRec : extraRecords)
        {
            if (!f->AddRecord (UTL_CALFILE_STRING_REC(curRec.first.c_str(), curRec.second.c_str())))
                return false;
        }
		// end env info

		char keyBuff[24];
		myCalDataRepository.Sort();
		for (short factor = 0 ; factor < myNumCalfactors ; factor++)
		{
			unsigned int elements = myCalDataRepository.Elements((RF_CALIBRATION_COEFFICIENT_TYPE)factor);
			if (elements)
			{
				bool mode_scope_open = false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(myCalDataRepository.Name(factor).c_str())))
					return false;
				string last_keys("");
				for (unsigned int i = 0 ; i < elements ; i++)
				{
					CAL_KEY key = myCalDataRepository.Key((RF_CALIBRATION_COEFFICIENT_TYPE)factor, i);
					string keys = key.Keys(myCalDataRepository.NumKeys(factor));
					if (keys != last_keys)
						if (mode_scope_open)
						{
							if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
								return false;
							mode_scope_open = false;
						}
					unsigned int index = myCalDataRepository.Index((RF_CALIBRATION_COEFFICIENT_TYPE)factor, i);
					if (!mode_scope_open)
					{ 
						if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(keys.c_str())))
							return false;
						mode_scope_open = true;
					}
					if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC(doubleToString(key.Frequency()).c_str(), myCalDataRepository.NumValues(factor), myCalDataRepository.Factors(factor, index))))
						return false;
					last_keys = keys;
				}
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
			}
		}

		if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(serialTitle.c_str())))
			return false;

		if (usecalboardmap)	 // needed when translating xml to binary
			for ( bdSlotIter bdIter = calBoardSlot.begin(); bdIter != calBoardSlot.end(); bdIter++ )
			{
				if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(bdIter->first.c_str())))	// board name
					return false;
				if (!f->AddRecord (UTL_CALFILE_UNSIGNED_REC(bdIter->second.first.c_str(), bdIter->second.second))) // PN, SN
					return false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
			}
		else
			for ( bdSlotIter bdIter = installedBoardSlot.begin(); bdIter != installedBoardSlot.end(); bdIter++ )
			{
				if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(bdIter->first.c_str())))	// board name
					return false;
				if (!f->AddRecord (UTL_CALFILE_UNSIGNED_REC(bdIter->second.first.c_str(), bdIter->second.second))) // PN, SN
					return false;
				if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
					return false;
			}

		if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC("")))
			return false;

		delete f;

		Cosmos::CpuTickTime endTime;
		if ( DEBUG_MODE )
			cout << "Updated and saved calfile: "<<calfile<<" in "<<Cosmos::SecondsValue(endTime.time(startTime)) <<" seconds."<<std::endl;

		return true;
	} 

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::ClearCalData()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	bool UTL_CAL_DATA::ClearCalData()
	{
		myCalDataRepository.Clear();
		extraRecords.clear();
		return true;
	} 

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::Set() - vector version
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_DATA::Set(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, const double Frequency,
												 vector<double>& CalValue)
	{
		FACTOR_TYPE factors[CalValue.size()];
		for (short i = 0 ; i < CalValue.size() ; i++)
			factors[i] = CalValue[i];
		myCalDataRepository.Store(CAL_KEY((RFFactorTypeS)FactorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency), factors);
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::Set() - double array version
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_DATA::Set(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, const double Frequency,  
												 const double FactorsToStore[])
	{
		myCalDataRepository.Store(CAL_KEY((RFFactorTypeS)FactorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency), FactorsToStore);
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::Get()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	FACTOR_TYPE* UTL_CAL_DATA::Get(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
					const double Frequency, const bool Interpolate, FACTOR_TYPE* Offset, int* Factors)
	{
		return myCalDataRepository.Get(CAL_KEY((RFFactorTypeS)FactorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency), Interpolate, Offset, Factors);
	}
	
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::HasFactors()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	bool UTL_CAL_DATA::HasFactors(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
				                 const double Frequency)
	{
        return myCalDataRepository.HasFactors(CAL_KEY((RFFactorTypeS)FactorIndex, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency));
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::DumpCalfactorMaps()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	void UTL_CAL_DATA::DumpCalfactorMaps()
	{
		myCalDataRepository.DumpData();
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::GetNumCalFactors()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	int UTL_CAL_DATA::GetNumCalFactors(void) 
	{
		return myNumCalfactors;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::GetCalObject()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	UTL_CAL_OBJECT* UTL_CAL_DATA::GetCalObject(void) 
	{
		return myCalObjectPtr;
	}

	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_DATA::GetCalMode()
	// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	RF_ENG_CAL_MODE UTL_CAL_DATA::GetCalMode(void) 
	{
		return CalibrationMode;
	}


}//namespace                       __atribute__((used))

