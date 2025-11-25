/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/* Module: a_Generic_DCV_Search.h
 *
 * Purpose: An example of the API for generic search in DCV
 *
 * Description:  See DESCRIPTION below for details.
 *
 * This API is loosely modelled after the present version of
 * 		/vobs/diags/libdiags/DcvUtils/DcvSearch2.h
 * for which there is presently no corresponding DcvSearch2.cpp
 *
 * The immediate application of this generic search API is for Drive Alignment Timing Cal
 * in Stinger:
 *		/vobs/diags/instruments/gx1/t_cal/GX1_TCal_DriveAlignment.cpp
 *
 * Authors:  Sam Kirk, Lew Mullen, Sean Hunter
 *
 * History:	10/1/2013 Sam Kirk created
 * 			10/2/2013 reviewed at weekly Stinger DCV meeting.  Attendees:
 * 			 	Sam Kirk, Lew Mullen, Adel Sawaya, Cheng-Wei Lee, Bruce Parnas, Brian Hunter
 *			10/302013 Sam Kirk, made minor corrections per review for delivery.
 */

#include "utl_PinML.h"

// See NOTEA @EOF - Nonuse of namespace std in a header file

namespace GX1_TCAL
{
/* DESCRIPTION:
 *
 * This API defines four different classes for performing a search:
 *		GenericSearchData - the parameters of the search:
 *			1 results parameter, 11 input parameters and 4 user-provided support routines
 *		BinarySearch - implements a binary search algorithm
 *  	LinearSearch - implements a linear search algorithm
 *  	HybridSearch - combines binary and linear search for high efficiency
 * BinarySearch and LinearSearch take an instance of GenericSearchData.
 * Similarly, HybridSearch takes an instance of LinearSearch and of BinarySearch
 * along with one more separate input parameter and a separate results parameters.
 *
 * As originally conceived, the intent of the design of this API is a clear separation between
 * 		a. the algorithms that perform the search and
 * 		b. the I/O required to get the data that the search algorithms need.
 *
 * Using this API you can do either:
 * 		- a separate binary search, or
 * 		- a separate linear search
 * Also, you can combine your binary search and linear search into a very efficient method
 * 		- a hybrid search
 * in which the binary search is done first as a coarse approximation and the linear search is
 * done secondly as the final, fine search.  You gain the efficiency of binary and the accuracy
 * and finesse of a linear search.
 *
 * By design, the GenericSearchData object(s) you supply for binary and/or linear searches
 * have the same number and types of parameters and support routines.
 * However, their parameters can have different values, and the contents of the your supplied routines
 * can certainly be very different as well.
 * As noted, the hybrid search, also requires one additional, unique parameter (padding).
 *
 * The minimum use case for this API performs either just a binary search or just a linear search.
 * It requires that you extend one base classes as follows:
 * - Derive GenericSearchData once into a class of your own, say MyGenericSearchData.
 * - Make all 3 inherited pure virtual for support as plain virtual with content
 * - Instantiate it with the parameters of your choice resulting in the object, MySearchData
 * - Either call DoBinarySearch or DoLinearSearch using the sole parameter, MySearchData
 *
 * A hybrid search does both a binary and linear search.
 * So, a practical use of the HybridSearch requires a minimum of 2 base class extensions:
 * - 1 for LinearSearch
 * - 1 for BinarySearch
 * Those two classes instantiated and then input to a call to DoHybridSearch along with
 * a third parameter, padding.
 * This gives you the full power of specifying very different searches for the binary and linear
 * searches performed automatically under the full control of the hybrid search algorithm.
 * The result is a coarse binary search and fine linear search, both of which are parallel.
 *
 * See REFERENCES [2] below for UML class diagrams for for both of the above use cases.
 *
 * CALLING & CONSTRUCTOR CONVENTIONS
 * All input arguments are const; all output arguments are not const.
 * All copy and assignment constructors are enabled.
 *
 * REFERENCES
 *
 * [1] "The Big Picture of Generic DCV Search," v0.2
 * \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\WorkSheets\Big_Picture_Generic_DCV_Search.pdf
 * - or -
 * \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\WorkSheets\Generic_DCV_Search.vsd
 * Sheet 1
 *
 * [2] "Uses Cases for a Generic DCV Search," 10/2/2013
 * \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\WorkSheets\Generic_DCV_Search.vsd
 * Sheet 2
 *
 * [3] "Detailed Use Case Analysis of Generic Search for Timing Cal in Stinger," v0.1
 * \\cafsrv2\Phoenix\Stinger\SW Development\DCV Development\WorkSheets\Generic_Search_Use_Case_Analysis_for_TCal.xlsx
 *
 */

enum NORMALIZ { NONE=0, MIN, MAX, nNORMALIZ };
	// Kinds of normalization performed for slices of the channels searched.

class GenericSearchData
{
public:
/*** Search Results ***/

