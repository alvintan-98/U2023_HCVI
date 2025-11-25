/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::pulseAmplitude( __int32 comp, double lead, double trail, double ref, __int32 nAverage,
 *		double* centerlevel, double* referencelevel )
 *
 * RETURN VALUE
 *   centerlevel  -- Pointer to the location where the pulse
 *                 center level is stored.
 *   referencelevel  -- Pointer to the location where the reference level
 *                 is stored.
 *
 * ARGUMENTS
 *   comp       -- Which component of the waveform to access (e.g. REAL,
 *                 PHASE, etc.).
 *   lead       -- The number of seconds into the waveform of the approximate
 *                 leading pulse edge.
 *   trail      -- The number of seconds into the waveform of the approximate
 *                 trailing pulse edge.
 *   ref        -- The waveform time around which to calculate the reference
 *                 level.
 *   n_av       -- The number of waveform samples to average to
 *                 estimate the reference and pulse center level.
 *
 * DESCRIPTION
 *   The center point between 'lead' and 'trail' is computed.  'N_av' samples
 *   are averaged around this point to determine the ctr_level value.
 *   The same averaging procedure is used around the given reference
 *   time to determine the reference level.
 *
 *   In order to obtain accurate estimates, it is necessary to have the
 *   samples around the reference time and the pulse center location to be
 *   relatively flat, consistent with the assumption of a rectangular pulse.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 */
void CJNIWaveform::pulseAmplitude( __int32 comp, double lead, double trail, double ref, __int32 nAverage,
		double* centerlevel, double* referencelevel )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
    ERRORTYPE error = pls_amp( m_pDSPWaveform, comp, lead, trail, ref, nAverage, centerlevel, referencelevel );
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * double CJNIWaveform::pulseAverage( __int32 comp, __int32 lead, __int32 center, __int32 trail,
 *		__int32 nAverage, __int32 eoaa )
 *
 *  RETURN VALUE
 *    The level of the average pulse
 *
 *  ARGUMENTS
 *    comp    -- the waveform component to use (e.g. PHASE)
 *    lead    -- the index of the approximate 50% leading pulse edge
 *               or -1 if at edge of waveform
 *    center  -- the index of the approximate pulse center
 *    trail   -- the index of the approximate 50% trailing pulse edge
 *                or -1 if at edge of waveform
 *    n_av    -- the number of waveform samples to average to estimate the
 *               pulse level
 *    eoaa    -- the type of end of array algorithm to use
 *
 *  DESCRIPTION
 *    This is a support routine for 'pls_amp' and 'pls_pamp'.  A specified
 *    number of samples are averaged around the center to obtain an estimate
 *    of the pulse level.
 *
 *    In order to obtain accurate estimates, it is necessary to have the
 *    samples around the center of the pulse top and bottom locations
 *    to be as flat as possible, consistent with the assumption
 *    of rectangular pulse.
 */
double CJNIWaveform::pulseAverage( __int32 comp, __int32 lead, __int32 center, __int32 trail,
	__int32 nAverage, __int32 eoaa )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

	double level = 0.f;

    SetWaveformData();
    ERRORTYPE error = pls_ave( m_pDSPWaveform, comp, lead, center, trail, nAverage, eoaa, &level );
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return level;
}


