Unison:SyntaxRevision7.000000;


__WaveformCapture GXWFCapture {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_GXPins+D1_AllPins+D2_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture D96GXWFCapture {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_D96Pins+D1_AllPins+D2_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture D96WFCapture {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_D96Pins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture GXWFProgressCalcCapture {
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


__WaveformCapture MPWFProgressCalcCaptureGX_GX {
  __Start "1";
  __Stop "10";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_GXPins" {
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

__WaveformCapture TrilevelExecGXCapture {
  __Start "1";
  __Stop "250";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_GXPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecGX_GXCapture {
  __Start "6";
  __Stop "250";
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

__WaveformCapture TrilevelExecGX_GX_LongCapture {
  __Start "1";
  __Stop "50000000";
  __Resolution "5nS";
  __Steps "15";
  __Pins "D1_GA00" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __False;
	__ResponseEnable __True;
  }
  __Pins "D2_GA00" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __False;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecGX_D96Capture {
  __Start "1";
  __Stop "250";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_D96Pins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
  __Pins "D0_GXPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture TrilevelExecGX_LabelStartCapture {
  __Start "MTD_GX_API.LabelA";
  __Stop "300";
  __Resolution "1nS";
  __Steps "15";
  __Pins "D0_GXPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ResponseEnable __True;
  }
}

__WaveformCapture WfcNegativeTestInvalidStartLabel {
  __Start "MTD_GX_API.NoLabel";
  __Stop "1";
  __Resolution "5.0nS";
  __Pins "D1_AllPins" {
	  __Enable __True;
	  __Merge EVW_Merge_All;
 	  __DriveEnable __True;
	  __ResponseEnable __True;
  }
}
__WaveformCapture WfcNegativeTestUnsupportedStopLabel {
  __Start "1";
  __Stop "MTD_GX_API.LabelA";
  __Resolution "5.0nS";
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
  __Resolution "5.0nS";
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
  __Resolution "5.0nS";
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
  __Resolution "5.0nS";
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
	  __ScopeHi "100V";
	  __ScopeLo "0V";
  }
}

__WaveformCapture ScopeExecGX_GXCapture {
  __Start "1";
  __Stop "200";
  __Resolution "5nS";
  __Steps "10";
  __Pins "D1_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
      	__ScopeHi "2V";
	__ScopeLo "1V";
  }
  __Pins "D2_AllPins" {
	__Enable __True;
	__Merge EVW_Merge_All;
	__DriveEnable __True;
	__ScopeEnable __True;
      	__ScopeHi "2V";
	__ScopeLo "1V";
  }
}

__WaveformCapture CaptureFor161364 {
  __Stop "64";
  __Resolution "1ns";
  __Pins "D0_GXPinsA" {
    __Enable __True;
    __Merge EVW_Merge_All;
    __DriveEnable __True;
    __ResponseEnable __True;
  }
}
