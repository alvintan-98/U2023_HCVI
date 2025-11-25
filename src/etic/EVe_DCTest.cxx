// Copyright (C) LTX Corp. 1994-2003
//               ALL RIGHTS RESERVED
//
// Author: Sandeep Sharma// Module: EVe_DCTest.cxx
// Created: Sept 08, 2003
// Description:
//
// History:
//    09-08-03  ss  Initial version.
//    10-08-03  glm Added validate_test_digital_dc function
//    11-03-03  ss  Updated the Datalog().
//    06-15-04  nbg split up writes to PPRNG register due to failures seen on Blade computers
//                  where multiple mode changes sent via single write to PPRNG(ie. - voltage
//                  mode and range) would result in lost data on some pins - SPR 87890.
//    02-04-05  glm Added dcref using pmu validate check
//    04-18-07  glm Added ProfilerTimer calls

#include <etic/EVe_DCTest.hxx>

#ifndef TPA
#include <ev_datalog.hxx>
#endif

#include <evIterator.hxx>
#include <rtts_macros.h>


const int num_tester_pins =  ev_LAST_AP;

#define EV_PPMU_MEASURE_DELAY  .007
#define EVr_AUTO_START_RANGE   200e-3      /* default starting current range for TR_AUTO_RANGE */
#define EVr_AUTO_DEF_VRANGE    30.0



ETIC_DEFINITIONS(EVe_DCTest);

#if !TPA
EVe_DCTest::
EVe_DCTest(Action_E action,
           EV_Pgid pin_def,
	   int averages,
	   tr_float_t delay,
	   ev_RTLS_on_off state,
	   ev_RTLS_meas_method   method,
	   ev_RTLS_expected expected,
           const ev_MinorId& minor_id,
	   const char *file,
	   unsigned32 line)
    :  EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
       Action(action),
       PinDef(pin_def),
       Averages(averages),
       Delay(delay),
       State(state),
       MeasMethod(method),
       Expect(expected),
       TestType(EVr_INVALID_UNIT),
       TCSetupNum(-1),
       TCSetupType(DC_TEST_SETUP),
       TCSetupReqDone(FALSE),
       TCSetupWaiting(FALSE),
       TPADone(FALSE),
       Pmu_Used(FALSE),
       Result(TRUE),
       num_dlog_pgid(0),
       DlogPgidDataCollected(FALSE),
       DisableVoltageClampFixes(FALSE)
{
    for (int i = 0; i < (ev_LAST_AP+1); i++){
	MeasVal[i] = 0.0;
	ResultAttr[i] = FALSE;
    }

    LogMsg[0] = '\0';	

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_DCTest);

    // TM user's simulated result for TPA server to use and return
    EVe_simulated_user_result = EVt_simulated_user_result;
    DlogOFF = FALSE;
    if (EV_CURTP -> GetDlogFilter() == EV_FILTER_OFF) { // if datalog is off
	DlogOFF = TRUE;
    }
}
#endif

const char* EVe_DCTest::
ActionStr() const {
    switch(Action) {
        case TEST:          return "TEST";
        case VALIDATE:      return "VALIDATE";
        case IS_PMU:        return "IS_PMU";
    }
    return "";
}

#if !TPA
#include <rtus_stubs.h>


void EVe_DCTest::
SetSiteResult(boolean data, ev_SiteNumber site)
{
    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            Result[lsite] = data;
        }
    }
    else
        Result[site] = data;
}

void EVe_DCTest::
SetTestType(ev_dctest_unit test_type) 
{ 
    TestType = test_type; 
}

ev_dctest_unit EVe_DCTest::
GetTestType() const 
{ 
    return TestType; 
}
    
