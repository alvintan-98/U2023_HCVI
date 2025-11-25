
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



#ifndef RFEdgeEvmTS_h
#define RFEdgeEvmTS_h



#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "RFMeasurement.h"



class RFEdgeEvmTSData ;
class CSDataTree ;



/*============================================================================*
   Smart pointer to an RFEdgeEvmTS
 *============================================================================*/

class RFEdgeEvmTS ;
typedef CSRefPtr<RFEdgeEvmTS> RFEdgeEvmTSPtr ;



/*============================================================================*
   The RFEdgeEvmTS measurement computes the Error Vector Magnitude (EVM) of a
   received Edge signal. Evm is essentially a measure of how close the
   the symbols within the received signal are to their ideal location. Evm is
   measured as a percentage. Evm of zero (0.0) indicates that the received
   symbols are exactly where they should be. Evm of 0.01 indicates that the
   received symbols are within 1% of where they should be. Evm of 0.10
   indicates that the received symbols are within 10% of where they should
   be. Evm of 1.0 indicates that the received symbols are very far from where
   they should be (100% off).
 *============================================================================*/

class RFAPI_LINKSPEC RFEdgeEvmTS : public RFMeasurement
{

    //   C o n s t r u c t o r s

protected:

    RFEdgeEvmTS
    (
        const CSChar* name,
              MGPtr&  mgPtr
    ) ;



    //   D e s t r u c t o r

protected:

   ~RFEdgeEvmTS( ) ;



   //   F r i e n d   F u n c t i o n s




   //   P u b l i c   F u n c t i o n s

public:

/*============================================================================*
   This function returns a float that is the average Error Vector Magnitude
   (Evm) across all symbols. This function takes an optional parameter to
   specify the site (used in multisite applications). The value returned by
   this function represents a percentage. That is, a returned value of 0.01
   indicates 1% error. A returned value of 0.10 indicates 10% error. A
   returned value of 1.00 indicates 100% error.
 *============================================================================*/

    CSFloat32 GetEvm
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function returns Error Vector Magnitude (Evm) on a symbol-by-symbol
   basis. It returns a pointer to an array of 148 floats (the size of the
   array will always be 148). Evm may not have been computed for all symbols.
   Symbols that have Evm values will be positive values in the array. Symbols
   that do not have Evm values will be negative values in the array (-1.0).
   It is up to the caller to traverse the array in a meaningful manner. The
   values returned by this function represents percentages. That is, an Evm
   value of 0.01 indicates 1% error. An Evm value of 0.10 indicates 10%
   error. An Evm value of 1.00 indicates 100% error. Again, Evm values that
   are negative indicate that Evm was not computed for that symbol.
 *============================================================================*/

    const CSFloat32* GetEvmBySymbol
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function indicates which symbol the user has selected to be the first
   symbol to compute Error Vector Magnitude (Evm) on. The default is symbol
   number 3. Symbols 0, 1, and 2 are called "tail bits" and the Edge
   standard specifies that Evm is not to be computed using these symbols. The
   user can override the default.
 *============================================================================*/

    CSUInt32 GetFirstSymbolNumber( ) const ;



/*============================================================================*
   This function indicates which ideal symbols file the user has selected.
   The ideal symbols file is a file that has the I and Q values of all 148
   symbols in an Edge burst. The ideal symbols file includes tail symbols,
   data symbols, and training sequence symbols. The default ideal symbols
   file is "EdgeTsc0Ideal.Txt".
 *============================================================================*/

    const CSChar* GetIdealSymbolsFilename( ) const ;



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
   pointer to a CSFloat32. Next, the users variable can be assigned the value
   returned by this function (technically this function returns a pointer to
   a CSFloat32). Finally, the user's variable can be used as if it were an
   array (using the "[ ]" notation) to access elements throughout the array.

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
   a pointer to a CSFloat32. Next, the users variable can be assigned the
   value returned by this function (technically this function returns a
   pointer to a CSFloat32). Finally, the user's variable can be used as if it
   were an array (using the "[ ]" notation) to access elements throughout the
   array.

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
   number 144. Symbols 145, 146, and 147 are called "tail bits" and the Edge
   standard specifies that Evm is not to be computed using these symbols. The
   user can override the default.
 *============================================================================*/

    CSUInt32 GetLastSymbolNumber( ) const ;



/*============================================================================*
   This function returns the number of symbols that are being returned by the
   GetISymbols() and GetQSymbols() functions. If I and Q symbols were not
   requested, then this function will return zero.
 *============================================================================*/

    CSUInt32 GetNumIQSymbols
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const ;



/*============================================================================*
   This function returns the number of waveform points that are being
   returned by the GetIWaveform() and GetQWaveform() functions. If I and Q
   waveforms were not requested, then this function will return zero.
 *============================================================================*/

    CSUInt32 GetNumIQWaveforms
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
   pointer to a CSFloat32. Next, the users variable can be assigned the value
   returned by this function (technically this function returns a pointer to
   a CSFloat32). Finally, the user's variable can be used as if it were an
   array (using the "[ ]" notation) to access elements throughout the array.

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
   a pointer to a CSFloat32. Next, the users variable can be assigned the
   value returned by this function (technically this function returns a
   pointer to a CSFloat32). Finally, the user's variable can be used as if it
   were an array (using the "[ ]" notation) to access elements throughout the
   array.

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
   return I and Q symbols. Note, returning I and Q waveforms requires a great
   deal of processing and slows the measurement down considerably. Unless you
   have a strong need for the waveform data it is strongly recommended to
   turn this flag off.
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
   This function returns the number of symbols that are being returned by the
   GetISymbols() and GetQSymbols() functions. If I and Q symbols were not
   requested, then this function will return zero.
 *============================================================================*/

