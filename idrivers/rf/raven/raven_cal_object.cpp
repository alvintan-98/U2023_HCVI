//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_cal_object.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/raven/raven_cal_object.h"

// fff support
#include "dev/UTLFocusFrequencySupport.h"

// plugin support
#include "UnisonPlugin.h"

// /vobs/lc-comp
#include "testerbus/manager/TesterBusIf.h"

// c++
#include <fstream>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE RAVEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RAVEN
{
  struct CAL_FACTORS
  {
    std::string name;
    int         num_keys;
    int         num_values;
  };
  
  CAL_FACTORS CalFactors[] = 
  {  
    // CALFACTOR                                                       # KEYS #FACTORS  KEY1 : KEY2        : KEY3    : KEY4       : KEY5    : RF FREQUENCY
    {"SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN",                           3,   1}, // PORT : LEVELNUM    :ADJPORT 0=NotActive 1=Active                                : RF FREQUENCY
    {"SCALAR_SOURCE_DELTA_RF_DSA_GAIN",                                     2, 128}, // PORT :DSANum   :                                    : RF FREQUENCY
    {"SCALAR_MEASURE_RF_PATH_GAIN",                                         2,   1}, // PORT           : PATH                      
    {"SCALAR_MEASURE_IF_PATH_DELTA_GAIN",                                   3,   1}, // PORT_MODULE    : FILTER      : DSA 
    {"SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN",                              4,   1}, // PORT_MODULE    : DIG         : DIG ADC : DIG FILTER
    {"SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN",                              5,   1}, // PORT_MODULE    : FILTER      : DIG     : DIG FILTER : DIG ADC : IF FREQUENCY
    {"SCALAR_MEASURE_IF_DETECTOR_DELTA_GAIN_AND_OFFSET",                    1,   2}, // PORT_MODULE
    {"SCALAR_MEASURE_IF_DETECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET", 2,   2}, // PORT_MODULE    : FILTER                                       : IF FREQUENCY
    {"SCALAR_MEASURE_INCIDENT_COUPLER_PATH_GAIN",                           2,   1}, 
    {"NOISE_MEASURE",                                                       2,   4}, // PORT  : Digitizer                                            : RF FREQUENCY 
    {"NOISE_SOURCE_AND_MEASURE",                                            3,   2}, 
    {"NOISE_SOURCE",                                                        1,   3}, // PORT                                                : RF FREQUENCY
    {"VECTOR_ONE_PORT_ERROR_TERM",                                          3,   6}, // PORT  : PATH       : POINT                          : RF FREQUENCY
    {"VECTOR_TWO_PORT_ERROR_TERM",                                          5,  12}, // PORT1 : PORT 2     : PATH   : DIG       : POINT     : RF FREQUENCY
    {"AWG_MODULATION",                                                      2,  17}, // BRICK : AWG FILTER                                  : RF FREQUENCY
    {"NOISE_SOURCE_GAMMA",                                                  1,   2}, // PORT                                                : RF FREQUENCY
    {"NOISE_MEASURE_GAMMA",                                                 1,   2}, // PORT                                                : RF FREQUENCY 
  };
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::RAVEN_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_CAL_OBJECT::RAVEN_CAL_OBJECT(int num_bricks) : UTL_CAL_OBJECT("RAVEN", RAVEN_COEFFICIENT_NUM, 0), _num_bricks(num_bricks)
{
	_debug = getenv("RAVEN_DEBUG_CAL_OBJECT");
	if (_debug) 
	  Debug("RAVEN_CAL_OBJECT::RAVEN_CAL_OBJECT(%d)\n", RAVEN_COEFFICIENT_NUM);
	for (int i = 0 ; i < RAVEN_COEFFICIENT_NUM ; i++)
	{
		myCalFactorDescriptors[i].name = CalFactors[i].name;
		myCalFactorDescriptors[i].numOfKeys = CalFactors[i].num_keys;
		myCalFactorDescriptors[i].numValues = CalFactors[i].num_values;
	}
	myCalDataObject = new UTL_CAL_DATA(RAVEN_COEFFICIENT_NUM, this);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::~RAVEN_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_CAL_OBJECT::~RAVEN_CAL_OBJECT()
{
	if (_debug) 
	  Debug("RAVEN_CAL_OBJECT::~RAVEN_CAL_OBJECT()\n");
	for (int i = 0; i < myNumCalFactors; i++)
		myCalFactorDescriptors[i].name.clear();
	myCalFactorDescriptors.clear();
	delete myCalDataObject;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::SetupCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RAVEN_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS scope, PinML ports, BoolS use_service_fff, BoolS use_default_fff)
{
	if (_debug) 
	  Debug("RAVEN_CAL_OBJECT::SetupCalObject(scope=%d, use_service_fff=%d, use_default_fff=%d)\n", (int)scope, (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F');
	createFFFMaps(use_service_fff, use_default_fff);
	return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::createFFFMaps()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_CAL_OBJECT::createFFFMaps(BoolS use_service_fff, BoolS use_default_fff)
{
  if (_debug)
    Debug("RAVEN_CAL_OBJECT::createFFFMaps(use_service_fff=%d, use_default_fff=%d)\n", (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F');

  // number of records
  int num_records = 0;

  // user file
  std::string default_fff("DEFAULT_RAVENCALCFG.csv");
  std::string path = std::string("/ltx/testers/") + std::string(getenv("LTX_TESTER")) + std::string("/calfiles/");
  if (!use_service_fff && !use_default_fff)
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true);

  // default file
  if (num_records == 0 || use_default_fff)
  {
    CopyFFF(default_fff);
    std::string fff = path + default_fff;
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true);
  }

  // diag file
  if (!(use_service_fff && !use_default_fff))
  {
    std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("raven");
    std::string fff = diagTaskPaths[0];
    fff += "/RAVENCalibration_RFCALCFG.csv";
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str());
  }

  // service file
  if (use_service_fff)
  {
    std::string service_fff("SERVICE_RAVENCALCFG.csv");
    CopyFFF(service_fff);
    std::string fff = path + service_fff;
    num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, default_fff.c_str(), true, fff.c_str(), true);
  }

  // clear maps
  for (int mode = 1 ; mode <= 5 ; mode++)
    if (!FFFMap[mode - 1].empty())
      FFFMap[mode - 1].clear();

  // populate the focus frequency maps with data read from the files
  for (int ff = 0 ; ff < num_records ; ff++)
  {
    UTLFocusFrequencySupport::UTLFocusFrequencyStruct* data = UTLFocusFrequencySupport::GetFocusFreqData(ff);
    int first_port = (data->port ? data->port : (_num_bricks == 1 ? 2 : 1));
    int last_port = (data->port ? data->port : 16);
    for (int port = first_port ; port <= 16 ; port += (3 - _num_bricks))
    {
      // add port/frequency to corresponding map
      if (data->mode == "RF_SETUP_SOURCE")
        AddToMap(port, data->frequency, 1);
      else if (data->mode == "RF_SETUP_MEASURE")
      {
        AddToMap(port, data->frequency, 2);
        AddToMap(port, data->frequency, 1);
      }
      else if (data->mode == "RF_SETUP_NOISE")
        AddToMap(port, data->frequency, 3);
      else if (data->mode == "RF_SETUP_VECTOR")
      {
        if (data->optPort == 0)
        {
          if (port == 1)
          {
            AddToMap(port, data->frequency, 5, 3);
          }
          else if (port == 3)
          {
            AddToMap(port, data->frequency, 5, 1);
          }
          else if (port == 5)
          {
            AddToMap(port, data->frequency, 5, 7);
          }
          else if (port == 7)
          {
            AddToMap(port, data->frequency, 5, 5);
          }
          else if (port == 9)
          {
            AddToMap(port, data->frequency, 5, 11);
          }
          else if (port == 11)
          {
            AddToMap(port, data->frequency, 5, 9);
          }
          else if (port == 13)
          {
            AddToMap(port, data->frequency, 5, 15);
          }
          else if (port == 15)
          {
            AddToMap(port, data->frequency, 5, 13);
          }
          else if (port == 2)
          {
            AddToMap(port, data->frequency, 5, 4);
          }
          else if (port == 4)
          {
            AddToMap(port, data->frequency, 5, 2);
          }
          else if (port == 6)
          {
            AddToMap(port, data->frequency, 5, 8);
          }
          else if (port == 8)
          {
            AddToMap(port, data->frequency, 5, 6);
          }
          else if (port == 10)
          {
            AddToMap(port, data->frequency, 5, 12);
          }
          else if (port == 12)
          {
            AddToMap(port, data->frequency, 5, 10);
          }
          else if (port == 14)
          {
            AddToMap(port, data->frequency, 5, 16);
          }
          else if (port == 16)
          {
            AddToMap(port, data->frequency, 5, 14);
          }
        }
        AddToMap(port, data->frequency, 4);
        AddToMap(port, data->frequency, 1);
      }
      else if (data->mode == "RF_SOURCE_MOD") 
        AddToMap(port, data->frequency, 6);
    }
  }
  if (_debug)
    Debug("  FFF RECORDS=%ld\n", num_records);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::AddToMap()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RAVEN_CAL_OBJECT::AddToMap(int port, double frequency, int mode, int port2)
{
	if (_debug) 
	  Debug("RAVEN_CAL_OBJECT::AddToMap(port=%d, frequency=%f, mode=%d, port2=%d)\n", port, frequency, mode, port2);
	  
	// look for port (or pair) in map
	fffMapIter i_map = FFFMap[mode-1].find(std::pair<int,int>(port,port2));
	
	// select correct frequency or frequencies (1MHz resolution)
	double frequency_1 = ((int)(frequency / 1e6))*1e6;
	double frequency_2 = (frequency == frequency_1 ? frequency : frequency_1 + 1e6);
	
	// if map found, just insert frequency
	if (i_map != FFFMap[mode-1].end())
	{
		i_map->second.insert(frequency_1);
		if (frequency_1 != frequency_2)
      i_map->second.insert(frequency_2);
	}
		
	// if map not found, create new frequency list
	else
	{
		doubleSet frequency_list;
		frequency_list.insert(frequency_1);
		if (frequency_1 != frequency_2)
      frequency_list.insert(frequency_2);
		FFFMap[mode-1][std::pair<int,int>(port,port2)] = frequency_list;  
	}
	
	// always good?
	return true;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::GetPortList()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFCalPortFreqList* RAVEN_CAL_OBJECT::GetPortList(RFSetupModeS mode, RFAutoCalConnectModeS cal_loadboard_mode, RFPortListRestrictionS freq_restriction, fffMap(*myFuncPtr)(fffMap myFFFMaps))
{
  if (_debug)
    Debug("RAVEN_CAL_OBJECT::GetPortList(mode=%d, loadboard_mode=%d, restriction=%d)\n", (int)mode, (int)cal_loadboard_mode, (int)freq_restriction);
  myCalPortFreqList.clear();

  // map loadboard mode to fff map
  fffMap fffmap;
  if (mode == RF_SOURCE_CW)
    fffmap = FFFMap[0];
  else if (mode == RF_MEASURE)
    fffmap = FFFMap[1];
  else if (mode == RF_SOURCE_NOISE)
    fffmap = FFFMap[2];
  else if (mode == RF_MEASURE_VECTOR && cal_loadboard_mode != RF_AUTOCAL_THRU && cal_loadboard_mode != RF_AUTOCAL_THRU_10DB)
    fffmap = FFFMap[3];
  else if (mode == RF_MEASURE_VECTOR)
    fffmap = FFFMap[4];
  else if (mode == RF_SOURCE_MOD)
    fffmap = FFFMap[5];

    //filters the FFF map based on the passed in myFuncPtr
    if (myFuncPtr != NULL)
        fffmap = myFuncPtr(fffmap);


  // if valid map
  if (!fffmap.empty())
    for (fffMap::iterator i_map = fffmap.begin() ; i_map != fffmap.end() ; i_map++)
    {
      // determine slot of pin in tester
      bool isPinOdd = i_map->first.first%2==1 ? true : false;
      // determine tester type, must be done only after board inventory in UTLDriverManager::bootTP()
      int slot = (LTXC::Core::TesterBusIf().getSystemConfiguratorName() == "PHX" ? (isPinOdd?20:21 ): (isPinOdd?228:229));
      
      // port
      char str[30];
      sprintf(str, "Slot%d_RF_%d", slot, i_map->first.first);
      PinML pin = str;
      
      // paired port
      //         port# 1  2  3  4  5  6  7  8  9   10  11 12  13  14  15  16 
      int paired[] = { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14 };
      sprintf(str, "Slot%d_RF_%d", slot, i_map->first.second ? i_map->first.second : paired[i_map->first.first - 1]);
      PinML paired_pin = str;
      
      // adjacent port
      //             port# 1  2  3  4  5  6  7  8   9  10 11 12  13  14  15  16 
      int adjacent[16] = { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9,10, 15, 16, 13, 14};
      sprintf(str, "Slot%d_RF_%d", slot, adjacent[i_map->first.first - 1] );
      PinML adjacent_pin = str;
		
	  // add to portlist
      doubleSet frequencies = i_map->second;
      if (frequencies.size())
      {
        int i = 0;
        FloatM1D frequencies_m1d(frequencies.size());
        for (doubleSet::iterator i_frequency = frequencies.begin() ; i_frequency != frequencies.end() ; i_frequency++, i++)
          frequencies_m1d[SITE_1][i] = *i_frequency;
        TestFreqPortStructure myStruct(pin, frequencies_m1d, paired_pin, adjacent_pin);
        myCalPortFreqList.push_back(myStruct);
      }
    }

  // return pointer to port/frequency list
  return &myCalPortFreqList;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_CAL_OBJECT::CopyFFF(std::string filename)
{
  const char *tester = getenv("LTX_TESTER");
  if (tester && *tester != '\0')
  {
    std::string copy_to = std::string("/ltx/testers/")+tester+std::string("/calfiles/")+filename;
    if (!fileExist(copy_to))
    {
      std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("raven");
      std::string copy_from = diagTaskPaths[0];
      copy_from += "/" + filename;    
      std::ifstream infile(copy_from.c_str(), std::ios_base::binary);
      std::ofstream outfile(copy_to.c_str(), std::ios_base::binary);
      outfile << infile.rdbuf();
    }
  }
}

//This function is required since it is declared as a pure virtual function in the calobject super class, however it is not used on this instrument thus it simply returns NULL.
RFCalPortFreqList* RAVEN_CAL_OBJECT::GetSweptPortList(
          RFSetupModeS Mode,
          fffSweptMap(*mySweptFuncPtr)(fffSweptMap myFFFSweptMaps),
          RFAutoCalConnectModeS CalLoadboardMode,
          RFPortListRestrictionS FreqRestriction, 
          fffMap(*myFuncPtr)(fffMap myFFFMaps))
{
    return NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CAL_OBJECT::Debug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_CAL_OBJECT::Debug(const char* format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	std::string name = getenv("HOME");
	name += "/raven.log";
	FILE* log = fopen(name.c_str(), "a+");
	fprintf(log, "%s", str); 
	fclose(log);
}

