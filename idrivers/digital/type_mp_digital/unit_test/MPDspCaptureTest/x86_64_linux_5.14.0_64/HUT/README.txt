MPDspCaptureTest2SitesOnUniqueSlotsHUT.ut
MPDspCaptureTest2SitesMixed2PerSlotHUT.ut
MPDspCaptureTestSingleSiteSpans2SlotsHUT.ut
MPDspCaptureTest4SitesMixed2PerSlotHUT.ut

   Purpose: Tests the UTL API driver implementations for MP1 that are listed in the DSP Capture section of the Digital Syntax Reference.

   Owner:   Ta-Wei Po
   Created: 9-9-2013

   History:
   Date:        Name    Description of change                   
   ================================================
   07/11/2014   Kalai K Initial release.
   Apr 14, 2015 KG      Updated .una file to use Standard cal

   Supported Tester Model: DiamondX with MP1 instruments

        Required HW: Two MP1 boards
                                                 
        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: 
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL DSP_CAPTURE:
            DIGITAL.ClearAllCapture()
            DIGITAL.ClearCapture(const StringS& Name);
            DIGITAL.DefineParallelCapture(const PinML& Pins, const StringS& Name , const UnsignedS& MaxWords);
            DIGITAL.DefineParallelCapture(const PinML& Pins, const StringS& Name , const StringS& CaptureRef, const UnsignedS& MaxWords);
            DIGITAL.GetCaptureInfo(const StringS& Name);
            DIGITAL.GetCaptureNames();
            DIGITAL.ReadCapture(const StringS& Name, UnsignedM1D& Data, UnsignedM1D& SimulatedValue);
            DIGITAL.ReadCaptureWordCount(const StringS& Name, UnsingedM& Count, const UnsignedM& SimulatedValue);
            DIGITAL.StartCapture(const StringS& Name);
            DIGITAL.StartCapture(const StringS1D& Names);
            DIGITAL.WaitForCapture(const StringS& Name);
 
            The following are not applicable on MP and are not supported:

                DIGITAL.DefineSerialCapture(const PinML& Pins, const StringS& Name , const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
                DIGITAL.DefineSerialCapture(const PinML& Pins, const StringS& Name , const StringS& CaptureRef, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
            	DIGITAL.ReadCapture(const StringS& Name, UnsignedM1D& Offset, const UnsignedS& WordCount, UnsignedM1D& Data, UnsignedM1D& SimulatedValue); 
            	DIGITAL.StartCapture(const StringS& Names, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords);
            	DIGITAL.StartCapture(const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords);

   Instructions: Execute *HUT.ut from command line.