void EVe_DCTest::
CollectDlogPgidData()
{
    num_dlog_pgid = 0; 

    for (int i = 0; i < EV_DLOG_PIN_CACHE_SIZE; i++) {
        dlog_pgid[i].pgid = EV_Pgid::NIL;
        dlog_pgid[i].lo_lim = 0.0;
        dlog_pgid[i].hi_lim = 0.0;
        dlog_pgid[i].force_val = 0.0;
        dlog_pgid[i].meas_unit = EVr_INVALID_UNIT;
        dlog_pgid[i].resource_used = 0;
        dlog_pgid[i].cached_tch = -1;
    }

    EVe_DCTest *Ptr = (EVe_DCTest *)this;
    DCTest_Dlog_Pgid setup_data;

    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    ev_SiteNumber site = 0;
    for (site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next()) { // First Iterate on site 
        evPinIterator PIter(PinDef);
        for (EV_Pgid pin = PIter.Next(); PIter.Done() == FALSE; pin = PIter.Next()) { // then iterate on each pgid
            int tc = pin.GetTCNum(site);
            Ptr->TCSetupNum = tc;  // notify TPA server which tester channel's test condition data to send

            // get the lower limit, upper limit, force value, measure unit and resource from TPA
            Ptr->Data.Receive((void *)&setup_data, sizeof (setup_data));

            if (num_dlog_pgid == 0) {
                // create the first datalog PGID
                dlog_pgid[0].pgid = pin;
                dlog_pgid[0].lo_lim = setup_data.lo_lim;
                dlog_pgid[0].hi_lim = setup_data.hi_lim;
                dlog_pgid[0].force_val = setup_data.force_val;
                dlog_pgid[0].meas_unit = setup_data.meas_unit;
                dlog_pgid[0].resource_used = setup_data.resource_used;
                Ptr->DlogPgid[tc] = pin;
                dlog_pgid[0].cached_tch = tc;
                num_dlog_pgid++;
            } 
            else {
                boolean match_found = FALSE; // same setup condition for dlog pgid
                int ii = 0;
                for (ii = 0; ii < num_dlog_pgid; ii++) {
                    if ((setup_data.lo_lim == dlog_pgid[ii].lo_lim) &&
                        (setup_data.hi_lim == dlog_pgid[ii].hi_lim) &&
                        (setup_data.force_val == dlog_pgid[ii].force_val) &&
                        (setup_data.meas_unit == dlog_pgid[ii].meas_unit) &&
                        (setup_data.resource_used == dlog_pgid[ii].resource_used)) {

                        match_found = TRUE;

                        // if datalog PGID is a single pin, get a group PGID and add the pin to the PGID
                        if (dlog_pgid[ii].pgid.IsPin()) {
                            if ((int)dlog_pgid[ii].pgid != (int)pin) {  // not the same single pin PGID
                                int this_pin = dlog_pgid[ii].pgid;
                                dlog_pgid[ii].pgid = EV_CURTP->ev_GetCachedPgid();
                                dlog_pgid[ii].pgid += this_pin;
                                dlog_pgid[ii].pgid += pin;
                                Ptr->DlogPgid[tc] = dlog_pgid[ii].pgid;
                                Ptr->DlogPgid[dlog_pgid[ii].cached_tch] = dlog_pgid[ii].pgid;
                            }
                            else {
                                dlog_pgid[ii].pgid += pin;
                                Ptr->DlogPgid[tc] = dlog_pgid[ii].pgid;
                            }
                        }
                        else {
                            Ptr->DlogPgid[tc] = dlog_pgid[ii].pgid;
                            // add the pin to the PGID if not already on the PGID
                            boolean pin_found = FALSE;
                            evPinIterator PIter2(dlog_pgid[ii].pgid);
                            for (EV_Pgid pin2 = PIter2.Next(); PIter2.Done() == FALSE; pin2 = PIter2.Next()) {
                                if ((int)pin == (int)pin2) {
                                    pin_found = TRUE;
                                    break;
                                }
                            }
                            if (!pin_found) {
                                dlog_pgid[ii].pgid += pin;
                                Ptr->DlogPgid[tc] = dlog_pgid[ii].pgid;
                            }
                        }
                        break;
                    }
                }

                if (!match_found) {  // no match of test conditions found, create a new datalog PGID
                    dlog_pgid[num_dlog_pgid].pgid = pin;
                    dlog_pgid[num_dlog_pgid].lo_lim = setup_data.lo_lim;
                    dlog_pgid[num_dlog_pgid].hi_lim = setup_data.hi_lim;
                    dlog_pgid[num_dlog_pgid].force_val = setup_data.force_val;
                    dlog_pgid[num_dlog_pgid].meas_unit = setup_data.meas_unit;
                    dlog_pgid[num_dlog_pgid].resource_used = setup_data.resource_used;
                    Ptr->DlogPgid[tc] = pin;
                    dlog_pgid[ii].cached_tch = tc;
                    num_dlog_pgid++;
                }
            }
            //	}
        }  // end of pin loop
    }

    DlogPgidDataCollected = TRUE;
}

