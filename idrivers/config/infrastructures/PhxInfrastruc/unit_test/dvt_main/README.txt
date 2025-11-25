This unit test builds dvt_main in $SQA_TESTS/unit_test/SUT/idrivers/config/infrastructures/PhxInfrastruc/dvt_main/$ARCH
This is NOT automatically built during the build process, it must be built manually when you intend to use it.
This is used to test performance of the testerbus architecture on a real tester. While it runs in SIM, it is not terribly useful.
Note that you must be in the built view for it to run.

The following arguments are accepted.
  -pause       :: Pause with CIN for attaching debugger.
  -displayall  :: Display all test info.
  -displayraw  :: Display raw dma log info.
  -slot=n      :: Slot/Instrument to use. (THCTL - Slot30 is default)
  -skipReg     :: Skip Register speed test.
  -usedma      :: Use dma in testing.
  -nodma       :: Do not use dma in testing.
  -bigsize     :: Size for big dma transfer (262144 dflt).
  -eeps=x,y,z  :: List of eeproms to test access speed.
  -pats=1,2,3  :: Pattern ids for eeprom test.
  -patsize=n   :: Size of eeprom buffer to write.
  -patstart=n  :: Start location in eeprom to write.

 ** ThreadPerformance tests: use 'setenv COSMOS_THREADPOOL_LIMIT #' to limit thread size
  -tperf=<ritems> :: Do Thread Perfomance test on rsrcItems.
  -tplog=flags :: Dlog bit flags 0x0f.  0 - no extra info
  -tpdly=usdly :: UsDly used for small delay tests.

   History:
   Date:    Name       Description of change
   ================================================
   ??/??/?? wfritzsc   Initial creation
   07/25/17 rpoffen    Modify it to be 64 bit compilation compatible (SPR 168644)
   03/21/23 rpoffen Update README.txt (this file) to reflect proper runtime path since deconstruction
