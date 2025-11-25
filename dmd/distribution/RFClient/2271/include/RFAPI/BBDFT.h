
#ifndef BBDFT_H
#define BBDFT_H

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
#include "RFTools/CSComplex.h"

#include <stdio.h>

class BBDFT;
class BBDFTData;

/*======================================================================*
    Smart pointer to an BBDFT
 *======================================================================*/
typedef CSRefPtr<BBDFT> BBDFTPtr;

/*======================================================================*
    The BBDFT measurement returns the results of discrete Fourier 
    transforms at specific frequencies.  Multiple frequencies can be 
    measured in the same measurement, but all measurements must occur 
    within the system's measurement band.  This measurement is useful 
    if phase information is required for a few specific frequencies.  If 
    only magnitude information is needed, the BBPower measurement should 
    be used instead.  If phase information for many frequencies is 
    required, BBComplexFrequencyDomain should be used to keep test time 
    to a minimum.
 *======================================================================*/
class RFAPI_LINKSPEC BBDFT : public BBMeasurement
{

public:

/*======================================================================*
    This function returns the power from one of the DFTs measured by the 
    BBDFT measurement in dBV. When you set up the measurement, you 
    specify one or more measurement frequencies. The index argument to 
    this function specifies which of those frequencies you want the 
    answer for. If you don't specify an index, it defaults to 0, which 
    indicates the power for the first frequency specified.
 *======================================================================*/
    CSFloat32 GetDFT_dBV
    (
        CSUInt32 index = 0,         // [in] index of the power result to return
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the complex results from all of the DFTs 
    measured by the BBDFT measurement. When you set up the measurement, 
    you specify one or more measurement frequencies. The results 
    returned by this function will be in the order that the frequencies 
    were specified in the SetMeasurementFrequencies() function call.  
    The number of results returned can be determined by calling 
    GetNResults().
 *======================================================================*/
    const CSComplex32* GetDFTVector_Volts
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the complex results from one of the DFTs 
    measured by the BBDFT measurement. When you set up the measurement, 
    you specify one or more measurement frequencies. The index argument 
    to this function specifies which of those frequencies you want the 
    answer for. If you don't specify an index, it defaults to 0, which 
    indicates the power for the first frequency specified.
 *======================================================================*/
    const CSComplex32& GetDFT_Volts
    (
        CSUInt32 index = 0,         // [in] index of the power result to return
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*============================================================================*
    Get the specific frequencies at which the results will be measured
 *============================================================================*/
    const CSFloat64* GetMeasurementFrequencies() const;

/*======================================================================*
    Returns: returns the indexth frequency (zero based)
    This is the user set frequency
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency
    (
        CSUInt32 index=0            // [in] index of frequency to return
    ) const;

/*======================================================================*
    Returns: the the number of frequencies requested
    DEPRECATED: use GetNMeasurementFrequencies
 *======================================================================*/
    CSUInt32 GetNFrequenciesRequested() const;

/*============================================================================*
    Get the number of specified frequencies 
 *============================================================================*/
    CSUInt32 GetNMeasurementFrequencies() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of DFT results available from 
    performing the measurement.
 *======================================================================*/
    CSUInt32 GetNResults
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns: the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

/*======================================================================*
   load from a file
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree           // [in] pointer to datatree
    );
    
/*======================================================================*
    save as code to buffers
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,     // [in] the indent string (by value on purpose)
        CSString& fileScopeBuffer,  // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for setup code
        CSString& resultsBuffer     // [in, out] buffer for results code
    ) const;

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the measurement frequencies to the given values. 
    The number of results available after the measurement runs will be 
    equal to the number of frequencies specified by this function.  The 
    measurement will return a set of complex numbers, which is the 
    result of a DFT at each of the specified frequencies.  If there is 
    only one frequency to measure at, SetMeasurementFrequency() can be 
    called instead of this function.
 *======================================================================*/
    void SetMeasurementFrequencies
    (
        CSUInt32 nFreqs,            // [in] number of bands specified
        const CSFloat64* pFreq_Hz   // [in] measurement frequencies (Hz)
    );

/*======================================================================*
    This function sets the measurement frequency to the given value and 
    sets the number of frequencies to 1.  If this function is called, 
    the measurement will return a complex number which is the result of 
    a DFT at the given frequency.  If you need to measure more than one 
    frequency, call SetMeasurementFrequencies().
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 frequency         // [in] single measurement frequency
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    This version is overwritten by the derived class
    Each derived class must call the parent classes version
    Derived::ToString()
    {
        BaseClass::ToString();
        DoMyStuff();
    }
 *======================================================================*/
    virtual void ToString
    (
        CSString& destString,       // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    BBDFT
    (
        const CSChar* name,         // [in] name of measurement (should be unique)
        MGPtr& mgPtr                // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~BBDFT();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    virtual void CommitChanges();

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function)
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,      // [in] current token
        CSTokenizer& tkz            // [in] tokenizer to load from
    );

/*======================================================================*
    Process the result arriving from the server
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,           // [in] tokenizer for input
        CSUInt32 siteNumber         // [in] site that these results apply to
    );

private:

    friend CSMeasurement* CreateClientBBDFT
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    BBDFTData*  m_pData;
};



/*======================================================================*
    Create a BBDFT measurement

    BBDFTPtr pDFT = CreateBBDFT("BBDFT", pMG);
    pDFT->AnyBBDFTFunction();
 *======================================================================*/
BBDFTPtr RFAPI_LINKSPEC CreateBBDFT
(
    const CSChar* name,             // [in] instance name
    MGPtr& mgPtr                    // [in] parent MG
);


#endif

