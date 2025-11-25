/////////////////////////////////////////////////////////////////////////////
// Name:        rts_correlate.cpp
// Purpose:     Correlation class to compare multiple files
// Author:      James Kondel
// Copyright:   (c) LTXC  2011
/////////////////////////////////////////////////////////////////////////////

#include "rts_correlate.h"
#include "rts_site.h"
#include <math.h>

#include <cstdio>


xTestDeltas::~xTestDeltas()
{
	
}

xTestDeltas::xTestDeltas()
{
	 delta_mean  = 0.0;
	 delta_range = 0.0;
	 delta_std   = 0.0;
	 delta_min   = 0.0;
	 delta_max   = 0.0;
	 delta_cp    = 0.0;
	 delta_cpk   = 0.0;
}
 
xSiteDeltas::xSiteDeltas()
{
	the_site = NULL;
	test_deltas.clear();
	test_id_to_index.clear();
}

xSiteDeltas::~xSiteDeltas()
{
	the_site = NULL;
	test_deltas.clear();
	test_id_to_index.clear();
}

xCorrelate::xCorrelate()
{
 	m_reference_site = NULL;
	m_correlated_sites.clear();
	m_site_id_to_index.clear();
	m_saved_ref_num_names.clear();
	m_correlated_tests = 0;
}

xCorrelate::~xCorrelate()
{
	m_reference_site = NULL;
	m_correlated_sites.clear();
	m_site_id_to_index.clear();
	m_saved_ref_num_names.clear();
	m_correlated_tests = 0;
}

void xCorrelate::SetReferenceSite(xSite *the_site)
{
	m_reference_site = the_site;
}

//void xCorrelate::AddSite(xSite *the_site, unsigned int dataset_id, string blah)
void xCorrelate::AddSite(xSite *the_site, unsigned int dataset_id, string data_name /*=""*/,
						string data_descr /*=""*/, string data_file /*=""*/)
{
	xSiteDeltas the_site_delta;
	unsigned int index_val;
	int dataset_id_exists;
	
	if(the_site == NULL)
	{
		fprintf(stderr, "ERROR! NULL Site\n");
		return;
		
	}
	
	the_site_delta.the_site = the_site;

	dataset_id_exists = m_site_id_to_index.count(dataset_id);
	if(dataset_id_exists)
	{
		fprintf(stderr, "ERROR! Dataset ID exists already. Not Adding data\n");
		return;
	}

	index_val = m_correlated_sites.size();

	// Store some text descriptions for the data
	m_data_descr.push_back(data_descr);
	m_data_file.push_back(data_file);
	m_data_name.push_back(data_name);

	m_correlated_sites.push_back(the_site_delta);
	m_site_id_to_index.insert(pair<unsigned int, unsigned int> (dataset_id, index_val));
}

/*
 *
 */
int xCorrelate::GetTestDeltas(unsigned int dataset_id, unsigned int test_id, xTestDeltas &deltas)
{
	int dataset_exists = 0;
	unsigned int dataset_index= 0;
	unsigned int test_index = 0;
	int test_exists = 0;
	xSiteDeltas *site_deltas;
	 
	dataset_exists = m_site_id_to_index.count(dataset_id);
	if(dataset_exists != 1)
	{
//		fprintf(stderr, "ERROR! Dataset not found in GetTestDeltas\n");
		return(DATA_NOT_FOUND);
	}
	
	//Ok, dataset found,   get the data
	dataset_index = m_site_id_to_index[dataset_id];
	if(dataset_index>(m_correlated_sites.size()-1))
	{
//		fprintf(stderr, "ERROR! Invalid Index\n");
		return(INVALID_INDEX);
	}
	site_deltas = &(m_correlated_sites[dataset_index]);
	
	//Now get the tests
	test_exists = site_deltas->test_id_to_index.count(test_id);
	if(test_exists != 1)
	{
//		fprintf(stderr, "ERROR! Test Doesn't Exist!\n");
		return(DATA_NOT_FOUND);	
	}
	test_index = site_deltas->test_id_to_index[test_id];
	if(test_index > (site_deltas->test_deltas.size()-1))
	{
//		fprintf(stderr, "ERROR! Invalid Index\n");
		return(INVALID_INDEX);	
	}

	deltas = (site_deltas->test_deltas[test_index]);

	//printf("%f \n", site_deltas->test_deltas[test_index].delta_mean);

	return(STS_OK);	
}


