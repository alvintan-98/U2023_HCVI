
//-----------------------------------------------------------------------------
//
//  Module : dctm_ck.cxx
//  Purpose: Main Header file for dctm_ck class
//
//-----------------------------------------------------------------------------

#ifndef _DCTM_CK_HXX_
#define _DCTM_CK_HXX_

// IMPORT LIBRARIES ************************************************************
//#include <IDrivers/IDrivers.h>

//#include <tm_globals.hxx>
//#include <TMMid.hxx>
//#include <IDrivers/LTXdiags.hxx>
//#include <LTXdiags.hxx>


#include <diagDlogHelper.h>
#include <diagTestUtils.h>

// #include "UnisonDlog.h"

//#include "DvmChannelCard.h"
#include "dctm_dcv_connections.h"
#include "dctm_class_specs.h"

#include "./GnuPlot.h"



//Macro Definitions
#define DCTM_INFO_STRING_LEN 1024

// CONSTANT DECLARATION ********************************************************

static const int MAX_BREAK_STRING_LEN = 1024;
static const unsigned int CAGE0_THCTL_SLOT = 30;
static const unsigned int CAGE1_THCTL_SLOT = 62;

//TODO dynamically allocate this memory

// static double gs_dataArray[65536][2][4][4];   //65536 Meter,Range,Channel
// static double gs_dataArrayLowFreq[256][2][4][4];
// static double gs_dataArrayLowFreqSrc[256][4][4];
// static double gs_dataArraySrc[65536][4][4];
// static double gs_plotArray[65536][16];
// static double gs_plotArray1[65536][16];

#define DCTM_SYNC_DRV       0x11
#define DCTM_SYNC_RCV       0x12
#define DCTM_SYNC_TEST      0x13
#define DCTM_SYNC_READ      0x14
#define DCTM_CHAN_SEL       0x40
#define DCTM_TEST_REG       0x5f
#define DCTM_CH_CSR         0x80
#define HYDRA_TP_CNTL_REG   0x45

#define ADDRESS_64MEG   0x04000000

// DC IO Path Test Relay Group

enum D_IOPATH_TEST_RELAY_GROUP
{
    D_IOPATH_BACKPLANE_TEST_RELAY_GROUP,
    D_IOPATH_ANALOG_BUS_TEST_RELAY_GROUP,
    D_IOPATH_ONBOARD_TEST_RELAY_GROUP,
    D_IOPATH_CAL_BUS_TEST_RELAY_GROUP,
    D_IOPATH_CROSS_CHANNEL_TEST_RELAY_GROUP,
    D_IOPATH_TEST_GROUP_NUM
};

// DC Test Paths through Backplane relays

#define D_TEST_STRG_BP_BMH_DMHD_DMHD_GRD  "BMH_DMHD AB_BMH DMHD_DMHP DMHP_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_BMH_DMHD_DMHD_GRD  (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_AB_BMH | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_DMGH_BUF           "BMH_DMHD AB_BMH"
#define D_TEST_PATH_BP_DMGH_BUF           (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_AB_BMH)

#define D_TEST_STRG_BP_BMH_DMGH           "AB_BMH"
#define D_TEST_PATH_BP_BMH_DMGH           (DCTM_DC_CONN_RELAY_AB_BMH)

#define D_TEST_STRG_BP_BML_DMLD_DMLD_GRD  "BML_DMLD AB_BML DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_BML_DMLD_DMLD_GRD  (DCTM_DC_CONN_RELAY_BML_DMLD | DCTM_DC_CONN_RELAY_AB_BML | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_DMGL_BUF           "BML_DMLD AB_BML"
#define D_TEST_PATH_BP_DMGL_BUF           (DCTM_DC_CONN_RELAY_BML_DMLD | DCTM_DC_CONN_RELAY_AB_BML)

#define D_TEST_STRG_BP_BML_DMGL           "AB_BML"
#define D_TEST_PATH_BP_BML_DMGL           (DCTM_DC_CONN_RELAY_AB_BML)

