Unison:SyntaxRevision7.000000;


__WaveformCapture MPWFCaptureMPD96 {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_AllPins+D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecMP {
  __Start "1";
  __Stop "300";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture MPExpectCapture {
  __Start "1";
  __Stop "100";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_PatternPins+D2_PatternPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
  }
}

__WaveformCapture MPWFCaptureMP {
  __Start "1";
  __Stop "100";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture MPWFCaptureD96 {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture MPWFCaptureMP_D96 {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_AllPins+D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}


__WaveformCapture MPWFProgressCalcCaptureMP {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}


__WaveformCapture MPWFProgressCalcCaptureMP_MP {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
  __Pins "D2_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecMP_D96_MTD {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecMP_MTD {
  __Start "1";
  __Stop "128";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
  __Pins "D2_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecMP_LabelStart {
  __Start "MP.Label1";
  __Stop "300";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture WfcNegativeTestInvalidStartLabel {
  __Start "MTD_MP.NoLabel";
  __Stop "1";
  __Resolution "W0_per/10";
  __Pins "D1_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __True;
	  __ResponseEnable __True;
  }
}
__WaveformCapture WfcNegativeTestUnsupportedStopLabel {
  __Start "1";
  __Stop "MTD_MP.Label1";
  __Resolution "W0_per/10";
  __Pins "D1_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __True;
	  __ResponseEnable __True;
  }
}
__WaveformCapture WfcNegativeTestOutofRangeStopCycle {
  __Start "1";
  __Stop "214748360";
  __Resolution "W0_per";
  __Pins "D1_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __True;
	  __ResponseEnable __True;
  }
}
__WaveformCapture WfcNegativeTestOutofRangeStartCycle {
  __Start "10000";
  __Stop "10";
  __Resolution "W0_per/10";
  __Pins "D1_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __True;
	  __ResponseEnable __True;
  }
}
__WaveformCapture WfcNegativeTestOutofRangeVoh {
  __Start "1";
  __Stop "5";
  __Resolution "W0_per";
  __Steps "15";
  __Pins "D1_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __True;
	  __ResponseEnable __True;
	  __ResponseVoh "1000.0V";
  }
  __Pins "D2_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __False;
  	__ScopeEnable __True;
	  __ScopeHi "1V";
	  __ScopeLo "0V";
  }
}
