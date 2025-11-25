/*************************************************************************\
* (c) Copyright 2000-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//
// DCV_generate_STDFV4_records.cxx  --
//
//     Routines for populating STDF record structures (defined in
//     STDFV4_records_definitions.h).  Calls STDFV4_formatter class methods to
//     output contents of records.
//
//////////////////////////////////////////////////////////////////////

#include "mtplib/evx_typedefs.hxx"     // For TR_NO_FLOAT
#include <stdio.h>
#include <math.h>                      // For fabs(), pow(), finite()
#include <limits.h>                    // For FLT_MAX
#include <float.h>                     // For FLT_MAX

#ifdef WIN32
#include <windows.H>
#endif
#include "DcvDlogControl.h"
#include <time.h>

#include <cstdlib>

#include "DCV_generate_STDFV4_records.hxx"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include <string>
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"         // for Instrument

#ifdef  WIN32
#define isnan         _isnan
#define snprintf      _snprintf
#define isfinite(x) ( _finite(x) && !isnan(x) )
#endif /* WIN32 */

using namespace DCV;

//////////////////////////////////////////////////////////////////////////////
////////////////////////////// PRIVATE METHODS ///////////////////////////////
//////////////////////////////////////////////////////////////////////////////

int DCV_STDF_generator::GetScale(const double value)
{
    if (value == 0.0)
        return 0;

    int scale_factor = -15;
    for (scale_factor = -15; scale_factor <= 12; scale_factor += 3)
    {
        double tmp = fabs(value) * pow(10.,scale_factor);

        // allow for rounding error when value nearly 1.0...
        if (tmp >= 0.9999994999 && tmp < 1000.0)
            break;
    }

    return(scale_factor);
}


//////////////////////////////////////////////////////////////////////////////
// set_record_limits()
// Sets the limit fields (lo_limit and hi_limit).
// Sets the flag bits which indicate presence/absence of those fields.
// Sets all 3 "scale" fields to the higher scale of the 2 limits.
// ... or to the scale of the low limit, if there is no high limit
// ... or zero, if there are no limits at all.
//
void DCV_STDF_generator::set_record_limits(double res, double min, double max, bool disableScaling)
{
    // Since STDF records store limits as floats (not doubles),
	// we need to do bounds checking here...
	// Any limit > FLT_MAX is treated as infinite.

    MPR_record_t *MPR = fmtr->get_MPR();

	double absmin = fabs(min);
	double absmax = fabs(max);
	bool have_loLim = (absmin != TR_NO_FLOAT) && (absmin <= FLT_MAX) && finite(min);
	bool have_hiLim = (absmax != TR_NO_FLOAT) && (absmax <= FLT_MAX) && finite(max);

	if (have_loLim) {
		MPR->lo_limit = static_cast<float>(min);
		MPR->llm_scal = disableScaling ? 0 : GetScale(min);
	} else {
		MPR->opt_flag |= NO_LO_LIMIT;
		MPR->lo_limit = -FLT_MAX;
		MPR->llm_scal = 0;
	}

	if (have_hiLim)
	{
		MPR->hi_limit = static_cast<float>(max);
		MPR->hlm_scal = disableScaling ? 0 : GetScale(max);
		if (have_loLim)
		{
			if (MPR->hlm_scal > MPR->llm_scal) {
				MPR->hlm_scal = MPR->llm_scal;
			}
			MPR->llm_scal = MPR->hlm_scal;
		}
		MPR->res_scal = MPR->hlm_scal;
	}
	else
	{
		// No high limit
		MPR->opt_flag |= NO_HI_LIMIT;
		MPR->hi_limit = FLT_MAX;
		MPR->hlm_scal = 0;
		MPR->res_scal = MPR->llm_scal;
	}
} // end set_record_limits()

//////////////////////////////////////////////////////////////////////////////
////////////////////////////// PUBLIC METHODS ////////////////////////////////
//////////////////////////////////////////////////////////////////////////////

DCV_STDF_generator::DCV_STDF_generator(base_STDF_formatter *formatter)
{
    fmtr = formatter;
    initialize_STDF_data();
}