/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseCalc( __int32 comp, __int32 first, __int32 last, double top, double bottom,
 *		__int32 n, double* tlevel, double* params )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to use (e.g. PHASE).
 *   beg     -- Number of seconds into 'wave' to begin.
 *   end     -- Number of seconds into 'wave' to end.
 *   top     -- Value to be considered as the "high" state.
 *   bottom  -- Value to be considered as the "low" state.
 *   n       -- Number of samples that must be above or below crossing
 *              level for that cross to be valid.
 *   tlevel  -- Pointer to a 3-element array containing fractional
 *              levels for proximal, mesial, and distal points.
 *   params  -- Address of an array of 11-element arrays in which
 *              to store parameters.
 *
 * DESCRIPTION
 *   The pulse amplitude is determined as the difference between the
 *   two values top and bottom.
 *
 *   The fractional levels to use for the proximal, mesial, and distal
 *   time are passed in as the three elements in the array tlevel.
 *   If they do not make sense (0.0 < tlevel[1] < tlevel[2] < tlevel[3]
 *   < 1.0 is not true), or tlevel = NULL then the defaults are used:
 *
 *           proximal:    .1    (10%)
 *           mesial:      .5    (50%)
 *           distal:      .9    (90%)
 *
 *   The proximal, mesial, and distal time and the risetime and falltime
 *   are determined by the functions pls_rtime and pls_ftime.
 *   Risetime and falltime are the differences between the proximal and
 *   distal time on the rising and falling edges of the pulse, respectively.
 *   The period is the time between the mesial points on successive rising
 *   or falling transitions.  The duty factor is the ratio of the time when
 *   the amplitude is greater than the mesial point to the period.
 *
 *   The parameters are returned in an array specified by params:
 *
 *       params[0]   =   pulse amplitude
 *       params[1]   =   risetime
 *       params[2]   =   rising proximal time
 *       params[3]   =   rising mesial time
 *       params[4]   =   rising distal time
 *       params[5]   =   falltime
 *       params[6]   =   falling distal time
 *       params[7]   =   falling mesial time
 *       params[8]   =   falling proximal time
 *       params[9]   =   duty factor (fractional) or -1
 *       params[10]  =   period or pulse width in seconds
 *
 *   params[1] - params[4] and params[5] - params[8] are treated
 *   as units in pls_rtime and pls_ftime, respectively.
 *
 *   If only two transitions are found in the pulse, the duty factor
 *   (params[9]) is set to -1 and the period (params[10]) is set to the
 *   width of the pulse (abs(params[7]-params[3])).
 *
 *   The parameters of the specified pulse are stored in the array
 *   specified by the user.
 *
 *   If the values in the first three elements of tlevel are inconsistent,
 *   the first three elements are overwritten with the default values.
 *
 *   The 'search direction' is the direction from first to last, which is
 *   assumed to be DIR_RIGHT (i.e. from left to right). In searching for pulse
 *   information, two distinct states can occur. These states are determined
 *   after the calls to pls1_rtime and pls1_ftime in order to compute the
 *   proper period and duty factor. These states are shown by the following
 *   diagram:
 *
 *           1.              2.
 *       ____      _    _     ____
 *     _/    \____/      \___/    \_
 *      r    f    c      f   r    c
 *
 *     where:
 *         r -- Is the rising mesial point found by pls1_rtime.
 *         f -- Is the falling mesial point found by pls1_ftime.
 *         c -- Is the third crossing found by cross.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 */
void	CJNIWaveform::pulseCalc( __int32 comp, double beg, double end, double top, double bottom,
								__int32 n, double* tlevel, double* params )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_calc( m_pDSPWaveform, comp, beg, end, top, bottom, n, tlevel, params );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseDutyFactor( __int32 comp, double beg, double end, __int32 numSamples )
 *
 * RETURN VALUE
 *   The Duty factor of the waveform.
 *
 * ARGUMENTS
 *   comp        -- The waveform component to use.
 *   beg         -- The number of seconds into the waveform to begin.
 *   end         -- The number of seconds into the waveform to end.
 *   num_samples -- The number of waveform samples that must remain all
 *                  above or below the level determined by the average of
 *                  the minimum and maximum data values in order for a
 *                  "cross point" to be valid.
 *
 * DESCRIPTION
 *   Pls_dutyf() first checks the input parameters for validity.  Then
 *   the minimum and maximum data values between 'beg' and 'end' are
 *   determined.  These two values are then averaged.  Finally,
 *   'pls1_dutyf' is called to calculate the duty factor of the input
 *   waveform using the above information. If the duty factor cannot be
 *   computed, dutyf is set to -1.
 *
 *   The direction of search is DIR_RIGHT.
 */
