
/*============================================================================*
 |                                                                            |
 | Copyright (C) 2006, Credence Systems Corp.                                 |
 | 7899 Lexington Drive, Suite 104                                            |
 | Colorado Springs, CO 80920                                                 |
 |                                                                            |
 | All rights reserved. The source code contained in this file is a           |
 | proprietary trade secret of Credence Systems Corporation. No part of this  |
 | program may be copied, transmitted, or duplicated by any means without     |
 | prior written approval of Credence Systems Corporation.                    |
 |                                                                            |
 *============================================================================*/



#ifndef RFPhsEvmTS_h
#define RFPhsEvmTS_h



#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "RFMeasurement.h"



class RFPhsEvmTSData ;
class CSDataTree ;



/*============================================================================*
   Smart pointer to an RFPhsEvmTS
 *============================================================================*/

class RFPhsEvmTS ;
typedef CSRefPtr<RFPhsEvmTS> RFPhsEvmTSPtr ;



/*============================================================================*
   The RFPhsEvmTS measurement computes the Error Vector Magnitude (EVM) of a
   received Phs signal. Evm is a measure of how close the the symbols within
   the received signal are to their ideal location. Evm is measured as a
   percentage. Evm of zero (0.0) indicates that the received symbols are
   exactly where they should be. Evm of 0.01 indicates that the received
   symbols are within 1% of where they should be. Evm of 0.10 indicates that
   the received symbols are within 10% of where they should be. Evm of 1.0
   indicates that the received symbols are very far from where they should be
   (100% off).
 *============================================================================*/

class RFAPI_LINKSPEC RFPhsEvmTS : public RFMeasurement
{

    //   C o n s t r u c t o r s

protected:

    RFPhsEvmTS
    (
        const CSChar* name,
              MGPtr&  mgPtr
    ) ;



    //   D e s t r u c t o r

protected:

   ~RFPhsEvmTS( ) ;



   //   F r i e n d   F u n c t i o n s




   //   P u b l i c   F u n c t i o n s

public:

/*============================================================================*
   This function returns a float that is the average Error Vector Magnitude
   (Evm) across all symbols. This function takes an optional parameter to
   specify the site (used in multisite applications). The value returned by
   this function represents a percentage. That is, a returned value of 0.01
   indicates 1% error. A returned value of 0.10 indicates 10% error. A
   returned value of 1.00 indicates 100% error (ouch).
 *============================================================================*/

    CSFloat32 GetEVM
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns Error Vector Magnitude (Evm) on a symbol-by-symbol
   basis. It returns a pointer to an array of 112 floats (the size of the
   array will always be 112). Evm may not have been computed for all 112
   symbols. Symbols that have Evm values will be positive values in the
   array. Symbols that do not have Evm values will be negative values in the
   array (-1.0). It is up to the caller to traverse the array in a meaningful
   manner. The values returned by this function represents percentages. That
   is, an Evm value of 0.01 indicates 1% error. An Evm value of 0.10
   indicates 10% error. An Evm value of 1.00 indicates 100% error. Again, Evm
   values that are negative indicate that Evm was not computed for that
   symbol.
 *============================================================================*/

    const CSFloat32* GetEvmBySymbol
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function indicates which symbol the user has selected to be the first
   symbol to compute Error Vector Magnitude (Evm) on. The default is symbol
   number 2. Symbols 0 and 1 are called "ramp symbols" and the default is to
   not compute evm on these first two symbols. The user can override the
   default.
 *============================================================================*/

    CSUInt32 GetFirstSymbolNumber( ) const ;



/*============================================================================*
   This function returns a pointer to the first element of an array of I
   symbols. The I symbols are the first dimension of the two-dimensional I
   and Q system. Typically I represents the left-right axis and Q represents
   the up-down axis. When one I symbol is paired with one Q symbol it
   specifies one point on a two-dimensional coordinate system.

   Because the number of I symbols can be large, the system creates an array
   to hold all the values and then fills the array in. This function returns
   the memory address of the first element of this array (after it has been
   created and filled in). The user should create a variable that is a
   pointer to a CSFloat32 ("const CSFloat32*" or "const float*"). Next, the
   user's variable can be assigned the value returned by this function
   (technically this function returns a pointer to a CSFloat32). Finally, the
   user's variable can be used as if it were an array (using the "[ ]"
   notation) to access elements throughout the array.

   Note: The "const" notation in both the function format and the variable
   declaration is required. It indicates that the user is not allowed to
   change any values in the array that is returned. Ommitting the "const"
   from the variable declaration will result in a compile error.
 *============================================================================*/

    const CSFloat32* GetISymbols
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns a pointer to the first element of an array of I
   wavepoints. The I wavepoints are the first dimension of the two-
   dimensional I and Q system. Typically I represents the left-right axis and
   Q represents the up-down axis. When one I wavepoint is paired with one Q
   wavepoint it specifies one point on a two-dimensional coordinate system.