void DCV_STDF_generator::initialize_STDF_data()
{
    fmtr->initialize();

	// NumTestsExecuted[site] counts tests (MPR's) per site.
    memset( NumTestsExecuted, 0, sizeof( NumTestsExecuted ));

	// ThisSiteFailed[site] accumulates fails for all tests, per site.
    memset( ThisSiteFailed, false, sizeof( ThisSiteFailed ));

    // MIR record
    MIR_record_t *MIR = fmtr->get_MIR();
    MIR->stat_num = 0;

	// note: the "DcvDlogControl::Get" functions never return NULL.

	// SPR 150052 - Add information about the system being tested:
	// - Tester Name => MIR.NODE_NAM
	// - Tester Serial Number => MIR.SERL_NUM
	const char *testerName = LTXC::Core::TesterBusIf().getTesterName().c_str();
	if ( !testerName[0]) {
		testerName = DcvDlogControl::GetHostName();
	}
	strncpy(MIR->node_nam, testerName                      , sizeof(MIR->node_nam)-1);
	strncpy(MIR->tstr_typ, DcvDlogControl::GetTesterType() , sizeof(MIR->tstr_typ)-1);
	strncpy(MIR->job_nam , DcvDlogControl::GetProgramName().c_str(), sizeof(MIR->job_nam )-1);
#ifndef   WIN32
	strncpy(MIR->exec_typ, "Unison"                        , sizeof(MIR->exec_typ)-1);
#else  /* WIN32 */
	strncpy(MIR->exec_typ, "visualATE"                     , sizeof(MIR->exec_typ)-1);
#endif /* WIN32 */
	strncpy(MIR->exec_ver, DcvDlogControl::GetTargetName() , sizeof(MIR->exec_ver)-1);
	const char *testerSerialNum = LTXC::Core::TesterBusIf().getSystemId().c_str();
    strncpy(MIR->serl_num, testerSerialNum                 , sizeof(MIR->serl_num)-1);

	// Setup time is supposed to include program load time, so if setup_t was
    // set at the ProgramLoad event we don't want to overwrite it...
    if (MIR->setup_t == 0)
      MIR->setup_t = convert_time_gmt_to_local((u4_integer)time(NULL));

    // MRR record
    MRR_record_t *MRR = fmtr->get_MRR();
    MRR->disp_cod = ' ';
    strcpy(MRR->exc_desc, "");

    // HBR record
    // SBR record

    // PMR record
    PMR_record_t *PMR = fmtr->get_PMR();
    PMR->chan_typ = 0;                    // Channel type, default = 0
    strcpy(PMR->log_nam, "");             // Logical name of pin, not used.
    PMR->head_num = MIR->stat_num;

    // SDR record
    SDR_record_t *SDR = fmtr->get_SDR();
    SDR->head_num = MIR->stat_num;
    SDR->site_grp = 1;                    // there is no STDF-defined default
    strcpy(SDR->card_typ, "");
    strcpy(SDR->card_id,  "");
    strcpy(SDR->cabl_typ, "");
    strcpy(SDR->cabl_id,  "");
    strcpy(SDR->cont_typ, "");
    strcpy(SDR->cont_id,  "");
    strcpy(SDR->lasr_typ, "");
    strcpy(SDR->lasr_id,  "");
    strcpy(SDR->extr_typ, "");
    strcpy(SDR->extr_id,  "");

    // PIR record
    PIR_record_t *PIR = fmtr->get_PIR();
    PIR->head_num = MIR->stat_num;

    // PRR record
    PRR_record_t *PRR = fmtr->get_PRR();
    PRR->head_num = MIR->stat_num;
    strcpy(PRR->part_id, "");
    strcpy(PRR->part_txt, "");
    strcpy(PRR->part_fix, "");

    // MPR record
    MPR_record_t *MPR = fmtr->get_MPR();
    MPR->head_num = MIR->stat_num;
    strcpy(MPR->alarm_id, "");
    MPR->lo_spec = 0;                  //no Low/High Specs set
    MPR->hi_spec = 0;
}


void DCV_STDF_generator::generate_FAR_record(FILE *fout)
{
	FAR_record_t *FAR = fmtr->get_FAR();
	FAR->rec_len = sizeof(FAR_record_t)-4;
	fmtr->write_FAR_record(fout);
}


