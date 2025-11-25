//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// DlogTestInfo.cxx 
//
//    Defines class for maintaining per-test summary statistics
//
// History:
//    2004-08-23  zim  Created.
//
///////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <dlog/EV_TestBlock.hxx>
#include <dlog/EV_TestColDlog.hxx>
#include <math.h>

// solaris doesn't have the function isinf() defined in it's libraries.


// Static member definitions...
TestSummaryTable DlogTestInfo::test_summary_records;
boolean DlogTestInfo::test_summary_enabled = FALSE;
boolean DlogTestInfo::duplicate_ids_found = FALSE;
boolean DlogTestInfo::testid_error_checking_enabled = TRUE;


// datalog control class that reads config file
boolean datalog_control_config::read_config(const char* file_name, const char* section)
{
	CfgProfile cfg;
	cfg.Verbose(TR_DEBUG(DIAG_DATALOG, BIT_0, FALSE));
	cfg.Open(file_name);
	file_was_read_ = cfg.IsOpen();
	cfg.SetSection(section);
	tsr_summaries_enabled(cfg.GetBool("tsr_summaries_enabled", FALSE));
	force_summary_by_site(cfg.GetBool("force_summary_by_site", FALSE));
	final_summary_show_redundant(cfg.GetBool("final_summary_show_redundant", FALSE));
        output_text_fails_only(cfg.GetBool("output_text_fails_only", TRUE));
        prr_testt_perpart_disabled(cfg.GetBool("prr_testt_perpart_disabled", FALSE));
	return file_was_read_;
}

// static instance
datalog_control_config datalog_control_config_instance;
datalog_control_config& datalog_control()
{
	return datalog_control_config_instance;
}


// identifiers for TSR summary records
const int tsr_summary_rec_head = 255;
const int tsr_summary_rec_site = 255;


void DlogTestInfo::
DebugDump ()
{
    struct TestSummaryData *entry = NULL;
    TSR_record_t *TSR = NULL;

    fprintf (stderr, "\n\nDlogTestInfo:\n");
    fprintf (stderr, "\n    test_summary_enabled:          %s", test_summary_enabled ? "TRUE" : "FALSE");
    fprintf (stderr, "\n    duplicate_ids_found:           %s", duplicate_ids_found ? "TRUE" : "FALSE");
    fprintf (stderr, "\n    testid_error_checking_enabled: %s\n", testid_error_checking_enabled ? "TRUE" : "FALSE");

    entry = test_summary_records.iterate();
    while (entry != NULL)
    {
        TSR = entry->getRecord();
        fprintf (stderr, "\n    Entry [%s]", entry->getKey());
        fprintf (stderr, "\n        valid_record: %s,    duplicate_id: %s",
                 entry->getValidRecord() ? "TRUE" : "FALSE",
                 entry->getDuplicateId() ? "TRUE" : "FALSE");
        if (TSR)
            fprintf (stderr, "\n        test_num: %-10d, test_nam [%s]",
                     TSR->test_num, TSR->test_nam);//32_to_64 porting
        else
            fprintf(stderr, "\n         TSR pointer is NULL!");

        entry = test_summary_records.next();
    }
}

// Class constructor for hash table element objects...
TestSummaryData::
TestSummaryData (TEXT *key, TSR_record_t *record)
       : LL_ENTRY(),
         keystr( NULL ),
         rptr( NULL )
{
    keystr = strdup(key);
    rptr = record;
    duplicate_id = FALSE;
    valid_record = FALSE;
}

// Applies the status of the CollectTestSummaryInfo expression.
// The TSR data collection will be disabled until this routine is called to set the current status.
void DlogTestInfo::
Initialize()
{
  // Status of the CollectTestSummaryInfo expression
  test_summary_enabled = EV_CURTP->GetCollectTestSummaryInfo();
}