#define D_TEST_STRG_BP_DSHF_BHF           "DSHF_BHF AB_BHF DSHF_DSHS DSHS_DMLD DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_DSHF_BHF           (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_AB_BHF | DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSHS_DMLD | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_DSLF_BLF           "DSLF_BLF AB_BLF DSLF_DSLS DSLS_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_DSLF_BLF           (DCTM_DC_CONN_RELAY_DSLF_BLF | DCTM_DC_CONN_RELAY_AB_BLF | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSLS_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_AB_BMH             "BMH_DMHD AB_BMH DMHD_DMHP DMHP_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_AB_BMH             (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_AB_BMH | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_AB_BML             "BML_DMLD AB_BML DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_AB_BML             (DCTM_DC_CONN_RELAY_BML_DMLD | DCTM_DC_CONN_RELAY_AB_BML | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_AB_BHF             "DSHF_BHF AB_BHF DSHF_DSHS DSHS_DMLD DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_AB_BHF             (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_AB_BHF | DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSHS_DMLD | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)

#define D_TEST_STRG_BP_AB_BLF             "DSLF_BLF AB_BLF DSLF_DSLS DSLS_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_BP_AB_BLF             (DCTM_DC_CONN_RELAY_DSLF_BLF | DCTM_DC_CONN_RELAY_AB_BLF | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSLS_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND)



// DC Test Paths through ABus relays

#define D_TEST_PATH_ABUS1_ABUS2     (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2)
#define D_TEST_PATH_ABUS3_ABUS4     (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB4_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4)

#define D_TEST_STRG_ABUS    ""
#define D_TEST_PATH_ABUS    (0)

#define D_ABUS_STRG_CHAN1  "AB1_AB12 AB1_AB2 AB2_HPML CAL_HPML HPML_DMLD DSCM_DMLD"
#define D_ABUS_PATH_CHAN1  (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DSCM_DMLD)

#define D_ABUS_STRG_CHAN2  "AB2_AB12 AB1_AB2 AB1_HPMH CAL_HPMH HPMH_DMHD DSCM_DMHD"
#define D_ABUS_PATH_CHAN2  (DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DSCM_DMHD)

#define D_ABUS_STRG_CHAN3  "AB3_AB34 AB3_AB4 AB4_HPML CAL_HPML HPML_DMLD DSCM_DMLD"
#define D_ABUS_PATH_CHAN3  (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4 | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DSCM_DMLD)

#define D_ABUS_STRG_CHAN4  "AB4_AB34 AB3_AB4 AB31_HPMH CAL_HPMH HPMH_DMHD DSCM_DMHD"
#define D_ABUS_PATH_CHAN4  (DCTM_DC_CONN_RELAY_BRD_AB4_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4 | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DSCM_DMHD)


// DC Test Paths through Onboard relays

#define D_TEST_STRG_OB_DMHD_DMHP   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DMHP_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_OB_DMHD_DMHP   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND )

#define D_TEST_STRG_OB_DMHP_DMLP   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DMHP_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_OB_DMHP_DMLP   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND )

#define D_TEST_STRG_OB_DMLD_DMLP   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMLD DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_OB_DMLD_DMLP   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMLD | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND )

#define D_TEST_STRG_OB_DMHD_DMLD   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DMHD_DMLD DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_OB_DMHD_DMLD   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHD_DMLD | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND )

#define D_TEST_STRG_OB_DMLP_GND    "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DMHP_DMLP DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_OB_DMLP_GND    (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND   )

#define D_TEST_STRG_OB_DSLS_DMLP   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DMHP_DMLP DSLS_DMLP HPML_DSLS CAL_HPML HPML_GND"
#define D_TEST_PATH_OB_DSLS_DMLP   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DSLS_DMLP | DCTM_DC_CONN_RELAY_HPML_DSLS | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)

#define D_TEST_STRG_OB_DSHS_DMHP   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DSHS_DMHP DSHS_DMLD HPML_DMLD CAL_HPML HPML_GND"
#define D_TEST_PATH_OB_DSHS_DMHP   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DSHS_DMHP | DCTM_DC_CONN_RELAY_DSHS_DMLD | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)

