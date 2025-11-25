
///////////////////////////////////////////////////////
//
//              DIGITAL APPS DRIVER
//
//
///////////////////////////////////////////////////////

#ifndef         DIGITAL_APPS_DRVR_H
#define         DIGITAL_APPS_DRVR_H

#include "DIGITAL_SUPPORT.h"

namespace UTL
{


//      methods only; no data
class UTL_DIGITAL
{

public:


    // 1. DIGITAL CONNECTION


    static void Connect (const PinML& Pins, const DigitalConnectPathS& Path);



    static void Disconnect (const PinML& Pins, const DigitalConnectPathS& Path, bool instrToMatrix);
    static void Disconnect (const PinML& Pins, const DigitalConnectPathS& Path);



    static ConnectStateM1D GetConnectState (const PinML& Pins, const DigitalConnectPathS& Path);

    static ConnectStateM GetConnectState (const PinM& Pin, const DigitalConnectPathS& Path);


    // 2. DIGITAL LEVELS



    static void SetVih (const PinML& Pins, const FloatM& Vih);
    static void SetVih (const PinML& Pins, const FloatM1D& Vih);



    static void SetVil (const PinML& Pins, const FloatM& Vil);
    static void SetVil (const PinML& Pins, const FloatM1D& Vil);



    static void SetVihVil (const PinML& Pins, const FloatM& Vih, const FloatM& Vil);
    static void SetVihVil (const PinML& Pins, const FloatM1D& Vih, const FloatM1D& Vil);



    static FloatM   GetVih (const PinM& Pin);
    static FloatM1D GetVih (const PinML& Pins);



    static FloatM   GetVil (const PinM& Pin);
    static FloatM1D GetVil (const PinML& Pins);



    static void SetVoh (const PinML& Pins, const FloatM& Voh);
    static void SetVoh (const PinML& Pins, const FloatM1D& Voh);
    static void SetVoh (const PinML& Pins, const FloatM& Voh, const FloatM& VohHyst);
    static void SetVoh (const PinML& Pins, const FloatM1D& Voh, const FloatM1D& VohHyst);



    static void SetVol (const PinML& Pins, const FloatM& Vol);
    static void SetVol (const PinML& Pins, const FloatM1D& Vol);
    static void SetVol (const PinML& Pins, const FloatM& Vol, const FloatM& VolHyst);
    static void SetVol (const PinML& Pins, const FloatM1D& Vol, const FloatM1D& VolHyst);



    static void SetVohVol (const PinML& Pins, const FloatM& Voh, const FloatM& Vol);
    static void SetVohVol (const PinML& Pins, const FloatM1D& Voh, const FloatM1D& Vol);



    static FloatM   GetVoh (const PinM& Pin);
    static FloatM1D GetVoh (const PinML& Pins);



    static FloatM   GetVol (const PinM& Pin);
    static FloatM1D GetVol (const PinML& Pins);



    static void SetIoh (const PinML& Pins, const FloatM& Ioh);
    static void SetIoh (const PinML& Pins, const FloatM1D& Ioh);
    static void SetIoh (const PinML& Pins, const FloatM& Ioh, const FloatM& Irange);
    static void SetIoh (const PinML& Pins, const FloatM1D& Ioh, const FloatM1D& Irange);



    static void SetIol (const PinML& Pins, const FloatM& Iol);
    static void SetIol (const PinML& Pins, const FloatM1D& Iol);
    static void SetIol (const PinML& Pins, const FloatM& Iol, const FloatM& Irange );
    static void SetIol (const PinML& Pins, const FloatM1D& Iol, const FloatM1D& Irange );



    static void SetVref (const PinML& Pins, const FloatM& Vref);
    static void SetVref (const PinML& Pins, const FloatM1D& Vref);



    static void SetRlv(const PinML& Pins, const FloatM& Rlv);
    static void SetRlv(const PinML& Pins, const FloatM1D& Rlv);



    static void SetClv(const PinML& Pins, const FloatM& Clv);
    static void SetClv(const PinML& Pins, const FloatM1D& Clv);



    static void SetIohIol (const PinML& Pins, const FloatM& Ioh, const FloatM& Iol, const FloatM& Vref);
    static void SetIohIol (const PinML& Pins, const FloatM1D& Ioh, const FloatM1D& Iol, const FloatM1D& Vref);



    static FloatM   GetIoh (const PinM& Pin);
    static FloatM1D GetIoh (const PinML& Pins);



    static FloatM   GetIohRange (const PinM& Pin);
    static FloatM1D GetIohRange (const PinML& Pins);



    static FloatM   GetIol (const PinM& Pin);
    static FloatM1D GetIol (const PinML& Pins);



