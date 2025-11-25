/* *****************************************************************************
    Copyright (C) LTX 1993.  All rights reserved.

    File: system_configs.cxx

    Created:  Vincent Schommer,  Date 9-20-93

    Purpose: Member functions for tester_config_struct and system_config_struct
		to support tester hardware configuration.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        10-18-93  vas  Initial version
	10-25-93  vas  Modified for phased builds
	12-10-93  vas  Added member functions
	12-16-93  vas  Added additional member functions
	12-28-93  vas  Updated pin_used[] array and CBITS for Delta Series
	01-14-94  vas  Added EMM member functions for D100
		       Added WTM member functions for Delta Series
	04-25-94  vas  Added function GetBoardStatus to find a board by register name
          6-3-94  vas  Revised size of CPM_size[] for D50 (use MAX_CPM_BOARDS)
	06-15-94  vas  Corrected loop limit error in GetBoardStatus()
	09-22-94  vas  Updated SetPPMU() for Delta Series
                       Added GetChannelRange() and revised GetPPMU()
	10-24-94  vas  Moved "system_configs.cxx" to here from $ms/rtls/utility to make
		         available for EV_LIB in addition to EXEC_LIB
        01-24-96  vas  Revised GetPpmuUsedSize() to work for MM and Delta Series
        09-24-96  vas  'Purify' code cleanup (SPR LTXtr07945)
        12-09-96  vas  Revised code for DeltaNT configuration (SPR LTXtr08407)
        12-19-96  vas  Revised code for DeltaNT configuration (SPR LTXtr08407)
	07-21-97  vas  Removed preliminary conditional compile symbol for Delta NT (SPR LTXtr12059)
        08-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                       Remove unneeded S_TPA #defines.
	07-31-98  vas  Revised for PECHF board (SPR LTXsj22352)
	10-01-98  vas  Added support for the CTMU (SPR LTXun00529)
	12-02-98  vas  Removed use of APG_mux[] (SPR LTXun01461)
	07-21-99  vas  Added tester config baseline for Fusion HF (SPR LTXun05617)
	 9- 9-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)
	 9-23-99  vas  Added GetMaxTestHead() (SPR LTXun06665)
	11-05-99  vas  Update TSW For Two Test Heads (SPR LTXun05291)
        01-12-00  vas  Added hardware licensing (SPR LTXun08265)
	07-05-00  eyy  Added Action Bus (SPR LTXun11993)
	12-19-02  vas  Deleted obsolete data members (SPR LTXun23525)
        05-05-03  vas  Added GetPECType() (SPR 74258)
	08-09-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <rtus_stubs.h>
#include <hwp.h>

#if defined(ENVISION_TC)
#include <tester_struct.h>
#include <TestProg_TRIL.hxx>
#include "set"
#include "iosfwd"
#include "PinType.hxx"


/* *************************************************
	Methods for tester_config_struct
   ************************************************* */

evC_board_types_t tester_config_struct::
GetPECType(int32 head_num, int32 channel)
{
  return (head[head_num].pe_type[EVH_PeBoardNum(channel)]);
}

  /* CTMU resource status */
boolean tester_config_struct::
GetCTMUStatus()
{
    return (ctmu != EVc_NoCTMU);
}
  /* tester type */
int32 tester_config_struct::
GetTesterType()
{
    return (tester_type);
}

  /* hardware baseline */
  /* For support of VX5 mixed baselines, the baseline integer was broken into
     three sections, baseline, optional low baseline, and four board group flags 
     identifying use of the low baseline.  The bit masking are:

     3 3 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 1 1
     1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0
     ---------------------------------------------------------------
             [       group mask bits       ] [  low BL ] [ high BL ]
  */

void tester_config_struct::
SetBaseline(int base)
{
    baseline = (base & EVc_HI_BASELINE_MASK) >> EVc_HI_BASELINE_SHIFT;
    low_baseline = (base & EVc_LO_BASELINE_MASK) >> EVc_LO_BASELINE_SHIFT;
    if (low_baseline < 1)
	low_baseline = baseline;
    baseline_groups = (base & EVc_GR_BASELINE_MASK) >> EVc_GR_BASELINE_SHIFT;
}

int32 tester_config_struct::
GetBaseline() const
{
    return (baseline);
}

int32 tester_config_struct::
GetLowBaseline() const
{
    return (low_baseline);
}
HWFeatures tester_config_struct::
GetHWFeature()
{
    return (hw_features);
}

void tester_config_struct::
SetHeadType(int32 headtype){

    test_head_type = headtype;
}

/* *****************************************************************************
   Routine: GetMinBaselineFoundByBoardtype, GetMaxBaselineFoundByBoardtype
   Purpose: Return min baseline and max baseline for given board type 
            Return -1 if not found
   ***************************************************************************** */

int tester_config_struct::
GetMinBaselineFoundByBoardtype(evC_board_types_t bd_type)
{
    int min_boardbaseline = INT_MAX;
    for (int jj =0 ; jj < MAX_TESTER_PINS/PINS_PER_PE; jj++) {
        int ii = jj&FX1_32PEC_MASK;
	if(DigitalbaselineInBoard[ii].board_types ==  bd_type) {
	    if (DigitalbaselineInBoard[ii].found_board_baseline < min_boardbaseline)
	        min_boardbaseline = DigitalbaselineInBoard[ii].found_board_baseline;
	}
    }
    if (min_boardbaseline == INT_MAX)
	return -1; // not found
    return min_boardbaseline;
}

int tester_config_struct::
GetBoardBaseline(evD_DigitalTypes type)
{
    int max_boardbaseline = -1;
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
    if (type == evD_FX1Digital)
        bd_type = EVb_PECFX;
    else if (type == evD_FXHVDigital)
        bd_type = EVb_PECFXHV;
    else if (type == evD_FXHSDigital)
        bd_type = EVb_PECHS;
    else if (type == evD_FXHDDigital)
        bd_type = EVb_PECFX2;
    for (int jj =0 ; jj < MAX_TESTER_PINS/PINS_PER_PE; jj++) {
        int ii = jj&FX1_32PEC_MASK;
	if(DigitalbaselineInBoard[ii].board_types ==  bd_type)
	    return (DigitalbaselineInBoard[ii].actual_board_baseline);
    }
    return (max_boardbaseline);
 }

// UHSIO
// void tester_config_struct::
// SetHSIOCoupling (int32 tester_chan, bool value  )
// {
//     // cache is 0 base ( 0 to 255 )
//     int iidx = tester_chan - HSIOTX1P;
//     // cache 0 base
//     if( (iidx < EV_NUM_HSIO_PINS) && (iidx >= 0 ))
// 	hsio_setup.ac_dc_coupling[iidx] = value;
// }

  /* hardware baseline */
void system_config_struct::
SetBaseline(int base)
{
    tester_config.SetBaseline(base);
}

int32 system_config_struct::
GetBaseline() const
{
    return (tester_config.GetBaseline());
}

int32 system_config_struct::
GetLowBaseline() const
{
    return (tester_config.GetLowBaseline());
}
int32 system_config_struct::
GetTestHead()
{
    return (tester_config.test_head);
}

boolean system_config_struct::
GetCTMUStatus()
{
    return (tester_config.GetCTMUStatus());
}

HWFeatures system_config_struct::
GetHWFeature()
{
    return (tester_config.GetHWFeature());
}

int system_config_struct::
GetBoardIndex(evC_board_cat_t category, int32 head_num, int32 tpa, int32 instance)
{
    int ii = 0;

    while (ii < MAX_BOARDS_PER_SYS) {
	if ((bd_array[ii].tpa == tpa) && (bd_array[ii].head == head_num) && (bd_array[ii].category == category) && (bd_array[ii].instance == instance))
	    return (ii);
	ii++;
    }
    return(ii);
}
/* *************************************************
   Add a board to the confug board array
   ************************************************* */

boolean system_config_struct::
AddBoardToArray(evC_board_id_struct_t *bd)
{
    boolean ret_val = FALSE;

    // find last valid entry in the array
    int index = GetBoardIndex(EVc_NO_BD_TYPE, 0, 0, 0);
    if (index < MAX_BOARDS_PER_SYS) {
	bd_array[index] = *bd ;
	ret_val = TRUE;
    }
    return (ret_val);
}


/* **************************************************************
      Intialization of cage number, board num 
   ************************************************************** */
void system_config_struct::
IntializationInstalledDigitalCages()
{
    tester_config.InstalledDigitalCages.SetDigitalNumCage(-1);
    for (int i = 0; i < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE)/8; i++) {
      tester_config.InstalledDigitalCages.SetNumBoardInCage(i, 0);
	for (int j =0; j < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE)/4 ; j++) {
	  tester_config.InstalledDigitalCages.SetChannelInBoardPerCage(i,j,-1);
	}
    }
       
}

/* **************************************************************
      Set the cage number, board num from board array data
   ************************************************************** */