	UTL::UnsignedS1D &offsetResults;
		// Search results as offsets
		// For timing, this the edge locations.
		// For levels, this would be a voltage or current level
		// The number of channels to be searched is the size of this vectors.
		// See NOTEB @EOF - Upgrade to overloaded result types

/*** Search Parameters ***/

	int nHotZones;	// default == 1
		// Number of hot zones.
		// All the channels within a hotzone are to be aligned together.
		// The hot zones group all the channels into consecutive partitions.
		// All hot zones have the same number of channels.
		//  < 1 : exception
		// == 1 : All chans are to be aligned together
		//  > 1 : Must divide evenly into the number of channels; else exception.
		// This parameter is important for the linear part of hybrid searching.
		// It may be disregarded for by the algorithm for linear searching.
		// Typical use case is the number of boards under calibration
		// Note: hot zone size = size of any hot zone = the number of channels / nHotZones

	int nChansPerStrobe;  // default == 1
		// The number of channels per strobe.
		//  < 1 : Exception
		// >= 1 : must be evenly divisible into size of the HotZone (typically 192 for Stinger)
		// Ordinarily, there is one channel per strobe.  But this frequently not the case.
		// Note: The channel association is to be made according to the offsetResults parameter
		// however it may be sliced.

	int nSlices;	// default == 0
		// == 1 : no slices (each channel is a slice unto itself); all channels are used
		// == 0 : ditto
		//  < 0 : exception
		//  > 1 : Must divide evenly into the hot zone size; else exception
		// the slice size == hot zone size / nSlices
		// Note: The algorithm only does one slice; multiple calls are needed to do all the
		// slices.
		// For example, for timing, a typical use case is the number of nodes on an FB:
		//    for GX1 == 16  ( --> slice size == 12, i.e., 16 slices that are 12 thick per board
		//    		--> total of 16 x 12 = 192 chans / GX1 board)
		//    for MP1 == 12  ( --> slice size ==  7, i.e., 12 slices that are  7 thick per board)
		//    		--> total of 12 x  7 =  84 chans / MP1 board)
		// So for GX1, 16 iterations would be needed
		// 			to do all 16 slices cutting across all boards in parallel
		// Likewise for MP1, 12 iterations would be needed
		// 			to do all 12 slices cutting across all boards in parallel
		//
		// For levels, a typical use case is the number of pins per PE.
		// Odd/Even mappings will need separate searches.

	NORMALIZ normSlice;	// default == NONE
		// Which way to normalize slices: NONE | MAX | MIN
		// Applies only if nSlices > 1
		// After the algorithm does each slice, all slices need to be normalized
		// in that each slice consists of group in inter-group alignment has been done
		// but intra-group alignment is still required.
		// In timing, the latest time (MAX) is the one against which normalization takes place
		// when driver is aligned; for compare alignment the earliest time (MIN) is the one against
		// which normalization is done.  Drivers (MIN) are retarded; strobes (MIN) are advanced

	int expDensity;	// default == 50
		// Density ranges from 0% to 100%; else Exception
		// This corresponds directly to the number of samples out of 100 where the comparator
		// triggered.
		// The default of 50% is the classic "boggle" point that defines the dead center of the edge or level
		// Note: GetStepResults() is responsible for scaling all fail count to a percentage!

	int startVal;	// default == 0
		// where the search starts
		// Typically: The left-hand side (or bottom) of the search zone

	int stopVal;	// default == 0xFFFF
		// where the search stops
		// Typically: The right-hand (or top) of the search zone

	// NOTE: Typically, startVal < stopVal.  However, to reverse the polarity of the search
	// (as in switching from rising edges to falling edges with an expect HI comparator)
	// stopVal > startVal.
	// If (startVal == stopVal), then: Exception

	bool wrap;		// default == false
		// In some situations, the edge to be found may be near (or even dead on)
		// the boundaries of the search range (and/or the min and max values of the registers used
		// to the searching).
		// If this situation is expected, you should enable wrap so that may take further steps:
		// - to startVal when stopVal is overflowed
		// - to stopVal when startVal is underflowed
		// In these cases the beginning of the hot zone will end up becoming greater than the end
		// of the hot zone.

    double LSB;		// NO default
		// The bit weight of the Least Sigificant Bit of the search register

	int stepRez;	// default == 1
		// The number of LSBs that the search will take per step.
		// Must be > 0; else exception

/*** Supporting routines for the generic search data object ***/

	// You must supply the 1st three support routines: SetStep(), ExecuteStep() and GetStepResults().
	// You may optionally provide the last support routine, AnalyzeSearchResults()
	// which defaults to a linear interpolation.

	// On all support routines, boolean return value of "true" indicates an error has occurred
	// in the execution of the method.
	// The method may also/instead throw an exception.

