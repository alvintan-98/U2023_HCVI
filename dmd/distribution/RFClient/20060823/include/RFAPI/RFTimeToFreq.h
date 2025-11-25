
#ifndef RFTimeToFreq_H
#define RFTimeToFreq_H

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

class RFTimeToFreq;
class RFTimeToFreqData;

#ifndef TTF_CONTROL_RBW
  #define TTF_CONTROL_RBW 0
  #define TTF_CONTROL_RTW 1
#endif

/*======================================================================*
    Smart pointer to an RFTimeToFreq
 *======================================================================*/
typedef CSRefPtr<RFTimeToFreq> RFTimeToFreqPtr;

/*======================================================================*
    The RFTimeToFreq measurement allows the user to determine the time 
    it takes for a device to settle at a frequency.  The measurement 
    will work correctly in the presence of other signals and will report 
    the actual frequency that the device is transmitting (as opposed to 
    a mere lock time indication).  

    The measurement returns an array of frequencies and an array of 
    times.  The frequencies are the frequency of the strongest signal in 
    the search band for each acquisition segment.  The times are the 
    time of the middle of each acquisition segment.  The user can 
    control either the RBW or the RTW of the measurement (i.e., the 
    precision of the frequency measurement or the precision of the time 
    measurement).  Based on the requested RBW or RTW, the acquisition is 
    divided into segments and the peak signal in the search band for 
    each segment is returned.
 *======================================================================*/
class RFAPI_LINKSPEC RFTimeToFreq : public RFMeasurement
{

public:

/*======================================================================*
    This function returns the actual RBW used by the measurement.  This 
    will vary slightly from the requested RBW due to signal processing 
    constraints.
 *======================================================================*/
    CSFloat64 GetActualRBW
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;

/*======================================================================*
    This function returns the actual RTW used by the measurement.  This 
    will vary slightly from the requested RTW due to signal processing 
    constraints.
 *======================================================================*/
    CSFloat64 GetActualRTW
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;


BEGIN_INTERNAL_USE
/*======================================================================*
    Get the control type
 *======================================================================*/
    CSUInt32 GetControlType() const;

/*======================================================================*
    Get elapsed time
 *======================================================================*/
    CSFloat64 GetElapsedTime
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This functions returns a pointer to the frequency array.  This array 
    contains the frequency of the highest power in each processing 
    segment.  The user will typically loop through this array to 
    determine when the signal was sufficiently settled.
 *======================================================================*/
    CSFloat64* GetFreqPtr
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the maximum time
 *======================================================================*/
    CSFloat64 GetMaxTime() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of points in the time and frequency 
    arrays.
 *======================================================================*/
    CSUInt32 GetNumPoints
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;

/*======================================================================*
    Get the measurement bandwidth
 *======================================================================*/
    CSFloat64 GetMeasurementBandwidth() const;

/*======================================================================*
    Get the requested RTW
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency() const;

/*======================================================================*
    Get the requested RBW
 *======================================================================*/
    CSFloat64 GetRequestedRBW() const;

/*======================================================================*
    Get the requested RTW
 *======================================================================*/
    CSFloat64 GetRequestedRTW() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns a pointer to the time array.  The time array 
    contains the time at the midpoint of each acquisition segment.  The 
    user will typically find the segment where the signal settled, and 
    then look of the time of that segment with this function to 
    determine the settling time.
 *======================================================================*/
    CSFloat64* GetTimePtr
    (
        CSUInt32 site=0                 // [in] optional site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
   load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] datatree to load from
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
    This function determines whether the user will specify the 
    resolution bandwidth (the precision with which the frequency is 
    measured) or the resolution time width (the precision with which the 
    time is measured). These are specified as  TTF_CONTROL_RBW or 
    TTF_CONTROL_RTW.  TTF_CONTROL_RBW is the default, and therefore will 
    be used if this function is not called.  If the control type is RBW, 
    then SetRequestedRBW() should be called to set the RBW.  If the 
    control type is RTW, then SetRequestedRTW() should be called to set 
    the RTW.
 *======================================================================*/
    void SetControlType
    (
        CSUInt32 controlType            // [in] control type (defined above)
    );

/*======================================================================*
    This function determines the total length of the acquisition (in 
    seconds).  The acquisition will be divided into sections depending 
    on the requested RBW or RTW.  A longer acquisition time will yield 
    more of these sections, and also increase processing time.  The 
    maximum acqusition time is limited by the capture memory on the 
    receiver, which is currently 1 Msample.  At the current sample rate 
    of 65 Msps, the maximum value for this function is 0.0153846 
    seconds.
 *======================================================================*/
    void SetMaxTime
    (
        CSFloat64 maxTime_Sec           // [in] max time to look
    );

/*======================================================================*
    Set the width of the band to search. This is typically used in
    conjunction with "SetMeasurementFrequency( )". These two functions
    specify the center and width of the frequency spectrum to search.
    The default behavior is to search the entire IF band.
 *======================================================================*/
    void SetMeasurementBandwidth
    (
        CSFloat64 bandwidth             // [in] Measurement bandwidth
    );

/*======================================================================*
    Set the center of the band to search. This is typically used in
    conjunction with "SetMeasurementBandwidth( )". These two functions
    specify the center and width of the frequency spectrum to search.
    The default behavior is to search the entire IF band.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 frequency             // [in] Measurement frequency
    );

/*======================================================================*
    This function sets the requested RBW.  This uses the RBW to 
    determine how many bins are created in the processing.  This means 
    that frequency resolution (how precisely we know the frequency of 
    the signal) is the controlling factor.  This function is only valid 
    if the control type is set to RBW.  The actual RBW will differ 
    slightly due to signal processing constraints and can be found by 
    calling GetActualRBW() after the measurement group is executed.
 *======================================================================*/
    void SetRequestedRBW
    (
        CSFloat64 RBW                   // [in] requested RBW
    );

/*======================================================================*
    This function sets the requested RTW.  This uses the RTW to 
    determine how many bins are created in the processing.  This means 
    that time resolution (how precisely we know the time of the signal 
    measurements) is the controlling factor.  This function is only 
    valid if the control type is set to RTW.  The actual RTW will differ 
    slightly due to signal processing constraints and can be found by 
    calling GetActualRTW() after the measurement group is executed.
 *======================================================================*/
    void SetRequestedRTW
    (
        CSFloat64 RTW                   // [in] requested RTW
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFTimeToFreq
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFTimeToFreq();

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
        CSTokenizer& tkz                // [in] tokenizer
    );

/*======================================================================*
    Process a result message
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [modify] tokenizer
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
        CSString& string,
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFTimeToFreq
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFTimeToFreqData*  m_pData;
};



/*======================================================================*
    Create a RFTimeToFreq measurement

    RFTimeToFreqPtr pTTF = CreateRFTimeToFreq("TTF", pMG);
    pTTF->AnyRFTimeToFreqFunction();
 *======================================================================*/
RFTimeToFreqPtr RFAPI_LINKSPEC CreateRFTimeToFreq
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);

#endif

