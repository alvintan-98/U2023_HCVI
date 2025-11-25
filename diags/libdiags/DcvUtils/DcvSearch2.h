// DcvSearch2
// API to perform a generic search for either levels or timing.
//
// There is a range over which to search for active (non-zero, non-maxed) measurements
// potentially over many pin channels. For levels, this takes the form of
// voltage or current; for timing it takes the from of offsets in nsecs. In
// any case they are all represented as dimensionless double floating point
// numbers. (For timing search purposes, only non-negative numbers are used.)
//
// The actual searching is peformed by base class methods:
// 		BinarySearch(), LinearSearch() and RunSearch().
// The base method
// 		AnalyzeSearch()
// evaluates the raw count data providing a default, linear regression to determine the 50%
// point (aka the boggle point).  (The user may override this by supplying his
// own version of AnalyzeSearch().)
//
// Supporting these three base class methods, there are three methods in a derived class
// that the user MUST implement:
//		SetStep(), ExecuteStep(), GetStepResults()
// 

namespace DcvUtil {
class BinarySearch 
{
// protected: ??
private:
	int          m_startVal;    // Boundaries of the search range.
	int          m_stopVal;
	unsigned int m_resolution;  // resolution of the search, in increments of 1 LSB.
	unsigned int m_numSamples;  // Samples per step
	double       m_LSB;         // Hardware LSB

public:
	// Constructor:
	// 	BinarySearch - determines the edges of the hotzone (aka the mixed region).
	//  start and stop are used to limit the search
	BinarySearch(int startVal, int stopVal, unsigned int resolution, double LSB)
	: m_startVal(startVal)
	, m_stopVal(stopVal)
	, m_resolution(resolution)
	, m_numSamples(numSamples)
	, m_LSB(LSB)
	{
	}

	// Execute():
	//		Executes the search. 			
	// 		The result is loRegion [leftRegion] and hiRegion [rightRegion]
	bool Execute(int& loRegion, int& hiRegion);

	// 	SetStep - sets the given offset in hardware for the current (possibly initial) step.
	virtual bool SetStep(int offsetVal=0)=0;

	// 	ExecuteStep - drives the hardware to generate fail count data
	virtual bool ExecuteStep()=0;

	// 	GetStepResults - reads count data from hardware
	// The output vector contains one count per pin, for the current step.
	virtual bool GetStepResults(vector<unsigned int> &SearchDataVec)=0;

}  //  End of BinarySearch class

// tally_counts represents one step in the linear search.
// The vector is indexed by pin.
// Levels typically count "greater than" or "less than" the comparator setting,
// Timings typically count fails, using a hardware fail counter
typedef vector<unsigned int> tally_counts;

class LinearSearch {
private:
	int          m_startVal;    // Boundaries of the search range (typically loRegion/hiRegion from BinarySearch)
	int          m_stopVal;
	unsigned int m_resolution;  // resolution of the search, in increments of 1 LSB (typically 1)
	unsigned int m_numSamples;  // Samples per step
	double       m_LSB;         // Hardware LSB

	// SearchDataVec contains one element per search step,
	// where each element contains the per-pin tally for one step.
	vector<tally_counts> m_SearchDataVec;

public:
	// Constructor:
	//   LinearSearch - Collects the fail counts for all steps within the region.
	//   loRegion and hiRegion are used to limit the search
	LinearSearch(int loRegion, int hiRegion, unsigned int resolution, double LSB)
	: m_startVal(startVal)
	, m_stopVal(stopVal)
	, m_resolution(resolution)
	, m_numSamples(numSamples)
	, m_LSB(LSB)
	{
	}

	// Execute() - Collects the fail counts for all steps within the region,
	// into the m_SearchDataVec structure.
	bool Execute();

	// 	SetStep - sets the given offset in hardware for the current (possibly initial) step.
	virtual bool SetStep(int offsetVal=0)=0;

	// 	ExecuteStep - drives the hardware to generate fail count data
	virtual bool ExecuteStep()=0;

	// 	GetStepResults - reads count data from hardware
	// The output vector contains the tally count per pin, for the current step.
	virtual bool GetStepResults(vector<unsigned int> &tally_counts)=0;

	//  AnalyzeSearch - computes the per-pin results based on the SearchDataVec structure.
	//  and returns the result in SearchResults.
	//  
	//	The default implementation determines 50% point
	// 	usign a straight line regression.
	bool AnalyzeSearch(vector<double> &SearchResults);

}; // end class LinearSearch

} // End namespace DcvUtil

///////////// gx1_LevelsSearch.cpp /////////////

class DCV::GX1::VolBinary : public DcvUtil::BinarySearch
{
	utl_IPinML m_iPins;
public:
	VolBinary(utl_IPinML iPins, double startVal, double stopVal, unsigned int resolution, unsigned int numSamples, double LSB)
	: DcvUtils::BinarySearch(startVal/LSB, stopVal/LSB, resolution, LSB)
	{
	}

	// 	SetStep - sets the given offset in hardware for the current (possibly initial) step.
	virtual bool SetStep(int offsetVal=0)
	{
		double volVal = offsetVal * LSB;
		double settlingTime = 300e-6;
		driverApi::setVol(iPins, volVal, settlingTime); // Non-blocking write.  Starts a delay timer, with a tag, but does not wait for it.
	}

	// 	ExecuteStep - drives the hardware to generate fail count data
	virtual bool ExecuteStep()
	{
		// The hardware is already setup by setStep()
		hwc.wait(); // Wait for settling
	}

