
/*============================================================================*
 |                                                                            |
 | Copyright (C) 2005, Credence Systems Corp.                                 |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence Systems Corporation. No part of this  |
 | program may be copied, transmitted, or duplicated by any means without     |
 | prior written approval of Credence Systems Corporation.                    |
 |                                                                            |
 *============================================================================*/



#ifndef RFEdgeAcpr_h
#define RFEdgeAcpr_h



#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "RFMeasurement.h"



class RFEdgeAcprData ;
class CSDataTree ;



/*============================================================================*
   Smart pointer to an RFEdgeAcpr
 *============================================================================*/

class RFEdgeAcpr ;
typedef CSRefPtr<RFEdgeAcpr> RFEdgeAcprPtr ;



/*============================================================================*
   The RFEdgeAcpr measurement provides an indication of how much power is
   being generated in bands other than the occupied band for the EDGE RF
   standard. The answer is provided as a ratio between the power in the
   occupied band and the power in adjacent and alternate bands. The ratios
   are available as unnormalized ratios or normalized with respect to the
   bandwidths. The constituent band powers are also provided.
 *============================================================================*/

class RFAPI_LINKSPEC RFEdgeAcpr : public RFMeasurement
{

    //   C o n s t r u c t o r s

protected:

    RFEdgeAcpr
    (
        const CSChar* name,
              MGPtr&  mgPtr
    ) ;



    //   D e s t r u c t o r

protected:

   ~RFEdgeAcpr( ) ;



   //   F r i e n d   F u n c t i o n s




   //   P u b l i c   F u n c t i o n s

public:

/*============================================================================*
   Returns the number of bands being requested. The user specifies the bands
   by calling SetBands( ). SetBands( ) requires the user to specify how many
   bands are to be measured and the frequencies and bandwidths of these
   bands. The GetNBands( ) function returns the number of bands that were
   specified in the SetBands( ) call.
 *============================================================================*/

    CSUInt32 GetBandCount( ) const ;

/*======================================================================*
   Return the number of bands specified (for compatibility)
 *======================================================================*/
    CSUInt32 GetNBands() const;

/*============================================================================*
   This function returns either the band frequency or the band offset (in
   Hz) of the specified band index. When the Edge Acpr frequencies are set
   up, the first or main frequency is an absolute frequency while all other
   frequencies are offsets to the main. For example, the first frequency
   could be 800 MHz while the second and third are -1 MHz and +1 MHz which
   are offsets from the 800.

   The user must specify which frequency or offset is being requested by
   passing in the band index. If the band index is zero (0), then the main
   frequency (absolute) will be returned. If the band index is not zero then
   one of the offsets will be returned.
 *============================================================================*/

    CSFloat64 GetBandFrequency
    (
       CSUInt32 bandIndex // [in] Index of the band frequency / offset.
    ) const ;


/*======================================================================*
    Get the offset of the band
    Note that for index 0, this is actually the center frequency
    (NOTE: This is for compatibility and just calls GetBandFrequency())
 *======================================================================*/
    CSFloat64 GetBandOffset
    (
       CSUInt32 bandIndex               // [in] index of the band
    ) const;

/*============================================================================*
   This function returns the measured powers in the previously specified
   bands. The units are dBm. The powers are returned as an array of floats.
   The caller is not allowed to change the values in this array. Even though
   the return type looks like a pointer to a float, it can be used like an
   array as follows:

      float* bandPowers ;
      bandPowers = edgeAcprMeasurement->GetBandPosers_dBm( ) ;
      printf( "power[ 0 ] = %f dBm\n", bandPowers[ 0 ] ) ;
      printf( "power[ 1 ] = %f dBm\n", bandPowers[ 1 ] ) ;
      printf( "power[ 2 ] = %f dBm\n", bandPowers[ 2 ] ) ;
      printf( "power[ 3 ] = %f dBm\n", bandPowers[ 3 ] ) ;
      printf( "power[ 4 ] = %f dBm\n", bandPowers[ 4 ] ) ;

   Again, these are the measured powers in the bands. These differ from the
   acpr values. The acpr values are the ratios of the different band powers
   to the main band power.

   If multisite has been enabled, the user can specify (optional) which site
   to retrieve band powers for. If ommitted, the default is to return band
   powers for the first site (site zero).
 *============================================================================*/

