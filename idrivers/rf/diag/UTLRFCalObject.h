/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#pragma once  // does not to work with 3rd party for nighthawk because include paths are on two different disk inode numbers (in build and in vobs) - need #ifndef header guard
#ifndef UTLRFCALOBJECT_H
#define UTLRFCALOBJECT_H

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL

#include "UTLRFCommon.h"
#include "UTLCalFactors.h"
#include <stdio.h>

#include <list>
#include <set>
#include <map>
#include <vector>

#include <algorithm>
#include <cstdio>

#include "UnisonVars.h"

#define RF_MAX_NUM_PORTS RF_PORT_NUM  //adding one to allow for the  
#define RF_MAX_NUM_PATHS 20 + 1
#define RF_MAX_NUM_TONES 2
#define RF_MAX_NUM_GEN 4 + 1
#define RF_MAX_NUM_OPTIONS 2  //adjecent port module + Meter selection + filter slections
#define RF_MAX_NUM_DSAS 128 
#define PA_GAIN_CODE_NUM 256 // (243 - 100) //based on an email from Dave Marshall
#define RF_MAX_NUM_PORT_MODULES 9  //see RF_MODULE in RFDiag.h
#define RF_MAX_NUM_MUX_MODULES 3
#define RF_BRICK_NUM 5
#define MAX_NUM_KEYS 8

//---------------------------------------------------------------------------------
// Used by the maps to loop through all the cal factors etc
//---------------------------------------------------------------------------------
#define NUM_CAL_FACTORS RF32_CALIBRATION_COEFFICIENT_NUM  // 18



namespace UTL
{

    class UTL_CAL_FACTOR;
    class UTL_CAL_FACTORS;
    class CAL_KEY;
    class CAL_DATA_VECTOR;
    class CAL_KEY_INDEX_VECTOR;
    class UTL_CAL_OBJECT;

	typedef double FACTOR_TYPE;

  enum RF_CALIBRATION_FACTOR_STATUS {
    RF_CALFACTOR_OK             = 0x0000,
    RF_CALFACTOR_INVALID        = 0x0001,
    RF_CALFACTOR_EXPIRED        = 0x0002,
    RF_MARKED_FOR_CALIBRATION   = 0x0004,  //->> this needs to be done in the setup cal object not here.
    RF_CALFACTOR_INTERPOLATED   = 0x0008
  };
  
  enum RF_IF_AMP_SELECTION {
    OPAMP_SELECTION,  
    GAIN_BLOCK_SELECTION    
  };
  typedef EnumS<RF_IF_AMP_SELECTION> RFIFAmpSelectionS;

  inline RF_IF_AMP_SELECTION &operator++(RF_IF_AMP_SELECTION& c) 
  { 
    return c = RF_IF_AMP_SELECTION (c + 1); 
  }


  enum RF_AWG_FILTER {
    RF_AWG_FILTER_1,
    RF_AWG_FILTER_2,
    RF_AWG_FILTER_3,
    RF_AWG_FILTER_4,
    RF_AWG_FILTER_NUM   

  };
  typedef EnumS<RF_AWG_FILTER> RFAwgFilterS;

  inline RF_AWG_FILTER &operator++(RF_AWG_FILTER& c) 
  { 
    return c = RF_AWG_FILTER (c + 1); 
  }


  enum RF_CALIBRATION_PORT_LIST_RESTRICTION {
    RF_FREQUENCY_LIST              		    = 0x0001,  // parallel port goup and corresponding frequencies  in FloatM1D  
    FREQUENCIES_ONLY                 		= 0x0002,  // The first group will have all the frequencies in the Focus Frequency file

// I WANT TO REMOVE THE FOLLOWING AND HAVE THE CAL SUPPLY A FFFILE TO SUPPORT THIS
// ----------------------------------------------------------------------------------------------------	
	DIAGNOSTIC_FREQUENCY_LIST           	= 0x0004,  // List of diagnostic frequencies 		 
    INTERPOLATION_FREQUENCY_LIST        	= 0x0008,  // List of interpolation frequencies 
												   
	RF_FREQUENCY_LIST_WITH_DIAGNOSTIC             		= RF_FREQUENCY_LIST | DIAGNOSTIC_FREQUENCY_LIST,
//	RF_FREQUENCY_LIST_WITH_INTERPOLATION          		= RF_FREQUENCY_LIST | INTERPOLATION_FREQUENCY_LIST,
	RF_FREQUENCY_LIST_WITH_DIAGNOSTIC_AND_INTERPOLATION = RF_FREQUENCY_LIST | DIAGNOSTIC_FREQUENCY_LIST | INTERPOLATION_FREQUENCY_LIST,
	RF_DIAGNOSTIC_AND_INTERPOLATION_ONLY                = DIAGNOSTIC_FREQUENCY_LIST | INTERPOLATION_FREQUENCY_LIST,

    //RF_MULTIPLE_FREQUENCY_PER_PORT_GROUP          = 0x0002,  // parallel port goup and corresponding frequencies  in FloatM2D  Freqs are diff
    //RF_PORT_LIST_LESS_THAN_100MHZ                 = 0x0004,  // uses a buddy port so the Loadboard is through
    //RF_PORT_LIST_GREATER_THAN_OR_EQUAL_TO_100MHZ  = 0x0008,  // uses the 50 termination
    //RF_ONE_PORT_MODULE_FREQUENCY_LIST             = 0x0080,  // Source stage 0    for each port return the frequencies from focus freq file
	RF_FREQUENCY_LIST_PER_PORT_GROUP = RF_FREQUENCY_LIST_WITH_DIAGNOSTIC,  //kept this so I dont break DCV
// ----------------------------------------------------------------------------------------------------

