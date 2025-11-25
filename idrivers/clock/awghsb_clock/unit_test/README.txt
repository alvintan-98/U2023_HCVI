

PURPOSE : Test AWGHSB/SWGHSB with actual Hardware

OWNER   : Ken Basque

Created : June 24 2013

History :   01/12/2011  kbasque  Created

SUPPORTED TESTER  :  X-Series LX/MX/EX, and Phoenix

REQUIRED HARDWARE :  AWGHSB[3..4] or SWGHSB[3..4]  AND DIGHSB[1..2]

REQUIRED LOADBOARD:  HSB LOOPBACK LOADBOARD ( PART #: 954-1210-00 )

    DSP.SetSampleRate      ("Ramp", test[i].sampleRate);
    DSP.GetSampleRate      ("SourceWave", pins);

INSTRUCTIONS:
    HUT mainly tests functionality of awghsb.  Most of validation and other verification of awghsb syntaxes 
    syntaxes and their overridden methods are (to be) tested in the EUT.
pwd