#define D_TEST_STRG_OB_DSHS_DMLD   "AB1_AB12 AB1_AB2 AB2_HPML CAL_HPML HPML_DMLD DSLS_DMHD DSHS_DMLD DSHS_DMHP DMHP_DMLP DMLP_GND DSDZ_GND BML_DMLD"
#define D_TEST_PATH_OB_DSHS_DMLD   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DSLS_DMHD | DCTM_DC_CONN_RELAY_DSHS_DMLD | DCTM_DC_CONN_RELAY_DSHS_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP  | DCTM_DC_CONN_RELAY_DMLP_GND| DCTM_DC_CONN_RELAY_DSDZ_GND  | DCTM_DC_CONN_RELAY_BML_DMLD)

#define D_TEST_STRG_OB_DSLS_DMHD   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DSLS_DMHD DMLD_DMLP DSLS_DMLP HPML_DMLD CAL_HPML HPML_GND"
#define D_TEST_PATH_OB_DSLS_DMHD   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DSLS_DMHD | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DSLS_DMLP | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)

#define D_TEST_STRG_OB_DSCM_DMHD  "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DSCM_DMHD"
#define D_TEST_PATH_OB_DSCM_DMHD  ( DCTM_DC_CONN_RELAY_BRD_AB1_AB12 |                                 DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DSCM_DMHD )

#define D_TEST_STRG_OB_DSCM_DMLD  "AB1_AB12 AB1_AB2 AB2_HPML CAL_HPML HPML_DMLD DSCM_DMLD"
#define D_TEST_PATH_OB_DSCM_DMLD  ( DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 |DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DSCM_DMLD )

#define D_TEST_STRG_OB_DSHF_DSHS "AB1_AB12 AB1_HPMH AB3_HPMH DSHS_BHS DSHF_BHF AB_BHF DSHS_DMHP DMHP_DMLP DMLP_GND DSHF_DSHS"
#define D_TEST_PATH_OB_DSHF_DSHS (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_AB_BHF | DCTM_DC_CONN_RELAY_DSHS_DMHP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSHF_DSHS  )

#define D_TEST_STRG_OB_DSLF_DSLS "AB1_AB12 AB1_HPMH AB3_HPMH AB1_AB2 AB3_AB4 DSLS_BLS DSLF_BLF AB_BLF DSLS_DMLP DMLP_GND DSLF_DSLS"
#define D_TEST_PATH_OB_DSLF_DSLS (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2| DCTM_DC_CONN_RELAY_BRD_AB3_AB4 |DCTM_DC_CONN_RELAY_DSLS_BLS | DCTM_DC_CONN_RELAY_DSLF_BLF | DCTM_DC_CONN_RELAY_AB_BLF | DCTM_DC_CONN_RELAY_DSLS_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSLF_DSLS  )

#define D_TEST_STRG_OB_HPMH_DSHS   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DSHS DSHS_BHS DSHF_BHF DSHF_DSHS"
#define D_TEST_PATH_OB_HPMH_DSHS   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSHF_DSHS  )

#define D_TEST_STRG_OB_HPML_DSLS  "AB1_AB12 AB1_AB2 AB2_HPML CAL_HPML HPML_DSLS"
#define D_TEST_PATH_OB_HPML_DSLS  ( DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 |DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DSLS )

#define D_TEST_STRG_OB_HPMH_DMHD   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMLD DMLD_DMLP DMLP_GND DSDZ_GND"
#define D_TEST_PATH_OB_HPMH_DMHD   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMLD | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND )

#define D_TEST_STRG_OB_HPML_DMLD  "AB1_AB12 AB1_AB2 AB2_HPML CAL_HPML HPML_DMLD DSCM_DMLD"
#define D_TEST_PATH_OB_HPML_DMLD  ( DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 |DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DSCM_DMLD )

#define D_TEST_STRG_OB_HPML_GND   "AB1_AB12 AB1_AB2 AB2_HPML HPML_GND"
#define D_TEST_PATH_OB_HPML_GND   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)