    RF_CALIBRATION_PORT_LIST_RESTRICTION_NUM

  };
  typedef EnumS<RF_CALIBRATION_PORT_LIST_RESTRICTION>  RFPortListRestrictionS;


  enum RF_ENG_CAL_MODE {
    RF_ENG_CAL_PARALLEL ,
    RF_ENG_CAL_SERIAL,
    RF_ENG_CAL_MODE_NUM

  };
  typedef EnumS<RF_ENG_CAL_MODE>  RFEngineeringCalibrationModeS;


  enum RF_CALIBRATION_SCOPE {
    RF_CALIBRATION_SMART_CAL,
    RF_CALIBRATION_FULL_CAL,
    RF_CALIBRATION_RESUME_CAL,
		RF_CALIBRATION_VERIFY,
    RF_CALIBRATION_MODE_NUM

  };
  typedef EnumS<RF_CALIBRATION_SCOPE>  RFCalibrationScopeS;


  enum RF_ADJACENT_PORT_MODULE {
    RF_ADJACENT_PORT_MODULE_DISABLED,
    RF_ADJACENT_PORT_MODULE_ACTIVE,
    RF_ADJACENT_PORT_MODULE_NUM

  };
  typedef EnumS<RF_ADJACENT_PORT_MODULE>  RFAdjacentPortModuleS;

  enum RF_CALIBRATION_COEFFICIENT_TYPE {   //ORDER MATTERS IT USED IN ArrayPointerNames inside the .cpp file

	//RF32_COEFFICIENTS
	    //Source
        RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN = 0,                //stage 1
        RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN = 1,     //stage 2
        RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN = 2,                   //stage 3  
        RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN = 3,        //stage 4

	    //Noise
        RF32_NOISE_MEASURE = 4,
        RF32_NOISE_SOURCE_AND_MEASURE = 5,
	    RF32_NOISE_SOURCE = 6,


        //measure types
        RF32_SCALAR_MEASURE_RF_PATH_GAIN = 7,
        RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN = 8,
        RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN = 9,
        RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN = 10,
        RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET = 11,
        RF32_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET = 12,

        // vector
	    RF32_VECTOR_ONE_PORT_ERROR_TERM = 13,
	    RF32_VECTOR_TWO_PORT_ERROR_TERM = 14,

	    // awg
        RF32_AWG_MODULATION = 15, 

	    //Source part 2
        RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN = 16,               //stage 0
        RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN = 17,                 //stage 5 
        RF32_SCALAR_MEASURE_INCIDENT_COUPLER_PATH_GAIN = 18,                  // populated in stage 2 of source cal																	   

	    // Swept S-Param
		RF32_SWEPT_ONE_PORT_ERROR_TERM = 19,
		RF32_SWEPT_TWO_PORT_ERROR_TERM = 20, 

        RF32_MODULATION_CW_CORRECTION = 21,
        RF32_MODULATION_CW_MSR_CORRECTION = 22,
        RF32_SOURCE_GEN_STEP_ERROR = 23,
	    RF32_CALIBRATION_COEFFICIENT_NUM = 24,
	    
    //HMM_COEFFICIENTS
        HMM_COEFFICIENTS_BASE = RF32_CALIBRATION_COEFFICIENT_NUM + 1,
        HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN = HMM_COEFFICIENTS_BASE,
        HMM_HARMONIC_MEASURE_RF_PATH_GAIN,
        HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN,
        HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN,
        HMM_CALIBRATION_COEFFICIENT_NUM = 4,
  };


  typedef EnumS<RF_CALIBRATION_COEFFICIENT_TYPE> RFFactorTypeS;

  inline RF_CALIBRATION_COEFFICIENT_TYPE &operator++(RF_CALIBRATION_COEFFICIENT_TYPE& c) 
  { 
    return c = RF_CALIBRATION_COEFFICIENT_TYPE (c + 1); 
  }

  //enum RF_DIG_INSTANCE {
	//  RF_DIG_INSTANCE_1,
	//  RF_DIG_INSTANCE_2,
	//  RF_DIG_INSTANCE_3,
	//  RF_DIG_INSTANCE_4,
	//  RF_DIG_INSTANCE_5,
	//  RF_DIG_INSTANCE_6,
	//  RF_DIG_INSTANCE_7,
	//  RF_DIG_INSTANCE_8,
	//  RF_DIG_INSTANCE_NUM
  //};
	static const unsigned short RF_DIG_INSTANCE_NUM = 8;


	typedef	std::string	RF_BOARD_SLOT;
	typedef	std::map< RF_BOARD_SLOT, std::pair< std::string, unsigned int > > RF32_BOARD_SLOT_MAP;
	typedef	RF32_BOARD_SLOT_MAP::iterator	bdSlotIter;

	extern	RF32_BOARD_SLOT_MAP	calBoardSlot;
	extern	RF32_BOARD_SLOT_MAP	installedBoardSlot;

