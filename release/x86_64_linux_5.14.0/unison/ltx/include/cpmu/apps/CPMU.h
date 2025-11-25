//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CPMU.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic DC power (CPMU) instrument driver defines the APIs for all the CPMU physical instrument drivers.
// The stratigy is to have the generic driver provide the superset of all CPMU functions, and have the phyical 
// drivers ignor APIs that they cannot support.
// This module implements a set of CPMU properties that represent atomic parameters to a CPMU instrument,
// amd a set of APIs that breakdown a users function into property values.  The phyical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
// 
// IMPLEMENTATION:
// Data classes:
// CPMU_PR is the set of CPMU properties which represent the values that define the state of any CPMU pin.
// CPMU parameter enums which work with the generic APIs.
// UTL_CPMU class contains the API for unison users.
// The CPMU uses other generic drivers, namely VI.
// 
// 2008-01-16 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef		CPMU_APPS_DRVR_H
#define		CPMU_APPS_DRVR_H

#include <UnisonDriversCommon.h>
#include "../../vi/apps/VI.h"

namespace UTL
{


enum CPMU_CONSTR
    {
        CPMU_CONSTR_VFORCE,       /* force voltage range (FloatS1D) */
	CPMU_CONSTR_IFORCE,       /* force current range (FloatS1D) */
	CPMU_CONSTR_VCLAMP_MAX,   /* upper voltage clamp range (FloatS1D) */
	CPMU_CONSTR_VCLAMP_MIN,   /* lower voltage clamp range (FloatS1D) */
	CPMU_CONSTR_ICLAMP_MAX,   /* upper current clamp range (FloatS1D) */
	CPMU_CONSTR_ICLAMP_MIN,   /* lower current clamp range (FloatS1D) */
	CPMU_CONSTR_VMEASURE,     /* measure voltage range (FloatS1D) */
	CPMU_CONSTR_IMEASURE,     /* measure current range (FloatS1D) */
	CPMU_CONSTR_MEASURE_SAMPLES,  /* measure samples (UnsignedS1D) */
	CPMU_CONSTR_MEASURE_DELAY,  /* measure delay (FloatS1D) */
	CPMU_CONSTR_NUM 
    };


class UTL_CPMU
{
public:



    // Connect Execute

    static void    Connect         (const PinML& Pins);


    static void    Disconnect      (const PinML& Pins);



    static void    SetSwitchMode   (const PinML& Pins, const VISwitchModeM&   Mode);

    static void    SetSwitchMode   (const PinML& Pins, const VISwitchModeM1D& Mode);


    static void    Gate            (const PinML& Pins, const VIGateStateM&    State);
    static void    Gate            (const PinML& Pins, const VIGateStateM1D&  State);

    // Connect Get

    static ConnectStateM    GetConnectState    (const PinM&  Pins);
    static ConnectStateM1D  GetConnectState    (const PinML& Pins);



    static VISwitchModeM    GetSwitchMode      (const PinM&  Pins);

    static VISwitchModeM1D  GetSwitchMode      (const PinML& Pins);


    static VIGateStateM     GetGateState       (const PinM&  Pins);
    static VIGateStateM1D   GetGateState       (const PinML& Pins);


    // Clamps Execute