    // SetStep() - Set the offsets to be taken on a given step of the search, per channel
	// Typically:
	// - Levels: the offset is a DAC value
	// - Timing: the offset is a marker delay value
//  virtual bool SetStep(const UTL::UnsignedS1D & offsetVals) = 0;  // PURE virtual
    virtual bool SetStep(      UTL::UnsignedS1D & offsetVals) = 0;  // PURE virtual
	// TODO the usage of const here is not compatible with my supporting I/O routine.
		// offsetVals - The offsets to be set in a single search step of the algorithm.
		//		There is not always a search strobe for every channel,
		//		e.g., there's only one DDSCLK strobe per board.
		//		Thus, this input vector is sized according to nChansPerStrobe,
		//		a variable in the generic search object.
		//		Note:  It is not necessarily sized to the number of channels!
		// 		Since the search algorithm implicitly calls this method, it does the sizing.

    // ExecuteStep() - Take the step just set for each channel.
	// Typically:
	// - Levels: the samplings of an ADC
	// - timing: bursting a pattern
    virtual bool ExecuteStep(const int sliceIndex) = 0;				// PURE virtual
		// if nSlices is valid :  < nHotZones / nSlices and >= 0
		// 		For slicing purposes, ExecuteStep() needs to know which slice is getting searched.

    // GetStepResults() - Get the results of the step just taken:
	// Typically:
	// - Levels: the samplings of an ADC
	// - Timing: the fail counts
    virtual bool GetStepResults(UTL::UnsignedS1D & counts) = 0;		// PURE virtual
		// counts - reference to array of fail counts read back from the hardware.
		// 		There is always a count for every channel searched.
		// 		So the number of counts == number of channels (in the slice).
		// 		GetStepResults() is responsible for scaling all fail counts to a percentage!
		//		A parameter stating the number of samples for each fail count, nSamples, would be
		//		good.  This is in effect the maximum number of samples.

    // AnalyzeSearch() - Interpolate the raw counts of a search to determine where expDensity really is.
	// counts = a vector of the counts to be smoothed
	// This method doesn't know anything about the offsets that correspond to the counts
	// nor the step resolution.
	// So, it returns a loIndex and hiIndex which are typically equal.
	// in which case the search routine will simply the offset value on that channel that has
	// either index.
	// However, the algorithm is allowed to return two consecutive indices if the choice
	// of the counts closest to or best representative of, expDensity is indecisive.
	// In this case, the search routine may take into consider the step resolution and perform a
	// a simple average to get an intermediate offset.
	//
	// Normally this method is used with a linear search, not with a binary search.
	// However, the user is free to specify one if desired.
	// This routine defaults to a linear interpolation.
	// Returning the first offset closest to expDensity within a certain margin is another choice
	// method.
//	virtual bool AnalyzeSearch(UTL::UnsignedS1D & counts, int & loIndex, int & hiIndex ); // "plain" virtual
	virtual bool AnalyzeSearch(UTL::UnsignedS1D & counts, int & loIndex, int & hiIndex ) {return false;}; // "plain" virtual
		// counts - normalized fail count for exactly one channel;
		// 		the size varies depending upon the dynamic needs of algorithm calling it:
		//		Because it determines the hot zones at run time, the fail counts it retrieves
		//		for any one channel in any one hot zone will vary.
		// loIndex - The 0-origin index of the best offset representing the expDensity
		// hiIndex - The 0-origin index of the next-best offset represenint the expDensity
		//
		// if (loIndex != hiIndex), the algorithm calling this can do further interpolation
		//		before returning final results
		// Also: It is possible that either (loIndex < hiIndex) or (hiIndex < loIndex).

    // Constructors
    GenericSearchData(
			UTL::UnsignedS1D & _offsetResults,
			int _nHotZones,
			int _nChansPerStrobe,
			int _nSlices, NORMALIZ _normSlice,
			int _expDensity, int _startVal, int _stopVal,
			bool _wrap,
			double _LSB,
			int _stepRez) :

			offsetResults(_offsetResults),  // NO default
			nHotZones(_nHotZones = 1),
			nChansPerStrobe(_nChansPerStrobe = 1),
			nSlices(_nSlices = 0), normSlice(_normSlice = NONE),
			expDensity(_expDensity = 50), startVal(_startVal = 0), stopVal(_stopVal = 0xFFFF),
			wrap(_wrap = false),
			LSB(_LSB),						// NO default
			stepRez(_stepRez = 1)
    {}
    virtual ~GenericSearchData() {}
};

//private:
	// TODO

} // End of GX1_TCAL


/*** NOTES @EOF ***************** NOTES @EOF ****************** NOTES @EOF ***

NOTEA - Nonuse of namespace std in a header file
DO NOT USE THE FOLLOWING IN A HEADER FILE:
	using namespace std;
This is a VERY IMPORTANT! COLM (and Sean) WILL YELL AT YOU!

NOTEB - Upgrade to overloaded result types
	TODO An "int" ain't gonna (may not) work here for levels.  A "double" is probably needed.
	Sean says that this can be "overloaded" in the .cpp file as an upgrade.

NOTEC - Constructors and Initialization of Derived Classes
http://www.learncpp.com/cpp-tutorial/114-constructors-and-initialization-of-derived-classes/

*/