void DCV_STDF_generator::generate_MIR_record(FILE *fout)
{
        MIR_record_t *MIR = fmtr->get_MIR();

		MIR->start_t = convert_time_gmt_to_local((u4_integer)time(NULL));
        MIR->rtst_cod = 'N';
		MIR->cmod_cod = ' ';

		MIR->mode_cod = ' ';
		MIR->prot_cod = ' ';
		MIR->burn_tim = 0;
        strcpy(MIR->lot_id,   "");
        strcpy(MIR->part_typ, "");
        strcpy(MIR->job_rev,  "");
        strcpy(MIR->sblot_id, "");
        strcpy(MIR->oper_nam, "");
        strcpy(MIR->test_cod, "");
        strcpy(MIR->tst_temp, "");
        strcpy(MIR->user_txt, "");
        strcpy(MIR->aux_file, "");
        strcpy(MIR->pkg_typ,  "");
        strcpy(MIR->famly_id, "");
        strcpy(MIR->date_cod, "");
        strcpy(MIR->facil_id, "");
        strcpy(MIR->floor_id, "");
        strcpy(MIR->proc_id,  "");
        strcpy(MIR->oper_frq, "");
        strcpy(MIR->spec_nam, "");
        strcpy(MIR->spec_ver, "");
        strcpy(MIR->flow_id,  "");
        strcpy(MIR->setup_id, "");
        strcpy(MIR->dsgn_rev, "");
        strcpy(MIR->eng_id,   "");
        strcpy(MIR->rom_cod,  "");
        strcpy(MIR->supr_nam, "");

        MIR->rec_len = 15
                       + strlen(MIR->lot_id) + 1
                       + strlen(MIR->part_typ) + 1
                       + strlen(MIR->node_nam) + 1
                       + strlen(MIR->tstr_typ) + 1
                       + strlen(MIR->job_nam) + 1
                       + strlen(MIR->job_rev) + 1
                       + strlen(MIR->sblot_id) + 1
                       + strlen(MIR->oper_nam) + 1
                       + strlen(MIR->exec_typ) + 1
                       + strlen(MIR->exec_ver) + 1
                       + strlen(MIR->test_cod) + 1
                       + strlen(MIR->tst_temp) + 1
                       + strlen(MIR->user_txt) + 1
                       + strlen(MIR->aux_file) + 1
                       + strlen(MIR->pkg_typ) + 1
                       + strlen(MIR->famly_id) + 1
                       + strlen(MIR->date_cod) + 1
                       + strlen(MIR->facil_id) + 1
                       + strlen(MIR->floor_id) + 1
                       + strlen(MIR->proc_id) + 1
                       + strlen(MIR->oper_frq) + 1
                       + strlen(MIR->spec_nam) + 1
                       + strlen(MIR->spec_ver) + 1
                       + strlen(MIR->flow_id) + 1
                       + strlen(MIR->setup_id) + 1
                       + strlen(MIR->dsgn_rev) + 1
                       + strlen(MIR->eng_id) + 1
                       + strlen(MIR->rom_cod) + 1
                       + strlen(MIR->serl_num) + 1
                       + strlen(MIR->supr_nam) + 1;

        fmtr->write_MIR_record(fout);
}


void DCV_STDF_generator::generate_MRR_record(FILE *fout)
{
        MRR_record_t *MRR = fmtr->get_MRR();

        // reset lot setup time...
        MIR_record_t *tmp_MIR = fmtr->get_MIR();
        tmp_MIR->setup_t = 0;

		MRR->disp_cod = ' ';

        strcpy(MRR->usr_desc, "");
        strcpy(MRR->exc_desc, "");

        MRR->rec_len  = 5
                        + strlen(MRR->usr_desc) + 1
                        + strlen(MRR->exc_desc) + 1;

        fmtr->write_MRR_record(fout);
}


// SPR 150052 - now generates only one pin at a time, just prior to the first MPR for that pin
void DCV_STDF_generator::generate_one_PMR_record(FILE *fout, int pin, int site)
{
	// PMR = Pin Map Record
	if ((pin < 0) || (pin > 32767)) {
		return;
	}

	PMR_record_t *PMR = fmtr->get_PMR();

	PMR->site_num = site;
	char chanName[32];                // Longest = "Pin32767"
	snprintf(chanName, sizeof(chanName), "Pin%d", pin);
	strcpy (PMR->chan_nam, chanName); // "Pin32767"
	strcpy (PMR->phy_nam,  chanName); // "Pin32767"
	strcpy (PMR->log_nam,  "");       // (not used)
	PMR->rec_len = 6
		+ strlen(PMR->chan_nam) + 1
		+ strlen(PMR->phy_nam) + 1
		+ strlen(PMR->log_nam) + 1;
	PMR->pmr_indx = pin;

	// save the pin name so we can display it when
	// indexing in from PGR and MPR records...
	fmtr->PMR_add_pin(PMR->pmr_indx, PMR->phy_nam);
	fmtr->write_PMR_record(fout);

} // end generate_PMR_record()