	/////////////////////////////////////////////////////////////////////////
	//
	//	support for serial numbers
	//
	//	information about boards that are installed
	//
	inline	int	NumBoardSlotsInInstalledMap( void )
	{
		return installedBoardSlot.size();
	}
	inline	void	AddBoardSlotToInstalledMap( RF_BOARD_SLOT bdSlot, const std::string boardPartNum, const unsigned int  serialNum )
	{
		installedBoardSlot[ bdSlot ].first  = boardPartNum;
		installedBoardSlot[ bdSlot ].second = serialNum;
	}
	inline	unsigned int	GetSerialNumfromInstalledMap( RF_BOARD_SLOT bdSlot ) 
	{
		bdSlotIter  elem = installedBoardSlot.find( bdSlot );
		if ( elem == installedBoardSlot.end() )
		{
			return 0;		//	not found
		}
		return	installedBoardSlot[ bdSlot ].second;
	}
	inline	void	GetInstalledBoardSlot( int index, RF_BOARD_SLOT &bdSlot, std::string	&partNum, unsigned int &serialNum )
	{ 
		bdSlot.clear();
		serialNum = 0;
		int	val = 0;
		for( bdSlotIter	bdIter = installedBoardSlot.begin(); bdIter != installedBoardSlot.end(); bdIter++, val++ )
		{
			if ( val == index )
			{
				bdSlot		= bdIter->first;
				partNum		= bdIter->second.first;
				serialNum	= bdIter->second.second;
				return;
			}
		}
	}
	inline	void	ClearInstalledBoardSlotMap( void ){ installedBoardSlot.clear(); }

	//	information about boards that are in cal file
	//
	inline	int	NumBoardSlotsInCalMap( void )
	{
		return calBoardSlot.size();
	}
	inline	void	AddBoardSlotToCalMap( RF_BOARD_SLOT bdSlot, const std::string boardPartNum, const unsigned int  serialNum )
	{
   replace(bdSlot.begin(), bdSlot.end(), ':', '-'); // old way was storing with : we changed it to -
		calBoardSlot[ bdSlot ].first  = boardPartNum;
		calBoardSlot[ bdSlot ].second = serialNum;
	}
	inline	unsigned int	GetSerialNumfromCalMap( RF_BOARD_SLOT bdSlot ) 
	{
		bdSlotIter  elem = calBoardSlot.find( bdSlot );
		if ( elem == calBoardSlot.end() )
		{
			return 0;		//	not found
		}
		return	calBoardSlot[ bdSlot ].second;
	}
	inline	void	GetCalBoardSlot( int index, RF_BOARD_SLOT &bdSlot, std::string &partNum, unsigned int &serialNum )
	{ 
		bdSlot.clear();
		serialNum = 0;
		int	val = 0;
		for( bdSlotIter	bdIter = calBoardSlot.begin(); bdIter != calBoardSlot.end(); bdIter++, val++ )
		{
			if ( val == index )
			{
				bdSlot		= bdIter->first;
				partNum		= bdIter->second.first;
				serialNum	= bdIter->second.second;
				return;
			}
		}
	}
	inline	void	ClearCalBoardSlotMap( void ){ calBoardSlot.clear(); }

	inline	bool	CompareCalBoardsToInstalledBoards( void )
	{
		bool status = true;
		for( bdSlotIter	bdIter = calBoardSlot.begin(); bdIter != calBoardSlot.end(); bdIter++ )
		{
			bdSlotIter  instBdIter = installedBoardSlot.begin();
			if ( instBdIter == installedBoardSlot.end() )
			{
				printf( "  %-20s  %-20s : Is not installed but was used for calibration\n",
						bdIter->first.c_str(), bdIter->second.first.c_str() );
				status = false;
				continue;
			}

			std::string	instBoardPartNum = installedBoardSlot[ bdIter->first ].first;
			std::string	calBoardPartNum  = calBoardSlot[ bdIter->first ].first;
			if (  calBoardPartNum.compare( instBoardPartNum ) != 0 )
			{
				printf( "  %-20s : Calibration P/N %s does not match Installed P/N %s\n",
						bdIter->first.c_str(), calBoardPartNum.c_str(), instBoardPartNum.c_str() ); 
				status = false;
			}

			unsigned int	instSerNum = installedBoardSlot[ bdIter->first ].second;
			unsigned int	calSerNum  = calBoardSlot[ bdIter->first ].second;

			if ( calSerNum != instSerNum )
			{
				printf( "  %-20s  %-20s : Calibration S/N '%d' does not match Installed S/N '%d'\n",
						bdIter->first.c_str(),  bdIter->second.first.c_str(), calSerNum, instSerNum );
				status = false;
			}
		}
		return status;
	}
	//
	/////////////////////////////////////////////////////////////////////////


//-------------------------------------------------------------------------------
// Focus Frequency structures used to maintain the Focus Frequency information
// 
// ------------------------------------------------------------------------------
// 
  typedef std::set<double, std::less<double> > doubleSet;
  typedef std::set<std::tuple<double, double, double>, std::less<std::tuple<double, double, double> > > sweepSet;
  typedef std::list<double> doubleList;
  typedef std::map<std::pair<int, int>, doubleSet> fffMap;
  typedef std::map<std::pair<int, int>, sweepSet> fffSweptMap;
  typedef fffMap::iterator  fffMapIter;
  typedef fffSweptMap::iterator  fffSweptMapIter;
  typedef doubleSet::iterator  freqIter;
  typedef sweepSet::iterator  sweepIter;

//-----------------------------------------------------------------------------
// Port Frequency structures used by DCV
//-----------------------------------------------------------------------------

  struct TestFreqPortStructure {
    PinML Ports;
    FloatM1D FrequencyList;  //this is used when there is a single frequency per port group  and 
    PinML PairedPort; //used in noise and source to void Get the buddy port otherwise it is void Set to UTL_VOID
    PinML AdjacentPorts; //
    // The FFF code does not carry optionalStopFrequency or optionalFrequencyStep
    // through, except for Swept-S, which uses a different mechanism.
    FloatM1D OptFreqList;   // aka optionalStopFrequency
    FloatM1D OptFreqStep;   // use w. FrequencyList (Start Freq) and OptFreqList (Stop Freq)
    //constructor
    TestFreqPortStructure(PinML ports, FloatM1D frequencyList, PinML pairedPort,  PinML adjacentPorts): Ports(ports), FrequencyList(frequencyList), PairedPort(pairedPort), AdjacentPorts(adjacentPorts) {}
  TestFreqPortStructure(PinML ports, PinML pairedPort, FloatM1D freqStart, FloatM1D freqStop, FloatM1D freqStep, PinML adjacentPorts): Ports(ports), FrequencyList(freqStart), PairedPort(pairedPort), AdjacentPorts(adjacentPorts), OptFreqList(freqStop), OptFreqStep(freqStep) {}
  };


