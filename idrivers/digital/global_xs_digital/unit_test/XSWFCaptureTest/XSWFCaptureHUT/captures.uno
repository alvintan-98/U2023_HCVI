Unison:SyntaxRevision7.000000;


__WaveformCapture XSWFCapture {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
	__ResponseVoh "1.5V";
	__ResponseVol "1.5V";
  }
}

__WaveformCapture XSWFProgressCalcCapture {
  __Start "1";
  __Stop "400";
  __Resolution "1nS";
  __Steps "15";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  	__ScopeEnable __True;
	__ScopeHi "3V";
	__ScopeLo "0V";
  }
}


__WaveformCapture TrilevelExecXS {
  __Start "1";
  __Stop "250";
  __Resolution "1nS";
  __Steps "15";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecXS_Lores {
  __Start "1";
  __Stop "250";
  __Resolution "160nS";
  __Steps "15";
  __Pins "CapturePinsFX2" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecXS_Long {
  __Start "1";
  __Stop "50000000";
  __Resolution "5nS";
  __Steps "15";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecXS_LabelStart {
  __Start  "PatCPM.Mid_lab";
  __Stop "PatCPM.End_lab";
//  __Stop "300";
  __Resolution "1nS";
  __Steps "15";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture ScopeExecXS {
  __Start "1";
  __Stop "200";
  __Resolution "5nS";
  __Steps "10";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
      	__ScopeHi "3V";
	__ScopeLo "1V";
  }
}

__WaveformCapture MuxModeCapt {
  __Start "1";
  __Stop "200";
  __Resolution "5nS";
  __Steps "10";
  __Pins "CaptureMuxPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
    __ScopeHi "3V";
	__ScopeLo "1V";
  }
}

__WaveformCapture DiffModeCapt {
  __Start "1";
  __Stop "200";
  __Resolution "5nS";
  __Steps "10";
  __Pins "DiffPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __False;
      	__ScopeHi "3V";
	__ScopeLo "1V";
  }
}

__WaveformCapture All {
  __Start "1";
  __Stop "250";
  __Resolution "1nS";
  __Steps "15";
  __Pins "AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}
__WaveformCapture MultiStagesScopeCapt {
  __Start "1";
  __Stop "50000000";
  __Resolution "100ns";
  __Pins "CapturePins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
	__ScopeHi "1.2V";
	__ScopeLo "-200mV";
  }
}