void EVe_DCTest::
DataLog(FILE*, int mode) const
{
    if (Expect == EV_DONT_CARE) // Do not datalog
        return;
    EVe_DCTest *non_const_this = (EVe_DCTest *) this;
    
    if(Action == TEST){
        EVe_DCTest *Ptr = (EVe_DCTest *)this;
        ev_SiteNumber site = 0;
        boolean first_index = TRUE;
        boolean my_result;
        float my_value = 0.0; 

        if (!DlogPgidDataCollected)
            Ptr->CollectDlogPgidData();

	for (int dlog_indx = 0; dlog_indx < num_dlog_pgid; dlog_indx++) {// Loop thru the list of pgids and 
	                                                                 // create a datalog object of the class
	                                                                 // corresponding to the measure unit	    
	    if(LogMsg[0] == '\0'){

		switch(dlog_pgid[dlog_indx].resource_used){
		case 1:
		   strcat(Ptr->LogMsg, "PPMU");
		    break;
		case 2:
		   strcat(Ptr->LogMsg, "PMU");
		    break;
		case 3:
		   strcat(Ptr->LogMsg, "AP");
		    break;
		case 4:
		   strcat(Ptr->LogMsg, "OVI");
		    break;
		case 5:
		    strcat(Ptr->LogMsg, "VI16");
		    break;
		case 6:
		   strcat(Ptr->LogMsg, "HCOVI");
		    break;
		case 7:
		   strcat(Ptr->LogMsg, "VI16B");
		   break;		    
		default:
		    break;
		}
	    }
	    
            // The first of these test column dlogs is already created in BaseEtic:TriggerAfter()
            // Since we're looping through pgids, we'll need one for the other pins as well...
            if(!first_index)
              {
                char buffer[200];
                int col = ev_RunTime.GetTMColumn();
                if (col != -1)
                  sprintf(buffer, "%s", EV_NS(evc_RunTime::GetTestColTitle(col)));
                else sprintf(buffer, "Microflow:  %s", "");
                // SPR 161384 Klocwork memory leak
                EV_TestColDlog(buffer, col);

                // Increment the MinorId for the next pin group setup
                (ev_MinorId::NIL).Set();
              }
            else
              first_index = FALSE;

	    if (dlog_pgid[dlog_indx].meas_unit == EVr_CURRENT_UNIT) {
		EV_CurrentPMUDlog *dlog = new EV_CurrentPMUDlog;

		dlog->SetLogMsg(LogMsg);
		dlog->SetPpmu(dlog_pgid[dlog_indx].resource_used);
		dlog->SetPinDef(dlog_pgid[dlog_indx].pgid);
		dlog->SetResultSize(dlog_pgid[dlog_indx].pgid.NumPins());
		dlog->SetFile(__FILE__);
		dlog->SetLine(__LINE__);

		
// 		ev_multi_boolean multi_result = i_GetResult();
		
		ev_SiteIterator Iter1(EV_CURTP->GetActiveSites());
		for (site = Iter1.Start(); Iter1.Done() == FALSE; site = Iter1.Next()) {
		    my_result = TRUE;
		    dlog->SetMin(dlog_pgid[dlog_indx].lo_lim, site);
		    dlog->SetMax(dlog_pgid[dlog_indx].hi_lim, site);
		    dlog->SetForce(dlog_pgid[dlog_indx].force_val, site); 
		    evPinIterator PIter2(dlog_pgid[dlog_indx].pgid);
		    int ii = 0;
		    for (EV_Pgid pin = PIter2.Next(); PIter2.Done() == FALSE; pin = PIter2.Next(), ii++){
			int tc = pin.GetTCNum(site);
			dlog->SetPins(pin,ii);
 			if ((int)dlog_pgid[dlog_indx].pgid == (int)Ptr->DlogPgid[tc]) {
 			    dlog->SetAttr(i_ResultAttr(pin, site),ii, site);
 			    dlog->SetValue(i_ResultFloat(pin, site),ii, site);
                            // Check the real result again for this channel, instead of using the results per site                    
                            if(my_result == TRUE)
                              {
                                my_value = i_ResultFloat(pin,site); 
                                if(F_SPECIFIED(dlog_pgid[dlog_indx].lo_lim) && (my_value < dlog_pgid[dlog_indx].lo_lim))                  
                                  my_result = FALSE;
                                if(F_SPECIFIED(dlog_pgid[dlog_indx].hi_lim) && (my_value > dlog_pgid[dlog_indx].hi_lim))
                                  my_result = FALSE;
                              }
 			} else {			
			    dlog->SetAttr(TRUE, ii, site);
			    dlog->SetValue(TR_NO_FLOAT,ii, site);
 			}
		    }

		    dlog->SetResult(my_result, site);
		    EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)my_result & EV_DLOG_RESULT_PASS);
		    CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
		    dlog->SetCompositeResult(CompResult, site);
		}
		dlog->DlogImmediateFormats();
  // SPR 161384 Klocwork memory leak
  delete dlog;
		Ptr->LogMsg[0] = '\0';	
	    }
	    else if (dlog_pgid[dlog_indx].meas_unit == EVr_VOLTAGE_UNIT) {
		EV_VoltagePMUDlog *dlog = new EV_VoltagePMUDlog;
	    		
		dlog->SetLogMsg(LogMsg);
		dlog->SetPpmu(dlog_pgid[dlog_indx].resource_used);
		dlog->SetPinDef(dlog_pgid[dlog_indx].pgid);
		dlog->SetResultSize(dlog_pgid[dlog_indx].pgid.NumPins());
		dlog->SetFile(__FILE__);
		dlog->SetLine(__LINE__);
		
// 		ev_multi_boolean multi_result = i_GetResult();
		
		ev_SiteIterator Iter1(EV_CURTP->GetActiveSites());
		for (site = Iter1.Start(); Iter1.Done() == FALSE; site = Iter1.Next()) {
		    my_result = TRUE;
		    dlog->SetMin(dlog_pgid[dlog_indx].lo_lim, site);
		    dlog->SetMax(dlog_pgid[dlog_indx].hi_lim, site);
		    dlog->SetForce(dlog_pgid[dlog_indx].force_val, site); 
		    evPinIterator PIter2(dlog_pgid[dlog_indx].pgid);
		    int ii = 0;
		    for (EV_Pgid pin = PIter2.Next(); PIter2.Done() == FALSE; pin = PIter2.Next(), ii++){
			int tc = pin.GetTCNum(site);
			dlog->SetPins(pin,ii);
 			if ((int)dlog_pgid[dlog_indx].pgid == (int)Ptr->DlogPgid[tc]) {
 			    dlog->SetAttr(i_ResultAttr(pin,site),ii, site);
 			    dlog->SetValue(i_ResultFloat(pin,site),ii, site);

                           if(my_result == TRUE)
                              {
                                // Check the real result again for this channel, instead of using the results per site
                                my_value = i_ResultFloat(pin,site); 
                                if(F_SPECIFIED(dlog_pgid[dlog_indx].lo_lim) && (my_value < dlog_pgid[dlog_indx].lo_lim))                  
                                  my_result = FALSE;
                                if(F_SPECIFIED(dlog_pgid[dlog_indx].hi_lim) && (my_value > dlog_pgid[dlog_indx].hi_lim))
                                  my_result = FALSE;
                              }
 			} else {
			    dlog->SetAttr(TRUE, ii, site);
			    dlog->SetValue(TR_NO_FLOAT,ii, site);
 			}
		    }

		    dlog->SetResult(my_result, site);
		    EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)my_result & EV_DLOG_RESULT_PASS);
		    CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
		    dlog->SetCompositeResult(CompResult, site);
		}
		dlog->DlogImmediateFormats();
  // SPR 161384 Klocwork memory leak
  delete dlog;
		Ptr->LogMsg[0] = '\0';	
	    }
	}	
	Ptr->TCSetupReqDone = TRUE;	
    }
}

