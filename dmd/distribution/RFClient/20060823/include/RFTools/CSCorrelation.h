
/*
**   C S C o r r e l a t i o n . h
*/


/*============================================================================*
 |                                                                            |
 |  Copyright (C) 2005, Credence Systems Corporation                          |
 |  7899 Lexington, Suite 104                                                 |
 |  Colorado Springs, CO 80920                                                |
 |                                                                            |
 |  All rights reserved. The source code contained in this file is a          |
 |  proprietary trade secret of Credence. No part of this program may be      |
 |  copied, transmitted, or duplicated by any means without prior written     |
 |  approval of Credence.                                                     |
 |                                                                            |
 *============================================================================*/


#ifndef CSCorrelation_h
#define CSCorrelation_h


#include "RFToolsLibrary.h" // Place before all other Credence header files!
#include "CSComplex.h"
#include "CSTypes.h"



/*
** The CSCorrelation class provides functions that perform correlation of one
** signal with another signal. Some functions work on floats (CSFloat32) while
** other functions work on doubles (CSFloat64). Because correlation produces
** multiple answers (correlation value, correlation index, and correlation
** phase), no results are given directly from the Correlate() function.
** Instead, after calling "Correlate()", the user can query for the answer that
** he wants with specific "Get" functions.
*/

class RFTOOLS_LINKSPEC CSCorrelation
{

    //   C o n s t r u c t o r s

public:

    /*
    ** There is nothing to provide to the constructor.
    */

    CSCorrelation( ) ;



    //   D e s t r u c t o r

public:

    ~CSCorrelation( ) ;



    //   P u b l i c   F u n c t i o n s

public:

    /*
    ** This function correlates a real (non-complex) signal with another real
    ** (non-complex) signal.
    **
    ** This function takes two arrays of floats as inputs. Each of these is
    ** thought of as a signal. The first array can be thought of as a
    ** relatively long signal. The second array can be thought of as a shorter
    ** signal. This function determines where in the first signal the second
    ** signal best fits (best correlates).
    **
    ** It is expected that the first signal being provided by the caller is the
    ** larger of the two signals. If this is not the case, the two signals will
    ** be swapped internally.
    */

    void Correlate
    (
        const CSFloat32* signal1,
              CSUInt32   signal1Size,
        const CSFloat32* signal2,
              CSUInt32   signal2Size
    ) ;



    /*
    ** This function correlates a real (non-complex) signal with another real
    ** (non-complex) signal.
    **
    ** This function takes two arrays of doubles as inputs. Each of these is
    ** thought of as a signal. The first array can be thought of as a
    ** relatively long signal. The second array can be thought of as a shorter
    ** signal. This function determines where in the first signal the second
    ** signal best fits (best correlates).
    **
    ** It is expected that the first signal being provided by the caller is the
    ** larger of the two signals. If this is not the case, the two signals will
    ** be swapped internally.
    */

    void Correlate
    (
        const CSFloat64* signal1,
              CSUInt32   signal1Size,
        const CSFloat64* signal2,
              CSUInt32   signal2Size
    ) ;



    /*
    ** This function correlates a complex (I and Q) signal with another complex
    ** (I and Q) signal.
    **
    ** This function takes four arrays of floats as inputs. These can be
    ** be thought of as two complex signals (I and Q). The first pair of arrays
    ** can be thought of as a relatively long complex signal. The second pair
    ** of arrays can be thought of as a shorter complex signal. This function
    ** determines where in the first signal the second signal best fits (best
    ** correlates).
    **
    ** It is expected that the first signal being provided by the caller is the
    ** larger of the two signals. If this is not the case, the two signals will
    ** be swapped internally.
    */

    void Correlate
    (
        const CSFloat32* signal1I,
        const CSFloat32* signal1Q,
              CSUInt32   signal1Size,
        const CSFloat32* signal2I,
        const CSFloat32* signal2Q,
              CSUInt32   signal2Size
    ) ;