// SDR = Site Data Record
// For DCV, the site data record is a 1:1 list of all possible slots, (0-254)
// This sounds long but it is only 255 bytes.

void DCV_STDF_generator::generate_SDR_record(FILE *fout)
{
        SDR_record_t *SDR = fmtr->get_SDR();

		u1_integer slot = 0;
		int        last_site = STDF_LASTSITE;
		// Generate 1:1 mapping of site[N] = N
		for (int site = 0; site <= last_site; site++) {
			SDR->site_num[site] = slot++;
		}
        SDR->site_cnt = slot;

        strcpy(SDR->hand_typ, "");
        strcpy(SDR->hand_id,  "");
        strcpy(SDR->card_typ, "");
        strcpy(SDR->card_id,  "");
        strcpy(SDR->load_typ, "");
        strcpy(SDR->load_id,  "");
        strcpy(SDR->dib_typ,  "");
        strcpy(SDR->cabl_typ, "");
        strcpy(SDR->cabl_id,  "");
        strcpy(SDR->cont_typ, "");
        strcpy(SDR->cont_id,  "");
        strcpy(SDR->lasr_typ, "");
        strcpy(SDR->lasr_id,  "");
        strcpy(SDR->extr_typ, "");
        strcpy(SDR->extr_id,  "");
        strcpy(SDR->dib_typ,  "");

		//dib_id must always be blank.
        strcpy(SDR->dib_id, "");

        SDR->rec_len  = 3
                        + (SDR->site_cnt * 1)     // site_cnt(k) * U*1
                        + strlen(SDR->hand_typ) + 1
                        + strlen(SDR->hand_id) + 1
                        + strlen(SDR->card_typ) + 1
                        + strlen(SDR->card_id) + 1
                        + strlen(SDR->load_typ) + 1
                        + strlen(SDR->load_id) + 1
                        + strlen(SDR->dib_typ) + 1
                        + strlen(SDR->dib_id) + 1
                        + strlen(SDR->cabl_typ) + 1
                        + strlen(SDR->cabl_id) + 1
                        + strlen(SDR->cont_typ) + 1
                        + strlen(SDR->cont_id) + 1
                        + strlen(SDR->lasr_typ) + 1
                        + strlen(SDR->lasr_id) + 1
                        + strlen(SDR->extr_typ) + 1
                        + strlen(SDR->extr_id) + 1;

        fmtr->write_SDR_record(fout);
}


// PIR = Part Identification Record, (PIR/PRR are matched pairs)
// DCV generates one per slot, per run
void DCV_STDF_generator::generate_PIR_record(FILE *fout, int site)
{
    NumTestsExecuted[site] = 0; // For DCV, site == slot
    ThisSiteFailed[site] = false;

		PIR_record_t *PIR = fmtr->get_PIR();
		PIR->site_num = site;
		PIR->rec_len  = sizeof(PIR_record_t)-4;

		fmtr->write_PIR_record(fout);
}