#define D_TEST_STRG_OB_CAL_HPMH   "AB1_AB12 AB1_HPMH CAL_HPMH HPMH_DMHD DMHD_DMHP DSHS_DMHP DSHS_DMLD HPML_DMLD CAL_HPML HPML_GND"
#define D_TEST_PATH_OB_CAL_HPMH   (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DSHS_DMHP | DCTM_DC_CONN_RELAY_DSHS_DMLD | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND)

#define D_TEST_STRG_OB_CAL_HPML  "AB1_AB12 AB1_AB2 AB2_HPML CAL_HPML HPML_DMLD DSCM_DMLD"
#define D_TEST_PATH_OB_CAL_HPML  ( DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 |DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DSCM_DMLD )


// DC Test Paths through Cal Bus relays

#define D_TEST_STRG_CAL_3458A_FH       "3458A_FH AB1_HPMH AB1_AB2 AB2_HPML 3458A_FL"
#define D_TEST_PATH_CAL_3458A_FH       (DCTM_DC_CONN_RELAY_BRD_3458A_FH | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_3458A_FL)

#define D_TEST_STRG_CAL_3458A_FL       "3458A_FH AB1_HPMH AB1_AB2 AB2_HPML 3458A_FL"
#define D_TEST_PATH_CAL_3458A_FL       (DCTM_DC_CONN_RELAY_BRD_3458A_FH | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_3458A_FL)

#define D_TEST_STRG_CAL_34401_FH       "34401_FH AB1_HPMH AB1_AB2 AB2_HPML 34401_FL"
#define D_TEST_PATH_CAL_34401_FH       (DCTM_DC_CONN_RELAY_BRD_34401_FH | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_34401_FL)

#define D_TEST_STRG_CAL_34401_FL       "34401_FH AB1_HPMH AB1_AB2 AB2_HPML 34401_FL"
#define D_TEST_PATH_CAL_34401_FL       (DCTM_DC_CONN_RELAY_BRD_34401_FH | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_34401_FL)

// DC Test Paths through CrossChannel relays
// Note Cross Channel test relay is controlled by odd channel while some of test path is in even channel.

#define  D_TEST_STRG_CROSS_DSHS_DMHD    "34401_FH AB1_HPMH CAL_HPMH HPMH_DMHD DSHS_DMHD CAL_HPML HPML_DMLD BMH_DMHD BML_DMLD"
#define  D_TEST_PATH_CROSS_DSHS_DMHD  (DCTM_DC_CONN_RELAY_BRD_34401_FH | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_DSHS_DMHD| DCTM_DC_CONN_RELAY_BRD_CAL_HPML  | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD)

#define  D_TEST_STRG_CROSS_DSLS_DMLD    "34401_FH AB1_HPMH CAL_HPMH HPMH_DMHD DSHS_DMHD CAL_HPML HPML_DMLD BMH_DMHD BML_DMLD"
#define  D_TEST_PATH_CROSS_DSLS_DMLD  (DCTM_DC_CONN_RELAY_BRD_34401_FH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH |DCTM_DC_CONN_RELAY_BRD_CAL_HPMH | DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_DSLS_DMLD | DCTM_DC_CONN_RELAY_HPMH_DMHD | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD)






// These are the EVEN channel relays

#define D_TEST_PATH_CROSS_CHAN_EVEN_GND    (DCTM_DC_CONN_RELAY_DSHS_DMHP | DCTM_DC_CONN_RELAY_DSLS_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND | DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD)

//static int brdSerialNum;

#define CHICKLET_LED_ON 1
#define DZ1_ENB         2
#define DZ2_ENB         4
#define DZ3_ENB         8
#define DZ4_ENB         0x10
#define TP1             0x20
#define TP2             0x40
#define DC_ENB          0x80

#define TP1_DRIVE_0     0x2a00
#define TP1_DRIVE_1     0x2b00
#define TP2_DRIVE_0     0x002a
#define TP2_DRIVE_1     0x002b

// CLASS DECLARATION ***********************************************************
class SpectralSrcMsr; // Pre-declaration

class dctm_ck
{
   friend class SpectralSrcMsr;
   public:

      dctm_ck( void );
      ~dctm_ck( void );
      bool Execute( int slot );

      int                              UserSelected_SlotNums;
      int                              UserSelected_ChannelNums;
      int                              UserSelected_RangeNums;
      bool                             UserSelected_SingleStepMode;
      int                              UserSelected_BreakInTestNum;
      int                              BoardBaseLineNum;
      bool                             UserSelected_Enable_AllTests;
      bool                             UserSelected_Enable_All_DCTests;
      bool                             UserSelected_Enable_All_ACTests;
      bool                             UserSelected_Enable_Alive_Temperature;
      bool                             UserSelected_Enable_Alive_Registers;
      bool                             UserSelected_Enable_Alive_Memory;
      bool                             UserSelected_Enable_Alive_InternalVoltages;
      bool                             UserSelected_Enable_Alive_CratePowerVoltages;
      bool                             UserSelected_Enable_Ranges_DCSourceCoarseDac;
      bool                             UserSelected_Enable_Ranges_DCSourceFineDac;
      bool                             UserSelected_Enable_Ranges_DCSourceCommonModeDac;
      bool                             UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput;
      bool                             UserSelected_Enable_Ranges_DCSourceFullDiffOutput;
      bool                             UserSelected_Enable_Differential_DCSourceCMRRDac;
      bool                             UserSelected_Enable_Differential_DCSourceDigitalRamp;
      bool                             UserSelected_Enable_Differential_DCSourceTrigger;
      bool                             UserSelected_Enable_Differential_DCSourceNoise;
      bool                             UserSelected_Enable_Differential_DCSourceSlewRateSettling;
      bool                             UserSelected_Enable_Differential_DCSourceBuckRefDac;
      bool                             UserSelected_Enable_Differential_DCSourceCurrentClamps;
      bool                             UserSelected_Enable_Differential_DCMeasureCMRR;
      bool                             UserSelected_Enable_Differential_DCMeasureFilters;
      bool                             UserSelected_Enable_Differential_DCMeasureTrigger;
      bool                             UserSelected_Enable_Differential_DCMeasureClampedInputs;
      bool                             UserSelected_Enable_Differential_DCMeasureLinearity;
      bool                             UserSelected_Enable_Differential_DCMeasureNoise;
      bool                             UserSelected_Enable_Differential_DCMeasureRanges;
      bool                             UserSelected_Enable_DCPaths_BackplaneRelayConnections;
      bool                             UserSelected_Enable_DCPaths_CalBusRelayConnections;
      bool                             UserSelected_Enable_DCPaths_AnalogBusRelayConnections;
      bool                             UserSelected_Enable_DCPaths_OnboardRelayConnections;
      bool                             UserSelected_Enable_DCPaths_CrossChannelRelayConnections;
      bool                             UserSelected_Enable_Paths_DUTIO;
      bool                             UserSelected_Enable_DCPresent_HP3458A;
      bool                             UserSelected_Enable_DCPresent_MeterCable;
      bool                             UserSelected_FactoryTestMode;
      bool                             UseTestTool;
      bool                             EnableLowFrequencyNoiseTest;
      bool                             EnableNoisePlots;
      bool                             Parameter_SimDataAvailable;
      bool                             DumpTestNameListToDataView;
      bool                             UserSelected_Enable_ACPaths_ShuntRelayConnections;
      bool                             UserSelected_Enable_ACPaths_AnalogBusRelayConnections;
      bool                             UserSelected_Enable_ACPaths_NullRelayConnections;
      bool                             UserSelected_Enable_ACMeter_Ranges;
      bool                             UserSelected_Enable_ACMeter_InputImpedance;
      bool                             UserSelected_Enable_ACMeter_AlternateClocking;
      bool                             UserSelected_Enable_ACMeter_SyncBus;
      bool                             UserSelected_Enable_ACMeter_LowPassFilter;
      bool                             UserSelected_Enable_ACMeter_Spectrum;
      bool                             UserSelected_Enable_ACMeter_Null_Spectrum;
      bool                             UserSelected_Enable_ACMeter_CMRR;
      bool                             UserSelected_Enable_ACMeter_InputMode;
      bool                             UserSelected_Enable_ACSource_Ranges_SineDAC;
      bool                             UserSelected_Enable_ACSource_Ranges_CorrectionDAC;
      bool                             UserSelected_Enable_ACSource_Ranges_ComModeDAC;
      bool                             UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC;
      bool                             UserSelected_Enable_ACSource_HarmonicCorrection;
      bool                             UserSelected_Enable_ACSource_NotchFilter;
      bool                             UserSelected_Enable_ACSource_LowPassFilter;
      bool                             UserSelected_Enable_ACSource_SyncBus;
      bool                             UserSelected_Enable_ACSource_OutputImpedance;
      bool                             UserSelected_Enable_ACSource_ShortCircuitCurrent;
      bool                             UserSelected_Enable_ACLoopBack_Ranges;
      bool                             UserSelected_Enable_ACLoopBack_SamplingRates;
      bool                             UserSelected_Enable_ACLoopBack_NullMode;
      bool                             UserSelected_Enable_ACLoopBack_ComModeSource;
      bool                             UserSelected_Enable_ACLoopBack_WithLoad;
      bool                             UserSelected_Enable_ACLoopBack_Spectrum;
      bool                             Extend_ACSource_NotchFilter;
      bool                             Extend_ACLoopBack_Spectrum;
      bool                             Enable_ACInstrument;
      bool                             Plot_AC_Meter_Ranges;
      bool                             Plot_AC_Meter_AlternateClocking;
      bool                             Plot_AC_Meter_SyncBus;
      bool                             Plot_AC_Meter_LowPassFilter;
      bool                             Plot_AC_Meter_Spectrum;
      bool                             Plot_AC_Meter_InputMode;
      bool                             Plot_AC_SourceRangesSineDAC;
      bool                             Plot_AC_SourceRangesCorrectionDAC;
      bool                             Plot_AC_SourceHarmonicCorrection;
      bool                             Plot_AC_SourceNotchFilterFFT;
      bool                             Plot_AC_SourceNotchFilterFreqResponse;
      bool                             Plot_AC_LoopBack_NullMode;
      bool                             Plot_AC_LoopBack_Spectrum;
      bool                             Plot_AC_Source_LowPassFilterFreqResponse;
      DctmPnuPlot*                         pPlot;