void system_config_struct::
SetInstalledDigitalCages(evC_board_id_struct_t *bds )
{

   IntializationInstalledDigitalCages();
   int cage_count = 0;
   int num_board_cage1 = 0; int board_cage1 = 0; 
   int num_board_cage2 = 0; int board_cage2 = 0;
   int num_board_cage3 = 0; int board_cage3 = 0;
   int num_board_cage4 = 0; int board_cage4 = 0;
   int cage = -1; 
    boolean cage1=FALSE,cage2=FALSE,cage3=FALSE,cage4=FALSE;
    cage = -1;
    for  (int ii =0; ii < MAX_BOARDS_PER_SYS; ii++) {
       cage = ii/(PINS_PER_PE/2);
       if ( bds[ii].status == INSTALLED ) {
	 if ( ( bds[ii].bd_type == EVb_PECFX ) || ( bds[ii].bd_type == EVb_PECFX2 ) || ( bds[ii].bd_type == EVb_PECHS ) || ( bds[ii].bd_type == EVb_PECFXHV ) ){
	   if ( cage == 0) {
	       tester_config.InstalledDigitalCages.SetChannelInBoardPerCage(cage, num_board_cage1, (PINS_PER_PE*ii));
	       tester_config.InstalledDigitalCages.SetNumBoardInCage(cage, ++num_board_cage1);
	       if (!cage1) {
		   cage1 = TRUE;
		   cage_count++;
	       }
	   }
	   else if ( cage == 1) {
	       tester_config.InstalledDigitalCages.SetChannelInBoardPerCage(cage, num_board_cage2, (PINS_PER_PE*ii));
	       tester_config.InstalledDigitalCages.SetNumBoardInCage(cage, ++num_board_cage2);
	       if (!cage2) {
		  cage2 = TRUE;
		  cage_count++;
	       }
	   }
	   else if ( cage == 2) {
	       tester_config.InstalledDigitalCages.SetChannelInBoardPerCage(cage, num_board_cage3, (PINS_PER_PE*ii));
	       tester_config.InstalledDigitalCages.SetNumBoardInCage(cage, ++num_board_cage3);
	       if (!cage3) {
		   cage3 = TRUE;
		   cage_count++;
	       }
	   }
	   else if ( cage == 3) {
	       tester_config.InstalledDigitalCages.SetChannelInBoardPerCage(cage, num_board_cage4, (PINS_PER_PE*ii));
	       tester_config.InstalledDigitalCages.SetNumBoardInCage(cage, ++num_board_cage4);
	       if (!cage4) {
		   cage4 = TRUE;
		   cage_count++;
	       }
	   }  
	   tester_config.InstalledDigitalCages.SetDigitalNumCage( cage_count);
	 }
       }
    }
}


/* **************************************************************
	Miscellaneous board array data access functions
   ************************************************************** */

#endif				       /* if defined ENVISION_TC */

//------------------------------------------------------------------------------
evC_board_id_struct_t::evC_board_id_struct_t( void )

   : reg( FIRST_REG ),
     category( EVc_NO_BD_TYPE ),
     crate_type( 0 ),
     head( 0 ),
     tpa( 0 ),
     instance( 0 ),
     chnls_per_bd( 0 ),
     bd_type( EVb_BD_NOT_INSTALLED ),
     var( 0 ),
     rev( 0 ),
     serial_num( 0 ),
     prefix( 0 ),
     base( 0 ),
     status( UNKNOWN_STATUS ),
     error( FALSE )

{} // evC_board_id_struct_t::evC_board_id_struct_t( void ) */

//------------------------------------------------------------------------------
evC_board_id_struct_t::~evC_board_id_struct_t( void )
{} // evC_board_id_struct_t::~evC_board_id_struct_t( void ) */


/* ***************************************************************************** */

static int ev_CachedDigitalType = evD_UnknownDigital;

enum evD_TestHeadType{
    evD_HF_Head,
    evD_HFi_Head,
    evD_CX_Head,
    evD_DX_Head,
    evD_MX_Head,
    evD_EX_Head,
    evD_MX20C_Head,	
    evD_LX_Head,
    evD_GENERIC_Head
};

static struct {
    evD_DigitalTypes Dig;
    const char *Name;
} evD_DigitalConfig[] = {
    { evD_UnknownDigital,	"Unknown" },
    { evD_VX125Digital,		"VX125" },
    { evD_VX250Digital,		"VX250" },
    { evD_VX3Digital,		"VX3" },
    { evD_VX4Digital,		"VX4" },
    { evD_VX5Digital,		"VX5" },
    { evD_VX5_EPCDigital,	"VX5_EPC" },    
    { evD_VX6Digital,		"VX6" },
    { evD_FX1Digital,		"FX1" },
    { evD_FXHVDigital,        	"HV" },
    { evD_FXHSDigital,        	"HS" },
    { evD_FXHDDigital,        	"FX2" },
    { evD_DPIN96Digital,           "DPIN96" },
    { evD_MixedDigital,        	"MIXED" }
};

static struct {
    evD_TestHeadType TestHead;
    const char *Name;
} evD_HeadDigitalConfig[] = {
  {evD_HF_Head,       "HF"  },
  {evD_HFi_Head,      "HFi" },
  {evD_CX_Head,       "CX" },
  {evD_DX_Head,       "DX" },
  {evD_MX_Head,       "MX" },
  {evD_EX_Head,       "EX" },
  {evD_MX20C_Head,    "MX20C" },
  {evD_LX_Head,       "LX" },
  {evD_GENERIC_Head,  "GENERIC" }
};

evD_DigitalTypes evD_GetTypeFromString(const char *name)
{
    if(name != NULL)
    {
        for(int ii = 0; ii < EV_DIM(evD_DigitalConfig); ii++)
        {
            if(strcmp(evD_DigitalConfig[ii].Name, name) == 0)
                return evD_DigitalConfig[ii].Dig;
        }
    }
    return evD_UnknownDigital;
}

int evD_GetBoardBaseline(const char *name)
{
    evD_DigitalTypes bdtype = evD_GetTypeFromString(name);
    if (bdtype != evD_UnknownDigital)
        return ev_ts->TesterHWConfig.tester_config.GetBoardBaseline(bdtype);
    return -1;
}

static void evD_DigEnum ()
{
    int NumTokens = EV_DIM(evD_DigitalConfig);
    tr_assert (NumTokens > 0);
    int EnumIndex = ev_EnumCreateType ("Dig:", NumTokens, SystemDefined);
    tr_assert (EnumIndex >= 0);
    for (int ii = 0; ii < NumTokens; ii++)
        ev_EnumAddElement (EnumIndex, evD_DigitalConfig[ii].Name, (int) evD_DigitalConfig[ii].Dig);
}

static void evD_HeadEnum ()
{
    int NumTokens = EV_DIM(evD_HeadDigitalConfig);
    tr_assert (NumTokens > 0);
    int EnumIndex = ev_EnumCreateType ("testhead_type:", NumTokens, SystemDefined);
    tr_assert (EnumIndex >= 0);
    for (int ii = 0; ii < NumTokens; ii++)
        ev_EnumAddElement (EnumIndex, evD_HeadDigitalConfig[ii].Name, (int) evD_HeadDigitalConfig[ii].TestHead);
}
static int evD_GetFX1DigType ()
{
    int ntypes = 0;
    int NFX1 = 0, NHV = 0, NHS = 0, NHD = 0;

    // diamond tester type is FX1.
    if ( ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_GENERIC_HEAD ) {
        return evD_DPIN96Digital;
    }

		// Sequence through the pe_type array looking for the various X Series digital cards.
		// Count any instances found. At zero to one transition of count, increment number of
		// board types found.
    for (int ii = 0; ii < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type); ii++) {
    	evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[ii];
    	switch(bd_type) {
        case EVb_PECFX:
            if (NFX1 == 0)
                ntypes++;
            NFX1++;
            break;
        case EVb_PECHS:
            if (NHS == 0)
                ntypes++;
            NHS++;
            break;
        case EVb_PECFX2:
            if (NHD == 0)
                ntypes++;
            NHD++;
            break;
        case EVb_PECFXHV:
            if (NHV == 0)
                ntypes++;
            NHV++;
            break;
	default:
	    break;
	}
    }
    if (ntypes > 1)
	return evD_MixedDigital;		// multiple board types found
		// Single board type found, return the enum representing that type
    if (NFX1 > 0)
	return evD_FX1Digital;
    if (NHV > 0)
	return evD_FXHVDigital;
    if (NHS > 0)
	return evD_FXHSDigital;
    if (NHD > 0)
	return evD_FXHDDigital;
    return evD_FX1Digital;
}

static int evD_GetSystemDigitalType(bool UseCaching = TRUE)
{
    if (UseCaching && (ev_CachedDigitalType != evD_UnknownDigital))
	return ev_CachedDigitalType;
    int type = evD_UnknownDigital;

    if (ev_ts->TesterHWConfig.tester_config.tester_type == EVX_VX5)
    	type = evD_VX5Digital;
    else if (ev_ts->TesterHWConfig.tester_config.tester_type == EVX_VX5_EPC)
        type = evD_VX5_EPCDigital;
    else if (ev_ts->TesterHWConfig.tester_config.tester_type == EVX_FX1)
        type = evD_GetFX1DigType ();
    else 
    	type = evD_VX4Digital;

    ev_CachedDigitalType = type;
    return type;
}

int ev_GetDigTypeFromPin(const EV_Pgid &pgid)
{
    int ret = evD_UnknownDigital;
    if (pgid.Valid()) {
    	ret = evD_GetSystemDigitalType();
    	if (ret == evD_MixedDigital) {
    	    int ntypes = 0;
    	    int NFX1 = 0, NHV = 0, NHS = 0, NHD = 0;
	    int npins = 0;
	    int *pins = pgid.GetPinList(npins);
            ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
	    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	        for (int ii = 0; ii < npins; ii++) {
	            int32 slot = EV_CURTP->GetPinLog(pins[ii], site) / PINS_PER_PE;
		    if ((slot >= 0) && (slot < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type))) {
    			evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[slot];
		    	switch(bd_type) {
		        case EVb_PECFX:
		            if (NFX1 == 0)
		                ntypes++;
		            NFX1++;
		            break;
		        case EVb_PECHS:
		            if (NHS == 0)
		                ntypes++;
		            NHS++;
		            break;
		        case EVb_PECFX2:
		            if (NHD == 0)
		                ntypes++;
		            NHD++;
		            break;
		        case EVb_PECFXHV:
		            if (NHV == 0)
		                ntypes++;
		            NHV++;
		            break;
			default:
			    break;
			}
		    }
		}
	    }
    	    if (ntypes > 1)
	    	ret = evD_MixedDigital;		// multiple board types found
		// Single board type found, return the enum representing that type
	    else if (NFX1 > 0)
	    	ret = evD_FX1Digital;
	    else if (NHV > 0)
	    	ret = evD_FXHVDigital;
	    else if (NHS > 0)
	    	ret = evD_FXHSDigital;
	    else if (NHD > 0)
	    	ret = evD_FXHDDigital;
    	}
    }
    return ret;
}

int ev_GetDigTypeFromSlot(int slot)
{
    int ret = evD_UnknownDigital;
    if (slot >= 0) {
    	ret = evD_GetSystemDigitalType();
    	if (ret == evD_MixedDigital) {
	    if (slot < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type)) {
		switch(ev_ts->TesterHWConfig.tester_config.head[0].pe_type[slot]) {
		    case EVb_PECFX:
			ret = evD_FX1Digital;
			break;
		    case EVb_PECFXHV:
			ret = evD_FXHVDigital;
			break;
		    case EVb_PECHS:
			ret = evD_FXHSDigital;
			break;
		    case EVb_PECFX2:
			ret = evD_FXHDDigital;
			break;
		    default:
			break;
		}
	    }
	    else
		ret = evD_UnknownDigital;		// parameter check error
    	}
    }
    return ret;
}


static void evD_DigType (Expr *ee)
{
    tr_assert (ee != NULL);
    int type = evD_GetSystemDigitalType(false);
    ee -> Jam (type);
}

Expr* evD_GetConstraintExpr(const char* resource_name, EVP_AllConstraint constraint_index, int column)
{
    char buff[4096];
    const char* constraint_name = EVP_AllConstraintName (constraint_index);
    const char* column_name = EVO_PinType::GetAllColumnName (column);
	if ((resource_name != NULL) && (constraint_name != NULL) && (column_name != NULL)) {

		sprintf(buff, "%s.%s.%s.%s", EV_CURTP->GetConfigRecName(), EV_NS(resource_name),
				EV_NS(constraint_name), EV_NS(column_name));
		Expr* cell = BaseSymbol::ExprLookup(buff);
 		return cell;
	}   
	return NULL;
}


evC_inst_type evD_GetEqvDigType(evD_DigitalTypes dig_type)
{
	switch(dig_type) {
		case evD_VX250Digital:	return EVc_DIG_VX2;
		case evD_VX3Digital:	return EVc_DIG_VX3;
		case evD_VX4Digital:	return EVc_DIG_VX4;
		case evD_VX5Digital: 	return EVc_DIG_VX5;  
	//	case evD_FX1Digital:	return EVc_DIG_FX1;
	//	case evD_FXHVDigital:	return EVc_DIG_FXHV;
	//	case evD_FXHSDigital:	return EVc_DIG_FXHD;
	//	case evD_FXHDDigital:	return EVc_DIG_FXHD;
		default:
			break;
	}
	return EVc_MAX_INST_TYPES;
}


double evD_GetConstraintValue(evD_DigitalTypes dig_type, EVP_AllConstraint constraint_index, int column)
{
    // convert digital_type enum to resource name
    // since we will use the driver names defined in idriver. 
    // evD_get_instrument_name() has to be replaced.
	//const char *resource_name = evD_get_instrument_name(evD_GetEqvDigType(dig_type));
	const char *resourceName;
	evC_inst_type instType = evD_GetEqvDigType(dig_type);
	if ( instType == EVc_MAX_INST_TYPES) {
		// X-Series digitials
		resourceName = evD_GetDigitalHWTypeName(dig_type);
	}
	else {
		resourceName = evD_get_instrument_name(instType);
	}
	if (resourceName != NULL) {
		Expr *cell = evD_GetConstraintExpr(resourceName, constraint_index, column);
		if (cell != NULL)
			return cell -> GetValue();
	}
	return TR_NO_FLOAT;
}

int evD_GetDigitalTypeList(evD_DigitalTypes *types, int max_types)
{
	if (types == NULL)
		return 0;
    int NFX1 = 0, NHV = 0, NHS = 0, NHD = 0;
		// Sequence through the pe_type array looking for the various X Series digital cards.
		// Count any instances found. At zero to one transition of count, increment number of
		// board types found.
	    for (int ii = 0; ii < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type); ii++) {
 	   		evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[ii];
    		switch(bd_type) {
        	case EVb_PECFX:
            	NFX1++;
            	break;
        	case EVb_PECHS:
            	NHS++;
            	break;
        	case EVb_PECFX2:
            	NHD++;
            	break;
        	case EVb_PECFXHV:
            	NHV++;
            	break;
		default:
	    	break;
		}
    }
	int ntypes = 0;
 	if ((NFX1 > 0) && (ntypes < max_types))
		types[ntypes++] = evD_FX1Digital;
 	if ((NHV > 0) && (ntypes < max_types))
		types[ntypes++] = evD_FXHVDigital;
 	if ((NHS > 0) && (ntypes < max_types))
		types[ntypes++] = evD_FXHSDigital;
 	if ((NHD > 0) && (ntypes < max_types))
		types[ntypes++] = evD_FXHDDigital;
   	return ntypes;
}

double evD_GetMinValue(int constraint_index, int column)
{
    evD_DigitalTypes Arr[32];			// more than enough for now
	int ntypes = evD_GetDigitalTypeList(Arr, 32);
	double ret = 1e9;					// just a large value
	for (int ii = 0; ii < ntypes; ii++) {
		double val = evD_GetConstraintValue(Arr[ii], (EVP_AllConstraint)constraint_index, column);
		if ((val != TR_NO_FLOAT) && (val < ret))			// calculate min
			ret = val;
	}
	return (ret < 1e8) ? ret : TR_NO_FLOAT;
}

double evD_GetMaxValue(int constraint_index, int column)
{
    evD_DigitalTypes Arr[32];			// more than enough for now
	int ntypes = evD_GetDigitalTypeList(Arr, 32);
	double ret = -1e9;					// just a large negative value
	for (int ii = 0; ii < ntypes; ii++) {
		double val = evD_GetConstraintValue(Arr[ii], (EVP_AllConstraint)constraint_index, column);
		if ((val != TR_NO_FLOAT) && (val > ret))			// calculate max
			ret = val;
	}
	return (ret > -1e8) ? ret : TR_NO_FLOAT;
}


double ev_GetMinTerminationClampSlot(int slot) 
{
	if ((slot >= 0) && (slot < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type))) {
		evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[slot];
		switch(bd_type) {
		case EVb_PECFX:		return evD_GetConstraintValue(evD_FX1Digital, EVP_ClampLo, EVP_ColumnMin);
		case EVb_PECHS:		return evD_GetConstraintValue(evD_FXHSDigital, EVP_ClampLo, EVP_ColumnMin);
		case EVb_PECFX2:	return evD_GetConstraintValue(evD_FXHDDigital, EVP_ClampLo, EVP_ColumnMin);
		case EVb_PECFXHV:	return evD_GetConstraintValue(evD_FXHVDigital, EVP_ClampLo, EVP_ColumnMin);
		default:
			break;
		}
	}
	return evD_GetMaxValue(EVP_ClampLo, EVP_ColumnMin);
}

double ev_GetMaxTerminationClampSlot(int slot)
{
	if ((slot >= 0) && (slot < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type))) {
		evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[slot];
		switch(bd_type) {
		case EVb_PECFX:		return evD_GetConstraintValue(evD_FX1Digital, EVP_ClampHi, EVP_ColumnMax);
		case EVb_PECHS:		return evD_GetConstraintValue(evD_FXHSDigital, EVP_ClampHi, EVP_ColumnMax);
		case EVb_PECFX2:	return evD_GetConstraintValue(evD_FXHDDigital, EVP_ClampHi, EVP_ColumnMax);
		case EVb_PECFXHV:	return evD_GetConstraintValue(evD_FXHVDigital, EVP_ClampHi, EVP_ColumnMax);
		default:
			break;
		}
	}
	return evD_GetMinValue(EVP_ClampHi, EVP_ColumnMax);
}