void EVe_DCTest::
UpdateTestSummary() const
{
    if(Action == TEST)
    {
        EVe_DCTest *Ptr = (EVe_DCTest *)this;
        ev_SiteNumber site = 0;
	
        if (!DlogPgidDataCollected)
            Ptr->CollectDlogPgidData();
	
	for (int dlog_indx = 0; dlog_indx < num_dlog_pgid; dlog_indx++){ 
	  // Loop thru the list of pgids and 
	  //create a datalog object of the class
	  // corresponding to the measure unit	    

	    if(LogMsg[0] == '\0'){

		switch(dlog_pgid[dlog_indx].resource_used){
		case 1:
		   strcat(Ptr->LogMsg, "PPMU");
		    break;
		case 2:
		   strcat(Ptr->LogMsg, "PMU");
		    break;
		case 3:
		   strcat(Ptr->LogMsg, "AP");
		    break;
		case 4:
		   strcat(Ptr->LogMsg, "OVI");
		    break;
		case 5:
		   strcat(Ptr->LogMsg, "VI16");
		    break;
		case 6:
		    strcat(Ptr->LogMsg, "HCOVI");
		    break;
		case 7:
		   strcat(Ptr->LogMsg, "VI16B");
		   break;		    
		default:
		    break;
	    
		}

		if (dlog_pgid[dlog_indx].meas_unit == EVr_CURRENT_UNIT) {
		    unsigned short num_pins = dlog_pgid[dlog_indx].pgid.NumPins();
		    float *values = new float[num_pins];
		    boolean *results = new boolean[num_pins];
		    
		    ev_SiteIterator Iter1(EV_CURTP->GetActiveSites());
		    for (site = Iter1.Start(); Iter1.Done() == FALSE; site = Iter1.Next()) {
			evPinIterator PIter2(dlog_pgid[dlog_indx].pgid);
			int ii = 0;
			for (EV_Pgid pin = PIter2.Next(); PIter2.Done() == FALSE; pin = PIter2.Next(), ii++){
			    int tc = pin.GetTCNum(site);
			    
			    if ((int)dlog_pgid[dlog_indx].pgid == (int)Ptr->DlogPgid[tc]) {
				results[ii] = i_ResultAttr(pin, site);
				values[ii] = i_ResultFloat(pin, site);
			    }
			    else {			
				results[ii] = TRUE;
				values[ii] = TR_NO_FLOAT;
			    }
			}

			DlogTestInfo::UpdateSummaryRecord(site,
							  LogMsg,
							  num_pins,
							  results,
							  values,
							  dlog_pgid[dlog_indx].pgid);
		    }
		    Ptr->LogMsg[0] = '\0';	
		    delete[] values;
		    delete[] results;
		}
		else if (dlog_pgid[dlog_indx].meas_unit == EVr_VOLTAGE_UNIT) {
		    unsigned short num_pins = dlog_pgid[dlog_indx].pgid.NumPins();
		    float *values = new float[num_pins];
		    boolean *results = new boolean[num_pins];
		    
		    ev_SiteIterator Iter1(EV_CURTP->GetActiveSites());
		    for (site = Iter1.Start(); Iter1.Done() == FALSE; site = Iter1.Next()) {
			evPinIterator PIter2(dlog_pgid[dlog_indx].pgid);
			int ii = 0;
		    for (EV_Pgid pin = PIter2.Next(); PIter2.Done() == FALSE; pin = PIter2.Next(), ii++) {
			int tc = pin.GetTCNum(site);
			
 			if ((int)dlog_pgid[dlog_indx].pgid == (int)Ptr->DlogPgid[tc]) {
                            results[ii] = i_ResultAttr(pin, site);
 			    values[ii] = i_ResultFloat(pin, site);
 			}
                        else {			
                            results[ii] = TRUE;
 			    values[ii] = TR_NO_FLOAT;
 			}
		    }
		    
                    DlogTestInfo::UpdateSummaryRecord(site,
                                                      LogMsg,
                                                      num_pins,
                                                      results,
                                                      values,
                                                      dlog_pgid[dlog_indx].pgid);
		    }
		    Ptr->LogMsg[0] = '\0';	
		    delete[] values;
		    delete[] results;
		}
		// EVe_DCTest::Datalog() increments the MinorId for each pingroup
		// with a new setup.  We'll explicitly increment the MinorId here
		// also so that TSR test id's match the actual test id's.
		(ev_MinorId::NIL).Set();
	    }	
	}
    }
}

