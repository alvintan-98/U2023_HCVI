/////////////////////////////////////////////////////////////////////////////
// Name:        rts_test_program.cpp
// Purpose:     Test program class (top-level interface)
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef TEST_PROGRAM_H_
#include "rts_test_program.h"
#endif
#ifndef TIMER_H_DEF
#endif

#include <algorithm>
#include <cstdio>
#include <cstring>


bool sort_sites(sIDX s1, sIDX s2) {
    return (s1.site_num<s2.site_num);
};

xTestProgram::xTestProgram()
{
    num_end_of_tests = 0;

    m_numsites = 0;
    sitelist.clear();
    sitelist_numeric.clear();

    master_site = 0;
    m_sites.clear();

    global_tnum_index_map.clear();
    global_numname_index_map.clear();
    row_to_test_map.clear();
    row_to_test_filtermap.clear();
    test_to_row_map.clear();
    test_to_row_filtermap.clear();

    m_use_filtermap 	= false;

    setup_time 		= "";
    start_time 		= "";
    lot_id 			= "";
    sublot_id 		= "";
    part_type 		= "";
    prog_name 		= "";
    tester_type 	= "";
    workstation_name= "";
    os_type 		= "";
    os_ver 			= "";

    sorting_tests 	= false;
    ran_realtime  	= false;
    m_merge_dupes 	= 1;
    num_runs    	= 0;

    m_mpr_type 		= MPR_PHYSICAL;		// LTXC standard
    
    // Set all debug flags false
    m_mpr_debug		= false;
    m_mir_debug		= false;
    m_pmr_debug		= false;
    m_stdf_debug	= false;
    m_speed_tests_debug = false;
    m_wafer_debug   = false;
}


xTestProgram::~xTestProgram()
{
    if (GetStdfDebug()) printf("Destroying Test Program!!!!!!!\n");
    sitelist.clear();
    m_sites.clear();
    global_tnum_index_map.clear();
    global_numname_index_map.clear();
    row_to_test_map.clear();
    row_to_test_filtermap.clear();
    test_to_row_map.clear();
    test_to_row_filtermap.clear();
    sitelist_numeric.clear();
    m_stdf_struct_per_run.clear();
}


void xTestProgram::Cleanup()
{
    //int sts = STS_OK;

    /*sts =*/ ClearSites();

    global_tnum_index_map.clear();
    global_numname_index_map.clear();
    row_to_test_map.clear();
    row_to_test_filtermap.clear();
    test_to_row_map.clear();
    test_to_row_filtermap.clear();
    m_stdf_struct_per_run.clear();

    m_use_filtermap = false;

    num_end_of_tests = 0;
    m_numsites = 0;

    setup_time 	= "";
    start_time 	= "";
    lot_id 		= "";
    sublot_id 	= "";
    part_type 	= "";
    prog_name 	= "";
    tester_type 	= "";
    workstation_name = "";
    os_type 	= "";
    os_ver 		= "";

    //~ m_merge_dupes = 1;  RM 12/11/2011
    num_runs    = 0;

    ran_realtime = false;
}


//Find the max number of runs across all tests on all m_sites
unsigned int xTestProgram::GetNumRunsMax()
{
    unsigned int i;
    unsigned int num_testz = 0;
    unsigned int j = 0;
    xSite *TheSite = NULL;
    xTest *TheTest = NULL;
    unsigned int max_runs = 0;

    // Check error condition
    if (m_numsites == 0)
        return(0);

    for(i=0; i<m_numsites-1; i++)
    {
        TheSite = GetSiteRefByNumericOrder(i);
        if(TheSite)
        {
            num_testz=TheSite->GetNumTests();
            for(j=0; j<num_testz; j++)
            {
                TheTest = TheSite->GetTestByIndex(j);
                if(TheTest)
                {
                    if(TheTest->GetRuns() > max_runs)
                        max_runs = TheTest->GetRuns();
                }
                TheTest = NULL;
            }
        }
        TheSite=NULL;
    }
    return(max_runs);
}


int	xTestProgram::ClearSites()	//Clear out all site data and initialize
{
    num_end_of_tests = 0;
    m_numsites = 0;
    sitelist.clear();
    sitelist_numeric.clear();
    master_site = 0;
    num_end_of_tests = 0;
    num_runs = 0;

    m_sites.clear();

    return(STS_OK);
}


