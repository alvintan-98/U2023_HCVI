
#ifndef RFPhaseTrajectoryError_H
#define RFPhaseTrajectoryError_H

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

class RFPhaseTrajectoryError;
class RFPhaseTrajectoryErrorData;

/*======================================================================*
    Smart pointer to an RFPhaseTrajectoryError
 *======================================================================*/
typedef CSRefPtr<RFPhaseTrajectoryError> RFPhaseTrajectoryErrorPtr;

/*======================================================================*
    The RFPhaseTrajectoryError measurement provides an indication of how 
    much a DUT perturbs the phase of the symbols of a signal.  This is 
    in contrast with Error Vector Magnitude (EVM), which looks at errors 
    in both phase and magnitude.  This measurement applies only to the 
    GSM standard.
 *======================================================================*/
class RFAPI_LINKSPEC RFPhaseTrajectoryError : public RFMeasurement
{

public:

/*======================================================================*
    This function returns the correlation of ideal wave and received 
    wave.  This is a useful function for test development but is not 
    typically of use during production test.
 *======================================================================*/
    CSFloat64 GetCorrelation
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the name of the ideal waveform file. This waveform will be
    compared to the acquired waveform to determine the phase error.
 *======================================================================*/
    const CSChar* GetIdealWaveformName() const;

/*======================================================================*
    Returns the number of GSM symbols to be captured for the measurement.
 *======================================================================*/
    CSUInt32 GetNSymbols() const;
END_INTERNAL_USE


/*======================================================================*
   This function returns the frequency error of the GSM signal being
   measured. If the GSM signal is at a higher frequency than expected,
   a positive number will be returned. If the GSM signal is at a lower
   frequency than expected, a negative number will be returned. The
   value returned is the frequency error in Hertz. For example, if 12.3
   is returned, that indicates that frequency of the GSM signal is 12.3
   Hertz too high.

   This function is not able to accurately detect extreme frequency
   errors. It has been successfully tested with 100 symbols up to +/-
   500 Hertz error. Larger frequency error and/or more symbols may lead
   to erroneous results. If the frequency error is greater than +/-
   500 Hertz, it is recommended to reduce the number of symbols to 50
   or 25. 50 symbols should be able to accurately detect frequency
   errors up to +/- 1,000 Hertz. 25 symbols should be able to
   accurately detect frequency errors up to +/- 2,000 Hertz. Using
   fewer than 25 symbols may lead to reduced accuracy. For example, if
   10 symbols are used, frequency errors up to +/- 5,000 Hertz can be
   detected, but the accuracy will not be very good and the
   repeateability will suffer.
 *======================================================================*/
    CSFloat32 GetFrequencyError
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;


/*======================================================================*
    This function returns largest phase error found between the received 
    wave and the ideal wave when they are at maximum correlation.
 *======================================================================*/
    CSFloat64 GetPeakPhaseError
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns RMS average of the phase errors between the 
    waves when they are at the maximum correlation.
 *======================================================================*/
    CSFloat64 GetRMSPhaseError
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Gets the start and stop addresses for searching in the ideal waveform.
    The received waveform will be much smaller than the ideal waveform. We
    are trying to find the best fit of the received waveform within the ideal
    waveform. We will match up the beginning of the received waveform with
    the ideal waveform starting at the start search address and calculate how
    good the fit is. We will then check the fit of the received waveform with
    the ideal waveform start with the next address after the start search
    address. We will keep checking the fit of the received waveform with
    later and later subsections of the ideal waveform until we find the best
    fit or until we hit the stop search address.
 *======================================================================*/
    void GetSearchAddresses
    (
        CSUInt32& startSearchAddress,   // [out] the first address to start searching at
        CSUInt32& stopSearchAddress     // [out] the last address to start searching at
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the search address where the best correlation 
    between the waves was obtained.  This function is primarily used for 
    test development to set the search addresses for optimal test speed.
 *======================================================================*/
    CSUInt32 GetSyncAddress
    (
        CSUInt32 site=0                 // [in] site number for multisite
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
        FILE* fp                        // [in] file to write to
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the name of the ideal GSM waveform. This waveform 
    will be compared to the acquired waveform to determine the phase 
    error. This waveform must reside on the MVNA.  Use the 
    LoadWaveformFile() function in RFMeasurementHost to load a waveform 
    from the client computer to the MVNA.  Typically, this is also the 
    waveform which is used to stimulate the DUT.  Any path information 
    included in the file name is ignored.  The ideal waveform must be 
    specified for the measurement to work properly.
 *======================================================================*/
    void SetIdealWaveformName
    (
        const CSChar* idealWaveformName // [in] the name of the ideal waveform
    );

/*======================================================================*
    This function specifies the number of GSM symbols to be captured for 
    the measurement.  This sets the acquisition length of the 
    measurement, so the SetRBW and SetAcquisitionLength function will 
    have no affect on this measurement.  The number of symbols must be 
    specified for the measurement to work properly.
 *======================================================================*/
    void SetNSymbols
    (
        CSUInt32 nSymbols               // [in] the number of symbols requested
    );

/*======================================================================*
    This function sets the start and stop addresses for searching in the ideal waveform.
    The received waveform will be much smaller than the ideal waveform. We
    are trying to find the best fit of the received waveform within the ideal
    waveform. We will match up the beginning of the received waveform with
    the ideal waveform starting at the start search address and calculate how
    good the fit is. We will then check the fit of the received waveform with
    the ideal waveform start with the next address after the start search
    address. We will keep checking the fit of the received waveform with
    later and later subsections of the ideal waveform until we find the best
    fit or until we hit the stop search address.
 *======================================================================*/
    void SetSearchAddresses
    (
        CSUInt32 startSearchAddress,    // [in] the first address to start searching at
        CSUInt32 stopSearchAddress      // [in] the last address to start searching at
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFPhaseTrajectoryError
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFPhaseTrajectoryError();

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
        const CSString& token,          // [in] current token
        CSTokenizer& tkz                // [in] tokenzier to load from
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
    void ToString
    (
        CSString& string,               // [in] string to save to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFPhaseTrajectoryError
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFPhaseTrajectoryErrorData*  m_pData;
};



/*======================================================================*
    Create a RFPhaseTrajectoryError measurement

    RFPhaseTrajectoryErrorPtr pPTE = CreateRFPhaseTrajectoryError("PTE", pMG);
    pPTE->AnyRFPhaseTrajectoryErrorFunction();
 *======================================================================*/
RFPhaseTrajectoryErrorPtr RFAPI_LINKSPEC CreateRFPhaseTrajectoryError
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif

