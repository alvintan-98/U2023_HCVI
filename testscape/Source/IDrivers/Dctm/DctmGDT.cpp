//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2007-06-22 jvf   SPR 113322 - created
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include "DctmGDT.h"
#include "Dctm.h"
#include "InitTester.h"
#include "tester_resource.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS / DECLARATIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver
#define dctm    ((Dctm*)GetIDriverPointer(TH_SLOT_DCTM))

// slot and pin
#define SLOT(c) (dctm->GetSlotFromPin(c - DCTM_1_HF + 1, TH_SLOT_DCTM))
#define PIN(c)  ((((unsigned short)((c - DCTM_1_HF) / DCTM_RESOURCES_PER_CHANNEL)) % DCTM_CHANNELS_PER_SLOT) + 1)

// panel
#define DCTM_ADJACENT_RELAYS_OBJECT_NUM 2

// external references
extern iDctm idctm;

// relays
struct DCTM_RELAYS_ADJACENT
{
  short relay1;
  short relay2;
  short object[DCTM_ADJACENT_RELAYS_OBJECT_NUM];
};

// format
static char str[100];

// paths enabled
bool DctmPathsEnabled = false;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC DATA
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dc objects
enum DCTM_DC_OBJECTS
{
  // nodes
  DBMH, DBML, DBHS, DBHF, DBLF, DBLS, DBDZ, AB1, AB2, DMH, DPH, DPL, DML, DHS, DHF, DLF, DLS, DCM, DGND, // nodes
  DCTM_DC_NODES_NUM,                                                                                     // # nodes
  // lines and circles                                                                                   
  DMH_L1, DMH_C1, DMH_L2, DMH_L6, DMH_C6, DMH_L7,                                                        // DMH
  DPH_L1, DPH_C1, DPH_L2,                                                                                // DPH
  DPL_L1, DPL_C1, DPL_L2, DPL_C2, DPL_L3,                                                                // DPL
  DML_L1, DML_C1, DML_L2, DML_L6, DML_C6, DML_L7,                                                        // DML
  DHS_L1, DHS_C1, DHS_L2, DHS_C2, DHS_L3, DHS_L7,                                                        // DHS
  DHF_L1, DHF_C1, DHF_L5, DHF_L6, DHF_C6, DHF_L7,                                                        // DHF
  DLF_L1, DLF_C1, DLF_L5, DLF_L6, DLF_C6, DLF_L7,                                                        // DLF
  DLS_L1, DLS_C1, DLS_L2, DLS_C2, DLS_L3, DLS_L7,                                                        // DLS
  DDZ_L1, DDZ_L2, DDZ_C2, DDZ_L5, DDZ_L7,                                                                // DDZ
  DPH_DHS_L1, DPH_DHS_L2, DPL_DLS_L1, DPL_DLS_L2, DPL_DDZ_L1, DPL_DDZ_L2,                                // INTERNAL
  DML_AB_L1, DHF_AB_L1, DMH_AB_L1, DLF_AB_L1, DML_AB_C1, DHF_AB_C1, DMH_AB_C1, DLF_AB_C1,                // AB (DUT)
  AB1_L1, AB1_L2, AB1_C2, AB1_L3, AB2_L1, AB2_L2, AB2_C2, AB2_L3, AB1_AB2_L1, AB1_AB2_L2,                // AB
  DCTM_DC_OBJECTS_NUM,                                                                                                                                                                            // # objects
  _o_                                                                                                                                                                                             // undefined
};

// dc objects tags
const char* DctmDCObjects[] =
{
  // nodes
  "DBMH", "DBML", "DBHS", "DBHF", "DBLF", "DBLS", "DBDZ", "AB1", "AB2", "DMH", "DPH", "DPL", "DML", "DHS", "DHF", "DLF", "DLS", "DCM", "DGND",  // nodes
  "",                                                                                                                                           // # nodes
  // lines and circles                                                                                         
  "DMH_L1", "DMH_C1", "DMH_L2", "DMH_L6", "DMH_C6", "DMH_L7",                                                                                   // DMH
  "DPH_L1", "DPH_C1", "DPH_L2",                                                                                                                 // DPH
  "DPL_L1", "DPL_C1", "DPL_L2", "DPL_C2", "DPL_L3",                                                                                             // DPL
  "DML_L1", "DML_C1", "DML_L2", "DML_L6", "DML_C6", "DML_L7",                                                                                   // DML
  "DHS_L1", "DHS_C1", "DHS_L2", "DHS_C2", "DHS_L3", "DHS_L7",                                                                                   // DHS
  "DHF_L1", "DHF_C1", "DHF_L5", "DHF_L6", "DHF_C6", "DHF_L7",                                                                                   // DHF
  "DLF_L1", "DLF_C1", "DLF_L5", "DLF_L6", "DLF_C6", "DLF_L7",                                                                                   // DLF
  "DLS_L1", "DLS_C1", "DLS_L2", "DLS_C2", "DLS_L3", "DLS_L7",                                                                                   // DLS
  "DDZ_L1", "DDZ_L2", "DDZ_C2", "DDZ_L5", "DDZ_L7",                                                                                             // DDZ
  "DPH_DHS_L1", "DPH_DHS_L2", "DPL_DLS_L1", "DPL_DLS_L2", "DPL_DDZ_L1", "DPL_DDZ_L2",                                                           // INTERNAL
  "DML_AB_L1", "DHF_AB_L1", "DMH_AB_L1", "DLF_AB_L1", "DML_AB_C1", "DHF_AB_C1", "DMH_AB_C1", "DLF_AB_C1",                                       // AB (DUT)
  "AB1_L1", "AB1_L2", "AB1_C2", "AB1_L3", "AB2_L1", "AB2_L2", "AB2_C2", "AB2_L3", "AB1_AB2_L1", "AB1_AB2_L2",                                   // AB
};

