//==============================================================================
// APPS_MOD.h 
//==============================================================================

#include "../asl.h"
//#include "function.h"

extern enum RiseFallTime
{	RISETIME,
	FALLTIME
};

//extern int ActiveSites[256];
extern char module_project_path[180];
extern char module_pattern_dir[40];
extern char module_pattern_path[220];
extern void InitializeDeviceNumber();

extern double PI;

extern TimeMarker_t	tstart0, tstart1, tstart2; 
extern TimeValue_t		tdelta0, tdelta1, tdelta2;
extern double 	cummtimer0, cummtimer1, cummtimer2;

extern int GetActiveSiteCount();

extern void GetActiveSites(int mActiveSites[256]);

extern void PrintBinary(long Val);

extern void SaveFile(char filename[32], msDouble& DataArray);

extern void SaveFileMSWave(char filename[32], msWaveForm &WaveDataArray);

extern void Load_WaveformFile(int load_pins, UINT32 NUM_Samples, char waveform_name[80]);

extern void DigitizerNotComplete(int TestPins, msUInt captured_results);

extern void StartPrintTimer(bool startit, int timernum, char testname[128], bool printit);

extern msDouble DDPMeasFreq(int TestPin, double aptime, double expfreq, char patternfile[250], char startlabel[32], char stoplabel[32], int stoplabeloffset, double tmutimeout, msInt& tmustatus);

extern msDouble DDPMeasPropDelay(int StartTestPin, int StopTestPin, double maxtime, double expfreq, char patternfile[250], char startlabel[32], char stoplabel[32], int stoplabeloffset, double tmutimeout, msInt& dtmustatus);

extern msDouble DDPMeasRiseFall(int TestPin, enum RiseFallTime, double aptime, double exptime, char patternfile[250], char startlabel[32], char stoplabel[32], int stoplabeloffset, double tmutimeout, msInt& dtmustatus);

extern msDouble DCVI_lsearch(int InputTestPin, int OutputTestPin, double SourcePinClamp, char patternfile[250], char startlabel[32], bool DCVIMode, double st, double sp, double stp, double WaitTime = 1e-3, double WaitTimeFirstStep = 50e-3, bool restore = true); 

extern msDouble DCVI_bsearch(int InputTestPin, int OutputTestPin, double SourcePinClamp, char patternfile[250], char startlabel[32], bool DCVIMode, double st, double sp, long NumBits, double WaitTime = 1e-3, double FailedSearchVal = 0.0, bool restore = true); 



