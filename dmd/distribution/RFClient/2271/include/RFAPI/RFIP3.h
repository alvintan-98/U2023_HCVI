
#ifndef RFIP3_H
#define RFIP3_H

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
#include "RFMeasurement.h"

class CSDataTree;
class RFIP3;
class RFIP3Data;

/*======================================================================*
    Smart pointer to an RFIP3
 *======================================================================*/
typedef CSRefPtr<RFIP3> RFIP3Ptr;

/*======================================================================*
    RFIP3 is an RF IP3 Measurement
 *======================================================================*/
class RFAPI_LINKSPEC RFIP3 : public RFMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the high frequency value specified in the SetTones function.
    (the frequency of the high frequency tone).
 *======================================================================*/
    CSFloat64 GetHighFrequencyTone() const;

/*======================================================================*
    Returns the low frequency value specified in the SetTones function.
    (the frequency of the low frequency tone).
 *======================================================================*/
    CSFloat64 GetLowFrequencyTone() const;
END_INTERNAL_USE

/*======================================================================*
    Returns the Output IP3. The general formula is the power of the 
    main frequency + 1/2 the difference of the powers of the main 
    frequency and the 3rd intermod frequency (or 3 times the main 
    frequency minus the IMD frequency all divided by 2).
    Since there are two main frequencies and two IMD products, there 
    are several ways of calculating Output IP3. The following formula 
    is used (which will properly take into account the situation where 
    the two main frequencies are set to different power levels):

        Output IP3 = The smaller (worse) of ( 3 * Bml - Biu ) / 2
                                                    and
                                            ( 3 * Bmu - Bil ) / 2
        Where:  Bml = lower frequency main tone
                Bmu = upper frequency main tone
                Bil = lower IMD product
                Biu = upper IMD product
 *======================================================================*/
    CSFloat32 GetOutputIP3
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    Returns an array of the four powers that were acquired. The powers are in
    dBm. The array is ordered by frequency from lowest to highest. The lowest
    frequency (power) is the lower intermod product. The next frequency
    (power) is the lower main frequency. The next frequency (power) is the
    higher main power. The last frequency (power) is the higher intermod
    product. The frequency of the lower intermod product is 2*lower-higher.
    The frequency of the higher intermod product is 2*higher-lower. "lower"
    and "higher" are the frequencies of the two main frequencies.
 *======================================================================*/
    const CSFloat32* GetPowers_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    Returns an array of the four powers that were acquired. The powers are in
    Watts. The array is ordered by frequency from lowest to highest. The
    lowest frequency (power) is the lower intermod product. The next
    frequency (power) is the lower main frequency. The next frequency (power)
    is the higher main power. The last frequency (power) is the higher
    intermod product. The frequency of the lower intermod product is
    2*lower-higher. The frequency of the higher intermod product is
    2*higher-lower. "lower" and "higher" are the frequencies of the two main
    frequencies.
 *======================================================================*/
    const CSFloat32* GetPowers_Watts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns: the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
   Load the object from a datatree.
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] Datatree to load object from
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
    Specify the two input frequencies. It is expected that the user will set
    up the stimuli in order to generate these two frequencies. That is,
    calling this function alone will not cause these two frequencies to be
    sent to the Device Under Test (DUT). These two frequencies are used to
    determine where to look for the two main frequencies and the two intermod
    products (where to listen), not to generate the tones.
 *======================================================================*/
    void SetTones
    (
        CSFloat64 lowFrequency,         // [in] The lower  frequency.
        CSFloat64 highFrequency         // [in] The higher frequency.
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFIP3
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFIP3();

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
        const CSString& token,          // [in] token to handle
        CSTokenizer& tkz                // [in,out] tokenizer
    );

/*======================================================================*
    Process the result arriving from the server
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [in] tokenizer for input
        CSUInt32 siteNumber             // [in] site that these results apply to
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
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFIP3
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    RFIP3Data*  m_pData;
};



/*======================================================================*
    Create a RFIP3 measurement

    RFIP3Ptr pIP3 = CreateRFIP3("IP3", pMG);
    pIP3->AnyRFIP3Function();
 *======================================================================*/
RFIP3Ptr RFAPI_LINKSPEC CreateRFIP3
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG  
);


#endif 