    static FloatM   GetIolRange(const PinM& Pin);
    static FloatM1D GetIolRange(const PinML& Pins);



    static FloatM   GetVref(const PinM& Pin);
    static FloatM1D GetVref(const PinML& Pins);



    static FloatM GetRlv(const PinM& Pin);
    static FloatM1D GetRlv(const PinML& Pins);



    static FloatM GetClv(const PinM& Pin);
    static FloatM1D GetClv(const PinML& Pins);



    static void SetVch (const PinML& Pins, const FloatM& Vch);
    static void SetVch (const PinML& Pins, const FloatM1D& Vch);



    static void SetVcl (const PinML& Pins, const FloatM& Vcl);
    static void SetVcl (const PinML& Pins, const FloatM1D& Vcl);



    static void SetVchVcl (const PinML& Pins, const FloatM& Vch, const FloatM& Vcl);
    static void SetVchVcl (const PinML& Pins, const FloatM1D& Vch, const FloatM1D& Vcl);



    static FloatM   GetVch (const PinM& Pin);
    static FloatM1D GetVch (const PinML& Pins);



    static FloatM   GetVcl (const PinM& Pin);
    static FloatM1D GetVcl (const PinML& Pins);

// @cond DoNotProcess


    static FloatM   GetVohHysteresis (const PinM& Pin);
    static FloatM1D GetVohHysteresis (const PinML& Pins);
// @endcond



    static FloatM   GetVolHysteresis (const PinM& Pin);
    static FloatM1D GetVolHysteresis (const PinML& Pins);



    // 3. DIGITAL PIN MODES


    static void SetInstrumentMode (const PinML& Pins, const StringM& Mode);
    static void SetInstrumentMode (const PinML& Pins, const StringM1D& Modes);



    static StringM GetInstrumentMode (const PinM& Pin, const StringS& Mode);
    static StringM1D GetInstrumentMode (const PinML& Pins, const StringS& Mode);



    static void SetDriveMode (const PinML& Pins, const DigitalDrvModeM& Mode);
    static void SetDriveMode (const PinML& Pins, const DigitalDrvModeM1D& Mode);



    static DigitalDrvModeM   GetDriveMode (const PinM& Pin);
    static DigitalDrvModeM1D GetDriveMode (const PinML& Pins);



    static void SetCompareMode (const PinML& Pins, const DigitalCmpModeM& Mode);
    static void SetCompareMode (const PinML& Pins, const DigitalCmpModeM1D& Mode);



    static DigitalCmpModeM   GetCompareMode (const PinM& Pin);
    static DigitalCmpModeM1D GetCompareMode (const PinML& Pins);



    static void SetLoadMode (const PinML& Pins, const DigitalLoadModeM& Mode);
    static void SetLoadMode (const PinML& Pins, const DigitalLoadModeM1D& Mode);



    static DigitalLoadModeM   GetLoadMode (const PinM& Pin);
    static DigitalLoadModeM1D GetLoadMode (const PinML& Pins);



    // 4. DIGITAL PIN STATES


    static void SetDriveState (const PinML& Pins, const DigitalDrvStateM& State);
    static void SetDriveState (const PinML& Pins, const DigitalDrvStateM1D& State);



    static DigitalDrvStateM   GetDriveState (const PinM& Pin);
    static DigitalDrvStateM1D GetDriveState (const PinML& Pins);



    static void ReadCompareState (const PinM& Pin, DigitalCmpStateM &State, const DigitalCmpStateM& SimulatedValue);
    static void ReadCompareState (const PinML& Pins, DigitalCmpStateM1D &State, const DigitalCmpStateM& SimulatedValue);
    static void ReadCompareState (const PinML& Pins, DigitalCmpStateM1D &State, const DigitalCmpStateM1D& SimulatedValue);



    static TMResultM TestCompareState (const PinM& Pin, const DigitalCmpStateM& State, const TMResultM& SimResult = TM_PASS); 
    static TMResultM TestCompareState (const PinML& Pin, const DigitalCmpStateM& State, const TMResultM& SimResult = TM_PASS); 
    static TMResultM TestCompareState (const PinML& Pins, const DigitalCmpStateM1D& State, const TMResultM& SimResult = TM_PASS);
     



    static TMResultM TestCompareStateSequential(const PinML& Pins, const DigitalDrvStateM1D& SetState, const DigitalCmpStateM1D& TestState, const FloatM1D& Delay, const TMResultM& SimResult = TM_PASS);


    // DIGITAL TIMING EXCEPTIONS
 


    static void AdjustPeriod (const StringS &periodExprName, const FloatM &value); 



