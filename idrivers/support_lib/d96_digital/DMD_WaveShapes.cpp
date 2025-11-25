// ***************************************************************************** 
// DMD_WaveShapes.cpp
// ***************************************************************************** 

#include <DMD_WaveShapes.h>

// constructor
DMD_Waveform::
DMD_Waveform(int uniqueId) : UTL_BaseWaveformData(), _waveform_id(uniqueId), _needsSpecialHandling(false) {
}

// destructor
DMD_Waveform::
~DMD_Waveform() {
}

void DMD_WaveShapes::
GenerateDriveWaveforms() {

  // possible drive waveshapes
  int numWFs = (sizeof (DMD_DriveWaveforms) / DMD_NUM_EVENTS)/ sizeof (int);
  
  for (int wfIdx = 0; wfIdx < numWFs; ++wfIdx) {
    int numEvents = 0;
    bool hasDriveOn(false), hasDriveOther(false), hasBoth(false);
    // count number of events
    for (int eIdx = 0; eIdx < DMD_NUM_EVENTS; ++eIdx) {
      if (DMD_DriveWaveforms[wfIdx][eIdx] == UTL_FIRST_STATE) {
	hasBoth = (hasDriveOn & hasDriveOther);
	break;
      }
      if (DMD_DriveWaveforms[wfIdx][eIdx] == UTL_DR_P) { // drive on event
	hasDriveOn = true;
      }
      else if (DMD_DriveWaveforms[wfIdx][eIdx] < UTL_DR_P) { // all others
	hasDriveOther = true;
      }
      ++numEvents;
    }
    // create the waveform
    DMD_Waveform *wf = new DMD_Waveform(wfIdx);
    if (hasBoth) { // special handling needed for this wf
      wf->setSpecialHandlingNeeded();
    }
    // add events
    wf->AddEvents(DMD_DriveWaveforms[wfIdx], numEvents);
    // add new waveform to lib
    AddWaveform(*wf);
  }
}

void DMD_WaveShapes::
GenerateCompareWaveforms() {

  // possible compare waveshapes
  int numWFs = (sizeof (DMD_CompareWaveforms) / DMD_NUM_EVENTS)/ sizeof (int);
  
  for (int ii = 0; ii < numWFs; ++ii) {
    int numEvents = 0;
    // count number of events
    for (int jj = 0; jj < DMD_NUM_EVENTS; ++jj) {
      if (DMD_CompareWaveforms[ii][jj] == UTL_FIRST_STATE) {
	break;
      }
      ++numEvents;
    }
    // create the waveform
    DMD_Waveform *wf = new DMD_Waveform(ii);
    // add events
    wf->AddEvents(DMD_CompareWaveforms[ii], numEvents);
    // add new waveform to lib
    AddWaveform(*wf);
  }
}

// Build the table
void DMD_WaveShapes::
Initialize(UTL_TableWFType tType) {
  switch (tType) {
  case UTL_DriveWFType:
    // create Drive table
    GenerateDriveWaveforms();
    break;
  case UTL_CompareWFType:
    // create Compare table
    GenerateCompareWaveforms();
    break;
  default:
    // error detection
    break;
  }
}

// constructor
DMD_WaveShapes::
DMD_WaveShapes(UTL_TableWFType tType) : UTL_WaveformLib(tType) {
  // Initialize table
  Initialize(tType);
}

// destructor
DMD_WaveShapes::
~DMD_WaveShapes() {
  // do nothing for now
}

// external interfaces