ev_RTLS_types EVe_DCTest::
EticType() const
{
    if(Action == TEST)
         return EVr_RTLS_TEST;
    else
	return EVe_BaseEtic::EticType();
}

void EVe_DCTest::
FormatBreakBefore(char *buf, int buflen) const
{
    char line[1024] = "";
    char substring[1024] = "";
    char lbuf[1024] = "";
    boolean FirstValue = TRUE;
    ev_SiteNumber site = ev_AllSites;
    
    sprintf(buf,"\n");
    sprintf(line,"\t");
    sprintf(substring,"test_digital_dc");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(lbuf,"(%s, ", EV_NS(pin_names));
    strcat(substring,lbuf);
    PackTraceBuffer(buf,line,substring,buflen);

    
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());

    /**********/
    sprintf(substring,"Action = %s, ",ActionStr());
    PackTraceBuffer(buf,line,substring,buflen);

    /**********/
    if (Averages == TR_NO_INT)
	sprintf(substring,"Averages = , ");
    else sprintf(substring,"Averages = %d, ",Averages);
    PackTraceBuffer(buf,line,substring,buflen);
    
    /**********/
    if (State == TR_NO_INT)
	sprintf(substring,"State = , ");
    else sprintf(substring,"State = %s, ",EV_NS(evR_get_state(State)));
    PackTraceBuffer(buf,line,substring,buflen);
    
    /**********/
    if (Delay == TR_NO_FLOAT)
         sprintf(substring,"Delay = , ");
    else sprintf(substring,"Delay = %sS, ", EV_NS(feng(Delay)));
    PackTraceBuffer(buf,line,substring,buflen);
     
    /**********/
    if (Expect == TR_NO_INT)
	sprintf(substring,"Expect = , ");
    else sprintf(substring,"Expect = %s, ",EV_NS(evR_get_expect_state(Expect)));
    PackTraceBuffer(buf,line,substring,buflen);
    
    /**********/
    sprintf(substring,"Datalog_message = %s, ", EV_NS(LogMsg));
    PackTraceBuffer(buf,line,substring,buflen);

    /**********/
    ev_multi_boolean result = GetResult();
    sprintf(substring,"Result = [");
    FirstValue = TRUE;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	if (!FirstValue) strcat(substring,",");
	sprintf(lbuf,"%s", EV_NS((result.GetValue(site)) ? "TRUE" : "FALSE"));
	strcat(substring,lbuf);
	FirstValue = FALSE;
    }
    strcat(substring,"], ");
    PackTraceBuffer(buf,line,substring,buflen);

    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}