unsigned int xTestProgram::AddSite(unsigned int site_num)
{
    unsigned int idx;

    if(!sitelist.count(site_num))	//Site doesnt exits, adding it
    {
        xSite newsite;

        newsite.SetSiteNum(site_num);
        m_sites.push_back(newsite);
        idx = m_sites.size();
        m_numsites = idx;
        idx--;

        sitelist.insert ( pair<unsigned int,unsigned int>(site_num,idx) );	//Map it: Site Number to index

        //Keep a numerical order map
        unsigned int i;
        sIDX tempsiteidx;
        vector <sIDX> the_list;

        xSite *TempSite;
        for(i = 0; i<m_numsites; i++)
        {
            TempSite = &m_sites[i];
            tempsiteidx.site_num = TempSite->GetSiteNum();
            tempsiteidx.site_idx = i;
            the_list.push_back(tempsiteidx);
        }
        sort(the_list.begin(), the_list.end(), sort_sites);
        sitelist_numeric.clear();
        for(i = 0; i<m_numsites; i++)
        {
            sitelist_numeric.insert ( pair<unsigned int,unsigned int>(i,the_list[i].site_idx) );	//Map it: Site Number to index
        }
    }
    else
    {
        idx = sitelist.find(site_num)->second;
    }

    return(idx);
}


// Return max number of tests across all m_sites
//TODO:Alternatively we could just look at the size of the global test list.....
unsigned int xTestProgram::GetNumTests()
{
    xSite *temp_site;
    unsigned int numtests;
    unsigned int max_tests = 0;
    unsigned int i, sitez;

    sitez = this->GetNumSites();

    for(i = 0; i < sitez; i++)
    {
        temp_site = this->GetSiteRef(i);
        numtests = temp_site->GetNumTests();
        if (numtests > max_tests)
            max_tests = numtests;
    }
    return max_tests;
}


/*
 * NOTE: It is important that the rules Followed here regarding merging duplicate tests follow the
 * exact same rules used in the GetTestByNumName function of the stdf class. This is essentially a cut and paste here
 */
unsigned int xTestProgram::GetGlobalTestIndex(unsigned int tnum, string tname, unsigned char merge_dupes)
{
    //First find the number of tests with the same tnum
    unsigned int tnumcount = 0;
    unsigned int idx = 0;

    pair<multimap<unsigned int,unsigned int>::iterator,multimap<unsigned int,unsigned int>::iterator>  tnum_iterator_range;
    multimap<unsigned int, unsigned int>::iterator tnum_iterator;
    multimap<string, unsigned int>::iterator tname_iterator;

    tnumcount = global_tnum_index_map.count(tnum);
    if (GetStdfDebug()) printf("There are %u tests with TNUM = %u in the global list\n", tnumcount, tnum);

    if(tnumcount)	//If the test exists we'll have at least one instance of the test number
    {
        tnum_iterator_range = global_tnum_index_map.equal_range(tnum);
        if(merge_dupes) //If we are merging duplicates, then we dont care about the test name. Just combine everything
        {   										 
            //Pick the first one. There should only be one, but in the event that someone changes merge dupes in the middle of a read
            //	we need to pick one,which will be the first one
            tnum_iterator = tnum_iterator_range.first;
            idx = (*tnum_iterator).second; //The index to the test we need

            return(idx);

        } else
        {
            unsigned int count;
            num_name the_num_name;
            the_num_name.test_name = tname;
            the_num_name.test_num = tnum;
            unsigned int saved_index;
            count = global_numname_index_map.count(the_num_name);

            if(count)
            {
                return(global_numname_index_map[the_num_name]);
            }
        }
    }

    global_tnum_index_map.size()<global_numname_index_map.size()?idx=global_numname_index_map.size():idx=global_tnum_index_map.size();


    global_tnum_index_map.insert(pair<unsigned int,unsigned int>(tnum, idx));

    num_name the_num_name;
    the_num_name.test_name = tname;
    the_num_name.test_num = tnum;
    global_numname_index_map.insert(pair<num_name,unsigned int>(the_num_name, idx));

    return(idx);

}