    /*
    ** This function correlates a complex (I and Q) signal with another complex
    ** (I and Q) signal.
    **
    ** This function takes four arrays of doubles as inputs. These can be
    ** thought of as two complex signals (I and Q). The first pair of arrays
    ** can be thought of as a relatively long complex signal. The second pair
    ** of arrays can be thought of as a shorter complex signal. This function
    ** determines where in the first signal the second signal best fits (best
    ** correlates).
    **
    ** It is expected that the first signal being provided by the caller is the
    ** larger of the two signals. If this is not the case, the two signals will
    ** be swapped internally.
    */

    void Correlate
    (
        const CSFloat64* signal1I,
        const CSFloat64* signal1Q,
              CSUInt32   signal1Size,
        const CSFloat64* signal2I,
        const CSFloat64* signal2Q,
              CSUInt32   signal2Size
    ) ;



    /*
    ** This function correlates a complex (I and Q) signal with another complex
    ** (I and Q) signal.
    **
    ** This function takes two arrays of complex numbers as inputs. These can
    ** be thought of as two complex signals (I and Q). The first array can be
    ** thought of as a relatively long complex signal. The second array can be
    ** thought of as a shorter complex signal. This function determines where
    ** in the first signal the second signal best fits (best correlates).
    **
    ** It is expected that the first signal being provided by the caller is the
    ** larger of the two signals. If this is not the case, the two signals will
    ** be swapped internally.
    */

    void Correlate
    (
        const CSComplex32* signal1,
              CSUInt32     signal1Size,
        const CSComplex32* signal2,
              CSUInt32     signal2Size
    ) ;



    /*
    ** This function returns the best correlation value. These range between
    ** zero (0.0) for the worst possible correlation and one (1.0) for perfect
    ** correlation. Some version of "Correlate()" must have been called before
    ** calling this function. Otherwise, -1.0 will be returned as an error.
    */

    CSFloat64 GetCorrelation( ) const ;



    /*
    ** This function returns whether or not a (good) correlation was found.
    ** Some "correlate()" functions allow the caller to specify a minimum
    ** acceptable correlation. When specified, if a correlation is found that
    ** is equal to or greater than the minimum acceptable, this function will
    ** return true. Otherwise, this function will return false.
    */

    CSBoolean GetCorrelationFound( ) const ;



    /*
    ** This function returns the index location where the best correlation
    ** occurred. That is, at what index location within the first signal did
    ** the second signal best correlate. Some version of "Correlate()" must
    ** have been called before calling this function. Otherwise, -1 will be
    ** returned as an error.
    */

    CSInt32 GetCorrelationIndex( ) const ;



    /*
    ** This function returns the index location where the best correlation
    ** occurred. That is, at what index location within the first signal did
    ** the second signal best correlate. Some version of "Correlate()" must
    ** have been called before calling this function. Otherwise, -1 will be
    ** returned as an error.
    */

    CSInt32 GetCorrelationLocation( ) const ;



    /*
    ** This function returns the phase difference between the two signals where
    ** they correlate best. The phase is returned in radians. Some version of
    ** "Correlate()" must have been called before calling this function.
    ** Otherwise, -1.0 will be returned as an error.
    */

    CSFloat64 GetCorrelationPhase( ) const ;



    /*
    ** This function allows the user to see what the "correlate from index" is
    ** set to. The "correlate from index" determines where correlation begins.
    ** By default, the "correlate from index" is set to zero. This causes
    ** correlation to start at the beginning of the first (longer) signal. If
    ** the "correlate from index" is set to a different value, correlation will
    ** start at that index of the first (longer) signal.
    **
    ** Setting the "correlate from" index will increase execution speed
    ** (decrease execution time). It does this by limiting where in the first
    ** signal correlation is performed. However, if the best correlation occurs
    ** before the "correlate from" index, that correlation value will not be
    ** computed or found.
    */

    CSUInt32 GetCorrelateFromIndex( ) const ;



    /*
    ** This function allows the user to see what the "correlate to index" is
    ** set to. The "correlate to index" determines where correlation ends. By
    ** default, the "correlate to index" is set to a very large number. This
    ** causes correlation to stop at the end of the first (longer) signal. If
    ** the "correlate to index" is set to a different value, correlation will
    ** stop at that index of the first (longer) signal.
    **
    ** Setting the "correlate to" index will increase execution speed (decrease
    ** execution time). It does this by limiting where in the first signal
    ** correlation is performed. However, if the best correlation occurs
    ** after the "correlate to" index, that correlation value will not be
    ** computed or found.
    */