  // Port Frequency structures used by DCV
  typedef std::list<TestFreqPortStructure> RFCalPortFreqList;

  typedef std::list<int> intList;
  typedef std::list<double> doubleList;

  typedef std::vector<double> calFactorList;

  struct CalFactorData {
	  bool needsToBeSaved;
    calFactorList calFactors;
    RF_CALIBRATION_FACTOR_STATUS status;
  };

  typedef std::map<double,CalFactorData> fmap;
  typedef fmap::iterator fmapiter;

  typedef std::map<std::string,fmap> kmap;
  typedef kmap::iterator kmapiter;


    typedef struct
    {
        std::string name;
        UTL_CAL_OBJECT* pCalObject;
    } CAL_OBJECT_DESCRIPTOR;
    
    
    class UTL_CAL_OBJECTS_LIST {
        public:
            UTL_CAL_OBJECTS_LIST()
            {
            };
            
            ~UTL_CAL_OBJECTS_LIST()
            {
				// Then erase the elements (pointers) from the list
                calObjectList.erase(calObjectList.begin(),calObjectList.end());
            };
        
            static UTL_CAL_OBJECT* GetCalObject(std::string calObjectName);
            static void RegisterCalObject(std::string calObjectName, UTL_CAL_OBJECT* pCalObject);
			static void DeRegisterCalObject(std::string calObjectName);

        protected:
            static std::vector<CAL_OBJECT_DESCRIPTOR> calObjectList;
    };

    typedef struct
    {
        int numValues;
        //int frequencyMultiplier;
        int numOfKeys;
        //std::vector<int>  numOfElementsPerKey;
        std::string name;
    } CALIBRATION_FACTOR_DESCRIPTOR;

		// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
		// UTL_CAL_DATA
		// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class UTL_CAL_DATA 
    {
			public:
				UTL_CAL_DATA(int numCalFactors, UTL_CAL_OBJECT* calObject, std::string serial_title = "RF32_SERIAL_NUMBERS");
        ~UTL_CAL_DATA();
	    bool UpdateBinaryCalData(std::string calfile, bool usecalboardmap = false);
	    bool ReadBinaryCalData(std::string calfile);
				bool ClearCalData();
				void Set(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
				         const double Frequency, std::vector<double>& CalValue);
				void Set(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
				         const double Frequency, const double FactorsToStore[]);
				void DumpCalfactorMaps();
                void buildCoverage(CFCoverage::CoverageTables*& tables) { myCalDataRepository.buildCoverage(tables); }
                void deleteCoverage(CFCoverage::CoverageTables*& tables){ myCalDataRepository.deleteCoverage(tables); }
				FACTOR_TYPE* Get(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
				                 const double Frequency, const bool Interpolate = true, FACTOR_TYPE* Offset = NULL, int* Factors = NULL);
                bool HasFactors(const int FactorIndex, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
				                 const double Frequency);
				int GetNumCalFactors(void);
				UTL_CAL_OBJECT* GetCalObject(void);
				RF_ENG_CAL_MODE GetCalMode(void);

        friend class UTL_CAL_OBJECT;

	      std::string calfilename;
	      std::string calfilename_tmp;
	      std::string calfilename_back;
	      std::string calfilename_old;
          std::string calfilename_fail;
          //extra records to save to binary, such as Autocal SN
          std::map<std::string, std::string> extraRecords;

      private:
        const char** unused;
        bool LoadingFile;
        RF_ENG_CAL_MODE CalibrationMode;
        int myNumCalfactors;
        UTL_CAL_OBJECT* myCalObjectPtr;
	    UTL_CAL_FACTORS myCalDataRepository;
				std::string serialTitle;
    };

		// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
		// UTL_CAL_OBJECT
		// --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class UTL_CAL_OBJECT 
    {
      public:
        UTL_CAL_OBJECT(const std::string calObjectName, const int numCalFactors, const int factorTypeEnumOffset);
        virtual ~UTL_CAL_OBJECT() {};
        std::string GetCalObjectName();
        int GetRFFactorTypeOffset();
        int GetCalFactorNumValues(RFFactorTypeS FactorType);
        int GetNumOfKeys(RFFactorTypeS FactorType);
        std::string GetCalFactorName(RFFactorTypeS FactorType);
        const CALIBRATION_FACTOR_DESCRIPTOR* GetCalFactorDescriptor(RFFactorTypeS FactorType);
        const std::vector<CALIBRATION_FACTOR_DESCRIPTOR> GetCalFactorDescriptors(void);
        void LoadEngineeringCalMode(RFEngineeringCalibrationModeS engCalMode);
        BoolS IsResumeAvailable();
        FACTOR_TYPE* Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8,
                         const double Frequency, const bool Interpolate = true, FACTOR_TYPE* Offset = NULL, int* Factors = NULL);
        bool HasFactors(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8,
                         const double Frequency);
        void Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
                 const double Frequency, std::vector<double>& CalValue);
        void Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, 
                 const double Frequency, const double FactorsToStore[]);
        void DumpCalfactorMaps();
        void buildCoverage(CFCoverage::CoverageTables*& tables) { myCalDataObject->buildCoverage(tables); }
        void deleteCoverage(CFCoverage::CoverageTables*& tables){ myCalDataObject->deleteCoverage(tables); }
        void Save(BoolS isEndOfTest = false,  BoolS calPassed = true, BoolS saveIfCalFails = false); 
        void Backup(); 
        bool fileExist(const std::string& fileName);
        
        
        virtual RFCalPortFreqList* GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode = RF_AUTOCAL_DISCONNECTED, 
                                               RFPortListRestrictionS FreqRestriction = RF_FREQUENCY_LIST_PER_PORT_GROUP, fffMap(*myFuncPtr)(fffMap myFFFMaps) = NULL) = 0;
        virtual RFCalPortFreqList* GetSweptPortList(RFSetupModeS Mode, fffSweptMap (*mySweptFuncPtr)(fffSweptMap myFFFSweptMap), RFAutoCalConnectModeS CalLoadboardMode = RF_AUTOCAL_DISCONNECTED, 
                                               RFPortListRestrictionS FreqRestriction = RF_FREQUENCY_LIST_PER_PORT_GROUP, fffMap(*myFuncPtr)(fffMap myFFFMaps) = NULL) = 0;
        
        virtual void createFFFMaps(BoolS useServiceFFF, BoolS useDefaultFFF) = 0;
        virtual void createFFFMaps(BoolS useServiceFFF, BoolS useDefaultFFF, BoolS useIncrementalFFF) {};
        virtual BoolS SetupCalObject(RFCalibrationScopeS calScope, PinML portList = UTL_VOID, BoolS useServiceFFF = false, BoolS useDefaultFFF = false) = 0;
        virtual BoolS SetupCalObject(RFCalibrationScopeS calScope, PinML portList, BoolS useServiceFFF, BoolS useDefaultFFF, BoolS useIncrementalFFF) {return false;};
        int GetNumOfCalFactors(void) const { return myNumCalFactors; }
        int Keys(int calfactor) const { return myCalFactorDescriptors[calfactor].numOfKeys; }
        
        //add extra record to be saved to calfile
        void addExtraRecord(std::string name, std::string value);
        std::string getExtraRecord(std::string name);
        
      protected:
        std::vector<CALIBRATION_FACTOR_DESCRIPTOR> myCalFactorDescriptors;
        UTL_CAL_DATA* myCalDataObject;
        const std::string myCalObjectName;
        const int myNumCalFactors;
        const int myRFFactorTypeOffset;
        fffMap FFFMap[6]; // Not used by RedDragon, instead it uses its local member
        RFCalPortFreqList::iterator RFCalPortFreqIter;
        RFCalPortFreqList myCalPortFreqList;
    };

//-----------------------------------------------------------------------------
//   RFCalData class definition
//-----------------------------------------------------------------------------
  class RFCalData  {
  public:
    RFCalData();
    ~RFCalData();

    //bool AccessCalData(CAL_DATA_ACCESS_MODE mode, std::string calfile );   //main function to read, write and update the calfile
	//bool UpdateCalData(std::string calfile);
	//bool ReadCalData(std::string calfile);
	bool UpdateBinaryCalData(std::string calfile, bool usecalboardmap = false);
	bool ReadBinaryCalData(std::string calfile);
    bool ClearCalData();   // function to clear all maps

    // returns a pointer to this object
    static RFCalData* GetRFCalData();

    //void setFreqList(doubleList FreqList)
    //{ 
    //  doubleList::iterator doubleMyCalListIter;
    //  for ( doubleMyCalListIter = FreqList.begin();  doubleMyCalListIter !=  FreqList.end();  doubleMyCalListIter++ )
    //    myFrequencyList.push_back( *doubleMyCalListIter); 
    //};
    //void setPortList(intList PortList)
    //{ 
    //  intList::iterator intMyCalListIter;
    //  for ( intMyCalListIter = PortList.begin();  intMyCalListIter !=  PortList.end();  intMyCalListIter++ )
    //    myPortList.push_back( *intMyCalListIter);
    //};

    // Get singleton instance
    static RFCalData* GetInstance()
    {return(Instance) ? Instance: Instance = new RFCalData();}

    //template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
    void Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, const double Frequency,  std::vector<double>& CalValue, bool append = false);
    void Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, const double Frequency,  const double FactorsToStore[]);

    //void Set(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const double Frequency, Cosmos::ConstArrayOfDouble& FactorsToStore );
    //internal functions used by the object.

    void DumpCalfactorMaps();
   
	//  Get Calibration factors
    FACTOR_TYPE* Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, const double Frequency, const bool Interpolate = true, FACTOR_TYPE* Offset = NULL, int* Factors = NULL);
//	  const char * GetFactorName(const RF_CALIBRATION_COEFFICIENT_TYPE FactorType);
    
    friend class UTL_RF_CAL_OBJECT;

  private:
	  std::string calfilename;
	  std::string calfilename_tmp;
	  std::string calfilename_back;
	  std::string calfilename_old;
      std::string calfilename_fail;
      std::map<std::string, std::string> extraRecords;
    // setup manager instance pointer
    static RFCalData* Instance;

    //typedef std::vector<std::string> StringList;

    //doubleList myFrequencyList;
    // I may want the frequency list to be a 3d array  FrequencyList[RFFactorTypeS][ports][num_freq]
    //intList myPortList;

    //bool upprevCalData();   // UpRev   cal data testing Load time. does nothing !!!
    //bool dwnrevCalData();   // DownRev cal data testing Save time. does nothing !!!
    //bool scanCalFiles();    // Scan a series of calfile for load speed.

    //std::string getNextFile();
    //void displayFiles(std::ostream&, const StringList&, const std::string&);

    bool LoadingFile;
    //std::string myCurrentKey;
    //fmap* myCurrentFrequencyMapPointer;
    //kmap myKmap;

    //fmap* ArrayOfPointersToCalMaps[NUM_CAL_FACTORS];  //number of calfactors
    RF_ENG_CAL_MODE CalibrationMode;

  };