const ev_multi_boolean&  EVe_DCTest::
i_GetResult() const
{
    static ev_multi_boolean result = TRUE;
    ev_multi_boolean first_tpa_per_site = TRUE;
    
    int tpa_bit = 1;
    int tpa_index = 0;
    for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	    if (tpa_bit & TPAsPerSite.GetValue(site)) {
		if (first_tpa_per_site[site]) {
		    first_tpa_per_site[site] = FALSE;
		    result[site] = EticPtr[tpa_index]->Result[site];
		}else
		    if ((result[site] == TRUE) && (EticPtr[tpa_index]->Result[site] == FALSE))
			result[site] = FALSE;
	    }
	    
	    // process the test result according to the "Expected Result" parameter
	    //    EV_EX_PASS : return the actual test result
	    //    EV_EX_FAIL : complement the actual test result
	    //    EV_DONT_CARE or EX_NC: return the actual test result but the trigger processing
	    //                           in TriggerAfter() will be based on a PASS condition that
	    //                           is forced in AllSitesPassed()
	    
	    switch (Expect) {
	    case EV_DONT_CARE:
		result =  TRUE;
		break;
	    case EV_EX_FAIL:
		result[site] = (boolean)(result[site] == FALSE);
		break;
	    case EV_EX_PASS:
	    default:
		break;
 	    }
	}
    }
    return result;
}