    CSUInt32 GetCorrelateToIndex( ) const ;



    /*
    ** This function allows the user to see what the "minimum acceptable
    ** correlation" is set to. The "minimum acceptable correlation" can be used
    ** to stop correlation when a "good enough" correlation is found. By
    ** default, the "minimum acceptable correlation" is set to 1.1, which is
    ** mathematically impossible. Correlation continues until either a) a
    ** correlation value equal to or greater than the "minimum acceptable" is
    ** found or b) all correlation combinations have been exhausted. Since the
    ** highest correlation value possible is 1.0, a "minimum acceptable
    ** correlation" of 1.1 will never be reached and correlation will always
    ** stop when the two signals have been completely correlated with each
    ** other. If the user sets the "minimum acceptable correlation" to a more
    ** reasonable value (0.9 for example), then correlation will stop when a
    ** correlation of 0.9 or higher is found. Technically, when a "good enough"
    ** correlation is found, the correlation algorithm will search for a local
    ** maximum before stopping.
    **
    ** Setting the minimum acceptable correlation to a reasonable value may
    ** cause correlation to run faster (finish sooner). It will find a local
    ** maximum that is equal to or greater than the specified "good enough"
    ** correlation value - if one exists. If found, it will stop correlating
    ** early and return. However, it may miss an even higher maximum somewhere
    ** else in the first signal.
    */

    CSFloat64 GetMinimumAcceptableCorrelation( ) const ;



    /*
    ** This function allows the user to see what the signal 1 "stride" is set
    ** to. Signal 1 is the longer of the two signals being correlated. By
    ** default the signal 1 stride is one. The signal 1 stride causes the
    ** second, shorter signal to be correlated with the first, longer signal at
    ** every nth location of the first signal. If the signal 1 stride is set to
    ** two, then the second signal will be correlated with the first signal at
    ** every other location of the first signal. If the signal 1 stride is set
    ** to three, then the second signal will be correlated with the first
    ** signal at every third location of the first signal. And so on. You get
    ** the idea.
    **
    ** Setting the signal 1 stride to a higher value will cause correlation to
    ** run faster. However, it may miss the index in the first signal that has
    ** the absolute best correlation.
    */

    CSUInt32 GetSignal1Stride( ) const ;



    /*
    ** This function allows the user to see what the signal 2 "stride" is set
    ** to. Signal 2 is the shorter of the two signals being correlated. By
    ** default the signal 2 stride is one. The signal 2 stride causes every nth
    ** element of the second, shorter signal to be correlated with every nth
    ** element of the first, longer signal. If the signal 2 stride is set to
    ** two, then every other element of the second signal will be correlated
    ** with every other element of the the first signal. If the signal 2 stride
    ** is set to three, then every third element of the second signal will be
    ** correlated with every third element of the first signal. And so on. You
    ** get the idea.
    **
    ** Setting the signal 2 stride to a higher value will cause correlation to
    ** run faster. However, it may yield a less accurate correlation value.
    */

    CSUInt32 GetSignal2Stride( ) const ;



    /*
    ** This function allows the user to set the "correlate from index". The
    ** "correlate from index" determines where correlation begins. By default,
    ** the "correlate from index" is set to zero. This causes correlation to
    ** start at the beginning of the first (longer) signal. If the "correlate
    ** from index" is set to a different value, correlation will start at that
    ** index of the first (longer) signal.
    **
    ** Setting the "correlate from" index will increase execution speed
    ** (decrease execution time). It does this by limiting where in the first
    ** signal correlation is performed. However, if the best correlation occurs
    ** before the "correlate from" index, that correlation value will not be
    ** computed or found.
    */

    void SetCorrelateFromIndex
    (
        CSUInt32 correlateFromIndex
    ) ;



