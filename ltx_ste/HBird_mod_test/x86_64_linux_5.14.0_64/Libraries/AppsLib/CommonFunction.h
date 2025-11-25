#include <Unison.h>
#include <UnisonDiag.h>
#include <sys/stat.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <exception>
#include <string>                      // for std::string
#include <stdio.h>
//#include <cstdlib>
#include "time.h"
#include "dirent.h"

#include <Dlog.h>
#include "DiagCommonSupport.h"
//using namespace std;

#ifndef RF32GLOBALS_H
#define RF32GLOBALS_H

#include <map>
#include <vector>

namespace Globals
{
	FloatS2D ReadSrcFile(StringS File, StringS NewUnits = "Hz");
	StringS1D SearchSrcFiles(StringS1D Headers, StringS Directory = "../Limits/");
	StringS SearchSrcFile(StringS FileName, StringS Directory = "../Limits/");
   void SetSavePath(StringS Path);  
	void PrintGlobals();
}
#endif

StringS DateTimeStamp();
StringS BoardSerVerRev(IntS slot);
int CalculateBin (int N, double Fs, double *Ftone);
void AC(int numPoints, FloatS1D inArray, double clkFreq, double chFreq,FloatS &outTHD_dB, FloatS &outSINAD_dB, FloatS &outSNHR_dB, FloatS &outSFDR_dB, FloatS &fundAmp_dBm);
float toiCalculate (int inPoints, float rfTone1Freq , float rfTone2Freq , float loFreq , float sampleFreq , FloatS1D timeArray);
FloatS  measureTHDLocal  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D timeArray, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin);
void ExtCoaxControl(FloatS freq, BoolS filter, BoolS Debug, BoolS Factory);
IntS PromptUserForOk(std::string message);
BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit);
void CoaxConnect(PinM CoaxRelayJ);
//StringS JConnections(PinML pin, BoolS MMCX, DSPConnectPathS Connect);
PinM JConnections(PinML pin, BoolS MMCX, DSPConnectPathS Connect, StringS& JConn);
void ConnectMMCX(PinML pin,  DSPConnectPathS Connect);
void ConnectSDUPower();
void CBitPath(IntS index);
//IntS firmwareRev(FloatS1D cpldRev,FLoatS1D fpgaRev);

/////////////////////////////////////////////////////////////////////
//=======================================================


