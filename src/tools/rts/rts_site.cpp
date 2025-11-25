/////////////////////////////////////////////////////////////////////////////
// Name:        rts_site.cpp
// Purpose:     Site class for the RTS
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#include "rts_site.h"
#ifndef TIMER_H_DEF
#endif
#include <cmath>
#include <algorithm>
#include <cstdio>


//Test sorting functions
//Checks the floating point values for NAN as well
bool sort_llim_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.llim) && std::isnan(t2.llim)) return(false);
    if(std::isnan(t1.llim)) return(false);
    if(std::isnan(t2.llim)) return(true);
    return (t1.llim<t2.llim);
};
bool sort_llim_down (xTest t1, xTest t2) {
    if(std::isnan(t1.llim) && std::isnan(t2.llim)) return(false);
    if(std::isnan(t1.llim)) return(true);
    if(std::isnan(t2.llim)) return(false);
    return (t1.llim>t2.llim);
};
bool sort_ulim_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.hlim) && std::isnan(t2.hlim)) return(false);
    if(std::isnan(t1.hlim)) return(false);
    if(std::isnan(t2.hlim)) return(true);
    return (t1.hlim<t2.hlim);
};
bool sort_ulim_down (xTest t1, xTest t2) {
    if(std::isnan(t1.hlim) && std::isnan(t2.hlim)) return(false);
    if(std::isnan(t1.hlim)) return(true);
    if(std::isnan(t2.hlim)) return(false);
    return (t1.hlim>t2.hlim);
};
bool sort_mean_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.mean) && std::isnan(t2.mean)) return(false);
    if(std::isnan(t1.mean)) return(false);
    if(std::isnan(t2.mean)) return(true);
    return (t1.mean<t2.mean);
};
bool sort_mean_down (xTest t1, xTest t2) {
    if(std::isnan(t1.mean) && std::isnan(t2.mean)) return(false);
    if(std::isnan(t1.mean)) return(true);
    if(std::isnan(t2.mean)) return(false);
    return (t1.mean>t2.mean);
};
bool sort_min_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.min)  && std::isnan(t2.min))  return(false);
    if(std::isnan(t1.min))  return(false);
    if(std::isnan(t2.min))  return(true);
    return (t1.min<t2.min);
};
bool sort_min_down 	(xTest t1, xTest t2) {
    if(std::isnan(t1.min)  && std::isnan(t2.min))  return(false);
    if(std::isnan(t1.min))  return(true);
    if(std::isnan(t2.min))  return(false);
    return (t1.min>t2.min);
};
bool sort_max_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.max)  && std::isnan(t2.max))  return(false);
    if(std::isnan(t1.max))  return(false);
    if(std::isnan(t2.max))  return(true);
    return (t1.max<t2.max);
};
bool sort_max_down 	(xTest t1, xTest t2) {
    if(std::isnan(t1.max)  && std::isnan(t2.max))  return(false);
    if(std::isnan(t1.max))  return(true);
    if(std::isnan(t2.max))  return(false);
    return (t1.max>t2.max);
};
bool sort_cp_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.cp)   && std::isnan(t2.cp))   return(false);
    if(std::isnan(t1.cp))   return(false);
    if(std::isnan(t2.cp))   return(true);
    return (t1.cp<t2.cp);
};
bool sort_cp_down 	(xTest t1, xTest t2) {
    if(std::isnan(t1.cp)   && std::isnan(t2.cp))   return(false);
    if(std::isnan(t1.cp))   return(true);
    if(std::isnan(t2.cp))   return(false);
    return (t1.cp>t2.cp);
};
bool sort_cpk_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.cpk)  && std::isnan(t2.cpk))  return(false);
    if(std::isnan(t1.cpk))  return(false);
    if(std::isnan(t2.cpk))  return(true);
    return (t1.cpk<t2.cpk);
};
bool sort_cpk_down 	(xTest t1, xTest t2) {
    if(std::isnan(t1.cpk)  && std::isnan(t2.cpk))  return(false);
    if(std::isnan(t1.cpk))  return(true);
    if(std::isnan(t2.cpk))  return(false);
    return (t1.cpk>t2.cpk);
};
bool sort_std_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.std)  && std::isnan(t2.std))  return(false);
    if(std::isnan(t1.std))  return(false);
    if(std::isnan(t2.std))  return(true);
    return (t1.std<t2.std);
};
bool sort_std_down 	(xTest t1, xTest t2) {
    if(std::isnan(t1.std)  && std::isnan(t2.std))  return(false);
    if(std::isnan(t1.std))  return(true);
    if(std::isnan(t2.std))  return(false);
    return (t1.std>t2.std);
};
bool sort_range_up 	(xTest t1, xTest t2) {
    if(std::isnan(t1.range)&& std::isnan(t2.range))return(false);
    if(std::isnan(t1.range))return(false);
    if(std::isnan(t2.range))return(true);
    return (t1.range<t2.range);
};
bool sort_range_down(xTest t1, xTest t2) {
    if(std::isnan(t1.range)&& std::isnan(t2.range))return(false);
    if(std::isnan(t1.range))return(true);
    if(std::isnan(t2.range))return(false);
    return (t1.range>t2.range);
};