      int                                 ConnectionMode;
      enum                                EnumConnectionMode
      {
         ONBOARD_MODE=0,
         SPECIALITY_MODE,
         BACKPLANE_MODE,
         BACKPLANEHCLB_MODE,
         ABUS_MODE
      }; // enum EnumConnectionMode

      int                                 DebugACSrcBitMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

      int                                 DebugACMsrBitMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

      int                                 DebugACLoopBackMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

      int                                 DebugDCBitMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

private:
      int                                 METER_BOX_GPIB_ADDR; // assigned to 24 in the constructor
      EV_String                           Test_Name;
      EV_String                           Test_Schematic;
      int                                 Test_BreakInTestNum;

      unsigned short                      DctmBaseLineNumber;

      EV_String                           DctmPartNumberString;
      EV_String                           DctmBoardVersionString;
      unsigned int                        DctmBoardVersionNumber;
      EV_String                           DctmBoardRevisionString;
      EV_String                           DctmBoardVersionRevisionString;
      EV_String                           DctmBoardSerialNumberString;
      int                                 DctmBoardSerialNumber;

      unsigned int                        actm_present;

      EV_String                           ActmPartNumberString;
      EV_String                           ActmBoardVersionString;
      unsigned int                        ActmBoardVersionNumber;
      EV_String                           ActmBoardRevisionString;
      EV_String                           ActmBoardVersionRevisionString;
      EV_String                           ActmBoardSerialNumberString;
      int                                 ActmBoardSerialNumber;

      int                                 Test_SlotNum;
      int                                 Test_ChanNum;
      unsigned int                        thctl_slot;

      int                                 DUT_SlotNum;
      int                                 DUT_ChanNum;

