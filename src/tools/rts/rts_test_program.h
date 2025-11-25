/////////////////////////////////////////////////////////////////////////////
// Name:        rts_test_program.h
// Purpose:     Test program class (top-level interface)
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef TEST_PROGRAM_H_
#define TEST_PROGRAM_H_

#include "rts_site.h"
#include <map>
#include <iostream>
#include <vector>

using namespace std;


/*
 * TODO:

 * 1. FIX up the appending of pin name/force value to the tname in the MPR
 * 2. Correlation Class
 *
 */


//*********************************************
// FUNCTIONS WHICH MAY BE USEFUL TO DO SOMETHING USEFUL WITH THIS MESS
//
//   Loading data from STDF file
//		void SetMergeDupes(unsigned char synnergize) -->Enable (1) or Disable (0) the merging of duplicate test numbers. Always call this before Loading a file. DONT change this while reading a partial file.
//																DONT change this merge dupes while reading a partial file. If merge dupes is changed then you should clear and reload all data from file!!!!!
//		virtual int ReadFullFile(string filename) 		--> Read a complete stdf file and close it.
//	 	virtual int ReadPartialFile(string filename) 	-->Open a partial stdf file and read as much as is available
//		virtual int ReadPartialFile()  					-->continue reading a opened partial stdf file
//		virtual int ClosePartialFile() 					-->close the partial stdf File
//
//	Dealing with SITES
//		unsigned int GetNumSites()						--> Returns the number of currently active sites
// 	 	xSite *GetSiteRefByNumericOrder(unsigned int idx) --> Returns a pointer to a site given an index. This keeps the sites in numeric order.
//																From this pointer you can retrieve any site related info, like site number to populate the pulldown menu
//
//	Data Display and Sorting
//		int SortTestsOnSite(unsigned int site_idx, sort_methods method, sort_direction direction);
//			--> This function does 2 important things.
//				--> Important thing #1: It sorts tests on a given site (note that site_idx is not site_number, its an index into the numerical ordered compressed list of sites)
//				--> Important thing #2: It creates a map of row (from the treeview) to a tnum/tname pair which is used to retrieve the same test across all sites
//			--> To just re-build the row_to_tnum/name map you can call this function with sort_method SORT_WHATEVA, which skips the sorting part
//			--> This is called with the SORT_WHATEVA method at the end of ReadFullFile, but its up to you to call this thing if reading a partial file
//
// 		xTest *GetTestByRow(unsigned int row, unsigned int site_idx);
//			--> Pass this a "row_idx" from the treeview widget and a site_idx (uses the numeric order mapping) and you'll get back a pointer to the appropriate test
//
//		unsigned int GetNumTests() --> Returns the max number of tests across all sites
//
//
//		unsigned int GetNumRunsMax() -->Returns the max number of RUNS across all tests on all sites
//
//		signed int SetTestFilter(vector <filter_pair> pairs, vector <string> tnames);
//			-->Give this thing a vector of tname pairs(start/stop_ and a vector of strings
//			-->It will create a filter so that only the tests within the start/stop range and include the string
//			--> as a substring of the tname will be returned when using GetTestByRow
//
//**************************************************************************



// Structure to keep track of site list, number of tests, and fail count per run
typedef struct
{
    vector <unsigned int>   site_list;          // Active sites for this run
    unsigned int            stdf_record_count;  // Total number of stdf records found = (tests)x(num sites)
    unsigned int            fail_count;         // Total fail count across all tests for the run TODO: implement
} m_per_run_info;


class num_name {
public:
    unsigned int 	test_num;
    string	test_name;

    //inline bool operator ==(num_name tnn) const {return ((tnn.test_num == test_num) && (tnn.test_name == test_name));};

};

//Comparison function to order the num_name map
struct CompFunction
{
    bool operator() (const num_name& left, const num_name& right) const
    {
        if(!(left.test_num == right.test_num))
            return(left.test_num<right.test_num );

        if(left.test_name == right.test_name)
            return(false);
        else
            return ((left.test_name <right.test_name));
    }
};

class FilterPair {
public:
    unsigned int start;
    unsigned int stop;
};

class xTestProgram
{
public:
    string setup_time;
    string start_time;
    string lot_id;
    string sublot_id;
    string part_type;
    string prog_name;
    string tester_type;
    string workstation_name;
    string os_type;
    string os_ver;
    string operator_name;
    string test_temp;

    xTestProgram();
    virtual ~xTestProgram();

    unsigned int GetNumTests();
    unsigned int GetNumFilteredTests() const {return test_to_row_filtermap.size();};