//-------------------------------------------
//   RFCalObject class definition
// 
// ------------------------------------------
  class UTL_RF_CAL_OBJECT {

  public:
    // constructor
    UTL_RF_CAL_OBJECT(const unsigned short num_generators, const unsigned short num_bricks, const unsigned num_awgs, const unsigned num_dig_chans, const bool source_only = false, const bool odd_brick_only = false);
	bool CalFileExists();
    // returns a pointer to this object
    static UTL_RF_CAL_OBJECT* GetRFCalObject(const unsigned short num_generators, const unsigned short num_bricks, const unsigned num_awgs, const unsigned num_dig_chans, const bool source_only = false, const bool odd_brick_only = false);

    // constructor
    ~UTL_RF_CAL_OBJECT();

    // Get singleton instance
    //static UTL_RF_CAL_OBJECT* GetInstance()
    //{return(Instance) ? Instance: Instance = new UTL_RF_CAL_OBJECT();}

    //This function is used by the driver program to create a new calibration object. 
    void CreateCalObject(); 
    // This function is used by the calibration to load specific data to the Cal Object. The list of ports that the calibration wants 
    // to run or the ports and tests specified by the user CalScope is RunAll, Resume, IncrementalCal.  When the calibration calls 
    // LoadCalScope and passes in the calMode the object will determine the invalid cal factors and if full cal is specified it will 
    // invalidate all cal factors.  If the calibration calls this with resume and we cannot resume this function will return false.
    BoolS SetupCalObject(RFCalibrationScopeS calScope, PinML portList = UTL_VOID, BoolS useServiceFFF = false, BoolS useDefaultFFF = false /*, RFFactorTypeS testList*/); //the test list needs to be all tests that will be run so i can mark the calFactors TBC
	//removed testlist per discussion with Chuck and Denny

    // this is were we can specify cal the calmode smart or regular
    //void LoadCalScope(RFCalibrationScopeS calScope); 

    //engCalMode is a diag use only option for using parallel measurements or running everything in serial mode. 
    void LoadEngineeringCalMode(RFEngineeringCalibrationModeS engCalMode); 

    //this API is for the calibration to help determine if they can resume a cal
    BoolS IsResumeAvailable();


    // pin map type
    typedef std::list<TestFreqPortStructure> RFCalPortFreqList;

    // pin map iterator
    RFCalPortFreqList::iterator RFCalPortFreqIter;

    RFCalPortFreqList myCalPortFreqList;

    //add extra record to be saved to calfile
    void addExtraRecord(std::string name, std::string value);
    std::string getExtraRecord(std::string name);
// -------------------------------------------------------------------------------------------------------------
//                                                 Set Calibration factors
// -------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------------
    // Source Calibration factors
    //-------------------------------------------------------------------------------------------------------------------
    // Set functions for Source cal: 

    // Stage 0 - InternalDSA4LLSBRelativeGain:
    void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFModuleS MuxModule, const FloatS Frequency, const FloatS Value);

    // Stage 1 - PrimaryRefPathGain:
	void Set(const RFFactorTypeS FactorType, const PinML Ports,  const FloatM1D Frequency,  const RFSourceSetupModeS ToneMode,  const RFGeneratorM1D Generator,  const RFAdjacentPortModuleS AdjPort,    const FloatM1D CalValue);

    // Stage 2 - SecondayRefPathGain:  && Stage 4 Input Circuit Path Relative Gain:
	void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFSrcPathS Path,  const FloatM1D Frequency, const RFSourceSetupModeS ToneMode, const RFGeneratorM1D Generator, const RFAdjacentPortModuleS AdjPortMod, const FloatM1D CalValue);

    // Stage 3 - Output DSA Relative Gain:
	// There is a new set function where the calibration will pass the DSACode values in the FloatM2D 
    // void Set(const RFFactorTypeS FactorType, const PinML Ports, const FloatM1D Frequency, const FloatM2D CalValue);
	// This is the same as Noise source so we will have to do the work there.

	// Stage 4
    // void Set(const RFFactorTypeS FactorType, const PinM  Port , const FloatM   Frequency, const UnsignedM1D DSACode /*0-127*/, const FloatM   CalValue);

    // Stage 5 PowerAmplifierRelativeGain:
	// Here is a new set function where the calibration will pass the PAGainCode values in the FloatM2D 
	void Set(const RFFactorTypeS FactorType, const RFModuleS PortModule,  const RFBrickS BrickNum, const FloatS Level, const FloatS Frequency, const FloatS1D CalValue);

	// ScalarMeasureIncidentCouplerPathGain[RF_MAX_NUM_PORTS][RF_RCV_PATH_NUM/*we only use 8-10*/];    will be popluated in stage 2 of source cal
	void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const FloatM1D Frequency, const FloatM1D CalValues);
	FloatM1D  Get(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const FloatM1D Frequency );
    //-------------------------------------------------------------------------------------------------------------------
    // Measure Calibration factors
    //-------------------------------------------------------------------------------------------------------------------
    // Set functions for RF Meas cal - Gain:  //ALWAYS USEES DIGITIZER 1  
	// 	RF32_SCALAR_MEASURE_RF_PATH_GAIN  
	void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const RFPortDiscriminatorS Discriminator, const FloatM1D Frequency, const FloatM1D CalValues);
	FloatM1D  Get(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS Path,  const RFPortDiscriminatorS Discriminator, const FloatM1D Frequency );

	//Set functions for IF CW cal IFDSADeltaGain:
	void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFDSAS DSACode, const RFPortFilterS Filter, const FloatS CalValue);
 
    // Set functions for IF CW cal IFDigitizeDeltaGain: //LOOPS THROUGH DIGITIZERS
	void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFIFAmpSelectionS Amp, const PinML DigitizerPin, const FloatS SampleFrequency, const FloatS CalValue);
 
    // Set functions for IF Freq Response cal  IFFreqResponseDeltaGain:   //LOOPS THROUGH DIGITIZERS
	void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFPortFilterS Filter, const RFIFAmpSelectionS Amp, 
					 const PinML DigitizerPin, const FloatS FilterFrequency, const FloatS SampleFrequency, const FloatS IFrequency, const FloatS CalValue);

    // Set functions for IF CW Meas Cal- IF Detector Gain and Offset : (one detector per port module)
    // Stage 0 - InternalDSA4LLSBRelativeGain:
	// void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const FloatS gainCalValue, const FloatS offsetCalValue);  IF CW Meas Cal- IF Detector Gain and Offset
	// void Set(const RFFactorTypeS FactorType, const RFModuleS PortModule,  const RFBrickS BrickNum, const FloatS Frequency,  const FloatS CalValue);
	void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const FloatS firstFloatValue, const FloatS secondFloatValue);

    // Set functions for IF CW Meas Cal- IF Detector Frequency Response Delta Gain and Offset : (one detector per port module)
	void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFPortFilterS Filter, const FloatS IFrequency, const FloatS gainCalValue, const FloatS offsetCalValue);





    //--------------------------------------------------------------------------------------------------------------------
    // Nosie Calibration factors
    //--------------------------------------------------------------------------------------------------------------------
    // Set functions for Noise cal 
    // 
	// //RF32CalObj->Set(RF32_NOISE_MEASURE,    pinMsr ,    Digitizer,     Frequency,     CalFactorArray[4]);
	// 	The calibration factors will be an array
	// CalFactorArray[0] =Rx_Noise_Cold_Power_50ohm			
	// CalFactorArray[1] =; Rx_Noise_Hot_Power_50ohm			
	// CalFactorArray[2] =Rx_Ycal;
	// CalFactorArray[3] =NFSys_db;
    void Set(const RFFactorTypeS FactorType, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues);
    FloatM2D  Get(const RFFactorTypeS FactorType, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency);

	//RF32CalObj->Set(RF32_NOISE_SOURCE_AND_MEASURE,    pinSrc,   pinMsr,   Digitizer,     Frequency,     CalFactorArray[5]);
	// CalFactorArray[0] = Noise_Cold_Power_50ohm
	// CalFactorArray[1] = Noise_Hot_Power_50ohm
    void Set(const RFFactorTypeS FactorType, const PinML SrcPorts, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues);
	FloatM2D  Get(const RFFactorTypeS FactorType, const PinML SrcPorts, const PinML MsrPorts, const PinML DigitizerPin, const FloatM1D Frequency);
	//RF32CalObj->Set(RF32_NOISE_SOURCE,    pinSrc,  Frequency,     CalFactorArray[5]);
	// CalFactorArray[0] = RF32_SOURCE_NOISE_ENR_SOURCE_PORT_dB;
	// CalFactorArray[1] = RF32_SOURCE_NOISE_SOURCE_PORT_DSA;   
	// CalFactorArray[2] = SOURCE_NOISE_ENRrx_TC_over_T0;

 // This set function is also used for // Stage 3 - Output DSA Relative Gain: since it has the same parameters passed in
 //  Chuck wants a description here on how to use FloatM2Ds
 // ------------------------------------------------------------------------------------------------------------------------
  //  FloatM2D CalFactorArray(numPins, RF_MAX_NUM_DSAS);
  //  FloatM2D CalFactorArray[SITE_1][PinIdx][DSA_IDX] = x;
 // ------------------------------------------------------------------------------------------------------------------------

	void Set(const RFFactorTypeS FactorType, const PinML SrcPorts, const FloatM1D Frequency, const FloatM2D CalValues);
	FloatM2D  Get(const RFFactorTypeS FactorType, const PinML SrcPorts, const FloatM1D Frequency);


  // Set functions for Modulation  
	// RF32CalObj->Set(RF32_AWG,    RF_Generator,    AWG_Filter,     RF_GeneratorFrequency,    RF_AWG_Frequency,  CalFactorArray[4]);
	// 	The calibration factors will be  an array
	//  CalValues[0] = RF32_AWG_I_GAIN
	//  CalValues[1] = RF32_AWG_Q_GAIN
	//  CalValues[2] = RF32_AWG_I_OFFSET
	//  CalValues[3] = RF32_AWG_Q_OFFSET
    void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFGeneratorM1D Generator, const RFAwgFilterS AwgFilter, const FloatM1D FrequencyModulation, const FloatM2D CalValues);
	FloatM2D  Get(const RFFactorTypeS FactorType, const PinML Ports, const RFGeneratorM1D Generator, const RFAwgFilterS AwgFilter, const FloatM1D FrequencyModulation);

	
	
	
	


    //--------------------------------------------------------------------------------------------------
    // Vector Calibration factors
    //-------------------------------------------------------------------------------------------------
    // Set functions for Vector cal:
	// one port error terms
	// 1) CalValues[0] = Directivity, Real
	// 2) CalValues[1] = Directivity, Img
	// 3) CalValues[2] = Port Match, Real
	// 4) CalValues[3] = Port Match, Img
	// 5) CalValues[4] = Reflection Tracking, Real
	// 6) CalValues[5] = Reflection Tracking, Img
	// Keys: Port, RF Measure Range (1/2/3), Generator (1/2/3/4), Generator Mode (Split - one generator sourcing multiple ports or Single - one generator per port), Digitizer, Frequency
	// 
	void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS MeasureRange, const FloatM1D Frequency, const FloatM2D CalValues);