    /*
    ** This function allows the user to set the "correlate to index". The
    ** "correlate to index" determines where correlation ends. By default, the
    ** "correlate to index" is set to a very large number. This causes
    ** correlation to stop at the end of the first (longer) signal. If the
    ** "correlate to index" is set to a different value, correlation will
    ** stop at that index of the first (longer) signal.
    **
    ** Setting the "correlate to" index will increase execution speed (decrease
    ** execution time). It does this by limiting where in the first signal
    ** correlation is performed. However, if the best correlation occurs
    ** after the "correlate to" index, that correlation value will not be
    ** computed or found.
    */

    void SetCorrelateToIndex
    (
        CSUInt32 correlateToIndex
    ) ;



    /*
    ** This function allows the user to set the "minimum acceptable
    ** correlation". The "minimum acceptable correlation" can be used to stop
    ** correlation when a "good enough" correlation is found. By default, the
    ** "minimum acceptable correlation" is set to 1.1, which is mathematically
    ** impossible. Correlation continues until either a) a correlation value
    ** equal to or greater than the "minimum acceptable" is found or b) all
    ** correlation combinations have been exhausted. Since the highest possible
    ** correlation value is 1.0, a "minimum acceptable correlation" of 1.1 will
    ** never be reached and correlation will always continue until the two
    ** signals have been completely correlated with each other. If the user
    ** sets the "minimum acceptable correlation" to a more reasonable value
    ** (0.9 for example), then correlation will stop when a correlation of 0.9
    ** or higher is found. Technically, when a "good enough" correlation is
    ** found, the correlation algorithm will continue to search for a local
    ** maximum before stopping.
    **
    ** Setting the minimum acceptable correlation to a reasonable value may
    ** cause correlation to run faster (finish sooner). It will find a local
    ** maximum that is equal to or greater than the specified "good enough"
    ** correlation value - if one exists. If found, it will stop correlating
    ** early and return. However, it may miss an even higher maximum somewhere
    ** else in the first signal.
    */

    void SetMinimumAcceptableCorrelation
    (
        CSFloat64 minimumAcceptableCorrelation
    ) ;



    /*
    ** This function allows the user to set the "stride" for signal 1. Signal 1
    ** is the longer of the two signals being correlated. By default the signal
    ** 1 stride is one. The signal 1 stride causes the second, shorter signal
    ** to be correlated with the first, longer signal at every nth location of
    ** the first signal. If the signal 1 stride is set to two, then the second
    ** signal will be correlated with the first signal at every other location
    ** of the first signal. If the signal 1 stride is set to three, then the
    ** second signal will be correlated with the first signal at every third
    ** location of the first signal. And so on. You get the idea.
    **
    ** Setting the signal 1 stride to a higher value will cause correlation to
    ** run faster. However, it may miss the index in the first signal that has
    ** the absolute best correlation.
    */

    void SetSignal1Stride
    (
        CSUInt32 stride
    ) ;



    /*
    ** This function allows the user to set the "stride" for signal 2. Signal 2
    ** is the shorter of the two signals being correlated. By default the
    ** signal 2 stride is one. The signal 2 stride causes every nth element of
    ** the second, shorter signal to be correlated with every nth element of
    ** the first, longer signal. If the signal 2 stride is set to two, then
    ** every other element of the second signal will be correlated with every
    ** other element of the the first signal. If the signal 2 stride is set to
    ** three, then every third element of the second signal will be correlated
    ** with every third element of the first signal. And so on. You get the
    ** idea.
    **
    ** Setting the signal 2 stride to a higher value will cause correlation to
    ** run faster. However, it may yield a less accurate correlation value.
    */

    void SetSignal2Stride
    (
        CSUInt32 stride
    ) ;



    //   I n s t a n c e   V a r i a b l e s

private:

    CSFloat64 m_correlation              ;
    CSBoolean m_correlationFound         ;
    CSInt32   m_correlationIndex         ;
    CSFloat64 m_correlationPhase         ;
    CSUInt32  m_fromIndex                ;
    CSFloat64 m_minAcceptableCorrelation ;
    CSUInt32  m_signal1Stride            ;
    CSUInt32  m_signal2Stride            ;
    CSUInt32  m_toIndex                  ;

} ; // end class CSCorrelation


#endif // CSCorrelation_h