    unsigned int GetNumEOT() const {return(num_end_of_tests);}; //Number of End of test events received
    void 		  SetNumEOT(unsigned int numeot) {num_end_of_tests = numeot;};

    // Site Access
    unsigned int AddSite(unsigned int site_num); 						// Adds a site to the site vector and gives it site_num, if the site exists, returns an index to the site
    xSite 		*GetSiteRef(unsigned int idx) {return(&m_sites[idx]);};	// DONT USE ANYMORE
    int			 ClearSites();											// Clear out all site data and initialize
    unsigned int GetNumSites() const {return(m_numsites);};				// Returns the number of active sites
    unsigned int GetHighestSiteNumber();								// Returns the highest site number
    xSite 		*GetSiteRefByNumericOrder(unsigned int idx);			// Get a site ptr by passing a site index.  i.e.  The first site found, regardless of number, is in index zero. This way the "site" pulldown box makes sense
    xSite 		*GetSiteRefBySiteNumber(unsigned int site_num);			// Get a site ptr by passing an actual site number

    // Merge duplicates
    // Do NOT change the state of merge dupes in the middle of loading a file!!!!!!!!!
    void 		  SetMergeDupes(unsigned char synnergize) {m_merge_dupes = synnergize;};
    unsigned char GetMergeDupes() const {return(m_merge_dupes);};

    virtual int ReadFullFile(string filename) {return(0);};
    virtual signed int ReadPartialFile(string filename) {return(0);};
    virtual signed int ReadPartialFile() {return(0);};
    virtual int ClosePartialFile() {return(0);};

    // Wafer information
    virtual std::string   GetWaferID()              const {return "";};
    virtual float         GetWaferDiameter()        const {return 0;};
    virtual float         GetWaferDieHeight()       const {return 0;};
    virtual float         GetWaferDieWidth()        const {return 0;};
    virtual unsigned char GetWaferUnits()           const {return 0;};
    virtual unsigned char GetWaferFlatOrientation() const {return ' ';};
    virtual short         GetWaferCenterX()         const {return PRR_INVALID_WAFER;};
    virtual short         GetWaferCenterY()         const {return PRR_INVALID_WAFER;};
    virtual unsigned char GetWaferPosXDir()         const {return ' ';};
    virtual unsigned char GetWaferPosYDir()         const {return ' ';};


    // To know whether the current data comes from a file or from a real-time run
    void SetRanRealtime(bool setit) {ran_realtime = setit;};
    bool GetRanRealtime() const {return ran_realtime;};

    // MPR methods
    void SetMprRecordType (mpr_type setit) {m_mpr_type = setit;};
    int  GetMprRecordType () const {return m_mpr_type;};

    /*
     * Get the global test index. This is the index for a particular test which is SHARED
     * across all sites. We have this so that we can keep a common order among all sites.
     *
     * This is here mainly so the stdf class can get an index to stuff into the index field of each test
     * The user of xTestProgram shouldn't really have to deal with this at all. Internal housekeeping stuff only.
     */
    unsigned int GetGlobalTestIndex(unsigned int tnum, string tname, unsigned char merge_dupes);
    //unsigned int GetNumGlobalTests() const {return((global_tname_index_map.size()<global_tnum_index_map.size()) ? global_tnum_index_map.size():global_tname_index_map.size());};
    unsigned int GetNumGlobalTests() const {
        return((global_numname_index_map.size()<global_tnum_index_map.size()) ? global_tnum_index_map.size():global_numname_index_map.size());
    };

    //Give this a site idx (numeric order), sort method and direction, and it will sort the tests
    //This also builds up the row_to_test_map which is used by GetTestByRow.
    //If you want to use GetTestByRow, you must call this sort function beforehand
    //You can skip the sorting (and just build up row_to_test_map) by using SORT_WHATEVA as the sort method.
    int SortTestsOnSite(unsigned int site_idx, int method, sort_direction direction);


    // Give this a row from the tree-view, and a site num and it returns the correct test.
    //~ xTest *GetTestByRow(unsigned int row, unsigned int site_idx);
    xTest *GetTestByRowAndSiteIdx(const unsigned int &row, const unsigned int &site_idx);
    unsigned int  GetRowByTest(unsigned int test_num, string test_name);

    //Cleanup the mess. For the cases where you dont want to destroy the class
    virtual void Cleanup();

    //Get the max number of runs across all tests on all sites
    unsigned int GetNumRunsMax();

    signed int SetTestFilter(vector <FilterPair> pairs, vector <string> tnames);
    void UnsetTestFilter();