    static BoolM   SetClampsI  (const PinM&  Pins,  const FloatM&  Iclamp);
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM&   Iclamp);
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM1D& Iclamp);
    static BoolM   SetClampsI  (const PinM&  Pins,  const FloatM&  Imax, const FloatM&   Imin);
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM&   Imax, const FloatM&   Imin);
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM1D& Imax, const FloatM1D& Imin);

    

    static BoolM   SetClampsV  (const PinM&  Pins,  const FloatM&  Vmax, const FloatM&   Vmin);
    static BoolM1D SetClampsV  (const PinML& Pins, const FloatM&   Vmax, const FloatM&   Vmin);
    static BoolM1D SetClampsV  (const PinML& Pins, const FloatM1D& Vmax, const FloatM1D& Vmin);

    
    // Clamps Get

    static FloatM      GetClampImax    (const PinM&  Pins);
    static FloatM1D    GetClampImax    (const PinML& Pins);


    static FloatM      GetClampImin    (const PinM&  Pins);
    static FloatM1D    GetClampImin    (const PinML& Pins);



    static FloatM      GetClampVmax    (const PinM&  Pins);
    static FloatM1D    GetClampVmax    (const PinML& Pins);



    static FloatM      GetClampVmin    (const PinM&  Pins);
    static FloatM1D    GetClampVmin    (const PinML& Pins);


    // Force Execute

    static void ForceV (const PinML& Pins, const FloatM&   Vforce);
    static void ForceV (const PinML& Pins, const FloatM1D& Vforce);
    static void ForceV (const PinML& Pins, const FloatM&   Vforce, const FloatM&   Vrange);
    static void ForceV (const PinML& Pins, const FloatM1D& Vforce, const FloatM1D& Vrange);


    static void ForceI (const PinML& Pins, const FloatM&   Iforce);
    static void ForceI (const PinML& Pins, const FloatM1D& Iforce);
    static void ForceI (const PinML& Pins, const FloatM&   Iforce, const FloatM&   Irange);
    static void ForceI (const PinML& Pins, const FloatM1D& Iforce, const FloatM1D& Irange);


    static BoolM   Force (const PinM& Pins,    const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampValue);
    static BoolM1D Force (const PinML& Pins,   const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampValue);
    static BoolM1D Force (const PinML& Pins,   const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                          const FloatM1D& ForceRange, const FloatM1D& ClampValue);

    static BoolM   Force (const PinM& Pins,         const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue);
    static BoolM1D Force (const PinML& Pins,        const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue);
    static BoolM1D Force (const PinML& Pins,        const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                          const FloatM1D& ForceRange, const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue);

    static BoolM   Force (const PinM& Pins,         const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& MeasureRange,    const FloatM& ClampMaxValue,
                          const FloatM& ClampMinValue, VIForceControlS& ForceControl);
    static BoolM1D Force (const PinML& Pins,   const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& MeasureRange,
                          const FloatM& ClampMaxValue, const FloatM& ClampMinValue, VIForceControlS& ForceControl);
    static BoolM1D Force (const PinML& Pins,      const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                           const FloatM1D& ForceRange, const FloatM1D& MeasureRange,
                           const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue, VIForceControlS& ForceControl);
    // Force Get

    static FloatM      GetForceV       (const PinM&  Pins);
    static FloatM1D    GetForceV       (const PinML& Pins);


    static FloatM      GetForceVRange  (const PinM&  Pins);
    static FloatM1D    GetForceVRange  (const PinML& Pins);


    static FloatM      GetForceI       (const PinM&  Pins);
    static FloatM1D    GetForceI       (const PinML& Pins);


    static FloatM      GetForceIRange  (const PinM&  Pins);
    static FloatM1D    GetForceIRange  (const PinML& Pins);


    static VIForceTypeM    GetForceType(const PinM&  Pins);
    static VIForceTypeM1D  GetForceType(const PinML& Pins);


    // Measure Execute

    static void SetInvalidMeasureValue (const PinML& Pins, const FloatM&   Value);
    static void SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value);


    static void SetMeasureVRange    (const PinML& Pins, const FloatM&   Vrange);
    static void SetMeasureVRange    (const PinML& Pins, const FloatM1D& Vrange);


    static void SetMeasureIRange    (const PinML& Pins, const FloatM&   Irange);
    static void SetMeasureIRange    (const PinML& Pins, const FloatM1D& Irange);


    static void SetMeasureSamples   (const PinML& Pins, const UnsignedM&   Samples);
    static void SetMeasureSamples   (const PinML& Pins, const UnsignedM1D& Samples);


    static void SetMeasureDelay     (const PinML& Pins, const FloatM&   Delay);
    static void SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay);


    static void SetMeasureMethod    (const MeasureMethodS& Method);


    static void InitializeMeasure   (const PinML& Pins);


    static void ClearMeasurements   (const PinML& Pins);


    static void Measure (const PinM& Pins, const VIForceMeasureTypeS& ForceMeasureMode,
                         const MeasureMethodS& MeasureMethod, const FloatM& ForceValue,
                         const FloatM& ClampMaxValue, const FloatM& ClampMinValue, 
                         const VIConnectSequenceS& ConnectSequence,
                         const FloatS& SettlingDelay, const FloatM& MeasureRange, 
                         const VIMeasureModeS& MeasureMode, const UnsignedM& Samples,
                         const FloatM& MeasureDelay);
    static void Measure (const PinML& Pins, const VIForceMeasureTypeS& ForceMeasureMode,
                         const MeasureMethodS MeasureMethod, const FloatM1D ForceValue,
                         const FloatM1D ClampMaxValue, const FloatM1D ClampMinValue, 
                         const VIConnectSequenceS ConnectSequence,
                         const FloatS& SettlingDelay, const FloatM1D& MeasureRange,
                         const VIMeasureModeS& MeasureMode, const UnsignedM1D& Samples,
                         const FloatM1D& MeasureDelay);

    // Measure Get

    static FloatM      GetInvalidMeasureValue (const PinM&  Pins);
    static FloatM1D    GetInvalidMeasureValue (const PinML& Pins);


    static FloatM      GetMeasureVRange    (const PinM&  Pins);
    static FloatM1D    GetMeasureVRange    (const PinML& Pins);


    static FloatM      GetMeasureIRange    (const PinM&  Pins);
    static FloatM1D    GetMeasureIRange    (const PinML& Pins);


    static UnsignedM   GetMeasureSamples   (const PinM&  Pins);
    static UnsignedM1D GetMeasureSamples   (const PinML& Pins);


    static FloatM      GetMeasureDelay     (const PinM&  Pins);
    static FloatM1D    GetMeasureDelay     (const PinML& Pins);

    static MeasureMethodS GetMeasureMethod     ();


    static VIMeasureTypeM   GetMeasureType (const PinM&  Pins);
    static VIMeasureTypeM1D GetMeasureType (const PinML& Pins);


    static VIMeasureModeM   GetMeasureMode (const PinM&  Pins);
    static VIMeasureModeM1D GetMeasureMode (const PinML& Pins);


	

    static void MeasureVAverage    (const PinM&  pins, FloatM&   Result, const FloatM&   SimulatedValue);
    static void MeasureVAverage    (const PinML& pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static void MeasureVAverage    (const PinML& pins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static void MeasureVSamples    (const PinM&  pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static void MeasureVSamples    (const PinM&  pins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    static void MeasureVSamples    (const PinML& pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static void MeasureVSamples    (const PinML& pins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    static void MeasureIAverage    (const PinM&  pins, FloatM&   Result, const FloatM&   SimulatedValue);
    static void MeasureIAverage    (const PinML& pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static void MeasureIAverage    (const PinML& pins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static void MeasureISamples    (const PinM&  pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static void MeasureISamples    (const PinM&  pins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    static void MeasureISamples    (const PinML& pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static void MeasureISamples    (const PinML& pins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    static void ReadMeasureAverage (const PinM&  pins, FloatM&   Result, const FloatM&   SimulatedValue);
    static void ReadMeasureAverage (const PinML& pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static void ReadMeasureAverage (const PinML& pins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static void ReadMeasureGanged  (const PinML& pins, FloatM&   Result, const FloatM&   SimulatedValue);

    static void ReadMeasureSamples (const PinM&  pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static void ReadMeasureSamples (const PinM&  pins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    static void ReadMeasureSamples (const PinML& pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static void ReadMeasureSamples (const PinML& pins, FloatM2D& Result, const FloatM1D& SimulatedValue);
    static void ReadMeasureSamples (const PinML& pins, FloatM2D& Result, const FloatM2D& SimulatedValue);




    // Miscellaneous Execute

    static void Initialize      (const PinML& pins);


    static void GetConstraints(const PinML& Pins, CPMU_CONSTR Property, UnsignedS1D& MaxConstraint,
                                UnsignedS1D& MinConstraint);
    static void GetConstraints(const PinML& Pins, CPMU_CONSTR Property, FloatS1D&    MaxConstraint,
                                FloatS1D&    MinConstraint);


    static void        SetDebugTrace (const UnsignedS& Trace);

    static UnsignedS   GetDebugTrace (void);

    static void        SetDebugTrace (const PinML& Pins, const UnsignedS& Trace);

    static UnsignedS   GetDebugTrace (const PinML& Pins);

    UTL_CPMU( void );
    ~UTL_CPMU();
};
extern  UTL_CPMU CPMU;      /* Instantiated class for "CPMU.*" driver API calls */

}   // namespace UTL

#endif