// PRR = Part Result Record, (PIR/PRR are matched pairs)
void DCV_STDF_generator::generate_PRR_record(FILE *fout, int site)
{
	PRR_record_t *PRR = fmtr->get_PRR();
	PRR->site_num = site;
	char part_flag_field = 0;

	// Bit 3 = 0 if part passed, 1 if part failed.
	int part_failed = ThisSiteFailed[site] ? (1 << 3) : 0;

	part_flag_field |= part_failed;

	// Bit 0 = 1 if this part was retested...
	/* DCV doesn't do retests */
	part_flag_field |= 0;

	PRR->part_flg = part_flag_field;

	// SPR 150052 - Add information about the board being tested:
	// - Board Serial number => PRR.PART_TXT
	// - Board Part Number => PRR.PART_ID (974-1234)
	// - Board Version.Revison => PRR.PART_FIX (01.BA)
	// Note for DCV, STDF site == tester slot
	LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(site));
	const char *boardPartNumber = instr ? instr->getId().partNum().c_str()     : "";
	const char *boardSerialNum  = instr ? instr->getId().serialNum().c_str()   : "";
	const char *boardVersRev    = instr ? instr->getId().getFullVRev().c_str() : "";
	strncpy(PRR->part_id,  boardPartNumber, sizeof(PRR->part_id)-1);
	strncpy(PRR->part_txt, boardSerialNum,  sizeof(PRR->part_txt)-1);
	strncpy(PRR->part_fix, boardVersRev,    sizeof(PRR->part_fix)-1);

	PRR->num_test = NumTestsExecuted[site];

	PRR->hard_bin = part_failed ? 10 : 1;
	PRR->soft_bin = part_failed ? 10 : 1;

	// XY coords; missing value: -32768, legal values: -32767..32767
	int cage     = (site / 32);
	int cageSlot = (site % 32);
	PRR->x_coord = cageSlot;
	PRR->y_coord = cage;

	// SPR 120475:  Don't datalog test time for diags.
	// The PRR record has no limits for test time, making that field
	// unusable for computing Cpk's, which requires limits for both
	// min and max.  PRR cannot be made useful without adding limits
	// to the record definition.  For debug (LTX internal) builds, we
	// still do log test time, so we can track test time changes over
	// time.
	PRR->test_t = 0;
#if defined(DEBUG)
	// elapsed time (test time), in milliseconds
	// PRR->test_t = (u4_integer)(dlog.GetTestTime(site) * 1000);
#endif

	PRR->rec_len = 17
		+ strlen(PRR->part_id) + 1
		+ strlen(PRR->part_txt) + 1
		+ strlen(PRR->part_fix) + 1;

	fmtr->write_PRR_record(fout);

	// Update lot and wafer finish time...
	u4_integer localTime = convert_time_gmt_to_local((u4_integer)time(NULL));
    MRR_record_t *MRR = fmtr->get_MRR();
	MRR->finish_t = localTime;

} // end generate_PRR_record()


void DCV_STDF_generator::generate_one_MPR_record(
	FILE *        fout,
	int           pins[],
	double        values[],
	double        min_data,
	double        max_data,
	const char *  units,
	bool          pinPassed[],
	bool          disableScaling)
{
	MPR_record_t *MPR = fmtr->get_MPR();

    char   MPR_stat;

    fmtr->MPR_clear_results();

	int site = MPR->site_num;

	strcpy(MPR->units, units ? units : "");

	set_record_limits(values[0], min_data, max_data, disableScaling);

    int test_flag_field = pinPassed[0] ? 0 : (1 << 7);
    MPR->test_flg = test_flag_field;

    for (int PinIndex = 0; PinIndex < MPR->rtn_icnt; PinIndex++)
    {
		int StatIndex = PinIndex / 2;
		double pin_value = values[PinIndex];
		int passed = pinPassed[PinIndex];

		if (!isfinite(pin_value)) {
			// NaNs, zeros, and infinities have a sign bit, per "man math.h"
			if (signbit(pin_value)) {
				// -INFINITY
				MPR_stat = 0x5; // Stdf RTN_STAT 5 = "Failed Low"
			} else {
				// +INFINITY
				MPR_stat = 0x6; // Stdf RTN_STAT 6 = "Failed High"
			}
		}
		else
		if (      !(MPR->opt_flag & NO_LO_LIMIT) && (pin_value < MPR->lo_limit)) {
            MPR_stat = 0x5; // Stdf RTN_STAT 5 = "Failed Low"
		}
		else if ( !(MPR->opt_flag & NO_HI_LIMIT) && (pin_value > MPR->hi_limit)) {
            MPR_stat = 0x6; // Stdf RTN_STAT 6 = "Failed High"
		}
		else if (passed) {
			// Midband = between the limits = pass
            MPR_stat = 0x2; // Stdf RTN_STAT 2 = "Midband"
		} else {
			MPR_stat = 0x6; // Stdf RTN_STAT 6 = "Failed High"
		}

		if ( !passed) {
			ThisSiteFailed[site] = true;
		}

        if ((PinIndex % 2) != 0) {
        	/* Combine odd and even pin status (4 bits each) */
			MPR_stat <<= 4;
            MPR_stat |= fmtr->MPR_get_stat(StatIndex);
        }

		int pin = pins[PinIndex];
		short MPR_indx = pin;

        fmtr->MPR_add_stat(StatIndex, MPR_stat);
        fmtr->MPR_add_rslt(PinIndex, values[PinIndex]);
        fmtr->MPR_add_indx(PinIndex, MPR_indx);
    }

    int rtn_stat_bytes = (MPR->rtn_icnt + 1) / 2;

    MPR->rec_len = 40
                   + (rtn_stat_bytes)
                   + (MPR->rslt_cnt*4)
                   + (MPR->rtn_icnt*2)
                   + strlen(MPR->test_txt) + 1
                   + strlen(MPR->alarm_id) + 1
                   + strlen(MPR->units) + 1
                   + strlen(MPR->units_in) + 1
                   + strlen(MPR->c_resfmt) + 1
                   + strlen(MPR->c_llmfmt) + 1
                   + strlen(MPR->c_hlmfmt) + 1;

    fmtr->write_MPR_record(fout);

    NumTestsExecuted[site]++;
}