// For updating parametric test stats per site...
void DlogTestInfo::
UpdateSummaryRecord(unsigned char site, const char* test,
                    unsigned short numvals,
                    boolean *TestStatus, float *TestValues,  int32 pin_def, 
                    boolean immed, char* test_block, char* test_column,
                    ev_TestId* testid)
{
    if (!test_summary_enabled)
        return;

    char key[16] = "";
    boolean single = (numvals == 1);

    char test_txt[MAX_CN_LEN+1] = "";
    GetTestDescription(test_txt, test, single, pin_def, immed, test_block, test_column);

    TestSummaryData *found_TestData = NULL;
    TSR_record_t *TSR_record_ptr;
    
    unsigned int TestNum;
    DlogTestId TestId;

    if(immed || !testid)
	TestId = (DlogTestId) EV_CURTP->GetTestIdObj();
    else
	TestId = (DlogTestId) *testid;

    TestNum = TestId.GetTestIdInt(TRUE);
    int head = EV_CURTP->GetHead() + 1;

    // run loop once to process the TSR, and if TSR summaries are enabled, run it
    // again with the appropriate head/site (see bottom of loop)
    for (boolean do_tsr_summary = datalog_control().tsr_summaries_enabled();;)
    {
    	snprintf(key, sizeof(key), "%012u@%02u", TestNum, site);//32_to_64 porting

    	if (!(found_TestData = test_summary_records.lookup(key)))
    	{
	    // This TSR isn't in the hash table
	    //  - Create and initialize the record...
	    TSR_record_ptr =  new TSR_record_t;
	    memset( TSR_record_ptr, 0, sizeof( TSR_record_t ));

	    TSR_record_ptr->rec_typ = 10;
	    TSR_record_ptr->rec_sub = 30;
	    TSR_record_ptr->head_num = head;
	    TSR_record_ptr->site_num = site;
	    TSR_record_ptr->test_num = TestNum;

	    // Now create the table data struct and add it to the table...
	    found_TestData = new TestSummaryData(key, TSR_record_ptr);
	    test_summary_records.add(key, found_TestData);
	    TSR_record_ptr = found_TestData->getRecord();
    	}
    	else
    	{
	    TSR_record_ptr = found_TestData->getRecord();

	    if (GetTestIdErrorChecking() && found_TestData->getValidRecord())
            	CheckDuplicateTestnums(test_txt, found_TestData);
    	}

    	if (!found_TestData->getValidRecord())
    	{
	    TSR_record_ptr->test_typ = single ? 'P' : 'M';
	    TSR_record_ptr->exec_cnt = 0;
	    TSR_record_ptr->fail_cnt = 0;
	    TSR_record_ptr->alrm_cnt = NOPARTCNT;
	    strncpy(TSR_record_ptr->test_nam, test_txt, MAX_CN_LEN);
	    strcpy(TSR_record_ptr->seq_name, "");
	    strcpy(TSR_record_ptr->test_lbl, "");
	    TSR_record_ptr->opt_flag = TSR_RESERVED_BIT_7 + TSR_RESERVED_BIT_6
		+ TSR_RESERVED_BIT_3 + TEST_TIM_INVALID
		+ TEST_MAX_INVALID + TEST_MIN_INVALID
		+ TST_SQRS_INVALID + TST_SUMS_INVALID;
	    TSR_record_ptr->test_tim = 0;
	    TSR_record_ptr->test_min = 0;
	    TSR_record_ptr->test_max = 0;
	    TSR_record_ptr->tst_sums = 0;
	    TSR_record_ptr->tst_sqrs = 0;
    	}

    	// Now update the record...
    	for (int i = 0; i < numvals; i++)
    	{
	    boolean status = *(TestStatus + i);
	    float value = *(TestValues + i);

	    TSR_record_ptr->exec_cnt++;
	    if (!status)
		TSR_record_ptr->fail_cnt++;

	    // If value is not a valid number then don't update statistics.
	    if ((value != TR_NO_FLOAT) && (value != BAD_FLOAT_NUMBER) && !isnan(value) && !isinf(value))
	    {
		// reset the invalid flags for the statistics when we get valid data.
		if (TSR_record_ptr->opt_flag & TEST_MIN_INVALID) {
		    TSR_record_ptr->test_min = value;
		    TSR_record_ptr->test_max = value;
		    TSR_record_ptr->opt_flag -= (TEST_MIN_INVALID + TEST_MAX_INVALID
						 + TST_SQRS_INVALID + TST_SUMS_INVALID);
		}
		else {
		    if (value < TSR_record_ptr->test_min) {
			TSR_record_ptr->test_min = value;
		    }
		    if (value > TSR_record_ptr->test_max) {
			TSR_record_ptr->test_max = value;
		    }
		}
			
		TSR_record_ptr->tst_sums += value;
		TSR_record_ptr->tst_sqrs += (value * value);
	    }
    	}
        found_TestData->setValidRecord(TRUE);

	if (!do_tsr_summary) { break; }
	// repeat loop once to create/update test synopsis record (TSR) summary
	do_tsr_summary = FALSE;
	head = tsr_summary_rec_head;
	site = tsr_summary_rec_site;
    }
}    