double	CJNIWaveform::pulseDutyFactor( __int32 comp, double beg, double end, __int32 numSamples )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	double retVal = 0.f;
	
	SetWaveformData();
	ERRORTYPE error = pls_dutyf( m_pDSPWaveform, comp, beg, end, numSamples, &retVal );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return retVal;
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseEdge( __int32 comp, double beg, double end, __int32 n, double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to use (e.g. PHASE).
 *   beg     -- The number of seconds into 'wave' to begin.
 *   end     -- The number of seconds into 'wave' to end.
 *   n       -- The number of consecutive pulse samples that must stay
 *              crossed beyond the 50% level, in order to consider
 *              a suspected 50% point as valid. Helps in noisy
 *              situations.
 *	 outArray -- a pointer to a 3-element array to output the following data:
 *		lead    - the 50% time on the leading edge.
 *		trail   - the 50% time on the trailing edge.
 *		lead2   - the 50% time on the second leading edge.
 *
 * DESCRIPTION
 *   This function checks the inputs for inconsistency, and then calls
 *   pls1_edg to find the leading and trailing edges of a pulse.  It
 *   first finds the minimum and maximum values of the interval and
 *   takes the 50% transition level as the average of these two values.
 *   The 50% times on the leading and trailing edges of a pulse are then
 *   found by successive calls to _lvlfnd(). The following table shows
 *   the relationship between the edges found to the location that they
 *   are stored.
 *
 *   The direction of search is DIR_RIGHT (i.e. from left to right). The
 *   following table shows the relationship between the edges found to
 *   the location that they are stored:
 *
 *   Edge Found         Time stored
 *   ------------------------------
 *   1st                lead
 *   2nd                trail
 *   3rd                lead2
 *
 *   Searching terminates when all non-NULL variables have been loaded with
 *   a transition location.  If a transition has been found that corresponds
 *   to a NULL variable, the transition is ignored.
 *
 *  effects :
 *   The 50% time of the leading edge if found, or by -1 if not found.
 *
 *   The 50% time of the trailing edge if found, or by -1 if not found.
 *
 *   The 50% time of the second leading edge if found, or by -1 if not found.
 *
 *   If lead, trail or lead2 are NULL, then nothing is written to them.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 */
void	CJNIWaveform::pulseEdge( __int32 comp, double beg, double end, __int32 n, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_edge( m_pDSPWaveform, comp, beg, end, n, &(outArray[0]), &(outArray[1]), &(outArray[2]));
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseFallTime( __int32 comp, double beg, double end, double top, double bottom,
 *									__int32 n, double* tlevel, double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- Waveform component to measure.
 *   beg     -- The number of seconds into the waveform to begin.
 *   end     -- The number of seconds into the waveform to end.
 *   top     -- Level of high state.
 *   bottom  -- Level of low state.
 *   n       -- Number of elements beyond a crossing that must
 *              remain crossed for the crossing to be valid.
 *   tlevel  -- Pointer to a 3-element array containing fractional levels
 *              for proximal, mesial, and distal points.  If NULL is input
 *              then default values are used.
 *   outArray     -- Address of an array of 4-elements in which to return
 *              the falltime and falling proximal, mesial, and distal times.
 *
 * DESCRIPTION
 *   This function calls the generic function 'f_or_rtime()' (with a pointer
 *   to the function 'pls1_ftime' as a parameter) to do the actual
 *   calculations.  'f_or_rtime()' is generic in that it can also be
 *   passed a pointer to the function 'pls1_rtime' and it will then perform
 *   risetime calculations.  'pls1_ftime' subsequently calls the SPD
 *   function 'cross' four times to determine the following parameters
 *   for the pulse in wave:
 *
 *     outArray[0]  = falltime
 *     outArray[3]  = falling proximal time
 *     outArray[2]  = falling mesial time
 *     outArray[1]  = falling distal time
 *
 *   The first three elements pointed to by tlevel should contain the
 *   fractional levels for calculating the proximal, mesial, and distal
 *   points, respectively.  If the contents of those three elements do
 *   not make sense, default levels are used:
 *
 *     proximal  - .10  (10%)
 *     mesial    - .50  (50%)
 *     distal    - .90  (90%)
 *
 *   The level for the points is determined by adding the appropriate
 *   fraction times top - bottom to bottom.
 *
 *   The direction of search is DIR_RIGHT (i.e. from left to right), meaning
 *   that the first transition on the left is used.  Next, pls1_ftime()
 *   calls cross to find the first distal point.  From there it searches
 *   for the next proximal point, and once that is found, searches DIR_LEFT
 *   from the proximal point to find the appropriate distal point.  (This
 *   may or may not be the same point as was found on the first search.)
 *   From this point, searching to the DIR_RIGHT, pls1_ftime() calls cross to
 *   find the mesial point.  The falltime is calculated as the proximal
 *   point minus the distal point, and the information found is stored
 *   in the appropriate array elements.
 *
 *   The waveform must be valid.  'beg' must be less than 'end' and
 *   both times must be within the waveform.  The data returned may not
 *   be meaningful if the waveform interval specified does not represent
 *   pulses that have exactly two discernible states or if top and bottom
 *   are not correctly specified.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 *
 *  effects:
 *   The 4 elements of 'arr' are set to appropriate values as indicated
 *   above.  Three elements of 'tlevel' may be set to default values, if
 *   the contents of 'tlevel' are not valid.
 */
void	CJNIWaveform::pulseFallTime( __int32 comp, double beg, double end, double top, double bottom,
									__int32 n, double* tlevel, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_ftime( m_pDSPWaveform, comp, beg, end, top, bottom, n, tlevel, outArray );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	double CJNIWaveform::pulseFrequency( __int32 comp, double beg, double end, __int32 numSamples )
 *
 * RETURN VALUE
 *   The frequency of the waveform.
 *
 * ARGUMENTS
 *   comp        -- Waveform component to access.
 *   beg         -- The number of seconds into the waveform to begin.
 *   end         -- The number of seconds into the waveform to end.
 *   numSamples -- The number of waveform samples that must remain all above
 *                  or below the level determined by the average of the
 *                  minimum and maximum data values in order for a crossing
 *                  to be considered valid.
 *
 * DESCRIPTION
 *   This function first checks the input parameters for validity. Then,
 *   the maximum and minimum data values between 'beg' and 'end' are
 *   determined.  These two values are then averaged.  Finally,
 *   '_pls1_freq' is called to calculate the frequency of the input waveform
 *   using the above information.
 *
 *   'freq' is set to 1/period of the input waveform or -1 if the frequency
 *   could not be determined.
 *
 *   The direction of search is DIR_RIGHT (i.e. from left to right).
 */
double	CJNIWaveform::pulseFrequency( __int32 comp, double beg, double end, __int32 numSamples )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	double retVal = 0.f;
	
	SetWaveformData();
	ERRORTYPE error = pls_freq( m_pDSPWaveform, comp, beg, end, numSamples, &retVal );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return retVal;
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseHistogram( __int32 comp, double beg, double end, __int32 hist, __int32 nBins,
 *									 double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to use.
 *   beg     -- The number of seconds into the waveform to begin at.
 *   end     -- The number of seconds into the waveform to end at.
 *   hist    -- Flag for type of high/low point evaluation to use
 *              (DSP_MODE or DSP_MEAN).
 *   n_bins  -- Number of bins to use in the histogram.
 *	 outArray -- a pointer to a 2 element array which stores the returned values:
 *		top     - high level.
 *		bottom  - low level.
 *
 * DESCRIPTION
 *   This function checks the input parameters for validity and then calls
 *   pls1_hist.  pls1_hist makes a histogram of the points in the pulse
 *   and determines the high and low levels from it.
 *
 *   First, the minimum and maximum levels in the interval specified are
 *   found.  The difference is divided by (n_bins - 1) to get the range of
 *   amplitudes per element in the histogram.
 *
 *   The minimum value in the interval is subtracted from each point.  Then,
 *   the value at each point is divided by the range per histogram element,
 *   incremented by 1/2 (i.e. rounded off), and the corresponding element
 *   in the histogram array is incremented.
 *
 *   The histogram array should have two nodes, one representing the high
 *   state and one representing the low state.  The high and low states
 *   can be determined one of two ways:
 *
 *     If hist is DSP_MODE, the high and low levels are the values represented
 *     by the peaks of the nodes of the binodal histogram.
 *
 *     If hist is DSP_MEAN, the high and low points are the values represented
 *     by the means of the nodes of the binodal histogram.
 *
 *     If hist is neither DSP_MEAN nor DSP_MODE, DSP_MODE is assumed.
 *
 *  effects:
 *   The top and bottom levels are stored in the addresses top and bottom
 *   that are specified by the user.
 */
void	CJNIWaveform::pulseHistogram( __int32 comp, double beg, double end, __int32 hist, __int32 nBins,
									 double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_hist( m_pDSPWaveform, comp, beg, end, hist, nBins, &(outArray[0]), &(outArray[1]));
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseMeasure( __int32 comp, double beg, double end, __int32 hist, __int32 n,
 *								   double* tlevel, double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to use.
 *   beg     -- The number of seconds into the waveform to begin at.
 *   end     -- The number of seconds into the waveform to end at.
 *   hist    -- Flag for type of high/low point evaluation to use
 *              (DSP_MODE or DSP_MEAN).
 *   n       -- Number of elements that must stay crossed for a crossing
 *              to be valid.  Used in pls1_calc.
 *   tlevel  -- Pointer to a 3-element array containing the fractional
 *              levels for the proximal, mesial, and distal points.
 *              if NULL then the default values are used.
 *   outArray  -- Address of an array of 11-element arrays in which to
 *              return the parameters.
 *
 * DESCRIPTION
 *   This function calls pls1_hist to make a histogram of the levels in the
 *   pulse and determine the high and low points from it:
 *
 *     If hist is DSP_MODE, the high and low points are the two peaks of the
 *     histogram.
 *
 *     If hist is DSP_MEAN, the high and low points are the local means of
 *     the two peaks in the histogram.
 *
 *     If hist is neither DSP_MEAN nor DSP_MODE, DSP_MODE is assumed.
 *
 *   The high and low points and the segment of the waveform of interest
 *   is sent to pls1_calc.  pls1_calc returns the parameters describing the
 *   waveform:
 *
 *     params[0]   =   pulse amplitude
 *     params[1]   =   risetime
 *     params[2]   =   rising proximal time
 *     params[3]   =   rising mesial time
 *     params[4]   =   rising distal time
 *     params[5]   =   falltime
 *     params[6]   =   falling distal time
 *     params[7]   =   falling mesial time
 *     params[8]   =   falling proximal time
 *     params[9]   =  duty factor (fractional) or -1
 *     params[10]  =   period or pulse width in seconds
 *
 *   The fractional levels for the proximal, mesial, and distal times
 *   can be passed in through the first three elements of tlevel.  If
 *   the contents of those three locations do not make sense as proximal,
 *   mesial, and distal levels, then this function uses default levels:
 *
 *     proximal    - .10  (10%)
 *     mesial      - .50  (50%)
 *     distal      - .90  (90%)
 *
 *   The parameters for the rising edge are defined as the ones first
 *   encountered in the direction of search, which is DIR_RIGHT (i.e. left
 *   to right).  Similarly, the parameters for the rising edge are the
 *   ones first encountered in the opposite direction.
 *
 *   GIGO: The data returned may not be meaningful if the data supplied
 *   does not represent a waveform with two discernible states or if n.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 *
 *   If only two transitions are found in the pulse, the duty factor
 *   (params[9]) is set to -1 and the period (params[10]) is set to the
 *   width of the pulse (abs(params[7]-params[3])).
 *
 *  effects:
 *   The parameters of the specified pulse are stored in the array
 *   specified by the user.
 *
 *   If the values in tlevel are inconsistent, this array is ignored and
 *   a set of default values are used.
 */
void	CJNIWaveform::pulseMeasure( __int32 comp, double beg, double end, __int32 hist, __int32 n,
								   double* tlevel, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_meas( m_pDSPWaveform, comp, beg, end, hist, n, tlevel, outArray );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseNegativePeak( __int32 comp, double beg, double end, double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to measure.
 *   beg     -- The number of seconds in 'wave' to begin at.
 *   end     -- The number of seconds in 'wave' to end at.
 *	 outArray -- the 2 element array which stores the output values:
 *		pkloc   - the time of the peak.
 *		pkval   - the measured peak value.
 *
 * DESCRIPTION
 *   This function finds the maximum negative peak value in the waveform
 *   between the times 'beg' and 'end'.  A peak is defined as a
 *   point in which all adjacent points have value greater than the peak.
 *
 *   This routine operates by checking the input arguments for validity.
 *   Next locmin is called to determine the neighborhood of the maximum
 *   negative peak.  Once the neighborhood is found then minpeak is called
 *   to iteratively compute the actual peak value and location.
 *
 *  effects:
 *   Stores the peak time and peak value in the addresses specified by
 *   pkloc and pkval.  If no peak was found then pkloc is set to -1 and
 *   pkval is set to 0.
 */
void	CJNIWaveform::pulseNegativePeak( __int32 comp, double beg, double end, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_negpk( m_pDSPWaveform, comp, beg, end, &(outArray[0]), &(outArray[1]));
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulsePeakFind( __int32 comp, double beg, double end, double relAmp, double fract,
 *									double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to use.
 *   beg     -- The time in the input waveform to begin the search for the peak.
 *   end     -- The time in the input waveform to end the search for the peak.
 *   rel_amp -- Minimum peak amplitude relative to the first element
 *              in search to qualify a peak.
 *   fract   -- Fraction of rel_amp that has to be reached by the falling
 *              edge of a pulse for that pulse to be considered complete.
 *   outArray -- pointer to a 2-element array to store the following:
 *		pk_loc  - the time of the first peak in wave.
 *		pk_amp  - the amplitude of the first peak in wave.
 *
 * DESCRIPTION
 *   This function locates the peak of the first positive-going or negative-
 *   going pulse and calculates its amplitude.
 *
 *   The direction of search in which to search the waveform for a peak is
 *   DIR_RIGHT (i.e. from left to right).  Since the direction of search is DIR_RIGHT,
 *   then the value of the first element of the interval specified by 'beg'
 *   is used as a reference level.  Call this reference level ref.
 *
 *   This function also calls lvlfnd to find two consecutive elements greater
 *   than ref + rel_amp.  Then it calls lvlfnd to find two consecutive elements
 *   less than ref + fract * rel_amp.  If the first call returns an index
 *   and the second does not, a WARNing error is issued and the index of the
 *   last element of the interval is used as the second index.  If neither
 *   call returns an index, then this function returns a FATAL error.  The two
 *   indexes returned specify an interval in which to search for a peak.
 *   (If a negative rel_amp is specified, the elements in the peak are
 *   less than ref + rel_amp.)
 *
 *   This function also searches in this interval for the highest point that
 *   has at least two elements before it that are progressively rising
 *   and two points after it that are progressively falling.  (If a negative
 *   rel_amp is specified, the points before the peak are falling and the
 *   points after it are rising.)
 *
 *   Once a local maximum is determined, a parabola is calculated to pass
 *   through this maximum and two points to either side of it.  The
 *   maximum of this parabola is taken as the true maximum value, and
 *   is stored in the address specified by pk_amp.  The time at which it
 *   occurs is stored in the address specified by pk_loc.  (If a negative
 *   rel_amp is specified, a minimum is found by this method.)
 *
 *   If a valid peak is not found within the interval, the value returned
 *   in pk_loc is -1 and the value in pk_amp is ref.
 *
 *   Using n as the index of the local maximum and x as the fractional
 *   index of the peak of the parabola, the math for the parabola is as
 *   follows:
 *   pk_ind   = n
 *                             2
 *   prev_val = f(n-1) = a(n-1)  + b(n-1) + c
 *
 *                         2
 *                     = an  - 2an + a + bn - b + c
 *
 *                         2
 *   pk_val   = f(n)   = an      +       bn   +   c
 *
 *                             2
 *   next_val = f(n+1) = a(n+1)  + b(n+1) + c
 *
 *                         2
 *                     = an  + 2an + a + bn + b + c
 *
 *   Solve for a:
 *
 *       f(n-1) + f(n+1) - 2 * f(n)   prev_val + next_val
 *   a = -------------------------- = ------------------- - pk_val
 *                   2                         2
 *
 *   Solve for b:
 *
 *       f(n+1) - f(n-1) - 4 * a * n   next_val - prev_val - 4 * a * pk_ind
 *   b = --------------------------- = ------------------------------------
 *                       2                                2
 *
 *   Solve for c:
 *
 *                2
 *   c = f(n) - an  - bn        =        pk_val - pk_ind * (a * pk_ind + b)
 *
 *   Since the slope at the peak is zero, the first derivative of the
 *   parabola is zero:
 *
 *                              -b
 *   2ax + b = 0, therefore x = --
 *                              2a
 *
 *                                              2    2              2
 *                              2              b    b              b
 *   The value at the peak is ax  + bx + c  =  -- - -- + c  =  c - --
 *                                             4a   2a             4a
 *
 *   x is stored in the address specified by pk_loc and f(x) is stored
 *   in the location specified by pk_amp.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 *
 *  effects:
 *   The amplitude and time of the first peak greater than rel_amp in the
 *   interval specified are stored in the addresses specified by pk_amp and
 *   pk_loc, respectively.
 */
void	CJNIWaveform::pulsePeakFind( __int32 comp, double beg, double end, double relAmp, double fract,
									double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_pkfind( m_pDSPWaveform, comp, beg, end, relAmp, fract, &(outArray[0]), &(outArray[1]));
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	double CJNIWaveform::pulsePeriod( __int32 comp, double beg, double end, __int32 numSamples )
 *
 * RETURN VALUE
 *   the period of the waveform, in seconds.
 *
 * ARGUMENTS
 *   comp        -- Waveform component to access.
 *   beg         -- The number of seconds into the input waveform to begin at.
 *   end         -- The number of seconds into the input waveform to end at.
 *   num_samples -- The number of waveform samples that must remain all above
 *                  or below the level determined by the average of the
 *                  minimum and maximum data values in order for a crossing
 *                  to be considered valid.
 *
 * DESCRIPTION
 *   This function first checks the input parameters for validity. Then,
 *   the maximum and minimum data values between 'beg' and 'end' are
 *   determined.  These two values are then averaged.  Finally, 'pls1_period'
 *   is called to calculate the period of the input waveform using the above
 *   information.
 *
 *   The direction of search is DIR_RIGHT (i.e. from left to right).
 *
 *  effects:
 *   'period' is set to the period of the input waveform, in seconds, or -1
 *   if the period could not be determined.
 */
double	CJNIWaveform::pulsePeriod( __int32 comp, double beg, double end, __int32 numSamples )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	double retVal = 0.f;
	
	SetWaveformData();
	ERRORTYPE error = pls_period( m_pDSPWaveform, comp, beg, end, numSamples, &retVal );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return retVal;
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulsePositivePeak( __int32 comp, double beg, double end, double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to measure.
 *   beg     -- The time in the input waveform where region of interest begins at.
 *   end     -- The time in the input waveform where region of interest ends at.
 *	 outArray -- pointer to a 2-element array to store the following:
 *		pkloc   - the time of the peak.
 *		pkval   - the measured peak value.
 *
 * DESCRIPTION
 *   This function finds the maximum peak value in the waveform between the
 *   times 'beg' and 'end'. A peak is defined as a point in which
 *   all adjacent points have value less than the peak.
 *
 *   This routine operates by checking the input arguments for validity.
 *   Next locmax is called to determine the neighborhood of the maximum
 *   peak.  Once the neighborhood is found then maxpeak is called to
 *   iteratively compute the actual peak value and time.
 *
 *  effects:
 *   Stores the peak time and peak value in the addresses specified by
 *   pkloc and pkval.  If no peak was found then pkloc is set to -1 and
 *   pkval is set to 0.
 */
void	CJNIWaveform::pulsePositivePeak( __int32 comp, double beg, double end, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_pospk( m_pDSPWaveform, comp, beg, end, &(outArray[0]), &(outArray[1]));
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulsePulseAmplitude( __int32 comp, double beg, double end, __int32 nAverage,
 *										  __int32 n, double* outArray )
 *
 * RETURN VALUE
 *   NOERROR if no problems encountered; otherwise FATAL.
 *
 * ARGUMENTS
 *   comp    -- The waveform component to use.
 *   beg     -- The number of seconds in the input waveform to begin at.
 *   end     -- The number of seconds in the input waveform to end at.
 *   n_av    -- The number of waveform samples to average to estimate the
 *              pulse top and bottom levels.
 *   n       -- The minimum number of consecutive waveform samples that must
 *              stay crossed after the 50% points on the leading and
 *              trailing edges of the pulse to validate those points.
 *	 outArray -- pointer to a 2-element array to store the following:
 *		top     - the pulse top level
 *		bottom  - the pulse bottom level
 *
 * DESCRIPTION
 *   Parameters are first checked for validity then, _pls1_edg() is used
 *   to find the approximate 50% points on the first three transitions
 *   encountered. Next, the pulse centers are determined as the midpoints
 *   between the 1st, 2nd transitions and the 2nd, 3rd transitions.
 *   A specified number of samples are averaged around the pulse centers
 *   to obtain an estimate of the pulse top and and bottom levels.
 *   In order to obtain accurate estimates, it is necessary to have the
 *   samples around the center of the pulse top and bottom locations
 *   to be relatively flat as possible, consistent with the assumption
 *   of a rectangular pulse.
 *
 *   The search direction is DIR_RIGHT (i.e. from 'beg' toward 'end').
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 *
 *  effects :
 *   If n is less than 1, defaults n to 1, and a WARNing is issued
 *
 *   If n_av is less than 1, defaults it to 1, and a WARNing is issued
 *
 *   If the pulse top and/or bottom center cannot be located, then both the
 *   pulse top and bottom is calculated as the local maximum and
 *   minimum within the pulse region, and a WARNing error is issued.
 *
 *   If (pulse top center - n_av/2) <= leading edge 50% point or
 *   if (pulse top center + n_av/2) >= trailing edge 50% point
 *   then this implies that waveform samples at pulse top (bottom) are not
 *   sufficiently flat for an accurate estimate of pulse top (bottom) level.
 *   The user is WARNED.
 *
 *   Similarly if (pulse bottom center - n_av/2) <= trailing edge 50% point
 *   or if (pulse bottom center + n_av/2) >= lead2 edge 50% point, a WARNing
 *   error is issued.
 */
void	CJNIWaveform::pulsePulseAmplitude( __int32 comp, double beg, double end, __int32 nAverage,
										  __int32 n, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_pamp( m_pDSPWaveform, comp, beg, end, nAverage, n, &(outArray[0]), &(outArray[1]));
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::pulseRiseTime( __int32 comp, double beg, double end, double top, double bottom,
 *									__int32 n, double* tlevel, double* outArray )
 *
 * RETURN VALUE
 *   None.
 *
 * ARGUMENTS
 *   comp    -- Waveform component to measure.
 *   beg     -- The time in the input waveform where region of interest begins at.
 *   end     -- The time in the input waveform where region of interest ends at.
 *   top     -- Level of high state.
 *   bottom  -- Level of low state.
 *   n       -- Number of elements beyond a crossing that must
 *              remain crossed for the crossing to be valid.
 *   tlevel  -- Pointer to a 3-element array containing fractional levels
 *              for proximal, mesial, and distal points.  If NULL is input
 *              then default values are used.
 *   outArray     -- Address of an array of 4-element arrays in which to return
 *              the risetime and rising proximal, mesial, and distal points.
 *
 * DESCRIPTION
 *   This function calls the generic function 'f_or_rtime()' (with a pointer
 *   to the function 'pls1_rtime' as a parameter) to do the actual
 *   calculations.  'f_or_rtime()' is generic in that it can also be
 *   passed a pointer to the function 'pls1_ftime' and it will then perform
 *   falltime calculations.  'pls1_rtime' subsequently calls the SPD
 *   function 'cross' four times to determine the following parameters
 *   for the pulse in wave:
 *
 *     outArray[0]  = risetime
 *     outArray[1]  = rising proximal time
 *     outArray[2]  = rising mesial time
 *     outArray[3]  = rising distal time
 *
 *   The first three elements pointed to by tlevel should contain the
 *   fractional levels for calculating the proximal, mesial, and distal
 *   times, respectively.  If the contents of those three elements do
 *   not make sense, default levels are used:
 *
 *     proximal  - .10  (10%)
 *     mesial    - .50  (50%)
 *     distal    - .90  (90%)
 *
 *   The level for the points is determined by adding the appropriate
 *   fraction times top - bottom to bottom.
 *
 *   The direction in which to search for a transition is DIR_RIGHT (i.e. from
 *   left to right).  Calls to cross() depend on the direction used.
 *
 *   The routine, pls1_rtime(), first calls cross() to find the first
 *   proximal time.  From there it searches for the next distal
 *   time, and once that is found, searches DIR_LEFT from the distal
 *   time to find the appropriate proximal time.  (This may or may
 *   not be the same time as was found on the first search.)  From
 *   this time, searching to the DIR_RIGHT, pls1_rtime calls cross() to
 *   find the mesial time.  The risetime is calculated as the distal
 *   time minus the proximal time, and the information found is
 *   stored in the appropriate array elements.
 *
 *   The waveform must be valid.  'beg' must be less than 'end'
 *   and both must be within the waveform.  The data returned
 *   may not be meaningful if the waveform interval specified does
 *   not represent pulses that have exactly two discernible states
 *   or if top and bottom are not correctly specified.
 *
 *   When the routine refers to points outside of the data array, it 'wraps'
 *   around from the end back to the start, making the array appear 'circular'
 *   as if the array was repeated over and over with the data values in the
 *   same order for each repetition.
 *
 *  effects:
 *   The 4 elements of 'outArray' are set to appropriate values as indicated
 *   above.
 */
void	CJNIWaveform::pulseRiseTime( __int32 comp, double beg, double end, double top, double bottom,
									__int32 n, double* tlevel, double* outArray )
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!
	SetWaveformData();
	ERRORTYPE error = pls_rtime( m_pDSPWaveform, comp, beg, end, top, bottom, n, tlevel, outArray );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}