      int                                 Parameter_RangeNum;
      EV_String                           Parameter_Name;
      EV_String                           Parameter_Description;
      EV_String                           Parameter_DiagSignalName;
      int                                 Parameter_GuardBandPercent;
      double                            Parameter_Flt_Target;
      double                            Parameter_Flt_Value;
      EV_String                           Parameter_Units;
      double                            Parameter_Flt_Max;
      double                            Parameter_Flt_Min;
      int                                 Parameter_Int_Target;
      int                                 Parameter_Int_Value;
      int                                 Parameter_Int_Max;
      int                                 Parameter_Int_Min;
      bool                             Parameter_PassFail_Target;
      bool                             Parameter_PassFail_Value;
      int                                 Parameter_CompareEnum;
      int                                 DlogParameterCount;
      int                                 DlogFailCount;
      bool                             IsTesterSimulated;
      //StiVi*                              pOviDriver;
      //UINT                                OviSlot;
      //StiSba*                             pSbaDriver;
      //UINT                                SbaSlot;
      Dctm*                               pDctmDriver;
      DctmBoard*                          pDctmBoard;
 //     StiMeterMan*                        pMeterManDriver;
      DctmSpecs*                          pDCSpecs;
      DctmSpecs*                          pACSpecs;
      bool                             isSIOBlockPresent;

      enum                                EnumLoadboardStatus
      {
         EXMXLX_SQUARE_LB = 0,
         CXMX20C_ROUND_LB,
         DX_LB,
         HVLB,
         HCLB,
         UILB2,
         NO_BOARD_PRESENT
      }; // enum EnumLoadboardStatus

      diagDlogHelper*                     pDlog;
      diagTestUtils*                      pUtil;
      DctmDcvConnections*                 pConnections;
      SpectralSrcMsr*                     pACInstrument;
      EnumLoadboardStatus                 LoadBoardStatus;
      LB_TYPE                             CurrentLoadBoardType;
      bool                                IsLoadBoardPresent;
      unsigned int                        ChickletStatus;
      unsigned int                        ChickletSlot;

//	  DCV::UnisonDlog*                         pUDlog;


