////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mylene Marquez (mem)
// Module:      PinMode.cxx
// Created:     11, 13, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/13/02  mem  Initial implementation by mylene
//
////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include "PatSetup.hxx"
#include "UTLErrorHandler.hxx"
#undef TC
#include "boost/foreach.hpp"
/* ***************************************************************************** */
/* Static struct/data and methods of Class : EVM_PinModes                        */
/* ***************************************************************************** */

struct ev_pm_col_token_details {
    const char *token_string;
    const int   token_value;
};

static ev_pm_col_token_details MuxTokenDetails[] = {
    //token_string,       token_value,                       
    //-----------------   -----------------------------------
    { "None",             EVPM_MuxNone },                    
    { "DualPin",          EVPM_MuxDualPin },                 
    { "QuadPin",          EVPM_MuxQuadPin },                 
};

static ev_pm_col_token_details DiffTokenDetails[] = {
    //token_string,       token_value,                       
    //-----------------   -----------------------------------
    { "None",             EVPM_DiffNorm },                   
    { "Input",            EVPM_DiffIn },                     
    { "Output",           EVPM_DiffOut },                    
    { "Bidirect",         EVPM_DiffBidirect },               
};

static ev_pm_col_token_details DriveTokenDetails[] = {
    //token_string,       token_value,                       
    //-----------------   -----------------------------------
    { "Pattern",          EVPM_DriveNorm },                  
    { "DriveLow",         EVPM_DriveLow },                   
    { "DriveHigh",        EVPM_DriveHigh },                  
    { "DriveOff",         EVPM_DriveOff },                   
    { "DriveOn",          EVPM_DriveOn  },                   
};

static ev_pm_col_token_details CompareTokenDetails[] = {
    //token_string,       token_value,                       
    //-----------------   -----------------------------------
    { "Pattern",          EVPM_CompareNorm },                
    { "SrcSync",          EVPM_SourceSyncDDR },     
    { "Mask",             EVPM_CompareMask },                
};

static ev_pm_col_token_details TerminationTokenDetails[] = {
    //token_string,       token_value,                       
    //-----------------   -----------------------------------
    { "Off",              EVPM_TerminationLoadOff },         
    { "ActiveLoad",       EVPM_TerminationActiveLoad },      
    { "VTT",              EVPM_TerminationVTT },             
    { "HVTT",             EVPM_TerminationHVTT },            
    { "RLoad",            EVPM_TerminationRLV },             
};

static ev_pm_col_token_details ClockSourceTokenDetails[] = {
    //token_string,       token_value,                       
    //-----------------   -----------------------------------
    { "T0",               EVPM_T0_Clock },                   
    { "C0_Sync",          EVPM_C0_Slave },                   
    { "C0_ASync",         EVPM_C0_FreeRun },                 
    { "C1_Sync",          EVPM_C1_Slave },                   
    { "C1_ASync",         EVPM_C1_FreeRun },                 
    { "C2_Sync",          EVPM_C2_Slave },                   
    { "C2_ASync",         EVPM_C2_FreeRun },                 
    { "C3_Sync",          EVPM_C3_Slave },                   
    { "C3_ASync",         EVPM_C3_FreeRun },                 
};

static ev_pm_col_token_details IOTypeTokenToDispDetails[] = {
    //token_string,       token_value,                       
    { "Unidirect",      EVPM_IOTypeNone },                 
    { "Bidirect",       EVPM_IOTypeBidirect }              
};

struct ev_pm_col_token_data {
    const int                total_num_tokens;
    const char *             token_prefix;
    ev_pm_col_token_details *token_details;
};

static ev_pm_col_token_data MuxTokenData            = { (sizeof (MuxTokenDetails)           / sizeof (ev_pm_col_token_details)), EVs_MUX_NAME,              MuxTokenDetails           };
static ev_pm_col_token_data DiffTokenData           = { (sizeof (DiffTokenDetails)          / sizeof (ev_pm_col_token_details)), EVs_DIFF_NAME,             DiffTokenDetails          };
static ev_pm_col_token_data DriveTokenData          = { (sizeof (DriveTokenDetails)         / sizeof (ev_pm_col_token_details)), EVs_DRIVE_NAME,            DriveTokenDetails         };
static ev_pm_col_token_data CompareTokenData        = { (sizeof (CompareTokenDetails)       / sizeof (ev_pm_col_token_details)), EVs_COMPARE_NAME,          CompareTokenDetails       };
static ev_pm_col_token_data TerminationTokenData    = { (sizeof (TerminationTokenDetails)   / sizeof (ev_pm_col_token_details)), EVs_TERMINATION_NAME,      TerminationTokenDetails   };
static ev_pm_col_token_data ClockSourceTokenData    = { (sizeof (ClockSourceTokenDetails)   / sizeof (ev_pm_col_token_details)), EVs_CLOCK_NAME,            ClockSourceTokenDetails   };
static ev_pm_col_token_data IOTypeTokenToDispData   = { (sizeof (IOTypeTokenToDispDetails)  / sizeof (ev_pm_col_token_details)), EVs_IOTYPE_NAME,           IOTypeTokenToDispDetails  };

// WARNING: This array should always be in sync with enum evPM_pin_modes_col defined in PSeq.hxx
static ev_pm_col_token_data *pm_token_details_array[EV_PM_LAST] = { // indexed by evPM_pin_modes_col
    NULL,                     // EV_PM_FIRST, EV_PM_HASH_NAME
    NULL,                     // EV_PM_BUSPIN
    &DriveTokenData,          // EV_PM_DRIVE
    &CompareTokenData,        // EV_PM_COMPARE
    &TerminationTokenData,    // EV_PM_TERMINATION
    &MuxTokenData,            // EV_PM_MUX
    &DiffTokenData,           // EV_PM_DIFF
    NULL,                     // EV_PM_CLK_PIN ** Deprecated
    &ClockSourceTokenData,    // EV_PM_CLK_SOURCE
    NULL,                     // EV_PM_SS_CLK_PIN
    NULL,                     // EV_PM_INSTR_MODE
};

/* ***************************************************************************** */

struct ResourceWithUserDefinitions {
    const char *resource_token;
    int max_user_tokens;
};

// Note: max_user_tokens = 64 is arbitary, and should be configured during integration
static ResourceWithUserDefinitions PinModeResourceWithUserDefinitions[] = {
    //{ EVs_DRIVE_FORMATS_NAME,	64 },
    //{ EVs_COMPARE_FORMATS_NAME,	64 },
    //{ EVs_IO_FORMATS_NAME,	64 }
};
static int NumPinModeResourceWithUserDefinitions = sizeof (PinModeResourceWithUserDefinitions) / sizeof (ResourceWithUserDefinitions);

void EVM_PinModes::
InitializeEnum ()
{
    for (int column_index = (int)EV_PM_FIRST; column_index < (int)EV_PM_LAST; column_index++) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
	    int total_col_num_tokens = col_token_data -> total_num_tokens;
            const char *col_token_prefix = col_token_data -> token_prefix;
            ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
	    if ((total_col_num_tokens > 0) && (col_token_prefix != NULL) && (col_token_details != NULL)) {
		int additional_user_resource_tokens = 0;
		for (int index = 0; index < NumPinModeResourceWithUserDefinitions; index++) {
		    if (strcmp (col_token_prefix, PinModeResourceWithUserDefinitions[index].resource_token) == 0) {
			additional_user_resource_tokens = PinModeResourceWithUserDefinitions[index].max_user_tokens;
			break;
		    } // if (strcmp (pin_mode_resource_name, ...)
		} // for (int index = 0; ...)
		char buff[256];
		sprintf (buff, "%s:", col_token_prefix);
		int EnumIndex = ev_EnumCreateType (buff, (total_col_num_tokens + additional_user_resource_tokens), SystemDefined);
		for (int col_token_index = 0; col_token_index < total_col_num_tokens; col_token_index++) {
		    ev_EnumAddElement (EnumIndex, col_token_details[col_token_index].token_string, col_token_details[col_token_index].token_value);
		} // for (int col_token_index = 0; ...)
	    } // if ((total_col_num_tokens > 0) && ...)
	} // if (col_token_data != NULL)
    } // for (int column_index = (int)EV_PM_FIRST; ...)
}

/* ***************************************************************************** */

int EVM_PinModes::
GetNumTokens (evPM_pin_modes_col col)
{
    int return_value = 0;
    int column_index = (int) col;
    if ((column_index >= (int) EV_PM_FIRST) && (column_index < (int) EV_PM_LAST)) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
            ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
            if (col_token_details != NULL) {
                int total_col_num_tokens = col_token_data -> total_num_tokens;
                for (int col_token_index = 0; col_token_index < total_col_num_tokens; col_token_index++) {
                    return_value++;
                }
            }
        }
    }
    return (return_value);
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPrefixTokenString (evPM_pin_modes_col col)
{
    const char *return_value = NULL;
    int column_index = (int) col;
    if ((column_index >= (int) EV_PM_FIRST) && (column_index < (int) EV_PM_LAST)) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
            return_value = col_token_data -> token_prefix;
	}
    }
    return (return_value);
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetTokenString (evPM_pin_modes_col col, int token_index)
{
    const char *return_value = NULL;
    int column_index = (int) col;
    if ((column_index >= (int) EV_PM_FIRST) && (column_index < (int) EV_PM_LAST)) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
            ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
            if (col_token_details != NULL) {
                int total_col_num_tokens = col_token_data -> total_num_tokens;
                if ((token_index >= 0) && (token_index < total_col_num_tokens)) {
                    return_value = col_token_details[token_index].token_string;
                }
            }
        }
    }
    return (return_value);
}

const char *EVM_PinModes::
GetIOTypeStringToDisplay (int token_index)
{
    const char *return_value = NULL;
    ev_pm_col_token_data *col_token_data = &IOTypeTokenToDispData;
    ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
    int total_col_num_tokens = col_token_data -> total_num_tokens;
    if ((token_index >= 0) && (token_index < total_col_num_tokens)) {
        return_value = col_token_details[token_index].token_string;
    }
    return (return_value);
}


/* ***************************************************************************** */

const char *EVM_PinModes::
ConvertValueToToken (evPM_pin_modes_col col, int token_value)
{
    const char *return_value = NULL;
    int column_index = (int) col;
    if ((column_index >= (int) EV_PM_FIRST) && (column_index < (int) EV_PM_LAST)) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
            ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
            if (col_token_details != NULL) {
                int col_num_tokens = col_token_data -> total_num_tokens;
                for (int col_token_index = 0; col_token_index < col_num_tokens; col_token_index++) {
                    if (token_value == col_token_details[col_token_index].token_value) {
                        return_value = col_token_details[col_token_index].token_string;
                        break;
                    }
                }
            }
        }
    }
    return (return_value);
}


/* ***************************************************************************** */
//
// Verify that every cell in the pin modes contains a value appropriate to that cell
bool EVM_PinModes::
ValidatePinModesValues() const
{
    static evPM_pin_modes_col validate_cols[] = {
        EV_PM_DRIVE,	  EV_PM_COMPARE,	  EV_PM_TERMINATION,	
        EV_PM_MUX,	      EV_PM_DIFF,	  
        EV_PM_CLK_PIN,	  EV_PM_CLK_SOURCE
    };
    int num_validate_cols = sizeof (validate_cols) / sizeof (int);
    bool rval = true;
    int num_pm_rows = NumRows ();
    for (int row_index = 0; row_index < num_pm_rows; row_index++) {
        const EVM_PinModesRow *row = GetRow (row_index, -1);
        if (row)
            for (int col = 0; col < num_validate_cols; col++)
                rval &= row->HasValidValue (validate_cols[col]);

        int num_pmr_subrows = NumSubRows (row_index);
        for (int sub_row_index = 0; sub_row_index < num_pmr_subrows; sub_row_index++) {
            const EVM_PinModesRow *sub_row = GetRow (row_index, sub_row_index);
            if (sub_row)
                for (int col = 0; col < num_validate_cols; col++)
                    rval &= sub_row->HasValidValue (validate_cols[col]);
        }
    }
    return rval;
}
/* ***************************************************************************** */

bool EVM_PinModes::
IsValidValue (evPM_pin_modes_col col, int token_value)
{
    bool valid_value = false;
    int column_index = (int) col;
    if ((column_index >= (int) EV_PM_FIRST) && (column_index < (int) EV_PM_LAST)) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
            ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
            if (col_token_details != NULL) {
                int col_num_tokens = col_token_data -> total_num_tokens;
                for (int col_token_index = 0; col_token_index < col_num_tokens; col_token_index++) {
                    if (token_value == col_token_details[col_token_index].token_value) {
                        valid_value = true;
                    } // if (token_value == col_token_details[col_token_index].token_value)
                } // for (int col_token_index = 0; ...)
            } // if (col_token_details != NULL)
        } // if (col_token_data != NULL)
    } // if ((column_index >= (int) EV_PM_FIRST) && ...)
    return (valid_value);
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetValidSettings (evPM_pin_modes_col col)
{
    char buffer[8096] = "";
    bool add_comma = false;
    int column_index = (int) col;
    if ((column_index >= (int) EV_PM_FIRST) && (column_index < (int) EV_PM_LAST)) {
        ev_pm_col_token_data *col_token_data = pm_token_details_array[column_index];
        if (col_token_data != NULL) {
            ev_pm_col_token_details *col_token_details = col_token_data -> token_details;
            if (col_token_details != NULL) {
                int col_num_tokens = col_token_data -> total_num_tokens;
                for (int col_token_index = 0; col_token_index < col_num_tokens; col_token_index++) {
                    if (add_comma == true) {
                        strcat (buffer, ", ");
                    } // if (add_comma == true)
                    strcat (buffer, col_token_details[col_token_index].token_string);
                    add_comma = true;
                } // for (int col_token_index = 0; ...)
            } // if (col_token_details != NULL)
        } // if (col_token_data != NULL)
    } // if ((column_index >= (int) EV_PM_FIRST) && ...)
    if (add_comma == false) {
	strcat (buffer, "Unknown");
    } // if (add_comma == false)
    return EV_Buffer::Submit (buffer);
} // EVM_PinModes::GetValidSettings ()

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMColumnName (evPM_pin_modes_col column)
{
    switch (column) {
        case EV_PM_HASH_NAME:          return ("#");
        case EV_PM_BUSPIN:             return ("Pins");
        case EV_PM_MUX:                return ("Mux");
        case EV_PM_DIFF:               return ("Diff");
        case EV_PM_DRIVE:              return ("Drive");
        case EV_PM_COMPARE:            return ("Compare");
        case EV_PM_TERMINATION:        return ("Term");
        case EV_PM_CLK_SOURCE:         return ("Clock");
        case EV_PM_SS_CLK_PIN:         return ("SrcSyncClockPin");
        case EV_PM_INSTR_MODE:         return ("Instr");
        default:                       return ("Invalid");
    }
    return ("");
}


/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMMuxToName (evPM_pin_mux_t pd, boolean prefix)
{
    char buff[128];
    const char *Label = EVM_PinModes::ConvertValueToToken (EV_PM_MUX, (int) pd);
    if (Label != NULL) {
	if (prefix == TRUE) {
	    sprintf (buff, "%s:%s", EV_NS(EVs_MUX_NAME), EV_NS(Label));
	}
	else {
	    sprintf (buff, "%s", EV_NS(Label));
	}
    }
    else {
	sprintf (buff, "%s", EV_NS(EXPR_BAD_VALUE_STRING));
    }
    return (EV_Buffer::Submit (buff));
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMDiffToName (evPM_pin_diff_t pd, boolean prefix)
{
    char buff[128];
    const char *Label = EVM_PinModes::ConvertValueToToken (EV_PM_DIFF, (int) pd);
    if (Label != NULL) {
	if (prefix == TRUE) {
	    sprintf (buff, "%s:%s", EV_NS(EVs_DIFF_NAME), EV_NS(Label));
	}
	else {
	    sprintf (buff, "%s", EV_NS(Label));
	}
    }
    else {
	sprintf (buff, "%s", EV_NS(EXPR_BAD_VALUE_STRING));
    }
    return (EV_Buffer::Submit (buff));
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMDriveToName (evPM_pin_drive_t pd, boolean prefix)
{
    char buff[128];
    const char *Label = EVM_PinModes::ConvertValueToToken (EV_PM_DRIVE, (int) pd);
    if (Label != NULL) {
	if (prefix == TRUE) {
	    sprintf (buff, "%s:%s", EV_NS(EVs_DRIVE_NAME), EV_NS(Label));
	}
	else {
	    sprintf (buff, "%s", EV_NS(Label));
	}
    }
    else {
	sprintf (buff, "%s", EV_NS(EXPR_BAD_VALUE_STRING));
    }
    return (EV_Buffer::Submit (buff));
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMCompareToName (evPM_pin_compare_t pd, boolean prefix)
{
    char buff[128];
    const char *Label = EVM_PinModes::ConvertValueToToken (EV_PM_COMPARE, (int) pd);
    if (Label != NULL) {
	if (prefix == TRUE) {
	    sprintf (buff, "%s:%s", EV_NS(EVs_COMPARE_NAME), EV_NS(Label));
	}
	else {
	    sprintf (buff, "%s", EV_NS(Label));
	}
    }
    else {
	sprintf (buff, "%s", EV_NS(EXPR_BAD_VALUE_STRING));
    }
    return (EV_Buffer::Submit (buff));
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMTerminationToName (evPM_pin_termination_t pd, boolean prefix)
{
    char buff[128];
    const char *Label = EVM_PinModes::ConvertValueToToken (EV_PM_TERMINATION, (int) pd);
    if (Label != NULL) {
	if (prefix == TRUE) {
	    sprintf (buff, "%s:%s", EV_NS(EVs_TERMINATION_NAME), EV_NS(Label));
	}
	else {
	    sprintf (buff, "%s", EV_NS(Label));
	}
    }
    else {
	sprintf (buff, "%s", EV_NS(EXPR_BAD_VALUE_STRING));
    }
    return (EV_Buffer::Submit (buff));
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetPMClockToName (evPM_pin_clock_source pd, boolean prefix)
{
    char buff[128];
    const char *Label = EVM_PinModes::ConvertValueToToken (EV_PM_CLK_SOURCE, (int) pd);
    if (Label != NULL) {
	if (prefix == TRUE) {
	    sprintf (buff, "%s:%s", EV_NS(EVs_CLOCK_NAME), EV_NS(Label));
	}
	else {
	    sprintf (buff, "%s", EV_NS(Label));
	}
    }
    else {
	sprintf (buff, "%s", EV_NS(EXPR_BAD_VALUE_STRING));
    }
    return (EV_Buffer::Submit (buff));
}

/* ***************************************************************************** */
/* Methods of Class : EVM_PinModesRowArray                                       */
/* ***************************************************************************** */

void EVM_PinModesRowArray::
Zap ()
{
    int num = LargestDefined () + 1;
    for (int ii = 0; ii < num; ii++) {
        EVM_PinModesRow *row = (*this)[ii].dref ();
        if (row != NULL) {
            row -> Destruct ();
            EVM_PinModesRowBaseArray::Zap (ii);
        }
    }
}

/* ***************************************************************************** */
/* Methods of Class : EVM_PinModesRow                                            */
/* ***************************************************************************** */

EVM_PinModesRow::
EVM_PinModesRow (const EVM_PinModes *parent, int row_index, int parent_row_index) : 
    BaseSharedObject (),
    Parent (*parent),
    ObjStatus (EVPMRow_Virgin),
    RowIndex (row_index),
    pins (),
    mux (),
    diff (),
    drive (),
    compare (),
    termination (),
    timing_mode (),
    clock_source (),
    source_sync_clk_pin (),
    SubRows (BASE_SHARED_SHMINFO),
    ParentRowIndex (parent_row_index),
    instrModes(BASE_SHARED_SHMINFO)
{
    PMRId = EV_CURTP->RegisterPinModesRowObject (this); // Add to global pin modes row array
    for (int column = 0; column < EV_PM_LAST; column++) {
	cellStatus[column] = EV_PS_CELL_VIRGIN;
    } // for (int column = 0; ...)
    // do not generate expressions for sub-rows
    if (parent_row_index == -1)
     GenAllLocalExprs ();
}

/* ***************************************************************************** */

EVM_PinModesRow::
EVM_PinModesRow (const EVM_PinModesRow &other, const EVM_PinModes *parent) :
    BaseSharedObject (),
    Parent(*parent),
    ObjStatus (other.ObjStatus),
    RowIndex (other.RowIndex),
    pins (),
    mux (),
    diff (),
    drive (),
    compare (),
    termination (),
    source_sync_clk_pin (),
    timing_mode (),
    clock_source (),
    SubRows (BASE_SHARED_SHMINFO),
    ParentRowIndex (other.ParentRowIndex),
    instrModes(BASE_SHARED_SHMINFO)
{
    PMRId = EV_CURTP->RegisterPinModesRowObject (this); // Add to global pin modes row array
    // Generate all the named expressions with default values.
    if (ParentRowIndex == -1)
        GenAllLocalExprs ();

    // copy row info
    CopyRow(other);
}

/* ***************************************************************************** */

EVM_PinModesRow::
~EVM_PinModesRow ()
{
    EV_CURTP->UnRegisterPinModesRowObject(this); // Remove from global pin modes row array

    ObjStatus = EVPMRow_Virgin;
    RowIndex = -1;
    Expr *pins_ee = pins.dref ();
    if (pins_ee != NULL) {
	delete pins_ee;
	pins.Zap ();
    }
    Expr *mux_ee = mux.dref ();
    if (mux_ee != NULL) {
	delete mux_ee;
	mux.Zap ();
    }
    Expr *diff_ee = diff.dref ();
    if (diff_ee != NULL) {
	delete diff_ee;
	diff.Zap ();
    }
    Expr *drive_ee = drive.dref ();
    if (drive_ee != NULL) {
	delete drive_ee;
	drive.Zap ();
    }
    Expr *compare_ee = compare.dref ();
    if (compare_ee != NULL) {
	delete compare_ee;
	compare.Zap ();
    }
    Expr *termination_ee = termination.dref ();
    if (termination_ee != NULL) {
	delete termination_ee;
	termination.Zap ();
    }
    Expr *source_sync_clk_pin_ee = source_sync_clk_pin.dref ();
    if (source_sync_clk_pin_ee != NULL) {
	delete source_sync_clk_pin_ee;
	source_sync_clk_pin.Zap ();
    }
    Expr *timing_mode_ee = timing_mode.dref ();
    if (timing_mode_ee != NULL) {
	delete timing_mode_ee;
	timing_mode.Zap ();
    }
    Expr *clock_source_ee = clock_source.dref ();
    if (clock_source_ee != NULL) {
	delete clock_source_ee;
	clock_source.Zap ();
    }
    Expr *ss_clk_pin_ee = source_sync_clk_pin.dref ();
    if (ss_clk_pin_ee != NULL) {
	delete ss_clk_pin_ee;
	source_sync_clk_pin.Zap ();
    }

    ClearInstrModes();

    // Note: Zap of the SubRows class (EVM_PinModesRowArray), does call
    //       delete on its individual rows, before zaping the pointer/array.
    SubRows.Zap ();
    ParentRowIndex = -1;    // No need to delete the parent object, only Zap the pointer (should be done last in the destructor)
    Parent.Zap ();
}

/* ***************************************************************************** */

EVM_PinModesRow& EVM_PinModesRow::
operator= (const EVM_PinModesRow &other)
{
    ParentRowIndex = other.ParentRowIndex;
    // Note: Parent should not be copied. It should be set as part of the constructor
    // SetParent (*(other.GetParent ()));
    ObjStatus = other.ObjStatus;
    RowIndex = other.RowIndex;

    // copy row info
    CopyRow(other);

    return (*this);
}

/* ***************************************************************************** */
void EVM_PinModesRow::CopyRow(const EVM_PinModesRow &other)
{
    // Copy all the base + derived class member variables which are present in other object
    CopyColumns(other);

    // Now copy the defined SubRows from the other object
    int numSubRows = NumSubRows();
    if (numSubRows > 0 && numSubRows == other.NumSubRows())
        for (int subRowIndex = 0; subRowIndex < numSubRows; ++subRowIndex) {
            const EVM_PinModesRow *otherSubRow = other.GetSubRow(subRowIndex);
            EVM_PinModesRow       *subRow      = GetSubRow(subRowIndex);
            if (otherSubRow && subRow)
                subRow->CopyColumns(*otherSubRow);
        }
}

/* ***************************************************************************** */
void EVM_PinModesRow::CopyColumns(const EVM_PinModesRow &other)
{
    for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; ++column) {
        switch (column) {
            case EV_PM_INSTR_MODE:
                CopyInstrModes(other);
                break;

            default: { // columns with expr
                evPM_pin_modes_col pmCol = static_cast<evPM_pin_modes_col>(column);
                const Expr *expr = other.GetCellExpr(pmCol, FALSE, FALSE);
                SetCell(pmCol, (expr ? expr->GetString() : 0));
                break;
            }
        }
        cellStatus[column] = other.cellStatus[column];
    }
}

/* ***************************************************************************** */

void EVM_PinModesRow::
Destruct ()
{
    delete this;
}

/* ***************************************************************************** */

void EVM_PinModesRow::
PopulateRowFromCache( EV_Pgid pinId, evPM_pin_modes_col columnIndex )
{
    // see if this row exists in the deleted row cache, if so, copy fields from the cache and
    EVM_PinModes *pinModes = (EVM_PinModes *) GetParent ();
    if (pinModes == NULL)
        return;

    if (columnIndex == EV_PM_BUSPIN) 
        return; // pins column is already set
    
    if (GetCellStatus(columnIndex) & EV_PS_CELL_USER_DEFINED) 
        return; // don't overwrite user defined value

    int cacheIndex;
    if (pinId.IsPin())
    {
        cacheIndex = (int)pinId;
    }
    else
    {
        // if the pgid we were passed is a group, all the sub-rows must
        // have the same value, so just get the first pin and use it to
        // index the cache
        EV_Pgid subPin = pinId.GetPin(0);
        if (subPin.Valid() && subPin.IsPin())
            cacheIndex = (int)subPin;
        else
            return;
    }

    if (cacheIndex != -1) // we found it
    {
        EV_String cellContents = pinModes->GetCacheEntry (cacheIndex, columnIndex);
        if (cellContents.hasString())
        {
            TR_DEBUG3(PSEQ_SUPPORT, BIT_0, 0, "restoring from cache [%d][%d]=%s\n", cacheIndex, columnIndex, (const char *)cellContents);
            SetCell(columnIndex, (const char *)cellContents);
        }
    }
}

/* ***************************************************************************** */

const EVM_PinModes *EVM_PinModesRow::
GetParent () const
{
    return ((const EVM_PinModes *)(Parent.dref ()));
}

/* ***************************************************************************** */

EVM_PinModes *EVM_PinModesRow::
GetParent ()
{
    return ((EVM_PinModes *)(Parent.dref ()));
}

/* ***************************************************************************** */

const EV_DigitalBase *EVM_PinModesRow::
GetParentDigitalBase () const
{
    EVM_PinModes *pinModes = (EVM_PinModes *) GetParent ();
    if (pinModes) {
        return ((EV_DigitalBase *)(pinModes -> GetParent ()));
    }
    return (NULL);
}

/* ***************************************************************************** */

int EVM_PinModesRow::
NumSubRows () const
{
    return (SubRows.LargestDefined () + 1);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
ContainsPinGroup () const
{
    const EV_Pgid pgid = GetPgid ();
    if ((pgid.Valid ()) && (pgid.IsGroup ()))
        return TRUE;
    return FALSE;
}

/* ***************************************************************************** */

EVM_PinModesRow *EVM_PinModesRow::
GetSubRow (int sub_row_index)
{
    EVM_PinModesRow *return_subrow_ptr = NULL;
    int num_sub_rows = SubRows.LargestDefined () + 1;
    if ((sub_row_index >= 0) && (sub_row_index < num_sub_rows)) {
        return_subrow_ptr = SubRows[sub_row_index].dref ();
    }
    return (return_subrow_ptr);
}

/* ***************************************************************************** */

const EVM_PinModesRow *EVM_PinModesRow::
GetSubRow (int sub_row_index) const
{
    const EVM_PinModesRow *return_subrow_ptr = NULL;
    int num_sub_rows = SubRows.LargestDefined () + 1;
    if ((sub_row_index >= 0) && (sub_row_index < num_sub_rows)) {
        return_subrow_ptr = SubRows[sub_row_index].dref ();
    }
    return (return_subrow_ptr);
}

/* ***************************************************************************** */

void EVM_PinModesRow::
ChangeNotify (evPM_pin_modes_col column)
{
    // Notify parent PinModes object of change
    EVM_PinModes *parent_PM = GetParent ();
    if (parent_PM != NULL)
    {
        parent_PM -> ChangeNotify (column);
    }
    // if buspin column, check all rows for potential pin conflicts
    if ((column == EV_PM_BUSPIN && parent_PM != NULL) || column == EV_PM_LAST)
        parent_PM -> UpdateAllCellStatus (column);
    else
        UpdateCellStatus (column);
}

/* ***************************************************************************** */

void EVM_PinModesRow::
SetRowIndex (int row)
{
    if (RowIndex != row) {
	// Update the member and call the derived class method to update their expressions names
	RowIndex = row;
        // Note: RowIndex = row; is already set by the parent non-virtual method SetRowIndex ()
        const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
        if (digital_base_ptr != NULL) {
            for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++)
                RenameExpr((evPM_pin_modes_col)column, *digital_base_ptr);
        } // if (digital_base_ptr != NULL)
        // Update the Parent RowIndex of the SubRows
        int num_sub_rows = SubRows.LargestDefined () + 1;
        for (int sub_row_index = 0; sub_row_index < num_sub_rows; sub_row_index++) {
            EVM_PinModesRow *sub_row_ptr = SubRows[sub_row_index].dref ();
            if (sub_row_ptr != NULL) {
                sub_row_ptr -> SetParentRowIndex (GetRowIndex ());
            } // if (sub_row_ptr != NULL)
        } // for (int sub_row_index = 0; ...)
    }
}



/* ***************************************************************************** */

int EVM_PinModesRow::
GetRowIndex () const
{
    return RowIndex;
}

/* ***************************************************************************** */

EVM_PinModesRow * EVM_PinModesRow::
GetParentRow () 
{
   int parent_row_idx = GetParentRowIndex();
   EVM_PinModes *parent = GetParent();
   if (parent_row_idx != -1 && parent != NULL)
   {
      return parent->GetRow(parent_row_idx);
   }
   return NULL;
}

/* ***************************************************************************** */

const EVM_PinModesRow * EVM_PinModesRow::
GetParentRow () const
{
   int parent_row_idx = GetParentRowIndex();
   const EVM_PinModes *parent = GetParent();
   if (parent_row_idx != -1 && parent != NULL)
   {
      return parent->GetRow(parent_row_idx);
   }
   return NULL;
}

/* ***************************************************************************** */

int EVM_PinModesRow::
GetParentRowIndex () const
{
    return (ParentRowIndex);
}


/* ***************************************************************************** */

void EVM_PinModesRow::
DebugDump (FILE *fout, unsigned int indent) const
{
   const char *str_hash_name = GetCellChar (EV_PM_HASH_NAME);
   const char *str_bus_pin = GetCellChar (EV_PM_BUSPIN);
   fprintf (fout, "Status = 0x%08X, RowIndex = %d (%s), Pins = %s, PMRId = %d\n",
   (int) GetStatus(), GetRowIndex(),
   EV_NS((str_hash_name != NULL ) ? str_hash_name : "#"),
   EV_NS((str_bus_pin != NULL ) ? str_bus_pin : "NullPins"), PMRId);

   for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++)
   {
      evPM_pin_modes_col type = (evPM_pin_modes_col)column;
      switch (type)
      {
      case EV_PM_INSTR_MODE: {
         int num = GetNumInstrModeLocalExprs();
         for (int idx = 0; idx < num; ++idx) {
            const Expr *expr = GetInstrModeLocalExpr(idx);
            if (expr)
               fprintf(fout, "%s %12s[%d] = %s %s cell status=%x\n", EV_NS(Indent(indent)), 
                     EV_NS(EVM_PinModes::GetPMColumnName(type)), idx,
                     EV_NS(expr->Id()), EV_NS(expr->GetName()), GetCellStatus(type));
         }
         break;
      }
      default:
         {
            const Expr *ee = GetCellExpr (type, FALSE, FALSE);
            if (ee != NULL)
            {
               fprintf (fout, "%s %15s = %s %s cell status=%x\n", EV_NS(Indent (indent)), 
                        EV_NS(EVM_PinModes::GetPMColumnName (type)), EV_NS(ee->Id()), EV_NS(ee->GetName()), 
                        GetCellStatus((evPM_pin_modes_col)column));
            }
         }
      }
   }
   // Call the derived class DebugDump to print its data members
   DerivedDebugDump (fout, indent);
}

/* ***************************************************************************** */

void EVM_PinModesRow::
DerivedDebugDump (FILE *fout, unsigned int indent) const
{
    int num_sub_rows = SubRows.LargestDefined () + 1;
    fprintf (fout, "%sParentRowIndex = %d, ContainsPinGroup = %s, NumSubRows = %d\n", EV_NS(Indent (indent + 1)), 
             GetParentRowIndex (), ContainsPinGroup() == TRUE ? "TRUE" : "FALSE", num_sub_rows);
    if (num_sub_rows > 0) {
        for (int sub_row_index = 0; sub_row_index < num_sub_rows; sub_row_index++) {
            EVM_PinModesRow *sub_row_ptr = SubRows[sub_row_index].dref ();
            if (sub_row_ptr != NULL) {
                fprintf (fout, "%sSubRows[%2d] : ", EV_NS(Indent (indent + 1)), sub_row_index);
                sub_row_ptr -> DebugDump (fout, indent + 2);
            } // if (sub_row_ptr != NULL)
        } // for (int sub_row_index = 0; ...)
    } // if (num_sub_rows > 0)
}


/* ***************************************************************************** */

evPM_pm_row_status_t EVM_PinModesRow::
GetStatus () const
{
    return (ObjStatus);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetCell (evPM_pin_modes_col column, const char *str)
{
    boolean return_value = FALSE;
    switch (column) {
	case EV_PM_BUSPIN:             return_value = SetPins (str); break;
	case EV_PM_MUX:                return_value = SetMux (str); break;
	case EV_PM_DIFF:               return_value = SetDiff (str); break;
	case EV_PM_DRIVE:              return_value = SetDrive (str); break;
	case EV_PM_COMPARE:            return_value = SetCompare (str); break;
	case EV_PM_TERMINATION:        return_value = SetTermination (str); break;
	case EV_PM_CLK_SOURCE:         return_value = SetClockSource (str); break;
        case EV_PM_SS_CLK_PIN:         return_value = SetSourceSyncClkPin (str); break;
        case EV_PM_INSTR_MODE:         SetInstrModes(str ? str : ""); return true;
	default: break;
    }
    return (return_value);
}

/* ***************************************************************************** */

const char *EVM_PinModesRow::
GetCellChar (evPM_pin_modes_col column) const
{
    const char *return_value = NULL;
    if (column == EV_PM_HASH_NAME) {
	return_value = GetPinModeRowHashName ();
    }
    else {
       switch (column)
       {
          case EV_PM_INSTR_MODE:
            return GetInstrModesExprStr();

	  default:
	  {
	     const Expr *ee = GetCellExpr (column);
             if (ee != NULL) {
                 return_value = ee -> GetString ();
             }
          }
       }
    }
    return (return_value);
}

/* ***************************************************************************** */

const char *EVM_PinModesRow::
GetCellCharWithoutPrefix (evPM_pin_modes_col column) const
{
    const char *return_value = NULL;
    if (column == EV_PM_HASH_NAME) {
	return_value = GetPinModeRowHashName ();
    }
    else {
        switch (column)
        {
        case EV_PM_INSTR_MODE: 
            return GetInstrModes();

        default:
            {
                const Expr *ee = GetCellExpr (column);
                if (ee != NULL)
                {
                    // if the string value is the empty string, then the cell is
                    // jammed to nothing (e.g. a new row). Return the empty string.
                    // if there is a value in the cell, get the un-prefixed version
 //                   return_value = ee -> GetString ();
 //                   if (return_value && strcmp (return_value, ""))
                    if (ee -> GetString() != NULL)
                    {
                        int col_value = ee -> GetIntValue ();
                        return_value = EVM_PinModes::ConvertValueToToken (column, col_value);
                    }
                    else
                    {
                        return_value = "";
                    }
                }
            }
        }
    }
    return(return_value);
}

/* ***************************************************************************** */

const Expr* EVM_PinModesRow::
GetCellExpr (evPM_pin_modes_col column, boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = NULL;
    switch (column) {
        case EV_PM_BUSPIN:             ee = GetPinExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_MUX:                ee = GetMuxExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_DIFF:               ee = GetDiffExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_DRIVE:              ee = GetDriveExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_COMPARE:            ee = GetCompareExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_TERMINATION:        ee = GetTerminationExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_CLK_SOURCE:         ee = GetClockSourceExpr (CreateIfNotFound, defaultIfNotFound); break;
        case EV_PM_SS_CLK_PIN:         ee = GetSourceSyncClkPinExpr (CreateIfNotFound, defaultIfNotFound); break;
	default: break;
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr* EVM_PinModesRow::
GetCellExprDefault (evPM_pin_modes_col column) const
{
    const Expr *ee = NULL;
    // if this cell is in a sub-row, return the expression in the parent row.
    const EVM_PinModesRow *parentRow = GetParentRow();
    if (parentRow != NULL)
       ee = parentRow->GetCellExpr(column, FALSE, FALSE);
    return (ee);
}


/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetPins (EV_Pgid &pgid)
{
    boolean return_value = FALSE;
    if (pgid.Valid ()) {
	const char *pgid_string = EV_Pgid::PgidToName (pgid);
	return_value = SetPins (pgid_string);
    }
    return (return_value);
}

/* ***************************************************************************** */
evPS_CellStatus EVM_PinModesRow::
GetCellStatus (evPM_pin_modes_col  column) const
{
    return cellStatus[column];
}

/* ***************************************************************************** */

void EVM_PinModesRow::
UpdateCellStatus (evPM_pin_modes_col  column) 
{
    if (column < EV_PM_FIRST || column >= EV_PM_LAST)
        return;

    bool non_homogeneous = false;
    bool error = false;
    bool userdef = false;
    bool non_editable = false;

    // If this is not a sub-row, check for duplicate pin definitions
    if (column == EV_PM_BUSPIN && GetParentRowIndex() == -1)
    {
        const Expr *ee = GetCellExpr (EV_PM_BUSPIN, false, false);
        if (ee)
        {
            EV_Pgid checkPgid = ee->GetPgid();
            for (int ii = 0; ii < GetParent()->NumRows(); ii++)
            {
                const EVM_PinModesRow *PMRow = GetParent()->GetRow (ii);
                if (PMRow != NULL) {
                    EV_Pgid PMRowPgid = PMRow -> GetPgid ();
                    if (ii != GetRowIndex())
                    {
                        if (checkPgid.HasIntersection(PMRowPgid))
                            error = true;
                    }
                }
            }
        }
    }

    // if this row has sub rows, check for homogeneity 
    for (int ii = 0; ii < NumSubRows(); ii++)
    {
        const EVM_PinModesRow *subRow = (EVM_PinModesRow *)GetSubRow(ii);
        if (subRow)
            if ( subRow->GetCellStatus(column) & EV_PS_CELL_USER_DEFINED )
                non_homogeneous = true;
    }

   // check for expression
   switch (column)
   {
      case EV_PM_INSTR_MODE:
          userdef = HasUserDefinedInstrMode();
          break;

      default:
      {
         const Expr *ee = GetCellExpr(column, FALSE, FALSE);
         if (ee != NULL)
            if (ee -> IsStatusFlagSet (SYSTEM_DEFAULTED_VALUE) == FALSE)
                userdef = TRUE;
      }
   }
   // The pin column is not editable on subrows
   if (GetParentRowIndex() != -1 && column == EV_PM_BUSPIN)
       non_editable = true;

   cellStatus[column] = (evPS_CellStatus)
       (((non_homogeneous) ? EV_PS_CELL_NONHOMOGENEOUS : 0 ) |
       ((error) ? EV_PS_CELL_ERROR : 0 ) |
       ((userdef) ? EV_PS_CELL_USER_DEFINED : 0 ) |
       ((non_editable) ? EV_PS_CELL_NONEDITABLE : 0 ));

   EVM_PinModesRow *parentRow = GetParentRow();
   if (parentRow != NULL)
       parentRow->UpdateCellStatus(column);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetPins (const char *str, bool forced)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_BUSPIN, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        // Changeing Pins expression, we have to let SetExprChange know
        // that not to go through nested loop SetPins again
        int pmrIdSaved = ee->GetParentLookupId();  // Get PMRId
        ee->SetParentLookupId (EV_INVALID_PMRID);
        if ((str != NULL) && (*str != '\0')) {
            if ( forced == false ) {
                ee -> Change (str); 
            }
            for (int column = EV_PM_FIRST; column < EV_PM_LAST; column++)
            {
                if (column == EV_PM_BUSPIN) continue;
                EV_Pgid pinId = GetPgid();
                const EVM_PinModesRow *parentRow = GetParentRow();
                if (parentRow == NULL)
                {
                    // this is a parent row (or a single pin row), get cache values only
                    // if all subrows have matching cache values
                    if (GetParent()->CacheValuesAreHomogeneous(pinId, column))
                        PopulateRowFromCache(pinId, (evPM_pin_modes_col)column);
                }
                else
                {
                    // this is a sub row, get cache values only if the all Pgids from the 
                    // parent row do not match, otherwise they will be populated in the parent
                    EV_Pgid parentId = parentRow->GetPgid();
                    if (GetParent()->CacheValuesAreHomogeneous(pinId, column) && 
                        !GetParent()->CacheValuesAreHomogeneous(parentId, column))
                        PopulateRowFromCache(pinId, (evPM_pin_modes_col)column);
                }
            }
        } // if ((str != NULL) && ...)
        else {
            JamToDefaultValue (EV_PM_BUSPIN);
        }
        ee->SetParentLookupId (pmrIdSaved);        // we are done, set it back to it

        // When Pin and/or PinGroup is set, update its SubPinModeRows accordingly
        EV_Pgid pgid = ee -> GetPgid ();
        if (pgid.Valid () && pgid.IsGroup ())
        {
            UpdateAllJammedDefaultValue ();   // take care default setting first
            int row_index = 0, sub_row_index = 0;
            int num_pins = pgid.NumPins ();
            for (int pin_index = 0; pin_index < num_pins; pin_index++)
            {
                EV_Pgid pin_pgid = pgid.GetPgid (pin_index);
                if (pin_pgid.Valid () && pin_pgid.IsPin ())
                {
                    // is pin_pgid somewhere in the array?
                    int found = false;
                    int num_rows = SubRows.LargestDefined () + 1;
                    for (int ii = pin_index; ii < num_rows; ii++)
                    {
                        EVM_PinModesRow *sub_row_ptr = SubRows[ii].dref ();
                        if (sub_row_ptr)
                            if (sub_row_ptr->GetPgid() == pin_pgid)
                            {   // swap it
                                found = true;
                                if (ii != pin_index)
                                {
                                    EVM_PinModesRow *swap_ptr = SubRows[pin_index].dref ();
                                    if (swap_ptr != NULL)
                                    {
                                        SubRows[pin_index] = *sub_row_ptr;
                                        SubRows[ii] = *swap_ptr;
                                        break;
                                    }
                                }
                            }
                    }
                    if (!found)
                    {
                        // else insert a new entry here
                        EVM_PinModesRow *sub_row_ptr = new (BASE_SHARED_SHMINFO) EVM_PinModesRow (GetParent (), pin_index, GetRowIndex ());
                        SubRows.Skootch (pin_index);
                            // Save the newly created PinModeRow in SubRow array
                        SubRows[pin_index] = *sub_row_ptr;
                        // Set the pin in the SubRow
                        sub_row_ptr -> SetPins (pin_pgid);
                    }
                } // if (pin_pgid.Valid () && pin_pgid.IsPin ())
            } // for (int pin_index = 0; ...)
            // Remove any extra SubRow entries which are not part of current PinGroup
            int num_sub_rows = SubRows.LargestDefined () + 1;
            sub_row_index = num_pins;
            if (num_sub_rows > sub_row_index)
            {
                for (; sub_row_index < num_sub_rows; sub_row_index++)
                {
                    EVM_PinModesRow *sub_row_ptr = SubRows[sub_row_index].dref ();
                    if (sub_row_ptr != NULL)
                    {
                        delete sub_row_ptr;
                        SubRows[sub_row_index].SetNull ();
                    } // if (sub_row_ptr != NULL)
                } // for (; sub_row_index < num_sub_rows; ...)
            } // if (num_sub_rows > sub_row_index)
            // since we moved rows around, their row index members are now incorrect. Update them
            for (int sub_row_index_2 = 0; sub_row_index_2 <= SubRows.LargestDefined (); sub_row_index_2++)
            {
                EVM_PinModesRow *sub_row_ptr = SubRows[sub_row_index_2].dref ();
                if (sub_row_ptr != NULL)
                    sub_row_ptr->SetRowIndex(sub_row_index_2);
            }

        } // if (pgid.Valid () && pgid.IsGroup ())
        else {
            // Remove/delete any SubRow entries (if present)
            UpdateAllJammedDefaultValue ();
            SubRows.Zap ();
        }
        // Based on the pins setting, update the Default values of other columns
        // Obsoleted UpdateAllJammedDefaultValue ();
        if (GetParentRowIndex() == -1)
            ChangeNotify (EV_PM_BUSPIN); // only parent rows need to notify
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetMux (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_MUX, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_MUX, ExprPtr::SHMNULL());
            }
            else
                JamToDefaultValue (EV_PM_MUX);
        }
        ChangeNotify (EV_PM_MUX);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetDiff (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_DIFF, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_DIFF, ExprPtr::SHMNULL());
            }
            else
                JamToDefaultValue (EV_PM_DIFF);
        }
        ChangeNotify (EV_PM_DIFF);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetDrive (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_DRIVE, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_DRIVE, ExprPtr::SHMNULL());
            }
            else
                JamToDefaultValue (EV_PM_DRIVE);
        }
        ChangeNotify (EV_PM_DRIVE);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetCompare (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_COMPARE, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_COMPARE, ExprPtr::SHMNULL());
            }
            else
                JamToDefaultValue (EV_PM_COMPARE);
        }
        ChangeNotify (EV_PM_COMPARE);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetTermination (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_TERMINATION, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_TERMINATION, ExprPtr::SHMNULL());
            }
            else
                JamToDefaultValue (EV_PM_TERMINATION);
        }
        ChangeNotify (EV_PM_TERMINATION);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetClockSource (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_CLK_SOURCE, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_CLK_SOURCE, ExprPtr::SHMNULL());
            }
            else
                JamToDefaultValue (EV_PM_CLK_SOURCE);
        }
        ChangeNotify (EV_PM_CLK_SOURCE);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetSourceSyncClkPin (const char *str)
{
    boolean return_value = FALSE;
    Expr *ee = (Expr *) GetCellExpr (EV_PM_SS_CLK_PIN, (str != NULL) ? TRUE : FALSE, FALSE);
    if (ee != NULL) {
        if ((str != NULL) && (*str != '\0')) {
            ee -> Change (str); 
        } // if ((str != NULL) && ...)
        else {
            if (GetParentRowIndex() != -1)
            {   // Delete the expression as not needed any more
                delete ee;
                SetCellExpr (EV_PM_SS_CLK_PIN, ExprPtr::SHMNULL());
            }
            else {
                ee -> Change (str); 
                JamToDefaultValue (EV_PM_SS_CLK_PIN);
            }
        }
        ChangeNotify (EV_PM_SS_CLK_PIN);
        return_value = TRUE;
    } // if (ee != NULL)
    return (return_value);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetPinExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = pins.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
	EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
	ee = non_const_this -> GenLocalColumnExprs (EV_PM_BUSPIN);
    } else if ((ee == NULL) && defaultIfNotFound) {
        ee = GetCellExprDefault (EV_PM_BUSPIN);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetMuxExpr(boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = mux.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
	EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
	ee = non_const_this -> GenLocalColumnExprs (EV_PM_MUX);
    } else if ((ee == NULL) && defaultIfNotFound) {
       ee = GetCellExprDefault (EV_PM_MUX);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetDiffExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = diff.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
	EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
	ee = non_const_this -> GenLocalColumnExprs (EV_PM_DIFF);
    } else if ((ee == NULL) && defaultIfNotFound) {
       ee = GetCellExprDefault (EV_PM_DIFF);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetDriveExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = drive.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
	EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
	ee = non_const_this -> GenLocalColumnExprs (EV_PM_DRIVE);
    } else if ((ee == NULL) && defaultIfNotFound) {
       ee = GetCellExprDefault (EV_PM_DRIVE);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetCompareExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = compare.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
	EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
	ee = non_const_this -> GenLocalColumnExprs (EV_PM_COMPARE);
    } else if ((ee == NULL) && defaultIfNotFound) {
       ee = GetCellExprDefault (EV_PM_COMPARE);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetTerminationExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = termination.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
	EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
	ee = non_const_this -> GenLocalColumnExprs (EV_PM_TERMINATION);
    } else if ((ee == NULL) && defaultIfNotFound) {
       ee = GetCellExprDefault (EV_PM_TERMINATION);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetClockSourceExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = clock_source.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
        EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
        ee = non_const_this -> GenLocalColumnExprs (EV_PM_CLK_SOURCE);
    } else if ((ee == NULL) && defaultIfNotFound) {
        ee = GetCellExprDefault (EV_PM_CLK_SOURCE);
    }
    return (ee);
}

/* ***************************************************************************** */

const Expr *EVM_PinModesRow::
GetSourceSyncClkPinExpr (boolean CreateIfNotFound, boolean defaultIfNotFound) const
{
    const Expr *ee = source_sync_clk_pin.dref ();
    // If expression doesnot exist, create one (if asked for)
    if ((ee == NULL) && (CreateIfNotFound == TRUE)) {
        EVM_PinModesRow *non_const_this = (EVM_PinModesRow *)this;
        ee = non_const_this -> GenLocalColumnExprs (EV_PM_SS_CLK_PIN);
    } else if ((ee == NULL) && defaultIfNotFound) {
        ee = GetCellExprDefault (EV_PM_SS_CLK_PIN);
    }
    return (ee);
}

/* ***************************************************************************** */

EV_Pgid EVM_PinModesRow::
GetPgid () const
{
    const Expr *ee = GetPinExpr ();
    if (ee != NULL) {
        return EV_Pgid (ee -> GetPgid ());
    }
    return (EV_Pgid::NIL);
}

/* ***************************************************************************** */

evPM_pin_mux_t EVM_PinModesRow::
GetMux () const
{
    const Expr *ee = GetMuxExpr ();
    if (ee != NULL) {
        return ((evPM_pin_mux_t)(ee -> GetIntValue ()));
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = GetParentRow();
       if (parentRow)
          return (parentRow->GetMux());
    }
    return ((evPM_pin_mux_t)(-1));
}

/* ***************************************************************************** */

evPM_pin_diff_t EVM_PinModesRow::
GetDiff () const
{
    const Expr *ee = GetDiffExpr ();
    if (ee != NULL) {
        return ((evPM_pin_diff_t)(ee -> GetIntValue ()));
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = GetParentRow();
       if (parentRow)
          return (parentRow->GetDiff());
    }
    return ((evPM_pin_diff_t)(-1));
}

/* ***************************************************************************** */

evPM_pin_drive_t EVM_PinModesRow::
GetDrive () const
{
    const Expr *ee = GetDriveExpr ();
    if (ee != NULL) {
        return ((evPM_pin_drive_t)(ee -> GetIntValue ()));
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = (const EVM_PinModesRow *)GetParentRow();
       if (parentRow)
          return (parentRow->GetDrive());
    }
    return ((evPM_pin_drive_t)(-1));
}

/* ***************************************************************************** */

evPM_pin_compare_t EVM_PinModesRow::
GetCompare () const
{
    const Expr *ee = GetCompareExpr ();
    if (ee != NULL) {
        return ((evPM_pin_compare_t)(ee -> GetIntValue ()));
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = GetParentRow();
       if (parentRow)
          return (parentRow->GetCompare());
    }
    return ((evPM_pin_compare_t)(-1));
}

/* ***************************************************************************** */

evPM_pin_termination_t EVM_PinModesRow::
GetTermination () const
{
    const Expr *ee = GetTerminationExpr ();
    if (ee != NULL) {
        return ((evPM_pin_termination_t)(ee -> GetIntValue ()));
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = (const EVM_PinModesRow *)GetParentRow();
       if (parentRow)
          return (parentRow->GetTermination());
    }
    return ((evPM_pin_termination_t)(-1));
}

/* ***************************************************************************** */

evPM_pin_clock_source EVM_PinModesRow::
GetClockSource () const
{
    const Expr *ee = GetClockSourceExpr ();
    if (ee != NULL) {
        return ((evPM_pin_clock_source)(ee -> GetIntValue ()));
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = GetParentRow();
       if (parentRow)
          return (parentRow->GetClockSource());
    }
    return ((evPM_pin_clock_source)(-1));
}

/* ***************************************************************************** */

EV_Pgid EVM_PinModesRow::
GetSourceSyncClkPin () const
{
    const Expr *ee = GetSourceSyncClkPinExpr ();
    if (ee != NULL) {
        return EV_Pgid (ee -> GetPgid ());
    } // if (ee != NULL)
    else
    {
       const EVM_PinModesRow *parentRow = GetParentRow();
       if (parentRow)
          return (parentRow->GetSourceSyncClkPin());
    }
    return (EV_Pgid::NIL);
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetCellExpr (evPM_pin_modes_col column, const ExprPtr &exPtr)
{
    boolean return_value = FALSE;
    switch (column) {
        case EV_PM_BUSPIN:             return_value = SetPinExpr (exPtr); break;
        case EV_PM_MUX:                return_value = SetMuxExpr (exPtr); break;
        case EV_PM_DIFF:               return_value = SetDiffExpr (exPtr); break;
        case EV_PM_DRIVE:              return_value = SetDriveExpr (exPtr); break;
        case EV_PM_COMPARE:            return_value = SetCompareExpr (exPtr); break;
        case EV_PM_TERMINATION:        return_value = SetTerminationExpr (exPtr); break;
        case EV_PM_CLK_SOURCE:         return_value = SetClockSourceExpr (exPtr); break;
        case EV_PM_SS_CLK_PIN:         return_value = SetSourceSyncClkPinExpr (exPtr); break;
	default: break;
    }
    return (return_value);
}

/* ***************************************************************************** */

void EVM_PinModesRow::
JamToDefaultValue (evPM_pin_modes_col column, bool update)
{
    EV_Pgid pgid = GetPgid();
    bool pinDefined = pgid.Valid();
    bool isSubRow = (GetParentRowIndex() >= 0);

    if (column == EV_PM_INSTR_MODE) {
        JamInstrModeDefaultValues(!pinDefined, isSubRow);
        if (update)
            UpdateCellStatus(EV_PM_INSTR_MODE);
        return;
    }

    Expr *ee = (Expr *)GetCellExpr(column, FALSE, FALSE);
    if (ee != NULL)
    {
        //
        // we don't want any default values showing when the pin column is not set
        if (pinDefined == false && column != EV_PM_BUSPIN)
        {
            ee->Change("");
            ee->JamString("");
        }
        else
        {
            switch (column)
            {
            case EV_PM_BUSPIN:
                {
                    // Changeing Pins expression, we have to let SetExprChange know
                    // that not to go through nested loop SetPins again
                    int pmrIdSaved = ee->GetParentLookupId();  // Get PMRId
                    ee->SetParentLookupId(EV_INVALID_PMRID);
                    ee->Jam((int)EV_Pgid::NIL);
                    ee->SetParentLookupId(pmrIdSaved);    // we are done, set back to saved value
                                                          // Remove/delete any SubRow entries (if present)
                    SubRows.Zap();
                } // case EV_PM_BUSPIN:
                break;
            case EV_PM_MUX:
                {
                    ee->Change(EVM_PinModes::GetPMMuxToName(EVPM_MuxNone, true));
                    if (isSubRow == true)
                        ee->Jam(EVPM_MuxNone);
                } // case EV_PM_MUX:
                break;
            case EV_PM_DIFF:
                {
                    ee->Change(EVM_PinModes::GetPMDiffToName(EVPM_DiffNorm, true));
                    if (isSubRow == true)
                        ee->Jam(EVPM_DiffNorm);
                } // case EV_PM_DIFF:
                break;
            case EV_PM_DRIVE:
                {
                    ee->Change(EVM_PinModes::GetPMDriveToName(EVPM_DriveNorm, true));
                    if (isSubRow == true)
                        ee->Jam(EVPM_DriveNorm);
                } // case EV_PM_DRIVE:
                break;
            case EV_PM_COMPARE:
                {
                    ee->Change(EVM_PinModes::GetPMCompareToName(EVPM_CompareNorm, true));
                    if (isSubRow == true)
                        ee->Jam(EVPM_CompareNorm);
                } // case EV_PM_COMPARE:
                break;
            case EV_PM_TERMINATION:
                {
                    // Get the default for Termination from the PinType defined in AdapterBoard
                    ee->Change(EVM_PinModes::GetPMTerminationToName(EVPM_TerminationLoadOff, true));
                    if (isSubRow == true)
                        ee->Jam(EVPM_TerminationLoadOff);
                } // case EV_PM_TERMINATION:
                break;
            case EV_PM_CLK_SOURCE:
                {
                    ee->Change(EVM_PinModes::GetPMClockToName(EVPM_T0_Clock, true));
                    if (isSubRow == true)
                        ee->Jam(EVPM_T0_Clock);
                } // case EV_PM_CLK_SOURCE:
                break;
            case EV_PM_SS_CLK_PIN:
                {
                    ee->Jam((int)EV_Pgid::NIL);
		    ee->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
                } // case EV_PM_SS_CLK_PIN:
                break;
            default:
                break;
            } // switch (column)
        }
        if (isSubRow == true)
            ee->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
    } // if (ee != NULL)

    UpdateCellStatus((evPM_pin_modes_col)column);
}


/* ***************************************************************************** */

const char *EVM_PinModesRow::
GetPinModeRowHashName () const
{
    char buff[128];
    if (GetParentRowIndex () >= 0) {
        sprintf (buff, "%d_%d", GetParentRowIndex (), GetRowIndex ());
    }
    else {
        sprintf (buff, "%d", GetRowIndex ());
    }
    return (EV_Buffer::Submit (buff));
}


/* ***************************************************************************** */

Expr *EVM_PinModesRow::
GenLocalColumnExprs (evPM_pin_modes_col column, boolean NamedExpr)
{
    if (column == EV_PM_INSTR_MODE) {
        GenInstrModeExprs();
        JamToDefaultValue(column); // initialize cell
        return 0;
    }

    Expr *ee = (Expr *) GetCellExpr (column, FALSE, FALSE);

    if (ee == NULL) {
        switch (column) {
            case EV_PM_BUSPIN: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                if (ee) {
                    ee -> FixType (EXPR_PIN);
                    ee -> SetParentLookupId (GetPMRId());
                }
            } // case EV_PM_BUSPIN:
            break;

            case EV_PM_MUX: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                char buff[64];
                sprintf (buff, "%s:", EV_NS (EVs_MUX_NAME));
                if (ee)
                ee -> FixType (buff);
            } // case EV_PM_MUX:
            break;
            case EV_PM_DIFF: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                char buff[64];
                sprintf (buff, "%s:", EV_NS (EVs_DIFF_NAME));
                if (ee)
                ee -> FixType (buff);
            } // case EV_PM_DIFF:
            break;
            case EV_PM_DRIVE: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                char buff[64];
                sprintf (buff, "%s:", EV_NS (EVs_DRIVE_NAME));
                if (ee)
                ee -> FixType (buff);
            } // case EV_PM_DRIVE:
            break;
            case EV_PM_COMPARE: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                char buff[64];
                sprintf (buff, "%s:", EV_NS (EVs_COMPARE_NAME));
                if (ee)
                ee -> FixType (buff);
            } // case EV_PM_COMPARE:
            break;
            case EV_PM_TERMINATION: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                char buff[64];
                sprintf (buff, "%s:", EV_NS (EVs_TERMINATION_NAME));
                if (ee)
                ee -> FixType (buff);
            } // case EV_PM_TERMINATION:
            break;
            case EV_PM_CLK_SOURCE: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                char buff[64];
                sprintf (buff, "%s:", EV_NS (EVs_CLOCK_NAME));
                if (ee)
                ee -> FixType (buff);
            } // case EV_PM_CLK_SOURCE:
            break;
            case EV_PM_SS_CLK_PIN: {
                const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
                if ((digital_base_ptr != NULL) && (NamedExpr == TRUE)) {
                    char buff[1024];
                    sprintf (buff, "Row%s.%s", GetPinModeRowHashName (), EV_NS(EVM_PinModes::GetPMColumnName (column)));
                    const SharedString *ee_SS = EV_CURTP -> GetSharedStringTable ().Submit (digital_base_ptr -> GetType (), buff);
                    ee = new(BASE_SHARED_SHMINFO) Expr (*digital_base_ptr, ee_SS);
                } // if ((digital_base_ptr != NULL) && ...)
                else {
                    ee = new(BASE_SHARED_SHMINFO) Expr ();
                }
                if (ee) {
                    ee -> FixType (EXPR_PIN);
                    ee -> SetParentLookupId (EV_INVALID_PMRID);  // set the PMRID to invalid so that the EVO_PatSetup::SetExprChange will not react
                }
            } // case EV_PM_SS_CLK_PIN:
            break;
            default:
                break;
        } // switch (column)
        // Note: Only those expressions are created, which are applicable for EVM_PinModesRow.
        if (ee != NULL) {
            // Set the expression for the respective column
            SetCellExpr (column, *ee);
            // Set default value for the newly created expressions
        } // if (ee != NULL)
    } // if (ee == NULL)
   JamToDefaultValue (column); // Initialize cell
    return (ee);
}