    // DEBUG flags to print to stdout (internal use)
    bool GetStdfDebug() const {return m_stdf_debug;};
    void SetStdfDebug(bool setit) {m_stdf_debug = setit;};
 
    bool GetMprDebug() const {return m_mpr_debug;};
    void SetMprDebug(bool setit) {m_mpr_debug = setit;};

    bool GetMirDebug() const {return m_mir_debug;};
    void SetMirDebug(bool setit) {m_mir_debug = setit;};

    bool GetPmrDebug() const {return m_pmr_debug;};
    void SetPmrDebug(bool setit) {m_pmr_debug = setit;};
    
    bool GetSpeedTestDebug() const {return m_speed_tests_debug;};
    void SetSpeedTestDebug(bool setit) {m_speed_tests_debug = setit;};    

    bool GetWaferDebug() const {return m_wafer_debug;};
    void SetWaferDebug(bool setit) {m_wafer_debug = setit;};    


    unsigned int GetStdfRunNumber() const ;
    void         IncrementStdfRunNumber() ;

    // Methods for interacting with the stdf struct that holds the site list and record count for each run
    // The first run is number 1, not 0.
    unsigned int GetStdfRecordCount(const unsigned int &runNum) const {if (runNum-1 < m_stdf_struct_per_run.size()) return m_stdf_struct_per_run.at(runNum-1).stdf_record_count; else return 0;};
    void          SetStdfRecordCount(const unsigned int &runNum, const unsigned int &recordCount) {m_stdf_struct_per_run[runNum-1].stdf_record_count = recordCount;};
    void IncrementStdfRecordCount(const unsigned int &runNum) {if (runNum-1 < m_stdf_struct_per_run.size()) ++m_stdf_struct_per_run[runNum-1].stdf_record_count;};
    void DecrementStdfRecordCount(const unsigned int &runNum) {if (runNum-1 < m_stdf_struct_per_run.size()) --m_stdf_struct_per_run[runNum-1].stdf_record_count;};

    // Keep track of total fail count per run
    void         IncrementStdfRunNumberFailCount(const unsigned int &runNum);

    // Keep track of active sites per run
    void                  AddStdfSiteList(const unsigned int &site, const unsigned int &runNum);
    vector <unsigned int> GetStdfSiteList(const unsigned int &runNum) ;
    
private:
    bool 			m_use_filtermap;
    mpr_type		m_mpr_type;
    unsigned char  	m_merge_dupes;
    unsigned int 	num_end_of_tests;
    bool			sorting_tests;
    bool			ran_realtime;		// true when the stdf data is from a real-time run
    unsigned int 	num_runs;  			// Max runs across all sites
    unsigned int	m_numsites; 		// also need sitelist
    map <unsigned int, unsigned int> sitelist; //<site_num, index> give it a site number and it gives an index into the sites vector
    map <unsigned int, unsigned int> sitelist_numeric;

    unsigned int	master_site; //Site that was sorted and is now the master

    vector <xSite> 	m_sites;	//All test data is in here

    xSite all_sites; //A combination of stats data for all sites

    //These maps store the global index of each test so that we can always return to the correct
    //order in which the tests were executed. These two maps store the "index" value which is
    //stored in each test. The index is assigned as tests show up. All tests
    //will have the same "index" across all sites so that we can sort by index and return to the
    //order in which the test appeared, for all sites.
    multimap<unsigned int, unsigned int> 	global_tnum_index_map;
    map<num_name, unsigned int, CompFunction> global_numname_index_map;

    //Sort Map. Maps a row to a tnum/tname pair. Would be nice if I had a bi-directional map...
    map<unsigned int, num_name> row_to_test_map;
    map<unsigned int, num_name> row_to_test_filtermap; //Filtered version of the above. Only set when the filter button is used
    map<num_name, unsigned int, CompFunction> test_to_row_map;
    map<num_name, unsigned int, CompFunction> test_to_row_filtermap; //Filtered version of the above. Only set when the filter button is used

    // Vector of structs, holding stdf record count, executed sites, and fail count for each run
    vector <m_per_run_info> m_stdf_struct_per_run;

protected:
	bool m_mpr_debug;
	bool m_mir_debug;
	bool m_pmr_debug;
	bool m_stdf_debug;
    bool m_speed_tests_debug;
    bool m_wafer_debug;
};

typedef struct _sIDX sIDX;
struct _sIDX {
    unsigned int 	site_num;
    unsigned int	site_idx;

};




#endif /*TEST_PROGRAM_H_*/
