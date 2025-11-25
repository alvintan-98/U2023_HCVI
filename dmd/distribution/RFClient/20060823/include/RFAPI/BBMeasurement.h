
#ifndef BBMeasurement_H
#define BBMeasurement_H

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
#include "CSMeasurement.h"

class BBMeasurement;
class BBMeasurementData;

/*======================================================================*
    Smart pointer to an BBMeasurement
 *======================================================================*/
typedef CSRefPtr<BBMeasurement> BBMeasPtr;

/*======================================================================*
    This class implements the functions that are common to all baseband 
    (BB) measurements.  A BB measurement is a measurement that uses BB 
    receivers (as opposed to RF receivers).  A BB measurement can have 
    any combination of RF, baseband, or noise stimuli.  The common BB 
    measurement functions control features that are either unique to BB 
    receivers or are implemented by the BB pin electronics.
 *======================================================================*/
class RFAPI_LINKSPEC BBMeasurement : public CSMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the channel for acquisition
 *======================================================================*/
    BBChannel GetChannel() const;

/*======================================================================*
    Get the channel name for acquisition
 *======================================================================*/
    const CSChar* GetChannelName() const;

/*======================================================================*
    Get the center frequency of the DDC
 *======================================================================*/
    CSFloat64 GetCenterFrequency() const;

/*======================================================================*
    Call this to maintain connections on the BTB
    after the measurement is made
 *======================================================================*/
    CSBoolean GetDisconnectAfterMeasurement() const;
    
/*======================================================================*
    Get the impedance
 *======================================================================*/
    BBImpedance GetImpedance() const;

/*======================================================================*
    Get the max expected voltage
 *======================================================================*/
    CSFloat32 GetMaxExpectedVoltage() const;

/*======================================================================*
    load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [int] datatree to load from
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
    This function specifies the baseband channel where the measurement 
    will be taken.  Valid values are defined in RFAPI/MeasDefs.h and are 
    currently:

    <pre>
    BB_CHANNEL1
    BB_CHANNEL2
    BB_CHANNEL3
    BB_CHANNEL4
    </pre>

    This function must be called for every baseband measurement.
 *======================================================================*/
    void SetChannel
    (
        BBChannel channelNumber         // [in] channel to acquire from
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the channel for acquisition. This is the multisite version.
 *======================================================================*/
    void SetChannel
    (
        const CSChar* channelName       // [in] channel to acquire from
    );
END_INTERNAL_USE

/*======================================================================*
    The SetCenterFrequency function allows the BB system to select
    a new center frequency when running with the DDC.

    The default value is zero and does not need to be set, unless
    you are in CCD mode, and desire a new center frequency
 *======================================================================*/
    void SetCenterFrequency
    (
        CSFloat64 centerFrequency       // [in] measurement frequency
    );

/*======================================================================*
    This function specifies whether the baseband measurement system will 
    remain connected to the DUT site after the measurement is performed.  
    The default behavior is to maintain the connection 
    (disconnect = false), so this function only needs to be called if 
    you want the system to disconnect after the measurement 
    (disconnect = true).
 *======================================================================*/
    void SetDisconnectAfterMeasurement
    (
        CSBoolean disconnect = true     // [in] true will disconnect, false will maintain connection
    );
    
/*======================================================================*
    This function sets the desired impedance of the baseband measurement 
    system.  The valid values are defined in the file RFAPI/MeasDefs.h 
    and are currently:

    <pre>
    BB_200_OHM
    BB_1_MEGAOHM
    </pre>

    The impedance defaults to BB_1_MEGAOHM if this function is not 
    called.
 *======================================================================*/
    void SetImpedance
    (
        BBImpedance impedance           // [in] impedance (See measdefs.h)
    );

/*======================================================================*
    This function tells the baseband measurement system the highest 
    voltage it should prepare for during the measurement.
 *======================================================================*/
    void SetMaxExpectedVoltage
    (
        CSFloat32 voltage               // [in] max expected voltage (Volts)
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    BBMeasurement
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr,                   // [in] parent MG
        const CSChar* typeString        // [in] type of measurement (as a string)
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~BBMeasurement();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    virtual void CommitChanges() = 0;

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,          // [in] current token
        CSTokenizer& tkz                // [in] tokenizer
    ) = 0;

/*======================================================================*
    save to buffers as code
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,         // [in] indent level
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope statements
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
        CSString& resultsBuffer         // [in, out] buffer for results code
    ) const;

/*======================================================================*
   convert to string
 *======================================================================*/
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    ) = 0;

private:

    BBMeasurementData*  m_pBBData;
};

#endif