void DlogTestInfo::
ClearSummaryRecords()
{
    struct TestSummaryData *entry = NULL;
    TSR_record_t *TSR_record_ptr = NULL;
    char *key = NULL;

    entry = test_summary_records.iterate();
    while (entry != NULL)
    {
        entry->setValidRecord(FALSE);
        entry->setDuplicateId(FALSE);

        TSR_record_ptr = entry->getRecord();
        if (TSR_record_ptr)
        {
            TSR_record_ptr->exec_cnt = 0;
            TSR_record_ptr->fail_cnt = 0;
            TSR_record_ptr->test_tim = 0;
            TSR_record_ptr->test_min = 0;
            TSR_record_ptr->test_max = 0;
            TSR_record_ptr->tst_sums = 0;
            TSR_record_ptr->tst_sqrs = 0;
        }
        entry = test_summary_records.next();
    }

    // Reactivate error checking for first run of next lot...
    SetTestIdErrorChecking(TRUE);
}

void DlogTestInfo::CheckDuplicateTestnums(const char *test_name, TestSummaryData *data)
{
    TSR_record_t *TSR_record_ptr = data->getRecord();

    if (!data->getDuplicateId()
        && strcmp(TSR_record_ptr->test_nam, test_name) != 0)
    {
        // Set the global duplicate ID flag...
        if (!GetDuplicateIds())
            SetDuplicateIds(TRUE);

        strcpy(TSR_record_ptr->test_nam, "<Non-unique Test Number>");
        data->setDuplicateId(TRUE);
    }
}

// Thread-safe version. Always use this for new development!
//
// Note: The immed flag defaults to TRUE and the test_block, test_column strings
//       are optional. If not passed in, the appropriate strings are queried.
//
void DlogTestInfo::
GetTestDescription(char* test_txt, const char *test, boolean single_val, \
                   int32 pin_def, BOOL immed, char* test_block, char* test_column)
{
    const char *test_name = NULL;
    const char* pin_name = NULL;
  
    if (test && test[0] != '\0')
    test_name = test;

    // For old (C++TestTool) tests, always append the active test object name and column.
    // This auto-append is optional for CadenceTestMethods/new TestTool, and is controlled
    // in the dlog setup dialog.
    if (EV_CURTP->GetDlogAllTestDescInfo())
    {
        safeptrcpy(test_txt, EV_NS(test_name), MAX_CN_LEN+1);
        safeptrcat(test_txt, DFLT_TEST_TXT_DELIMITER, MAX_CN_LEN+1);

        // First, cat the name of the test block
        if (immed)
          safeptrcat(test_txt, \
                     EV_NS(test_block ? test_block : EV_TestBlock::GetLastTestObjectName()), \
                     MAX_CN_LEN+1);
        else
          safeptrcat(test_txt, \
                     EV_NS(test_block ? test_block : EV_TestBlock::GetActiveTestObjectName()), \
                     MAX_CN_LEN+1);

        safeptrcat(test_txt, DFLT_TEST_TXT_DELIMITER, MAX_CN_LEN+1);

        // Second, cat the name of the test column
        if (immed)
          safeptrcat(test_txt, \
                     EV_NS(test_column ? test_column : EV_TestColDlog::GetLastColTitle()), \
                     MAX_CN_LEN+1);
        else
          safeptrcat(test_txt, \
                     EV_NS(test_column ? test_column : EV_TestColDlog::GetActiveColTitle()), \
                     MAX_CN_LEN+1);
    }
    else
    {
        // User did not request the auto-append for CTM capable test tool. 
        // Just use the user's test_txt... 
        safeptrcpy(test_txt, EV_NS(test), MAX_CN_LEN+1);
    }

    // For single pin parametric records (PTRs) we append the pin name to the test_txt...
    if (single_val)
    {        
        // This is always here because it tells the datalogger whether we have a 
        // pin name or not...
        safeptrcat(test_txt, DFLT_TEST_TXT_DELIMITER, MAX_CN_LEN+1);
        
        // If pin is valid
        if ((pin_def >= 0) && (pin_def < EV_GROUP_INVALID))
        {
            // NOTE: This auto pin name append will cause semaphore access problems if executed
            // in the background.
            if (immed)
                safeptrcat(test_txt, EV_NS(evR_get_pin_name(pin_def)), MAX_CN_LEN+1);       
            else
            {
                // Background... use the pre-cached copy of the pin names.
                int32 len = strlen(test_txt);
                char* buf = test_txt + len;
                evR_get_cached_pin_name(pin_def, buf, MAX_CN_LEN - len);
            }
        }
    }
}