/*
 * Get a site pointer with the sites ordered in numerical order, starting at zero.
 * This way the "site" pulldown box makes sense.
 */
unsigned int xTestProgram::GetHighestSiteNumber()
{
    int		num_sites;
    xSite  *site_ptr=NULL;

    num_sites	= GetNumSites(); 							// includes ALL_SITES data at the end
    site_ptr 	= GetSiteRefByNumericOrder(num_sites-2);	// Get a pointer to the last site
    if (site_ptr)
        return(site_ptr->GetSiteNum());
    else
        return(0);
}


/*
 * Get a site pointer with the sites ordered in numerical order, starting at zero.
 * This way the "site" pulldown box makes sense.
 */
xSite *xTestProgram::GetSiteRefByNumericOrder(unsigned int idx)
{
    if(idx < m_numsites)
    {
        return(&m_sites[sitelist_numeric[idx]]);
    }
    else
        return(NULL);

}


/*
 * Get a site pointer by passing in an actual site number.
 * Returns:  xSite pointer if the site_num was found
 * 			 NULL if the site_num was not found
 */
xSite *xTestProgram::GetSiteRefBySiteNumber(unsigned int site_num)
{
    bool	site_found;
    int		site_idx, num_sites, this_site;
    xSite  *site_ptr=NULL;

    num_sites	= GetNumSites(); // includes ALL_SITES data at the end
    site_found	= false;

    for(site_idx=0; site_idx < num_sites; site_idx++)
    {
        site_ptr = GetSiteRefByNumericOrder(site_idx);	// Get a pointer to the site
        if (site_ptr != NULL)  // This site has data in it, otherwise skip it
        {
            // Get numerical site number
            this_site      = site_ptr->GetSiteNum();
            if (this_site == site_num) {
                site_found = true;
                break;
            }
        }
    }
    if (site_found)
        return(site_ptr);
    else
        return(NULL);
}


int xTestProgram::SortTestsOnSite(unsigned int site_idx, int method, sort_direction direction)
{
    xSite *the_site = GetSiteRefByNumericOrder(site_idx);
    xTest *the_test = NULL;
    unsigned int i = 0;
    unsigned int idx = 0;
    unsigned int j = 0;
    num_name the_num_name;

    if(the_site == NULL)
    {
        return(SITE_NOT_FOUND);
    }
    the_site->SortTests(method, direction);
    master_site = the_site->GetSiteNum();

    //Now Build up the master list
    //1: Clear the map
    //2: Go through each site, starting at the current site (the sorted site)
    //3: Loop through each test and add to the map if it doesn't exist
    row_to_test_map.clear();
    row_to_test_filtermap.clear(); //Going to clear the filtered version because the sort is no longer valid

    map <num_name, unsigned int>::iterator alltests_iterator;

    test_to_row_map.clear();
    test_to_row_filtermap.clear();

    //Build the map for the sorted site
    for(i=0; i<the_site->GetNumTests(); i++)
    {
        the_test = the_site->GetTestByIndex(i);
        if(the_test != NULL)
        {
            the_num_name.test_num  = the_test->tnum;
            the_num_name.test_name = the_test->tname;

            idx = test_to_row_map.size();
            test_to_row_map.insert(pair<num_name, unsigned int>(the_num_name, idx));
        }
    }

    //Now do the rest of the m_sites
    for(j=0; j<GetNumSites(); j++)
    {
        if(j!=site_idx)		//Dont do the already sorted site
        {
            the_site =  GetSiteRefByNumericOrder(j);
            for(i=0; i < the_site->GetNumTests(); i++)	//Loop through all the tests on this site
            {
                the_test = the_site->GetTestByIndex(i);
                if(the_test != NULL)
                {
                    the_num_name.test_num  = the_test->tnum;
                    the_num_name.test_name = the_test->tname;

                    idx = test_to_row_map.size();
                    test_to_row_map.insert(pair<num_name, unsigned int>(the_num_name, idx));
                }
            }
        }
    }

    //Now build the final map
    for(alltests_iterator = test_to_row_map.begin(); alltests_iterator!=test_to_row_map.end(); alltests_iterator++)
    {
        row_to_test_map.insert(pair<unsigned int, num_name>(alltests_iterator->second, alltests_iterator->first));
    }

    return(STS_OK);
}