/* ***************************************************************************** */

void EVM_PinModesRow::
GenAllLocalExprs ()
{
    for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++) {
	(void) GenLocalColumnExprs ((evPM_pin_modes_col) column);
    }
}

/* ***************************************************************************** */
void EVM_PinModesRow::
UpdateAllJammedDefaultValue()
{

    bool isSubRow = (GetParentRowIndex() >= 0);
    for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++)
    {
        evPM_pin_modes_col pm_column = (evPM_pin_modes_col)column;

        bool jammed = false;
        if (pm_column == EV_PM_INSTR_MODE)
            jammed = InstrModesJammed();
        else {
            const Expr *ee = GetCellExpr(pm_column, FALSE, FALSE);
            jammed = (ee && ee -> IsStatusFlagSet (JAMMED) == TRUE);
        }

        if (jammed)
            JamToDefaultValue (pm_column);

        //  object has some non-expression fields need to take care too
        if (pm_column == EV_PM_INSTR_MODE)
        {
            // JamToDefaultValue will take care if default value should be assigned
            if (!(cellStatus[pm_column] & EV_PS_CELL_USER_DEFINED))
                JamToDefaultValue(pm_column);

            // if this is a parent row, make sure we also update all subrows
            for (int sub_row_index = 0; sub_row_index < NumSubRows(); sub_row_index++)
            {
                EVM_PinModesRow *current_sub_row = GetSubRow(sub_row_index);
                if (current_sub_row)
                    current_sub_row->UpdateAllJammedDefaultValue();
            }
        }
    }
}

/* ***************************************************************************** */

void EVM_PinModesRow::
SetParentRowIndex (int parent_row_index)
{
    if (ParentRowIndex != parent_row_index) {
	ParentRowIndex = parent_row_index;
	const EV_DigitalBase *digital_base_ptr = GetParentDigitalBase();
	if (digital_base_ptr != NULL) {
	    for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++)
                RenameExpr((evPM_pin_modes_col)column, *digital_base_ptr);
	} // if (digital_base_ptr != NULL)
    } // if (num_sub_rows > 0)
}