boolean EVe_DCTest::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
	if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
	   BadParameter((reg_names)EVp_AVERAGES,Averages,PinDef) ||
	   BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
	   BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
	    EVe_DCTest *tmp = (EVe_DCTest *)this;
	    tmp->Result      = FALSE;
	    return(FALSE);
	}	
    }
    return(TRUE);
}

boolean EVe_DCTest::
AllSitesPassed() const
{
    // This function is called by TriggerAter() and sets the overall PASS/FAIL result
    // for all sites for trigger use according to the "Expected Result" parameter:
    //       EV_DONT_CARE or EX_NC: a PASS condition is forced for trigger processing
    
    ev_multi_boolean& result = (ev_multi_boolean&)i_GetResult();  // get the test results
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	
        if ((Expect == EV_DONT_CARE) || (Expect == EX_NC)) result[site] = TRUE;
	
	if (!result[site])
	    return FALSE;
    }
    
    return TRUE;
    
}

void EVe_DCTest::
BreakAfterHook() const
{
    if(Action == TEST){
	EVe_DCTest *Ptr = (EVe_DCTest *)this;
	Ptr->TCSetupReqDone = TRUE; // Clear the flags if not doing datalog
    }
}

	   
float  EVe_DCTest::
i_ResultFloat(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
	int tpa_bit = 1;
	for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	    if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
		if (tpa_bit & TpaIds) {
		    return EticPtr[tpa_index]->MeasVal[tc - tpa_index * num_tester_pins];
		}
	}
	return EVe_BaseEtic::i_ResultFloat(pin,site);
    }
    
    return EVe_BaseEtic::i_ResultFloat(pin,site);
    
}

void EVe_DCTest::
i_ResultFloat(EV_Pgid pin, ev_multi_float& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        int tc = pin.GetTCNum(site);
        if (tc >= 0) {
            int tpa_bit = 1;
            int tpa_index = 0;
            for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
                if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
                    if (tpa_bit & TpaIds) {
                        result[site] = EticPtr[tpa_index]->MeasVal[tc - tpa_index * num_tester_pins];
                        break;
                    }
            }
            if (tpa_index == ev_max_tpa) result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
        }
        else
            result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    }
}


boolean EVe_DCTest::
i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
        if (tpa_bit & TpaIds) {
            return EticPtr[tpa_index]->ResultAttr[tc - tpa_index * num_tester_pins];
        }
    }
    return EVe_BaseEtic::i_ResultAttr(pin,site);
    }

    return EVe_BaseEtic::i_ResultAttr(pin,site);
}

void EVe_DCTest::
i_ResultAttr(EV_Pgid pin, ev_multi_boolean& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
        int tpa_bit = 1;
        int tpa_index = 0;
        for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
            if (tpa_bit & TpaIds) {
            result[site] = EticPtr[tpa_index]->ResultAttr[tc - tpa_index * num_tester_pins];
            break;
            }
        }
        if (tpa_index == ev_max_tpa) result[site] = EVe_BaseEtic::i_ResultAttr(pin,site);
    }
    else
        result[site] = EVe_BaseEtic::i_ResultAttr(pin,site);
    }
}

#endif//#if !TPA



#if !TPA


#endif