/*
 * Get the test pointer via a row and site index.
 * row:       Index to a row in the gui table (zero based)
 * site_idx:  Index to the compressed site list (zero based).  Not the same as a site number.
 * Returns:   Pointer to the xTest class
 */
xTest *xTestProgram::GetTestByRowAndSiteIdx(const unsigned int &row, const unsigned int &site_idx)
{
    xSite *the_site = GetSiteRefByNumericOrder(site_idx);
    xTest *the_test = NULL;
    num_name the_num_name;
    unsigned int num_instances = 0;

    if (the_site) {
        if(m_use_filtermap)
            num_instances = row_to_test_filtermap.count(row);
        else
            num_instances = row_to_test_map.count(row);

        if(num_instances)
        {
            if(m_use_filtermap)
                the_num_name = row_to_test_filtermap[row];
            else
                the_num_name = row_to_test_map[row];

            the_test = the_site->GetTestByNumName(the_num_name.test_num, the_num_name.test_name, m_merge_dupes);

            return(the_test);
        }
        else
        {
            return(NULL);
        }
    }
    else
        return (NULL);
}


unsigned int xTestProgram::GetRowByTest(unsigned int test_num, string test_name)
{
    num_name the_num_name;
    unsigned int num_instances = 0;
    unsigned int the_row = 0;

    the_num_name.test_num  = test_num;
    the_num_name.test_name = test_name;

    if(m_use_filtermap)
        num_instances = test_to_row_filtermap.count(the_num_name);
    else
        num_instances = test_to_row_map.count(the_num_name);

    if(num_instances)
    {
        if(m_use_filtermap)
            the_row = test_to_row_filtermap[the_num_name];
        else
            the_row = test_to_row_map[the_num_name];
        return(the_row);
    }
    else
    {
        return(0);
    }

    return (0);
}


/*
 * This function applies a test number / test name filter to the test list
 *
 * Inputs:
 * pairs  = Holds test range pairs inside the filter_pair class
 * tnames = Holds sequence of test name sub-strings for matching
 *
 * Returns: number of matches  = if there were no errors
 * 			a negative number  = if there was an error
 */