      // Here is the member function requested by the programmer.
      bool           IsUserSelectedSlot( int slotNum);
      bool           IsUserSelectedChannel( int chanNum);
      bool           IsUserSelectedRange( int rngNum);
      bool           IsUserSelectedTest();
      bool           HasUserRequestedReset();
      bool           TesterConfigurationChecks();
      bool           BoardSafetyChecks();
      bool           Alive_BoardID();
      bool           Alive_EEProm();
      bool           Alive_FPGA();
      bool           Alive_Temperature();
      bool           Alive_Registers();
      bool           Alive_Memory();
      bool           Alive_InternalVoltages();
      bool           Alive_CratePowerVoltages();
      bool           Ranges_DCSourceCoarseDac();
      bool           Ranges_DCSourceFineDac();
      bool           Ranges_DCSourceCommonModeDac();
      bool           Ranges_DCSourcePsuedoDiffOutput();
      bool           Ranges_DCSourceFullDiffOutput();
      bool           Differential_DCSourceCMRRDac();
      bool           Differential_DCSourceDigitalRamp();
      bool           Differential_DCSourceTrigger();
      bool           Differential_DCSourceNoise();
      bool           Differential_DCSourceSlewRateSettling();
      bool           Differential_DCSourceBuckRefDac();
      bool           Differential_DCSourceCurrentClamps();
      bool           Differential_DCMeasureCMRR();
      bool           Differential_DCMeasureFilters();
      bool           Differential_DCMeasureTrigger();
      bool           Differential_DCMeasureClampedInputs();
      bool           Differential_DCMeasureLinearity();
      bool           Differential_DCMeasureNoise();
      bool           Differential_DCMeasureRanges();
      bool           DCPaths_IORelayConnections();
      bool           Paths_DUTIO();
      bool           DCPresent_HP3458A();
      bool           DCPresent_MeterCable();
      bool			AC_Src_Mtr_Loopback();
      double            ArraySumSquare(const double *data,unsigned int size) ;
      double            ArrayAverage(const double *data,unsigned int size);
      double            ArrayPeak_to_Peak(const double *data,unsigned int size);
      double            ArrayRMS(const double *data, unsigned int size);
      double            ArrayRemoveDC(double *data,unsigned int size);
      //void              SsbaAbus1Abus2CalForceLo(unsigned int slot, bool connect);
      //void              SsbaAbus3Abus4CalForceHi(unsigned int slot, bool connect);
      //void              SsbaAbus1CalForceHiLo(unsigned int slot, bool connect);
      //void              SsbaAbus1Gnd(unsigned int slot, bool connect);
      //void              SsbaAbus2Abus4Gnd(unsigned int slot, bool connect);
      //void              SsbaAbus1Abus3Gnd(unsigned int slot, bool connect);
      bool           SetDCTMWaveformAndGetACMeasureArray(int WaveFormType,unsigned int Ovi_Chan,double Period,double NumofPeriods,double Amplitude,int DCTM_Samples,double *gs_dataArray,SYNCBUS_LINE synbusline,int delay=0 );
      bool              ACPaths_ShuntRelayConnections();
      bool              ACPaths_AnalogBusRelayConnections();
      bool              ACPaths_NullRelayConnections();
      bool           ACMeter_Ranges();
      //bool           ACMeter_Clamp();
      bool           ACMeter_InputImpedance();
      bool           ACMeter_AlternateClocking();
      bool           ACMeter_SyncBus();
      bool           ACMeter_LowPassFilter();
      bool           ACMeter_Spectrum();
      bool           ACMeter_Null_Spectrum();
      bool           ACMeter_CMRR();
      bool           ACMeter_InputMode();
      bool           ACSource_Ranges_SineDAC();
      bool           ACSource_Ranges_CorrectionDAC();
      bool           ACSource_Ranges_ComModeDAC();
      bool           ACSource_Ranges_ComModeTrimDAC();
      bool           ACSource_HarmonicCorrection();
      bool           ACSource_NotchFilter();
      bool           ACSource_LowPassFilter();
      bool           ACSource_SyncBus();
      bool           ACSource_OutputImpedance();
      bool           ACSource_ShortCircuitCurrent();
      bool           ACLoopBack_SamplingRates();
      bool           ACLoopBack_NullMode();
      bool           ACLoopBack_ComModeSource();
      bool           ACLoopBack_Spectrum();
      // Misc...
      void           Set_Meter_Config_Voltage_DC(double voltage);
      bool           CorrectHarmForNotch( DCTM_ASRC_NOTCH notchEnum, int fundBin, double* freqMagDataArray, unsigned int freqDataLen );
      bool           ReadDctmDCMeter(double* hiMeter, double* loMeter, int numAverages, double range=11.0 );
      void              FillACSourceParameterStrings( char* paramSufix, char* descriptPrefix, DCTM_ASRC_FREQ freqEnum, int harm, int amplEnum, DCTM_ASRC_DIRECTION directEnum, DCTM_ASRC_NOTCH notchEnum, DCTM_ASRC_CONN connEnum );

      // Dctm Variables
      static const int  ACMsrNumRngs = DCTM_AMSR_RANGE_NUM;
      static const int  ACSrcNumRngs = DCTM_ASRC_RANGE_NUM;

      static const int  ACMsrNumFreqs = DCTM_AMSR_FREQ_NUM;
      static const int  ACSrcNumFreqs = DCTM_ASRC_FREQ_NUM;

      static const int  ACNotchNumFreqs = DCTM_ASRC_NOTCH_NUM;

      double ACMsrRngMaxV[ACMsrNumRngs+1];   // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise )
      double ACSrcRngMaxV[ACSrcNumRngs+1];   // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise )

      double ACMsrFreqs[ACMsrNumFreqs+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise )
      double ACSrcFreqs[ACSrcNumFreqs+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise )
      double ACNotchFreqs[ACSrcNumFreqs+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise )
}; // class dctm_ck

// Spectral class is a freind of dctm_ck class
#include "dctm_class_SpectralSrcMsr.h"

#endif // _DCTM_CK_HXX_

