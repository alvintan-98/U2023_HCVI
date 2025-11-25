
#ifndef PowerMeter_H
#define PowerMeter_H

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

class PowerMeter;
class PowerMeterData;

/*======================================================================*
    Smart pointer to a PowerMeter
 *======================================================================*/
typedef CSRefPtr<PowerMeter> PowerMeterPtr;


/*======================================================================*
    This measurement uses the external power meter to measure power. 
    The measurement environment should be set up with the appropriate 
    sources, as well as setting the port (and path) of the measurement, 
    so that proper routing to ports is accomplished.
 *======================================================================*/
class RFAPI_LINKSPEC PowerMeter : public RFMeasurement
{

public:

/*======================================================================*
    This function returns the power reading from the external power 
    meter in dBm.
 *======================================================================*/
    CSFloat32 GetMeasuredPower_dBm
    (
        CSUInt32 site = 0               // [in] optional site for multisite
    ) const;

/*======================================================================*
    This function returns the power reading from the external power 
    meter in Watts.
 *======================================================================*/
    CSFloat32 GetMeasuredPower_Watts
    (
        CSUInt32 site = 0               // [in] optional site for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the measurement frequency
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency() const;

/*======================================================================*
    load from a datatree
    throws CSStatus*
    These are not virtual on purpose, since they will not
    be accessed, except from inherting routines
 *======================================================================*/
    virtual void Load
    (
        CSDataTree* pTree               // [in] datatree to load from
    );

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp                        // [in] file to write to
    );
END_INTERNAL_USE

/*======================================================================*
    This function tells the power meter what frequency we are interested 
    in.  The power meter will use this information to look up the 
    appropriate calibration data.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 measurementFrequency  // [in] frequency to measure at
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    PowerMeter
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~PowerMeter();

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
        CSString& string,
        CSBoolean saveChangesOnly=false	// [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientPowerMeter
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    PowerMeterData* m_pData;
};


/*======================================================================*
    Create a PowerMeter measurement

    PowerMeterPtr pPM = CreatePowerMeter("PM", pMG);
    pPM->AnyPowerMeterFunction();
 *======================================================================*/
PowerMeterPtr RFAPI_LINKSPEC CreatePowerMeter
(
    const CSChar* name,         // [in] name specified by user
    MGPtr& mgPtr                // [in] parent MG  
);


#endif 