bool sort_tnum_up 	(xTest t1, xTest t2) {
    return (t1.tnum<t2.tnum);
};
bool sort_tnum_down (xTest t1, xTest t2) {
    return (t1.tnum>t2.tnum);
};
bool sort_tname_up 	(xTest t1, xTest t2) {
    return (t1.tname<t2.tname);
};
bool sort_tname_down(xTest t1, xTest t2) {
    return (t1.tname>t2.tname);
};
bool sort_index_up 	(xTest t1, xTest t2) {
    return (t1.index<t2.index);
};
bool sort_index_down(xTest t1, xTest t2) {
    return (t1.index>t2.index);
};
bool sort_fail_up 	(xTest t1, xTest t2) {
    return (t1.failCount<t2.failCount);
};
bool sort_fail_down (xTest t1, xTest t2) {
    return (t1.failCount>t2.failCount);
};
bool sort_unit_up 	(xTest t1, xTest t2) {
    return (t1.units<t2.units);
};
bool sort_unit_down (xTest t1, xTest t2) {
    return (t1.units>t2.units);
};
bool sort_runs_up     (xTest t1, xTest t2) {
    return (t1.GetRuns()<t2.GetRuns());
};
bool sort_runs_down (xTest t1, xTest t2) {
    return (t1.GetRuns()>t2.GetRuns());
}; 



bool xSite::s_site_debug = false;

xSite::xSite()
{
    tests.clear();
    tnum_index_map.clear();
    num_name_index_map.clear();
    num_tests =0;
    current_sorted_method = COL_NONE;
    m_site_number = 0;
    m_numRuns = 0;
}

xSite::~xSite()
{
    tests.clear();
    tnum_index_map.clear();
    num_name_index_map.clear();
}

xTest* xSite::AddTest(const xTest &thetest)
{
    unsigned int idx;

    tests.push_back(thetest);
    num_tests = tests.size();
    idx = num_tests -1;

    tnum_index_map.insert ( pair<unsigned int,unsigned int>(thetest.tnum,idx) );	//Map it

    SiteNumName the_num_name;
    the_num_name.test_num = thetest.tnum;
    the_num_name.test_name = thetest.tname;
    num_name_index_map.insert(pair<SiteNumName, unsigned int>(the_num_name, idx));

    return(&tests[idx]);
}

//Search for a test and return a pointer to it
//if test isnt found, return null pointer
//NOTE: If you change the logic used in this routine, also change the logic in xTestProgram::GetGlobalTestIndex
xTest* xSite::GetTestByNumName(const unsigned int &tnum, const string &tname, const unsigned char &merge_dupes)
{
    //First find the number of tests with the same tnum
    unsigned int tnumcount = 0;
    unsigned int idx = 0;

    pair<multimap<unsigned int,unsigned int>::iterator,multimap<unsigned int,unsigned int>::iterator>  tnum_iterator_range;
    multimap<unsigned int, unsigned int>::iterator tnum_iterator;
    multimap<string, unsigned int>::iterator tname_iterator;

    tnumcount = tnum_index_map.count(tnum);
    // NEW_DEBUG printf("There are %lu tests with TNUM = %lu on site %u\n", tnumcount, tnum, m_site_number);

    if(tnumcount)	//If the test exists we'll have at least one instance of the test number
    {
        tnum_iterator_range = tnum_index_map.equal_range(tnum);
        if(merge_dupes)		//If we are merging duplicates, then we dont care about the test name. Just combine everything
        {   
            // NEW_DEBUG printf("		-->Merging Duplicates!\n");
            //Pick the first one. There should only be one, but in the event that someone changes merge dupes in the middle of a read
            //	we need to pick one,which will be the first one

            tnum_iterator = tnum_iterator_range.first;
            idx = (*tnum_iterator).second; //The index to the test we need

            // NEW_DEBUG printf("		--> Test Found at Test Index = %lu\n", idx);

            return(&tests[idx]);

        } else
        {
            // NEW_DEBUG printf("		-->Not Merging Duplicates!\n");
            unsigned int count;
            SiteNumName the_num_name;
            the_num_name.test_name = tname;
            the_num_name.test_num = tnum;
            count = num_name_index_map.count(the_num_name);
//	printf("	Not merge count %lu    Tnum  %lu    Tname %s    Index %lu\n", count, the_num_name.test_num, the_num_name.test_name.c_str(), num_name_index_map[the_num_name]);
            if(count)
            {
                return(&tests[num_name_index_map[the_num_name]]);
            }
        }
    }

    // NEW_DEBUG printf("Test %lu doesnt exist, returning NULL ptr\n", tnum);
    return(NULL);
}


