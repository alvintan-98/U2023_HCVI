#pragma once
// This include can be common include files
// for all the classes to facilitate the sharing 
// of the test information using a pointer of this structure

#define MAX_HBIN				32
#define MAX_SBIN				250
#define MAX_BIN				    130
#define MAX_TESTIO_CHAR         5000
#define NUM_SITES				16

typedef struct DataBlockProgType
{
	long m_site;
	long m_status;
	long m_hardBin;
	long m_softBin;
	unsigned long m_lotSize; // 0 disables function, > 0 sets lot size
	//  Current test time variables
	int m_curr_num_sites;
	long m_sitesUsed[NUM_SITES];
	double m_cur_testtime;

	int m_SiteOff[NUM_SITES];
	long m_SiteOffCumulative[NUM_SITES];

	long m_totalTested;					// int
	long m_directed_x;					// int
	long m_directed_y;					// int
	long m_directedCount;					// int
	long m_numPass;						// int
	long m_sitePass[NUM_SITES];			// int
	long m_numFail;						// int
	long m_siteFail[NUM_SITES];			// int
	long m_siteTested[NUM_SITES];			// int
	int m_DeviceTestedCounter;	//  This variable is used to determine when all sites are finished testing.  A value of 0 means all sites are done

	double m_avg_testtime;					// double
	double m_total_testtime;				// double
	double m_ExpectedUpdateTime;				// double

	double m_totalPassYield;
	double m_currentTestTime;

	//  Variables for binning
	bool softBinIDTextSent[MAX_SBIN]; //NUM_SITES
	bool hardBinIDTextSent[MAX_HBIN];

	long m_hard_bin_count_per_bin_per_site[MAX_HBIN][NUM_SITES];	//  Total number per hard bin per site
	long m_hard_bin_total_count_per_bin[MAX_HBIN];			//  Total number per hard bin per
	long m_hard_bin_total_passed_count_per_site[NUM_SITES];			//  Total number per hard bin per
	long m_num_hard_bin;

	int m_num_soft_bin;										//  Total number of soft bins
	long m_soft_bin_count_per_bin_per_site[MAX_SBIN][NUM_SITES];	//  Total number per soft bin per site
	long m_soft_bin_total_count_per_bin[MAX_SBIN];			//  Total number per soft bin
	long m_soft_bin_total_passed_count_per_site[NUM_SITES];			//  Total number per soft bin
	long m_soft_bin[MAX_SBIN];								//  Total number of devices per soft bin

} DataBlockProgType;