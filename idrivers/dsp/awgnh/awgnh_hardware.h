#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "nh_awg_io.h"
#include "UnisonDriver.h"

#define MAX_FPGA_MEM_SIZE_2G_BITS    65536000*32
#define MAX_FPGA_MEM_16_BIT_WDS      MAX_FPGA_MEM_SIZE_2G_BITS/16
#define MAX_FPGA_SAMPLES             MAX_FPGA_MEM_16_BIT_WDS/4  //4 16-bit words per sample. I, Q, Icorrection, Qcorrection
#define FPGA_ALLOC_ERROR MAX_FPGA_SAMPLES+1

#define MAX_AWGNH_MARKERS 4


struct MarkerInfo{
  bool loaded;
  bool enabled;
  bool singleShot;
  bool validMarkers;;
  unsigned numMarkers;
  unsigned markers[MAX_AWGNH_MARKERS];
};

enum DATA_POINTERS
  {
    IptrBrick1 = 0,
    QptrBrick1,
    IptrCorrBrick1,
    QptrCorrBrick1,
    IptrBrick2,
    QptrBrick2,
    IptrCorrBrick2,
    QptrCorrBrick2,
    MAX_DATA_POINTERS
  };
enum BRICK_INDEX
  {
    BRICK_1_IDX = 0,
    BRICK_2_IDX,
  };

struct FPGAMemoryMap{
  unsigned int addr;
  unsigned int size;
  bool inUse;
};






void logStatus( const char *format, ...);
  /********************************************************
   * class AWGNH_HARDWARE
   **********************************************************/
class AWGNH_HARDWARE
{
private:
public:
  // constructor
  AWGNH_HARDWARE( );

  
  // destructor
  ~AWGNH_HARDWARE();
  

  void AddHardware(short slot);

   NH_IO_STATUS LoadWaveName		(unsigned int slot, unsigned int pin, const char *waveName, unsigned int numPoints, 
					 bool complex, double *waveData1, FloatS1D waveDataD, bool needNormalize, FloatS DUTImpedance,
					 double sampleRate = 0.0, bool scaling = false);

  bool NeedNormalize(unsigned slot, unsigned chan, const char *waveName);

  NH_IO_STATUS UnloadWaveName(const char *waveName);
  
  NH_IO_STATUS Prepare (unsigned int slot, unsigned int pin, const char *waveName, unsigned int offset, unsigned int numPoints, unsigned short loopCount, 
			unsigned interpolationRatio, bool lowSamplingMode, bool isRFModulation);

  NH_IO_STATUS Start (unsigned int slot,  bool triggered, bool upconversion = false);
  
  NH_IO_STATUS Stop			(unsigned int slot, unsigned int pin, bool triggered = false, bool holdLastVal = false);
 

  NH_IO_STATUS Start		(unsigned int slot, unsigned int pin, unsigned int startAddress, unsigned int numPoints, unsigned short loopCount=0, 
				 bool triggered=false, bool singlestep=false, unsigned int markerAddress = 0,bool singleShot=false,bool markerEnabled=false);



  bool GetWaveform(char * vaveName);

  void LoadMarkers(unsigned slot, AWG_IO::MARKER_SEL whichMarker, unsigned * markers, unsigned numMarkers,bool singleShot, const  char * waveName);
  void ClearMarkers(unsigned slot, AWG_IO::MARKER_SEL whichMarker, const  char * waveName);

private:
  struct WaveformMap{
    std::string waveformName;
    unsigned startAddr;  //In FPGA memory
    unsigned numPoints;
    unsigned selectSamples;//Waveform can be selected to run fewer than numPoints
    unsigned int slot;
    unsigned int pin;
    unsigned int offset;
    unsigned short loopCount;
    float sampleRate;
    //  unsigned * chanData[MAX_DATA_POINTERS];
    //  unsigned * Iptr;
    // unsigned * Qptr; 
    FloatS1D chanDoubleData[MAX_DATA_POINTERS];
    //  FloatS1D IptrDouble;
    //  FloatS1D QptrDouble;
    unsigned chanSize[MAX_DATA_POINTERS];
    //unsigned Isize;
    //unsigned Qsize;
    bool isWaveformLoaded[MAX_AWGNH_BRICKS];
    bool isRunning[MAX_AWGNH_BRICKS];
    bool zeroHold;
    unsigned interpolationRatio[MAX_AWGNH_BRICKS];
    unsigned swInterpolationRatio[MAX_AWGNH_BRICKS];
    bool isRFModulation;
    bool scaling;
  
    MarkerInfo markers[MAX_AWGNH_BRICKS][AWG_IO::MARKER_ALL];
    bool isMarkerLoaded;
    bool needNormalize[MAX_DATA_POINTERS]; //If was loaded with LoadWaveform we normalize and save wavePeakOutput(range)
    FloatS DUTImpedance[MAX_DATA_POINTERS];
  };

  unsigned int AllocateFPGAMemory(unsigned int numPoints);
  NH_IO_STATUS UnallocateFPGAMemory(unsigned int addr);
  void CleanupFPGAMemory(void);

  NH_IO_STATUS LoadWaveform(unsigned int slot, std::vector<WaveformMap>::iterator  it, unsigned interpolationRatio, bool lowSampleMode);

  NH_IO_STATUS LoadWaveform(unsigned int slot, unsigned int channel, std::vector<WaveformMap>::iterator  it, unsigned interpolationRatio, bool lowSampleMode);
  void PrepareMarkers(unsigned slot, std::vector<WaveformMap>::iterator it);

  std::vector<WaveformMap> my_waveformMap;
  std::vector<FPGAMemoryMap> my_memoryMap;
  WaveformMap * LastPrepareWave_Brick1;
  WaveformMap * LastPrepareWave_Brick2;
};
