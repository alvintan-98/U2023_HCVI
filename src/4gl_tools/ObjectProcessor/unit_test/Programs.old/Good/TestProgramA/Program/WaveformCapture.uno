Unison:SyntaxRevision1909.3;

__WaveformCapture WaveformCaptureEverythingIsSameInOther_AB {
    __Comment = "A WaveformCapture object comment in AB";
    __Start "1";
    __Stop "200";
    __Resolution "100pS";
    __Steps "15";
    __OnContinuousFunctionCall power_down;
    __ResultDatalog "DlogObj1";
    __Pins "AllPins" {
        __Enable __True;
        __Bus __True;
        __Merge EVW_Merge_All;
        __DriveEnable __True;
        __DriveSize "3";
        __ResponseSize "3";
        __ResponseVoh "5V";
        __ResponseVol "0V";
        __ScopeEnable __True;
        __ScopeDriveSize "10";
        __ScopeHi "3.2V";
        __ScopeLo "-200mV";
    }
    __Pins "P00 + P01" {
        __Merge EVW_Merge_DriveResponse;
        __DriveEnable __True;
        __DriveSize "4";
        __ResponseEnable __True;
        __ResponseSize "4";
        __ResponseVoh "4.0V";
        __ResponseVol "-1.0V";
        __ScopeDriveSize "10";
        __ScopeHi "3.1V";
        __ScopeLo "-100mV";
    }
}
