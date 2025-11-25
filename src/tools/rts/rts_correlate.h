/////////////////////////////////////////////////////////////////////////////
// Name:        rts_correlate.h
// Purpose:     Correlation class to compare multiple files
// Author:      James Kondel
// Copyright:   (c) LTXC  2011
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_CORRELATE_H
#define RTS_CORRELATE_H

#include <vector>
#include <map>
#include <string>

using namespace std;

#define SOME_ERROR 		-1
#define DATA_NOT_FOUND 	-2
#define INVALID_INDEX 	-3

// Forward declarations
class xSite;
class SiteNumName;


class xTestDeltas
{
	public:

		xTestDeltas();
		~xTestDeltas();
	 
		//Delta info. Deltas from reference
		float 			delta_mean;					/* Mean */
		float			delta_range;				/* Range */
		float 			delta_std;					/* Std Dev */
		float 			delta_min;					/* Min */
		float 			delta_max;					/* Max */
		float 			delta_cp;					/* Cp */
		float 			delta_cpk;					/* Cpk */	 
};


class xSiteDeltas
{
	public:
		xSiteDeltas();
		~xSiteDeltas();
	
		xSite 		   	   *the_site;
		vector <xTestDeltas> test_deltas;
		map <unsigned int, unsigned int> test_id_to_index; //maps a test_id to an index into test_deltas
															 //test_id is essentially a count of all the tests in the ref site
};



//OK, here is how the correlation is going to work. 
// 1: SetReferenceSite(the_site) --> This sets the reference dataset. Only tests that exist in this set of data will be correlated
// 2: AddSite(the_site, dataset_id) --> Add a dataset to compare to the reference. dataset_id is a user defined id tag which will be used later to retrieve data from this set
// 3: Do the above for as many times as needed. Remember to make sure the dataset_id is unique otherwise data wont be added
// 4: Execute ComputeDeltas(); --> This will compute the deltas between the reference site and all sites added using AddSite
//									--> If a test in the reference dataset doesn't exist in the compare site, obviously the calculation wont be done. 
// 5: GetNumCorrelatedTests(); --> Get the number of tests that were used in the correlation. All correlated tests will have an unsigned int id starting from 0 and ending at num_correlated_tests-1
// 6: GetRefTname(test_id, test_Name); GetRefTnum(test_id, test_name)
// 7: GetTestDeltas(unsigned int site_id, unsigned int test_id, xTestDeltas &deltas);
//				Site id is the site id defined by the user, Test_id is the index of a particular test as it exists in the reference site. 
//				deltas is a structure of diffs for this particular test. 


class xCorrelate
{
	public:
		xCorrelate();
		~xCorrelate();
		
		void SetReferenceSite(xSite *the_site);
//		void AddSite(xSite *the_site, unsigned int dataset_id);
		void AddSite(xSite *the_site, unsigned int dataset_id, string data_name="", string data_descr="",
					string data_file="");
		void ComputeDeltas();
		
		unsigned int 	GetNumCorrelatedTests() const {return(m_correlated_tests);};
		int 			GetRefTname		(unsigned int test_id, string &test_name);
  		int 			GetRefTnum 		(unsigned int test_id, unsigned int &test_num);
  		int 			GetTestDeltas	(unsigned int dataset_id, unsigned int test_id, xTestDeltas &deltas);

	private:
		vector <string>			m_data_name;			///< User's name for the dataset
		vector <string>			m_data_descr;			///< User's extra description
		vector <string>			m_data_file;			///< Location of the datafile
		unsigned int 			m_correlated_tests;  	///< Just stores the number of tests in the reference dataset
		vector <SiteNumName> 	m_saved_ref_num_names; 	///< This probably isnt needed, but its here
		xSite 				   *m_reference_site;
		vector < xSiteDeltas > 	m_correlated_sites;
		map<unsigned int, unsigned int> m_site_id_to_index; //Maps a users dataset id to an index into correlate_sites

		float unscaleData(float data, char scale);
		float scaleData(float data, char scale);
};

 

#endif 