    static void AdjustFrequency (const StringS &periodExprName, const FloatM &value); 



    static FloatM GetPeriod (const StringS &periodExprName);



    static FloatM GetFrequency (const StringS &periodExprName);



    static void AdjustTiming (const PinML &pins, const StringS &markerExprName, const FloatM &value);
    static void AdjustTiming (const PinML &pins, const StringS &markerExprName, const FloatM1D &value);



    static FloatM1D GetTiming (const PinML &pins, const StringS &markerExprName);




    // 7. DIGITAL BURST CONTROL





    static void StartPattern (const StringS& Name, const BoolS& EnableDlog = false);
    static void StartPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog = false);



    static void ExecutePattern (const StringS& Name);



    static TMResultM TestPattern (const StringS& Name, const BoolS &EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);
    static TMResultM TestPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);



    static void WaitForPattern ();



    static TMResultM WaitForPatternResult (const TMResultM& SimulatedValue);



    static void AbortPattern ();



    static void ReadPatternStatus (DigitalPatternStatusM &status);
    static void ReadPatternStatus (DigitalPatternStatusM &status, const DigitalPatternStatusM& SimulatedValue);



    static IntM GetNumPatternInfoRecs ();



    static DigitalPatternInfoStruct GetPatternInfo ();



    static DigitalPatternPinStruct GetPatternPinInfo ();



    static BoolS GetScanInfoAvailable ();



    static IntM GetNumScanFails ();



    static DigitalScanInfoStruct GetScanInfo ();



    static void SetJSRIAddress (const StringM& Label);



    static StringM GetJSRIAddress ();



    static void SetActiveKeepAlivePattern (const Pattern& Pattrn );



    static void ClearActiveKeepAlivePattern ();



    static Pattern GetActiveKeepAlivePattern ();



    // 8. DIGITAL FLAGS AND COUNTERS


    static void SetFlag (const DigitalFlagS& Flag, const BoolM& Value);



    static void ReadFlag (const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue); 



    static void ReadFlag (const PinM& Pin, const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue);
    static void ReadFlag (const PinML& Pins, const DigitalFlagS& Flag, BoolM1D &Value, const BoolM& SimulatedValue);



    static BoolM WaitForFlag (const DigitalFlagS& Flag, const BoolM& Value);



    static void ReadCounter (const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue); 



    static void ReadCounter (const PinM& Pin, const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue);
    static void ReadCounter (const PinML& Pins, const DigitalCounterS& Counter, UnsignedM1D &Value, const UnsignedM& SimulatedValue);



    // 9. DIGITAL FAIL LOG


    static DigitalPackedFailsStruct CaptureFailCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxFailCycles);



    static DigitalPackedFailsStructArray CaptureDomainFailCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxFailCycles);



    static DigitalPackedFailsStruct CaptureAllCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxCycles);



    static DigitalPackedFailsStructArray CaptureAllDomainCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxCycles);




    // 10. DIGITAL PARAMETER SEARCH 


    static void SetupSearch (const PinML& Pins, const Parameter& Param,  const FloatS& Minimum, const FloatS& Maximum);
    static void SetupSearch (const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum, const StringS& Name);



    static UnsignedM1D ExecuteSearchStep (const StringS& Name, const FloatM1D& Value);



    static void RestoreSearchParam ();



    static DigitalSearchStatusM ExecuteSearch (const PinML& Pins, const Axis& AxisObject, const StringS& Name, const DigitalSearchAlgorithmS& Algorithm);



    static void ReadSearchResult (FloatM1D &Result, const FloatM1D& SimulatedValue);



    static void ReadSearchAllPass (FloatM &Result, const FloatM& SimulatedValue);



    static void ReadSearchLastPass (FloatM &Result, const FloatM& SimulatedValue);





    // 11. DIGITAL MEMORY TEST



    static void ProcessMemoryBISTData (const DigitalBISTDataStruct& Data, BitMap& Map, const CollectModeS& CollectMode, const StringS& FrameDescriptor, const UnsignedS& MemoryNumber, DigitalMemoryResultM& Result);





    // 12. DIGITAL DSP SEND


    static void DefineParallelSend (const PinML& Pins, const StringS& Name, const UnsignedS& WordCount);
    static void DefineParallelSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const UnsignedS& WordCount);
    static void DefineParallelSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const StringS& GroupName, const UnsignedS& WordCount);



    static void DefineSerialSend (const PinML& Pins, const StringS& Name, const UnsignedS& WordCount, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
    static void DefineSerialSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const UnsignedS& WordCount, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
    static void DefineSerialSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const StringS& GroupName, const UnsignedS& WordCount, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);



    static StringS1D GetSendNames ();



    static DigitalSendInfoStruct GetSendInfo (const StringS& Name);



    static void ClearSend (const StringS& Name);



    static void ClearAllSends ();



    static void LoadSend (const StringS& Name, const UnsignedM1D& DataM);
    static void LoadSend (const StringS& Name, const UnsignedM1D& Data, const UnsignedM& Offset, const UnsignedM& WordCount);
    static void LoadSend (const StringS& Name, const UnsignedM1D& Data, const UnsignedM& Offset, const UnsignedM& WordCount, const UnsignedM& Ratio);



    static void StartSend (const StringS& Name);
    static void StartSend (const StringS1D& Names);
    static void StartSend (const StringS& Name, const UnsignedM1D& Offset, const UnsignedM1D& WordCount, const DigitalSendSwitchModeS& SwitchMode);
    static void StartSend (const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedM1D& WordCount, const DigitalSendSwitchModeS& SwitchMode);





    // 13. DIGITAL DSP CAPTURED


    static void DefineParallelCapture (const PinML& Pins, const StringS& Name, const UnsignedS& MaxWords);
    static void DefineParallelCapture (const PinML& Pins, const StringS& Name, const StringS& CaptureRef, const UnsignedS& MaxWords);



    static void DefineSerialCapture (const PinML& Pins, const StringS& Name, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
    static void DefineSerialCapture (const PinML& Pins, const StringS& Name, const StringS& CaptureRef, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);



    static StringS1D GetCaptureNames ();



    static DigitalCaptureInfoStruct GetCaptureInfo (const StringS& Name);



    static void ClearCapture (const StringS& Name);



    static void ClearAllCaptures ();



    static void StartCapture (const StringS& Name);
    static void StartCapture (const StringS1D& Names);
    static void StartCapture (const StringS& Name, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords);
    static void StartCapture (const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords);



    static BoolM WaitForCapture (const StringS& Name);



    static void ReadCapture (const StringS& Name, UnsignedM1D &Data, const UnsignedM1D& SimulatedValue);
    static void ReadCapture (const StringS& Name, const UnsignedM& Offset, const UnsignedS& WordCount, UnsignedM1D &Data, const UnsignedM1D& SimulatedValue);



    static void ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue);





    // 14. DIGITAL SYNCHRONIZATION OF INSTRUMENTS


    static void ConnectSyncRefs (const StringS& Name);



    static StringS1D GetSyncRefs (const StringS& Name);



    static void ConnectSyncRefTrigger (const StringS& SyncRef, const PinM& Pin, const DigitalCmpPathS& CmpPath, const EdgeTypeS& EdgeType, const DigitalTriggerModeS& TriggerMode);



    static void ConnectSyncRefClock (const StringS& SyncRef, const PinM& Pin, const DigitalCmpPathS& CmpPath, const EdgeTypeS& EdgeType);



    static void DisconnectSyncRefs ();



    static void DisconnectSyncRef (const StringS& SyncRef);



    static DigitalSyncRefInfoStruct GetSyncRefPinInfo (const StringS& SyncRef);
             



    static void ClearSyncRefTriggerLatch (const StringS& SyncRef);



    static void ConnectFlag (const DigitalFlagS& Flag, const StringS& SyncRef);



    static void DisconnectFlag (const DigitalFlagS& Flag);



    static StringS GetFlagSyncRef (const DigitalFlagS& Flag);





    // 15. DIGITAL MISCELLANEOUS


    static void SetTimeout (const FloatS& Timeout);



    static FloatS GetTimeout ();



    static void SetInvalidFloatValue (const FloatS& Value);



    static FloatS   GetInvalidFloatValue ();



    static void SetInvalidIntegerValue (const IntS& Value);



    static IntS   GetInvalidIntegerValue ();



    static void ModifyLoopCounter (const StringS& PatternLabel, const UnsignedM& Count);



    static void ModifyRepeatCounter (const StringS& Name, const UnsignedM& Value);



    static void Initialize (const PinML& Pins);



    static void GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint); 
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint); 
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint); 
    static void GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint); 
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint); 
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, IntS1D& MaxConstraint, IntS1D& MinConstraint); 
    static void GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint); 
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint); 
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint); 

    static TMResultM CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile);
    static TMResultM CalibrateTiming (const PinML& Pins, const StringS& CalObject, const BoolS& LoadFromFile, const StringS& FileName = UTL_VOID);
};

        extern  UTL_DIGITAL     DIGITAL;        /* Instantiated class for "DIGITAL.*" driver API calls */

}


#endif