int xCorrelate::GetRefTname(unsigned int test_id, string &test_name)
{
	SiteNumName the_num_name;
	if(test_id<(m_saved_ref_num_names.size()))
	{
		the_num_name = m_saved_ref_num_names[test_id];

		test_name = the_num_name.test_name;
		return(STS_OK);
	}
	return(SOME_ERROR);
}

int xCorrelate::GetRefTnum(unsigned int test_id, unsigned int &test_num)
{
	SiteNumName the_num_name;
	if(test_id < (m_saved_ref_num_names.size()))
	{
		the_num_name = m_saved_ref_num_names[test_id];
		test_num = the_num_name.test_num;
		return(STS_OK);
	}
	return(SOME_ERROR);
}


void xCorrelate::ComputeDeltas()
{
	unsigned int t_idx, d_idx;
	unsigned int num_tests;
	unsigned int num_datasets;
	xTest *the_ref_test = NULL;
	xTest *the_compare_test = NULL;
	xSite *compare_dataset = NULL;
	xTestDeltas the_test_delta;
	unsigned int num_test_deltas;
	SiteNumName the_num_name;
	
	num_tests = m_reference_site->GetNumTests();
	m_correlated_tests = num_tests;
	num_datasets = m_correlated_sites.size();
	
	printf("Num Tests on reference site = %u\n", num_tests);
	printf("Number of Datasets to compare = %u\n", num_datasets);
	
	m_saved_ref_num_names.clear();
	
	for(d_idx=0; d_idx < num_datasets; d_idx++)
	{
		compare_dataset = m_correlated_sites[d_idx].the_site;

		for(t_idx=0; t_idx < num_tests; t_idx++)
		{
			the_ref_test = m_reference_site->GetTestByIndex(t_idx);
			if(the_ref_test == NULL)
			{
				printf("Something went horribly wrong!\n");
				break;	
			}
			
			if(d_idx == 0)
			{
				the_num_name.test_num  = the_ref_test->tnum;
				the_num_name.test_name = the_ref_test->tname;
				m_saved_ref_num_names.push_back(the_num_name);
			}
			
			the_compare_test = compare_dataset->GetTestByNumName(the_ref_test->tnum, the_ref_test->tname, 0);
			if(the_compare_test !=NULL)
			{
				the_test_delta.delta_cpk  = scaleData(unscaleData(the_ref_test->cpk, the_ref_test->common_scale) - unscaleData(the_compare_test->cpk, the_compare_test->common_scale), the_ref_test->common_scale);
				the_test_delta.delta_cp   = scaleData(unscaleData(the_ref_test->cp, the_ref_test->common_scale)  - unscaleData(the_compare_test->cp, the_compare_test->common_scale), the_ref_test->common_scale);
				the_test_delta.delta_std  = scaleData(unscaleData(the_ref_test->std, the_ref_test->common_scale) - unscaleData(the_compare_test->std, the_compare_test->common_scale), the_ref_test->common_scale);
				the_test_delta.delta_mean = scaleData(unscaleData(the_ref_test->mean, the_ref_test->common_scale)- unscaleData(the_compare_test->mean, the_compare_test->common_scale), the_ref_test->common_scale);
				the_test_delta.delta_min  = scaleData(unscaleData(the_ref_test->min, the_ref_test->common_scale) - unscaleData(the_compare_test->min, the_compare_test->common_scale), the_ref_test->common_scale);
				the_test_delta.delta_max  = scaleData(unscaleData(the_ref_test->max, the_ref_test->common_scale) - unscaleData(the_compare_test->max, the_compare_test->common_scale), the_ref_test->common_scale);
				the_test_delta.delta_range= scaleData(unscaleData(the_ref_test->range, the_ref_test->common_scale) - unscaleData(the_compare_test->range, the_compare_test->common_scale), the_ref_test->common_scale);

				num_test_deltas = m_correlated_sites[d_idx].test_deltas.size();
				m_correlated_sites[d_idx].test_id_to_index.insert(pair<unsigned int, unsigned int> (t_idx, num_test_deltas));
				m_correlated_sites[d_idx].test_deltas.push_back(the_test_delta);
			}
		}
	}
}

float xCorrelate::unscaleData(float data, char scale)
{
	return(data/pow(10.0, scale));
}

float xCorrelate::scaleData(float data, char scale)
{
	return(data*pow(10.0, scale));
}