//	RF32_VECTOR_ONE_PORT_ERROR_TERM,
//	RF32_VECTOR_TWO_PORT_ERROR_TERM,

	// one port error terms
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
  void Set(const RFFactorTypeS FactorType, const PinML Ports, const PinML Ports2, const RFRcvPathS MeasureRange, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues);
//uses set above with a different factor type.
	//void Set(const RF_CALIBRATION_COEFFICIENT_TYPE FactorType, const UnsignedS MeasureRange, const RFGeneratorM Generator, const RFResourceModeS GenMode, const PinML DigitizerPin);

  void Set(const RFFactorTypeS FactorType, const PinML Ports, const RFRcvPathS MeasureRange, const RFGeneratorM1D Generator, const RFResourceModeS GenMode, const PinML DigitizerPin, const FloatM1D Frequency, const FloatM2D CalValues);


	// generic retrieve a calfactor from its map
	FACTOR_TYPE* Get(const RFFactorTypeS FactorType, const int Key1, const int Key2, const int Key3, const int Key4, const int Key5, const int Key6, const int Key7, const int Key8, const double Frequency, const bool Interpolate = true, FACTOR_TYPE* Offset = NULL, int* Factors = NULL);


	void DumpCalfactorMaps();


    //Save current calibration object to files.  This is a temporary file that will be used if resume is selected.	 
    void Save(BoolS isEndOfTest = false,  BoolS calPassed = true, BoolS saveIfCalFails = false); 

    //Backs up the specified calibration file. This will backup the previous cal file if it was there and make the temporary 
    void Backup(); 
    //For each factor type the calibration factor will void Set the temperature at which the calibration was taken place.  The //void SetCalFactorContraints allows the calibration to void Set the expiration time and temperature tolerance for a RF Calibration factor //type.
    void SetTemperature(RFFactorTypeS Type, FloatS temp); 
    void SetCalFactorContraints(RFFactorTypeS Type, UnsignedM1D expirationTime, UnsignedM1D temperatureTolerance); 
    RFCalPortFreqList*  GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode = RF_AUTOCAL_DISCONNECTED, RFPortListRestrictionS  FreqRestriction = RF_FREQUENCY_LIST_PER_PORT_GROUP,  fffMap (*myFuncPtr) (fffMap myFFFMaps) = NULL ); 
	
    void Set(const RFFactorTypeS FactorType, const int gen_id, const double freq, std::vector<double> calFactor);


  private:

    // setup manager instance pointer
    static UTL_RF_CAL_OBJECT* Instance;

    RFCalData* myCalDataObject;

    //focus frequency information
    void createFFFMaps( BoolS useServiceFFF = false,  BoolS useDefaultFFF = false );
	bool AddToMap ( int Port, double Freq, int mode, int Port2 = 0 );
    int GetDIGIndexR(int resource);

    // Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated for the RF32 diags.
    PinM GetGabPin(IntS port);


    fffMap FFFMap[7];
    unsigned short NumGenerators;
    unsigned short NumBricks;
    unsigned short NumAWGs;
    unsigned short NumDIGChans;
    bool           SourceOnly;
    bool           OddBrickOnly;
  };



