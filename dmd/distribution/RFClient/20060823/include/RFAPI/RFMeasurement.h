
#ifndef RFMeasurement_H
#define RFMeasurement_H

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

class RFMeasurement;
class RFMeasurementData;

/*======================================================================*
    Smart pointer to an RFMeasurement
 *======================================================================*/
typedef CSRefPtr<RFMeasurement> RFMeasPtr;

/*======================================================================*
    This class implments the functions that are common to all RF 
    measurements.  An RF measurement is a measurement that uses RF 
    receivers (as opposed to baseband receivers).  An RF measurement can 
    have any combination of RF, baseband, or noise stimuli.  The common 
    RF measurement functions control features that are either unique to 
    RF receivers or are implemented by the RF port electronics.
 *======================================================================*/
class RFAPI_LINKSPEC RFMeasurement : public CSMeasurement
{

public:

/*======================================================================*
    This function disables the single downconversion option in the RF 
    system.  This is the default behavior of the system, so this 
    function only needs to be called if single downconversion was 
    enabled previously for the given measurement.
 *======================================================================*/
    void DisableSingleDownConversion();

/*======================================================================*
    This function enables the single downconversion option in the RF 
    system.  Currently, this functionality is only supported for noise 
    figure measurement.  Single downconversion causes the second stage 
    of downconversion to be skipped, so the first stage of 
    downconversion places the center of the RF band at the final IF in 
    one step.
 *======================================================================*/
    void EnableSingleDownConversion
    (
        CSBoolean useSingleDownConversion = true
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the center frequency
 *======================================================================*/
    CSFloat64 GetCenterFrequency() const;

/*======================================================================*
    Get the Max expected power (dBm) on the measurement port
 *======================================================================*/
    CSFloat32 GetMaxExpectedPower_dBm() const;

/*======================================================================*
    Get the max expected power (dBm) in the narrowband pass band
 *======================================================================*/
    CSFloat32 GetMaxExpectedNarrowbandPower_dBm() const;

/*======================================================================*
    Get the measurement port
 *======================================================================*/
    PhysicalPort GetMeasurementPort() const;

/*======================================================================*
    Get the measurement port
 *======================================================================*/
    const CSChar* GetMeasurementPortName() const;

/*======================================================================*
    Get the port path
        PATH_SOURCE
        PATH_MEASURE
        PATH_HIGH_SENSITIVITY
 *======================================================================*/
    PortPath GetMeasurementPortPath() const;

/*======================================================================*
    Returns true if single down conversion is in use
 *======================================================================*/
    CSBoolean GetSingleDownConversion() const;

/*======================================================================*
    Returns: true if dither is on
 *======================================================================*/
    CSBoolean IsDitherOn() const;

/*======================================================================*
    Returns: true if Narrowband path is selected
 *======================================================================*/
    CSBoolean IsNarrowbandPathSelected() const;

/*======================================================================*
    Returns: true if Wideband path is selected
 *======================================================================*/
    CSBoolean IsWidebandPathSelected() const;

/*======================================================================*
    load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree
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
    The narrowband path engages a 6 kHz bandpass filter and adds 
    approximately 30 dB of gain to the signal path on the RF receiver.  
    This feature is useful for measuring a faint signal in the presence 
    of a strong signal (e.g., a phase noise measurement).
 *======================================================================*/
    void SelectNarrowbandPath();

/*======================================================================*
    The wideband path is the default RF receiver path, so this function 
    only needs to be called if the narrowband path was previously 
    selected for the given measurement.
 *======================================================================*/
    void SelectWidebandPath();

/*======================================================================*
    The SetCenterFrequency function allows the RF system to determine 
    the proper system LO frequency by specifying the center of the 
    frequency band (in Hz) for the measurement. Since there is only one 
    system LO, measurements performed at different center frequencies 
    cannot be performed simultaneously. These measurements may be added 
    to the same measurement group, but the system will have to acquire 
    the data for the measurements in at least two different acquisitions.
    This function should be called for every RF measurement.
 *======================================================================*/
    void SetCenterFrequency
    (
        CSFloat64 centerFrequency       // [in] measurement frequency
    );

/*======================================================================*
    This function causes the dither signal to be turned off.  This 
    function is only needed for users who are performing time domain 
    measurements.  The dither signal is out of band for all other 
    measurements.
 *======================================================================*/
    void SetDitherOff();

/*======================================================================*
    This function causes the dither signal to be present during 
    acquisitions.  This is the default behavior of the system, so this 
    function only needs to be called if single downconversion was 
    enabled previously for the given measurement.  The dither signal 
    improves the performance of the receivers.  This should be turned 
    off for time domain measurements, because the dither signal will 
    appear in the output.  For all other measurements, the dither signal 
    is out of band.
 *======================================================================*/
    void SetDitherOn
    (
        CSBoolean turnItOn = true
    );

/*======================================================================*
    The SetMaxExpectedPower_dBm function allows the user to specify the 
    maximum power (in dBm) that the tester will see at the measurement 
    port. This allows the tester to set the proper amount of attenuation 
    to protect the RF electronics.  If the narrowband path is used, the
    user may choose to set a different max expected power in the narrowband
    pass band than in the entire spectrum seen by the RF port.
    Call SetMaxExpectedNarrowbandPower_dBm() to set the narrowband power
    if it's different than the wideband power seen by the port.
    This function should be called for every RF measurement.
 *======================================================================*/
    void SetMaxExpectedPower_dBm
    (
        CSFloat32 maxExpectedPower_dBm  // [in] Max expected power to measurement port
    );

/*======================================================================*
    Set the max expected power (dBm) in the narrowband pass band.
    If the port will see significantly less power in the narrowband pass band
    (approximately +/- 5 kHz from measurement center freq) than elsewhere
    in the spectrum, use this function to indicate the power seen in the
    narrowband pass band.
    Until this function is called, the max expected narrowband power tracks
    the max expected power.  Once this function is called with a power
    other than the current max expected power, the link is broken and
    the max expected narrowband power remains at the power level set
    in the call to SetMaxExpectedNarrowbandPower_dBm().
    This function should be called for every RF measurement.
 *======================================================================*/
    void SetMaxExpectedNarrowbandPower_dBm
    (
        CSFloat32 power_dBm
    );

/*======================================================================*
    The SetMeasurementPort function specifies the RF port from which 
    data will be acquired to make the measurement. Valid values are 
    defined in RFAPI/MeasDefs.h and are currently:

    <pre>
    PORT_RF1
    PORT_RF2
    PORT_RF3
    PORT_RF4
    PORT_RF5
    PORT_RF6
    PORT_RF7
    PORT_RF8
    </pre>

    This function should be called for every RF measurement.
 *======================================================================*/
    void SetMeasurementPort
    (
        PhysicalPort portNumber         // [in] port number to measure on
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the measurement port. This is the multisite version that works
    with a string port name.
 *======================================================================*/
    void SetMeasurementPort
    (
        const CSChar* portName          // [in] port name to measure on
    );
END_INTERNAL_USE

/*======================================================================*
    The SetMeasurementPortPath function specifies the path in the port 
    module from which data will be acquired to make the measurement. 
    Valid values are defined in RFAPI/MeasDefs.h and are currently:

    <pre>
    PATH_SOURCE
    PATH_MEASURE
    PATH_HIGH_SENSITIVITY
    </pre>

    The source path is a coupled path that measures the signal being 
    sourced from the port.  The measure path is a coupled path that 
    measures the signal being received from the DUT.  The high 
    sensitivity path is a direct measurement path that is used to 
    measure signals below -12 dBm received from the DUT.  This function 
    should be called for every RF measurement.
 *======================================================================*/
    void SetMeasurementPortPath
    (
        PortPath portPath               // [in] path to measure on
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
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    ) = 0;
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFMeasurement
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr,                   // [in] parent MG
        const CSChar* typeString        // [in] type of measurement (as a string)
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFMeasurement();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    virtual void CommitChanges() = 0;

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function)
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,
        CSTokenizer& tkz
    ) = 0;

/*======================================================================*
    save to buffers as code
 *======================================================================*/
    void SaveAsCode
    (
        const CSString& indent,         // [in] indent level
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope statements
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
        CSString& resultsBuffer         // [in, out] buffer for results code
    ) const;

private:

    RFMeasurementData*  m_pRFData;
};

#endif

