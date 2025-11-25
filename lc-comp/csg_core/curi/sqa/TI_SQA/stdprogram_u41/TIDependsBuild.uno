Unison:U0.2:S4.3;

__TestProg TIDependsBuild {
        __SearchPaths {
          "./";
        }
}

__ApplicationLibrary TIDependsLib {
   __LibraryPath = "./";
   __BuildPath = "./tmpfiles";
   __LibraryType = __Debug;
   __Source = "./TIDepends.cpp";
   __IncludePath = "/opt/ltx/ltx_os/customer/include";
   __IncludePath = "./";
   __CompilerFlags = "-g -DLINUX -DUNISON";
   __DependsOnLibrary = "libTWPDLLib.un.so";
   __DependsOnLibrary = "libAddEnumsLib.un.so";
   __DependsOnLibrary = "libGetIOPinsLib.un.so";
   __DependsOnLibrary = "libGetPowerPinsLib.un.so";
   __DependsOnLibrary = "libPinGetLib.un.so";
   __DependsOnLibrary = "libPinMakeArrayLib.un.so";
   __DependsOnLibrary = "libReadOperatorInputsLib.un.so";
   __DependsOnLibrary = "libTIatoiLib.un.so";
   __DependsOnLibrary = "libTIClearRestartFlowLib.un.so";
   __DependsOnLibrary = "libTIGetBinNameLib.un.so";
   __DependsOnLibrary = "libTIGetHwBinLib.un.so";
   __DependsOnLibrary = "libTIGetProgVarsLib.un.so";
   __DependsOnLibrary = "libTIGetSubStringLib.un.so";
   __DependsOnLibrary = "libTIGetThreadNameLib.un.so";
   __DependsOnLibrary = "libTIitobLib.un.so";
   __DependsOnLibrary = "libTIReadSCMLib.un.so";
   __DependsOnLibrary = "libTIReadDieIDTWLib.un.so";
   __DependsOnLibrary = "libTIPinROffsetLib.un.so";
   __DependsOnLibrary = "libTIGetPinInstrumentLib.un.so";
   __DependsOnLibrary = "libTIInitializeVariablesLib.un.so";
   __DependsOnLibrary = "libTILoadBoardCheckLib.un.so";
   __DependsOnLibrary = "libTIMergeStringLib.un.so";
   __DependsOnLibrary = "libTIitoaLib.un.so";
   __DependsOnLibrary = "libTIKeyHandlerLib.un.so";
   __DependsOnLibrary = "libTICREStestLib.un.so";
   __DependsOnLibrary = "libTIGetTesterResourcesLib.un.so";
   __DependsOnLibrary = "libTIBinTableLib.un.so"; 
   __DependsOnLibrary = "libTICaptureFailsLib.un.so"; 
   __DependsOnLibrary = "libTIHyperShmootalogLib.un.so";
   __DependsOnLibrary = "libTIMemoryMethodsLib.un.so";
   __DependsOnLibrary = "libTIFreqSortLib.un.so";
   __DependsOnLibrary = "libTIEfuseProgLib.un.so";
   __DependsOnLibrary = "libTIEfuseDevIDLib.un.so";
   __DependsOnLibrary = "libTIUpdateVectorsLib.un.so";
   __DependsOnLibrary = "libTIDecodeDieIDLib.un.so";
   __DependsOnLibrary = "libTIRingOscTestLib.un.so";
   __DependsOnLibrary = "libTIZSetupTestLib.un.so";
   __DependsOnLibrary = "libTIXTRTestLib.un.so";
   __DependsOnLibrary = "libTIDigMiniDiagsLib.un.so";
}
