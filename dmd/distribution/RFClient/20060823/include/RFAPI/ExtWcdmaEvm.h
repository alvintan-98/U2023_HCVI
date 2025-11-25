
/*============================================================================*
 |                                                                            |
 | Copyright (C) 2006, Credence Systems Corp.                                 |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence Systems Corporation. No part of this  |
 | program may be copied, transmitted, or duplicated by any means without     |
 | prior written approval of Credence Systems Corporation.                    |
 |                                                                            |
 *============================================================================*/



#ifndef ExtWcdmaEvm_h
#define ExtWcdmaEvm_h



#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "ExtMeasurement.h"
#include "Waveform.h"

/*============================================================================*
   Smart pointer to an ExtWcdmaEvm
 *============================================================================*/

class ExtWcdmaEvm;
typedef CSRefPtr<ExtWcdmaEvm> ExtWcdmaEvmPtr;



/*============================================================================*
   The ExtWcdmaEvm measurement provides an indication of how much power is
   being generated in bands other than the occupied band for the EDGE RF
   standard. The answer is provided as a ratio between the power in the
   occupied band and the power in adjacent and alternate bands. The ratios
   are available as unnormalized ratios or normalized with respect to the
   bandwidths. The constituent band powers are also provided.
 *============================================================================*/

class RFAPI_LINKSPEC ExtWcdmaEvm : public ExtMeasurement
{

public:

/*============================================================================*
    GetEvm
 *============================================================================*/
    CSFloat32 GetEvm() const;

/*============================================================================*
    GetIdealWaveformName
 *============================================================================*/
    const CSChar* GetIdealWaveformName( ) const;

/*============================================================================*
    GetISymbols
 *============================================================================*/
    const CSFloat32* GetISymbols() const;

/*============================================================================*
    GetIWaveform
 *============================================================================*/
    const CSFloat32* GetIWaveform() const;

/*============================================================================*
    GetQSymbols
 *============================================================================*/
    const CSFloat32* GetQSymbols() const;

/*============================================================================*
    GetQWaveform
 *============================================================================*/
    const CSFloat32* GetQWaveform() const;

/*============================================================================*
    GetSymbolCount
 *============================================================================*/
    CSUInt32 GetSymbolCount() const;

/*============================================================================*
    GetWaveformCount
 *============================================================================*/
    CSUInt32 GetWaveformCount() const;

/*============================================================================*
   In order to process WCDMA Evm properly, the MVNA RFSubsystem computes
   several internal parameters. Once computed, these parameters should not
   need to be changed or recomputed as long as the same type of device
   continues to be tested. Furthermore, the first time WCDMA Evm is run, the
   MVNA RFSubsystem will automatically compute it's internal parameters. The
   possibility exists that the first device being tested (when the MVNA
   RFSubsystem first computes it's internal parameters) is bad (DOA). This
   will be evident (detectable) by a fairly large Evm result. More
   importantly, this situation will result in the internal parameters being
   incorrect.

   This function allows the user to specify that the MVNA RFSubsystem should
   recompute it's internal parameters. This recomputation takes tens of
   seconds, and therefore should be done infrequently at best. However, in
   the event that the first device tested fails the evm test, it is advisable
   to force the MVNA RFSubsystem to do this recomputation.
 *============================================================================*/
    void RecomputeInternalParameters();

/*============================================================================*
    SetIdealWaveformName
 *============================================================================*/
    void SetIdealWaveformName
    (
        const CSChar* idealWaveformName
    );

/*======================================================================*
    CalculateResults
 *======================================================================*/
    void CalculateResults();

/*======================================================================*
    CreateExtWcdmaEvm
 *======================================================================*/
    friend ExtWcdmaEvmPtr RFAPI_LINKSPEC CreateExtWcdmaEvm();

private:

/*======================================================================*
    Constructor
 *======================================================================*/
    ExtWcdmaEvm();

/*======================================================================*
    Destructor
 *======================================================================*/
    ~ExtWcdmaEvm();

/*======================================================================*
    ComputeEvm
 *======================================================================*/
    CSFloat32 ComputeEvm
    (
        CSFloat32* measuredISymbols,
        CSFloat32* measuredQSymbols,
        CSUInt32   measuredSize
    );

/*======================================================================*
    FindBestFitParameters
 *======================================================================*/
    void FindBestFitParameters
    (
        CSFloat32* measuredIWaveform,
        CSFloat32* measuredQWaveform,
        CSUInt32   measuredSize
    );

/*======================================================================*
    SetRecomputeInternalParameters
 *======================================================================*/
    void SetRecomputeInternalParameters
    (
        CSBoolean recompute
    );

// must use an enum to define length so that old compilers will not complain
// for explanation, see "Effective C++" by Meyers item 32

    enum {WAVEFORM_NAME_LENGTH = 1024};

    CSFloat32 m_evm;
    Waveform  m_idealWaveform;
    CSUInt32  m_idealWaveformIndex;
    CSChar    m_idealWaveformName[WAVEFORM_NAME_LENGTH];
    CSFloat64 m_idealWaveformSymbolRate;
    CSFloat32 m_measuredWaveformTimeDelay;
    CSBoolean m_recomputeInternalParameters;

    CSFloat32* m_noRingIData;
    CSFloat32* m_noRingQData;
    CSUInt32   m_noRingIQSize;

    CSFloat32* m_resampledI;
    CSFloat32* m_resampledQ;
    CSUInt32   m_resampledIQSize;

    CSFloat64  m_demodSampleRate;

};

/*======================================================================*
    Create a ExtWcdmaEvm measurement

    ExtWcdmaEvmPtr pExtWcdmaEvm = CreateExtWcdmaEvm();
    pExtWcdmaEvm->AnyExtWcdmaEvmFunction();
 *======================================================================*/
ExtWcdmaEvmPtr RFAPI_LINKSPEC CreateExtWcdmaEvm();

#endif // end ifdef ExtWcdmaEvm_h