// Interface requires 3 arrays, (pins, values, and pass/fail results)
void DCV_STDF_generator::generate_MPR_record(
	FILE         *fout,
	unsigned int  testID,
	int           slot,
	int           pins[],
	double        values[],
	unsigned int  num_values,
	double        min_data,
	double        max_data,
	const char   *units,
	const char   *test,
	bool          pinPassed[],
	bool          disableScaling)
{
	MPR_record_t *MPR = fmtr->get_MPR();
	MPR->test_num = testID;

	// For DCV datalogging, the test text is constructed in the datalog function, do not
	// add in test method name / column name / channel number here
	strncpy(MPR->test_txt, (test) ? test : "", sizeof(MPR->test_txt)-1);
	// If the string is >= 255 chars, the result of strncpy() above is not null-terminated.
	MPR->test_txt[sizeof(MPR->test_txt)-1] = '\0';

	MPR->opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;

	// 'Pass' if result == lo_limit or result == hi_limit...
	int parm_flag_field = (MEAS_EQ_LO_LIMIT | MEAS_EQ_HI_LIMIT);
	MPR->parm_flg = parm_flag_field;

	MPR->rtn_icnt = num_values;
	MPR->rslt_cnt = num_values;

	MPR->start_in = 0;
	MPR->incr_in  = 0;

	strcpy(MPR->units_in, "");

	strcpy(MPR->c_resfmt, DFLT_FLT_FORMAT);
	strcpy(MPR->c_llmfmt, DFLT_FLT_FORMAT);
	strcpy(MPR->c_hlmfmt, DFLT_FLT_FORMAT);

	// For DCV datalogging, we use the site field to represent board slot
    MPR->site_num = slot;

	generate_one_MPR_record(
		/* FILE *       */  fout,
		/* int *        */  pins,
		/* double *     */  values,
		/* double       */  min_data,
		/* double       */  max_data,
		/* const char * */  units,
		/* bool *       */  pinPassed,
		/* bool         */  disableScaling);
}


// Convenience function to convert a standard UNIX base time_t (GMT Epoch-Secs)
// into localtime_r Epoch-Secs per the STDFV4 spec.
u4_integer DCV::convert_time_gmt_to_local(u4_integer gmt)
{
  signed int newtime = gmt; // time in GMT Epoch-Secs

  if(getenv("LTX_STDF_GMT_TIME") == NULL) // Don't convert if this is set
    {
      signed int offset = timezone;
      time_t mytime = time((time_t *)0); // localtime_r in GMT Epoch-secs
      struct tm now_curzone;
      localtime_r(&mytime, &now_curzone); // localtime_r in tm structure (current timezone)

      // Take daylight saving time into account and get offset
      // Since the altzone variable is not found on all platforms, we need to calculate
      // it's value here by flipping the daylight savings time flag and noting the
      // time difference in the current time.
      struct tm local;

      if (now_curzone.tm_isdst == 1) {  //it's daylight savings and it's used so calcuate offset
	  time_t now1 = time(NULL);
      localtime_r(&now1, &local);

	  /* Force opposite daylight savings time rules and recalculate time */
	  local.tm_isdst = !local.tm_isdst;
	  time_t now2 = mktime(&local);
	  double dst_offset  = difftime(now1, now2);
	  signed int   dst_seconds = (signed int) dst_offset;
	  offset = timezone + dst_seconds; /* Apply daylight savings time difference */
      }
      newtime -= offset; // time is now in current timezone Epoch-secs
    }

  return(newtime);
}

// End of file.

