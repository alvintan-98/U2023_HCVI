
#ifndef RFNoiseFigure_H
#define RFNoiseFigure_H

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
class RFNoiseFigure;
class RFNoiseFigureData;

/*======================================================================*
    Smart pointer to an RFNoiseFigure
 *======================================================================*/
typedef CSRefPtr<RFNoiseFigure> RFNoiseFigurePtr;

/*======================================================================*
    The RFNoiseFigure measurement calculates the noise figure of a DUT 
    in dB.  Noise correction must be enabled in order to use this 
    measurement (see the SetNoiseCorrection and SetCorrectionMode 
    functions under RFMeasurementHost).
 *======================================================================*/
class RFAPI_LINKSPEC RFNoiseFigure : public RFMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the cold temperature of the measurement
 *======================================================================*/
    CSFloat32 GetColdTemp
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Get the DUT Gain (dB)
    (Set by user)
 *======================================================================*/
    CSFloat32 GetDUTGain_dB() const;

/*======================================================================*
    Get the hot temperature of the measurement
 *======================================================================*/
    CSFloat32 GetHotTemp
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the power measurement made while the
    noise source was turned off.  If averaging is used, this will
    be the average value.  This is an intermediate result used
    to calculate noise figure.
 *======================================================================*/
    CSFloat32 GetMeasuredColdPower_Watts
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns the power measurement made while the
    noise source was turned on.  If averaging is used, this will
    be the average value.  This is an intermediate result used
    to calculate noise figure.
 *======================================================================*/
    CSFloat32 GetMeasuredHotPower_Watts
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the measurement BW (Hz)
    (Set by user)
 *======================================================================*/
    CSFloat64 GetMeasurementBandwidth() const;

/*======================================================================*
    Get the ENR of the measure port
 *======================================================================*/
    CSFloat32 GetMeasurePortENR_dB
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the result of the noise figure calculation in 
    dB.  Typically, this is the only results function used for this 
    measurement in production test.
 *======================================================================*/
    CSFloat32 GetNoiseFigure_dB
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the post-DUT loss (dB)
    (Set by user)
 *======================================================================*/
    CSFloat32 GetPostDUTLoss_dB() const;

/*======================================================================*
    Get the pre-DUT loss (dB)
    (Set by user)
 *======================================================================*/
    CSFloat32 GetPreDUTLoss_dB() const;

/*======================================================================*
    Get the carrier frequency of the source (Hz)
    (Set by user)
 *======================================================================*/
    CSFloat64 GetSourceFrequency() const;
END_INTERNAL_USE

/*======================================================================*
    Get the ENR of the source port
 *======================================================================*/
    CSFloat32 GetSourcePortENR_dB
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the source port name
    (Set by user)
 *======================================================================*/
    const CSChar* GetSourcePortName() const;

/*======================================================================*
    Get the source port number
    (Set by user)
 *======================================================================*/
    PhysicalPort GetSourcePortNumber() const;
END_INTERNAL_USE

/*======================================================================*
    Get the uncorrected Noise Figure (dB)
 *======================================================================*/
    CSFloat32 GetUncorrectedNoiseFigure_dB
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    This function informs the noise figure measurement of the gain of 
    the DUT for use in calculating the noise figure of the DUT.  The DUT 
    gain defaults to 0 dB if this function is not called.
 *======================================================================*/
    void SetDUTGain_dB
    (
        CSFloat32 gain                  // [in] gain of the DUT (dB)
    );

/*======================================================================*
    This function sets the bandwidth used for the power measurements 
    that form the basis of the noise figure measurement.  This bandwidth 
    should match the bandwidth of the noise calibration, which defaults 
    to 4 MHz.
 *======================================================================*/
    void SetMeasurementBandwidth
    (
        CSFloat64 bandwidth             // [in] bandwidth (Hz)
    );

/*======================================================================*
    This function advises the noise figure measurement that there is 
    loss in the measurement path after the DUT that should be taken into 
    account in calculating noise figure.  The post DUT loss defaults to 
    0 dB if this function is not called. The value passed to this 
    function must be greater than or equal to 0.
 *======================================================================*/
    void SetPostDUTLoss_dB
    (
        CSFloat32 loss_dB               // [in] post DUT loss (dB)
    );

/*======================================================================*
    This function advises the noise figure measurement that there is 
    loss in the measurement path before the DUT that should be taken 
    into account in calculating noise figure.  The pre DUT loss defaults 
    to 0 dB if this function is not called. The value passed to this 
    function must be greater than or equal to 0.
 *======================================================================*/
    void SetPreDUTLoss_dB
    (
        CSFloat32 loss_dB               // [in] pre DUT loss (dB)
    );

/*======================================================================*
    This function sets the frequency upon which the noise figure 
    calculation will be made.  The noise sources output different levels 
    of noise as a function of frequency.  This function allows the noise 
    figure measurement to determine what noise source ENR should be used 
    for the noise figure calculation.
 *======================================================================*/
    void SetSourceFrequency
    (
        CSFloat64 freq_Hz               // [in] source frequency (Hz)
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the source port name
    This requires a port map to have been loaded
 *======================================================================*/
    void SetSourcePortName
    (
        const CSChar* portName          // [in] Name of the port (Multisite)
    );
END_INTERNAL_USE

/*======================================================================*
    Set the source port number
 *======================================================================*/
    void SetSourcePortNumber
    (
        PhysicalPort portNumber         // [in] Number of the port (Single site)
    );

BEGIN_INTERNAL_USE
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
        FILE* fp
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFNoiseFigure
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFNoiseFigure();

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
        const CSString& token,
        CSTokenizer& tkz
    );

/*======================================================================*
    Process the result arriving from the server
 *============================================================*/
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

    friend CSMeasurement* CreateClientRFNoiseFigure
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    RFNoiseFigureData*  m_pData;
};



/*======================================================================*
    Create a RFNoiseFigure measurement

    RFNoiseFigurePtr pNF = CreateRFNoiseFigure("nf", pMG);
    pNF->AnyRFNoiseFigureFunction();
 *======================================================================*/
RFNoiseFigurePtr RFAPI_LINKSPEC CreateRFNoiseFigure
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG  
);

#endif 