signed int xTestProgram::SetTestFilter(vector <FilterPair> pairs, vector <string> tnames)
{
    unsigned int num_pairs = 0;
    unsigned int i = 0;
    unsigned int test_idx = 0;
    unsigned int k = 0;
    unsigned int test_start = 0;
    unsigned int test_stop = 0;
    unsigned int site_idx;
    unsigned int idx = 0;
    xSite *the_site = NULL;
    xTest *the_test = NULL;
    num_name the_num_name;

    num_pairs = pairs.size();
    row_to_test_filtermap.clear();
    test_to_row_filtermap.clear();
    map <num_name, unsigned int>::iterator alltests_iterator;

    if(!(sitelist.count(master_site) > 0))
    {
        printf("ERROR: Site not found!\n");
        return(SITE_NOT_FOUND);
    }

    /*
     * Filter the currently sorted site first
     */
    site_idx = sitelist[master_site];
    the_site = GetSiteRef(site_idx);

    // Loop through all the tests on this site
    for(test_idx=0; test_idx < the_site->GetNumTests(); test_idx++)
    {
        the_test = the_site->GetTestByIndex(test_idx);

        if (the_test !=NULL)
        {
            // Search for tnum matches
            for(i=0; i < num_pairs; i++)
            {
                test_start = pairs[i].start;
                test_stop  = pairs[i].stop;

                if(test_stop < test_start)
                {
                    test_start = pairs[i].stop;
                    test_stop  = pairs[i].start;
                }

                if ((the_test->tnum >= test_start) && (the_test->tnum <= test_stop))
                {
                    the_num_name.test_num  = the_test->tnum;
                    the_num_name.test_name = the_test->tname;

                    idx = test_to_row_filtermap.size();
                    test_to_row_filtermap.insert(pair<num_name, unsigned int>(the_num_name, idx));
                }
            }

            // Look for (sub)string matches in test names
            for(i=0; i < tnames.size(); i++)
            {
                if (strstr(the_test->tname.c_str(), tnames[i].c_str()) != NULL)
                {
                    the_num_name.test_num  = the_test->tnum;
                    the_num_name.test_name = the_test->tname;


                    idx = test_to_row_filtermap.size();
                    test_to_row_filtermap.insert(pair<num_name, unsigned int>(the_num_name, idx));
                }
            }
        }
    }

    /*
     * Filter the remaining sites
     */
    for(k=0; k < GetNumSites(); k++)
    {
        if(k != site_idx)		//Don't do the already sorted site
        {
            the_site = GetSiteRefByNumericOrder(k);
            if(the_site == NULL)
            {
                test_to_row_filtermap.clear();
                return(SITE_NOT_FOUND);
            }

            // Loop through all the tests on this site
            for(test_idx=0; test_idx < the_site->GetNumTests(); test_idx++)
            {
                the_test = the_site->GetTestByIndex(test_idx);
                if (the_test !=NULL)
                {
                    for(i=0; i<num_pairs; i++)
                    {
                        test_start = pairs[i].start;
                        test_stop  = pairs[i].stop;

                        if (test_stop < test_start)
                        {
                            test_start = pairs[i].stop;
                            test_stop  = pairs[i].start;
                        }
                        if ((the_test->tnum >= test_start) && (the_test->tnum <= test_stop))
                        {
                            the_num_name.test_num  = the_test->tnum;
                            the_num_name.test_name = the_test->tname;

                            idx = test_to_row_filtermap.size();
                            test_to_row_filtermap.insert(pair<num_name, unsigned int>(the_num_name, idx));
                        }
                    }
                }
                // Look for (sub)string matches in test names
                for(i=0; i < tnames.size(); i++)
                {
                    if (strstr(the_test->tname.c_str(), tnames[i].c_str()) != NULL)
                    {
                        the_num_name.test_num  = the_test->tnum;
                        the_num_name.test_name = the_test->tname;

                        idx = test_to_row_filtermap.size();
                        test_to_row_filtermap.insert(pair<num_name, unsigned int>(the_num_name, idx));
                    }
                }
            }
        }
    }

    //Now build the final map
    for(alltests_iterator = test_to_row_filtermap.begin(); alltests_iterator!=test_to_row_filtermap.end(); alltests_iterator++)
    {
        row_to_test_filtermap.insert(pair<unsigned int, num_name>(alltests_iterator->second, alltests_iterator->first));
    }

    m_use_filtermap = true;
    return(idx);
}


void xTestProgram::UnsetTestFilter()
{
    m_use_filtermap = false;
}


// --------------------------------------------------------------------

/*
 * Methods to interact with STDF record count and the site list per run  RM
 */
void xTestProgram::AddStdfSiteList(const unsigned int &site, const unsigned int &runNum)
{
    if (runNum-1 < m_stdf_struct_per_run.size())
    {
        m_stdf_struct_per_run[runNum-1].site_list.push_back(site);
    }
}


// Returns the run number based on the STDF records
unsigned int xTestProgram::GetStdfRunNumber() const
{
    return m_stdf_struct_per_run.size();
}


/*
 * This method increments the stdf run number by one, which
 * increases the size of the structure
 * Initialize each variable inside
 */
void xTestProgram::IncrementStdfRunNumber()
{
    m_stdf_struct_per_run.resize(m_stdf_struct_per_run.size()+1);

    m_stdf_struct_per_run[m_stdf_struct_per_run.size()-1].fail_count = 0;

    if (m_stdf_struct_per_run.size() > 1)
        m_stdf_struct_per_run[m_stdf_struct_per_run.size()-1].stdf_record_count = m_stdf_struct_per_run[m_stdf_struct_per_run.size()-2].stdf_record_count;
    else
        m_stdf_struct_per_run[m_stdf_struct_per_run.size()-1].stdf_record_count = 0;
}


void xTestProgram::IncrementStdfRunNumberFailCount(const unsigned int &runNum)
{
    if (runNum-1 < m_stdf_struct_per_run.size())
        ++m_stdf_struct_per_run[runNum-1].fail_count;
}