   Because the number of I wavepoints can be large, the system creates an
   array to hold all the values and then fills the array in. This function
   returns the memory address of the first element of this array (after it
   has been created and filled in). The user should create a variable that is
   a pointer to a CSFloat32 ("const CSFloat32*" or "const float*"). Next, the
   user's variable can be assigned the value returned by this function
   (technically this function returns a pointer to a CSFloat32). Finally, the
   user's variable can be used as if it were an array (using the "[ ]"
   notation) to access elements throughout the array.

   Note: The "const" notation in both the function format and the variable
   declaration is required. It indicates that the user is not allowed to
   change any values in the array that is returned. Ommitting the "const"
   from the variable declaration will result in a compile error.
 *============================================================================*/

    const CSFloat32* GetIWaveform
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function indicates which symbol the user has selected to be the last
   symbol to compute Error Vector Magnitude (Evm) on. The default is symbol
   number 111. The user can override the default.
 *============================================================================*/

    CSUInt32 GetLastSymbolNumber( ) const ;



/*============================================================================*
   This function returns the number of symbols that are being returned by the
   GetISymbols() and GetQSymbols() functions. If I and Q symbols were not
   requested, then this function will return zero.
 *============================================================================*/

    CSUInt32 GetNSymbols
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns the number of waveform points that are being
   returned by the GetIWaveform() and GetQWaveform() functions. If I and Q
   waveforms were not requested, then this function will return zero.
 *============================================================================*/

    CSUInt32 GetNWaveforms
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns a float that is the peak Error Vector Magnitude
   (Evm) across all symbols. This function takes an optional parameter to
   specify the site (used in multisite applications). The value returned by
   this function represents a percentage. That is, a returned value of 0.01
   indicates 1% error. A returned value of 0.10 indicates 10% error. A
   returned value of 1.00 indicates 100% error.
 *============================================================================*/

    CSFloat32 GetPeakEvm
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns a pointer to the first element of an array of Q
   symbols. The Q symbols are the second dimension of the two-dimensional I
   and Q system. Typically I represents the left-right axis and Q represents
   the up-down axis. When one I symbol is paired with one Q symbol it
   specifies one point on a two-dimensional coordinate system.

   Because the number of Q symbols can be large, the system creates an array
   to hold all the values and then fills the array in. This function returns
   the memory address of the first element of this array (after it has been
   created and filled in). The user should create a variable that is a
   pointer to a CSFloat32 ("const CSFloat32*" or "const float*"). Next, the
   user's variable can be assigned the value returned by this function
   (technically this function returns a pointer to a CSFloat32). Finally, the
   user's variable can be used as if it were an array (using the "[ ]"
   notation) to access elements throughout the array.

   Note: The "const" notation in both the function format and the variable
   declaration is required. It indicates that the user is not allowed to
   change any values in the array that is returned. Ommitting the "const"
   from the variable declaration will result in a compile error.
 *============================================================================*/

    const CSFloat32* GetQSymbols
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns a pointer to the first element of an array of Q
   wavepoints. The Q wavepoints are the second dimension of the two-
   dimensional I and Q system. Typically I represents the left-right axis and
   Q represents the up-down axis. When one I wavepoint is paired with one Q
   wavepoint it specifies one point on a two-dimensional coordinate system.

   Because the number of Q wavepoints can be large, the system creates an
   array to hold all the values and then fills the array in. This function
   returns the memory address of the first element of this array (after it
   has been created and filled in). The user should create a variable that is
   a pointer to a CSFloat32 ("const CSFloat32*" or "const float*"). Next, the
   user's variable can be assigned the value returned by this function
   (technically this function returns a pointer to a CSFloat32). Finally, the
   user's variable can be used as if it were an array (using the "[ ]"
   notation) to access elements throughout the array.

   Note: The "const" notation in both the function format and the variable
   declaration is required. It indicates that the user is not allowed to
   change any values in the array that is returned. Ommitting the "const"
   from the variable declaration will result in a compile error.
 *============================================================================*/

    const CSFloat32* GetQWaveform
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns a value indicating which receiver the Error Vector
   Magnitude (Evm) was made from. This function takes an optional parameter
   to specify the site (used in multisite applications).
 *============================================================================*/

    CSUInt32 GetReceiver
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns the request IQ Symbols flag. The user can specify
   that I and Q symbols are to be returned or not. The default is not to
   return I and Q symbols.
 *============================================================================*/

    CSBoolean GetRequestIQSymbols( ) const ;



