
/*============================================================================*
 |                                                                            |
 | Copyright (C) 2005, Credence Systems Corp.                                 |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence Systems Corporation. No part of this  |
 | program may be copied, transmitted, or duplicated by any means without     |
 | prior written approval of Credence Systems Corporation.                    |
 |                                                                            |
 *============================================================================*/



#ifndef RFWcdmaEvm_h
#define RFWcdmaEvm_h



#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "RFMeasurement.h"



class RFWcdmaEvmData ;
class CSDataTree ;



/*============================================================================*
   Smart pointer to an RFWcdmaEvm
 *============================================================================*/

class RFWcdmaEvm ;
typedef CSRefPtr<RFWcdmaEvm> RFWcdmaEvmPtr ;



/*============================================================================*
   The RFWcdmaEvm measurement provides an indication of how much power is
   being generated in bands other than the occupied band for the EDGE RF
   standard. The answer is provided as a ratio between the power in the
   occupied band and the power in adjacent and alternate bands. The ratios
   are available as unnormalized ratios or normalized with respect to the
   bandwidths. The constituent band powers are also provided.
 *============================================================================*/

class RFAPI_LINKSPEC RFWcdmaEvm : public RFMeasurement
{

    //   C o n s t r u c t o r s

protected:

    RFWcdmaEvm
    (
        const CSChar* name,
              MGPtr&  mgPtr
    ) ;



    //   D e s t r u c t o r

protected:

   ~RFWcdmaEvm( ) ;



   //   F r i e n d   F u n c t i o n s



   //   P u b l i c   F u n c t i o n s

public:

/*============================================================================*
 *============================================================================*/

    CSFloat32 GetEvm
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
 *============================================================================*/

    const CSChar* GetIdealWaveformName( ) const ;



/*============================================================================*
 *============================================================================*/

    const CSFloat32* GetISymbols
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
 *============================================================================*/

    const CSFloat32* GetIWaveform
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
 *============================================================================*/

    const CSFloat32* GetQSymbols
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
 *============================================================================*/

    const CSFloat32* GetQWaveform
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
 *============================================================================*/

    CSUInt32 GetSymbolCount
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
 *============================================================================*/

    CSUInt32 GetWaveformCount
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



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

    void RecomputeInternalParameters( ) ;



/*============================================================================*
 *============================================================================*/

    void RequestSymbols
    (
        CSBoolean yesOrNo
    ) ;



/*============================================================================*
 *============================================================================*/

    void RequestWaveform
    (
        CSBoolean yesOrNo
    ) ;



/*============================================================================*
 *============================================================================*/

    void SetIdealWaveformName
    (
        const CSChar* idealWaveformName
    ) ;



    //   N o n - A p i   P u b l i c   F u n c t i o n s

BEGIN_INTERNAL_USE

public:

/*============================================================================*
   Update the settings (previous = current). You must call the base class
   version of this inside your implementation.
 *============================================================================*/

    virtual void CommitChanges( ) ;



/*============================================================================*
   Process a token in the string interface (this is used within the Load(tokenizer)
   function).
 *============================================================================*/

    virtual CSBoolean HandleToken
    (
        const CSString&    token,
              CSTokenizer& tokenizer
    ) ;



/*============================================================================*
   Load from a datatree.
 *============================================================================*/

    void Load
    (
        CSDataTree* pTree // [in] Data tree to load from.
    ) ;



/*============================================================================*
   Process a result message
 *============================================================================*/

    virtual void ProcessResult
    (
        CSTokenizer& tokenizer, // [modify] tokenizer
        CSUInt32     Site // [in] site that these results apply to
    ) ;



/*============================================================================*
   Save as code to buffers
 *============================================================================*/

    virtual void SaveAsCode
    (
        const CSString& indent,             // [in] the indent string (by value on purpose)
              CSString& fileScopeBuffer,    // [in, out] buffer for file scope code
              CSString& measurementsBuffer, // [in, out] buffer for setup code
              CSString& resultsBuffer       // [in, out] buffer for results code
    ) const ;



/*============================================================================*
   Save the results to a file
 *============================================================================*/

    virtual void SaveResults
    (
        FILE* fp
    ) ;



/*============================================================================*
   Send the state as a string
 *============================================================================*/

    void ToString
    (
        CSString& string,                 // [in] string to save to
        CSBoolean saveChangesOnly = false // [in] set to true to write only the changes since the last Commit()
    ) ;

END_INTERNAL_USE



    //   F r i e n d   F u n c t i o n s

    friend CSMeasurement* CreateClientRFWcdmaEvm
    (
        const CSChar* keyword,      // [in] keyword used - some measurement might need this
        const CSChar* instanceName, // [in] name of the instance
              MGPtr&  mgPtr         // [in] parent MG
    ) ;



    //   I n s t a n c e   V a r i a b l e s

private:

    RFWcdmaEvmData* m_data ;

} ;



/*======================================================================*
    Create a RFWcdmaEvm measurement

    RFWcdmaEvmPtr pACPR = CreateRFWcdmaEvm("acpr", pMG);
    pACPR->AnyRFWcdmaEvmFunction();
 *======================================================================*/
RFWcdmaEvmPtr RFAPI_LINKSPEC CreateRFWcdmaEvm
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif // RFWcdmaEvm_h

