#ifndef PRICE_PERFORMANCE_HXX
#define PRICE_PERFORMANCE_HXX

/* PricePerformance.hxx
   Created 3/30/2004	.MED.
   This file is the external interface definition to the
   Price Performance license driver. This file is not
   maintained in /vobs/src/include. Please do not update
   it directly. Please consult someone in the TSW or PWT
   software groups to find the location of the source. */

#include <stdio.h>

#define EV_PRICE_PERF_STRUCT_SIZE       512

enum ev_PP_sw_port_type {
    ev_PP_VX4_port,
    ev_PP_VX5_port,
    ev_PP_VX6_port,
    ev_PP_FX1_port,
    ev_PP_UTL_port,
    ev_PP_unknown_port
};

enum ev_PP_error_codes {
    ev_PP_no_errors,
    ev_PP_missing_file,			/* config file not found on hardware tester */
    ev_PP_invalid_file,			/* encription failed or missing keywords */
    ev_PP_software_issue		/* used to identify a software issue */
};

enum ev_PP_test_options {
    ev_PP_no_test_options,
    ev_PP_scan_option =         0x1,    /* serial scan option */
    ev_PP_mto_option =          0x2,    /* memory test option */
    ev_PP_chfm_option =         0x4,    /* clock high frequency mode option */
    ev_PP_dsp_option =          0x8,    /* DSP send and capture */
    ev_PP_rth_option =          0x10,
    ev_PP_d3g_option =          0x20,
    ev_PP_diag_option =         0x40,   /* for SMC internal role */
    ev_PP_ssp_option =          0x80,   /* Swept S Parameter */
    ev_PP_all_options =         (ev_PP_scan_option | ev_PP_mto_option | ev_PP_chfm_option | ev_PP_dsp_option |
                                 ev_PP_rth_option  | ev_PP_d3g_option | ev_PP_diag_option | ev_PP_ssp_option)
};

enum ev_PP_frequency_levels {           /*      FX1     VX4     VX5     VX6 */
    ev_PP_SVM_Rate,                     /*      VX100,  VX156,  VX156,  VX200 */
    ev_PP_DVM_Rate,                     /*      VX200,  VX312,  VX312,  VX400 */
    ev_PP_DVM2_Rate,                    /*      N/A,    VX625,  VX625,  VX800 */
    ev_PP_DVM4_Rate,                    /*      N/A,    VX1600 */
    ev_PP_DVM6_Rate,                    /*      N/A,    N/A,    N/A,    VX2400 */
    ev_PP_DVM8_Rate,                    /*      N/A,    N/A,    VX2500, VX3200 */
    ev_PP_MaxFrequencyLevel
};

struct evPricePerfStruct {
    public:
	ev_PP_error_codes Init(int, int, int, int);
        ev_PP_error_codes DownGrade(const char *path_file);
			/* Interface for system software checks */
	bool TestOptionByName(const char *name) const;
	int GetNumBoardsLicensed(const char *name) const;
        ev_PP_test_options GetTestOptions() const;
			/* Interface for diagnostic checks */
	ev_PP_frequency_levels GetDiagFreqLevel(int channel) const;
	ev_PP_test_options GetDiagTestOptions() const;
	int GetCertificationNum() const;

	void DisplayErrors(FILE *) const;
	int Id(char *, int) const;
    private:
	double Data[EV_PRICE_PERF_STRUCT_SIZE];
};

#endif		/* PRICE_PERFORMANCE_HXX */
