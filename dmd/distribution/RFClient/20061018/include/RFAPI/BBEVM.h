
#ifndef BBEVM_H
#define BBEVM_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "BBMeasurement.h"

class CSDataTree;
class BBEVM;
class BBEVMData;

/*======================================================================*
    Smart pointer to an BBEVM
 *======================================================================*/
typedef CSRefPtr<BBEVM> BBEVMPtr;

/*======================================================================*
    BBEVM is a baseband EVM measurement
 *======================================================================*/
class RFAPI_LINKSPEC BBEVM : public BBMeasurement
{

public:

/*======================================================================*
    Returns the compute EVM flag
 *======================================================================*/
    CSBoolean GetComputeEVM() const;

/*======================================================================*
    Returns the compute EVM by frequency flag
 *======================================================================*/
    CSBoolean GetComputeEvmByFrequency() const;

/*======================================================================*
    Returns a pointer to the Corrected I symbols
 *======================================================================*/
    CSFloat32* GetCorrISymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns a pointer to the Corrected Q symbols
 *======================================================================*/
    CSFloat32* GetCorrQSymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Get the head dsp guard band (in units of seconds)
 *======================================================================*/
    CSFloat32 GetDspGuardBandHead() const;

/*======================================================================*
    Get the tail dsp guard band (in units of seconds)
 *======================================================================*/
    CSFloat32 GetDspGuardBandTail() const;

/*======================================================================*
    Returns elapsed time
 *======================================================================*/
    CSFloat64 GetElapsedTime
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Get the computed value for EVM
 *======================================================================*/
    CSFloat32 GetEVM
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns a pointer to the EVM by frequency result bins
 *======================================================================*/
    const CSFloat32* GetEvmByFrequencyPtr
    (
        CSUInt32 site = 0
    ) const;

/*======================================================================*
    Returns the time window for frame start (for 802.11a)
 *======================================================================*/
    CSFloat64 GetFrameStartWindow() const;

/*======================================================================*
    Returns the sample rate of the IQ symbols
 *======================================================================*/
    CSFloat64 GetIQSymbolRate
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the sample rate of the IQ waves
 *======================================================================*/
    CSFloat64 GetIQWaveSampleRate
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns a pointer to the I symbols
 *======================================================================*/
    CSFloat32* GetISymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns a pointer to the I wave array
 *======================================================================*/
    CSFloat32* GetIWavePtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the number of frames (for 802.11a)
 *======================================================================*/
    CSUInt32 GetNumFrames() const;

/*======================================================================*
    Returns the number of IQ symbols
 *======================================================================*/
    CSUInt32 GetNumIQSymbols
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the number of IQ Wave points
 *======================================================================*/
    CSUInt32 GetNumIQWavePoints
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the number of symbols per frame (for 802.11a)
 *======================================================================*/
    CSUInt32 GetNumSymbolsPerFrame() const;

/*======================================================================*
    Returns the number of processed symbols
 *======================================================================*/
    CSUInt32 GetNumSymbolsProcessed
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the number of requested symbols
 *======================================================================*/
    CSUInt32 GetNumSymbolsRequested() const;

/*======================================================================*
    Returns a pointer to the Q symbols
 *======================================================================*/
    CSFloat32* GetQSymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns a pointer to the Q wave array
 *======================================================================*/
    CSFloat32* GetQWavePtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the request IQ Symbols flag
 *======================================================================*/
    CSBoolean GetRequestIQSymbols() const;

/*======================================================================*
    Returns the request IQ Waves flag
 *======================================================================*/
    CSBoolean GetRequestIQWaves() const;

/*======================================================================*
    Returns the standard type
 *======================================================================*/
    CSUInt32 GetStandardType() const;

/*======================================================================*
    Returns the time delay (in units of symbols)
 *======================================================================*/
    CSFloat32 GetTimeDelay() const;

/*======================================================================*
    load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree
    );

/*======================================================================*
    save as code to buffers
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,     // [in] indent level
        CSString& fileScopeBuffer,  // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
        CSString& resultsBuffer     // [in, out] buffer for results code
    ) const;

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp
    );

/*======================================================================*
    Sets the compute EVM flag
 *======================================================================*/
    void SetComputeEVM
    (
        CSBoolean computeEVM
    );

/*======================================================================*
    Set the compute EVM by frequency flag.
 *======================================================================*/
    void SetComputeEvmByFrequency
    (
        CSBoolean computeEvmByFrequency
    );

/*======================================================================*
    Sets the dsp guard band (in units of seconds). This is the amount of time
    that will be added to the head of the acquisition and then chopped off
    before EVM processing is done.
 *======================================================================*/
    void SetDspGuardBandHead
    (
        CSFloat32 dspGuardBandHead_s
    );

/*======================================================================*
    Sets the dsp guard band (in units of seconds). This is the amount of time
    that will be added to the tail of the acquisition and then chopped off
    before EVM processing is done.
 *======================================================================*/
    void SetDspGuardBandTail
    (
        CSFloat32 dspGuardBandTail_s
    );

/*======================================================================*
    Sets the time window for frame start (in units of seconds) (for 802.11a)
 *======================================================================*/
    void SetFrameStartWindow
    (
        CSFloat64 frameStartWindow_s
    );

/*======================================================================*
    This is a NO-OP!  It is needed for backward compatibility but the
    only number of acquisitions that is valid is 2 and that value is 
    already set on the server side. So, bottom line is we want a no-op!
 *======================================================================*/
    void SetNumAcquisitions
    (
        CSInt32 numAcquisitions
    );

/*======================================================================*
    Sets the number of frames (for 802.11a)
 *======================================================================*/
    void SetNumFrames
    (
        CSUInt32 numFrames
    );

/*======================================================================*
    Sets the number of symbols per frame (for 802.11a)
 *======================================================================*/
    void SetNumSymbolsPerFrame
    (
        CSUInt32 numSymbolsPerFrame
    );

/*======================================================================*
    Sets the number of requested symbols
 *======================================================================*/
    void SetNumSymbolsRequested
    (
        CSUInt32 numSymbolsRequested
    );

/*======================================================================*
    Sets the request IQ Symbols flag
 *======================================================================*/
    void SetRequestIQSymbols
    (
        CSBoolean requestIQSymbols
    );

/*======================================================================*
    Sets the request IQ Waves flag
 *======================================================================*/
    void SetRequestIQWaves
    (
        CSBoolean requestIQWaves
    );

/*======================================================================*
    Sets the standard type
 *======================================================================*/
    void SetStandardType
    (
        CSUInt32 standardType
    );

/*======================================================================*
    Sets the time delay (in units of symbols)
 *======================================================================*/
    void SetTimeDelay
    (
        CSFloat32 timeDelay_Symbols
    );

/*======================================================================*
    This version is overwritten by the derived class
    Each derived class must call the parent classes version
    Derived::Save()
    {
        BaseClass::Save();
        DoMyStuff();
    }
 *======================================================================*/
    void ToString
    (
        CSString& destString,       // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    BBEVM
    (
        const CSChar* name,         // [in] name of measurement (should be unique)
        MGPtr& mgPtr                // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~BBEVM();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    void CommitChanges();

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function)
 *======================================================================*/
    CSBoolean HandleToken
    (
        const CSString& token,      // [in] current token
        CSTokenizer& tkz            // [in] tokenizer to load from
    );

/*======================================================================*
    Process the result arriving from the server
 *======================================================================*/
    void ProcessResult
    (
        CSTokenizer& tkz,           // [in] tokenizer for input
        CSUInt32 siteNumber         // [in] site that these results apply to
    );

private:

    friend CSMeasurement* CreateClientBBEVM
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    BBEVMData*  m_pData;
};



/*======================================================================*
    Create a BBEVM measurement

    BBEVMPtr pEVM = CreateBBEVM("EVM", pMG);
    pEVM->AnyBBEVMFunction();
 *======================================================================*/
BBEVMPtr RFAPI_LINKSPEC CreateBBEVM
(
    const CSChar* name,             // [in] name specified by user
    MGPtr& mgPtr                    // [in] parent MG  
);

#endif 

