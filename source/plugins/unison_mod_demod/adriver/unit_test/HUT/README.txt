----------------------------------------------------------------
ModDemod HUT
----------------------------------------------------------------
SUPPORTED TESTERS : X, DMDx
HISTORY           : 04/27/23 updated with code to run RfPowerSweep tests on dmdx and pax, plus directory with apps runnable code


1. ModDemodHWTestHUT

   Purpose:      Test ModDemod library feaures on hardware
   Owner:        SW Modulation and Integration Team

   History:
   Date:         Name    Description of change
   ======================================================================
   04/27/23      lzakrajs updated with code to run RfPowerSweep tests on dmdx and pax, plus directory with apps runnable code


   Supported Testers : X-Series, DMDx ( ModDemodHWTestHUT.ut)

   Required Hardware : REDDRAGON Brick (single), 1 SWGHSB, 1 DIGHB/WDSP, 2 SGS-12G-MOD (2 Source Gens), 1 SGS-12G (LO)

   Required Loadboard: RF AUTOCAL LOADBOARD (PART #: 979-1365-20)


   Features TESTED:
   ------------

   RfPowerSweep:
      CW sweep with Internal trigger 
      CW sweep with bus trigger 
      Modulated Sweep with internal trigger 
      Modulated sweep with bus trigger 
      CW sweep with envelope measure 
      CW sweep with spectrum measure 
      Modulated sweep with envelope measure
      Modulated sweep with spectrum measure 
      PinML sweep 
      sweep capture optimization enabled/disabled