/*============================================================================*
   This function returns the request IQ Waveforms flag. The user can specify
   that I and Q waveforms are to be returned or not. The default is not to
   return I and Q waveforms. Note, returning I and Q waveforms requires a
   great deal of processing and slows the measurement down considerably.
   Unless you have a real need for the waveform data it is strongly
   recommended to turn this flag off.
 *============================================================================*/

    CSBoolean GetRequestIQWaveforms( ) const ;



/*============================================================================*
   This function returns the correlation found between the received symbols
   and the ideal symbols. This will return a value between zero (no
   correlation) and one (perfect correlation). This is not to be confused
   with Error Vector Magnitude (Evm). It exists as a secondary indication of
   how well the measured waveform (symbols) matches the ideal waveform
   (symbols).
 *============================================================================*/

    CSFloat32 GetSymbolsCorrelation
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns the correlation found between the received training
   sequence and the ideal training sequence. This will return a value between
   zero (no correlation) and one (perfect correlation). This is not to be
   confused with Error Vector Magnitude (Evm). It exists as a secondary
   indication of how well the measured waveform (training sequence) matches
   the ideal waveform (training sequence).
 *============================================================================*/

    CSFloat32 GetTrainingSequenceCorrelation
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns a pointer to an array of two integers. The first
   integer is the lowest index that the training sequence was found at. The
   second integer is the highest index that the training sequence was found
   at. If averaging is set to 1, these two numbers will be the same. If
   averaging is set to more than 1, these two numbers could differ - they
   will hold the lowest and highest addresses where the training sequence was
   found at over all the measurements being averaged.
 *============================================================================*/

    const CSUInt32* GetTrainingSequenceFoundAt
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns the beginning index in the measured waveform to
   search for the training sequence at. The default is 2,329. A Phs message
   has a training sequence at the beginning. This measurement searches for
   the training sequence. Once the training sequence has been found, the
   location of all the symbols is known.
 *============================================================================*/

    CSUInt32 GetTrainingSequenceSearchFrom( ) const ;



/*============================================================================*
   This function returns the ending index in the measured waveform to search
   for the training sequence at. The default is 2,349. A Phs message has a
   training sequence at the beginning. This measurement searches for the
   training sequence. Once the training sequence has been found, the location
   of all the symbols is known.
 *============================================================================*/

    CSUInt32 GetTrainingSequenceSearchTo( ) const ;



/*============================================================================*
   This function returns whether the received message is a Phs Uplink message
   or a Downlink message. This function returns either CS_TRUE or CS_FALSE.
   CS_TRUE indicates that the received message is an Uplink message. CS_FALSE
   indicates that the received message is a Downlink message. The two
   messages have different training sequences (Unique Words) that are
   searched for.
 *============================================================================*/

    CSBoolean GetUseUplinkFormat( ) const ;



/*============================================================================*
   This function allows the user to specify the first symbol number to be
   included in the Error Vector Magnitude (Evm) calculations. A Phs message
   has 112 symbols (numbered 0 - 111). The default first symbol number is 2.
   The Phs standards specify that the first two symbols (0 and 1) are ramp
   symbols. The user can override the default to any value between 0 and 111.

   Note: The first symbol number should not be greater than the last symbol
         number. If this happens, the software will automatically switch the
         first and last symbol numbers.
 *============================================================================*/

    void SetFirstSymbolNumber
    (
        CSUInt32 symbolNumber
    ) ;



/*============================================================================*
   This function allows the user to specify the last symbol number to be
   included in the Error Vector Magnitude (Evm) calculations. A Phs message
   has 112 symbols (numbered 0 - 111). The default last symbol number is 111.
   The user can override the default to any value between 0 and 111.

   Note: The last symbol number should not be less than the first symbol
         number. If this happens, the software will automatically switch the
         first and last symbol numbers.
 *============================================================================*/

    void SetLastSymbolNumber
    (
        CSUInt32 symbolNumber
    ) ;



/*============================================================================*
   When computing EVM, a modulated signal is first demodulated into it's I
   and Q components and then filtered and decimated. An intermediate result
   is a number of I and Q symbols. These I and Q symbols are then used to
   compute a single EVM value.

   This function allows the user to specify whether or not the measurement
   should also return the demodulated, decimated I and Q symbols as part of
   the measurement results. If this is set to false (do NOT return I and Q
   symbols) EVM can still be computed - the actual I and Q symbols that were
   used to compute the one EVM value will not be returned or available to the
   user. By not returning the I and Q symbols, the measurement will take
   slightly less time to run. If this is set to true (DO return I and Q
   symbols) the actual I and Q symbols that were used to compute the one EVM
   value will be returned and available to the user.

   Note: The SetRequestIQSymbols() function returns demodulated I and Q data
   after it has been decimated by the symbol rate. The SetRequestIQWaveforms()
   function returns demodulated I and Q data before it has been decimated.
 *============================================================================*/

    void SetRequestIQSymbols
    (
        CSBoolean requestIQSymbols
    ) ;



