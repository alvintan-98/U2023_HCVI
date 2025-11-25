//
//  Confidential and Proprietary.  Copyright (C) 2000 by LTX, San Jose, CA.      **
//  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
//                         All Rights Reserved.                                  **
//                                                                               **
//  LTX reserves all rights, title and interest with respect to copying,         **
//  modification or the distribution of such software programs and associated    **
//  documentation.                                                               **
//
// Author: Vincent Schommer 
// Module: EVe_PpmuSearch.hxx
// Created: July 24, 2000
//
// Purpose: This ETIC uses the PPMU to perform a voltage levels search. The ETIC
//       assumes that the PPMU is connected to the proper resource and programmed
//       to the starting voltage. Multisite is supported and there is one pin
//       connected per site. Also a functional test will have just been performed
//       on the pattern file of interest with the PPMU voltage set at "Reset Voltage".
//       The global fail per site feature of the Fusion is used to determine pass
//       fail for each device so searches for multiple sites can be done in parallel.
//
// History:
//    08-03-00  vas  Initial release.
//    08-11-00  vas  Changed ppmu_search() to not be in-line.
//    08-17-04  glm  Add validate function prototypes


#ifndef EVE_PPMUSEARCH_HXX
#define EVE_PPMUSEARCH_HXX

#include <etic/BaseEtic.hxx>

extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

enum PpmuSearchStatus {
  NO_SEARCH,    // default value for inactive sites
  SRCH_PASS,    // search was successful
  ALL_PASS,     // both min and max levels passed functional test
  ALL_FAIL,     // both min and max levels failed functional test
  RESET_FAIL    // hardware reset was activated during functional test
};

class EVe_PpmuSearch : public EVe_BaseEtic
{
  public:

    EVe_PpmuSearch(const EV_Pgid& pin_def,
		   float min_voltage,
		   float max_voltage,
		   float reset_voltage,
		   float delay,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    const ev_multi_boolean& GetResult() const;
    const ev_multi_float& GetMeasurement() const;
    const ev_multi_int32& GetStatus() const;

    virtual ev_RTLS_types EticType() const;
    virtual void FormatBreakBefore(char *,int) const;
  private:
    EV_Pgid PinDef;
    float VMin;                  // minimum search voltage level
    float VMax;                  // maximum search voltage level
    float VReset;                // The voltage to put the PPMU back to after the search
    float Delay;                 // settling time delay when changing PPMU voltage level
    ev_multi_boolean Result;     // PASS/FAIL (TRUE/FALSE) result per site
    ev_multi_float Measurement;  // single pin measurement per site
    ev_multi_int32 SStatus;        // search status (enum PpmuSearchStatus)
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode

    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site

    ETIC_DECLARATIONS(EVe_PpmuSearch);
};


#if defined(ENVISION_TC)

const ev_multi_boolean&
ppmu_search(const EV_Pgid& pin_def,
	    float min_voltage,
	    float max_voltage,
	    float reset_voltage,
	    float delay,
	    ev_multi_float& measurement,
	    ev_multi_int32& search_status,
	    const ev_MinorId& minor_id = ev_MinorId::NIL,
	    const char *source_file = __FILE__,
	    unsigned32 line_num = __LINE__);

// -- validate function prototype --
boolean
validate_ppmu_search( const char *method_name,
                      boolean runtime,
                      evc_Pgid &pin_def,
	              const char *min_voltage_name,        float min_voltage,
	              const char *max_voltage_name,        float max_voltage,
	              const char *reset_voltage_name,      float reset_voltage,
	              const char *delay_name,              float delay,
	              const char *measurement_name,        ev_multi_float& measurement,
	              const char *search_status_name,      ev_multi_int32& search_status,
	              const ev_MinorId& minor_id = ev_MinorId::NIL,
	              const char *source_file = __FILE__,
	              unsigned32 line_num = __LINE__);
#endif

#endif