// GetPortList algorithms
// Based on the minimum diagnostic frequencies all 32 ports will be calibrated for the 6 frequencies that are specified 
// 
// 
// 	RF_FREQUENCY_LIST_PER_PORT_GROUP  
//           This will return a list of frequencies that correspond to the specified port group.  This should be sorted such that the port groups stay grouped to limit the 
//           number of relay changed on the autocal loadboard.   The user will loop through the frequencies and then the ports.
// 
// 
//	RF_PORT_LIST_FREQUENCIES_ONLY 		
// 
// 
//	RF_PORT_LIST_DIAGNOSTIC_FREQUENCIES   
// 
// 
//	RF_PORT_LIST_INTERPOLATION_FREQUENCIES 
// 
// 
// 
// 
// REMOVED THE FOLLOWING AND PROVIDED THE POINTER FOR DCV TO DO THE WORK:
// ---------------------------------------------------------------------
//  RF_MULTIPLE_FREQUENCY_PER_PORT_GROUP	
//           This will return a list of different frequencies that correspond to the specified port group  (one freq per port).  This should be sorted such that the port groups stay grouped to limit the 
//           number of relay changed on the autocal loadboard.   The user will loop through the structures and each structure will have a PinML and FreqList. 
//
// 
//	RF_PORT_LIST_LESS_THAN_100MHZ	
// 
// 
//	RF_PORT_LIST_GREATER_THAN_OR_EQUAL_TO_100MHZ	
// 
 
// 
// 
//	RF_ONE_PORT_MODULE_FREQUENCY_LIST       
//          This algorithm will parse the list of ports and combine the ports and frequencies for each port module and pass that back to the user.  This was requested for 
//          Stage 0 and 5 of the Source Calibration .  Once the list is reduced it will pass it to the RF_MULTIPLE_FREQUENCY_PER_PORT_GROUP algorithm in order to organize
//          the parallel port lists.
// 


// 


//Vector specific algorithms
  //vector calibration the minimum frequency is 100MHz instead 10MHZ
  //2 port vector calibration needs the 1 port vector calfactors.  So when parsing the focus frequency file we need to add all the ports to one port vector cal



} // End namespace

/// @endcond

#endif // UTLRFCALOBJECT_H

