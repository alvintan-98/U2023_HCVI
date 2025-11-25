Instructions on how to update ThorRF plugin source code when receiving new ThorRF application
program from Ricky or other application engineer:

1. Download the package (e.g. Thor_20200114.tar.gz)

2. Copy the package to a local directory (e.g. /u/athongkh/tp/177809/20200114).

3. Unzip and untar the package as the following example.
    gunzip Thor_20200114.tar.gz
    tar -xvf Thor_20200114.tar

4. Here the direcoties and files to be compared with previous version in clearcase.
    .../Thor/
    .../Thor/Libraries/
    .../Thor/Libraries/Ecbits/
    .../Thor/Libraries/Ecbits/test_ecbits.cpp
    .../Thor/Libraries/Ecbits/ecbit.h
    .../Thor/Libraries/Ecbits/ecbit.cpp
    .../Thor/Libraries/NRP/
    .../Thor/Libraries/NRP/nrplib.h
    .../Thor/Libraries/NRP/nrpdef.h
    .../Thor/Libraries/NRP/thorpmeter.h
    .../Thor/Libraries/NRP/thorpmeter.cpp
    .../Thor/Libraries/SOLTMath/
    .../Thor/Libraries/SOLTMath/soltmath.cpp
    .../Thor/Libraries/SOLTMath/soltmath.h
    .../Thor/Libraries/Thor/
    .../Thor/Libraries/Thor/thor.cpp
    .../Thor/Libraries/Thor/thor.h
    .../Thor/Libraries/ThorDCV/
    .../Thor/Libraries/ThorDCV/thordcv.h
    .../Thor/Libraries/ThorDCV/thordcv.cpp
    .../Thor/Libraries/ThorDCVAuto/
    .../Thor/Libraries/ThorDCVAuto/thordcvauto.cpp
    .../Thor/Libraries/ThorDCVAuto/thordcvauto.h
    .../Thor/Libraries/main.cpp
    .../Thor/Program/
    .../Thor/Program/Verification.una
    .../Thor/Program/CheckerAuto.una
    .../Thor/Program/Checker.una
    .../Thor/Program/ResetRelayCounter.una
    .../Thor/Program/Thor_4_Sites.uno
    .../Thor/Program/Calibration.una
    .../Thor/Program/Thor_1_Site.uno
    .../Thor/Program/SimpleApp.una
    .../Thor/Program/PCBChecker.una
    .../Thor/Datalog/

5. Compare and update the previous version agsint the new version of a file.
    cd .../Thor/Libraries/Thor/
    Compare the previos version against the new version.
    ct diff -g /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Thor/thor.cpp thor.cpp
    If there is any difference, check out the plugin source code.
    ct co -nc /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Thor/thor.cpp
    Take the difference from the new version of thor.cpp to the plugin source code file.

    Repeat the same process on the next file until all files are done.

    Here are the plugin source code files:
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Ecbits/ecbit.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Ecbits/ecbit.cpp
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/NRP/nrpdef.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/NRP/nrplib.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/NRP/thorpmeter.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/NRP/thorpmeter.cpp
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/SOLTMath/soltmath.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/SOLTMath/soltmath.cpp
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Thor/thor.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Thor/thor.cpp
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/ThorDCV/thordcv.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/ThorDCV/thordcv.cpp
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/ThorDCVAuto/thordcvauto.h
    /vobs/source/plugins/rf_options/thor/adriver/thor_driver/ThorDCVAuto/thordcvauto.cpp

    If the API functions change in the new thor.h, need to update these files also:
    /vobs/source/plugins/rf_options/thor/adriver/include/thor.h
    /vobs/source/plugins/rf_options/thor/adriver/thor.cpp
    /vobs/source/plugins/rf_options/thor/adriver/unit_test/ThorLib.cpp

6.  Here are the list of things to look for when updating the plugin source code:
    - Need to update the revision number all places that applied.
      replace "20191217" with "20200114"
    - Need a space between a number and a unit as the following example:
      replace "15dBm" with "15 dBm"
      replace "100MHz" with "100 MHz"
      ...
    - When using currSite in an error message or datalog output, need to call getEnclosureSite():
      replace "currSite" with "getEnclosureSite(currSite)"
    - When outputting site text, need to call getSiteText():
      replace "thorPresentSites.GetText()" with "getSiteText(thorPresentSites.GetText())"
    - Need to call the wrapper functions when dataloging in DCV code:
      replace "DLOG.Value(...)" with "ThorDlog::Value(...)"
      replace "DLOG.AccumulateResults(...)" with "ThorDlog::AccumulateResults(...)"
    - Replace MEASUREMENTTYPE with ThorMeasureTypeS.
    - Replace "ThorRFPort" class with "const ThorPortS" enum.
    - Need to translate the ThorPort to port type and port index.
      At the begin of the function that use ThorPort, call the following functions:
      void ThorRF::SetThorPortPath(const ThorPortS &rfPort)
      {
          ThorPortTypeS const rfPortType(GetPortType(rfPort));
          UnsignedS const rfPortIndex(GetPortIndex(rfPort));
          ...
          replace "rfPort.GetPortType()" with "rfPortType"
          replace "rfPort.GetPortIndex()" with "rfPortIndex"
      }

7. Review the changes.
    - Compare the change between the previous version and new version of each file 
      and the change in the plugin source code:
      cd .../Thor/Libraries/Thor/
      ct diff -g /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Thor/thor.h thor.h &
      ct diff -pre -g /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Thor/thor.h &
      Make sure the changes in both places are correct.
    - Compare the new version of the file against the updated plugin source code:
      ct diff -g thor.h /vobs/source/plugins/rf_options/thor/adriver/thor_driver/Thor/thor.h
      There will be a lot difference but it is good to do this checking.

8. When finishing all updates, copy the new version of the file into clearcase.
    Check out the previous version of the file.
    ct co -nc /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Thor/thor.h
    Copy the new version of the file to the previous version in clearcase.
    cp thor.h /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Thor/thor.h

    Here are the list of previous version of the files in clearcase:
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Ecbits/ecbit.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Ecbits/ecbit.cpp
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Ecbits/test_ecbits.cpp
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/NRP/nrpdef.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/NRP/nrplib.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/NRP/thorpmeter.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/NRP/thorpmeter.cpp
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/SOLTMath/soltmath.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/SOLTMath/soltmath.cpp
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Thor/thor.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/Thor/thor.cpp
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/ThorDCV/thordcv.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/ThorDCV/thordcv.cpp
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/thordcvauto.h
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Libraries/thordcvauto.cpp

    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/Checker.una
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/Calibration.una
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/Verification.una
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/CheckerAuto.una
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/ResetRelayCounter.una
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/SimpleApp.una
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/Thor_1_Site.uno
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/Thor_4_Sites.uno
    /vobs/source/plugins/rf_options/thor/app_program/Thor/Program/PCBChecker.una

9. Build the following directories:
    cd /vobs/source/plugins/rf_options/thor/adriver
    cgmake
    cd /vobs/source/plugins/rf_options/thor/diag
    cgmake
    cd /vobs/source/plugins/rf_options/thor/app_program/Thor/Program
    MethodCompiler -force -f Checker.una
    MethodCompiler -force -f Calibration.una
    MethodCompiler -force -f Verification.una
    MethodCompiler -force -f CheckerAuto.una
    MethodCompiler -force -f ResetRelayCounter.una
    MethodCompiler -force -f SimpleApp.una
    MethodCompiler -force -f PCBChecker.una

10. Run DCV from SMC+
    launcher -f -sim THOR -m &
    Run Chk, Cal, and Vrf for all racks and enclosures in simulator and tester
    Run Reset Switch Counters in Utility task if needed.

11. Run DCV from the application programs:
    launcher -f -sim THOR &

    Load Checker.una
    Run chk
    Unload Checker.una

    Load Calibration.una
    Run cal
    Unload Calibration.una

    Load Verification.una
    Run cal
    Unload Verification.una

    Load and Run other programs if needed.