    const CSFloat32* GetBandPowers_dBm
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns the measured powers in the previously specified
   bands. The units are Watts. The powers are returned as an array of floats.
   The caller is not allowed to change the values in this array. Even though
   the return type looks like a pointer to a float, it can be used like an
   array as follows:

      float* bandPowers ;
      bandPowers = edgeAcprMeasurement->GetBandPosers_Watts( ) ;
      printf( "power[ 0 ] = %f Watts\n", bandPowers[ 0 ] ) ;
      printf( "power[ 1 ] = %f Watts\n", bandPowers[ 1 ] ) ;
      printf( "power[ 2 ] = %f Watts\n", bandPowers[ 2 ] ) ;
      printf( "power[ 3 ] = %f Watts\n", bandPowers[ 3 ] ) ;
      printf( "power[ 4 ] = %f Watts\n", bandPowers[ 4 ] ) ;

   Again, these are the measured powers in the bands. These differ from the
   acpr values. The acpr values are the ratios of the different band powers
   to the main band power.

   If multisite has been enabled, the user can specify (optional) which site
   to retrieve band powers for. If ommitted, the default is to return band
   powers for the first site (site zero).
 *============================================================================*/

    const CSFloat32* GetBandPowers_Watts
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns the bandwidth of the specified band index. The user
   must specify which bandwidth is being requested by passing in the band
   index. If the band index is zero (0), then the bandwidth of the main band
   will be returned. If the band index is not zero then the bandwidth of one
   of the offset bands will be returned (upper / lower adjacent / alternate).
 *============================================================================*/

    CSFloat64 GetBandwidth
    (
       CSUInt32 bandIndex // [in] Index of the band.
    ) const ;



/*============================================================================*
   Returns the normalized power ratios between bands. This is returned as an
   array. The first entry ([0]) is the ratio between the main channel and the
   first offset. The second entry ([1]) is the ratio between the main channel
   and the second offset. Etc..

   Normalized means that the bandwidths are taken into account and band
   powers are adjusted accordingly. Usually, the offset bands (adjacent and
   alternate) are narrower than the main channel. Therefore, the total power
   in the main channel will be much larger than the offset bands. An
   adjustment is made to compensate for the difference between the main
   channel and offsets. This results in the answer being in dB / Hz instead
   of simply dB.

   The result that is returned is an array of power ratios (floats). The
   caller is not allowed to change values in the returned array. While the
   type being returned is a pointer to a float, it can be used like an array
   as follows:

      float* powerRatios ;
      powerRatios = edgeAcprMeasurement->GetNormalizedPowerRatios_dB( ) ;
      printf( "lower adjacent  = %f dB\n", powerRatios[ 0 ] ) ;
      printf( "upper adjacent  = %f dB\n", powerRatios[ 1 ] ) ;
      printf( "lower alternate = %f dB\n", powerRatios[ 2 ] ) ;
      printf( "upper alternate = %f dB\n", powerRatios[ 3 ] ) ;

   If multisite has been enabled, the user can specify (optional) which site
   to retrieve power ratios for. If ommitted, the default is to return power
   ratios for the first site (site zero).
 *============================================================================*/

    const CSFloat32* GetNormalizedPowerRatios_dB
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns the number of ratios calculated by the measurement.
   This will always be one less than the number of bands  specified in the
   SetBands( ) function. In essence, it tells the caller how big the arrays
   returned by GetNormalizedPowerRatios_dB( ) and
   GetUnNormalizedPowerRatios_dB( ) will be.
 *============================================================================*/

    CSUInt32 GetPowerRatioCount
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;


/*============================================================================*
   For compatibility (calls GetPowerRatioCount())
 *============================================================================*/

    CSUInt32 GetNPowerRatios
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   Returns the unnormalized power ratios between bands. This is returned as
   an array. The first entry ([0]) is the ratio between the main channel and
   the first offset. The second entry ([1]) is the ratio between the main
   channel and the second offset. Etc..

   Unnormalized means that the bandwidths are not taken into account and band
   powers are not adjusted accordingly. Usually, the offset bands (adjacent
   and alternate) are narrower than the main channel. Therefore, the total
   power in the main channel will be much larger than the offset bands. An
   adjustment can be made to compensate for the bandwidth difference between
   the main channel and offsets.

   The result that is returned is an array of power ratios (floats). The
   caller is not allowed to change values in the returned array. While the
   type being returned is a pointer to a float, it can be used like an array
   as follows:

      float* powerRatios ;
      powerRatios = edgeAcprMeasurement->GetUnNormalizedPowerRatios_dB( ) ;
      printf( "lower adjacent  = %f dB\n", powerRatios[ 0 ] ) ;
      printf( "upper adjacent  = %f dB\n", powerRatios[ 1 ] ) ;
      printf( "lower alternate = %f dB\n", powerRatios[ 2 ] ) ;
      printf( "upper alternate = %f dB\n", powerRatios[ 3 ] ) ;

   If multisite has been enabled, the user can specify (optional) which site
   to retrieve power ratios for. If ommitted, the default is to return power
   ratios for the first site (site zero).
 *============================================================================*/

    const CSFloat32* GetUnNormalizedPowerRatios_dB
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function allows the user to specify the acpr bands to be measured.
   The user passes in an array of frequencies and an array of bandwidths. The
   user must also specify the size of the arrays.

   The first value in the frequency array is an absolute frequency. All other
   values in the frequency array are offsets. For example, the first
   frequency might be 800 MHz while the next two frequencies might be -1 MHz
   and +1 MHz (offsets to the 800).

   All entries in the bandwidth array are the same - the widths of the
   frequencies in the frequency array. The first value in the bandwidth array
   specifies the bandwidth of the first value in the frequency array. The
   second value in the bandwidth array specifies the bandwisth of the second
   value in the frequency array. And so on.
 *============================================================================*/

    virtual void SetBands
    (
              CSUInt32   bandCount,   // [in] The number of bands to measure
        const CSFloat64* frequencies, // [in] Center frequencies of bands
        const CSFloat64* bandwidths   // [in] Bandwidths of the bands
    ) ;



    //   N o n - A p i   P u b l i c   F u n c t i o n s

BEGIN_INTERNAL_USE

public:

/*============================================================================*
   Update the settings (previous = current). You must call the base class
   version of this inside your implementation.
 *============================================================================*/

    virtual void CommitChanges( ) ;



/*============================================================================*
   Process a token in the string interface (this is used within the Load(tokenizer)
   function).
 *============================================================================*/

    virtual CSBoolean HandleToken
    (
        const CSString&    token,
              CSTokenizer& tokenizer
    ) ;



/*============================================================================*
   Load from a datatree.
 *============================================================================*/

    void Load
    (
        CSDataTree* pTree // [in] Data tree to load from.
    ) ;



/*============================================================================*
   Process a result message
 *============================================================================*/

    virtual void ProcessResult
    (
        CSTokenizer& tokenizer, // [modify] tokenizer
        CSUInt32     Site // [in] site that these results apply to
    ) ;



/*============================================================================*
   Save as code to buffers
 *============================================================================*/

    virtual void SaveAsCode
    (
        const CSString& indent,             // [in] the indent string (by value on purpose)
              CSString& fileScopeBuffer,    // [in, out] buffer for file scope code
              CSString& measurementsBuffer, // [in, out] buffer for setup code
              CSString& resultsBuffer       // [in, out] buffer for results code
    ) const ;



/*============================================================================*
   Save the results to a file
 *============================================================================*/

    virtual void SaveResults
    (
        FILE* fp
    ) ;



/*============================================================================*
   Send the state as a string
 *============================================================================*/

    void ToString
    (
        CSString& string,                 // [in] string to save to
        CSBoolean saveChangesOnly = false // [in] set to true to write only the changes since the last Commit()
    ) ;

END_INTERNAL_USE



   //   P r o t e c t e d   F u n c t i o n s

   void ValidateBandIndex
   (
             CSUInt32 bandIndex,
       const CSChar*  functionNameToPutOnCallStack
   ) const ;



private:

    friend CSMeasurement* CreateClientRFEdgeAcpr
    (
        const CSChar* keyword,      // [in] keyword used - some measurement might need this
        const CSChar* instanceName, // [in] name of the instance
              MGPtr&  mgPtr         // [in] parent MG
    ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFEdgeAcprData* m_data ;

} ;



/*======================================================================*
    Create a RFEdgeAcpr measurement

    RFEdgeAcprPtr pACPR = CreateRFEdgeAcpr("acpr", pMG);
    pACPR->AnyRFEdgeAcprFunction();
 *======================================================================*/
RFEdgeAcprPtr RFAPI_LINKSPEC CreateRFEdgeAcpr
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif // RFEdgeAcpr_h