/* ***************************************************************************** */
void EVM_PinModesRow::RenameExpr(evPM_pin_modes_col column, const EV_DigitalBase &base)
{
    if (column == EV_PM_INSTR_MODE) {
        RenameInstrModeExprs();
        return;
    }

    Expr *expr = (Expr *)GetCellExpr(column, FALSE, FALSE);
    if (!expr)
        return;

    char buf[1024];
    sprintf (buf, "Row%s.%s", GetPinModeRowHashName(),
                              EV_NS(EVM_PinModes::GetPMColumnName(column)));
    expr->ReName(base, EV_CURTP->GetSharedStringTable().Submit(base.GetType (), buf));
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetPinExpr (const ExprPtr &exPtr)
{
    pins = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetMuxExpr (const ExprPtr &exPtr)
{
    mux = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetDiffExpr (const ExprPtr &exPtr)
{
    diff = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetDriveExpr (const ExprPtr &exPtr)
{
    drive = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetCompareExpr (const ExprPtr &exPtr)
{
    compare = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetTerminationExpr (const ExprPtr &exPtr)
{
    termination = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetClockSourceExpr (const ExprPtr &exPtr)
{
    clock_source = exPtr;
    return TRUE;
}

/* ***************************************************************************** */

boolean EVM_PinModesRow::
SetSourceSyncClkPinExpr (const ExprPtr &exPtr)
{
    source_sync_clk_pin = exPtr;
    return TRUE;
}


//
// Validate that the value in the cell is a valid value for that cell
bool EVM_PinModesRow::
HasValidValue (evPM_pin_modes_col col, bool printError) const
{
    bool rval = true;
    if (GetCellStatus (col) & EV_PS_CELL_USER_DEFINED)
    {
        const Expr *ee = GetCellExpr(col);
        if (ee)
        {
            int tokenValue = ee->GetIntValue();
            rval = EVM_PinModes::IsValidValue(col, tokenValue);
            if (!rval && printError)
            {
                const EVM_PinModes *parent = GetParent();
                const EV_DigitalBase *base = parent ? parent->GetParent() : NULL;
                EV_String errorStr;
                errorStr.sprintf("Invalid '%s' setting '%s' used in the low-speed PinModesRow '%s' for pin(s) '%s' of PatternSetup '%s'. '%s' setting '%s' is not supported for PinModesRow of PatternSetup. The valid supported '%s' setting(s) for PinModesRow of PatternSetup are '%s'.",
                                 EV_NS(EVM_PinModes::GetPMColumnName(col)),
                                 EV_NS(EVM_PinModes::ConvertValueToToken(col, tokenValue)),
                                 EV_NS(GetCellChar(EV_PM_HASH_NAME)),
                                 EV_NS(EV_Pgid(GetPgid()).GetName()),
                                 EV_NS(base ? base->GetName() : NULL),
                                 EV_NS(EVM_PinModes::GetPMColumnName(col)),
                                 EV_NS(EVM_PinModes::ConvertValueToToken(col, tokenValue)),
                                 EV_NS(EVM_PinModes::GetPMColumnName(col)),
                                 EV_NS(EVM_PinModes::GetValidSettings(col)));
                tr_error_handler(ERR_ADVISORY, WFCOMPILER, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorStr.getString());
            }
        }
    }
    return rval;
}

/* ***************************************************************************** */
const char *EVM_PinModesRow::GetInstrModes(ev_ExprDisplayMode dispMode) const
{
    std::ostringstream strm;

    // build a comma separated mode string
    int num = GetNumInstrModes(false); // include invalid ones
    for (int idx = 0; idx < num; ++idx) {
        Expr *expr = GetInstrModeExpr(idx);
        if (expr) {
            if (idx > 0) strm << ", ";
            strm << expr->DisplayCell(dispMode);
        }
    }

    return EV_Buffer::Submit(strm.str().c_str());
}

/* ***************************************************************************** */
const char *EVM_PinModesRow::GetInstrModesExprStr() const
{
    std::ostringstream strm;

    // build a comma separated mode string
    int num = GetNumInstrModes(false); // include invalid ones
    for (int idx = 0; idx < num; ++idx) {
        Expr *expr = GetInstrModeExpr(idx);
        if (expr) {
            if (idx > 0) strm << ", ";
            strm << expr->GetString();
        }
    }

    return EV_Buffer::Submit(strm.str().c_str());
}

/* ***************************************************************************** */
void EVM_PinModesRow::SetInstrModes(const std::string &modes)
{
    const EVM_PinModesRow *parentRow = GetParentRow();
    if (parentRow) // subrow: clear all exprs
        ClearInstrModes();
    else {         // mainrow: set to defaults
        // remove modes not defined in the system
        int numTPModes = EV_CURTP->GetNumInstrumentModes();
        for (int idx = GetNumInstrModeLocalExprs() - 1; idx >= numTPModes; --idx) {
            delete instrModes[idx].dref();
            instrModes.Squeeze(idx);
        }

        // change to defaults for all defined modes
        JamToDefaultValue(EV_PM_INSTR_MODE, false); // false not to update status
    }

    if (modes.empty()) { // clear
        ChangeNotify(EV_PM_INSTR_MODE);
        return;
    }

    // split comma separated string and store
    for (std::size_t pos = 0, next = 0; next != std::string::npos; pos = next + 1) {
        next = modes.find(',', pos);

        // get a string without preceding & trailing spaces
        int start = modes.find_first_not_of(" \t", pos);
        int end   = modes.find_last_not_of(" \t,", next);
        if (start > end)
            break;

        // make single quoted string for expr
        std::string str = modes.substr(start, end - start + 1);
        if (str[0] != '\'' || str[str.size() - 1] != '\'') {
            char buf[str.size() + 3];
            sprintf(buf, "'%s'", str.c_str());
            str = buf;
        }

        // get an expr matching the mode and create if not found
        Expr *expr = FindInstrModeExpr(str.c_str());
        if (!expr) // invalid mode string or same mode value exists
            continue;

        SetInstrMode(expr, str);
    }

    ChangeNotify(EV_PM_INSTR_MODE);
}

/* ***************************************************************************** */
void EVM_PinModesRow::GetInstrModeArray(PMStrArray &modes) const
{
    modes.clear();

    int num = GetNumInstrModes();
    for (int idx = 0; idx < num; ++idx)
        modes.push_back(GetInstrModeFullStr(idx));
}

/* ***************************************************************************** */
Expr *EVM_PinModesRow::GetInstrModeLocalExpr(int modeIdx) const
{
    return (modeIdx >= 0 && modeIdx < GetNumInstrModeLocalExprs()
            ? instrModes[modeIdx].dref() : 0);
}

/* ***************************************************************************** */
Expr *EVM_PinModesRow::FindInstrModeExpr(const char *exprStr)
{
    // parse exprStr & check the format of <instrument>:<field>:<value>
    bool   error    = true;
    int    fieldLen = 0;   // length of <instrument>:<field>:
    int    size     = 1024;
    char   buf[size];
    double res;
    if (InstantExpr(exprStr, EXPR_STRING, res, buf, size)) {
        int         numDelimits = 0;
        const char *pos         = buf;
        while (1) {
            pos = strchr(pos, *UTL_InstrumentMode::GetDelimiter());
            if (!pos)
                break;

            ++pos;
            if (++numDelimits == 2)
                fieldLen = pos - buf;
        }
        if (numDelimits == 2 && fieldLen < strlen(buf))
            error = false;
    }

    if (error) {
        snprintf(buf, 1024, "Invalid PinModes %s setting: %s. Should be a string of "
                 "'<instrument>:<field>:<value>'.", 
                 EVM_PinModes::GetPMColumnName(EV_PM_INSTR_MODE),
                 (exprStr ? exprStr : "Null"));
	tr_error_handler(ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
        return 0;
    }

    // copy from parent if first time changing the subrow
    int num = GetNumInstrModeLocalExprs();
    if (num == 0 && IsSubRow()) {
        CreateInstrModeSubRowExprs();
        num = GetNumInstrModeLocalExprs();
    }

    // search for the same instrument & field
    for (int idx = 0; idx < num; ++idx) {
        Expr       *expr    = GetInstrModeLocalExpr(idx);
        const char *fullStr = (expr ? expr->GetValue(NATURAL_FORMAT) : 0);

        if (fullStr) {
            // return 0 if the full string is same since nothing to do
            if (strcmp(fullStr, buf) == 0)
                return 0;

            if (strncmp(fullStr, buf, fieldLen) == 0) // found
                return expr;
        }
    }
 
    return CreateInstrModeExpr(num); // create if not found
}

/* ***************************************************************************** */
std::string EVM_PinModesRow::GetInstrModeValue(const std::string &instrField) const
{
    std::string str = instrField + UTL_InstrumentMode::GetDelimiter(); // append delimiter
    int num = GetNumInstrModes();
    for (int idx = 0; idx < num; ++idx) {
        // check if <instrument>:<field>: matches
        const char *fullStr = GetInstrModeFullStr(idx);
        if (fullStr && strstr(fullStr, str.c_str()) == fullStr)
            return fullStr;
    }
    return "";
}

/* ***************************************************************************** */
int EVM_PinModesRow::GetInstrModeValue(int hwType, int fieldId) const
{
    const char delimit = *UTL_InstrumentMode::GetDelimiter();
    int        num     = GetNumInstrModes();
    for (int idx = 0; idx < num; ++idx) {
        const char               *fullStr   = GetInstrModeFullStr(idx);
        const UTL_InstrumentMode *instrMode = EV_CURTP->GetInstrumentMode(idx);
        if (fullStr && instrMode
                    && instrMode->HasHwType(hwType)
                    && instrMode->GetFieldId() == fieldId) { // found
            const char *val = strrchr(fullStr, delimit); // to get the value part
            if (val)
                return instrMode->FindValOption(val + 1);
        }
    }

    return -1;
}

/* ***************************************************************************** */
int EVM_PinModesRow::GetNumInstrModes(bool validOnly) const
{
    int num = GetNumInstrModeLocalExprs();
    if (num > 0) {
        if (!validOnly)
            return num;

        // excludes the user defined but not in the system
        int numTPModes = EV_CURTP->GetNumInstrumentModes();
        return (numTPModes > 0 ? numTPModes : num);
    }

    if (IsSubRow()) {
        const EVM_PinModesRow *parentRow = GetParentRow();
        if (parentRow)
            return parentRow->GetNumInstrModes(validOnly);
    }

    return 0;
}

/* ***************************************************************************** */
Expr *EVM_PinModesRow::GetInstrModeExpr(int modeIdx) const
{
    Expr *expr = GetInstrModeLocalExpr(modeIdx);
    if (!expr && IsSubRow()) {
        // return the expr in the parent row if subrow
        const EVM_PinModesRow *parentRow = GetParentRow();
        if (parentRow)
           return parentRow->GetInstrModeExpr(modeIdx);
    }

    return expr;
}

/* ***************************************************************************** */
const char *EVM_PinModesRow::GetInstrModeFullStr(int modeIdx) const
{
    const Expr *expr = GetInstrModeExpr(modeIdx);
    return (expr ? expr->GetValue(NATURAL_FORMAT) : 0);
}

/* ***************************************************************************** */
void EVM_PinModesRow::SetInstrMode(Expr *expr, const std::string &str, bool setDfltFlag)
{
    if (!expr)
        return;

    if (str.empty()) { // clear
        expr->Change("");
        expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
    }
    else {
        // expr string should be single quoted
        if (str[0] == '\'' && str[str.size() - 1] == '\'')
            expr->Change(str.c_str());
        else {
            char buf[str.size() + 3];
            sprintf(buf, "'%s'", str.c_str());
            expr->Change(buf);
        }

        if (setDfltFlag)
            expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
    }

    ChangeNotify(EV_PM_INSTR_MODE);
}

/* ***************************************************************************** */
void EVM_PinModesRow::GenInstrModeExprs()
{
    if (GetNumInstrModeLocalExprs() > 0) // already created
        return;

    // create exprs for defaults
    int numTPModes = EV_CURTP->GetNumInstrumentModes();
    for (int idx = numTPModes - 1; idx >= 0; --idx)
        AllocInstrModeExpr(idx);
}

/* ***************************************************************************** */
void EVM_PinModesRow::JamInstrModeDefaultValues(bool clear, bool setDfltFlag)
{
    std::string empty;
    int         num = GetNumInstrModeLocalExprs();
    for (int idx = 0; idx < num; ++idx) {
        Expr *expr = GetInstrModeLocalExpr(idx);
        if (!expr)
            continue;

        if (clear)
            SetInstrMode(expr, empty);
        else {
            const UTL_InstrumentMode *mode = EV_CURTP->GetInstrumentMode(idx);
            if (mode) // set full string of default value
                SetInstrMode(expr, mode->GetFullStr(), setDfltFlag);
        }
    }
}

/* ***************************************************************************** */
bool EVM_PinModesRow::HasUserDefinedInstrMode() const
{
    int num = GetNumInstrModeLocalExprs();
    for (int idx = 0; idx < num; ++idx) {
        const Expr *expr = GetInstrModeLocalExpr(idx);
        if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            return true;
    }

    return false;
}

/* ***************************************************************************** */
bool EVM_PinModesRow::InstrModesJammed() const
{
    int num = GetNumInstrModeLocalExprs();
    for (int idx = 0; idx < num; ++idx) {
        const Expr *expr = GetInstrModeLocalExpr(idx);
        if (expr && expr->IsStatusFlagSet(JAMMED))
            return true;
    }

    return false;
}

/* ***************************************************************************** */
void EVM_PinModesRow::CopyInstrModes(const EVM_PinModesRow &other)
{
    int num = other.GetNumInstrModeLocalExprs();
    for (int idx = num - 1; idx >= 0; --idx) {
        const Expr *expr = other.GetInstrModeLocalExpr(idx);
        if (expr) {
            const char *str = expr->GetString();
            SetInstrMode(CreateInstrModeExpr(idx), (str ? str : ""));
        }
    }
}

/* ***************************************************************************** */
void EVM_PinModesRow::RenameInstrModeExprs()
{
    const EV_DigitalBase *base = GetParentDigitalBase();
    if (!base)
        return;

    int num = GetNumInstrModeLocalExprs();
    for (int idx = 0; idx < num; ++idx) {
        Expr *expr = GetInstrModeLocalExpr(idx);
        if (!expr)
            continue;

        char buf[1024];
        snprintf(buf, 1024, "Row%s.%s_%d", GetPinModeRowHashName(),
                 EVM_PinModes::GetPMColumnName(EV_PM_INSTR_MODE), idx);
        expr->ReName(*base, EV_CURTP->GetSharedStringTable().Submit(base->GetType(), buf));
    }
}

/* ***************************************************************************** */
Expr *EVM_PinModesRow::AllocInstrModeExpr(int modeIdx, const Expr *src)
{
    Expr *expr;
    const EV_DigitalBase *base = GetParentDigitalBase();
    if (base) {
        char buf[1024];
        snprintf(buf, 1024, "Row%s.%s_%d", GetPinModeRowHashName(),
                 EVM_PinModes::GetPMColumnName(EV_PM_INSTR_MODE), modeIdx);
        const SharedString *ss = EV_CURTP->GetSharedStringTable().Submit(base->GetType(), buf);
        expr = new(BASE_SHARED_SHMINFO) Expr(*base, ss);
    }
    else
        expr = new(BASE_SHARED_SHMINFO) Expr();

    if (src) { // copy src
        const char *str = src->GetString();
        if (str && *str)
            expr->Change(str);
    }

    expr->FixType(EXPR_STRING);
    instrModes[modeIdx] = *expr;

    return expr;
}

/* ***************************************************************************** */
Expr *EVM_PinModesRow::CreateInstrModeExpr(int modeIdx)
{
    Expr *expr = GetInstrModeLocalExpr(modeIdx);
    if (expr) // already created
        return expr;

    // copy from parent if first time changing the subrow
    if (IsSubRow() && GetNumInstrModeLocalExprs() == 0) {
        CreateInstrModeSubRowExprs();
        expr = GetInstrModeLocalExpr(modeIdx);
        if (expr)
            return expr;
    }

    return AllocInstrModeExpr(modeIdx);
}

/* ***************************************************************************** */
void EVM_PinModesRow::CreateInstrModeSubRowExprs()
{
    const EVM_PinModesRow *parentRow = GetParentRow();
    if (!parentRow || GetNumInstrModeLocalExprs() > 0) // already created
        return;

    // copy from parent row
    int num = parentRow->GetNumInstrModeLocalExprs();
    for (int idx = num - 1; idx >= 0; --idx) {
        Expr *expr = AllocInstrModeExpr(idx, parentRow->GetInstrModeLocalExpr(idx));
        expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
        instrModes[idx] = expr;
    }
}

/* ***************************************************************************** */
void EVM_PinModesRow::ClearInstrModes()
{
    int numModes = GetNumInstrModeLocalExprs();
    for (int idx = 0; idx < numModes; ++idx)
        delete instrModes[idx].dref();
    instrModes.Zap();
}


/* ***************************************************************************** */
/* Methods of Class : EVM_PinModes                                               */
/* ***************************************************************************** */

EVM_PinModes::
EVM_PinModes (const EV_DigitalBase *parent) :
    BaseSharedObject (),
    Parent (*parent),
    ObjStatus (EVPinMode_Virgin),
    Rows (BASE_SHARED_SHMINFO),
    DeletedRowCache (BASE_SHARED_SHMINFO),
    DigitalOptions (EVp_OptionsVirgin)
{
    // Intentionally kept blank
}

/* ***************************************************************************** */

EVM_PinModes::
EVM_PinModes (const EVM_PinModes &other, const EV_DigitalBase *parent) :
    BaseSharedObject (),
    Parent (*parent),
    ObjStatus (other.ObjStatus), 
    Rows (BASE_SHARED_SHMINFO),
    DeletedRowCache (BASE_SHARED_SHMINFO),
    DigitalOptions (other.DigitalOptions)
{ 
    int size = other.Rows.LargestDefined() + 1; // deep copy rows
    for (int ii = 0; ii < size; ii++)
    {
        EVM_PinModesRow* other_row = UTL_FaultIfNull(other.Rows[ii].dref (), __FILE__, __LINE__);
        Rows[ii] = new (BASE_SHARED_SHMINFO) EVM_PinModesRow (*other_row, this);
    }
    ChangeNotify ();
}

/* ***************************************************************************** */

EVM_PinModes::
~EVM_PinModes ()
{
    // Intentionally kept blank
}

/* ***************************************************************************** */

EVM_PinModes &EVM_PinModes::
operator= (const EVM_PinModes & other)
{
    // Note: Parent should not be copied. It should be set as part of the constructor
    // Parent = other.Parent;
    ObjStatus = other.ObjStatus;
    DigitalOptions = other.DigitalOptions;
    int size = other.Rows.LargestDefined() + 1; // deep copy rows
    for (int ii = 0; ii < size; ii++)
    {
        EVM_PinModesRow* other_row = UTL_FaultIfNull(other.Rows[ii].dref (), __FILE__, __LINE__);
        Rows[ii] = new (BASE_SHARED_SHMINFO) EVM_PinModesRow (*other_row, this);
    }
    ChangeNotify ();
    return (*this);
}

/* ***************************************************************************** */

int EVM_PinModes::
NumRows () const
{
    return (Rows.LargestDefined () + 1);
}

/* ***************************************************************************** */

int EVM_PinModes::
NumSubRows (int row_index) const
{
    int return_value = 0;
    const EVM_PinModesRow *PMRPtr = GetRow (row_index);
    if (PMRPtr != NULL) {
	return_value = PMRPtr -> NumSubRows ();
    }
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModes::
ContainsPinGroup (int row_index) const
{
    boolean return_value = FALSE;
    const EVM_PinModesRow *PMRPtr = GetRow (row_index);
    if (PMRPtr != NULL) {
	return_value = PMRPtr -> ContainsPinGroup ();
    }
    return (return_value);
}

/* ***************************************************************************** */

const EVM_PinModesRow *EVM_PinModes::
GetRow (int row_index, int sub_row_index) const
{
    const EVM_PinModesRow *return_pmr_ptr = NULL;
    int RowsSize = Rows.GetSize ();
    if ((RowsSize != 0) && (row_index >= 0) && (row_index <= RowsSize)) {
        return_pmr_ptr = (const EVM_PinModesRow *)(Rows[row_index].dref ());
	if ((return_pmr_ptr != NULL) && (sub_row_index >= 0)) {
	    return_pmr_ptr = return_pmr_ptr -> GetSubRow (sub_row_index);
	}
    }
    return (return_pmr_ptr);
}

/* ***************************************************************************** */

EVM_PinModesRow *EVM_PinModes::
GetRow (int row_index, int sub_row_index)
{
    EVM_PinModesRow *return_pmr_ptr = NULL;
    int RowsSize = Rows.GetSize ();
    if ((RowsSize != 0) && (row_index >= 0) && (row_index <= RowsSize)) {
        return_pmr_ptr = (EVM_PinModesRow *)(Rows[row_index].dref ());
	if ((return_pmr_ptr != NULL) && (sub_row_index >= 0)) {
	    return_pmr_ptr = return_pmr_ptr -> GetSubRow (sub_row_index);
	}
    }
    return (return_pmr_ptr);
}

/* ***************************************************************************** */

EVM_PinModesRow *EVM_PinModes::
ObtainRow (int row_index, int sub_row_index)
{
    EVM_PinModesRow *row = NULL;
    if (row_index >= 0) {
        row = (EVM_PinModesRow *) Rows[row_index].dref ();
        if (row == NULL) {
	    const EV_DigitalBase *digital_base_ptr = GetParent ();
	    if (digital_base_ptr != NULL) {
                row = new (BASE_SHARED_SHMINFO) EVM_PinModesRow (this, row_index);
                if (row != NULL) 
                    Rows[row_index] = *row;
	    }
        }
	if ((row != NULL) && (sub_row_index >= 0)) {
	    row = row -> GetSubRow (sub_row_index);
	}
    }
    return (row);
}

/* ***************************************************************************** */

const EVM_PinModesRow *EVM_PinModes::
FindRow (const EV_Pgid pgid, int &row_index, boolean SearchForward) const
{
    const EVM_PinModesRow *return_PMRow = NULL;
    int numRows = NumRows ();
    if ((row_index <= numRows) && (pgid.Valid () == TRUE)) {
	boolean Found = FALSE;
	int incrementer = (SearchForward == TRUE) ? +1 : -1;
	for (int ii = row_index; ((Found == FALSE) && (((ii < numRows) && (SearchForward == TRUE)) || ((ii >= 0) && (SearchForward == FALSE)))); ii += incrementer) {
	    const EVM_PinModesRow *PMRow = GetRow (ii);
	    if (PMRow != NULL) {
		EV_Pgid PMRowPgid = PMRow -> GetPgid ();
		if (PMRowPgid.Valid () == TRUE) {
		    if (pgid.IsPin () == TRUE) {		// Input is a Pin
			if (PMRowPgid.IsPin () == TRUE) {	// PMRow is for a Pin
			    Found = (pgid == PMRowPgid) ? TRUE : FALSE;
			}
			else {					// PMRow is for a PinGroup
			    Found = (PMRowPgid.ElementOf (pgid) == TRUE) ? TRUE : FALSE;
			}
		    }
		    else {					// Input is a PinGroup
			if (PMRowPgid.IsPin () == TRUE) {	// PMRow is for a Pin
			    Found = (pgid.ElementOf (PMRowPgid) == TRUE) ? TRUE : FALSE;
			}
			else {					// PMRow is for a PinGroup
			    // Check whether there is any common Pins between the two PinGroups
			    int numInputPins = pgid.NumPins ();
			    // For each pins in input pgid, check whether its element of PMRowPgid
			    for (int jj = 0; jj < numInputPins; jj++) {
				if (PMRowPgid.ElementOf (pgid.GetPin (jj)) == TRUE) {
				    Found = TRUE;
				    break;	// We are done, Break out of the for loop
				}
			    }
			}
		    }
		    if (Found == TRUE) {
			// Update the return parameter for current PMRow's details
			return_PMRow = PMRow;
			row_index = ii;
		    }
		}
	    }
	}
    }
    return (return_PMRow);
}

/* ***************************************************************************** */

const EVM_PinModesRow *EVM_PinModes::
FindSubRow (const EV_Pgid pgid, int &row_index, int &sub_row_index, boolean SearchForward) const
{
    const EVM_PinModesRow *return_PMRow = NULL;
    int numRows = NumRows ();
    if ((row_index <= numRows) && (pgid.Valid () == TRUE)) {
	boolean Found = FALSE;
	int incrementer = (SearchForward == TRUE) ? +1 : -1;
	for (int ii = row_index; ((Found == FALSE) && (((ii < numRows) && (SearchForward == TRUE)) || ((ii >= 0) && (SearchForward == FALSE)))); ii += incrementer) {
	    const EVM_PinModesRow *PMRow = GetRow (ii);
	    if (PMRow != NULL) {
		EV_Pgid PMRowPgid = PMRow -> GetPgid ();
		if (PMRowPgid.Valid () == TRUE) {
		    if (pgid.IsPin () == TRUE) {		// Input is a Pin
			if (PMRowPgid.IsPin () == TRUE) {	// PMRow is for a Pin
			    Found = (pgid == PMRowPgid) ? TRUE : FALSE;
			}
			else {					// PMRow is for a PinGroup
			    Found = (PMRowPgid.ElementOf (pgid) == TRUE) ? TRUE : FALSE;
			}
		    }
		    else {					// Input is a PinGroup
			if (PMRowPgid.IsPin () == TRUE) {	// PMRow is for a Pin
			    Found = (pgid.ElementOf (PMRowPgid) == TRUE) ? TRUE : FALSE;
			}
			else {					// PMRow is for a PinGroup
			    // Check whether there is any common Pins between the two PinGroups
			    int numInputPins = pgid.NumPins ();
			    // For each pins in input pgid, check whether its element of PMRowPgid
			    for (int jj = 0; jj < numInputPins; jj++) {
				if (PMRowPgid.ElementOf (pgid.GetPin (jj)) == TRUE) {
				    Found = TRUE;
				    break;	// We are done, Break out of the for loop
				}
			    }
			}
		    }
		    if (Found == TRUE) {
			// Update the return parameter for current PMRow's details
			// Check whether it has SubRows
			boolean SubRowFound = FALSE;
			int num_sub_rows = PMRow -> NumSubRows ();
			if (num_sub_rows > 0) {
			    for (int kk = sub_row_index; ((SubRowFound == FALSE) && (((kk < num_sub_rows) && (SearchForward == TRUE)) || ((kk >= 0) && (SearchForward == FALSE)))); kk += incrementer) {
				const EVM_PinModesRow *PMSubRow = PMRow -> GetSubRow (kk);
				if (PMSubRow != NULL) {
				    EV_Pgid PMSubRowPgid = PMSubRow -> GetPgid ();
				    if (PMSubRowPgid.Valid () == TRUE) {
					if (pgid.IsPin () == TRUE) {		// Input is a Pin
					    if (PMSubRowPgid.IsPin () == TRUE) {	// PMSubRow is for a Pin
						SubRowFound = (pgid == PMSubRowPgid) ? TRUE : FALSE;
					    }
					    else {					// PMSubRow is for a PinGroup
						SubRowFound = (PMSubRowPgid.ElementOf (pgid) == TRUE) ? TRUE : FALSE;
					    }
					}
					else {					// Input is a PinGroup
					    if (PMSubRowPgid.IsPin () == TRUE) {	// PMSubRow is for a Pin
						SubRowFound = (pgid.ElementOf (PMSubRowPgid) == TRUE) ? TRUE : FALSE;
					    }
					    else {					// PMSubRow is for a PinGroup
						// Check whether there is any common Pins between the two PinGroups
						int numInputPins = pgid.NumPins ();
						// For each pins in input pgid, check whether its element of PMSubRowPgid
						for (int jj = 0; jj < numInputPins; jj++) {
						    if (PMSubRowPgid.ElementOf (pgid.GetPin (jj)) == TRUE) {
							SubRowFound = TRUE;
							break;	// We are done, Break out of the for loop
						    }
						}
					    }
					}
					// If SubRow is found that's to return
					if (SubRowFound == TRUE) {
					    return_PMRow = PMSubRow;
					    row_index = ii;
					    sub_row_index = kk;
					}
				    }
				}
			    }
			} // if (num_sub_rows > 0)
			// If SubRow is not found, return the Row with sub_row_index = -1
			if (SubRowFound == FALSE) {
			    return_PMRow = PMRow;
			    row_index = ii;
			    sub_row_index = -1;
			} // if (SubRowFound == FALSE)
		    } // if (Found == TRUE)
		} // if (PMRowPgid.Valid () == TRUE)
	    } // if (PMRow != NULL)
	} // for (int ii = row_index; ...)
    }
    return (return_PMRow);
}

/* ***************************************************************************** */
/* This function does basically the same thing as FindSubRow, but returns the parent */
/* row's pointer if it finds a sub row and the sub row has only data inherited from */
/* the parent row */

const EVM_PinModesRow *EVM_PinModes::
FindPinModesRow (const EV_Pgid pin) const
{
    const EVM_PinModesRow *pin_mode_row = NULL;
    int row_index = 0;
    int sub_row_index = 0;
    if (pin.IsPin())    // this service only supports single pin (no pin groups)    
    {
        // find the row or sub-row which contains the pin argument
        pin_mode_row = FindSubRow (pin, row_index, sub_row_index, TRUE);
        if (pin_mode_row != NULL && sub_row_index != -1)
        {   // this is a sub-row, check it for user defined data
            bool userdata = false;
		for (int ii = (int)EV_PM_FIRST; ii < (int)EV_PM_LAST; ii++)
		{
                if (ii == EV_PM_BUSPIN) // this field always has user data, disregard it
                    continue;
                if (pin_mode_row->GetCellStatus((evPM_pin_modes_col)ii) & EV_PS_CELL_USER_DEFINED)
                {
                    userdata = true;
                    break;
                }
            }
            if (!userdata)
            { // no user defined data found, return the parent row
               pin_mode_row = pin_mode_row->GetParentRow();
	    }
	}
    }
    return pin_mode_row;
}

/* ***************************************************************************** */

void EVM_PinModes::
FindPinModesRow (int pmrId, int &row_index, int &sub_row_index) const
{
    row_index = -1;
    sub_row_index = -1;
    if (pmrId != -1) {
	boolean found_it = FALSE;
	int num_main_rows = NumRows();
	for (int mrow=0; mrow<num_main_rows; mrow++) {
	    const EVM_PinModesRow *main_row = GetRow (mrow);
            if (main_row->GetPMRId() == pmrId) {
                found_it = TRUE;
                row_index = mrow;
                break;
            }
            else {
                int num_sub_rows = main_row -> NumSubRows ();
                for (int srow = 0; srow<num_sub_rows; srow++) {
                    const EVM_PinModesRow *sub_row = main_row ->GetSubRow (srow);
                    if (sub_row != NULL) {
                        if (sub_row->GetPMRId() == pmrId) {
                            found_it = TRUE;
                            row_index =  mrow;
                            sub_row_index = srow;
                            break;
                        }
                    }
                }
            }
	    if (found_it == TRUE) 
		break;
	}
    }
    return;
}

/* ***************************************************************************** */
int EVM_PinModes::
FindPinModesRowId (const EV_Pgid pgid) const
{
    const EVM_PinModesRow *row_ptr = FindPinModesRow (pgid);
    if (row_ptr != NULL)
	return row_ptr->GetPMRId();
    return EV_INVALID_PMRID;
}


/* ***************************************************************************** */

void EVM_PinModes::
InsertRow (int index)
{
    if (index >= 0) {
	Rows.PreSize (index);	// PreSize the array to have atleast 'index' elements
        Rows.Skootch (index);
	EVM_PinModesRow *new_row = NULL;
        new_row = new (BASE_SHARED_SHMINFO) EVM_PinModesRow (this, index);
	if (new_row != NULL) {
	    Rows[index] = *new_row;
	}

	// Update the PinModesRow RowIndex for the remaining rows
	boolean ChangeNotifyRequired = FALSE;
	int RowsSize = Rows.GetSize ();
	for (int row_index=index+1; row_index<RowsSize; row_index++) {
	    EVM_PinModesRow *row = Rows[row_index].dref ();
	    if (row != NULL) {
		row->SetRowIndex(row_index);
		ChangeNotifyRequired = TRUE;
	    }
	}
	if (ChangeNotifyRequired == TRUE)
	    ChangeNotify ();
    }
}

/* ***************************************************************************** */

void EVM_PinModes::
AppendRow (int index)
{
    InsertRow (index + 1);	// Reuse the existing method
}

/* ***************************************************************************** */

void EVM_PinModes::
DeleteRow (int which)
{
    boolean ChangeNotifyRequired = FALSE;
    int RowsSize = Rows.GetSize ();
    if ((RowsSize != 0) && (which >= 0) && (which <= RowsSize)) {
	EVM_PinModesRow *row = Rows[which].dref ();
        if (row != NULL) {
            PutRowInCache (row); // copy the row into the deleted rows cache
            row -> Destruct ();
	    Rows[which].SetNull();
	    ChangeNotifyRequired = TRUE;
        }
        Rows.Squeeze (which);

	// Update the PinModesRow RowIndex for the remaining rows
	for (int row_index=which; row_index<RowsSize; row_index++) {
	    row = Rows[row_index].dref ();
	    if (row != NULL) {
		row->SetRowIndex(row_index);
		ChangeNotifyRequired = TRUE;
	    }
	}
	if (ChangeNotifyRequired == TRUE) {
	    ChangeNotify ();
	}
    }
}

/* ***************************************************************************** */
const char *EVM_PinModes::                
GetRowCell (int row_index, int sub_row_index, evPM_pin_modes_col column, ev_ExprDisplayMode mode) const
{
    const EVM_PinModesRow *row = GetRow(row_index, sub_row_index);
    if (!row)
        return 0;

    if (column == EV_PM_INSTR_MODE)
        return row->GetInstrModes(mode);

    const Expr *expr = row->GetCellExpr(column);
    return (expr ? expr->DisplayCell(mode) : 0);
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetRowCellChar (int row_index, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr) const
{
    const EVM_PinModesRow *rowx = GetRow (row_index);
    if (rowx) {
	// If sub_row_index is specified, get the cell attribute from it
	if (sub_row_index >= 0) {
	    rowx = rowx -> GetSubRow (sub_row_index);
	} // if (sub_row_index >= 0)
	if (rowx != NULL) {
	    if (statusPtr != NULL ) {
	        *statusPtr = rowx -> GetCellStatus (column);
	    }
	    return (rowx -> GetCellChar (column));
	} // if (rowx != NULL)
    } // if (rowx)
    return (NULL);
}

/* ***************************************************************************** */

const char *EVM_PinModes::
GetRowCellCharWithoutPrefix (int row_index, int sub_row_index, evPM_pin_modes_col column, evPS_CellStatus *statusPtr) const
{
    const EVM_PinModesRow *rowx = GetRow (row_index);
    if (rowx) {
	// If sub_row_index is specified, get the cell attribute from it
	if (sub_row_index >= 0) {
	    rowx = rowx -> GetSubRow (sub_row_index);
	} // if (sub_row_index >= 0)
	if (rowx != NULL) {
	    if (statusPtr != NULL ) {
	        *statusPtr = rowx -> GetCellStatus (column);
	    }
	    return (rowx -> GetCellCharWithoutPrefix (column));
	} // if (rowx != NULL)
    } // if (rowx)
    return (NULL);
}

/* ***************************************************************************** */

boolean EVM_PinModes::
SetRowCell (int row_index, evPM_pin_modes_col column, const char *str)
{
    boolean return_value = FALSE;
    EVM_PinModesRow *rowx = ObtainRow (row_index);
    if (rowx) {
	return_value = rowx -> SetCell (column, str);
    }
    return (return_value);
}

/* ***************************************************************************** */

boolean EVM_PinModes::
SetRowCell (int row_index, int sub_row_index, evPM_pin_modes_col column, const char *str)
{
    boolean return_value = FALSE;
    EVM_PinModesRow *rowx = ObtainRow (row_index);
    if (rowx) {
	// If sub_row_index is specified, set the cell attribute in it
	if (sub_row_index >= 0) {
	    rowx = rowx -> GetSubRow (sub_row_index);
	} // if (sub_row_index >= 0)
	if (rowx != NULL) {
	    return_value = rowx -> SetCell (column, str);
	} // if (rowx != NULL)
    } // if (rowx)
    return (return_value);
}

/* ***************************************************************************** */

const EV_DigitalBase *EVM_PinModes::
GetParent () const
{
    return ((const EV_DigitalBase *) Parent.dref ());
}

/* ***************************************************************************** */

evPM_pin_mode_status_t EVM_PinModes::
GetStatus () const
{
    return (ObjStatus);
}

/* ***************************************************************************** */

void EVM_PinModes::
SetStatus (evPM_pin_mode_status_t bits)
{ 
    ObjStatus = (evPM_pin_mode_status_t)(ObjStatus | bits);
}

/* ***************************************************************************** */

void EVM_PinModes::
ResetStatus (evPM_pin_mode_status_t bits)
{
    ObjStatus = (evPM_pin_mode_status_t)(ObjStatus & ~bits);
}

/* ***************************************************************************** */

void EVM_PinModes::
ChangeNotify (evPM_pin_modes_col column)
{
    // If any change is made to PinModes, mark the DigitalOptionsDirty flag
    SetStatus (EVPinMode_DigitalOptionsDirty);
    // Also notify the parent EV_DigitalBase for marking its compiler dirty for LowSpeed resolve
    EVO_Status status(EVO_Status::ChangedSubObj);
    EVO_WFTableStatusData status_data;
    status_data.SetWFTableEvent (EVP_PMLowSpeedChanged);
    status_data.SetNewDataValue (column);
    EV_DigitalBase *digital_base_ptr = (EV_DigitalBase *) GetParent ();
    if (digital_base_ptr != NULL) {
	if ( column == EV_PM_BUSPIN || column == EV_PM_LAST )
        {
	    CheckPinDefinitionDuplication();
            UpdateAllCellStatus (EV_PM_BUSPIN); // update status flags for duplicate rows
        }
	digital_base_ptr -> SetAncChange (NULL, status, &status_data);
    }
}

/* ***************************************************************************** */

void EVM_PinModes::
UpdateAllCellStatus (evPM_pin_modes_col column)
{
    int numRows = NumRows ();
    for (int ii = 0; ii < numRows; ii++) {
        EVM_PinModesRow *PMRow = GetRow (ii);
        if (PMRow != NULL)
            PMRow->UpdateCellStatus(column);
            // if this is a parent row, make sure we also update all subrows
            for (int sub_row_index = 0; sub_row_index < PMRow->NumSubRows(); sub_row_index++)
            {
                EVM_PinModesRow *PMSubRow = PMRow->GetSubRow (sub_row_index);
                if (PMSubRow)
                    PMSubRow->UpdateCellStatus(column);
            }
    }
}


/* ***************************************************************************** */

void EVM_PinModes::
CheckPinDefinitionDuplication ()
{

    const EV_DigitalBase *digital_base_ptr = (EV_DigitalBase *) GetParent();
    if (digital_base_ptr -> GetType () != EV_PAT_SETUP) 
        return;       // only do pin definition duplication for pattern setup objects

    int max_num_errors = 32;
    int num_errors = 0;
    EV_String buff;

    int pinModesRowsSize = NumRows();
    for (int row=0; row < pinModesRowsSize; row++)
    {
        EVM_PinModesRow *from_pinModesRow = GetRow(row);
        if (from_pinModesRow != NULL)
        {
            const EV_Pgid &from_pinId = from_pinModesRow-> GetPgid();
            if (from_pinId.Valid())
            {
                for (int to_row=row+1; to_row < pinModesRowsSize; to_row++)
                {
                    EVM_PinModesRow *to_pinModesRow = GetRow(to_row);
                    // only care about main row's Pin
                    if (to_pinModesRow != NULL)
                    {
                        const EV_Pgid &to_pinId = to_pinModesRow-> GetPgid(); 
                        if (to_pinId.Valid())
                        {
                            if (from_pinId.HasIntersection(to_pinId))
                            {
				if (num_errors == 0)
				    buff.sprintf ("Error in PatSetup %s. Duplicate pin definitions are not allowed.\n", EV_NS(GetParent()-> GetName()));
				num_errors++;

                                EV_Pgid intersecting_pins = EV_CURTP->ev_GetCachedPgid();
				intersecting_pins.Copy (from_pinId);
				intersecting_pins *= to_pinId;

                                EV_String pin_buff;
                                for (int ii=0; ii < intersecting_pins.NumPins(); ii++)
                                {
                                    EV_Pgid pgid = intersecting_pins.GetPgid(ii);
                                    if (pgid.Valid())
                                    {
                                        if (ii == 0)
                                            pin_buff.sprintf("%s", EV_NS(pgid.GetName()));
                                        else
                                            pin_buff.sprintf("%s, %s", EV_NS(pin_buff.getString()), EV_NS(pgid.GetName()));
                                    }
                                }
                                if (intersecting_pins.NumPins())
                                {
				    buff.concatSprintf ("Pins %s were found on row %d and row %d of Pin Definition Panel.\n",
							EV_NS(pin_buff.getString()),   // Pin Name
							from_pinModesRow->GetRowIndex(),
							to_pinModesRow->GetRowIndex());
                                }
                                else
                                {
                                    buff.concatSprintf ("Pin %s was found on row %d and row %d of Pin Definition Panel.\n",
							EV_NS(pin_buff.getString()),   // Pin Name
							from_pinModesRow->  GetRowIndex(),
							to_pinModesRow->GetRowIndex());
                                }
				if (num_errors > max_num_errors)
				{
                                    buff.concatSprintf ("...\n");
				    break;
				}
                            }   // if (hasIntersection )
                        }   // if (to_pinId.Valid()
                    }   // if (to_pinModesRow != NULL)
                }  // for to_row
            }  // if from_row_name
        } // if (pinModesRow
	if (num_errors > max_num_errors)
	    break;
    }   // for  row

    if (num_errors != 0)
    {
	tr_error_handler (ERR_ADVISORY, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff.getString());
        // set EV_TS_RESOLVE_ERROR status on parent 
        SetStatus (EVPinMode_RESOLVE_ERROR);
    }
    else 
    {
        ResetStatus (EVPinMode_RESOLVE_ERROR);
    }
}


/* ***************************************************************************** */

void EVM_PinModes::
DebugDump (FILE *fout, unsigned int indent, const char *) const
{
    fprintf (fout, "%sDebugDump of EVM_PinModes %s\n", EV_NS(Indent (indent)), EV_NS(Id ()));
    int MaxIndex = Rows.LargestDefined ();
    fprintf (fout, "%sStatus = 0x%X, Parent = %s, NumRows = %d, DigitalOptions = 0x%08x\n", EV_NS(Indent (indent + 1)), (int) GetStatus (), Parent.dref () ? EV_NS(((BaseSymbol*)Parent.dref ()) -> GetName ()) : "None", MaxIndex + 1, DigitalOptions);
    for ( int num = 0; num <= MaxIndex; num++ ) {
	const EVM_PinModesRow *row = GetRow (num);
	if ( row != NULL ) {
	    fprintf (fout, "%sRows[%2d] : ", EV_NS(Indent (indent + 2)), num);
	    row -> DebugDump (fout, indent + 3);
	}
    }
}

/* ***************************************************************************** */

const char * EVM_PinModes::
GetCacheEntry(int cacheIndex, int columnIndex)
{
    return DeletedRowCache[cacheIndex][columnIndex];
}

/* ***************************************************************************** */

// Check to see whether all cache entries for each pin within a pingroup have the same
// values.
bool EVM_PinModes::
CacheValuesAreHomogeneous ( EV_Pgid pinId, int column )
{
    // only a single pin, it's homogeneous by definition
    if (pinId.IsPin())
        return true;

    // iterate over all columns
    if (column == EV_PM_BUSPIN) return false; // Buspin is always unique
    // iterate over each pin in the pingroup
    EV_String cacheEntry0;
    for (int index = 0; index < pinId.NumPins(); index++ )
    {
        int cacheIndex = (int)pinId.GetPin(index);
        // store the first pin's cache entry
        if (index == 0)
        {
            cacheEntry0 = DeletedRowCache[cacheIndex][column];
        }
        // if this pin's entry doesn't match the first one, we're done
        else
        {
            EV_String cacheEntryN = DeletedRowCache[cacheIndex][column];
            if (cacheEntry0 != cacheEntryN)
            {
                TR_DEBUG4(PSEQ_SUPPORT, BIT_0, 0, "pgid %d, column %d %s!=%s\n", (int)pinId, column, DeletedRowCache[cacheIndex][column], (const char *)cacheEntry0);
                return false;
            }
        }
    }
    return true;
}

/* ***************************************************************************** */

void EVM_PinModes::
PutRowInCache(EVM_PinModesRow *row)
{
    int cacheIndex = -1;

    if (row == NULL)
        return;
    
    EV_Pgid pinId = row->GetPgid();
    if (!pinId.Valid())
        return;
    cacheIndex = (int)pinId;

    // We have a single pin to add to the cache. Copy it into the cache
    if (pinId.IsPin())
    {
       bool flag = false;
       //
       // copy row contents into cache
        for (int columnIndex = EV_PM_FIRST; columnIndex < EV_PM_LAST; columnIndex++)
        {
            bool cellDefined = (row->GetCellStatus((evPM_pin_modes_col)columnIndex) & EV_PS_CELL_USER_DEFINED) ? true : false;
            if (cellDefined)
            {
                if (flag == false) 
                {
                    TR_DEBUG1(PSEQ_SUPPORT, BIT_0, 0, "storing idx %d ", cacheIndex);
                    flag = true;
                }
                DeletedRowCache.Submit(cacheIndex, columnIndex, row->GetCellChar((evPM_pin_modes_col)columnIndex));
            }
            else
                DeletedRowCache.Clear(cacheIndex, columnIndex);

        }
        if (flag)
            TR_DEBUG0(PSEQ_SUPPORT, BIT_0, 0, "\n");
    }
    else // We have a group of pins to add to the cache. Copy them in one at a time
    {
        TR_DEBUG1(PSEQ_SUPPORT, BIT_0, 0, "storing group %d in cache\n", (int)pinId);
        for (int pinIndex = 0; pinIndex < pinId.NumPins(); pinIndex++)
        {
            EV_Pgid subPin = pinId.GetPin(pinIndex);
            int rowIdx = 0, subRowIdx = 0;
            const EVM_PinModesRow *childRow = FindSubRow (subPin, rowIdx, subRowIdx, true);
            cacheIndex = (int)subPin;
            //
            // copy row contents into cache
            bool flag = false;
            for (int columnIndex = EV_PM_FIRST; columnIndex < EV_PM_LAST; columnIndex++)
            {
                if (columnIndex == EV_PM_BUSPIN) continue;
                bool rowDefined = (row->GetCellStatus((evPM_pin_modes_col)columnIndex) & EV_PS_CELL_USER_DEFINED) ? true : false;
                bool childRowDefined = (childRow->GetCellStatus((evPM_pin_modes_col)columnIndex) & EV_PS_CELL_USER_DEFINED) ? true : false;
                if (rowDefined || childRowDefined)
                {
                    EV_String cell = childRow->GetCellChar((evPM_pin_modes_col)columnIndex);
                    DeletedRowCache.Submit(cacheIndex, columnIndex, cell);
                    if (flag == false) 
                    {
                        TR_DEBUG1(PSEQ_SUPPORT, BIT_0, 0, "storing idx %d ", cacheIndex);
                        flag = true;
                    }
                    TR_DEBUG2(PSEQ_SUPPORT, BIT_0, 0, "[%d]=%s ", columnIndex, (const char *)cell);
                }
                else
                    DeletedRowCache.Clear(cacheIndex, columnIndex);

            }
            if (flag)
            {
                TR_DEBUG0(PSEQ_SUPPORT, BIT_0, 0, "\n");
            }
        }
    }
}

/* ***************************************************************************** */

EVp_DigitalOptions EVM_PinModes::
GetDigitalOptions () const
{
    if (ObjStatus & EVPinMode_DigitalOptionsDirty) {
	EVM_PinModes *non_const_this = (EVM_PinModes *)this;
	non_const_this -> UpdateDigitalOptions ();
    } // if (ObjStatus & EVPinMode_DigitalOptionsDirty)
    return (DigitalOptions);
} // EVM_PinModes::GetDigitalOptions ()

/* ***************************************************************************** */

void EVM_PinModes::
UpdateDigitalOptions ()
{
    if (ObjStatus & EVPinMode_DigitalOptionsDirty) {
	DigitalOptions = EVp_OptionsVirgin;
	int num_rows = NumRows ();
	for (int row = 0; row < num_rows; row++) {
	    const EVM_PinModesRow *PinModesRow = GetRow (row);
	    if (PinModesRow != NULL) {

		/* Termination mode options */
		evPM_pin_termination_t termination = PinModesRow -> GetTermination ();
		switch (termination) {
		    case EVPM_TerminationVTT:
			DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionVTT);
			break;
		    case EVPM_TerminationHVTT:
			DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionHVTT);
			break;
		    case EVPM_TerminationRLV:
		        DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_ResistiveLoad);
			break;
            case EVPM_TerminationActiveLoad:
                DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionLoad);
			break;
		    default:
			break;
		} // switch (termination)

		/* Differential mode options */
		evPM_pin_diff_t diff = PinModesRow -> GetDiff ();
		switch (diff) {
		    case EVPM_DiffNorm:
			break;
		    case EVPM_DiffIn:
		    case EVPM_DiffOut:
		    case EVPM_DiffBidirect:
			DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_Differential);
			break;
		    default:
			break;
		} // switch (diff)

		/* ClockSource mode options */
		evPM_pin_clock_source clk_src = PinModesRow -> GetClockSource ();
                if (clk_src == EVPM_C0_FreeRun || clk_src == EVPM_C0_Slave)
                     DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_C0SyncClock | EVp_DO_AnySyncClock);

                if (clk_src == EVPM_C1_FreeRun || clk_src == EVPM_C1_Slave)
                     DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_C1SyncClock | EVp_DO_AnySyncClock);

                if (clk_src == EVPM_C2_FreeRun || clk_src == EVPM_C2_Slave)
                     DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_C2SyncClock | EVp_DO_AnySyncClock);

                if (clk_src == EVPM_C3_FreeRun || clk_src == EVPM_C3_Slave)
                     DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_C3SyncClock | EVp_DO_AnySyncClock);

                if (clk_src == EVPM_C0_FreeRun || clk_src == EVPM_C1_FreeRun || 
                    clk_src == EVPM_C2_FreeRun || clk_src == EVPM_C3_FreeRun)
                    DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_FreeRunSyncClock);

		// Also visit the SubRows and collect its DigitalOptions as well
		int num_subrows = PinModesRow -> NumSubRows ();
		for (int sub_row = 0; sub_row < num_subrows; sub_row++) {
		    const EVM_PinModesRow *PinModesSubRow = PinModesRow -> GetSubRow (sub_row);
		    if (PinModesSubRow != NULL) {
			/* Termination mode options */
			evPM_pin_termination_t termination2 = PinModesSubRow -> GetTermination ();
			switch (termination2) {
			    case EVPM_TerminationVTT:
				DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionVTT);
				break;
			    case EVPM_TerminationHVTT:
				DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionHVTT);
				break;
			    case EVPM_TerminationRLV:
			        DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_ResistiveLoad);
				break;
			    case EVPM_TerminationActiveLoad:
                    DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionLoad);
				break;
			    default:
				break;
			} // switch (termination)

			/* Differential mode options */
			evPM_pin_diff_t diff2 = PinModesSubRow -> GetDiff ();
			switch (diff2) {
			    case EVPM_DiffNorm:
				break;
			    case EVPM_DiffIn:
			    case EVPM_DiffOut:
			    case EVPM_DiffBidirect:
				DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_Differential);
				break;
			    default:
				break;
			} // switch (diff)

                        /* ClockSource mode options */
                         evPM_pin_clock_source clk_src = PinModesSubRow -> GetClockSource ();
                         if (clk_src != EVPM_T0_Clock)
                             DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_AnySyncClock);

                         if (clk_src == EVPM_C0_FreeRun || clk_src == EVPM_C1_FreeRun || 
                             clk_src == EVPM_C2_FreeRun || clk_src == EVPM_C3_FreeRun)
                             DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_DO_FreeRunSyncClock);
		    } // if (PinModesSubRow != NULL)
		} // for (int sub_row = 0; ...)
	    } // if (PinModesRow != NULL)
	} // for (int row = 0; ...)
	DigitalOptions = (EVp_DigitalOptions)(DigitalOptions | EVp_OptionsValid);
	ResetStatus (EVPinMode_DigitalOptionsDirty);
    } // if (ObjStatus & EVPinMode_DigitalOptionsDirty)
} // EVM_PinModes::UpdateDigitalOptions ()


