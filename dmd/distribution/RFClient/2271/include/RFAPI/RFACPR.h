
#ifndef RFACPR_H
#define RFACPR_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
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


#include "RFAPILibrary.h"       // Place before all other Credence header files!
#include "RFMeasurement.h"

class RFACPR;
class RFACPRData;
class CSDataTree;

/*======================================================================*
    Smart pointer to an RFACPR
 *======================================================================*/
typedef CSRefPtr<RFACPR> RFACPRPtr;

/*======================================================================*
    The RFACPR measurement provides an indication of how much power is being
    generated in bands other than the occupied band for a given RF
    standard.  The answer is provided as a ratio between the power in
    the occupied band and the power in adjacent and alternate bands.
    The ratios are available as unnormalized ratios or normalized with
    respect to bandwidth.  The constituent band powers are also provided.
 *======================================================================*/
class RFAPI_LINKSPEC RFACPR : public RFMeasurement
{
public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the offset of the band
    Note that for index 0, this is actually the center frequency
 *======================================================================*/
    CSFloat64 GetBandOffset
    (
       CSUInt32 bandIndex               // [in] index of the band
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the powers in the bands specified by the 
    SetBands() function.  These are the power values used to calculate 
    the power ratios.
 *======================================================================*/
    const CSFloat32* GetBandPowers_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the powers in the bands specified by the 
    SetBands() function.  These are the power values used to calculate 
    the power ratios.
 *======================================================================*/
    const CSFloat32* GetBandPowers_Watts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the band powers (unratioed) in each band.
 *======================================================================*/
    const CSFloat32* GetBandPowersInDefaultUnits
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
   Get the width of the band
 *======================================================================*/
    CSFloat64 GetBandwidth
    (
        CSUInt32 bandIndex              // [in] index of the band
    ) const;

/*======================================================================*
   Return the number of bands specified
 *======================================================================*/
    CSUInt32 GetNBands() const;
END_INTERNAL_USE

/*======================================================================*
    Returns the normalized power ratios between bands. This is returned as
    an array. The first entry ([0]) is the ratio between the main channel and
    the first offset. The second entry ([1]) is the ratio between the main
    channel and the second offset. Etc..

    Normalized means that the width of the bands is taken into account and
    band powers are adjusted accordingly. Usually, the offset bands (adjacent
    and alternate) are narrower than the main channel. Therefore, the total
    power in the main channel will be much larger than the offset bands. An
    adjustment is made to compensate for the difference between the main
    channel and offsets. This results in the answer being in dB / Hz instead
    of simply dB.
 *======================================================================*/
    const CSFloat32* GetNormalizedPowerRatios_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the number of ratios calculated by the 
    measurement.  This will always be one less than the number of bands 
    specified using the SetBands() function.
 *======================================================================*/
    CSUInt32 GetNPowerRatios
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    Returns the unnormalized power ratios between bands. This is returned as
    an array. The first entry ([0]) is the ratio between the main channel and
    the first offset. The second entry ([1]) is the ratio between the main
    channel and the second offset. Etc..
 *======================================================================*/
    const CSFloat32* GetUnNormalizedPowerRatios_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
   load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] tree to load from
    );

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp
    );
END_INTERNAL_USE

/*======================================================================*
    This function defines the bands in which power will be measured to 
    compute ACPR.  The first band is the center band (occupied channel).  
    The frequency for this band is an absolute frequency (e.g., 8 MHz).  
    The other bands are the adjacent and alternate channels.  The center 
    frequencies for their bands are specified relative to the center 
    band (e.g., -750 kHz).
 *======================================================================*/
    virtual void SetBands
    (
        CSUInt32 nBands,                // [in] number of bands
        const CSFloat64* pFrequency_Hz, // [in] center frequencies of bands
        const CSFloat64* pBandwidth_Hz  // [in] widths of bands
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFACPR
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFACPR();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    virtual void CommitChanges();

/*======================================================================*
    Process a token in the string interface
    (this is used within the Load(tkz) function)
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,          // [in] current token
        CSTokenizer& tkz                // [in] tokenizer
    );

/*======================================================================*
    Process a result message
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [modify] tokenizer
        CSUInt32 Site                   // [in] site that these results apply to
    );

/*======================================================================*
    save as code to buffers
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,         // [in] the indent string (by value on purpose)
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for setup code
        CSString& resultsBuffer         // [in, out] buffer for results code
    ) const;

/*======================================================================*
    Send the state as a string
 *======================================================================*/
    void ToString
    (
        CSString& string,               // [in] string to save to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFACPR
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFACPRData* m_pData;
};



/*======================================================================*
    Create a RFACPR measurement

    RFACPRPtr pACPR = CreateRFACPR("acpr", pMG);
    pACPR->AnyRFACPRFunction();
 *======================================================================*/
RFACPRPtr RFAPI_LINKSPEC CreateRFACPR
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);

#endif

