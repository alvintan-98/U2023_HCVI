/////////////////////////////////////////////////////////////////////////////
// Name:        rts_site.h
// Purpose:     Site class
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef SITE_H_
#define SITE_H_

#include "rts_test.h"
#include <map>
#include <iostream>
#include <vector>


class SiteNumName{
	public:

	SiteNumName(){test_num=0;test_name="";};

	unsigned int 	test_num;
	std::string	test_name;

};


//Comparison function to order the num_name map
struct siteCompFunction
{
	bool operator() (const SiteNumName& left, const SiteNumName& right) const
	{
		if(!(left.test_num == right.test_num))
			return(left.test_num < right.test_num );

		if(left.test_name == right.test_name)
			return(false);
		else
			return ((left.test_name < right.test_name));
	}
};


class xSite
{
public:

	xSite();
   ~xSite();

	void SortTests(const int &method, const sort_direction &direction);

	////////////////////////
	void SetSiteNum(unsigned int num){m_site_number = num;};
	unsigned int GetSiteNum()	const {return(m_site_number);};
	unsigned int GetNumTests()	const {return(num_tests);}; 	// Return the number of tests in the vector
	xTest* GetTestByNumName(const unsigned int &tnum, const std::string &tname, const unsigned char &merge_dupes);
	xTest* GetTestByIndex(const unsigned int &idx);
	xTest* AddTest(const xTest &thetest);
	bool   GetSiteDebug() const {return s_site_debug;};
	static void   SetSiteDebug(bool setit) {s_site_debug = setit;};

	void          SetSiteRuns(const unsigned int &num){m_numRuns = num;};
    unsigned int GetSiteRuns()   const {return(m_numRuns);};
    bool          GetSiteValidRun(const unsigned int &runNum);

    // Store the Part Results Record (PRR) information per run
    void   AddWaferX  (const short &setit)          {m_waferX.push_back(setit);};
    void   AddWaferY  (const short &setit)          {m_waferY.push_back(setit);};
    void   AddSWBin   (const unsigned short &setit) {m_SWBin.push_back(setit);};
    void   AddHWBin   (const unsigned short &setit) {m_HWBin.push_back(setit);};
    void   AddTestTime(const unsigned int  &setit) {m_testTime.push_back(setit);};
    void   AddPartID  (const std::string &setit)    {m_partID.push_back(setit);};
    short          GetWaferX  (const unsigned int &runNum);
    short          GetWaferY  (const unsigned int &runNum);
    unsigned short GetSWBin   (const unsigned int &runNum);
    unsigned short GetHWBin   (const unsigned int &runNum);
    unsigned int  GetTestTime(const unsigned int &runNum);
    std::string    GetPartID  (const unsigned int &runNum);
    size_t GetWaferXSize()  {return m_waferX.size();};
    size_t GetWaferYSize()  {return m_waferY.size();};
    size_t GetSWBinSize()   {return m_SWBin.size();};
    size_t GetHWBinSize()   {return m_HWBin.size();};
    size_t GetTestTimeSize(){return m_testTime.size();};
    size_t GetPartIDSize()  {return m_partID.size();};

private:
	unsigned int m_site_number;
	static bool s_site_debug;

	int current_sorted_method;

	unsigned int num_tests; //tests.size()
	unsigned int m_numRuns;    // Max executions on a particular site
	std::vector <xTest> tests;	//All test data is in here

	// Part Results Record (PRR)
	std::vector <short>          m_waferX;      // -32768 - Missing data value
	std::vector <short>          m_waferY;      // -32768
	std::vector <unsigned short> m_SWBin;       //  65535
	std::vector <unsigned short> m_HWBin;       //
	std::vector <unsigned int>  m_testTime;    //
	std::vector <std::string>    m_partID;      // ""

	//These two maps will map test number to an index in the "tests" vector.
	//To find the proper index for test 10, "continuity" (for example) you find all of the
	//	indices for 10 in tnum_index_map and all of the indices for "continuity" in tname_index_map
	//	Then you just find the one index value that is common to both...and this is your test index.
	//	If merge dupes is selected then there will only be one index per testnumber or per tname.
	//REMEMBER, once the "tests" vector is sorted, this map needs to be re-built!!!!!!
	//This method allows for each of the sites to keep their test data in any order they want and quicly (I hope)
	//	get an index to a particular test in the "tests" vector.
	std::multimap<unsigned int, unsigned int> tnum_index_map;
	//multimap<string, unsigned int> tname_index_map;
	std::map<SiteNumName, unsigned int, siteCompFunction> num_name_index_map;
};

#endif /*SITE_H_*/
