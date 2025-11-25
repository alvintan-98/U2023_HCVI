
#ifndef RFIsolation_H
#define RFIsolation_H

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
#include "RFBaseGain.h"

class CSDataTree;
class RFIsolation;

/*======================================================================*
    Smart pointer to an RFIsolation
 *======================================================================*/
typedef CSRefPtr<RFIsolation> RFIsolationPtr;

/*======================================================================*
    The RFIsolation measurement measures the extent to which the local 
    oscillator (LO) signal is prevented from showing up at either the 
    mixer input or output.

    The measurement can be performed using one of two different 
    techniques.  The first technique is to assume that the input to the 
    DUT is sufficiently correct and only measure the output.  This 
    technique is selected by calling the DisableSourceMeasurement() 
    function.  The other technique measures the input to the DUT as well 
    as the output from the DUT and is selected by calling the 
    EnableSourceMeasurement() function.  If neither function is called, 
    the source measurement will be disabled by default.  Enabling the 
    source measurement provides for a more accurate measurement, but 
    requires the use of two receivers.  Disabling the source measurement 
    allows the measurement to be performed using only one 
    receiver-increasing the opportunity for parallel processing.
 *======================================================================*/
class RFAPI_LINKSPEC RFIsolation : public RFBaseGain
{

public:

/*======================================================================*
    This function returns the isolation of the mixer.
 *======================================================================*/
    CSFloat32 GetIsolation_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Save the results to a file
 *======================================================================*/
    void SaveResults
    (
        FILE* fp
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFIsolation
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFIsolation();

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

private:

    friend CSMeasurement* CreateClientRFIsolation
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
};



/*======================================================================*
    Create a RFIsolation measurement

    RFIsolationPtr pRFI = CreateRFIsolation("RFI", pMG);
    pRFI->AnyRFIsolationFunction();
 *======================================================================*/
RFIsolationPtr RFAPI_LINKSPEC CreateRFIsolation
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);

#endif

