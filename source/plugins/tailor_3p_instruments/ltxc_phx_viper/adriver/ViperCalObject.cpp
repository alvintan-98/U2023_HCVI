//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ViperCalObject.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "include/ViperCalObject.h"
#include "dev/UTLFocusFrequencySupport.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct CAL_FACTORS
{
	std::string name;
	int					num_keys;
	int					num_values;
};

CAL_FACTORS ViperCalFactors[] = 
{
	{"SRC RF",		2, 300},   //channel path 
	{"SRC IQ IMBALANCE",	2, 300},  //channel path, saved in the form [tone1,gain1,phase1,tone2,gain2..........tone100,gain100,phase100]
	{"SRC DC OFFSET",	2, 2},  //channel path
	{"MSR RF",		2, 1},  //channel path
	{"MSR IF",		3, 1},  //channel path filter
};









//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::VIPER_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
VIPER_CAL_OBJECT::VIPER_CAL_OBJECT() : UTL_CAL_OBJECT("VIPER", VIPER_COEFFICIENT_NUM, 0)
{
	_debug = getenv("VIPER_CAL_OBJECT");
	if (_debug) Debug("VIPER_CAL_OBJECT::VIPER_CAL_OBJECT(%d)\n", VIPER_COEFFICIENT_NUM);
	for (int i = 0 ; i < VIPER_COEFFICIENT_NUM ; i++)
	{
		myCalFactorDescriptors[i].name = ViperCalFactors[i].name;
		myCalFactorDescriptors[i].numOfKeys = ViperCalFactors[i].num_keys;
		myCalFactorDescriptors[i].numValues = ViperCalFactors[i].num_values;
	}
	myCalDataObject = new UTL_CAL_DATA(VIPER_COEFFICIENT_NUM, this, "SERIAL_NUMBERS");
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::~VIPER_CAL_OBJECT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
VIPER_CAL_OBJECT::~VIPER_CAL_OBJECT()
{
	if (_debug) Debug("VIPER_CAL_OBJECT::~VIPER_CAL_OBJECT()\n");
	for (int i = 0; i < myNumCalFactors; i++)
		myCalFactorDescriptors[i].name.clear();
	myCalFactorDescriptors.clear();
	delete myCalDataObject;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::SetupCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS VIPER_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS scope, PinML ports, BoolS use_service_fff, BoolS use_default_fff)
{
	if (_debug) Debug("VIPER_CAL_OBJECT::SetupCalObject(scope=%d, use_service_fff=%d, use_default_fff=%d)\n", (int)scope, (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F');
	//myCalDataObject->ClearCalData();
	createFFFMaps(use_service_fff, use_default_fff);
	return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::createFFFMaps()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void VIPER_CAL_OBJECT::createFFFMaps(BoolS use_service_fff, BoolS use_default_fff)
{


	if (_debug) Debug("VIPER_CAL_OBJECT::createFFFMaps(use_service_fff=%d, use_default_fff=%d)\n", (bool)use_service_fff ? 'T' : 'F', (bool)use_default_fff ? 'T' : 'F');

	// clear maps
	for (int mode = 1; mode <= 2; mode++)
		if (!FFFMap[mode-1].empty())
			FFFMap[mode-1].clear();

	// read FFF
	std::string fff = "/ltx/testers/";
	fff += getenv("LTX_TESTER");
	fff += "/calfiles/viper.csv";
	int num_records = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_RFCALCFG.csv" , true, fff.c_str(), true);
	if (_debug) Debug("  FFF=%s N=%ld\n", fff.c_str(), num_records);

	// populate the focus frequency maps with data read from the files
	for (int ff = 0; ff < num_records; ff++)
	{

		UTLFocusFrequencySupport::UTLFocusFrequencyStruct* data = UTLFocusFrequencySupport::GetFocusFreqData(ff);
		for (int port = 1 ; port <= 2 ; port++)
			AddToMap(port, data->frequency, data->mode == "RF_SETUP_SOURCE" ? 1 : 2);
	}

  // dump
  //for (int mode = 1; mode <= 2; mode++)
  //  if (!FFFMap[mode-1].empty())
  //    for (fffMap::iterator i_map = FFFMap[mode-1].begin(); i_map != FFFMap[mode-1].end(); i_map++)
  //    {
  //      printf("%d %d\n", i_map->first.first, i_map->first.second);
  //      doubleSet freq = i_map->second;
  //      for (freqIter i_freq = freq.begin() ; i_freq != freq.end() ; ++i_freq)
  //        printf("%f\n", *i_freq);
  //    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::AddToMap()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool VIPER_CAL_OBJECT::AddToMap(int port, double frequency, int mode, int port2)
{
	if (_debug) Debug("VIPER_CAL_OBJECT::AddToMap(port=%d, frequency=%f, mode=%d, port2=%d)\n", port, frequency, mode, port2);
	fffMapIter i_map = FFFMap[mode-1].find(std::pair<int,int>(port,port2));
	if (i_map != FFFMap[mode-1].end())
		i_map->second.insert(frequency);
	else
	{
		doubleSet frequency_list;
		frequency_list.insert(frequency);
		FFFMap[mode-1][std::pair<int,int>(port,port2)] = frequency_list;  
	}
	return true;
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::GetPortList()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFCalPortFreqList* VIPER_CAL_OBJECT::GetPortList(RFSetupModeS mode, RFAutoCalConnectModeS cal_loadboard_mode, RFPortListRestrictionS freq_restriction, fffMap(*myFuncPtr)(fffMap myFFFMaps))
{



	if (_debug) Debug("VIPER_CAL_OBJECT::GetPortList(mode=%d)\n", (int)mode);
	myCalPortFreqList.clear();
	if (!FFFMap[mode-1].empty())
	{
		for (fffMap::iterator i_map = FFFMap[mode-1].begin(); i_map != FFFMap[mode-1].end(); i_map++)
		{
      //printf("%d %d\n", i_map->first.first, i_map->first.second);
      //doubleSet freq = i_map->second;
      //for (freqIter i_freq = freq.begin() ; i_freq != freq.end() ; ++i_freq)
      //  printf("%f\n", *i_freq);

      char str[100];
			sprintf(str, "Slot1_VIPER_%d", i_map->first.first);
			PinML pin = str;
			doubleSet frequencies = i_map->second;
			if (frequencies.size())
			{
				int i = 0;
				FloatM1D frequencies_m1d(frequencies.size());
				for (doubleSet::iterator i_frequency = frequencies.begin() ; i_frequency != frequencies.end(); i_frequency++, i++)
					frequencies_m1d[SITE_1][i] = *i_frequency;
				TestFreqPortStructure myStruct(pin, frequencies_m1d, UTL_VOID, UTL_VOID);
				myCalPortFreqList.push_back(myStruct);
			}
		}
	}
	return &myCalPortFreqList;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VIPER_CAL_OBJECT::Debug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void VIPER_CAL_OBJECT::Debug(const char* format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	std::string name = getenv("HOME");
	name += "/viper.dbg";
	FILE* log = fopen(name.c_str(), "a+");
	fprintf(log, "%s", str); 
	fclose(log);
}