// dc objects per relay
#define DCTM_DC_OBJECTS_RELAY_NUM 14
DCTM_DC_OBJECTS DctmDCRelayObjects[DCTM_DC_RELAY_NUM][DCTM_DC_OBJECTS_RELAY_NUM] =
{
  // channel based relays
  /*  0 BMH_DMHD  */    { DMH,        DBMH,       DMH_L1,     DMH_C1,     DMH_L2,     DMH_L6,     DMH_C6,     DMH_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  1 BML_DMLD  */    { DML,        DBML,       DML_L1,     DML_C1,     DML_L2,     DML_L6,     DML_C6,     DML_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  2 DSHS_BHS  */    { DHS,        DBHS,       DHS_L1,     DHS_C1,     DHS_L2,     DHS_C2,     DHS_L3,     DHS_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  3 DSHF_BHF  */    { DHF,        DBHF,       DHF_L1,     DHF_C1,     DHF_L5,     DHF_L6,     DHF_C6,     DHF_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  4 DSLF_BLF  */    { DLF,        DBLF,       DLF_L1,     DLF_C1,     DLF_L5,     DLF_L6,     DLF_C6,     DLF_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  5 DSLS_BLS  */    { DLS,        DBLS,       DLS_L1,     DLS_C1,     DLS_L2,     DLS_C2,     DLS_L3,     DLS_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  6 DSDZ_BDZ  */    { DBDZ,       DCM,        DDZ_L1,     DDZ_L2,     DDZ_C2,     DDZ_L5,     DDZ_L7,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  7 AB_BML    */    { DBML,       DML_C6,     DML_L7,     DML_AB_L1,  DML_AB_C1,  AB1_L1,     DHF_AB_C1,  _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  8 AB_BHF    */    { DBHF,       DHF_C6,     DHF_L7,     DHF_AB_L1,  DHF_AB_C1,  _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /*  9 AB_BMH    */    { DBMH,       DMH_C6,     DMH_L7,     DMH_AB_L1,  DMH_AB_C1,  _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 10 AB_BLF    */    { DBLF,       DLF_C6,     DLF_L7,     DLF_AB_L1,  DLF_AB_C1,  AB2_L1,     DMH_AB_C1,  _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 11 DMHD_DMHP */    { DMH,        DPH,        DMH_L1,     DMH_C1,     DPH_L1,     DPH_C1,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 12 DMHP_DMLP */    { DPH,        DPL,        DPH_L1,     DPH_C1,     DPL_L1,     DPL_C1,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 13 DMLD_DMLP */    { DML,        DPL,        DML_L1,     DML_C1,     DPL_L1,     DPL_C1,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 14 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 15 DMLP_DSDZ */    { DPL,        DGND,       DPL_L1,     DPL_C1,     DPL_L2,     DPL_C2,     DPL_DDZ_L1, DPL_DDZ_L2, DDZ_L1,     DDZ_L2,     DDZ_C2,     _o_,        _o_,        _o_ },
  /* 16 DSLS_DMLP */    { DPL,        DLS,        DPL_L1,     DPL_C1,     DPL_L2,     DPL_C2,     DPL_L3,     DPL_DLS_L1, DPL_DLS_L2, DLS_L1,     DLS_C1,     DLS_L2,     DLS_C2,     _o_ },
  /* 17 DSHS_DMHP */    { DPH,        DHS,        DPH_L1,     DPH_C1,     DPH_L2,     DPH_DHS_L1, DPH_DHS_L2, DHS_L1,     DHS_C1,     DHS_L2,     DHS_C2,     _o_,        _o_,        _o_ },
  /* 18 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 19 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 20 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 21 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 22 DSHF_DSHS */    { DHF,        DHS,        DHF_L1,     DHF_C1,     DHS_L1,     DHS_C1,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 23 DSLF_DSLS */    { DLF,        DLS,        DLF_L1,     DLF_C1,     DLS_L1,     DLS_C1,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 24 DSDZ_GND  */    { DCM,        DGND,       DDZ_L1,     DDZ_L2,     DDZ_C2,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 25 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 26 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 27 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 28 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 29 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 30 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 31 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  // board based relays                                                                                                                                                                  
  /* 32 AB1_AB12  */    { AB1,        AB1_C2,     AB1_L3,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 33 AB2_AB12  */    { AB2,        AB2_C2,     AB2_L3,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 34 AB3_AB34  */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 35 AB4_AB34  */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 36 AB1_AB2   */    { AB1_C2,     AB1_AB2_L1, AB1_AB2_L2, AB2_C2,     _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 37 AB3_AB4   */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 38 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 39 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 40 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 41 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 42 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 43 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 44 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 45 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 46 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 47 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
  /* 48 n/a       */    { _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_,        _o_ },
};

DCTM_RELAYS_ADJACENT DctmDCAdjacentRelays[] =
{
  { DCTM_DC_RELAY_AB_BML, DCTM_DC_RELAY_BRD_AB1_AB12, { AB1_L2, AB1_C2 } },
  { DCTM_DC_RELAY_AB_BML, DCTM_DC_RELAY_BRD_AB3_AB34, { AB1_L2, AB1_C2 } },
  { DCTM_DC_RELAY_AB_BML, DCTM_DC_RELAY_BRD_AB1_AB2,  { AB1_L2, AB1_C2 } },
  { DCTM_DC_RELAY_AB_BML, DCTM_DC_RELAY_BRD_AB3_AB4,  { AB1_L2, AB1_C2 } },
  { DCTM_DC_RELAY_AB_BHF, DCTM_DC_RELAY_BRD_AB1_AB12, { AB1_C2, AB1_L2 } },
  { DCTM_DC_RELAY_AB_BHF, DCTM_DC_RELAY_BRD_AB3_AB34, { AB1_C2, AB1_L2 } },
  { DCTM_DC_RELAY_AB_BHF, DCTM_DC_RELAY_BRD_AB1_AB2,  { AB1_C2, AB1_L2 } },
  { DCTM_DC_RELAY_AB_BHF, DCTM_DC_RELAY_BRD_AB3_AB4,  { AB1_C2, AB1_L2 } },
  { DCTM_DC_RELAY_AB_BMH, DCTM_DC_RELAY_BRD_AB2_AB12, { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BMH, DCTM_DC_RELAY_BRD_AB4_AB34, { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BMH, DCTM_DC_RELAY_BRD_AB1_AB2,  { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BMH, DCTM_DC_RELAY_BRD_AB3_AB4,  { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BLF, DCTM_DC_RELAY_BRD_AB2_AB12, { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BLF, DCTM_DC_RELAY_BRD_AB4_AB34, { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BLF, DCTM_DC_RELAY_BRD_AB1_AB2,  { AB2_L2, AB2_C2 } },
  { DCTM_DC_RELAY_AB_BLF, DCTM_DC_RELAY_BRD_AB3_AB4,  { AB2_L2, AB2_C2 } },
};

#define DCTM_DC_ADJACENT_RELAYS_NUM (sizeof(DctmDCAdjacentRelays) / sizeof(DCTM_RELAYS_ADJACENT))


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC DATA
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ac objects
enum DCTM_AC_OBJECTS
{
  // nodes
  AMH, ABMH, ANH, ANL, AML, ABML, AHF, ABHF, ALF, ABLF, AGND, ACM, ADZ, ABDZ, AAB1, AAB2,                     // nodes
  DCTM_AC_NODES_NUM,                                                                                          // # nodes
  // lines and circles
  AMH_L1, AMH_C1, AMH_L2, AMH_L3, AMH_C3, AMH_L4, AMH_L5,                                                     // AMH
  ANH_L1, ANH_L2, ANH_L3,                                                                                     // ANH
  ANL_L1, ANL_L2, ANL_L3,                                                                                     // ANL
  AML_L1, AML_C1, AML_L2, AML_L3, AML_C3, AML_L4, AML_L5,                                                     // AML
  AMH_MX_L1, AML_MX_L1, AMX_C0, AMX_L1, AMX_C1, AMX_L2, AMX_C2, AMX_CM_L1, AMX_DZ_L1,                         // AMX
  AHF_L1, AHF_L2, AHF_C2, AHF_L3, AHF_C3, AHF_L4, AHF_L5,                                                     // AHF
  ALF_L1, ALF_L2, ALF_C2, ALF_L3, ALF_C3, ALF_L4, ALF_L5,                                                     // ALF
  ACM_L1, ACM_C1, ACM_L2, ACM_C2, ACM_L3,                                                                     // ACM
  ADZ_L1, ADZ_L2, ADZ_C2, ADZ_L3, ADZ_L5,                                                                     // ADZ
  AMH_AB_L1, ALF_AB_L1, AML_AB_L1, AHF_AB_L1,                                                                 // AB
  AAB1_C0, AAB1_L1, AAB1_C1, AAB1_L2, AAB1_C2, AAB1_L3, AAB1_C3,                                              // AB (BOARD)
  AAB2_C0, AAB2_L1, AAB2_C1, AAB2_L2, AAB2_C2, AAB2_L3, AAB2_C3,                                              // AB (BOARD)
  DCTM_AC_OBJECTS_NUM,                                                                                        // # objects
  _i_                                                                                                         // undefined
};

// ac object tags
const char* DctmACObjects[] =
{
  // nodes
  "AMH", "ABMH", "ANH", "ANL", "AML", "ABML", "AHF", "ABHF", "ALF", "ABLF", "AGND", "ACM", "ADZ", "ABDZ", "AAB1", "AAB2", // nodes
  "",                                                                                                                     // # nodes
  // lines and circles                                                                                                    
  "AMH_L1", "AMH_C1", "AMH_L2", "AMH_L3", "AMH_C3", "AMH_L4", "AMH_L5",                                                   // AMH
  "ANH_L1", "ANH_L2", "ANH_L3",                                                                                           // ANH
  "ANL_L1", "ANL_L2", "ANL_L3",                                                                                           // ANL
  "AML_L1", "AML_C1", "AML_L2", "AML_L3", "AML_C3", "AML_L4", "AML_L5",                                                   // AML
  "AMH_MX_L1", "AML_MX_L1", "AMX_C0", "AMX_L1", "AMX_C1", "AMX_L2", "AMX_C2", "AMX_CM_L1", "AMX_DZ_L1",                   // AMX
  "AHF_L1", "AHF_L2", "AHF_C2", "AHF_L3", "AHF_C3", "AHF_L4", "AHF_L5",                                                   // AHF
  "ALF_L1", "ALF_L2", "ALF_C2", "ALF_L3", "ALF_C3", "ALF_L4", "ALF_L5",                                                   // ALF
  "ACM_L1", "ACM_C1", "ACM_L2", "ACM_C2", "ACM_L3",                                                                       // ACM
  "ADZ_L1", "ADZ_L2", "ADZ_C2", "ADZ_L3", "ADZ_L5",                                                                       // ADZ
  "AMH_AB_L1", "ALF_AB_L1", "AML_AB_L1", "AHF_AB_L1",                                                                     // AB
  "AAB1_C0", "AAB1_L1", "AAB1_C1", "AAB1_L2", "AAB1_C2", "AAB1_L3", "AAB1_C3",                                            // AB (BOARD)
  "AAB2_C0", "AAB2_L1", "AAB2_C1", "AAB2_L2", "AAB2_C2", "AAB2_L3", "AAB2_C3"                                             // AB (BOARD)
};

// ac objects per relay
#define DCTM_AC_OBJECTS_RELAY_NUM 11
DCTM_AC_OBJECTS DctmACRelayObjects[DCTM_AC_RELAY_NUM][DCTM_AC_OBJECTS_RELAY_NUM] =
{
  // channel based
  /*  1 AMH_MH    */  { ABMH,         AMH_C3,       AMH_L4,       AMH_L5,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  2 AML_ML    */  { ABML,         AML_C3,       AML_L4,       AML_L5,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  3 AHF_HF    */  { ABHF,         AHF_C3,       AHF_L4,       AHF_L5,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  4 ALF_LF    */  { ABLF,         ALF_C3,       ALF_L4,       ALF_L5,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  5 ADZ_DZ    */  { ABDZ,         ADZ,          ADZ_L1,       ADZ_L2,       ADZ_C2,       ADZ_L3,       ADZ_L5,       _i_,          _i_,          _i_,          _i_ },
  /*  6 AMH_DUT   */  { AMH,          AMH_L1,       AMH_C1,       AMH_L2,       AMH_L3,       AMH_C3,       _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  7 AML_DUT   */  { AML,          AML_L1,       AML_C1,       AML_L2,       AML_L3,       AML_C3,       _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  8 AHF_DUT   */  { AHF,          AHF_L1,       AHF_L2,       AHF_C2,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /*  9 ALF_DUT   */  { ALF,          ALF_L1,       ALF_L2,       ALF_C2,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 10 ACM_LF    */  { ACM,          ACM_L1,       ACM_C1,       ACM_L2,       ACM_C2,       ALF_C2,       _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 11 ANH_HF    */  { ANH,          ANH_L1,       ANH_L2,       ANH_L3,       AHF_C2,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 12 ANL_LF    */  { ANL,          ANL_L1,       ANL_L2,       ANL_L3,       ALF_C2,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 13 AMH_MX    */  { AMH,          AMH_L1,       AMH_C1,       AMH_MX_L1,    AMX_C2,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 14 AML_MX    */  { AML,          AML_L1,       AML_C1,       AML_MX_L1,    AMX_C1,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 15 AMH_AB    */  { AMH_C3,       AMH_AB_L1,    AAB1_C0,      AAB1_L1,      AAB1_C1,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 16 AML_AB    */  { AML_C3,       AML_AB_L1,    AAB2_C1,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 17 AHF_AB    */  { AHF_C3,       AHF_AB_L1,    AAB1_C0,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 18 ALF_AB    */  { ALF_C3,       ALF_AB_L1,    AAB2_C0,      AAB2_L1,      AAB2_C1,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 19 AMX_GND   */  { AGND,         AMX_C2,       _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 20 AMX_DZ    */  { ADZ,          AMX_C1,       AMX_DZ_L1,    ADZ_L1,       ADZ_L2,       ADZ_C2,       _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 21 AMX_CM    */  { ACM,          AMX_C0,       AMX_L1,       AMX_C1,       AMX_CM_L1,    ACM_L1,       ACM_C1,       ACM_L2,       ACM_C2,       ACM_L3,       _i_ },
  /* 22 ADZ_GND   */  { _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 23           */  { _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 24           */  { _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 25           */  { _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 26           */  { _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  // board based                                                                                                                                                    
  /* 27 AAB1_DAB1 */  { AAB1_C2,      AAB1_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 28 AAB2_DAB2 */  { AAB2_C2,      AAB2_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 29 AAB3_DAB3 */  { AAB1_C2,      AAB1_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 30 AAB4_DAB4 */  { AAB2_C2,      AAB2_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 31 AAB1_AAB2 */  { AAB1_C2,      AAB2_C2,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 32 AAB3_AAB4 */  { AAB1_C2,      AAB2_C2,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ }, 
  /* 33 DAB1_AB1  */  { AAB1,         AAB1_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 34 DAB2_AB2  */  { AAB2,         AAB2_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 35 DAB3_AB3  */  { AAB1,         AAB1_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ },
  /* 36 DAB4_AB4  */  { AAB2,         AAB2_C3,      _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_,          _i_ }
};

DCTM_RELAYS_ADJACENT DctmACAdjacentRelays[] =
{
  { DCTM_AC_RELAY_FH_FHB,  DCTM_AC_RELAY_FH_DUT,    { AHF_L3,  _i_ } },
  { DCTM_AC_RELAY_FL_FLB,  DCTM_AC_RELAY_FL_DUT,    { ALF_L3,  _i_ } },
  { DCTM_AC_RELAY_FL_FLB,  DCTM_AC_RELAY_CM_DUT,    { ALF_L3,  _i_ } },
  { DCTM_AC_RELAY_FH_DUT,  DCTM_AC_RELAY_FH_AB13,   { AHF_L3,  _i_ } },
  { DCTM_AC_RELAY_FL_DUT,  DCTM_AC_RELAY_FL_AB24,   { ALF_L3,  _i_ } },
  { DCTM_AC_RELAY_CM_DUT,  DCTM_AC_RELAY_FL_AB24,   { ALF_L3,  _i_ } },
  { DCTM_AC_RELAY_MH_MUX,  DCTM_AC_RELAY_ML_MUX,    { AMX_L2,  _i_ } },
  { DCTM_AC_RELAY_MH_MUX,  DCTM_AC_RELAY_MUX_DZ,    { AMX_L2,  _i_ } },
  { DCTM_AC_RELAY_MH_MUX,  DCTM_AC_RELAY_MUX_CM,    { AMX_L2,  _i_ } },
  { DCTM_AC_RELAY_ML_MUX,  DCTM_AC_RELAY_MUX_GND,   { AMX_L2,  _i_ } },
  { DCTM_AC_RELAY_MH_AB13, DCTM_AC_RELAY_BRD_AAB1,  { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_MH_AB13, DCTM_AC_RELAY_BRD_AAB3,  { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_MH_AB13, DCTM_AC_RELAY_BRD_AAB12, { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_MH_AB13, DCTM_AC_RELAY_BRD_AAB34, { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_ML_AB24, DCTM_AC_RELAY_BRD_AAB2,  { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_ML_AB24, DCTM_AC_RELAY_BRD_AAB4,  { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_ML_AB24, DCTM_AC_RELAY_BRD_AAB12, { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_ML_AB24, DCTM_AC_RELAY_BRD_AAB34, { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_FH_AB13, DCTM_AC_RELAY_BRD_AAB1,  { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_FH_AB13, DCTM_AC_RELAY_BRD_AAB3,  { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_FH_AB13, DCTM_AC_RELAY_BRD_AAB12, { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_FH_AB13, DCTM_AC_RELAY_BRD_AAB34, { AAB1_L2, _i_ } },
  { DCTM_AC_RELAY_FL_AB24, DCTM_AC_RELAY_BRD_AAB2,  { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_FL_AB24, DCTM_AC_RELAY_BRD_AAB4,  { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_FL_AB24, DCTM_AC_RELAY_BRD_AAB12, { AAB2_L2, _i_ } },
  { DCTM_AC_RELAY_FL_AB24, DCTM_AC_RELAY_BRD_AAB34, { AAB2_L2, _i_ } },
};

#define DCTM_AC_ADJACENT_RELAYS_NUM (sizeof(DctmACAdjacentRelays) / sizeof(DCTM_RELAYS_ADJACENT))


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
char* FormatNumber(char* str, unsigned int data)
{
  sprintf(str, "%ld", data);
  return str;
}

char* FormatNumber(char* str, double data, const char *unit, short digits)
{
  // make it an error first
  sprintf(str, "err");

  // define modifier
  short modifier = 6;
  if (data != 0.0)
    modifier = (short)(log10(fabs(data)) + 18) / 3;

  // format value
  if (modifier >=0 && modifier <= 12)
  {
    // format number
    char format[10];
    sprintf(format, "%%.%dlf", digits);
    sprintf(str, format, data / pow(10.0, (modifier-6)*3));
    short n = strlen(str);
    while (str[--n] == '0');
    str[str[n] == '.' ? n : n+1] = 0;

    // add modifier
    char *modifier_str[] = {"a", "f", "property", "n", "u", "m", "", "k", "M", "G", "T", "P", "E"};
    strcat(str, modifier_str[modifier]);

    // add unit
    strcat(str, unit);
  }

  // return string
  return str;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GDTDebug
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void GDTDebug(char *format, ...)
{
  // format message
  va_list args;
  va_start(args, format);
  char str[1000];
  vsprintf(str, format, args);
  va_end(args);

  // dump message
  if (false)
  {
    FILE* dump = fopen("/u/jfulco/dctm_gdt.log", "a+");
    fprintf(dump, str);
    fprintf(dump, "\n");
    fclose(dump);
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::Initialize
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::Initialize() 
{
  // debug
  GDTDebug("Initialize");

  // init counters
  PropertyID = 0;
  TagID = 0;

  // dc
  InitializeDC();

  // ac
  InitializeAC();

  return 1;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::InitializeDC
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::InitializeDC() 
{
  // debug
  GDTDebug("InitializeDC");

  // links
  insert_link(0, new EVD_GDTLink("DCTM_DC", "DctmDC.xml", "DCTM:DC"));

  // properties
  for (short index = 0 ; index < DCTM_DC_RELAY_NUM ; index++)
    if (DctmDCRelayObjects[index][0] != _o_)
      if (idctm.GetDCRelayChannels((DCTM_DC_RELAY)index) & 1)
        insert_property(PropertyID++, new EVD_GDTProperty(idctm.GetDCRelayLabel((DCTM_DC_RELAY)index), GDT_PROPERTY_TYPE_BOOLEAN, NULL, 1, idctm.GetDCRelayLabel((DCTM_DC_RELAY)index)));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_HI",    GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Capture High"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_HI_LO", GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Capture Differential"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_LO",    GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Capture Low"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_FILTER",        GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Filter"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_RANGE",         GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Range"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_POINTS",        GDT_PROPERTY_TYPE_STRING,   NULL, 0,  "Points"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_MODE",  GDT_PROPERTY_TYPE_ENUM,     NULL, 0,  "Capture Mode"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_SAMPLES",       GDT_PROPERTY_TYPE_STRING,   NULL, 0,  "Samples to Average/Acquire"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_DELAY",         GDT_PROPERTY_TYPE_STRING,   "s",  0,  "Delay"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_TRIGGER",       GDT_PROPERTY_TYPE_ENUM,     NULL, 0,  "Trigger"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_MODE",          GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Configuration"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CONN",          GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Connection"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_MH",    GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Capture DUT High"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_MH_ML", GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Capture DUT Differential"));
  insert_property(PropertyID++, new EVD_GDTProperty("DMSR_CAPTURE_ML",    GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Capture DUT Low"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_OUTPUT",        GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Output"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_RANGE",         GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Range"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_OFFSET_MODE",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "CM Offset Mode"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_OFFSET",        GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Common Mode Offset"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_WAVEFORM",      GDT_PROPERTY_TYPE_ENUM,     NULL, 0,  "Waveform"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_START",         GDT_PROPERTY_TYPE_STRING,   "V",  0,  "Start Level"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_STOP",          GDT_PROPERTY_TYPE_STRING,   "V",  0,  "Stop Level"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_STEPS",         GDT_PROPERTY_TYPE_STRING,   NULL, 0,  "Steps"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_STEP",          GDT_PROPERTY_TYPE_STRING,   "V",  0,  "Step Size"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_TRIGGER",       GDT_PROPERTY_TYPE_ENUM,     NULL, 0,  "Trigger"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_DIFF_MODE",     GDT_PROPERTY_TYPE_ENUM,     NULL, 0,  "Differential Mode"));
  insert_property(PropertyID++, new EVD_GDTProperty("DSRC_CONN",          GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Connection"));

  // tags
  for (short index = 0 ; index < DCTM_DC_OBJECTS_NUM ; index++)
    insert_graphictag(TagID++, new EVD_GDTGraphicTag(DctmDCObjects[index], true, 0)); 

  // operations
  insert_operation(0, new EVD_GDTOperation("DC Reset"));

  // enumerations
  EVD_GDTProperty *property;
  // dc measure
  if (property = get_property("DMSR_RANGE"))
    for (DCTM_DMSR_RANGE index = (DCTM_DMSR_RANGE)0 ; index < DCTM_DMSR_RANGE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCMsrRangeLabel(index), index);
  if (property = get_property("DMSR_FILTER"))
    for (DCTM_DMSR_FILTER index = (DCTM_DMSR_FILTER)0 ; index < DCTM_DMSR_FILTER_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCMsrFilterLabel(index), index);
  if (property = get_property("DMSR_CAPTURE_MODE"))
    for (DCTM_DMSR_CAPTURE_MODE index = (DCTM_DMSR_CAPTURE_MODE)0 ; index < DCTM_DMSR_CAPTURE_MODE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCMsrCaptureModeLabel(index), index);
  if (property = get_property("DMSR_TRIGGER"))
    for (DCTM_DMSR_TRIGGER index = (DCTM_DMSR_TRIGGER)0 ; index < DCTM_DMSR_TRIGGER_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCMsrTriggerLabel(index), index);
  if (property = get_property("DMSR_MODE"))
    for (DCTM_DMSR_MODE index = (DCTM_DMSR_MODE)0 ; index < DCTM_DMSR_MODE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCMsrModeLabel(index), index);
  if (property = get_property("DMSR_CONN"))
    for (DCTM_DMSR_CONN index = (DCTM_DMSR_CONN)0 ; index < DCTM_DMSR_CONN_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCMsrConnectionLabel(index), index);
  // dc source
  if (property = get_property("DSRC_RANGE"))
    for (DCTM_DSRC_RANGE index = (DCTM_DSRC_RANGE)0 ; index < DCTM_DSRC_RANGE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCSrcRangeLabel(index), index);
  if (property = get_property("DSRC_OFFSET_MODE"))
    for (DCTM_DSRC_OFFSET_MODE index = (DCTM_DSRC_OFFSET_MODE)0 ; index < DCTM_DSRC_OFFSET_MODE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCSrcOffsetModeLabel(index), index);
  if (property = get_property("DSRC_WAVEFORM"))
    for (DCTM_DSRC_WAVEFORM index = (DCTM_DSRC_WAVEFORM)0 ; index < DCTM_DSRC_WAVEFORM_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCSrcWaveformLabel(index), index);
  if (property = get_property("DSRC_TRIGGER"))
    for (DCTM_DSRC_TRIGGER index = (DCTM_DSRC_TRIGGER)0 ; index < DCTM_DSRC_TRIGGER_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCSrcTriggerLabel(index), index);
  if (property = get_property("DSRC_CONN"))
    for (DCTM_DSRC_CONN index = (DCTM_DSRC_CONN)0 ; index < DCTM_DSRC_CONN_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCSrcConnectionLabel(index), index);
  if (property = get_property("DSRC_DIFF_MODE"))
    for (DCTM_DSRC_DIFF_MODE index = (DCTM_DSRC_DIFF_MODE)0 ; index < DCTM_DSRC_DIFF_MODE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetDCSrcDiffModeLabel(index), index);

  // setup connections (relays, labels, lines and circles)
  RelaysSetup(DCTM_STAGE_DC);

  return 1;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::InitializeAC()
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::InitializeAC() 
{
  // debug
  GDTDebug("InitializeAC");

  // links
  insert_link(1, new EVD_GDTLink("DCTM_AC", "DctmAC.xml", "DCTM:AC"));

  // properties
  for (short index = 0 ; index < DCTM_AC_RELAY_NUM ; index++)
    if (DctmACRelayObjects[index][0] != _i_)
      if (idctm.GetACRelayChannels((DCTM_AC_RELAY)index) & 1)
        insert_property(PropertyID++, new EVD_GDTProperty(idctm.GetACRelayLabel((DCTM_AC_RELAY)index), GDT_PROPERTY_TYPE_BOOLEAN, NULL, 1, idctm.GetACRelayLabel((DCTM_AC_RELAY)index)));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_FILTER",    GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Filter"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_RANGE",     GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Range"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_CLOCK",     GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Clock"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_RATE",      GDT_PROPERTY_TYPE_STRING,   "Hz", 1,  "Sample Rate"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_POINTS",    GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "Points"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_DELAY",     GDT_PROPERTY_TYPE_STRING,   "s",  1,  "Delay"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_TRIGGER",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Trigger Line"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_CONFIG",    GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Configuration"));
  insert_property(PropertyID++, new EVD_GDTProperty("AMSR_CONN",      GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Connection"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_RANGE",     GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Range"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_OFFSET",    GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Common Mode Offset"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_FREQUENCY", GDT_PROPERTY_TYPE_STRING,   "Hz", 1,  "Frequency"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_AMPLITUDE", GDT_PROPERTY_TYPE_STRING,   "V",  1,  "Amplitude"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_PHASE",     GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "Phase"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_TRIGGER",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Trigger Line"));
  insert_property(PropertyID++, new EVD_GDTProperty("ASRC_CONN",      GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "Connection"));

  // tags
  for (short index = 0 ; index < DCTM_AC_OBJECTS_NUM ; index++)
    insert_graphictag(TagID++, new EVD_GDTGraphicTag(DctmACObjects[index], true, 0)); 

  // operations
  insert_operation(1, new EVD_GDTOperation("AC Reset"));

  // enumerations
  EVD_GDTProperty *property;
  // ac measure
  if (property = get_property("AMSR_RANGE"))
    for (DCTM_AMSR_RANGE index = (DCTM_AMSR_RANGE)0 ; index < DCTM_AMSR_RANGE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACMsrRangeLabelDirect(index), index);
  if (property = get_property("AMSR_FILTER"))
    for (DCTM_AMSR_FILTER index = (DCTM_AMSR_FILTER)0 ; index < DCTM_AMSR_FILTER_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACMsrFilterLabel(index), index);
  if (property = get_property("AMSR_CLOCK"))
    for (DCTM_AMSR_CLOCK index = (DCTM_AMSR_CLOCK)0 ; index < DCTM_AMSR_CLOCK_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACMsrClockLabel(index), index);
  if (property = get_property("AMSR_TRIGGER"))
    for (DCTM_AMSR_TRIGGER index = (DCTM_AMSR_TRIGGER)0 ; index < DCTM_AMSR_TRIGGER_NUM ; ++index)
      property->change_enum_int(index,idctm.GetACMsrTriggerLabel(index), index);
  if (property = get_property("AMSR_CONFIG"))
    for (DCTM_AMSR_MODE index = (DCTM_AMSR_MODE)0 ; index < DCTM_AMSR_MODE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACMsrModeLabel(index), index);
  if (property = get_property("AMSR_CONN"))
    for (DCTM_AMSR_CONN index = (DCTM_AMSR_CONN)0 ; index < DCTM_AMSR_CONN_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACMsrConnectionLabel(index), index);
  // ac source
  if (property = get_property("ASRC_RANGE"))
    for (DCTM_ASRC_RANGE index = (DCTM_ASRC_RANGE)0 ; index < DCTM_ASRC_RANGE_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACSrcRangeLabel(index), index);
  if (property = get_property("ASRC_TRIGGER"))
    for (DCTM_ASRC_TRIGGER index = (DCTM_ASRC_TRIGGER)0 ; index < DCTM_ASRC_TRIGGER_NUM ; ++index)
      property->change_enum_int(index,idctm.GetACSrcTriggerLabel(index), index);
  if (property = get_property("ASRC_CONN"))
    for (DCTM_ASRC_CONN_OUT index = (DCTM_ASRC_CONN_OUT)0 ; index < DCTM_ASRC_CONN_OUT_NUM ; ++index)
      property->change_enum_int(index, idctm.GetACSrcConnectionLabel(index), index);

  // setup connections (relays, labels, lines and circles)
  RelaysSetup(DCTM_STAGE_AC);

  return 1;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::GetProperties
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::GetProperties(const EVD_GDTPinIdArray &pins)
{
  // debug
  GDTDebug("GetProperties");

  // check driver pointer
  if (!dctm)
    return 0;

  // check number of pins
  if (!pins.get_num())
    return 0;

  // create pin list
  struct PIN_LIST
  {
    short slot;
    short chan;
  };
  PIN_LIST* pin_list = new PIN_LIST[pins.get_num()];
  int num_pins = 0;

  // for all pins
  for (int pin_index = 0; pin_index < pins.get_num(); pin_index++)
  {		
    // get and check pin
    const EVD_GDTPinId* pin = pins.get_pin(pin_index);
    if (!pin)
    {
      delete [] pin_list;
      return 0;
    }
    // get and check slot and chan
    short slot = SLOT(pin->get_resource());
    short chan = PIN(pin->get_resource());
    if (!slot || !chan)
    {
      delete [] pin_list;
      return 0;
    }
    // check for duplicate
    bool equal = false;
    for (short i = 0 ; i < num_pins ; i++)
      if (pin_list[i].slot == slot && pin_list[i].chan == chan)
      {
        equal= true;
        break;
      }
    if (equal)
      continue;

    // add to pin list
    pin_list[num_pins].slot = slot;
    pin_list[num_pins].chan = chan;
    num_pins++;

    // dc
    GetDCProperties(pin_index, slot, chan);
    
    // ac
    GetACProperties(pin_index, slot, chan);
  }

  // delete pin list
  delete [] pin_list;

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::GetDCProperties
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::GetDCProperties(int pin_index, short slot, short chan)  
{
  // debug
  GDTDebug("GetDCProperties");

  // update relays and objects (labels, lines and circles)
  RelaysUpdate(slot, chan, pin_index, DCTM_STAGE_DC);

  // measure high capture value
  double hi = 0.0, lo = 0.0, mh = 0.0, ml = 0.0;
  dctm->GetDCMsrValues(slot, chan, &hi, &lo, &mh, &ml);
  EVD_GDTProperty *property; 
  if (property = get_property("DMSR_CAPTURE_HI"))
    property->change_property_string(pin_index, FormatNumber(str, hi, "V", 6));
  
  // measure differential capture value
  if (property = get_property("DMSR_CAPTURE_HI_LO"))
    property->change_property_string(pin_index, FormatNumber(str, hi-lo, "V", 6));
  
  // measure low capture value
  if (property = get_property("DMSR_CAPTURE_LO"))
    property->change_property_string(pin_index, FormatNumber(str, lo, "V", 6));

  // measure dut high capture value
  if (property = get_property("DMSR_CAPTURE_MH"))
    property->change_property_string(pin_index, FormatNumber(str, mh, "V", 6));

  // measure dut differential capture value
  if (property = get_property("DMSR_CAPTURE_MH_ML"))
    property->change_property_string(pin_index, FormatNumber(str, mh-ml, "V", 6));

  // measure dut low capture value
  if (property = get_property("DMSR_CAPTURE_ML"))
    property->change_property_string(pin_index, FormatNumber(str, ml, "V", 6));

  // measure filter
  if (property = get_property("DMSR_FILTER"))
    property->change_property_enum(pin_index, idctm.GetDCMsrFilterLabel(dctm->GetBoard(slot)->GetDCMsrFilter(chan)));

  // measure range
  if (property = get_property("DMSR_RANGE"))
    property->change_property_enum(pin_index, idctm.GetDCMsrRangeLabel(dctm->GetBoard(slot)->GetDCMsrRange(chan)));

  // measure points
  if (property = get_property("DMSR_POINTS"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetDCMsrPoints(chan)));

  // measure capture mode
  if (property = get_property("DMSR_CAPTURE_MODE"))
    property->change_property_enum(pin_index, idctm.GetDCMsrCaptureModeLabel(dctm->GetBoard(slot)->GetDCMsrCaptureMode(chan)));

  // measure samples averaged/acquired
  if (property = get_property("DMSR_SAMPLES"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetDCMsrSamples(chan)));

  // measure delay
  if (property = get_property("DMSR_DELAY"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetDCMsrDelay(chan), "s", 6));

  // measure trigger
  if (property = get_property("DMSR_TRIGGER"))
    property->change_property_enum(pin_index, idctm.GetDCMsrTriggerLabel(dctm->GetBoard(slot)->GetDCMsrTrigger(chan)));

  // measure config
  if (property = get_property("DMSR_MODE"))
    property->change_property_enum(pin_index, idctm.GetDCMsrModeLabel(dctm->GetBoard(slot)->GetDCMsrMode(chan)));

  // measure connection
  if (property = get_property("DMSR_CONN"))
    property->change_property_enum(pin_index, idctm.GetDCMsrConnectionLabel(dctm->GetBoard(slot)->GetDCMsrConnection(chan)));

  // source output
  if (property = get_property("DSRC_OUTPUT"))
  {
    double output;
    dctm->GetDCSrcOutput(slot, chan, &output);
    property->change_property_string(pin_index, FormatNumber(str, output, "V", 6));
  }

  // source range
  if (property = get_property("DSRC_RANGE"))
    property->change_property_enum(pin_index, idctm.GetDCSrcRangeLabel(dctm->GetBoard(slot)->GetDCSrcRange(chan)));

  // source offset mode
  if (property = get_property("DSRC_OFFSET_MODE"))
    property->change_property_enum(pin_index, idctm.GetDCSrcOffsetModeLabel(dctm->GetBoard(slot)->GetDCSrcOffsetMode(chan)));

  // source common mode offset
  if (property = get_property("DSRC_OFFSET"))
  {
    property->change_property_string(pin_index, "");
    if (dctm->GetBoard(slot)->GetDCSrcOffsetMode(chan) == DCTM_DSRC_OFFSET_MODE_DAC)
      property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetDCSrcOffset(chan), "V", 6));
  }

  // source waveform
  bool dc = (dctm->GetBoard(slot)->GetDCSrcWaveform(chan) == DCTM_DSRC_WAVEFORM_DC);
  if (property = get_property("DSRC_WAVEFORM"))
    property->change_property_enum(pin_index, idctm.GetDCSrcWaveformLabel(dctm->GetBoard(slot)->GetDCSrcWaveform(chan)));

  // source start
  if (property = get_property("DSRC_START"))
      property->change_property_string(pin_index, dc ? "" : FormatNumber(str, dctm->GetBoard(slot)->GetDCSrcStart(chan), "V", 12));

  // source stop
  if (property = get_property("DSRC_STOP"))
      property->change_property_string(pin_index, dc ? "" : FormatNumber(str, dctm->GetBoard(slot)->GetDCSrcStop(chan), "V", 12));

  // source steps
  if (property = get_property("DSRC_STEPS"))
      property->change_property_string(pin_index, dc ? "" : FormatNumber(str, dctm->GetBoard(slot)->GetDCSrcSteps(chan)));

  // source step
  if (property = get_property("DSRC_STEP"))
      property->change_property_string(pin_index, dc ? "" : FormatNumber(str, dctm->GetBoard(slot)->GetDCSrcStep(chan), "V", 12));

  // source trigger
  if (property = get_property("DSRC_TRIGGER"))
    property->change_property_enum(pin_index, idctm.GetDCSrcTriggerLabel(dctm->GetBoard(slot)->GetDCSrcTrigger(chan)));

  // source diff mode
  if (property = get_property("DSRC_DIFF_MODE"))
    property->change_property_enum(pin_index, idctm.GetDCSrcDiffModeLabel(dctm->GetBoard(slot)->GetDCSrcDiffMode(chan)));

  // source connection
  if (property = get_property("DSRC_CONN"))
    property->change_property_enum(pin_index, idctm.GetDCSrcConnectionLabel(dctm->GetBoard(slot)->GetDCSrcConnection(chan)));

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::GetACProperties
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::GetACProperties(int pin_index, short slot, short chan)  
{
  // debug
  GDTDebug("GetACProperties");

  // check for AC board
  if (DctmGetBoard(slot)->GetBaseline() == 1) 
    return 0;

  // update relays and objects (labels, lines and circles)
  RelaysUpdate(slot, chan, pin_index, DCTM_STAGE_AC);

  // measure filter
  EVD_GDTProperty *property; 
  if (property = get_property("AMSR_FILTER"))
    property->change_property_enum(pin_index, idctm.GetACMsrFilterLabel(dctm->GetBoard(slot)->GetACMsrFilter(chan)));

  // measure range
  if (property = get_property("AMSR_RANGE"))
    if (dctm->GetBoard(slot)->GetACMsrMode(chan) == DCTM_AMSR_MODE_DIRECT)
      property->change_property_enum(pin_index, idctm.GetACMsrRangeLabelDirect(dctm->GetBoard(slot)->GetACMsrRange(chan)));
    else
      property->change_property_enum(pin_index, idctm.GetACMsrRangeLabelNull(dctm->GetBoard(slot)->GetACMsrRange(chan)));

  // measure clock
  if (property = get_property("AMSR_CLOCK"))
    property->change_property_enum(pin_index, idctm.GetACMsrClockLabel(dctm->GetBoard(slot)->GetACMsrClock(chan)));

  // measure sample rate
  if (property = get_property("AMSR_RATE"))
    if (dctm->GetBoard(slot)->GetACMsrClock(chan) == DCTM_AMSR_CLOCK_MEASURE)
      property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACMsrSampleRate(), "Hz", 6));
    else
      property->change_property_string(pin_index, FormatNumber(str, 768000.0, "Hz", 6));

  // measure points
  if (property = get_property("AMSR_POINTS"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACMsrPoints(chan)));

  // measure delay
  if (property = get_property("AMSR_DELAY"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACMsrDelay(chan), "s", 6));

  // measure trigger
  if (property = get_property("AMSR_TRIGGER"))
    property->change_property_enum(pin_index, idctm.GetACMsrTriggerLabel(dctm->GetBoard(slot)->GetACMsrTrigger(chan)));

  // measure config
  if (property = get_property("AMSR_CONFIG"))
    property->change_property_enum(pin_index, idctm.GetACMsrModeLabel(dctm->GetBoard(slot)->GetACMsrMode(chan)));

  // measure connection
  if (property = get_property("AMSR_CONN"))
    property->change_property_enum(pin_index, idctm.GetACMsrConnectionLabel(dctm->GetBoard(slot)->GetACMsrConnection(chan)));

  // source range
  if (property = get_property("ASRC_RANGE"))
    property->change_property_enum(pin_index, idctm.GetACSrcRangeLabel(dctm->GetBoard(slot)->GetACSrcRange(chan)));

  // source offset
  if (property = get_property("ASRC_OFFSET"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACSrcOffset(chan), "V", 6));

  // source frequency
  if (property = get_property("ASRC_FREQUENCY"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACSrcFrequency(chan), "Hz", 6));

  // source amplitude
  if (property = get_property("ASRC_AMPLITUDE"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACSrcAmplitude(chan, 1), "V", 6));

  // source phase
  if (property = get_property("ASRC_PHASE"))
    property->change_property_string(pin_index, FormatNumber(str, dctm->GetBoard(slot)->GetACSrcPhase(chan, 1), "", 6));

  // source trigger
  if (property = get_property("ASRC_TRIGGER"))
    property->change_property_enum(pin_index, idctm.GetACSrcTriggerLabel(dctm->GetBoard(slot)->GetACSrcTrigger(chan)));

  // source connection
  if (property = get_property("ASRC_CONN"))
    property->change_property_enum(pin_index, idctm.GetACSrcConnectionLabel(dctm->GetBoard(slot)->GetACSrcConnection(chan)));

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::ApplyProperties
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
  // debug
  GDTDebug("ApplyProperties");

  // check driver pointer
  if (!dctm)
    return 0;

  // check for empty list
  if (!pins.get_num())
    return 0;

  // create pin list
  struct PIN_LIST
  {
    short slot;
    short chan;
  };
  PIN_LIST* pin_list = new PIN_LIST[pins.get_num()];
  int num_pins = 0;

  // for all pins
  for (int pin_index = 0; pin_index < pins.get_num(); pin_index++)
  {		
    // get and check pin
    const EVD_GDTPinId* pin = pins.get_pin(pin_index);
    if (!pin)
    {
      delete [] pin_list;
      return 0;
    }

    // get and check slot and chan
    short slot = SLOT(pin->get_resource());
    short chan = PIN(pin->get_resource());
    if (!slot || !chan)
    {
      delete [] pin_list;
      return 0;
    }

    // check for duplicate
    bool equal = false;
    for (short i = 0 ; i < num_pins ; i++)
      if (pin_list[i].slot == slot && pin_list[i].chan == chan)
      {
        equal= true;
        break;
      }
    if (equal)
      continue;

    // add to pin list
    pin_list[num_pins].slot = slot;
    pin_list[num_pins].chan = chan;
    num_pins++;

    // dc
    ApplyDCProperties(pin_index, slot, chan);
  
    // ac
    ApplyACProperties(pin_index, slot, chan);
  }

  // delete pin list
  delete [] pin_list;

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::ApplyDCProperties
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::ApplyDCProperties(int pin_index, short slot, short chan) 
{
  // debug
  GDTDebug("ApplyDCProperties");

  // local variables
  EVD_GDTProperty* property;

  // relays
  unsigned long long relays = dctm->GetBoard(slot)->GetDCRelays(chan);
  for (short relay = 0 ; relay < DCTM_DC_RELAY_NUM ; relay++)
    if (idctm.GetDCRelayChannels((DCTM_DC_RELAY)relay) & chan)
      if (DctmDCRelayObjects[relay][0] != _o_)
        if (property = get_property(idctm.GetDCRelayLabel((DCTM_DC_RELAY)relay)))
          if (property->get_property_boolean(pin_index) != (bool)(relays & (1LL << relay)))
            if (property->get_property_boolean(pin_index))
              dctm->ConnectDC(slot, chan, 1LL << relay);
            else
              dctm->DisconnectDC(slot, chan, 1LL << relay);


  // measure filter
  if (property = get_property("DMSR_FILTER"))
    for (DCTM_DMSR_FILTER index = (DCTM_DMSR_FILTER)0 ; index < DCTM_DMSR_FILTER_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCMsrFilterLabel(index)))
        if (dctm->GetBoard(slot)->GetDCMsrFilter(chan) != index)
          dctm->SetDCMsrFilter(slot, chan, index);

  // measure range
  if (property = get_property("DMSR_RANGE"))
    for (DCTM_DMSR_RANGE index = (DCTM_DMSR_RANGE)0 ; index < DCTM_DMSR_RANGE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCMsrRangeLabel(index)))
        if (dctm->GetBoard(slot)->GetDCMsrRange(chan) != index)
          dctm->SetDCMsrRange(slot, chan, idctm.GetDCMsrRangeVoltage(index));

  // measure mode
  if (property = get_property("DMSR_MODE"))
    for (DCTM_DMSR_MODE index = (DCTM_DMSR_MODE)0 ; index < DCTM_DMSR_MODE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCMsrModeLabel(index)))
        if (dctm->GetBoard(slot)->GetDCMsrMode(chan) != index)
          dctm->SetDCMsrMode(slot, chan, index);

  // measure connection
  if (property = get_property("DMSR_CONN"))
    for (DCTM_DMSR_CONN index = (DCTM_DMSR_CONN)0 ; index < DCTM_DMSR_CONN_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCMsrConnectionLabel(index)))
        if (dctm->GetBoard(slot)->GetDCMsrConnection(chan) != index)
          dctm->SetDCMsrConnection(slot, chan, index);

  // source output
  if (property = get_property("DSRC_OUTPUT"))
    if (property->has_new_values())
      dctm->SetDCSrcOutput(slot, chan, CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_V)); 

  // source range
  if (property = get_property("DSRC_RANGE"))
    for (DCTM_DSRC_RANGE index = (DCTM_DSRC_RANGE)0 ; index < DCTM_DSRC_RANGE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCSrcRangeLabel(index)))
        if (dctm->GetBoard(slot)->GetDCSrcRange(chan) != index)
        {
          dctm->SetDCSrcRange(slot, chan, idctm.GetDCSrcRangeVoltage(index));
          if (property = get_property("DSRC_OUTPUT"))
            dctm->SetDCSrcOutput(slot, chan, CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_V)); 
          break;
        }

  // source offset mode
  bool offset_mode_changed = false;
  DCTM_DSRC_OFFSET_MODE index;
  if (property = get_property("DSRC_OFFSET_MODE"))
    for (index = (DCTM_DSRC_OFFSET_MODE)0 ; index < DCTM_DSRC_OFFSET_MODE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCSrcOffsetModeLabel(index)))
        if (dctm->GetBoard(slot)->GetDCSrcOffsetMode(chan) != index)
        {
          offset_mode_changed = true;
          break;
        }

  // source offset
  if (property = get_property("DSRC_OFFSET"))
    if (offset_mode_changed)
      if (index == DCTM_DSRC_OFFSET_MODE_GND)
        dctm->SetDCSrcOffsetToGround(slot, chan);
      else
        dctm->SetDCSrcOffset(slot, chan, 0.0);
    else
      if (index == DCTM_DSRC_OFFSET_MODE_DAC)
      {
        double offset = CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_V);
        if (dctm->GetBoard(slot)->GetDCSrcOffset(chan) != offset)
          dctm->SetDCSrcOffset(slot, chan, offset); 
      }

  // source connection
  if (property = get_property("DSRC_CONN"))
    for (DCTM_DSRC_CONN index = (DCTM_DSRC_CONN)0 ; index < DCTM_DSRC_CONN_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetDCSrcConnectionLabel(index)))
        if (dctm->GetBoard(slot)->GetDCSrcConnection(chan) != index)
          dctm->SetDCSrcConnection(slot, chan, index);

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::ApplyACProperties
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::ApplyACProperties(int pin_index, short slot, short chan) 
{
  // debug
  GDTDebug("ApplyACProperties");

  // local variables
  EVD_GDTProperty* property;

  // relays
  unsigned long long relays = dctm->GetBoard(slot)->GetACRelays(chan);
  for (short relay = 0 ; relay < DCTM_AC_RELAY_NUM ; relay++)
    if (idctm.GetACRelayChannels((DCTM_AC_RELAY)relay) & chan)
      if (DctmACRelayObjects[relay][0] != _i_)
        if (property = get_property(idctm.GetACRelayLabel((DCTM_AC_RELAY)relay)))
          if (property->get_property_boolean(pin_index) != (bool)(relays & (1LL << relay)))
            if (property->get_property_boolean(pin_index))
              dctm->ConnectAC(slot, chan, 1LL << relay);
            else
              dctm->DisconnectAC(slot, chan, 1LL << relay);

  // ac measure filter
  if (property = get_property("AMSR_FILTER"))
    for (DCTM_AMSR_FILTER index = (DCTM_AMSR_FILTER)0 ; index < DCTM_AMSR_FILTER_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACMsrFilterLabel(index)))
        if (dctm->GetBoard(slot)->GetACMsrFilter(chan) != index)
          dctm->SetACMsrFilter(slot, chan, index);

  // ac measure range
  if (property = get_property("AMSR_RANGE"))
    for (DCTM_AMSR_RANGE index = (DCTM_AMSR_RANGE)0 ; index < DCTM_AMSR_RANGE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), dctm->GetBoard(slot)->GetACMsrMode(chan) == DCTM_AMSR_MODE_DIRECT ? idctm.GetACMsrRangeLabelDirect(index) : idctm.GetACMsrRangeLabelNull(index)))
        if (dctm->GetBoard(slot)->GetACMsrRange(chan) != index)
          dctm->SetACMsrRange(slot, chan, idctm.GetACMsrRangeVoltage(index));

  // ac measure clock
  if (property = get_property("AMSR_CLOCK"))
    for (DCTM_AMSR_CLOCK index = (DCTM_AMSR_CLOCK)0 ; index < DCTM_AMSR_CLOCK_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACMsrClockLabel(index)))
        if (dctm->GetBoard(slot)->GetACMsrClock(chan) != index)
          dctm->SetACMsrClock(slot, chan, index);

  // ac measure sample rate
  if (property = get_property("AMSR_RATE"))
    if (dctm->GetBoard(slot)->GetACMsrClock(chan) == DCTM_AMSR_CLOCK_MEASURE)
    {
      double sample_rate = CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_Hz);
      if (dctm->GetBoard(slot)->GetACMsrSampleRate() != sample_rate)
        dctm->SetACMsrSampleRate(slot, sample_rate); 
    }

  // ac measure points
  if (property = get_property("AMSR_POINTS"))
  {
    unsigned int points = atoi(property->get_property_string(pin_index));
    if (dctm->GetBoard(slot)->GetACMsrPoints(chan) != points)
      dctm->SetACMsrPoints(slot, chan, points); 
  }

  // ac measure delay
  if (property = get_property("AMSR_DELAY"))
  {
    double delay = CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_s); 
    if (dctm->GetBoard(slot)->GetACMsrDelay(chan) != delay)
      dctm->SetACMsrDelay(slot, chan, delay); 
  }

  // ac measure trigger
  if (property = get_property("AMSR_TRIGGER"))
    for (DCTM_AMSR_TRIGGER index = (DCTM_AMSR_TRIGGER)0 ; index < DCTM_AMSR_TRIGGER_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACMsrTriggerLabel(index)))
        dctm->SetACMsrTrigger(slot, chan, index);

  // ac measure connection
  if (property = get_property("AMSR_CONN"))
    for (DCTM_AMSR_CONN index = (DCTM_AMSR_CONN)0 ; index < DCTM_AMSR_CONN_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACMsrConnectionLabel(index)))
        if (dctm->GetBoard(slot)->GetACMsrConnection(chan) != index)
          dctm->SetACMsrConnection(slot, chan, index);

  // ac source range
  if (property = get_property("ASRC_RANGE"))
    for (DCTM_ASRC_RANGE index = (DCTM_ASRC_RANGE)0 ; index < DCTM_ASRC_RANGE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACSrcRangeLabel(index)))
        if (dctm->GetBoard(slot)->GetACSrcRange(chan) != index)
          dctm->SetACSrcRange(slot, chan, idctm.GetACSrcRangeVoltage(index));

  // ac source offset
  if (property = get_property("ASRC_OFFSET"))
  {
    double offset = CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_V);
    if (dctm->GetBoard(slot)->GetACSrcOffset(chan) != offset)
      dctm->SetACSrcOffset(slot, chan, offset); 
  }

  // ac source frequency
  if (property = get_property("ASRC_FREQUENCY"))
  {
    double frequency = CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_Hz);
    if (dctm->GetBoard(slot)->GetACSrcFrequency(chan) != frequency)
      dctm->SetACSrcFrequency(slot, chan, frequency); 
  }

  // ac source amplitude
  if (property = get_property("ASRC_AMPLITUDE"))
  {
    double amplitude = CXProperty::ConvertDoubleString(property->get_property_string(pin_index), U_V);
    if (dctm->GetBoard(slot)->GetACSrcAmplitude(chan) != amplitude)
      dctm->SetACSrcAmplitude(slot, chan, amplitude); 
  }

  // ac source phase
  if (property = get_property("ASRC_PHASE"))
  {
    double phase = CXProperty::ConvertDoubleString(property->get_property_string(pin_index));
    if (dctm->GetBoard(slot)->GetACSrcPhase(chan) != phase)
      dctm->SetACSrcPhase(slot, chan, phase); 
  }

  // ac source trigger
  if (property = get_property("ASRC_TRIGGER"))
    for (DCTM_ASRC_TRIGGER index = (DCTM_ASRC_TRIGGER)0 ; index < DCTM_ASRC_TRIGGER_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACSrcTriggerLabel(index)))
        dctm->SetACSrcTrigger(slot, chan, index);

  // ac source connection
  if (property = get_property("ASRC_CONN"))
    for (DCTM_ASRC_CONN_OUT index = (DCTM_ASRC_CONN_OUT)0 ; index < DCTM_ASRC_CONN_OUT_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACSrcConnectionLabel(index)))
        if (dctm->GetBoard(slot)->GetACSrcConnection(chan) != index)
          dctm->SetACSrcConnection(slot, chan, index);

  // ac measure config (has to be after source amplitude and range)
  if (property = get_property("AMSR_CONFIG"))
    for (DCTM_AMSR_MODE index = (DCTM_AMSR_MODE)0 ; index < DCTM_AMSR_MODE_NUM ; ++index)
      if (!strcmp(property->get_property_enum(pin_index), idctm.GetACMsrModeLabel(index)))
      {
        dctm->SetACMsrMode(slot, chan, index);
        EVD_GDTProperty* range_property;
        if (range_property = get_property("AMSR_RANGE"))
          for (DCTM_AMSR_RANGE range = (DCTM_AMSR_RANGE)0 ; range < DCTM_AMSR_RANGE_NUM ; ++range)
            if (index == DCTM_AMSR_MODE_DIRECT)
              range_property->change_enum_int(range, idctm.GetACMsrRangeLabelDirect(range), range);
            else
              range_property->change_enum_int(range, idctm.GetACMsrRangeLabelNull(range), range);
        double amplitude = dctm->GetBoard(slot)->GetACSrcAmplitude(chan) * (index == DCTM_AMSR_MODE_DIRECT ? 1.0/1.1 : 1.1);
        dctm->SetACSrcRange(slot, chan, amplitude, NULL, true);
        dctm->SetACSrcAmplitude(slot, chan, amplitude);
      }

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::PropertyCheck
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::PropertyCheck(const EVD_GDTPinIdArray &pins) 
{
  // debug
  GDTDebug("PropertyCheck");

  return 0;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------
// DctmGDT::DoOperation
//---------------------------------------------------------------------------------------------------------------------------------------------------
int DctmGDT::DoOperation(int which, const EVD_GDTPinIdArray &pins) 
{
  // debug
  GDTDebug("DoOperation");

  // check number of pins
  if (!pins.get_num())
    return 0;

  // check driver pointer
  if (!dctm)
    return 0;

  // for all pins
  for (int pin_index = 0; pin_index < pins.get_num(); pin_index++)
  {		
    // get and check pin
    const EVD_GDTPinId* pin = pins.get_pin(pin_index);
    if (!pin)
      return 0;

    // get and check slot and chan
    short slot = SLOT(pin->get_resource());
    short chan = PIN(pin->get_resource());
    if (!slot || !chan)
      return 0;

    // operations
    switch (which)
    {
      case 0 : dctm->SetDCDefault(slot, chan); break;
      case 1 : dctm->SetACDefault(slot, chan); break;
    }
  }

  return 0;
} 


//---------------------------------------------------------------------------------------------------------------------
// dctm_gdt_instance
//---------------------------------------------------------------------------------------------------------------------
EVD_GDTInstrument* dctm_gdt_instance()
{
  EVD_GDTInstrument* result = new DctmGDT;
  return result;
}

//---------------------------------------------------------------------------------------------------------------------
// RelaysSetup
//---------------------------------------------------------------------------------------------------------------------
void DctmGDT::RelaysSetup(DCTM_STAGE stage)
{
  // debug
  GDTDebug("RelaysSetup(%d)", stage);

  short num_relays;
  bool* RelayRelay;
  short num_relay_objects;
  int* RelayObjects;
  int undefined;
  short num_adj_relays;
  DCTM_RELAYS_ADJACENT* AdjacentRelays;
  short num_nodes;
  DCTM_PATH_RELAYS* PathRelays;
  short* Paths;
  if (stage == DCTM_STAGE_DC)
  {
    num_relays = DCTM_DC_RELAY_NUM;
    num_relay_objects = DCTM_DC_OBJECTS_RELAY_NUM;
    num_adj_relays = DCTM_DC_ADJACENT_RELAYS_NUM;
    num_nodes = DCTM_DC_NODES_NUM;
    undefined = (int)_o_;
    RelayRelay = (bool*)DctmDCRelayRelay;
    RelayObjects = (int*)DctmDCRelayObjects;
    AdjacentRelays = (DCTM_RELAYS_ADJACENT*)DctmDCAdjacentRelays;
    Paths = &DctmDCPaths;
    PathRelays = (DCTM_PATH_RELAYS*)DctmDCPathRelays;
  }
  else
  {
    num_relays = DCTM_AC_RELAY_NUM;
    num_relay_objects = DCTM_AC_OBJECTS_RELAY_NUM;
    num_adj_relays = DCTM_AC_ADJACENT_RELAYS_NUM;
    num_nodes = DCTM_AC_NODES_NUM;
    undefined = (int)_i_;
    RelayRelay = (bool*)DctmACRelayRelay;
    RelayObjects = (int*)DctmACRelayObjects;
    AdjacentRelays = (DCTM_RELAYS_ADJACENT*)DctmACAdjacentRelays;
    Paths = &DctmACPaths;
    PathRelays = (DCTM_PATH_RELAYS*)DctmACPathRelays;
  }

  // relay x relay dependancy
  for (short relay1 = 0 ; relay1 < (num_relays - 1) ; relay1++)
    for (short relay2 = (relay1 + 1) ; relay2 < num_relays ; relay2++)
    {
      RelayRelay[relay1*num_relays+relay2] = RelayRelay[relay2*num_relays+relay1] = false;
      short object1 = 0;
      while (RelayObjects[relay1*num_relay_objects+object1] != undefined && !RelayRelay[relay1*num_relays+relay2])
      {
        short object2 = 0;
        while (RelayObjects[relay2*num_relay_objects+object2] != undefined && !RelayRelay[relay1*num_relays+relay2])
        {
          if (RelayObjects[relay1*num_relay_objects+object1] == RelayObjects[relay2*num_relay_objects+object2])
            RelayRelay[relay1*num_relays+relay2] = RelayRelay[relay2*num_relays+relay1] = true;
          object2++;
        }
        object1++;
      }
    }

  // add adjacent relays to the relay x relay dependancy list
  for (short i = 0 ; i < num_adj_relays ; i++)
    RelayRelay[AdjacentRelays[i].relay1*num_relays+AdjacentRelays[i].relay2] = RelayRelay[AdjacentRelays[i].relay2*num_relays+AdjacentRelays[i].relay1] = true;

  // create table with relays ordered by the number of nodes (2, 1 or 0)
  short relays_nodes[3][64];
  short num_relays_nodes[3] = {0,0,0};
  for (short relay = 0 ; relay < num_relays ; relay++)
  {
    if ((RelayObjects[relay*num_relay_objects+0] < num_nodes) && (RelayObjects[relay*num_relay_objects+1] < num_nodes))
      relays_nodes[2][num_relays_nodes[2]++] = relay;
    else if (RelayObjects[relay*num_relay_objects+0] < num_nodes)
      relays_nodes[1][num_relays_nodes[1]++] = relay;
    else
      relays_nodes[0][num_relays_nodes[0]++] = relay;
  }

  // paths stablished with 1 relay (2 nodes)
  DCTM_PATH_RELAYS path_relays[2000];
  short num_paths = 0;
  for (short relay_index = 0 ; relay_index < num_relays_nodes[2] ; relay_index++)
  {
    short relay = relays_nodes[2][relay_index];
    path_relays[num_paths].node1 = RelayObjects[relay*num_relay_objects+0];
    path_relays[num_paths].node2 = RelayObjects[relay*num_relay_objects+1];
    path_relays[num_paths].relay[0] = relay;
    for (short relay_index = 1 ; relay_index < 6 ; relay_index++)
      path_relays[num_paths].relay[relay_index] = -1;
    num_paths++;
  }

  // paths stablished with 2 relays (1 node each)
  for (short relay1_index = 0 ; relay1_index < (num_relays_nodes[1]-1) ; relay1_index++)
  {
    short relay1 = relays_nodes[1][relay1_index];
    for (short relay2_index = (relay1_index + 1) ; relay2_index < num_relays_nodes[1] ; relay2_index++)
    {
      short relay2 = relays_nodes[1][relay2_index];
      if (RelayRelay[relay1*num_relays+relay2])
      {
        path_relays[num_paths].node1 = RelayObjects[relay1*num_relay_objects+0];
        path_relays[num_paths].node2 = RelayObjects[relay2*num_relay_objects+0];
        path_relays[num_paths].relay[0] = relay1;
        path_relays[num_paths].relay[1] = relay2;
        for (short relay_index = 2 ; relay_index < 6 ; relay_index++)
          path_relays[num_paths].relay[relay_index] = -1;
        num_paths++;
      }
    }
  }

  // paths stablished with 3 relays (2 with 1 node each and a 1 without node)
  for (short relay1_index = 0 ; relay1_index < (num_relays_nodes[1]-1) ; relay1_index++)
  {
    short relay1 = relays_nodes[1][relay1_index];
    for (short relay2_index = (relay1_index + 1) ; relay2_index < num_relays_nodes[1] ; relay2_index++)
    {
      short relay2 = relays_nodes[1][relay2_index];
      for (short relay3_index = 0 ; relay3_index < num_relays_nodes[0] ; relay3_index++)
      {
        short relay3 = relays_nodes[0][relay3_index];
        if (RelayRelay[relay1*num_relays+relay3] && RelayRelay[relay2*num_relays+relay3])
        {
          path_relays[num_paths].node1 = RelayObjects[relay1*num_relay_objects+0];
          path_relays[num_paths].node2 = RelayObjects[relay2*num_relay_objects+0];
          path_relays[num_paths].relay[0] = relay1;
          path_relays[num_paths].relay[1] = relay2;
          path_relays[num_paths].relay[2] = relay3;
          for (short relay_index = 3 ; relay_index < 6 ; relay_index++)
            path_relays[num_paths].relay[relay_index] = -1;
          num_paths++;
        }
      }
    }
  }

  // paths stablished with 4 relays (2 with 1 node each and a 2 without node)
  for (short relay1_index = 0 ; relay1_index < (num_relays_nodes[1]-1) ; relay1_index++)
  {
    short relay1 = relays_nodes[1][relay1_index];
    for (short relay2_index = (relay1_index + 1) ; relay2_index < num_relays_nodes[1] ; relay2_index++)
    {
      short relay2 = relays_nodes[1][relay2_index];
      for (short relay3_index = 0 ; relay3_index < (num_relays_nodes[0] - 1) ; relay3_index++)
      {
        short relay3 = relays_nodes[0][relay3_index];
        for (short relay4_index = (relay3_index + 1) ; relay4_index < num_relays_nodes[0] ; relay4_index++)
        {
          short relay4 = relays_nodes[0][relay4_index];
          if (((RelayRelay[relay1*num_relays+relay3] && RelayRelay[relay2*num_relays+relay4]) || (RelayRelay[relay1*num_relays+relay4] && RelayRelay[relay2*num_relays+relay3])) &&
                RelayRelay[relay3*num_relays+relay4])
          {
            path_relays[num_paths].node1 = RelayObjects[relay1*num_relay_objects+0];
            path_relays[num_paths].node2 = RelayObjects[relay2*num_relay_objects+0];
            path_relays[num_paths].relay[0] = relay1;
            path_relays[num_paths].relay[1] = relay2;
            path_relays[num_paths].relay[2] = relay3;
            path_relays[num_paths].relay[3] = relay4;
            for (short relay_index = 4 ; relay_index < 6 ; relay_index++)
              path_relays[num_paths].relay[relay_index] = -1;
            num_paths++;
          }
        }
      }
    }
  }

  // paths stablished with 5 relays (2 with 1 node each and a 3 without node)
  for (short relay1_index = 0 ; relay1_index < (num_relays_nodes[1]-1) ; relay1_index++)
  {
    short relay1 = relays_nodes[1][relay1_index];
    for (short relay2_index = (relay1_index + 1) ; relay2_index < num_relays_nodes[1] ; relay2_index++)
    {
      short relay2 = relays_nodes[1][relay2_index];
      for (short relay3_index = 0 ; relay3_index < (num_relays_nodes[0] - 2) ; relay3_index++)
      {
        short relay3 = relays_nodes[0][relay3_index];
        for (short relay4_index = (relay3_index + 1) ; relay4_index < (num_relays_nodes[0] - 1) ; relay4_index++)
        {
          short relay4 = relays_nodes[0][relay4_index];
          for (short relay5_index = (relay4_index + 1) ; relay5_index < num_relays_nodes[0] ; relay5_index++)
          {
            short relay5 = relays_nodes[0][relay5_index];
            if (((RelayRelay[relay1*num_relays+relay3] && RelayRelay[relay3*num_relays+relay4]) && (RelayRelay[relay4*num_relays+relay5] && RelayRelay[relay2*num_relays+relay5])) ||
                ((RelayRelay[relay1*num_relays+relay3] && RelayRelay[relay3*num_relays+relay5]) && (RelayRelay[relay4*num_relays+relay5] && RelayRelay[relay2*num_relays+relay4])) ||
                ((RelayRelay[relay1*num_relays+relay4] && RelayRelay[relay3*num_relays+relay4]) && (RelayRelay[relay3*num_relays+relay5] && RelayRelay[relay2*num_relays+relay5])) ||
                ((RelayRelay[relay1*num_relays+relay4] && RelayRelay[relay4*num_relays+relay5]) && (RelayRelay[relay3*num_relays+relay5] && RelayRelay[relay2*num_relays+relay3])) ||
                ((RelayRelay[relay1*num_relays+relay5] && RelayRelay[relay3*num_relays+relay5]) && (RelayRelay[relay3*num_relays+relay4] && RelayRelay[relay2*num_relays+relay4])) ||
                ((RelayRelay[relay1*num_relays+relay5] && RelayRelay[relay4*num_relays+relay5]) && (RelayRelay[relay3*num_relays+relay4] && RelayRelay[relay2*num_relays+relay3])))
            {
              path_relays[num_paths].node1 = RelayObjects[relay1*num_relay_objects+0];
              path_relays[num_paths].node2 = RelayObjects[relay2*num_relay_objects+0];
              path_relays[num_paths].relay[0] = relay1;
              path_relays[num_paths].relay[1] = relay2;
              path_relays[num_paths].relay[2] = relay3;
              path_relays[num_paths].relay[3] = relay4;
              path_relays[num_paths].relay[4] = relay5;
              for (short relay_index = 5 ; relay_index < 6 ; relay_index++)
                path_relays[num_paths].relay[relay_index] = -1;
              num_paths++;
            }
          }
        }
      }
    }
  }


  short path = 0;
  for (short path1 = 0 ; path1 < num_paths ; path1++)
  {
    bool found = false;
    for (short path2 = 0 ; path2 < path ; path2++)
      if ((path_relays[path1].node1 == PathRelays[path2].node1) && (path_relays[path1].node2 == PathRelays[path2].node2))
      {
        found = true;
        break;
      }
    if (!found)
    {
      PathRelays[path].node1 = path_relays[path1].node1;
      PathRelays[path].node2 = path_relays[path1].node2;
      for (short relay_index = 0 ; relay_index < 6 ; relay_index++)
        PathRelays[path].relay[relay_index] = path_relays[path1].relay[relay_index];
      path++;
    }
  }

  *Paths = path;

  /*FILE* a = fopen("/u/jfulco/paths", "a+");
  for (short i = 0 ; i < path ; i++)
  {
    if (stage == DCTM_STAGE_DC)
      fprintf(a, "DC%02d %s-%s\t", i, DctmDCObjects[PathRelays[i].node1], DctmDCObjects[PathRelays[i].node2]);
    else
      fprintf(a, "AC%02d %s-%s\t", i, DctmACObjects[PathRelays[i].node1], DctmACObjects[PathRelays[i].node2]);
    for (short j = 0 ; j < 6 ; j++)
      if (PathRelays[i].relay[j] >= 0)
        if (stage == DCTM_STAGE_DC)
          fprintf(a, "%12s\t", idctm.GetDCRelayLabel((DCTM_DC_RELAY)PathRelays[i].relay[j]));
        else
          fprintf(a, "%12s\t", idctm.GetACRelayLabel((DCTM_AC_RELAY)PathRelays[i].relay[j]));
    fprintf(a, "\n");
  }
  fclose(a);*/
}
//---------------------------------------------------------------------------------------------------------------------
// RelaysUpdate
//---------------------------------------------------------------------------------------------------------------------
void DctmGDT::RelaysUpdate(int slot, int chan, int pin_index, DCTM_STAGE stage)
{
  // debug
  GDTDebug("RelaysUpdate(slot=%d, chan=%d, pin_index=%d, stage=%d)", slot, chan, pin_index, stage);

  short num_relays;
  short num_relay_objects;
  short num_adj_relays;
  short num_paths;
  short num_objects;
  int undefined;
  bool* RelayRelay;
  int* RelayObjects;
  DCTM_RELAYS_ADJACENT* AdjacentRelays;
  DCTM_PATH_RELAYS* PathRelays;
  if (stage == DCTM_STAGE_DC)
  {
    num_relays = DCTM_DC_RELAY_NUM;
    num_relay_objects = DCTM_DC_OBJECTS_RELAY_NUM;
    num_adj_relays = DCTM_DC_ADJACENT_RELAYS_NUM;
    num_paths = DctmDCPaths;
    num_objects = DCTM_DC_OBJECTS_NUM;
    undefined = (int)_o_;
    RelayRelay = (bool*)DctmDCRelayRelay;
    RelayObjects = (int*)DctmDCRelayObjects;
    AdjacentRelays = (DCTM_RELAYS_ADJACENT*)DctmDCAdjacentRelays;
    PathRelays = (DCTM_PATH_RELAYS*)DctmDCPathRelays;
  }
  else
  {
    num_relays = DCTM_AC_RELAY_NUM;
    num_relay_objects = DCTM_AC_OBJECTS_RELAY_NUM;
    num_adj_relays = DCTM_AC_ADJACENT_RELAYS_NUM;
    num_paths = DctmACPaths;
    num_objects = DCTM_AC_OBJECTS_NUM;
    undefined = (int)_i_;
    RelayRelay = (bool*)DctmACRelayRelay;
    RelayObjects = (int*)DctmACRelayObjects;
    AdjacentRelays = (DCTM_RELAYS_ADJACENT*)DctmACAdjacentRelays;
    PathRelays = (DCTM_PATH_RELAYS*)DctmACPathRelays;
  }

  // loop all relays and initialize color to black and close them accordingly
  short* relay_color = new short[num_relays];
  EVD_GDTProperty *property; 
  for (short relay = 0 ; relay < num_relays ; relay++)
  {
    relay_color[relay] = 0;
    if (RelayObjects[relay*num_relay_objects+0] != undefined)
      if (stage == DCTM_STAGE_DC)
      {
        if (property = get_property(idctm.GetDCRelayLabel((DCTM_DC_RELAY)relay)))
          if (idctm.GetDCRelayChannels((DCTM_DC_RELAY)relay) & chan)
            property->change_property_boolean(pin_index, dctm->GetBoard(slot)->GetDCRelay(chan, relay));
      }
      else
      {
        if (property = get_property(idctm.GetACRelayLabel((DCTM_AC_RELAY)relay)))
          if (idctm.GetACRelayChannels((DCTM_AC_RELAY)relay) & chan)
            property->change_property_boolean(pin_index, dctm->GetBoard(slot)->GetACRelay(chan, relay));
      }
  }

  // loop all paths, check closed ones assigning distinct color to each relay
  short current_color = 1;
  for (short path = 0 ; path < num_paths ; path++)
  {
    // check if all relays on the path are closed
    bool path_closed = true;
    short relay_index = 0;
    while ((PathRelays[path].relay[relay_index] != -1) && path_closed)
      if (stage == DCTM_STAGE_DC)
        path_closed = path_closed && dctm->GetBoard(slot)->GetDCRelay(chan, PathRelays[path].relay[relay_index++]);
      else
        path_closed = path_closed && dctm->GetBoard(slot)->GetACRelay(chan, PathRelays[path].relay[relay_index++]);

    // if we have a closed path
    if (path_closed)
    {
      // find if any relay on this path has already a color defined and use it instead of the current one
      short color_to_use = 0;
      relay_index = 0;
      while ((PathRelays[path].relay[relay_index] != -1) && (color_to_use == 0))
        color_to_use = relay_color[PathRelays[path].relay[relay_index++]];
      if (color_to_use == 0)
        color_to_use = current_color++;

      // apply the selected color to all relays on the path
      relay_index = 0;
      while (PathRelays[path].relay[relay_index] != -1)
        relay_color[PathRelays[path].relay[relay_index++]] = color_to_use;
    }
  }

  // loop all relays, update color based on relationship, repeat until no more updates
  bool change;
  do
  {
    change = false;
    for (short relay1 = 0 ; relay1 < (num_relays-1) ; relay1++)
      if (relay_color[relay1])
        for (short relay2 = (relay1+1) ; relay2 < num_relays ; relay2++)
          if (relay_color[relay2] && RelayRelay[relay1*num_relays+relay2] && relay_color[relay1] != relay_color[relay2])
          {
            if (relay_color[relay1] < relay_color[relay2])
              relay_color[relay2] = relay_color[relay1];
            else
              relay_color[relay1] = relay_color[relay2];
            change = true;
          }
  }
  while(change);

  // loop all relays and find highest color assigned to them
  current_color = 0;
  for (short relay = 0 ; relay < num_relays ; relay++)
    if (relay_color[relay] > current_color)
      current_color = relay_color[relay];

  // loop all colors and rearrange them accordingly
  for (short color = 1 ; color <= current_color ; color++)
  {
    short relay;
    for (relay = 0 ; relay < num_relays ; relay++)
      if (relay_color[relay] == color)
        break;
    if (relay == num_relays)
    {
      bool done = false;
      while (!done)
      {
        for (short relay1 = 0 ; relay1 < num_relays ; relay1++)
          if (relay_color[relay1] > color)
          {
            relay_color[relay1]--;
            if (relay_color[relay1] == color)
              done = true;
          }
        current_color--;
      }
    }
  }

  // loop all objects and clear color
  short* object_color = new short[num_objects];
  for (short object = 0 ; object < num_objects ; object++)
    object_color[object] = 0;

  // loop all objects of all relays and assign relay color to each object
  for (short relay = 0 ; relay < num_relays ; relay++)
    if (relay_color[relay])
      for (short object_index = 0 ; RelayObjects[relay*num_relay_objects+object_index] != undefined ; object_index++)
        if (object_color[RelayObjects[relay*num_relay_objects+object_index]] == 0)
          object_color[RelayObjects[relay*num_relay_objects+object_index]] = relay_color[relay];

  // loop all additional objects and assign relay color to them
  for (short index = 0 ; index < num_adj_relays ; index++)
    if (relay_color[AdjacentRelays[index].relay1] == relay_color[AdjacentRelays[index].relay2] && relay_color[AdjacentRelays[index].relay1])
      for (short object_index = 0 ; object_index < DCTM_ADJACENT_RELAYS_OBJECT_NUM ; object_index++)
        object_color[AdjacentRelays[index].object[object_index]] = relay_color[AdjacentRelays[index].relay1];

  // loop all objects and set color
  DCTM_PATH_COLORS colors[] = {COLOR_BLACK, COLOR_YELLOW, COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_BROWN,
                                            COLOR_YELLOW, COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_BROWN};
  EVD_GDTGraphicTag* t;
  for (short object = 0 ; object < num_objects ; object++)
    if (t = get_graphictag(stage == DCTM_STAGE_DC ? DctmDCObjects[object] : DctmACObjects[object]))
    {
      t->set_visible(false);
      if (DctmPathsEnabled)
        t->set_color(colors[object_color[object]]);
    }

  // delete arrays
  delete [] relay_color;
  delete [] object_color;
}