xTest* xSite::GetTestByIndex(const unsigned int &idx)
{
    if(idx<tests.size())
        return(&tests[idx]);
    else
        return(NULL);
}

void xSite:: SortTests(const int &methods, const sort_direction &direction)
{
    unsigned int i;
    xTest *TheTest;

//TODO: If the current_sorted_method is equivalent to methods, and the direction is the opposite
//Then simply do a reverse rather than a sort, this should be faster.
    //Do the sort
    switch(methods)
    {
    case COL_MIN:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_min_up);
        else
            sort(tests.begin(), tests.end(), sort_min_down);
        break;
    case COL_MAX:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_max_up);
        else
            sort(tests.begin(), tests.end(), sort_max_down);
        break;
    case COL_CP:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_cp_up);
        else
            sort(tests.begin(), tests.end(), sort_cp_down);
        break;
    case COL_CPK:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_cpk_up);
        else
            sort(tests.begin(), tests.end(), sort_cpk_down);
        break;
    case COL_STD:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_std_up);
        else
            sort(tests.begin(), tests.end(), sort_std_down);
        break;
    case COL_MEAN:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_mean_up);
        else
            sort(tests.begin(), tests.end(), sort_mean_down);
        break;
    case COL_RANGE:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_range_up);
        else
            sort(tests.begin(), tests.end(), sort_range_down);
        break;

    case COL_TNUM:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_tnum_up);
        else
            sort(tests.begin(), tests.end(), sort_tnum_down);
        break;
    case COL_INDEX:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_index_up);
        else
            sort(tests.begin(), tests.end(), sort_index_down);
        break;
    case COL_TNAME:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_tname_up);
        else
            sort(tests.begin(), tests.end(), sort_tname_down);
        break;
    case COL_LLIM:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_llim_up);
        else
            sort(tests.begin(), tests.end(), sort_llim_down);
        break;
    case COL_HLIM:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_ulim_up);
        else
            sort(tests.begin(), tests.end(), sort_ulim_down);
        break;
	case COL_RUNS:
		if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_runs_up);
        else
            sort(tests.begin(), tests.end(), sort_runs_down);
        break;
    case COL_FAILS:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_fail_up);
        else
            sort(tests.begin(), tests.end(), sort_fail_down);
        break;
    case COL_UNITS:
        if (direction == SORT_UP)
            sort(tests.begin(), tests.end(), sort_unit_up);
        else
            sort(tests.begin(), tests.end(), sort_unit_down);
        break;
    default:
        break;
    }

    //Re-build the maps
    current_sorted_method = methods;
    tnum_index_map.clear();
    num_name_index_map.clear();

    SiteNumName the_num_name;

    for(i=0; i<num_tests; i++)
    {
        TheTest = GetTestByIndex(i);
        tnum_index_map.insert ( pair<unsigned int,unsigned int>(TheTest->tnum,i) );
        the_num_name.test_num = TheTest->tnum;
        the_num_name.test_name = TheTest->tname;
        num_name_index_map.insert( pair<SiteNumName, unsigned int>(the_num_name, i));
    }

}


// Did the site execute for the given run number?
bool xSite::GetSiteValidRun(const unsigned int &runNum)
{
    // Check if the run is out-of-bounds
    if (runNum == 0)
        return (false);

    if ((runNum > m_partID.size()) || m_partID[runNum-1] == "")
        return (false);
    else
        return (true);
}


short xSite::GetWaferX(const unsigned int &runNum)
{
    if (runNum > m_waferX.size())
        return -32768;

    return m_waferX[runNum-1];
}


short xSite::GetWaferY(const unsigned int &runNum)
{
    if (runNum > m_waferY.size())
        return -32768;

    return m_waferY[runNum-1];
}


unsigned short xSite::GetSWBin(const unsigned int &runNum)
{
    if (runNum > m_SWBin.size())
        return 65535;

    return m_SWBin[runNum-1];
}


unsigned short xSite::GetHWBin(const unsigned int &runNum)
{
    if (runNum > m_HWBin.size())
        return 65535;

    return m_HWBin[runNum-1];
}


unsigned int  xSite::GetTestTime(const unsigned int &runNum)
{
    if (runNum > m_testTime.size())
        return 0;

    return m_testTime[runNum-1];
}


std::string xSite::GetPartID(const unsigned int &runNum)
{
    if (runNum > m_partID.size())
        return "";

    return m_partID[runNum-1];
}