/* ***************************************************************************** */
bool EVM_PinModes::GetInstrModeArray(int rowIdx, int subrowIdx, PMStrArray &modes) const
{
    const EVM_PinModesRow *row = GetRow(rowIdx, subrowIdx);
    if (row) {
        row->GetInstrModeArray(modes);
        return true;
    }

    return false;
}

/* ***************************************************************************** */
bool EVM_PinModes::GetInstrModeFieldTooltips(PMStrArray &tooltips) const
{
    tooltips.clear();

    bool hasTooltip = false;
    int  numTPModes = EV_CURTP->GetNumInstrumentModes();
    for (int idx = 0; idx < numTPModes; ++idx) {
        const UTL_InstrumentMode *instrMode = EV_CURTP->GetInstrumentMode(idx);
        const char               *tip       = (instrMode ? instrMode->GetFieldTooltip() : 0);
        if (!hasTooltip && tip && *tip)
            hasTooltip = true;

        tooltips.push_back(tip);
    }

    if (hasTooltip)
        return true;

    tooltips.clear();
    return false;
}

/* ***************************************************************************** */
bool EVM_PinModes::GetInstrModeValOptions(int modeIdx, PMStrArray &options) const
{
    options.clear();

    const UTL_InstrumentMode *instrMode = EV_CURTP->GetInstrumentMode(modeIdx);
    if (!instrMode) // invalid mode index
        return false;

    int num = instrMode->GetNumValOptions();
    for (int idx = 0; idx < num; ++idx)
        options.push_back(instrMode->GetValOption(idx));

    return true;
}

/* ***************************************************************************** */
bool EVM_PinModes::GetInstrModeValTooltips(int modeIdx, PMStrArray &tooltips) const
{
    tooltips.clear();

    const UTL_InstrumentMode *instrMode = EV_CURTP->GetInstrumentMode(modeIdx);
    if (!instrMode) // invalid mode index
        return false;

    int num = instrMode->GetNumValTooltips();
    for (int idx = 0; idx < num; ++idx)
        tooltips.push_back(instrMode->GetValTooltip(idx));

    return true;
}