    CSUInt32 GetSymbolCount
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
   This function returns which training sequence number the user has
   selected. The default is training sequence zero (0). An Edge message has a
   training sequence in the middle of it. There are eight valid training
   sequences (numbered 0 - 7). The user must specify which training sequence
   the received signal has. The measurement searches for the specified
   training sequence within the measured waveform. Once found, the location
   of the training sequence is used to find symbols.
 *============================================================================*/

    CSUInt32 GetTrainingSequenceNumber( ) const ;



/*============================================================================*
   This function returns the beginning index in the measured waveform to
   search for the training sequence at. The default is 16,078. An Edge
   message has a training sequence in the middle of it. This measurement
   searches for the training sequence. Once the training sequence has been
   found, the location of all the symbols is known.
 *============================================================================*/

    CSUInt32 GetTrainingSequenceSearchFrom( ) const ;



/*============================================================================*
   This function returns the ending index in the measured waveform to search
   for the training sequence at. The default is 16,278. An Edge message has a
   training sequence in the middle of it. This measurement searches for the
   training sequence. Once the training sequence has been found, the location
   of all the symbols is known.
 *============================================================================*/

    CSUInt32 GetTrainingSequenceSearchTo( ) const ;



/*============================================================================*
   This function returns the number of waveform points that are being
   returned by the GetIWaveform() and GetQWaveform() functions. If I and Q
   waveforms were not requested, then this function will return zero.
 *============================================================================*/

    CSUInt32 GetWaveformCount
    (
        CSUInt32 siteIndex = 0 // [in] Optional site number for multi-site.
    ) const ;



/*============================================================================*
   This function allows the user to specify the first symbol number to be
   included in the Error Vector Magnitude (Evm) calculations. An Edge message
   has 148 symbols (numbered 0 - 147). The default first symbol number is 3.
   The Edge standards specify that the first three symbols (0, 1, and 2) are
   not to be used in computing Evm. The user can override the default to any
   value between 0 and 147.
 *============================================================================*/

    void SetFirstSymbolNumber
    (
        CSUInt32 symbolNumber
    ) ;



/*============================================================================*
   The EDGE modulation standard has a rather involved symbol constellation. 
   Because of this, the EDGE EVM measurement requires the user to specify 
   which symbols are being received. This is done by specifying the name of a 
   file that contains the ideal symbol locations of the modulated signal 
   output by the DUT. This function allows the user to specify the filename 
   that contains the ideal symbol locations. The default ideal symbols file
   is "EdgeTsc0Ideal.Txt".
 *============================================================================*/

    void SetIdealSymbolsFilename
    (
        const CSChar* idealSymbolsFilename
    ) ;



/*============================================================================*
   This function allows the user to specify the last symbol number to be
   included in the Error Vector Magnitude (Evm) calculations. An Edge message
   has 148 symbols (numbered 0 - 147). The default last symbol number is 144.
   The Edge standards specify that the last three symbols (145, 146, and 147)
   are not to be used in computing Evm. The user can override the default to
   any value between 0 and 147.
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
   returning the I and Q waves, the measurement will take slightly less time
   to run. If this is set to true (DO return I and Q waves) the actual I and
   Q waves that were used to compute the one EVM value will be returned and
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
   This function allows the user to specify which training sequence number to
   search for within the measured waveform. Valid training sequence numbers
   are zero through seven. If a value is entered outside this range, the
   training sequence number will not be changed - the previous value will be
   retained. The default training sequence number is zero.

   An Edge message has a training sequence in the middle of it. There are
   eight valid training sequences (numbered 0 - 7). The user must specify
   which training sequence the received signal has. The measurement searches
   for the specified training sequence within the measured waveform. Once
   found, the location of the training sequence is used to find symbols.
 *============================================================================*/

    void SetTrainingSequenceNumber
    (
        CSUInt32 trainingSequenceNumber
    ) ;



/*============================================================================*
   This function allows the user to specify the beginning index in the
   measured waveform to start searching for the training sequence at. The
   default is 16,078. An Edge message has a training sequence in the middle
   of it. This measurement searches for the training sequence. Once the
   training sequence has been found, the location of all the symbols is
   known.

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
   waveform to start searching for the training sequence at. The default is
   16,278. An Edge message has a training sequence in the middle of it. This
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

    friend CSMeasurement* CreateClientRFEdgeEvmTS
    (
        const CSChar* keyword,      // [in] keyword used - some measurement might need this
        const CSChar* instanceName, // [in] name of the instance
              MGPtr&  mgPtr         // [in] parent MG
    ) ;



    //   I n s t a n c e   V a r i a b l e s

    RFEdgeEvmTSData* m_data ;

} ;



/*============================================================================*
   Create an RFEdgeEvmTS measurement.

   Example:
      RFEdgeEvmTSPtr myEdgeEvmTS = CreateRFEdgeEvmTS( "Edge Evm TS", myMG ) ;
      myEdgeEvmTS->AnyRFEdgeEvmTSFunction( ) ;
 *============================================================================*/

RFEdgeEvmTSPtr RFAPI_LINKSPEC CreateRFEdgeEvmTS
(
    const CSChar* name, // [in] name specified by user
          MGPtr&  mgPtr // [in] parent MG
);


#endif // RFEdgeEvmTS_h