/*============================================================================*
   When computing EVM, a modulated signal is first demodulated into it's I
   and Q components and then filtered and decimated. An intermediate result
   is a number of I and Q symbols. These I and Q symbols are then used to
   compute a single EVM value.

   This function allows the user to specify whether or not the measurement
   should also return the demodulated I and Q waves as part of the measurement
   results. If this is set to false (do NOT return I and Q waves) EVM can
   still be computed - the actual I and Q waves that were used to compute the
   one EVM value will not be returned or available to the user. By not
   returning the I and Q waves, the measurement will take much less time to
   run. If this is set to true (DO return I and Q waves) the actual I and Q
   waves that were used to compute the one EVM value will be returned and
   available to the user.

   Note: The SetRequestIQSymbols() function returns demodulated I and Q data
   after it has been decimated by the symbol rate. The SetRequestIQWaveforms()
   function returns demodulated I and Q data before it has been decimated.
   These will include I and Q locations in between symbol locations (as I
   and Q are transitioning between symbols).
 *============================================================================*/

    void SetRequestIQWaveforms
    (
        CSBoolean requestIQWaves
    ) ;



/*============================================================================*
   This function allows the user to specify the beginning index in the
   measured waveform to start searching for the training sequence at. The
   default is 2,329. A Phs message has a training sequence at the beginning.
   This measurement searches for the training sequence. Once the training
   sequence has been found, the location of all the symbols is known.

   Note: Setting the training sequence search from and training sequence
         search to very close to each other will cause the measurement to run
         faster. Use the GetTrainingSequenceFoundAt() function for feedback
         about where the training sequence was actually found at.
 *============================================================================*/

    void SetTrainingSequenceSearchFrom
    (
        CSUInt32 measuredWaveformIndex
    ) ;



/*============================================================================*
   This function allows the user to specify the ending index in the measured
   waveform to stop searching for the training sequence at. The default is
   2,349. A Phs message has a training sequence at the beginning. This
   measurement searches for the training sequence. Once the training sequence
   has been found, the location of all the symbols is known.

   Note: Setting the training sequence search from and training sequence
         search to very close to each other will cause the measurement to run
         faster. Use the GetTrainingSequenceFoundAt() function for feedback
         about where the training sequence was actually found at.
 *============================================================================*/

    void SetTrainingSequenceSearchTo
    (
       CSUInt32 measuredWaveformIndex
    ) ;



/*============================================================================*
   This function allows the user to specify that a Phs Downlink message is
   being received and measured. If the user does not specify which message
   type is being received (if this function is not called), the default is
   that an Uplink message is being received. An Uplink message is a message
   from the cell phone to the cell tower (base station). A Downlink message
   is a message from the cell tower (base station) to the cell phone.
 *============================================================================*/

    void SetUseDownlinkFormat( ) ;



/*============================================================================*
   This function allows the user to specify that a Phs Uplink message is
   being received and measured. If the user does not specify which message
   type is being received (if this function is not called), the default is
   that an Uplink message is being received. An Uplink message is a message
   from the cell phone to the cell tower (base station). A Downlink message
   is a message from the cell tower (base station) to the cell phone.
 *============================================================================*/

    void SetUseUplinkFormat( ) ;



/*============================================================================*
   This function allows the user to specify that either a Phs Uplink or a
   Downlink message is being received and measured. This function takes a
   boolean parameter. In order to specify that a Phs Uplink message is being
   received and measured, pass true (CS_TRUE) into this function. In order to
   specify that a Downlink message is being received and measured, pass false
   (CS_FALSE) into this funcion. If the user does not specify which message
   type is being received (if this function is not called), the default is
   that an Uplink message is being received. An Uplink message is a message
   from the cell phone to the cell tower (base station). A Downlink message
   is a message from the cell tower (base station) to the cell phone.
 *============================================================================*/

    void SetUseUplinkFormat
    (
        CSBoolean useUplinkFormat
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



private:

    friend CSMeasurement* CreateClientRFPhsEvmTS
    (
        const CSChar* keyword,      // [in] keyword used - some measurement might need this
        const CSChar* instanceName, // [in] name of the instance
              MGPtr&  mgPtr         // [in] parent MG
    ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFPhsEvmTSData* m_data ;

} ;



/*============================================================================*
   Create an RFPhsEvmTS measurement.

   Example:
      RFPhsEvmTSPtr myPhsEvmTS = CreateRFPhsEvmTS( "Phs Evm TS", myMG ) ;
      myPhsEvmTS->AnyRFPhsEvmTSFunction( ) ;
 *============================================================================*/

RFPhsEvmTSPtr RFAPI_LINKSPEC CreateRFPhsEvmTS
(
    const CSChar* name, // [in] name specified by user
          MGPtr&  mgPtr // [in] parent MG
);


#endif // RFPhsEvmTS_h