	// 	GetStepResults - reads count data from hardware
	// The output vector contains one count per pin, for the current step.
	virtual bool GetStepResults(vector<unsigned int> &SearchDataVec)
	{
		SearchDataVec.setSize(... iPins.getSize());
		SearchDataVec.clear();
		for (int sample_count(0); sampleCount < m_numSamples; sampleCount++)
		{
			vector<unsigned int> regValues(iPins.size());
			dmaRead(iPins, comparatorRegister, regValues);
			int idx(0);
			for (Core::TODO::PinIterator pinIter(iPins).Begin(); !pinIter.End(); ++pinIter)
			{
				// Count the number of "greater than's" in the comparator output register
				// CompareBit hi/lo is 0x40
				SearchDataVec[idx] += (regValues[idx] & 0x40) != 0);
			}
		}
	}

}; // end class DCV::GX1::VolBinary

///////////// gx1_LevelsSearch.h /////////////

class DCV::GX1::VolLinear : public DcvUtil::LinearSearch
{
	utl_IPinML m_iPins;
public:
	VolLinear(utl_IPinML iPins, double startVal, double stopVal, unsigned int resolution, unsigned int numSamples, double LSB)
	: DcvUtils::LinearSearch(startVal/LSB, stopVal/LSB, resolution, LSB)
	{
	}

	// 	SetStep - sets the given offset in hardware for the current (possibly initial) step.
	virtual bool SetStep(int offsetVal=0);

	// 	ExecuteStep - drives the hardware to generate fail count data
	virtual bool ExecuteStep() { runPattern("def"); };

	// 	GetStepResults - reads count data from hardware
	// The output vector contains one count per pin, for the current step.
	virtual bool GetStepResults(vector<unsigned int> &SearchDataVec);

}; // end class DCV::GX1::VolLinear

///////////// gx1_LevelsSearch.cpp /////////////

// 	SetStep - sets the given offset in hardware for the current (possibly initial) step.
virtual bool DCV::GX1::VolLinear::SetStep(int offsetVal)
{
	driverApi::setVol(iPins, offsetVal * m_LSB, volVal, 300e-6); // Non-blocking write.  Starts a delay timer, with a tag, but does not wait for it.
}

// 	SetStep - sets the given offset in hardware for the current (possibly initial) step.
virtual bool DCV::GX1::VohLinear::SetStep(int offsetVal)
{
	driverApi::setVoh(iPins, offsetVal * m_LSB, volVal, 300e-6); // Non-blocking write.  Starts a delay timer, with a tag, but does not wait for it.
}

runPattern(std::string patName)
{
}

// 	ExecuteStep - drives the hardware to generate fail count data
virtual bool DCV::GX1::VolLinear::ExecuteStep()
{
	runPattern("abc");
}

// 	ExecuteStep - drives the hardware to generate fail count data
virtual bool DCV::GX1::VohLinear::ExecuteStep()
{
	runPattern("def");
}

// 	GetStepResults - reads count data from hardware
// The output vector contains one count per pin, for the current step.
virtual bool DCV::GX1::VolLinear::GetStepResults(vector<unsigned int> &SearchDataVec)
{
	readFailCounts(iPins, SearchDataVec);
}

virtual bool DCV::GX1::VohLinear::GetStepResults(vector<unsigned int> &SearchDataVec)
{
	readFailCounts(iPins, SearchDataVec);
}


///////////// gx1_LevelsCal.cpp /////////////

// Combination Binary Search and Linear search
// Note: Analyze is part of LinearSearch

LevelTest.cpp

	Separate Binary followed by Linear
	...
	DCV::GX1::VolBinary binSearch(iPins, 0.2 /*startVal*/, 2.0 /*stopVal*/, 1 /*resolution*/, 1 /*numSamples*/, 3e-6 /*LSB*/);
	double loRegion;
	double hiRegion;
	binSearch.Execute(loRegion, hiRegion);

	DCV::GX1::VolLinear linearSearch(iPins, loRegion /*startVal*/, hiRegion /*stopVal*/, 1 /*resolution*/, 100 /*numSamples*/, 3e-6 /*LSB*/);
	linearSearch.Execute(); // Output is in the SearchDataVec structure

	vector<double> SearchResults(iPins.size());
	linearSearch.AnalyzeSearch(SearchResults);

	for (int idx(0); idx < iPins.size(); ++idx)
	{
		std::cout << "Pin " << iPins.GetName() << " result = " << SearchResults[idx] << std::endl;
	}

	...
	DCV::GX1::VolBinary binSearch(iPins, 0.2 /*startVal*/, 2.0 /*stopVal*/, 1 /*resolution*/, 1 /*numSamples*/, 3e-6 /*LSB*/);
	double loRegion;
	double hiRegion;
	binSearch.Execute(loRegion, hiRegion);

	DCV::GX1::VolLinear linearSearch(iPins, loRegion /*startVal*/, hiRegion /*stopVal*/, 1 /*resolution*/, 100 /*numSamples*/, 3e-6 /*LSB*/);
	linearSearch.Execute(); // Output is in the SearchDataVec structure

	vector<double> SearchResults(iPins.size());
	linearSearch.AnalyzeSearch(SearchResults);

	for (int idx(0); idx < iPins.size(); ++idx)
	{
		std::cout << "Pin " << iPins.GetName() << " result = " << SearchResults[idx] << std::endl;
	}


DCV::GX1::LevelSearch VolSearch(-1.0, +5.0, /*resolution*/1, /*numSamples*/ 20, /*LSB*/ 5e-6);
double loRegion;
double hiRegion;
VolSearch.Execute(loRegion, hiRegion);

// 	RunSearch - call Binary Search and uses the resulting edges of the hotzone to do a LinearSearch
// 	  	and does a final call to AnalyzeSearch.
// 	  	If not zero, the margin parameter is added to the raw edges of the hot zone and are
// 	  	included in startVal and StopVal
		bool RunSearch(int startVal, int stopVal, int resolution,
				int expDensity, int margin=0, SearchResults &Results);