double ev_GetMinTerminationClampPin(const EV_Pgid &pgid) 
{
	if (pgid.Valid()) {
		int NFX1 = 0, NHS = 0, NHD = 0, NHV = 0;
		int npins = 0;
		int *pins = pgid.GetPinList(npins);
		ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
		for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
			for (int ii = 0; ii < npins; ii++) {
				int32 t_pin = EV_CURTP->GetPinLog(pins[ii], site);
				int32 slot = t_pin / PINS_PER_PE;
				if ((slot >= 0) && (slot < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type))) {
					evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[slot];
					switch(bd_type) {
					case EVb_PECFX:
						NFX1++;
						break;
					case EVb_PECHS:
						NHS++;
						break;
					case EVb_PECFX2:
						NHD++;
						break;
					case EVb_PECFXHV:
						NHV++;
						break;
					default:
						break;
					}
				}
			}
		}
		double ret = -1e9;					// just a large negative value
		if (NFX1 > 0) {
			double val = evD_GetConstraintValue(evD_FX1Digital, EVP_ClampLo, EVP_ColumnMin);
			if ((val != TR_NO_FLOAT) && (val > ret))			// calculate max
				ret = val;
		}
		if (NHS > 0) {
			double val = evD_GetConstraintValue(evD_FXHSDigital, EVP_ClampLo, EVP_ColumnMin);
			if ((val != TR_NO_FLOAT) && (val > ret))			// calculate max
				ret = val;
		}
		if (NHD > 0) {
			double val = evD_GetConstraintValue(evD_FXHDDigital, EVP_ClampLo, EVP_ColumnMin);
			if ((val != TR_NO_FLOAT) && (val > ret))			// calculate max
				ret = val;
		}
		if (NHV > 0) {
			double val = evD_GetConstraintValue(evD_FXHVDigital, EVP_ClampLo, EVP_ColumnMin);
			if ((val != TR_NO_FLOAT) && (val > ret))			// calculate max
				ret = val;
		}
		if (ret > -1e8)
			return ret;
	}
	return evD_GetMaxValue(EVP_ClampLo, EVP_ColumnMin);
}

double ev_GetMaxTerminationClampPin(const EV_Pgid &pgid)
{
	if (pgid.Valid()) {
		int NFX1 = 0, NHS = 0, NHD = 0, NHV = 0;
		int npins = 0;
		int *pins = pgid.GetPinList(npins);
		ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
		for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
			for (int ii = 0; ii < npins; ii++) {
				int32 t_pin = EV_CURTP->GetPinLog(pins[ii], site);
				int32 slot = t_pin / PINS_PER_PE;
				if ((slot >= 0) && (slot < EV_DIM(ev_ts->TesterHWConfig.tester_config.head[0].pe_type))) {
					evC_board_types_t bd_type = ev_ts->TesterHWConfig.tester_config.head[0].pe_type[slot];
					switch(bd_type) {
					case EVb_PECFX:
						NFX1++;
						break;
					case EVb_PECHS:
						NHS++;
						break;
					case EVb_PECFX2:
						NHD++;
						break;
					case EVb_PECFXHV:
						NHV++;
						break;
					default:
						break;
					}
				}
			}
		}
		double ret = 1e9;					// just a large value
		if (NFX1 > 0) {
			double val = evD_GetConstraintValue(evD_FX1Digital, EVP_ClampHi, EVP_ColumnMax);
			if ((val != TR_NO_FLOAT) && (val < ret))			// calculate max
				ret = val;
		}
		if (NHS > 0) {
			double val = evD_GetConstraintValue(evD_FXHSDigital, EVP_ClampHi, EVP_ColumnMax);
			if ((val != TR_NO_FLOAT) && (val < ret))			// calculate max
				ret = val;
		}
		if (NHD > 0) {
			double val = evD_GetConstraintValue(evD_FXHDDigital, EVP_ClampHi, EVP_ColumnMax);
			if ((val != TR_NO_FLOAT) && (val < ret))			// calculate max
				ret = val;
		}
		if (NHV > 0) {
			double val = evD_GetConstraintValue(evD_FXHVDigital, EVP_ClampHi, EVP_ColumnMax);
			if ((val != TR_NO_FLOAT) && (val < ret))			// calculate max
				ret = val;
		}
		if (ret < 1e8)
			return ret;
	}
	return evD_GetMinValue(EVP_ClampHi, EVP_ColumnMax);
}

static void evD_HeadType (Expr *ee)
{
  tr_assert (ee != NULL);
  int type = 0;
  int digital_crate = ev_ts->TesterHWConfig.tester_config.test_head_type;
   switch (digital_crate){
      case EVX_HF_HEAD:
	type  = evD_HF_Head;
	break;
      case EVX_HFi_HEAD:
	type  = evD_HFi_Head;
	break;
      case EVX_CX_HEAD:
	type = evD_CX_Head;
	break;
      case EVX_DX_HEAD:
	type = evD_DX_Head;
	break;
      case EVX_MX_HEAD:
	type = evD_MX_Head;
	break;
      case EVX_LX_HEAD:
  type = evD_LX_Head;
  break;
      case EVX_EX_HEAD:
	type = evD_EX_Head;
	break;
      case EVX_MX20C_HEAD:
	type = evD_MX20C_Head;
	break;
      case EVX_GENERIC_HEAD:
        type = evD_GENERIC_Head;
        break;
    }

    ee -> Jam (type);
}

static void evD_ActionBus (Expr *ee)
{
    tr_assert (ee != NULL);
    boolean actionBus = FALSE;
    
	
    ee -> Jam (actionBus);
}

static void evD_MaxDigPin (Expr *ee)
{
    tr_assert (ee != NULL);
    int maxpin = 0;
    UTL_RESOURCE_MANAGER_PORTAL* UtlResourceManager = UTL_RESOURCE_MANAGER_PORTAL::instance();
    for (int ii = (PINS_PER_TPA - 1); ii >= 0; ii--) {
       if( UtlResourceManager->GetLegacyResourceType( ii ) != EVc_NoPinResource )
       {
	    maxpin = ii;
	    break;
	}
    }
    ee -> Jam (maxpin);
}

static void evD_Baseline (Expr *ee)
{
    tr_assert (ee != NULL);
    ee -> Jam (ev_ts->TesterHWConfig.GetBaseline());
}

static void evD_LowBaseline (Expr *ee)
{
    tr_assert (ee != NULL);
    ee -> Jam (ev_ts->TesterHWConfig.GetLowBaseline());
}

static void evD_MaxTermClamp (Expr *ee)
{
    tr_assert (ee != NULL);
    ee -> Jam (ev_ts->DynamicConfig.LimPETCH_Hi);
}

static void evD_MinTermClamp (Expr *ee)
{
    tr_assert (ee != NULL);
    ee -> Jam (ev_ts->DynamicConfig.LimPETCL_Lo);
}

static void evD_AdapterName (Expr *ee)
{
    tr_assert (ee != NULL);
    if( ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_name[0] != '\0')
      ee -> JamString (ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_name);
    else
      ee -> JamString ("None");
}

static void evD_AdapterRev (Expr *ee)
{
    tr_assert (ee != NULL);
    ee -> Jam (ev_ts->TesterHWConfig.tester_config.EX2HFi_adapter_rev);
}

static void evD_MaxSyncBusFreq (Expr *ee)
{
    tr_assert (ee != NULL);
    if ( ev_ts->TesterHWConfig.tester_config.test_head_type ==
EVX_GENERIC_HEAD) {
        ee->Jam(1.0/10.0e-9); // diamond default is 100MHz.
    }
    else {
        ee -> Jam (1.0/30.0e-9);	// At present hard coded to 33.33333MHz (30nS period) (if needed change based on tester type)
    }
}

static struct {
    const char *Name;
    ExprFundementalType Type;
    const char *Unit;
    void (*func) (Expr *);
    void (*init) ();
} evD_config_recs[] = {
    {	"ActionBusAvailable", 	EXPR_BOOLEAN,	NULL,	evD_ActionBus, 		NULL	    },
    {	"Baseline", 		EXPR_INTEGER,	NULL,	evD_Baseline,		NULL	    },
    {	"LowBaseline", 		EXPR_INTEGER,	NULL,	evD_LowBaseline, 	NULL	    },
    {	"DigitalType", 		EXPR_ENUM,	"Dig:",	evD_DigType,		evD_DigEnum },
    {	"TestHeadType",		EXPR_ENUM,	"testhead_type:",  evD_HeadType,   evD_HeadEnum },
    {	"ClampHiMax", 		EXPR_REAL,	"V",	evD_MaxTermClamp, 	NULL	    },
    {	"ClampLoMin", 		EXPR_REAL,	"V",	evD_MinTermClamp, 	NULL	    },
    {	"MaxDigitalPin",	EXPR_INTEGER,	NULL,	evD_MaxDigPin,		NULL	    },
    {	"AdapterName",	        EXPR_STRING,	NULL,	evD_AdapterName, 	NULL	    },
    {	"AdapterRev",	        EXPR_INTEGER,	NULL,	evD_AdapterRev,		NULL	    },
    {	"MaxSyncBusFreq",	EXPR_REAL,	"Hz",	evD_MaxSyncBusFreq,	NULL	    }
};

void evD_UpdateExprs ()
{
    for (int ii = 0; ii < EV_DIM (evD_config_recs); ii++) {
	Expr *ee = EV_CURTP -> Stage2 () -> GetConfigExpr (ii);
	if (ee == NULL) {
	    if (evD_config_recs[ii].init != NULL)
		evD_config_recs[ii].init ();
	    ee = EV_CURTP -> CreateConfigExpr (BASE_SHMINFO, evD_config_recs[ii].Name);
	    tr_assert (ee != NULL);
	    EV_CURTP -> Stage2 () -> SetConfigExpr (ii, ee);
	    ExprType EType;
	    if (evD_config_recs[ii].Unit != NULL)
	    	EType.SetType (evD_config_recs[ii].Unit);
	    else
		EType.SetType (evD_config_recs[ii].Type);
	    ee -> FixType (EType);
	}
	evD_config_recs[ii].func (ee);
    }
}

