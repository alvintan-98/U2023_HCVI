   /******************************************************************************
   *    DPROInterface.cxx
   *    Exec lib interface to DPRO TMS.
   *
   *    09-18-2001  yux   Added DSP capture(3GL+ mode) pins in 'select' and 'prepare'
   *    12-16-2002  vas   Digital pin expansion above 1024 (SPR LTXun23525)
   ***************************************************************************** */

#include <TestProg_TRIL.hxx>
#include <TestProg_Stage3.hxx>
#include <Device.hxx>
#include <tms/TMSTransport.hxx>
#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMS_FunctionPackets.hxx>
#include <tms/DPRO_Interface.hxx>
#include <RunTimeData.hxx>
#include <evc_RunTime.hxx>
#include <alloca.h>
#include <user_config.h>
#include <tester_struct.h>
#include <include/ltx_std.h>
#include <rtus_stubs.h>
#include <include/sock_ipc.hxx>
#include <include/ipc_msg.hxx>
#include <mtplib/evx_typedefs.hxx>
#include <include/symbol_defs.h> //for ST_PIN and ST_PIN_GROUP
#include <include/dpro_stmts.h> //for some constants

#include <mtplib/mtp_endian.hxx>	//	network byte ordering macros	( used for doubles - 8 bytes )
#include "UTLErrorHandler.hxx"
//	#define DEBUG_MSG
//	#define DEBUG_MSG_1
//	#define DEBUG_ALL_DATA
//	#define DEBUG_STRUCTS
//	#define DEBUG_MSG_VARS
//	#define DEBUG_MSG_STATUS
//	#define DEBUG_PACKET
//	#define DEBUG_PACKET_1
//	#define SHOW_LOCS

/* ***************************************************************************** */
/* ***************************************************************************** */
#include <TIPattern.hxx>


#define MAX_CPM_BUF 1024
#define MAX_SEQS    1024

static	const char *obsoleteWarningMsg = "\t===>>> Interface Not Supported for Linux - Use DPRO4 Compatible Syntax <<<===";

boolean add_seq_to_list(LWORD **slistptr, LWORD &max, LWORD &cursize, LWORD seq);
boolean seq_found(LWORD *slist, LWORD cursize, LWORD seq);


static ev_DSP_Rcv_status ev_DSP_Rcv_set_capture_local(int pgid, const char *captureName,
                                                      int sampleSize, const
                                                      char *calcName, boolean
                                                      histogram, int wordSize,
                                                      evS_DigOrientation orientation);


inline int evd_GetChan (int dpchan)     
{ 
    return (dpchan >> ((EVd_DPL_SITES_PER_SET + EVd_DPL_SETS_PER_CHAN) / 2) & (EVd_DPL_CHAN_PER_BOARD - 1));
} 

inline int evd_GetSet (int dpchan)
{
    return (dpchan >> (EVd_DPL_SITES_PER_SET / 2) & (EVd_DPL_SETS_PER_CHAN - 1));
}

inline int evd_GetSite (int dpchan)
{
    return (dpchan & (EVd_DPL_SITES_PER_SET - 1));
};

static int EV_GetPatLoc (int Plid) {
    EV_Plid plid = Plid;
    const char *pat_name = plid.PatObjName ();
    if( pat_name != NULL ) {
        EVO_TIPattern *pat = (EVO_TIPattern *) TR_FindSymbol (pat_name, EV_TI_PATTERN);
        if( pat != NULL ) {
            return pat -> GetPhysicalAddr () + plid.Vector ();
        }
    }
    return -1;
}


static int EV_GetPatLocDvmSupp(int Plid, boolean dvm_mode)
    {
        EV_Plid plid = Plid;
        const char *pat_name = plid.PatObjName ();
        if( pat_name != NULL )
        {
                EVO_TIPattern *pat = (EVO_TIPattern *) TR_FindSymbol (pat_name, EV_TI_PATTERN);
                if( pat != NULL )
            {
            int dvm_vector = plid.Vector()/2;
            int pat_loc = pat->GetPhysicalAddr() + ((dvm_mode)? dvm_vector : plid.Vector());
//            fprintf(stdout, "GetPatLoc():  phys addr: 0x%04x   orig vector: 0x%04x    dvm vector: 0x%04x\n",
//                    pat->GetPhysicalAddr(), plid.Vector(), dvm_vector);
//             fprintf(stdout, "   dvm_mode: %d    pat_loc: 0x%x\n", dvm_mode, pat_loc);
                        return pat_loc;
            }
        }
        return -1;
    }


static PatternLV *eve_GetPatternLV (int lid_id, int &offset, EVP_ExecutionMode &mode)
{
    EV_Plid plid = lid_id;
    const char *pat_name = plid.PatObjName ();
    if (pat_name != NULL) {
        EVO_TIPattern *pat = (EVO_TIPattern *) TR_FindSymbol (pat_name, EV_TI_PATTERN);
        if (pat != NULL) {
        offset = plid.Vector ();
        mode = pat -> GetPatternType ().GetDataRatio ();
            return pat -> GetLoadVariation ();
        }
    }
    return NULL;
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ev_DPROIntf class */

ev_DPROIntf::
ev_DPROIntf ()
  : BaseSharedObject (), DPROExpr (BASE_SHARED_SHMINFO),
    TestConfigs (BASE_SHARED_SHMINFO), BitMask (0), ResultLoc (-1),
    ActiveFNCol (-1), ActiveThread (-1), LastActiveSites (0), PendingErrorLevel (0),
    PendingErrorCode (0), ErrorString (), LoadCalcPending (TRUE)
{
    memset (Configured, char (0), sizeof (Configured));
    memset (SocketInfo, char (0), sizeof (SocketInfo));
}

ev_DPROIntf::
~ev_DPROIntf ()
{
}

void ev_DPROIntf::
SetConfig (int dpro_num, int available)
{
    if (ValidDPRONum (dpro_num)) {
		if (available > 0) {
			Configured[dpro_num] = available;
			BitMask |= (1 << dpro_num);
			TR_DEBUG1 (DPRO_SUPPORT, BIT_16, 0, "Adding DPRO %d to config", dpro_num);
    }
    else {
        Configured[dpro_num] = 0;
        BitMask &= ~(1 << dpro_num);
		}
    }
}

void ev_DPROIntf::
SetSocketInfo (int dpro_num, unsigned int info)
{
    if (ValidDPRONum (dpro_num)) {
		SocketInfo[dpro_num] = info;
    }
}

unsigned int ev_DPROIntf::
GetSocketInfo (int dpro_num) const
{
    if (ValidDPRONum (dpro_num))
		return SocketInfo[dpro_num];
    return 0;
}

int ev_DPROIntf::
LookupSocketInfo (unsigned int info) const
{
    for (int ii = 0; ii < EV_MAX_DPRO; ii++)
	{
		if (SocketInfo[ii] == info)
			return ii;
	}
    return -1;
}

/* ***************************************************************************** */
/* ETIC support services */

void ev_DPROIntf::
SetLoadedSites (const ev_SiteInfo &sites)
{
    // Trigger configuration of DPRO
    config_DPRO(2);

    // Create a new context in DPRO
    NewContext();

    if (BitMask != 0) {
        TR_DEBUG1 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::SetLoadedSites (0x%04X)", *((int *) &sites));
        evt_TMSActionPacket ActPkt;
    ev_SiteInfo temp = sites;
    ActPkt.Add (evt_TMS_SetLoadedSitesFPacket (temp));
    ActPkt.Send (BitMask);

    /* set loaded sites for local Calc library (quick syntax check) */
    LWORD sites_mask = 0;
    temp.GetSiteBitMask( sites_mask );
    SetLoadedSitesWr( sites_mask );
    }
}

void ev_DPROIntf::
SetActiveSites (const ev_SiteInfo &sites)
{
    if (BitMask != 0) {
    LWORD site_word = 0;
    ((ev_SiteInfo *) &sites) -> GetSiteBitMask (site_word);
    if (LastActiveSites != (int) site_word) {
            TR_DEBUG2 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::SetActiveSites (0x%04X) 0x%04X", site_word, LastActiveSites);
            evt_TMSActionPacket ActPkt;
        ev_SiteInfo temp = sites;
        ActPkt.Add (evt_TMS_SetActiveSitesFPacket (temp));
        ActPkt.Send (BitMask);
        LastActiveSites = (int) site_word;

        /* set active sites for local Calc library (quick syntax check) */
        SetActiveSitesWr( site_word );
    }
    }
}

void ev_DPROIntf::
NewContext(void) {
    TR_DEBUG0 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::NewContext ()");
    evt_TMSActionPacket ActPkt;
    ActPkt.Add( evt_TMS_NewContextFPacket( tr_sp->tcid, tr_sp->test_head ) );
    ActPkt.Add( evt_TMS_SetContextFPacket( tr_sp->tcid ) );
    ActPkt.Send (BitMask);
}

void ev_DPROIntf::
SetContext(void) {
    TR_DEBUG0 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::SetContext ()");
    evt_TMSActionPacket ActPkt;
    ActPkt.Add( evt_TMS_SetContextFPacket( tr_sp->tcid ) );
    ActPkt.Send (BitMask);
}

void ev_DPROIntf::
DeleteContext(void) {
    TR_DEBUG0 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::DeleteContext ()");
    evt_TMSActionPacket ActPkt;
    ActPkt.Add( evt_TMS_DeleteContextFPacket( tr_sp->tcid ) );
    ActPkt.Send (BitMask);
}

void ev_DPROIntf::
ClearPattern (int start, int num_vecs, int Pid)
{
    TR_DEBUG3 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::ClearPattern (%d, %d, %d)", start, num_vecs, Pid);
    if (BitMask != 0) {
        evt_TMSActionPacket ActPkt;
    if (Pid > 0)
        ActPkt.Add (evt_DPRO_CreateReloadFPacket (Pid, start, num_vecs, TRUE));
        ActPkt.Add (evt_DPRO_FillPatternFPacket (start, num_vecs, NoAction, 0));
    ActPkt.Send (BitMask);
    }
}

void ev_DPROIntf::
LoadPattern (const evs_digital_capture_cache &, int )
{
    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, obsoleteWarningMsg );
	return;
}


void ev_DPROIntf::
ResetError ()
{
    PendingErrorLevel = TMS_EL_None;
    ErrorString.strcpy("", BASE_SHARED_SHMINFO);
}

void ev_DPROIntf::
SubmitError (int level, int code, const char *str)
{
    if ((PendingErrorLevel == TMS_EL_None) && (level != TMS_EL_None)) {
    TR_DEBUG3 (DPRO_SUPPORT, BIT_8, 0, "SubmitError (%d, %d, %s)", level, code, EV_NS (str));
        PendingErrorLevel = level;
        PendingErrorCode = code;
//         if (ErrorString.dref ())
//         ErrorString.free ();
        if (str != NULL) {
        int len = strlen (str);
        if ((len > 0) && (len < 10000)) {       /* Let's not deal with anything larger than this */
            ErrorString.strcpy(str, BASE_SHARED_SHMINFO);
        }
    }
    }
}

void evt_ReportError (evt_ErrorLevel level, evt_ErrorCode code, const char *str)
{
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    DPRO.SubmitError (level, code, str);
}

static void evt_DupErrorStr (char *buff, int buff_size, const char *str)
{
    tr_assert (buff != NULL);
    if (str != NULL) {
    int len = strlen (str);
    if (len > buff_size)
        len = buff_size - 1;
    strncpy (buff, str, len);
    buff[len] = '\0';
    }
    else
    buff[0] = '\0';
}

static evt_TMSActionPacket *ev_CachedSetups = NULL;

void ev_DPROIntf::
ReloadSetup (int LoadHandle)
{
    TR_DEBUG1 (DPRO_SUPPORT, BIT_16, 0, "ev_DPROIntf::ReloadSetup (%d)", LoadHandle);

    if (BitMask != 0) {
        evt_TMSActionPacket ActPkt;
    ActPkt.Add (evt_TMS_SetActiveSitesFPacket (EV_CURTP -> GetActiveSites ()));
        ActPkt.Add (evt_DPRO_ReloadSetupFPacket (LoadHandle));
        ActPkt.Send (BitMask);
    }
}

boolean ev_DPROIntf::
ExecCalc (const EV_Pgid &, const char *)
    {
    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, obsoleteWarningMsg );
	return FALSE;
	}

boolean ev_DPROIntf::
CheckSetVarError (boolean status)
{
    if ((PendingErrorLevel != TMS_EL_None) && status) {
    char buff1[512];
    sprintf (buff1, " error on Test %s, column %d:",
        EV_NS (ev_RunTime.GetTestName ()), ev_RunTime.GetTMColumn ());
    const char *err_str =  ErrorString.GetString();
    if ((err_str != NULL) && ( (PendingErrorCode == TMS_EC_Data) || (PendingErrorCode == TMS_EC_Compile ) ))
        tr_error_handler (CONTINUE, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, err_str);
    else
        tr_error_handler (CONTINUE, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, "Unknown fault.");
    ResetError();
    return FALSE;
    }
    return status;
}

boolean ev_DPROIntf::
SetVariable (const EV_Pgid &pins, const char *VarName, int Data)
{
    boolean status = TRUE;
    int mask = internal_GetInstanceMap(pins);

    if ((mask != 0) && pins.Valid ()) {
        int fncol = ev_RunTime.AllocCurrentFNCol ();
        if ( fncol < 0 )
            {
            char buff1[512];
            sprintf( buff1, "Set variable %s failed, Test %s, column %d:",
                     EV_NS( VarName ), EV_NS( ev_RunTime.GetTestName()), ev_RunTime.GetCurrentFNCol() );
            tr_error_handler ( ERR_ADVISORY, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1 );
            return FALSE;
            }
        char *real_name = internal_GetFullVarName( VarName );

        ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
        ResetError ();
        for (int site = Iter.Start (); Iter.Done () == FALSE && status; site = Iter.Next ()) {
            status = internal_SetVariable(fncol, mask, site, real_name, Data );
        }
    }
    return status;
}

boolean ev_DPROIntf::
SetVariable (const EV_Pgid &pins, const char *VarName, double Data)
{
    boolean status = TRUE;
    int mask = internal_GetInstanceMap(pins);

    if ((mask != 0) && pins.Valid ()) {
        int fncol = ev_RunTime.AllocCurrentFNCol ();
        if ( fncol < 0 )
            {
            char buff1[512];
            sprintf( buff1, "Set variable %s failed, Test %s, column %d:",
                     EV_NS( VarName ), EV_NS( ev_RunTime.GetTestName()), ev_RunTime.GetCurrentFNCol() );
            tr_error_handler ( ERR_ADVISORY, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1 );
            return FALSE;
            }
        char *real_name = internal_GetFullVarName( VarName );
    
        ResetError ();
        ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
        for (int site = Iter.Start (); Iter.Done () == FALSE && status; site = Iter.Next ()) {
        status = internal_SetVariable( fncol, mask, site, real_name, Data );
    }
    }
    return status;
}

boolean ev_DPROIntf::
SetVariable (const EV_Pgid &pins, const char *VarName, ev_ArrayId &Data)
{
    boolean status = TRUE;
    int mask = internal_GetInstanceMap(pins);

    if ((mask != 0) && pins.Valid () && Data.IsValid ())
        {
        int fncol = ev_RunTime.AllocCurrentFNCol ();
        if ( fncol < 0 )
            {
            char buff1[512];
            sprintf( buff1, "Set variable %s failed, Test %s, column %d:",
                     EV_NS( VarName ), EV_NS( ev_RunTime.GetTestName()), ev_RunTime.GetCurrentFNCol() );
            tr_error_handler ( ERR_ADVISORY, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1 );
            return FALSE;
            }
        char *real_name = internal_GetFullVarName( VarName );

        ResetError ();
        int NumData = Data.GetNumPoints (); 
        if (NumData > 0)
            {
            ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
            if (Data.HasIntegerData ()) {
            for (int site = Iter.Start (); Iter.Done () == FALSE && status; site = Iter.Next ())
                {
                status = internal_SetVariable( fncol, mask, site, (const char *)real_name, NumData, Data.GetConstIntArray(site));
                }
            }
            else
                {
                for (int site = Iter.Start (); Iter.Done () == FALSE && status; site = Iter.Next ())
                    {
                    status = internal_SetVariable(fncol, mask, site, (const char *)real_name, NumData, Data.GetConstFloatArray(site) );
                    }
                }
            }
        }
    return status;
}

boolean ev_DPROIntf::
SetMultiValuedVariable (const EV_Pgid &pins, const char *VarName, Expr &value)
{
    boolean status = TRUE;
    int mask = internal_GetInstanceMap(pins);

    if( mask && pins.Valid() ) {
    int fncol = ev_RunTime.AllocCurrentFNCol();
    if ( fncol < 0 )
        {
        char buff1[512];
        sprintf( buff1, "Set variable %s failed, Test %s, column %d:",
                 EV_NS( VarName ), EV_NS( ev_RunTime.GetTestName()), ev_RunTime.GetCurrentFNCol() );
        tr_error_handler ( ERR_ADVISORY, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff1 );
        return FALSE;
        }
    char *real_name = internal_GetFullVarName( VarName );

    const ExprType &etype = value.GetExprTypeEvaluate();
    switch( etype.GetType() ) {
        case EXPR_REAL:
        case EXPR_ANY_REAL:
        case EXPR_RATIO:
        case EXPR_EXP_RATIO:
        case EXPR_FS_RATIO:
        case EXPR_DB:
        case EXPR_DB_UNKNOWN_REFERENCE:
        {
                    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
            for(int site = Iter.Start(); !Iter.Done() && status; site = Iter.Next() ){
            status = internal_SetVariable(fncol, mask, site, real_name, value.GetValue(site) );
            }
        }
        break;
        case EXPR_BOOLEAN:
        case EXPR_PIN:
        case EXPR_ENUM:
        case EXPR_INTEGER:
        {
            ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
            for(int site = Iter.Start(); !Iter.Done() && status; site = Iter.Next() ){
            status = internal_SetVariable(fncol, mask, site, real_name, value.GetIntValue(site) );
            }
        }
        break;
        case EXPR_PAT_LABEL: 
        {
            ev_SiteIterator Iter (EV_CURTP -> GetActiveSites () );
            EV_Plid lid = value.GetPlid ();
            int loc = EV_GetPatLoc ((int) lid);

            if( loc >= 0 ) {
            for( int site = Iter.Start(); !Iter.Done() && status; site = Iter.Next() )
                status = internal_SetVariable( fncol, mask, site, real_name, value.GetIntValue(site) );
            }
            else {
            status = FALSE;
            }

        }
        break;
        case EXPR_ARRAY:
        {
            const ev_ArrayId &Data = value.GetArrayId();
            int NumData = Data.GetNumPoints();
            if( Data.HasIntegerData() ) {
            ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
            for( int site = Iter.Start(); !Iter.Done() && status; site = Iter.Next() ) {
                status = internal_SetVariable(fncol, mask, site, real_name, NumData,
                              Data.GetConstIntArray(site) );
            }
            }
            else {
            ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
            for( int site = Iter.Start(); !Iter.Done() && status; site = Iter.Next() ) {
                status = internal_SetVariable(fncol, mask, site, real_name, NumData,
                              Data.GetConstFloatArray(site) );
            }
            }
        }
        break;
        case EXPR_SHMPTR:
        case EXPR_STRING:
        case EXPR_NONE:
        case EXPR_ANY:
        default:
        status = FALSE;
        break;
    }
    }

    return status;
}

Expr &ev_DPROIntf::
GetVariable (const EV_Pgid &, const char *)
{
    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, "\tGetVariable()", obsoleteWarningMsg );
    Expr *ee = AllocExpr (NullFloat);
    tr_assert (ee != NULL);
    return *ee;
}

void evt_GetVariableReply (int site, evt_TMS_VariableType type, void *data, int data_len)
    {
#ifdef  DEBUG_MSG_1
    fprintf(stdout, " In DPROInterface.ccc : evt_GetVariableReply called: site: %d  len: %d : dataType %x\n", site, data_len, type);
#endif
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    switch (type) {
        case VTYPE_Integer: {
        tr_assert ((site > 0) && (site <= ev_MaxSite));
        tr_assert (data_len > 0);
            DPRO.SetResultIndex (ev_DPROIntf::RetInt);
        Expr *ee = DPRO.AllocExpr (ev_DPROIntf::RetInt);
        tr_assert (ee != NULL);
		if ( ! tr_sp->hwp_to_hw)
		{
			ee -> Jam (*((int *) data), site);
		}
		else
		{
			int	tempData = ntohl( *((uint *)data) );
			ee -> Jam ( tempData, site);
		}
        TR_DEBUG4 (DPRO_SUPPORT, BIT_16, 0, "GetVariableReply Integer  : site %d, len %d, %d (0x%X)", 
                site, data_len, *((int *) data), *((int *) data));
        }
        break;
        case VTYPE_Float: {
        tr_assert ((site > 0) && (site <= ev_MaxSite));
        tr_assert (data_len > 0);
            DPRO.SetResultIndex (ev_DPROIntf::RetFloat);
        Expr *ee = DPRO.AllocExpr (ev_DPROIntf::RetFloat);
        tr_assert (ee != NULL);
		double val;
		if ( ! tr_sp->hwp_to_hw)
		{
			val = *((float *) data);
		}
		else
		{
			int	tempData = ntohl( *((uint *)data) );
			ee -> Jam ( *((float *)(&tempData)), site);
		}
		ee -> Jam (val, site);
        TR_DEBUG4 (DPRO_SUPPORT, BIT_16, 0, "GetVariableReply Float    : site %d, len %d, %f (%e)", 
                site, data_len, val, val);
        }
        break;
        case VTYPE_Double: {
        tr_assert ((site > 0) && (site <= ev_MaxSite));
        tr_assert (data_len > 0);
            DPRO.SetResultIndex (ev_DPROIntf::RetFloat);
        Expr *ee = DPRO.AllocExpr (ev_DPROIntf::RetFloat);
        tr_assert (ee != NULL);
		if ( ! tr_sp->hwp_to_hw)
		{
			ee -> Jam (*((double *) data), site);
		}
		else
		{
			unsigned long long tempData = SWAP_8_BYTES( *((unsigned long long *)(&data)) );
			ee -> Jam ( *((double *)(&tempData)), site);
		}
        TR_DEBUG4 (DPRO_SUPPORT, BIT_16, 0, "GetVariableReply Double   : site %d, len %d, %f (%e)", 
                site, data_len, *((double *) data), *((double *) data));
        }
        break;
        case VTYPE_ArrayInteger: {
        tr_assert ((site > 0) && (site <= ev_MaxSite));
        tr_assert (data_len > 0);
        DPRO.ReadyArray (ev_DPROIntf::RetIntArray);
            DPRO.SetResultIndex (ev_DPROIntf::RetIntArray);
        Expr *ee = DPRO.AllocExpr (ev_DPROIntf::RetIntArray);
        tr_assert (ee != NULL);
        ev_ArrayId Arr = ee -> GetArrayId ();
        tr_assert (Arr.IsValid ());
        Arr.SetNumPoints (data_len);
        ev_ArrayInt *int_arr = Arr.GetIntArray (site);
        tr_assert (int_arr != NULL);
		if ( ! tr_sp->hwp_to_hw)
		{
			memcpy (int_arr, data, data_len * sizeof (int));
		}
		else
		{
			for ( int idx = 0; idx < data_len; idx++ )
			{
				*( int_arr + idx ) = ntohl( *( ((uint *)data) + idx ) );
			}
		}
        ee -> Jam (Arr, site);
        TR_DEBUG4 (DPRO_SUPPORT, BIT_16, 0, "GetVariableReply IntArr   : site %d, len %d, %d %d ", 
                site, data_len, ((int *)data)[0], ((int *)data)[1]);
        }
        break;
        case VTYPE_ArrayFloat: {
        tr_assert ((site > 0) && (site <= ev_MaxSite));
        tr_assert (data_len > 0);
        DPRO.ReadyArray (ev_DPROIntf::RetFloatArray);
            DPRO.SetResultIndex (ev_DPROIntf::RetFloatArray);
        Expr *ee = DPRO.AllocExpr (ev_DPROIntf::RetFloatArray);
        tr_assert (ee != NULL);
        ev_ArrayId Arr = ee -> GetArrayId ();
        tr_assert (Arr.IsValid ());
        Arr.SetNumPoints (data_len);
        ev_ArrayFloat *f_arr = Arr.GetFloatArray (site);
        tr_assert (f_arr != NULL);
		if ( ! tr_sp->hwp_to_hw)
		{
			memcpy (f_arr, data, data_len * sizeof (float));
		}
		else
		{
			for ( int idx = 0; idx < data_len; idx++ )
			{
				uint tempData = ntohl( *(((uint *)data) + idx ) );
				*( f_arr + idx ) = *((FLOAT *)(&tempData));
			}
		}
        ee -> Jam (Arr, site);
        TR_DEBUG4 (DPRO_SUPPORT, BIT_16, 0, "GetVariableReply FloatArr : site %d, len %d, %f %f ", 
                site, data_len, ((float *)data)[0], ((float *)data)[1]);
        }
        break;
        case VTYPE_ArrayDouble: {
        tr_assert ((site > 0) && (site <= ev_MaxSite));
        tr_assert (data_len > 0);
        DPRO.ReadyArray (ev_DPROIntf::RetFloatArray);
            DPRO.SetResultIndex (ev_DPROIntf::RetFloatArray);
        Expr *ee = DPRO.AllocExpr (ev_DPROIntf::RetFloatArray);
        tr_assert (ee != NULL);
        ev_ArrayId Arr = ee -> GetArrayId ();
        tr_assert (Arr.IsValid ());
        Arr.SetNumPoints (data_len);
        ev_ArrayFloat *f_arr = Arr.GetFloatArray (site);
        tr_assert (f_arr != NULL);
        double *ddata = (double *) data;
		if ( ! tr_sp->hwp_to_hw)
		{
			for (int ii = 0; ii < data_len; ii++)
				f_arr[ii] = (float) ddata[ii];
		}
		else
		{
			for (int ii = 0; ii < data_len; ii++)
			{
				unsigned long long tempData = SWAP_8_BYTES( *((unsigned long long *)&(ddata[ ii ])) );
				f_arr[ii] = (float)(*(double *)(&tempData));
			}
		}
        ee -> Jam (Arr, site);
        TR_DEBUG4 (DPRO_SUPPORT, BIT_16, 0, "GetVariableReply DoubleArr: site %d, len %d, %f %f ", 
                site, data_len, ((double *)data)[0], ((double *)data)[1]);
        }
        break;
        case VTYPE_Invalid:
        case VTYPE_Unknown:
    default:
        DPRO.SetResultIndex (ev_DPROIntf::NullFloat);
        // fprintf(stdout, "GetVariableReply invalid/unknown type!\n");
        break;
    }
}

Expr &ev_DPROIntf::
GetNoValueExpr ()
{
    return *AllocExpr (NullFloat);
}

void ev_DPROIntf::
ReadyArray (int Loc)
{
    if (ResultLoc != -1)
    return;
    switch (Loc) {
        case RetFloatArray: {
        Expr *ee = AllocExpr (Loc);
        ev_ArrayId temp;
        temp.Allocate ((EV_CURTP -> GetLoadedSites ().NumberOfSites () > 1) ? TRUE : FALSE);
        ExprType ftype = EXPR_REAL;
        temp.SetDataType (ftype);
        ExprType dtype = EXPR_INTEGER;
        temp.SetIndexType (dtype);
        ee -> Jam (temp, EV_CURTP -> GetLoadedSites ());
        }
        break;
        case RetIntArray: {
        Expr *ee = AllocExpr (Loc);
        ev_ArrayId temp;
        temp.Allocate ((EV_CURTP -> GetLoadedSites ().NumberOfSites () > 1) ? TRUE : FALSE);
        ExprType dtype = EXPR_INTEGER;
        temp.SetDataType (dtype);
        temp.SetIndexType (dtype);
        ee -> Jam (temp, EV_CURTP -> GetLoadedSites ());
        }
        break;
    default:
        break;
    }
}

Expr *ev_DPROIntf::
AllocExpr (int Loc)
{
    tr_assert (Loc >= 0);
    Expr *ee = DPROExpr[Loc].dref ();
    if (ee == NULL) {
    ee = new(BASE_SHARED_SHMINFO) Expr ();
    DPROExpr[Loc] = *ee;
    switch (Loc) {
            case NullFloat:
            case RetFloat:
        ee -> FixType (EXPR_REAL);
        break;
            case NullInt:
            case RetInt:
        ee -> FixType (EXPR_INTEGER);
        break;
            case NullFloatArray:
            case RetFloatArray:
        ee -> FixType (EXPR_ARRAY);
        break;
            case NullIntArray:
            case RetIntArray:
        ee -> FixType (EXPR_ARRAY);
        break;
            case ExprPool:
        default:
        break;
    }
    }
    return ee;
}

void ev_DPROIntf::
SetResultIndex (int loc)
{
    ResultLoc = loc;
}

Expr *ev_DPROIntf::
GetResultExpr ()
{
    if ((ResultLoc >= 0) && (ResultLoc < DPROExpr.GetSize ()))
    return DPROExpr[ResultLoc].dref ();
    return AllocExpr (NullFloat);
}

void ev_DPROIntf::
EndOfTest ()
{
    ActiveThread = ActiveFNCol = -1;
}

void ev_DPROIntf::
NotifyDirtyCalc ()
{
    LoadCalcPending = TRUE;
}

int ev_DPROIntf::
internal_GetInstanceMap(const EV_Pgid &pgid) {
    int mask = 0;
    EV_Pgid FirstPin = pgid.GetPgid (0);
    tr_assert (FirstPin.Valid ());

    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
    int t_pin = FirstPin.GetTCNum (site);
    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS))
        mask |= (1 << (t_pin / EV_PINS_PER_DPRO));
    }

    return mask & BitMask;
}

boolean ev_DPROIntf::
internal_SetVariable (int , int , int , const char *, int )
{

    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, 
												"internal_SetVariable (int)", obsoleteWarningMsg );
	return FALSE;
}

boolean ev_DPROIntf::
internal_SetVariable(int , int , int , const char *, float )
{

    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, 
							"internal_SetVariable (flt)", obsoleteWarningMsg );
	return FALSE;
}

boolean ev_DPROIntf::
internal_SetVariable(int , int , int , const char *, double )
{

    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, 
							"internal_SetVariable (dbl)", obsoleteWarningMsg );
	return FALSE;
}

boolean ev_DPROIntf::
internal_SetVariable(int , int , int , const char *, int , const ev_ArrayInt *)
{

    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, 
									"internal_SetVariable (int arr)", obsoleteWarningMsg );
	return FALSE;
}

boolean ev_DPROIntf::
internal_SetVariable(int , int , int , const char *, int , const ev_ArrayFloat *)
{

    tr_error_handler (ERR_EVERROR, DPRO_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, 
									"internal_SetVariable (flt arr)", obsoleteWarningMsg );
	return FALSE;
}


char *ev_DPROIntf::
internal_GetFullVarName(const char* VarName)
    {
    static char name_buff[512];

    int fncol = ev_RunTime.AllocCurrentFNCol ();

    char *colon_pos = (char *) strchr( VarName,':' );
    char *left_brkt_pos = (char *) strchr( VarName, '[' );
    boolean global = FALSE;
    if( !left_brkt_pos && colon_pos )
        global=TRUE;
    if( left_brkt_pos )
        {
        if( ( left_brkt_pos - colon_pos ) > 0 )
            global = TRUE;
        }
    if( global )
        {
        strcpy( name_buff, VarName );
        }
    else
        {
        ev_DSPCalcSetup *FNCalc = EV_CURTP -> Stage2 () -> GetDPROSetups ()[fncol].dref ();
        char * modName = FNCalc->GetModuleName();
        sprintf (name_buff, "%s:%s", modName, VarName);
        }

    return name_buff;
    }


/* ***************************************************************************** */

ev_DPROIntf &ev_GetDPROInfo ()
{
    ev_DPROIntfPtr &Sptr = EV_CURTP -> Stage2 () -> GetDPROInfo ();
    ev_DPROIntf *DP = Sptr.dref ();
    if (DP == NULL) {
    DP = new(BASE_SHARED_SHMINFO) ev_DPROIntf ();
    Sptr = *DP;
    }
    return *DP;
}

/* ***************************************************************************** */
/* Services for reading/setting DPRO variables from Cadence */

char     *ev_ExportDPROVarBuffer = NULL; 
int       ev_ExportDPROVarLen = 0;

boolean ev_DPROIntf::
ExportDPROVar(const EV_Pgid &first_pin, const char *varName, int varType,
              LWORD BitMap, int *varLen, int *nrSites,  char **data_buffer)
    {
    //set site info according to bitmap
    ev_SiteInfo site_info;
    site_info.SetSiteBitMask( BitMap );

    //initialize iterator
    ev_SiteIterator Iter( site_info );

    //initialize the pointer and counters
    *varLen = 0;
    *nrSites = 0;
    *data_buffer = NULL;

    ResetError();
    //iterate through all sites in the bitmap
    for( int site = Iter.Start(); !Iter.Done(); site = Iter.Next() )
        {
        int tester_ch = first_pin.GetTCNum( site );
        if( ( tester_ch >= 0 ) && ( tester_ch < MAX_TESTER_PINS ) )
            {
            int dpro_board_mask = 1 << (tester_ch / EV_PINS_PER_DPRO);
            if( dpro_board_mask & BitMask )
                {
                evt_TMSActionPacket ActPkt;
                ActPkt.Add( evt_TMS_ExportVariableFPacket( (char*)varName, site, varType ) );
                ActPkt.Send ( dpro_board_mask );
                //check if everything's OK
                if( PendingErrorLevel == TMS_EL_None )
                    {
                    //check if the *varLen is set
                    if( *varLen == 0 )
                        {
                        *varLen = ev_ExportDPROVarLen;
                        }
                    else
                        {
                        if( *varLen != ev_ExportDPROVarLen )
                            goto err_return;
                        }
                    //the response is in ev_ExportDPROVarBuffer
                    if( ev_ExportDPROVarBuffer )
                        {
                        //realloc data buffer
                        char *tmp = (char*)realloc( *data_buffer, ( *varLen * ( *nrSites + 1 ) ) );
                        if( !tmp ) 
                            goto err_return;
                        //set a new pointer
                        *data_buffer = tmp;
                        //move the pointer to the beginning of the new data area
                        tmp += ( *varLen * *nrSites );
                        memcpy( tmp, ev_ExportDPROVarBuffer, *varLen );
                        (*nrSites) += 1;
                        free( ev_ExportDPROVarBuffer );
                        ev_ExportDPROVarBuffer = NULL;
                        ev_ExportDPROVarLen = 0;
                        }
                    else
                        goto err_return;
                    }

                if( PendingErrorLevel != TMS_EL_None )
                    {
                    char buff1[256];
                    sprintf( buff1, "Test program error - Test %s, column %d: ",
                             EV_NS (ev_RunTime.GetTestName ()), ev_RunTime.GetTMColumn ());
                    char buff2[2304];
                    if (PendingErrorCode == TMS_EC_Data || PendingErrorCode == TMS_EC_Compile )
                        {
                        char err_buf[2048];
                        const char *err_str = ErrorString.GetString();
                        evt_DupErrorStr( err_buf, 2048, err_str );
                        sprintf( buff2, "%s %s", buff1, err_buf );
                        }
                    else
                        sprintf( buff2, "%s Unknown fault.", buff1 );
                    tr_error_handler (CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff2);
                    ResetError();
                    }

                }
            else 
                goto err_return;

            }
        else 
            goto err_return;
        }

    return TRUE;

    err_return:
    *varLen = 0;
    *nrSites = 0;
    if( *data_buffer )
        {
        free( *data_buffer );
        *data_buffer = NULL;
        }
    if( ev_ExportDPROVarBuffer )
        {
        free( ev_ExportDPROVarBuffer );
        ev_ExportDPROVarBuffer = NULL;
        }
    ev_ExportDPROVarLen = 0;

    return FALSE;
    }

boolean ev_DPROIntf::
ImportDPROVar( const EV_Pgid &pin, const char *varName, int varType,
           LWORD BitMap, int multivalue, int varEls, char *data_buffer )
{
    boolean status = TRUE;

    //set site info according to bitmap
    ev_SiteInfo site_info;
    site_info.SetSiteBitMask( BitMap );

    //initialize iterator
    ev_SiteIterator Iter( site_info );

    //calculate variable's length in bytes
    LWORD basic_type = varType & ~( VAR_ARRAY| VAR_VIDX );
    int varLen = varEls * (  ( basic_type == VAR_FVAR ) ? sizeof( FLOAT ) :
                 ( basic_type == VAR_DVAR ) ? sizeof( DOUBLE ) : sizeof( LCOUNT ) );

    evt_TMS_VariableType fp_type = ( ( basic_type == VAR_FVAR ) ? VTYPE_Float :
                         ( basic_type == VAR_DVAR ) ? VTYPE_Double : VTYPE_Integer );
    if( varType & VAR_ARRAY )
    fp_type = (evt_TMS_VariableType)( (int)fp_type | VTYPE_Array );

    char *curr_ptr = data_buffer;

    ResetError();
    //iterate through all sites in the bitmap
    for ( int site = Iter.Start();
      !Iter.Done() && status; 
      site = Iter.Next() ) {
    int tester_ch = pin.GetTCNum( site );
    if( ( tester_ch >= 0 ) && ( tester_ch < MAX_TESTER_PINS ) ) {
        int dpro_board_mask = 1 << ( tester_ch / EV_PINS_PER_DPRO );
        if( dpro_board_mask & BitMask ) {
        evt_TMSActionPacket ActPkt;
        ActPkt.Add( evt_TMS_SetVariableFPacket( (char*)varName, site, fp_type, curr_ptr, varEls ) );
        ActPkt.Send( dpro_board_mask );
        if( PendingErrorLevel != TMS_EL_None ) {
            char buff1[256];
            sprintf( buff1, "Test program error - Test %s, column %d: ",
                 EV_NS (ev_RunTime.GetTestName ()), ev_RunTime.GetTMColumn ());
            char buff2[2304];
            if (PendingErrorCode == TMS_EC_Data || PendingErrorCode == TMS_EC_Compile ) {
            char err_buf[2048];
            const char *err_str = ErrorString.GetString();
            evt_DupErrorStr( err_buf, 2048, err_str );
            sprintf( buff2, "%s %s", buff1, err_buf );
            }
            else
            sprintf( buff2, "%s Unknown fault.", buff1 );
            tr_error_handler (CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff2);
            ResetError();
            status = FALSE;
        }
        if( multivalue )
            curr_ptr += varLen;         
        }
        else
        status = FALSE;
    }
    else
        status = FALSE;
    }
    return status;
}

/* ***************************************************************************** */


/* ***************************************************************************** */
/* Services for DPRO Cache */

void eve_exec_digital_capture (evs_digital_capture_cache &cache)
{
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    DPRO.LoadPattern (cache, -1);
}

void eve_clear_digital_capture (int start, int num_vecs, int pid)
{
    if ((start >= 0) && (num_vecs > 0)) {       /* Pass this onto the DPRO class */
        ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    DPRO.ClearPattern (start, num_vecs, pid);
    }
}

/* ***************************************************************************** */
/* Microflow support */

        // DPRO Lite routines

boolean EVe_DSPCapture(evc_Pgid &pins, 
                       const char *capture_name, 
                       int samples, 
                       evc_ArrayId &strobe_locations, 
                       int end_location, 
                       const char *calculation_ref)
    {
    return EVe_DSPCapture(pins, -1, capture_name, samples, strobe_locations, end_location,
                          evS_LSBFirst, calculation_ref);
    }


boolean EVe_DSPCapture(evc_Pgid &pins, 
                       int number_bits,
                       const char *capture_name, 
                       int samples, 
                       evc_ArrayId &strobe_locations, 
                       int end_location, 
                       evS_DigOrientation orientation,
                       const char *calculation_ref)
    {
    ev_ArrayId *stbs = ev_ArrayId::Translate (strobe_locations);
    if (stbs == NULL)
        return FALSE;
    int offset = 0;
    EVP_ExecutionMode mode = EVP_ExecuteNormal;
    PatternLV *pat = eve_GetPatternLV (end_location, offset, mode);
    if (pat == NULL)
        return FALSE;

    evs_digital_capture_cache cache(pins, number_bits, samples, capture_name, end_location,
                                     orientation, *stbs, calculation_ref, mode);
    ev_Submit_DigitalCapture(*pat, offset, cache);
    
    return TRUE;
    }


boolean EVe_DSPHistogram(evc_Pgid &pins, 
                         const char *histogram_name, 
                         int samples, 
                         evc_ArrayId &strobe_locations, 
                         evc_ArrayId &bank_sw_locations,
                         int end_location, 
                         const char *calculation_ref)
    {
    return EVe_DSPHistogram(pins, -1, histogram_name, samples, strobe_locations, bank_sw_locations,
                            end_location, evS_LSBFirst, calculation_ref);
    }


boolean EVe_DSPHistogram(evc_Pgid &pins, 
                         int number_bits,
                         const char *histogram_name, 
                         int samples, 
                         evc_ArrayId &strobe_locations, 
                         evc_ArrayId &bank_sw_locations,
                         int end_location, 
                         evS_DigOrientation orientation,
                         const char *calculation_ref)
    {
    ev_ArrayId *stbs = ev_ArrayId::Translate (strobe_locations);
    if (stbs == NULL)
        return FALSE;
    ev_ArrayId *bksws = ev_ArrayId::Translate (bank_sw_locations);
    if (bksws == NULL)
        return FALSE;
    int offset = 0;
    EVP_ExecutionMode mode = EVP_ExecuteNormal;
    PatternLV *pat = eve_GetPatternLV (end_location, offset, mode);
    if (pat == NULL)
        return FALSE;

    evs_digital_capture_cache cache(pins, number_bits, samples, histogram_name, end_location,
                                    orientation, *stbs, *bksws, calculation_ref, mode);
    ev_Submit_DigitalCapture(*pat, offset, cache);
    
    return TRUE;
    }


boolean EVe_DSPCalculation(evc_Pgid &pins, 
                           const char *calculation_file)
    {
    if (pins.Valid () && (calculation_file != NULL))
        {
        ev_Submit_UserCalc (pins, calculation_file);
        return TRUE;
        }
    return FALSE;
    }


boolean EVe_ExecuteCalc(evc_Pgid &pins,
                        const char *calculation_ref)
    {
    ev_DPROIntf &DPRO = ev_GetDPROInfo();
    return DPRO.ExecCalc (pins, calculation_ref);
    }


/* ***************************************************************************** */
        // DSP Receive routines (3GL+)

static ev_DSP_Rcv_status retStatus = EV_DSP_RCV_SUCCESS;

static char RetStatusBuff[ 512 ];
static char *errBuff = RetStatusBuff;

void ClearReturnStatus( void )
{
    retStatus = EV_DSP_RCV_SUCCESS;
    memset( RetStatusBuff, 0, sizeof( RetStatusBuff ) );
}

void GetReturnStatus( evt_TMSActionPacket &, evt_TMSFunctionPacket *tmsfp )
    {
    DataHeader3GLP *pPkt = (DataHeader3GLP *)(((char*)tmsfp) + sizeof(void*));
    int  pktLgth;
    char *pRetMsg  = NULL;

#ifdef  DEBUG_PACKET
    printf( "\n          ##########################################\n" );
#endif

    if ( NULL == tmsfp )
        {
        //printf( "   NULL DATA PACKET !!\n" );
        return;
        }

    int  pktClass = pPkt->packetClass;
    int  funcNum  = pPkt->function;
    int  siteInfo = pPkt->siteInfo;
    int  status   = pPkt->status;
    int  msgLgth  = pPkt->msgLength;
    char *pMsg    = (((char*)tmsfp) + sizeof(void*)) + DataHdr3GLPSz;
    pktLgth = msgLgth + DataHdr3GLPSz;

#ifdef DEBUG_PACKET
    printf ( "          Pkt %d : function %d : len %d : site %x : status %d\n", 
             pktClass, funcNum, pktLgth, siteInfo, status );
#endif
#ifdef  DEBUG_PACKET_1
    char *pHere = (((char*)tmsfp) + sizeof(void*));
    int  msgSize = ( pktLgth > 40 ) ? 40 : pktLgth;
    int idx = 0;
    for ( idx = 0; idx < msgSize; idx++, pHere++ )
        {
        printf( "   idx %2d :  %3d  %3x  %c\n", idx, *pHere, *pHere, isprint( *pHere ) ? *pHere : '-' );
        }
#endif
    if ( 0 == retStatus )       // only update status if no prior error recorded
        {
        retStatus = (ev_DSP_Rcv_status)status;
        if ( retStatus != EV_DSP_RCV_SUCCESS )
            {
            pRetMsg   = pMsg;
            strcpy( RetStatusBuff, pRetMsg );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_3_STR", 0,
                               __FILE__, __LINE__,
                               "Error status returned from DSP Receive(dpro) driver:\n",
                               ev_DSP_Rcv_status_msg(retStatus),
                               RetStatusBuff );
            }
        }
#ifdef DEBUG_MSG_STATUS
    printf( "    Function %2d Status %2d : '%s'\n", funcNum, status, EV_NS( pRetMsg ) );
#endif
    }


void WaitReturnStatus( evt_TMSActionPacket &, evt_TMSFunctionPacket *tmsfp )
    {
    DataHeader3GLP *pPkt = (DataHeader3GLP *)(((char*)tmsfp) + sizeof(void*));
    int  pktLgth;
    char *pRetMsg  = NULL;

#ifdef  DEBUG_PACKET
    printf("\n  WaitReturnStatus   ##########################################\n" );
#endif

    if ( NULL == tmsfp )
        {
        printf("   NULL DATA PACKET !!\n" );
        return;
        }

    int  pktClass = pPkt->packetClass;
    int  funcNum  = pPkt->function;
    int  siteInfo = pPkt->siteInfo;
    int  status   = pPkt->status;
    int  msgLgth  = pPkt->msgLength;
    char *pMsg    = (((char*)tmsfp) + sizeof(void*)) + DataHdr3GLPSz;
    pktLgth = msgLgth + DataHdr3GLPSz;

#ifdef DEBUG_PACKET
    printf("          Pkt %d : function %d : len %d : site %x : status %d\n", 
           pktClass, funcNum, pktLgth, siteInfo, status );
#endif
#ifdef  DEBUG_PACKET_1
    char *pHere = (((char*)tmsfp) + sizeof(void*));
    int  msgSize = ( pktLgth > 40 ) ? 40 : pktLgth;
    int idx = 0;
    for ( idx = 0; idx < msgSize; idx++, pHere++ )
        {
        printf( "   idx %2d :  %3d  %3x  %c\n", idx, *pHere, *pHere, isprint( *pHere ) ? *pHere : '-' );
        }
#endif
    if ((funcNum == DSP_Rcv_wait_for_capture) || (funcNum == DSP_Rcv_wait_for_calc))
        {
#ifdef DEBUG_MSG
        fprintf(stdout, "DSP_Rcv_wait_for_capture/calc reply status = \n");
#endif
        if ((status == EV_DSP_RCV_CAPTURE_NOT_DONE) || (status == EV_DSP_RCV_CALC_NOT_DONE))
            {
#ifdef DEBUG_MSG
            fprintf(stdout, ">>>>> capture/calc busy\n");
#endif
            }
        else if ((status == EV_DSP_RCV_CAPTURE_NOT_ACTIVE) || (status == EV_DSP_RCV_CALC_NOT_ACTIVE))
            {
#ifdef DEBUG_MSG
            fprintf(stdout, ">>>>> capture/calc not active on this bank\n");
#endif
            }
        else if (status == EV_DSP_RCV_SUCCESS)
            {
#ifdef DEBUG_MSG
            fprintf(stdout, ">>>>> capture/calc complete\n");
#endif
            }
        else
            {
#ifdef DEBUG_MSG
            fprintf(stdout, ">>>>> other capture/calc error: %d\n", (LWORD)status);
#endif
            if (retStatus == 0)    // report the error if this is the first time seen
                {
                retStatus = (ev_DSP_Rcv_status)status;
                pRetMsg   = pMsg;
                strcpy( RetStatusBuff, pRetMsg );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_3_STR", 0,
                                   __FILE__, __LINE__,
                                   (funcNum == DSP_Rcv_wait_for_capture) ?
                                   "Error waiting for capture to finish:\n" :
                                   "Error waiting for calc to finish:\n",
                                   ev_DSP_Rcv_status_msg(retStatus),
                                   RetStatusBuff );
                }
            }

        if ((status != EV_DSP_RCV_CAPTURE_NOT_ACTIVE) && (status != EV_DSP_RCV_CALC_NOT_ACTIVE))
            {
            retStatus = (ev_DSP_Rcv_status)status;
            //fprintf(stdout, "   *** retStatus = %d\n", retStatus);
            }
        }  // if ((funcNum == DSP_Rcv_wait_for_capture) || (funcNum == DSP_Rcv_wait_for_calc))
    else if ( 0 == retStatus )       // only update status if no prior error recorded
        {
        // this code will never be reached for now because only DSP_Rcv_wait_for_capture and
        // DSP_Rcv_wait_for_calc call this routine, so the above if should always be true.
        // this piece is just here to act like GetReturnStatus if this is called accidentally
        retStatus = (ev_DSP_Rcv_status)status;
        if ( retStatus != EV_DSP_RCV_SUCCESS )
            {
            pRetMsg   = pMsg;
            strcpy( RetStatusBuff, pRetMsg );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, RetStatusBuff );
            }
        }
#ifdef DEBUG_MSG
    printf("    Function %2d Status %2d : '%s'\n", funcNum, status, EV_NS( pRetMsg ) );
#endif
    }


static ev_DSP_Rcv_status UpdatePinGroupPins( int pgid, evt_TMSActionPacket &ActPkt )
{
    EV_Pgid evPgid( pgid );
    int nSites = EV_CURTP->GetLoadedSites().NumberOfSites();
    long  numPins = evPgid.NumPins();
    int   idx;

    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    long  pinStringLen = strlen( pinString ) + 1;       // add one for a pad space

    // want to get to a long word boundary to prevent segmentation fault
    int  longRnd = ( 4 - ( pinStringLen % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
    {
        strcat( pinString, "#" );
    }
    strcat( pinString, "#" );
    pinStringLen = strlen( pinString );         // will have at least one space pad character

    long  pktLgth = DataHdr3GLPSz + pinStringLen + ( 4 * ( nSites * numPins + 2 ) ) + 1;
    char *pTmsMsg = (char *)alloca( pktLgth );
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

    // clear and then load the header
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_set_pin_group_pins;
    pDproAction->siteInfo    = nSites;                          // stick number of sites here
    pDproAction->status      = 0;
    strcpy ( (pTmsMsg + DataHdr3GLPSz), pinString );
    pktLgth = DataHdr3GLPSz + pinStringLen;

    LWORD  *pVal = (LWORD *)(pTmsMsg + pktLgth);        // where data starts, long word boundary

    // send out the Pin Group id
	if ( ! tr_sp->hwp_to_hw)
	{
		*pVal++ = pgid;
	}
	else
	{
		*pVal++ = htonl( pgid );
	}
    pktLgth += 4;

    // send out the number of pins per site
	if ( ! tr_sp->hwp_to_hw)
	{
		*pVal++ = numPins;
	}
	else
	{
		*pVal++ = htonl( numPins );
	}
    pktLgth += 4;

    // send out the physical pins in order by site
    for ( int site = 0; site < nSites; site++ )
    {
        int dpro_num;
        int pin;
        for ( idx = 0; idx < evPgid.NumPins(); idx++ )
        {
            pin = evPgid.GetPgid( idx ).GetTCNum( site + 1 );
            if ( 0 == idx )
            {
                dpro_num = pin / EV_PINS_PER_DPRO;
            }
            else if ( ( pin / EV_PINS_PER_DPRO ) != dpro_num )
            {
                sprintf( errBuff, 
			"Setup DSP Receive capture pin group error:\n Pin Group %s can not span more than one DSP Receive board\n",
					 EV_NS( pinString ) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                return EV_DSP_RCV_BAD_PGID;
            }
			if ( ! tr_sp->hwp_to_hw)
			{
				*pVal++ = pin;
			}
			else
			{
				*pVal++ = htonl( pin );
			}
            pktLgth += 4;
        }
    }
    pDproAction->msgLength = pktLgth - DataHdr3GLPSz;

    ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

    return EV_DSP_RCV_SUCCESS;
}


// ptrs to chains of strobes, BS's and EL's to make shadow copies of cpm
PtrShadowCPMLoc shadow_cpm[3] = {(PtrShadowCPMLoc)NULL, (PtrShadowCPMLoc)NULL, (PtrShadowCPMLoc)NULL};  

// defined in DPRO_Interface.hxx
//typedef struct
//    {
//    int pgid;
//    char captureName[33];
//    ev_DSP_Rcv_location *cpmloc;
//    } ShadowCPMLoc;

#define STROBE_CPM  0
#define BS_CPM      1
#define EL_CPM      2


// clear out all entries in shadow cpm
void ev_DSP_Rcv_delete_shadow_cpm(void)
    {
    PtrShadowCPMLoc ptr, pnext;

    for (int i = STROBE_CPM; i <= EL_CPM; i++)
        {
        ptr = shadow_cpm[i];
        while (ptr != (PtrShadowCPMLoc)NULL)
            {
            pnext = ptr->pNext;
            free(ptr->cpmloc);  // clear out cpm loc
            ptr->cpmloc = (ev_DSP_Rcv_location *)NULL;
            free(ptr);  // free shadow struct
            ptr = pnext;
            }
        shadow_cpm[i] = (PtrShadowCPMLoc)NULL;  // NULL out head ptr
        }
    }


// check to see if given cpm info is already on our list
boolean ev_DSP_Rcv_shadow_cpm_found(int pgid, unsigned int cpm_type, const char *captureName, ev_DSP_Rcv_location *pLoc)
    {
    //printf("ev_DSP_Rcv_shadow_cpm_found(pgid %d, cpm_type %d, captureName '%s', pLoc 0x%x\n", pgid, cpm_type,
    //       captureName, pLoc);
    if (cpm_type > EL_CPM)  // bail out if cpm type out of range
        return FALSE;

    if (captureName == (char *)NULL)  // check for NULL ptr
        captureName = "";  // replace with empty string for convenience

    PtrShadowCPMLoc ptr = shadow_cpm[cpm_type];  // we only need to search those entries of the same type

    // loop through all shadow cpm structs
    while (ptr != (PtrShadowCPMLoc)NULL)
        {
        // check pgid, cpm loc ptr and capture name for a match.  Technically, we probably only need
        // to check against the cpmloc ptr, since this ptr is allocated new for every shadow cpm struct
        // we add, so there should be no duplicates of it on this list
        if ((ptr->cpmloc == pLoc) && (ptr->pgid == pgid) && !strcmp(ptr->captureName, captureName))
            {
            return TRUE;
            }
        ptr = ptr->pNext;
        }
    return FALSE;
    }


ev_DSP_Rcv_status ev_DSP_Rcv_add_shadow_cpm(int pgid, unsigned int cpm_type, const char *captureName, ev_DSP_Rcv_location *pLoc)
    {
    //printf("ev_DSP_Rcv_add_shadow_cpm(pgid %d, cpm_type %d, captureName '%s', pLoc 0x%x\n", pgid, cpm_type,
    //       captureName, pLoc);

    if (cpm_type > EL_CPM)  // bail out if cpm type out of range
        {
        sprintf(errBuff, "Error in ev_DSP_Rcv_add_shadow_cpm:\ninvalid cpm_type: %d", cpm_type);
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_LOC;
        }

    if (captureName == (char *)NULL)  // check for NULL ptr
        {
        captureName = "";  // replace with empty string for convenience
        }

    if (ev_DSP_Rcv_shadow_cpm_found(pgid, cpm_type, captureName, pLoc))
        {
        //printf("    cpm loc already shadowed\n");
        return EV_DSP_RCV_SUCCESS;
        }
        
    //printf("    adding cpm loc (type %d)\n", cpm_type);

    // allocate ShadowCPMLoc struct
    PtrShadowCPMLoc pNew = (PtrShadowCPMLoc)malloc(sizeof(ShadowCPMLoc));

    if (pNew == (PtrShadowCPMLoc)NULL)
        {
        sprintf(errBuff, "Error in ev_DSP_Rcv_add_shadow_cpm:\nShadowCPMLoc malloc error");
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_MEMORY;
        }

    // allocate ev_DSP_Rcv_location struct
    ev_DSP_Rcv_location *cpmloc = (ev_DSP_Rcv_location *)malloc(sizeof(ev_DSP_Rcv_location) +
                                                                 (pLoc->numLoc * sizeof(LWORD)));
    if (cpmloc == (ev_DSP_Rcv_location *)NULL)
        {
        sprintf(errBuff, "Error in ev_DSP_Rcv_add_shadow_cpm:\nev_DSP_Rcv_location malloc error");
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
	
	free(pNew);
        return EV_DSP_RCV_BAD_MEMORY;
        }
    
    // copy all our CPM loc data into our new shadow struct
    pNew->pNext = (PtrShadowCPMLoc)NULL;
    pNew->pgid = pgid;
    strcpy(pNew->captureName, captureName);
    pNew->cpmloc = cpmloc;  // attach shadloc to our new shadow cpm entry
    *cpmloc = *pLoc;  // copy main part of ploc struct
    for (int i = 0; i < pLoc->numLoc; i++)  // loop through and copy all physAddrs
        {
        cpmloc->physAddr[i] = pLoc->physAddr[i];
        }
    
    // now find end of list and attach our new struct
    PtrShadowCPMLoc ptr = shadow_cpm[cpm_type];

    if (ptr == (PtrShadowCPMLoc)NULL)  // list currently empty
        {
        shadow_cpm[cpm_type] = pNew;  // add node to head
        }
    else
        {
        // advance until we find last node
        while (ptr->pNext != (PtrShadowCPMLoc)NULL)
            {
            ptr = ptr->pNext;
            }
        ptr->pNext = pNew;  // stick new node at end of list
        }

    return EV_DSP_RCV_SUCCESS;
    }


ev_DSP_Rcv_status ev_DSP_Rcv_restore_shadow_cpm(int pgid)
    {
    EV_Pgid evPgid(pgid);
    ev_DSP_Rcv_status  status = EV_DSP_RCV_SUCCESS;
    boolean ResetAll = evPgid.Valid() ? FALSE : TRUE;
    
    //printf("ev_DSP_Rcv_restore_shadow_cpm: restoring all cpm locations\n");
    //printf("    pgid: %ld   ResetAll: %s\n", pgid, (ResetAll) ? "TRUE" : "FALSE");
    
    PtrShadowCPMLoc ptr;

    //printf("Restoring strobe cpm\n");
    ptr = shadow_cpm[STROBE_CPM];
    //if (ptr == NULL)
    //    printf("  NULL strobe cpm\n");
    while (ptr != (PtrShadowCPMLoc)NULL)
        {
        if ((!ResetAll) && (ptr->pgid != pgid))
            {
            ptr = ptr->pNext;
            continue;
            }

        //printf("  Restoring strobe cpm for pgid %d, cpm_type %d, captureName '%s', pLoc 0x%x\n",
        //       ptr->pgid, STROBE_CPM, ptr->captureName, ptr->cpmloc);
        status = ev_DSP_Rcv_add_capture_location(ptr->pgid, ptr->cpmloc);
        if (status != EV_DSP_RCV_SUCCESS)
            return status;
        ptr = ptr->pNext;
        }

    //printf("Restoring BS cpm\n");
    ptr = shadow_cpm[BS_CPM];
    //if (ptr == NULL)
    //    printf("  NULL BScpm\n");
    while (ptr != (PtrShadowCPMLoc)NULL)
        {
        if ((!ResetAll) && (ptr->pgid != pgid))
            {
            ptr = ptr->pNext;
            continue;
            }

        //printf("  Restoring BS cpm for pgid %d, cpm_type %d, captureName '%s', pLoc 0x%x\n",
        //       ptr->pgid, BS_CPM, ptr->captureName, ptr->cpmloc);
        status = ev_DSP_Rcv_add_bnk_sw_location(ptr->pgid, ptr->captureName, ptr->cpmloc);
        if (status != EV_DSP_RCV_SUCCESS)
            return status;
        ptr = ptr->pNext;
        }

    //printf("Restoring EL cpm\n");
    ptr = shadow_cpm[EL_CPM];
    //if (ptr == NULL)
    //    printf("  NULL EL cpm\n");
    while (ptr != (PtrShadowCPMLoc)NULL)
        {
        if ((!ResetAll) && (ptr->pgid != pgid))
            {
            ptr = ptr->pNext;
            continue;
            }

        //printf("  Restoring EL cpm for pgid %d, cpm_type %d, captureName '%s', pLoc 0x%x\n",
        //       ptr->pgid, EL_CPM, ptr->captureName, ptr->cpmloc);
        status = ev_DSP_Rcv_add_end_location(ptr->pgid, ptr->captureName, ptr->cpmloc);
        if (status != EV_DSP_RCV_SUCCESS)
            return status;
        ptr = ptr->pNext;
        }

    return EV_DSP_RCV_SUCCESS;
    }


// initialization
ev_DSP_Rcv_status ev_DSP_Rcv_initialize(int pgid)   // setup initial structures
    {
    EV_Pgid evPgid(pgid);
    boolean ResetAll = evPgid.Valid() ? FALSE : TRUE;
    ev_DSP_Rcv_status  status = EV_DSP_RCV_SUCCESS;

#ifdef  DEBUG_MSG
    if (ResetAll)
        {
        fprintf(stdout, "\n    ===> ev_DSP_Rcv_initialize( All Pin Groups )\n");
        }
    else
        {
        fprintf(stdout, "\n    ===> ev_DSP_Rcv_initialize( %s )\n", evPgid.GetExprString());
        }
#endif

    int testHead = EV_CURTP->GetHead() + 1;

    //  if not connected to the tester, then let's be head number 1

    if ( ! tr_sp->hwp_to_hw)
        {
#ifdef  DEBUG_MSG_1
        fprintf(stdout, "   Simulator in use - set head 1\n");
#endif
        testHead = 1;
        }

    if ((testHead < 1) || (testHead > 2))
        {
        sprintf(errBuff, "Error in DSP_Rcv_initialize:\nUnable to determine Test Head being used.");
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_HEAD;
        }

    SetCurrDproHead(testHead);
    ClearReturnStatus();
    ClearDproError();
    if (ResetAll)
        {
        InitDproPinGroups(NULL);
        }
    else
        {
        InitDproPinGroups((char *)(evPgid.GetExprString()));
        if (! AddDproPinGroup((char *)(evPgid.GetExprString())))
            {
            sprintf(errBuff, "Error in DSP_Rcv_initialize:\nUnable to recreate Pin Group '%s' for DSP Receive",
                     evPgid.GetExprString());
            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
            return EV_DSP_RCV_BAD_HEAD;
            }
        }

    //  create action packets to send to DSP Receive
    evt_TMSActionPacket ActPkt(GetReturnStatus);
    int  nameLgth = strlen(evPgid.GetExprString()) + 1;
    int  pktLgth  = DataHdr3GLPSz + (nameLgth < 40 ? 40 : nameLgth);
    char *pTmsMsg = (char *)alloca(pktLgth);
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

    //  create an action packet which clears out errors
    memset(pTmsMsg, 0, pktLgth);
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_clear_errors;
    pDproAction->siteInfo    = GetLoadedSitesWr();
    pDproAction->status      = 0;
    ActPkt.Add((DataHeader3GLP *)pTmsMsg);

    //  create an action packet which initializes (or clears)
    //  a test pin group or all test pin groups
    pDproAction->function    = DSP_Rcv_init_pin_group;
    pDproAction->siteInfo    = GetLoadedSitesWr();
    pDproAction->status      = 0;
    if (ResetAll)
        {
        pDproAction->msgLength = 0;
        }
    else
        {
        pDproAction->msgLength = nameLgth;
        strcpy(pTmsMsg + DataHdr3GLPSz, evPgid.GetExprString());
        }
    ActPkt.Add((DataHeader3GLP *)pTmsMsg);

    //  specify the loaded and active sites
    pDproAction->function  = DSP_Rcv_set_loaded_sites;
    pDproAction->siteInfo  = GetLoadedSitesWr();
    pDproAction->status    = 0;
    pDproAction->msgLength = 0;
    ActPkt.Add((DataHeader3GLP *)pTmsMsg);

    pDproAction->function  = DSP_Rcv_set_active_sites;
    pDproAction->siteInfo  = GetActiveSitesWr();
    pDproAction->status    = 0;
    pDproAction->msgLength = 0;
    ActPkt.Add((DataHeader3GLP *)pTmsMsg);
    if (!ResetAll)
        {
        status = UpdatePinGroupPins(evPgid, ActPkt);
        }

    if (status == EV_DSP_RCV_SUCCESS)
        {
        ActPkt.Send(ev_GetDPROInfo().CurrBitMask());
        status = retStatus;
        }

    if (status == EV_DSP_RCV_SUCCESS)
        {
        // initialize has finished, so now we can restore all the cpm stuff
        status = ev_DSP_Rcv_restore_shadow_cpm(pgid);
        }

    return status;
    }


ev_DSP_Rcv_status ev_DSP_Rcv_do_set_capture(int pgid, const char *captureName, int sampleSize,
                                 const char *calcName, boolean histogram, int wordSize,
                                 evS_DigOrientation orientation, boolean cadence_setup)
    {
    EV_Pgid evPgid( pgid );
    char *ch;
    if ( ( ch = (char*)strchr ( captureName, ' ' ) ) ) *ch = '\0';
#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_set_capture( %s, %s, %d, %s, %s, %d, %d )\n", 
                 evPgid.GetExprString(), EV_NS( captureName ), sampleSize, EV_NS( calcName ), 
                 histogram ? "HISTOGRAM" : "CAPTURE", wordSize, orientation );
        }
#endif
    ClearReturnStatus();
    ClearDproError();
    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error set DSP Receive capture:\nInvalid Pin Group specified for capture '%s'", EV_NS( captureName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }
    char  pinString[ 128 ];
    strcpy(pinString, evPgid.GetExprString());
    if (!GetDproPinGroup(pinString))
        {
        boolean ok = AddDproPinGroup(pinString);
        if (!ok)
            {
            sprintf( errBuff, "Error set DSP Receive capture:\ncan't add Pin Group '%s' for capture '%s'.", EV_NS ( pinString ), EV_NS(captureName) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            return EV_DSP_RCV_BAD_PGID;
            }
        }
    GetDproPinGroup( pinString )->pgid    = pgid;
    GetDproPinGroup( pinString )->numPins = evPgid.NumPins();

    ev_DSP_Rcv_status  status = EV_DSP_RCV_SUCCESS;
    int  loadedSites = GetLoadedSitesWr();
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
        {
        if ( loadedSites & ( 1 << dpro_current_site ) )
            {
            BOOL newCapt = FALSE;

            // look to see if it already exists
            PtrObjHdr  pObj = GetDproModObj( NULL, O_CAPTURE, (char *)captureName );
            if ( NULL == pObj )
                {
                char  captExpr[ 128 ];
                char  *pBuff = captExpr;
                char **pNext = &pBuff;
                // if not, then create it if possible
                strcpy( captExpr, captureName );
                strcat( captExpr, "; " );
                SetUpParseBuff( pBuff, strlen( pBuff ) + 1 );
                pObj = CreateDproModObj( NULL, O_CAPTURE, &newCapt, pBuff, pNext  );
                }
            if ( NULL == pObj )
                {
                sprintf( errBuff, "Error set DSP Receive capture:\ncan't create capture '%s' for pin group '%s':\n%s", 
                         EV_NS( captureName ), EV_NS(pinString), EV_NS(GetDproError()) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                                   "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_COMPILE_ERROR;
                break;
                }
            if ( newCapt )
                {
                BOOL ok = AddDproGlobObj( pObj );
                if ( ! ok ) 
                    {
                    sprintf( errBuff, "Error set DSP Receive capture:\ncan't add capture '%s' for pin group '%s':\n%s", 
                             EV_NS( captureName ), EV_NS(pinString), EV_NS(GetDproError()) );
                    tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                                       "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                    status = EV_DSP_RCV_COMPILE_ERROR;
                    break;
                    }
                }

            PtrCaptObj pCapt   = (PtrCaptObj)pObj;
            pCapt->histogram   = histogram;

            // This is a merge of what the previous ev_DSP_Rcv_set_capture and
            // ev_DSP_Rcv_set_capture_local did.  If !cadence_setup or if its a new capture,
            // it always does the direct setting of the params, else it only changes the
            // user-specified ones.  Here is the original comment from ev_DSP_Rcv_set_capture_local():
            //      if set up for an existing capture, user has the freedom to specify
            //      any number of options(i.e. some of these may not be set). If set
            //      for a new capture and some of the options are not set, we'll set
            //      the default values; if set for existing capture and some of the
            //      options are not set, we'll not change the existing values. - yux
            if (newCapt || !cadence_setup)
                {
                pCapt->samples     = sampleSize < 0 ? 0 : sampleSize; //if 0, capture all samples
                pCapt->wordSize    = wordSize <= 0 ? 8 : wordSize; //default 8
                pCapt->orientation = (orientation == evS_Parallel) ? evS_MSBFirst : orientation; //default MSB
                //dont use EV_NS(calcName), because EV_NS(NULL) is "(null)" - yux
                strcpy( pCapt->calcName, calcName ? calcName : "" );
                }
            else
                {
                //the only problem here is that one can't explicitly change the
                //sample size to be 0 once it is defined already
                if (sampleSize >= 0)
                    pCapt->samples = sampleSize; //only updated if specified
                if (wordSize >= 0)
                    pCapt->wordSize = wordSize; //only updated if specified
                if (calcName) //"" is ok
                    strcpy( pCapt->calcName, calcName ); //only updated if specified
                if (orientation != evS_Parallel)
                    pCapt->orientation = orientation; //only updated if specified
                }

            //save the right value for later use in case of invalid value
            if (sampleSize == -1)
                sampleSize = pCapt->samples;
            if (wordSize == -1)
                wordSize = pCapt->wordSize;
            if (orientation == evS_Parallel)
                orientation = (evS_DigOrientation)pCapt->orientation;
            if (!calcName)
                calcName = pCapt->calcName;

#ifdef DEBUG_STRUCTS
            printf( "\n    Site %d", dpro_current_site );
            ShowDproDataObj( NULL, (char *)captureName );
            ShowDproGlobal( GetCurrDproPatrn() );
#endif
            }
        }

    if ( EV_DSP_RCV_SUCCESS == status )
        {
        // create action packets to send to DSP Receive
        evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;
        status = UpdatePinGroupPins( pgid, ActPkt );
        if ( EV_DSP_RCV_SUCCESS == status )
            {
            int  pinStringLen   = strlen( pinString ) + 1;
            int  captureNameLen = strlen( captureName ) + 1;
            int  calcNameLen    = strlen( EV_NS( calcName ) ) + 1;
            int  pktLgth = DataHdr3GLPSz + pinStringLen + captureNameLen + calcNameLen + ( 4 * sizeof( long ) ) + 4;
            char *pTmsMsg = (char *)alloca( pktLgth );
            DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

            //  create an action packet which creates or updates a capture
            memset( pTmsMsg, 0, pktLgth );
            pDproAction->packetClass = dspRcvPktClass;
            pDproAction->function    = DSP_Rcv_set_capture;
            pDproAction->siteInfo    = GetLoadedSitesWr();
            pDproAction->status      = 0;
            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

            strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
            strcat ( (pTmsMsg + DataHdr3GLPSz), (char *)captureName );
            int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 1;

            // want to get to a long word boundary to prevent segmentation fault
            int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
            for ( int idx = 0; idx < longRnd; idx++ )
                {
                strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
                }
            strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
            stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );

			if ( ! tr_sp->hwp_to_hw)
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = sampleSize;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = wordSize;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = orientation;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = histogram;
			}
			else
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = htonl( sampleSize );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = htonl( wordSize );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = htonl( orientation );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = htonl( histogram );
			}
            strcpy( (pTmsMsg + DataHdr3GLPSz + stringLength + 16), EV_NS( calcName ) );
            strcat( (pTmsMsg + DataHdr3GLPSz + stringLength + 16), "#" );
            pDproAction->msgLength = pktLgth - DataHdr3GLPSz;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            ActPkt.Send( ev_GetDPROInfo().CurrBitMask() );
            status = retStatus;
            }
        }

    return status;
    }


// define any type of capture or histogram
//comment added by yux: note this function can be called either for a new
//capture or an existing capture - see comment within
ev_DSP_Rcv_status ev_DSP_Rcv_set_capture(int pgid, const char *captureName,
                                         unsigned int sampleSize, const char *calcName, boolean histogram, 
					 unsigned int wordSize, evS_DigOrientation orientation)
    {
    return ev_DSP_Rcv_do_set_capture(pgid, captureName, (int)sampleSize, calcName, histogram, (int)wordSize, orientation, FALSE);
    }


//Note: this function is almost the same as the above ev_DSP_Rcv_set_capture,
//except that it is defined as static (i.e. local to this file) and the arg type
//for 'sampleSize' and 'wordSize' are INT instead of UNSIGNED INT. The reason to
//have this is that for cadence statement, user can specify the options in any
//random order and any combination, e.g. if user does not specify sampleSize,
//for a new capture, it has default value 0; for existing capture, it means
//don't change the sample size. We need a way to distinguish 'not set' and 'set
//to 0', and I found to use a negtive number is a good choice. - yux 08/13/2001
static ev_DSP_Rcv_status ev_DSP_Rcv_set_capture_local(int pgid, const char *captureName,
					  int sampleSize, const char *calcName, boolean histogram, 
					  int wordSize, evS_DigOrientation orientation)
    {
    return ev_DSP_Rcv_do_set_capture(pgid, captureName, sampleSize, calcName, histogram, wordSize, orientation, TRUE);
    }


// load and compile modules
ev_DSP_Rcv_status ev_DSP_Rcv_load_module ( int pgid, const char *dproModuleFile )
    {
    EV_Pgid evPgid( pgid );

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_load_module( %s, %s )\n", evPgid.GetExprString(), dproModuleFile );  
        }
#endif

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error load DSP Receive module:\nInvalid Pin Group specified for module '%s'", EV_NS ( dproModuleFile ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }

    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );

    if ( ! GetDproPinGroup( pinString ) )
        {
        boolean ok = AddDproPinGroup( pinString );
        if ( ! ok )
            {
            sprintf( errBuff, "Error load DSP Receive module:\ncan't add Pin Group '%s' to DSP Receive capture", EV_NS ( pinString ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            return EV_DSP_RCV_BAD_PGID;
            }
        }
    GetDproPinGroup( pinString )->pgid    = pgid;
    GetDproPinGroup( pinString )->numPins = evPgid.NumPins();

#ifdef  DEBUG_MSG_1
    fprintf( stdout, "   Current Head      : %x\n", GetCurrDproTHPtr() );
    fprintf( stdout, "   Current Pin Group : %x  '%s'\n", pCurrDPG, pCurrDPG->name );
#endif

    ev_DSP_Rcv_status  status = EV_DSP_RCV_SUCCESS;
    struct stat rec;
    char   fileName[ PATH_MAX + 1 ];

    //if it is a relative path - add the test program directory
    memset( fileName, 0, sizeof( fileName ) );
    if ( *dproModuleFile != '\0' && *dproModuleFile != '/' && *dproModuleFile != '~' )
        {
        strcpy( fileName, EV_CURTP->GetDir());
        char *ptr = strrchr( fileName, '/' );
        if( ptr )
            {
            *( ptr + 1 ) = '\0';
            }
        strcat( fileName, dproModuleFile );
        }
    else
        {
        strcpy( fileName, dproModuleFile );
        }   

    if (stat ( fileName, &rec) == 0) 
        {
        int     TimeStamp = rec.st_mtim.tv_sec;
        int     FileSize = rec.st_size;
        if (FileSize > 1) 
            {
            char *buff = (char *) alloca (rec.st_size + 10);
            memset ( buff, 0, rec.st_size + 10 );
            int Sz = 0;
            FILE *fp = fopen ( fileName, "r" );
            tr_assert (fp != NULL);
            Sz = fread( buff, 1, FileSize, fp );
            fclose( fp );
            buff[ FileSize ] = '\n';
            buff[ FileSize + 1 ] = '\0';
            if (Sz != FileSize) 
                {
                sprintf( errBuff, "Error load DSP Receive module:\n"
                         "can't correctly read module file '%s' for pin group '%s'",
                         EV_NS(fileName), EV_NS(pinString) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                return EV_DSP_RCV_READ_ERROR;
                }

            char modName[512];
            char *fname = strrchr( fileName, '/' );  // strip off any path
            strcpy( modName, ( ( NULL == fname ) ? fileName : ++fname ) );
            fname = (char*)strchr( modName, '.' );     // strip off any extension
            if ( fname != NULL ) *fname = '\0'; // terminate string before extension
            
            // first we do the work locally in Ev_exec and then we ship it off

            // place the module source in the pattern structure head
            strcpy( GetCurrDproTHPtr()->modText.name, modName );
            GetCurrDproTHPtr()->modText.pBuff = buff;
            GetCurrDproTHPtr()->modText.size  = strlen( buff + 1 );
            GetCurrDproTHPtr()->modText.status = 0;

#ifdef  DEBUG_MSG_1
            fprintf( stdout, "\n    Module : %s <%d>\n", 
                     GetCurrDproTHPtr()->modText.name, GetCurrDproTHPtr()->modText.size );
#endif
            int  loadedSites = GetLoadedSitesWr();
            for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
                {
                if ( loadedSites & ( 1 << dpro_current_site ) )
                    {
                    BOOL ok = BuildDproModule(GetDproPinGroup(pinString), modName);
                    if ( ! ok )
                        {
                        sprintf( errBuff, "Error load DSP Receive module:\nError compiling module file '%s' for pin group '%s':\n%s",
                                 fileName, EV_NS(pinString), EV_NS(GetDproError()) );
                        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                                           "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                        status = EV_DSP_RCV_COMPILE_ERROR;
                        break;
                        }
#ifdef  DEBUG_MSG_VARS
                    fprintf( stdout, "  ShowDproGlobal( %x )\n", GetCurrDproPatrn() );
                    ShowDproGlobal( GetCurrDproPatrn() );
                    ShowDproModule( GetCurrDproPatrn(), modName );
#endif
                    }
                }

            if ( EV_DSP_RCV_SUCCESS == status )
                {
                //      create action packets to send to DSP Receive
                evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;
                status = UpdatePinGroupPins( pgid, ActPkt );
                if ( EV_DSP_RCV_SUCCESS == status )
		    {
				int  pinStringLen  = strlen( pinString ) + 1;
				int  moduleNameLen = strlen( modName ) + 1;
				int  pktLgth = DataHdr3GLPSz + pinStringLen + moduleNameLen + FileSize + 10;
				char *pTmsMsg = (char *)alloca( pktLgth );
				DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

				//  create an action packet which downloads a module
				memset( pTmsMsg, 0, pktLgth );
				pDproAction->packetClass = dspRcvPktClass;
				pDproAction->function    = DSP_Rcv_module_load;
				pDproAction->siteInfo    = GetLoadedSitesWr();
				pDproAction->status    = 0;
				pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

				strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
				strcat ( (pTmsMsg + DataHdr3GLPSz), strcat( modName, "#" ) );
				strcat ( (pTmsMsg + DataHdr3GLPSz), buff );
				ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

				ActPkt.Send( ev_GetDPROInfo().CurrBitMask() );
				status = retStatus;
		    }

                // cleanup
                GetCurrDproTHPtr()->modText.pBuff = NULL;
                GetCurrDproTHPtr()->modText.size  = 0;
                memset ( buff, 0, rec.st_size + 10 );
                }
            }
        }
    else
        {
        sprintf( errBuff, "Error load DSP Receive module:\n"
                 "Pin group -> '%s':\ncan't access file '%s'",
                 EV_NS(pinString), EV_NS( fileName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_FILE_NOT_FOUND;
        }

    return status;
    }


// execute the specified calc
ev_DSP_Rcv_status ev_DSP_Rcv_execute_calc(int pgid, const char *calcName)
    {
    EV_Pgid evPgid( pgid );

    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_execute_calc( %s, %s )\n", evPgid.GetExprString(), EV_NS ( calcName ) );  
        }
#endif

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error executing DSP Receive calc:\nInvalid Pin Group specified for calc '%s'", EV_NS ( calcName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        }

    if ( EV_DSP_RCV_SUCCESS == status )
        {
        char  pinString[ 128 ];
        strcpy ( pinString, evPgid.GetExprString() );
        PtrDproPG pCurr = GetDproPinGroup( pinString );

        if ( NULL == pCurr )
            {
            sprintf( errBuff, "Error executing DSP Receive calc:\nPin Group '%s' not known to DSP Receive", EV_NS ( pinString ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_PGID;
            }
        else
            {
            int  activeSites = GetActiveSitesWr();
            int  pinStringLen = strlen( pinString ) + 1;
            int  calcNameLen  = strlen( calcName );
            int  pktLgth = DataHdr3GLPSz + pinStringLen + calcNameLen + 1;
            char *pTmsMsg = (char *)alloca( pktLgth );
            DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
            long bitMask = ev_GetDPROInfo().CurrBitMask();
            long mask = 0;

            //  create an action packet which executes a calc
            memset( pTmsMsg, 0, pktLgth );
            pDproAction->packetClass = dspRcvPktClass;
            pDproAction->function    = DSP_Rcv_execute_calc;
            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

            strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
            strcat ( (pTmsMsg + DataHdr3GLPSz), calcName );

            for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
                {
                if ( activeSites & ( 1 << dpro_current_site ) )
                    {
                    //  create action packet to send to DSP Receive
                    evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;

                    pDproAction->siteInfo  = dpro_current_site;
                    pDproAction->status    = 0;
                    ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

                    int pin = evPgid.GetPgid( 0 ).GetTCNum( dpro_current_site + 1 );
                    mask = 1 << ( pin / EV_PINS_PER_DPRO );
                    if ( mask & bitMask )
                        {
                        ActPkt.Send( mask );
                        status = retStatus;
                        if ( status != EV_DSP_RCV_SUCCESS )
                            {
                            break;
                            }
                        }
                    else
                        {
                        sprintf( errBuff, 
                                 "Error executing DSP Receive calc '%s':\nDSP Receive for site %d of pin group '%s' not available", 
                                 EV_NS ( calcName ), dpro_current_site + 1, EV_NS(pinString) );
                        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                                           "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                        status = EV_DSP_RCV_BAD_CALC;
                        break;
                        }
                    }
                }
            }
        }

    return status;
    }


static ThreadPinGroupCapt *pThrdInfo = NULL;
static int thrdInfoSize = 0;


    // select the specified capture
ev_DSP_Rcv_status ev_DSP_Rcv_select_capture ( int pgid, const char *captureName, ev_DPRO_MeasureMode measureMode )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid evPgid( pgid );

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
    {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_select_capture( %s, %s, %s )\n", 
		evPgid.GetExprString(), captureName, measureMode == DPRO_DVM_Mux ? "DVM/Mux" : "Std" );  
    }
#endif

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                   evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()), measureMode ) )
    {
        sprintf( errBuff, "Error select DSP Receive capture:\nInvalid Pin Group specified for capture '%s'", EV_NS ( captureName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    if ( ! GetDproPinGroup( pinString ) )
    {
        sprintf( errBuff, "Error select DSP Receive capture:\nPin Group '%s' is not known to DSP Receive", EV_NS ( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
    }

    // any site will do and this site should always exist
    dpro_current_site = 0;
    PtrObjHdr  pObj = GetDproModObj( NULL, O_CAPTURE, (char *)captureName );
    if ( NULL == pObj )
    {
        sprintf( errBuff, "Error select DSP Receive capture:\ncapture '%s'"
                 " does not exist for pin group '%s'",
                 EV_NS( captureName ), EV_NS(pinString) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_CAPTURE;
        return status;
    }

	//	NOTE : pThrdInfo->numCaptures does not convert until the last moment

    if ( NULL == pThrdInfo )
    {
        pThrdInfo = (ThreadPinGroupCapt *)malloc( thrdInfoSize = thrdPinGrpCaptSz );
		if ( ! tr_sp->hwp_to_hw)
		{
			pThrdInfo->seq_id      = (uint)-1;
			pThrdInfo->thrd_id     = (uint)-1;
		}
		else
		{
			pThrdInfo->seq_id      = htonl( (uint)(-1) );
			pThrdInfo->thrd_id     = htonl( (uint)(-1) );
		}
        pThrdInfo->numCaptures =  0;
    }
    else
    {
	for ( int idx = 0; idx <  pThrdInfo->numCaptures; idx++ )
	{
	    if ( ( strcmp( pThrdInfo->pinGrpCapt[ idx ].pinGroup, pinString ) == 0 )
	      && ( strcmp( pThrdInfo->pinGrpCapt[ idx ].captName, captureName ) == 0 ) )
	    {
		if ( ! tr_sp->hwp_to_hw)
		{
			pThrdInfo->pinGrpCapt[ idx ].measMode = measureMode; // in case they change their mind
		}
		else
		{
			(uint&)(pThrdInfo->pinGrpCapt[ idx ].measMode) 
							= htonl( (uint)measureMode ); // in case they change their mind
		}
		return status;      // already entered
	    }
	}
	// if we are still here, need room for another one
        long newSize = thrdPinGrpCaptSz + pThrdInfo->numCaptures * pinGrpCaptSz;
        pThrdInfo = (ThreadPinGroupCapt *)realloc( pThrdInfo, thrdInfoSize = newSize );
    }

	if ( ! tr_sp->hwp_to_hw)
	{
		pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].pgid =  pgid;
		strcpy( pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].pinGroup, pinString );
		strcpy( pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].captName, captureName );
		pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].measMode =  measureMode;
	}
	else
	{
		pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].pgid = htonl( pgid );
		strcpy( pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].pinGroup, pinString );
		strcpy( pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].captName, captureName );
		(uint&)(pThrdInfo->pinGrpCapt[ pThrdInfo->numCaptures ].measMode) =  htonl( measureMode );
	}
    pThrdInfo->numCaptures++;

#ifdef DEBUG_MSG_1
    printf( "    ---> %d captures for select\n", pThrdInfo->numCaptures );
    for ( int loop = 0; loop < pThrdInfo->numCaptures; loop++ )
    {
		if ( ! tr_sp->hwp_to_hw)
		{
			printf( "       %d :  %5d:%s:%s : %s\n", loop + 1, 
                pThrdInfo->pinGrpCapt[ loop ].pgid,
                pThrdInfo->pinGrpCapt[ loop ].pinGroup,
                pThrdInfo->pinGrpCapt[ loop ].captName,
				pThrdInfo->pinGrpCapt[ loop ].measMode ? "DVM/Mux" : "Std" );
		}
		else
		{
			printf( "       %d :  %5d:%s:%s : %s\n", loop + 1, 
                ntohl( pThrdInfo->pinGrpCapt[ loop ].pgid ),
                pThrdInfo->pinGrpCapt[ loop ].pinGroup,
                pThrdInfo->pinGrpCapt[ loop ].captName,
				ntohl( pThrdInfo->pinGrpCapt[ loop ].measMode ) ? "DVM/Mux" : "Std" );
		}
    }
    printf( "\n" );
#endif

    return status;
}


//   set up array of what PGIDs are connected and then remove when disconnected

static VIntArray  connectedPGIDs;
static VIntArray  dproRelatedPGIDs;

//  need to be able to initialize the array of DPRO4 connected PGIDs
//  since evtc is not normally stopped as Ev_exec used to be upon each program unload
void  ev_InitializeConnDpro4Pins ( void )
{
    connectedPGIDs.Zap();
    dproRelatedPGIDs.Zap();
}


//this function is for DPRO4 'native' mode only and the call is from cadence
//"connect dsp_rcv [chan | pin] to pin_group" statement

ev_DSP_Rcv_status ev_DSP_Rcv_connect_pin_group ( int pgid )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;

#ifdef  DEBUG_MSG
    EV_Pgid evPgid( pgid );
    if ( evPgid.Valid() )
    {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_connect_pin_group( %d ) : %s\n", pgid, EV_NS( evPgid.GetName() ) );  
    }
#endif

    int numPGIDs = connectedPGIDs.LargestDefined() + 1;
    int idx      = connectedPGIDs.FindValue( pgid );

    if ( idx < 0 )	// not found so add it
    {
	connectedPGIDs[ numPGIDs++ ] = pgid;
#ifdef  DEBUG_MSG
	printf( "       Added entry #%d = %d '%s'\n", 
		numPGIDs, connectedPGIDs[ numPGIDs - 1 ], EV_NS( evPgid.GetName() ) );
	printf( "   ++++ "  );
	for ( idx = 0; idx < (connectedPGIDs.LargestDefined() + 1); idx++ )
	{
	    printf( " %d",  connectedPGIDs.GetData( idx ) );
	}
	printf( "\n\n"  );
#endif
    }

    return status;
}

//return the number of captures and the pin group list in 'pgids'
ev_DSP_Rcv_status ev_DSP_Rcv_disconnect_pin_group( int pgid )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;

#ifdef  DEBUG_MSG
    EV_Pgid evPgid( pgid );
    if ( evPgid.Valid() )
    {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_disconnect_pin_group( %d ) : %s\n", pgid, EV_NS( evPgid.GetName() ) );  
    }
#endif

    int numPGIDs = connectedPGIDs.LargestDefined() + 1;
    int idx      = connectedPGIDs.FindValue( pgid );


    if ( idx >= 0 )	// found so remove it
    {
	connectedPGIDs.Squeeze( idx );
#ifdef  DEBUG_MSG
	printf( "   There were %d entries : found %d at idx %d\n", numPGIDs, pgid, idx );
	printf( "   Removed entry #%d = %d\n", idx, pgid );

	printf( "         Num entries now at %d\n", connectedPGIDs.LargestDefined() + 1 );
	printf( "     ---- "  );
	for ( idx = 0; idx < (connectedPGIDs.LargestDefined() + 1); idx++ )
	{
	    printf( " %d",  connectedPGIDs.GetData( idx ) );
	}
	printf( "\n\n"  );
#endif
    }

    return status;
}

// the following is used for the CONNECT / DISCONNECT syntax for DPRO4 - EVX_DPRO4_CONNECTED_PINS
extern int ev_HackBuildGroup ( int *channels,  int nchannels);

// the following is used for the CONNECT / DISCONNECT syntax for DPRO4 - EVX_DPRO4_CONNECTED_PINS
#define EVPG_MAX_OBJECT_LIST     2048

// the following accepts a list of channels from Open Platform and looks to the matching pin group
// it then eithers adds or subtracts the pin group index from an array to indicate connected or disconnected
void ev_ConnectDpro4Pins( unsigned short action, unsigned short num_sites, \
                            unsigned short chan_lps, unsigned short *chans )
{
  unsigned short *chan_ptr = NULL;
  
  SharedMemory::lock shmLock;
  
  ev_ArrayId  channels( TRUE, (num_sites > 1) );
  channels.SetDataType( "INTEGER" );
  channels.SetNumPoints( chan_lps );
  for ( int site = 0; site < num_sites; site++ )
    {
      ev_ArrayInt *pChan = channels.GetIntArray( site + 1 );
      for ( int idx  = 0; idx < chan_lps; idx++ )
	{
          unsigned short chanVal;
          
          if(chan_ptr == NULL)
            chan_ptr = chans;
          else
            chan_ptr++;
          
          chanVal = *chan_ptr;
          pChan[ idx ] = (int)chanVal;
          //printf( "   site %d : chan #%d : %d <%d>\n", site + 1, idx + 1, pChan[ idx ], chanVal );
	}
    }
  
  int *nchan =  (int *)channels.GetIntArray();
  int  chan_cnt = channels.GetNumPoints();
  
  EV_Pgid pgid = ev_HackBuildGroup (nchan, chan_cnt );
  if (pgid.Valid ()) {
    
    int pgid_num = (int)pgid;
    int env_pgid = -1;
    
    if ( IS_PGID( pgid_num ) )
    {
	int numPGIDs = dproRelatedPGIDs.LargestDefined() + 1;

	for ( int idx = 0; idx < numPGIDs; idx++ )
	{
	    EV_Pgid this_pg( dproRelatedPGIDs[ idx ] );

	    // it appears that identical pin groups do not need the same number of pins
	    // so check the number of pins as well
	    if ( ( chan_cnt == this_pg.NumPins() ) && pgid.PinGroupsIdentical( this_pg ) )
	    {
		env_pgid = dproRelatedPGIDs[ idx ];
		break;
	    }
	}

	if ( env_pgid < 0 )
	{

	    BaseSymbol *obj_list[EVPG_MAX_OBJECT_LIST];
	    int NumObjects = EV_GetObjectPtrList (obj_list, EVPG_MAX_OBJECT_LIST, EV_PIN_GROUP);
        
	    EV_PinGroupData *group		       = ev_PG_Get_Group_Data (pgid_num);
	    const EVP_PinGroupBitArray &group_bits = group->GetBitArray ();
	    EV_PinGroupData           *other_group = NULL;
        
	    for (int ii = 0; ii < NumObjects; ii++)
            {
		EVO_PinGroup* evopg_ptr = (EVO_PinGroup*)obj_list[ii];
		int other_id = evopg_ptr->GetGroupID ();
            
		if (IS_PGID (other_id))
                {
		    other_group = ev_PG_Get_Group_Data (other_id);
		    EV_Pgid this_pg( other_group->GetPGID() );
                
		    // it appears that identical pin groups do not need the same number of pins
		    // so check the number of pins as well
		    if ( ( chan_cnt == this_pg.NumPins() ) && pgid.PinGroupsIdentical( this_pg ) )
                    {
			if ( -1 == env_pgid )
                        {
			    env_pgid = other_group->GetPGID();
                        }
			else
                        {
			    char buff1[256];
			    char buff2[256];
			    sprintf (buff1, "\n\tDigital Channels from Cadence 'connect dpro' match more than one Pin Group" );
			    sprintf (buff2, "\tNeed an unique Pin Group to be able to resolve the proper connection" );  
			    tr_error_handler (ERR_EVERROR, CADENCE, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2 );
			    env_pgid = -1;
			    break;
                        }
		    }
		}
	    }
	    if ( env_pgid > -1 )
	    {
		dproRelatedPGIDs[ numPGIDs ] = env_pgid;	// must be a new pgid or we wouldn't be here
	    }
	}
        ev_PG_Deallocate (pgid_num);      /* Clean it up or we'll run out */
    }
    else if ( IS_PIN( pgid_num ) )
    {
	env_pgid = pgid_num;
    }
    
#if 0 
    EV_Pgid wr_pgid( env_pgid );
    printf( "\n   Pin group %d from Cadence matches %d : '%s'\n\n", 
            pgid_num, env_pgid, EV_NS( wr_pgid.GetName() ) );  
#endif
    
    if ( env_pgid >= 0 )
      {
        if ( action )
          ev_DSP_Rcv_disconnect_pin_group( env_pgid );
        else
          ev_DSP_Rcv_connect_pin_group( env_pgid );
      }
    else
      {
        char  buff1[ 256 ];
        char  buff2[ 256 ];
        sprintf( buff1, "\n\tCan't find specified pin or pin group for %sconnect dpro statement", action ? "dis" : "" );
        sprintf( buff2, "\tIf using a pin expression, pin expressions are not allowed by %sconnect", action ? "dis" : "" );
        tr_error_handler(CONTINUE, CADENCE, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2 );
      }
  }
  else
    {
      char  buff1[ 256 ];
      char  buff2[ 256 ];
      sprintf( buff1, "\n\tCan't find valid pin or pin group for %sconnect dpro statement", action ? "dis" : "" );
      sprintf( buff2, "\tIf using a pin expression, pin expressions are not allowed by %sconnect", action ? "dis" : "" );
      tr_error_handler(CONTINUE, CADENCE, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, buff1, buff2 );
    }

}

    
// prepare the selected capture(s) for the thread, this function will not be used in
// DPRO4 'native' model
ev_DSP_Rcv_status ev_DSP_Rcv_prepare ( int thrd_id )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;

    //if DPRO4 'native' mode, don't do anything
    thrd_id = 0;
    return status;
}

// routine to return status messages
const char * ev_DSP_Rcv_status_msg ( ev_DSP_Rcv_status status )
    {
    static char stErrBuff[ 128 ];

    sprintf( stErrBuff, "Error %d : ", status );
    switch ( status )
        {
        case EV_DSP_RCV_SUCCESS              :  strcat( stErrBuff, "No error" );                       break;
        case EV_DSP_RCV_NEW_CAPTURE          :  strcat( stErrBuff, "Created a new capture" );          break;
        case EV_DSP_RCV_BAD_PGID             :  strcat( stErrBuff, "Invalid Pin Group specified" );    break;
        case EV_DSP_RCV_BAD_MODULE           :  strcat( stErrBuff, "Invalid module specified" );       break;
        case EV_DSP_RCV_BAD_CAPTURE          :  strcat( stErrBuff, "Invalid capture specified" );      break;
        case EV_DSP_RCV_BAD_VAR              :  strcat( stErrBuff, "Invalid variable specified" );     break;
        case EV_DSP_RCV_BAD_CALC             :  strcat( stErrBuff, "Invalid Calc specified" );         break;
        case EV_DSP_RCV_BAD_CALC_CAPT        :  strcat( stErrBuff, "Invalid Calc/Capture specified" );         break;
        case EV_DSP_RCV_BAD_SITE             :  strcat( stErrBuff, "Invalid site specified" );         break;
        case EV_DSP_RCV_BAD_LOC: strcat(stErrBuff, "Invalid capture/end capture location specified" ); break;
        case EV_DSP_RCV_BAD_THREAD           :  strcat( stErrBuff, "Invalid thread specified" );       break;
        case EV_DSP_RCV_BAD_HEAD             :  strcat( stErrBuff, "Invalid head specified" );         break;
        case EV_DSP_RCV_INV_SAMPLE           :  strcat( stErrBuff, "Invalid sample size specified" );  break;
        case EV_DSP_RCV_INV_WORD_SIZE        :  strcat( stErrBuff, "Invalid word size specified" );    break;
        case EV_DSP_RCV_INV_ORIENT           :  strcat( stErrBuff, "Invalid orientation specified" );  break;
        case EV_DSP_RCV_TYPE_MISMATCH        :  strcat( stErrBuff, "Variable types are mismatched" );  break;
        case EV_DSP_RCV_NOT_SERIAL           :  strcat( stErrBuff, "Not a serial capture" );           break;
        case EV_DSP_RCV_FILE_NOT_FOUND       :  strcat( stErrBuff, "File could not be found" );        break;
        case EV_DSP_RCV_READ_ERROR           :  strcat( stErrBuff, "Error while reading file" );       break;
        case EV_DSP_RCV_DATA_ERROR           :  strcat( stErrBuff, "Error while reading data" );       break;
        case EV_DSP_RCV_COMPILE_ERROR        :  strcat( stErrBuff, "Error while compiling" );          break;
        case EV_DSP_RCV_BAD_TIMEOUT          :  strcat( stErrBuff, "Invalid timeout specified" );      break;
        case EV_DSP_RCV_BAD_MEMORY           :  strcat( stErrBuff, "Invalid memory request");          break;
        case EV_DSP_RCV_BAD_SELECTION        :  strcat( stErrBuff, "Invalid selection" );              break;
        case EV_DSP_RCV_NO_SEQUENCE          :  strcat( stErrBuff, "No sequence found" );              break;
        case EV_DSP_RCV_TIMED_OUT            :  strcat( stErrBuff, "Timed out" );                      break;
        case EV_DSP_RCV_CAPTURE_NOT_DONE     : strcat( stErrBuff, "Capture not done" );               break;
        case EV_DSP_RCV_CALC_NOT_DONE        :  strcat( stErrBuff, "Calc not done" );                  break;
        case EV_DSP_RCV_INTERNAL_ERR         :  strcat( stErrBuff, "Internal dsp_rcv error");          break;
        case EV_DSP_RCV_OVERCONSTRAINED      :  strcat( stErrBuff, "Overconstrained capture selection");break;
        case EV_DSP_RCV_NO_DVM_MUX_MODE      :  strcat( stErrBuff, "Pattern does not support DvmMuxMode");break;
        case EV_DSP_RCV_INV_SETUP_REQ:
            strcat(stErrBuff, "Dpro4 compatibility mode: Invalid channel setup");
            break;
        case EV_DSP_RCV_IN_DPRO4_MODE:
            strcat(stErrBuff, "Dpro4 compatibility mode: Use 'initialize "
                   "dsp_receive' to return to 3GL+ mode");
            break;
        case EV_DSP_RCV_NO_CPM_FOUND: 
            strcat(stErrBuff, "Dpro4 compatibility mode: no CPM information found for "
                   "connected pingroup");
            break;
        default                         :  strcat( stErrBuff, "Unknown error" );                  break;
        }
    return stErrBuff;
    }


const char * ev_DSP_Rcv_compiler_msg ( void )
{
    static const char *okayBuff = "\n\t--- No errors ---";
    return *errBuff ? errBuff : okayBuff;
}

        // routine to return pin groups known to DPRO
ev_DSP_Rcv_status ev_DSP_Rcv_get_pin_groups ( long *numVals, char ***pinGroupNames )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    char  **pinGroupList;
    PtrDproTH  pDproTH = GetCurrDproTHPtr();
    PtrDproPG  pTmp = NULL;
    long idx;
    if ( NULL == pDproTH )
    {
        return EV_DSP_RCV_BAD_HEAD;
    }

    pTmp = pDproTH->pPinGroups;
    // go through the list once to get number of entries
    for ( idx = 0; pTmp != NULL; pTmp = pTmp->pNext, idx++ )
    {
    }
    *numVals = idx;
    pTmp = pDproTH->pPinGroups;
    pinGroupList = (char **)malloc( *numVals * sizeof( char * ) );
    // go through list again to load up the array
    for ( idx = 0; idx < *numVals; pTmp = pTmp->pNext, idx++ )
    {
        pinGroupList[ idx ] = pTmp->name;
    }
    *pinGroupNames = pinGroupList;

    return status;
}

        // routine to return modules given a pin group
ev_DSP_Rcv_status ev_DSP_Rcv_get_modules ( char *pinGrpName, long *numVals, char ***modNames )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    char  **moduleList;
    long idx;
    ClearReturnStatus();
    ClearDproError();
    PtrDproPG pCurr = GetDproPinGroup( pinGrpName );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error get DSP Receive module:\nPin Group '%s' not known to DSP Receive", EV_NS ( pinGrpName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    PtrDproModObj pTmp = pCurr->pgSites[ 0 ].pgPattern.pModules;
    // go through the list once to get number of entries
    for ( idx = 0; pTmp != NULL; pTmp = pTmp->pNext, idx++ )
    {
    }
    *numVals = idx;
    pTmp = pCurr->pgSites[ 0 ].pgPattern.pModules;
    moduleList = (char **)malloc( *numVals * sizeof( char * ) );
    // go through list again to load up the array
    for ( idx = 0; idx < *numVals; pTmp = pTmp->pNext, idx++ )
    {
        moduleList[ idx ] = pTmp->name;
    }
    *modNames = moduleList;

    return status;
}

        // routine to return variables given a pin group and module
        // if module is NULL, return global variables
ev_DSP_Rcv_status ev_DSP_Rcv_get_variables ( char *pinGrpName, char *modName, long *numVals, DproVars **varNames )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    DproVars  *varList;
    long idx;
    long numVars  = 0;
    long numCapts = 0;
    boolean globalVar = FALSE;

    ClearReturnStatus();
    ClearDproError();
    PtrDproPG pDPG = GetDproPinGroup( pinGrpName );
    if ( NULL == pDPG )
    {
        sprintf( errBuff, "Error get DSP Receive variables:\nPin Group '%s' not known to DSP Receive", EV_NS ( pinGrpName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    // any available site will do and this one always exists
    dpro_current_site = 0;
    PtrDataVar pVar    = NULL;
    PtrDataVar pVarSt  = NULL;
    PtrCaptObj pCapt   = NULL;
    PtrCaptObj pCaptSt = NULL;
    if ( modName != NULL )
    {
        PtrDproModObj pMod = (PtrDproModObj)GetDproModule( modName );
        if ( NULL == pMod )
        {
            sprintf( errBuff, "Error get DSP Receive variables:\nModule '%s' does not exist for Pin Group '%s' ", modName, pinGrpName );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_MODULE;
            return status;
        }
        pVarSt   = pMod->pDataVars;
        numVars  = pMod->numDataVars;
        pCaptSt  = pMod->pCaptObjs;
        numCapts = pMod->numCaptures;
        globalVar = FALSE;
    }
    else
    {
        PtrDproPatrn  pCurr = GetCurrDproPatrn();
        pVarSt   = pCurr->pGblVars;
        numVars  = pCurr->numGblVars;
        pCaptSt  = pCurr->pGblCapt;
        numCapts = pCurr->numGblCapts;
        globalVar = TRUE;
    }

    // go through the list once to get number of entries
    pCapt = pCaptSt;
    pVar  = pVarSt;
    for ( idx = 0; pVar != NULL; pVar = globalVar ? pVar->pNxtGlob : pVar->pNext, idx++ )
    {
    }
    numVars = idx;
    // go through the list once to get number of entries
    for ( idx = 0; pCapt != NULL; pCapt = globalVar ? pCapt->pNxtGlob : pCapt->pNext, idx++ )
    {
    }
    numCapts = idx;

    *numVals = numVars + numCapts;
    varList = (DproVars *)malloc( *numVals * sizeof( DproVars ) );
    // go through list again to load up the array
    pCapt = pCaptSt;
    pVar  = pVarSt;
    for ( idx = 0; idx < numCapts; pCapt = globalVar ? pCapt->pNxtGlob : pCapt->pNext, idx++ )
    {
        varList[ idx ].varType = O_CAPTURE;
        varList[ idx ].varKind = DV_INTEG_VAR;
        varList[ idx ].varSize = pCapt->samples;
        varList[ idx ].varName = pCapt->name;
    }
    // go through list again to load up the array
    for ( idx = 0; idx < numVars; pVar = globalVar ? pVar->pNxtGlob : pVar->pNext, idx++ )
    {
        varList[ numCapts + idx ].varType = O_VAR;
        varList[ numCapts + idx ].varKind = pVar->varType & DV_TYPE_MASK;
        varList[ numCapts + idx ].varSize = pVar->varElements;
        varList[ numCapts + idx ].varName = pVar->name;
    }
    *varNames = varList;

    return status;
}

        // routine to return variable data given pin group, module, and variable name
        // if module is NULL, return global variable data
ev_DSP_Rcv_status ev_DSP_Rcv_get_data ( char *pinGrpName, char *modName, char *varName, 
                        short siteNum, long startIdx, long endIdx, void **pData, LCOUNT *numDataPts, WORD *dataType )
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    char    varExpr[ 256 ];
    char    *varBuff = varExpr;
    void    *pVData = NULL;
    LCOUNT  numData = 0;

    *numDataPts = 0;
    ClearReturnStatus();
    ClearDproError();

    PtrDproPG pCurr = GetDproPinGroup( pinGrpName );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error get DSP Receive data:\nPin Group '%s' not known to DSP Receive", EV_NS ( pinGrpName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }

    // check validity of the site
    if ( ( siteNum < 1 ) || ( siteNum > MAX_SITES ) )
    {
        sprintf( errBuff, "Error get DSP Receive data:\nSite must be 1 to %d inclusive", MAX_SITES );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_SITE;
        return status;
    }

    // check if site is active
    dpro_current_site = siteNum - 1;
    int  activeSites = GetActiveSitesWr();

    if ( ! ( activeSites & ( 1 << dpro_current_site ) ) )
    {
	// LTXun22635 - no need to get all excited and send a message
	//  		just return the error and deal with it above
        //sprintf( errBuff, "Error get DSP Receive data:\n\tSite %d is not active", siteNum );
        //tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_SITE;
        return status;
    }

    memset( varExpr, 0, sizeof( varExpr ) );
    if ( modName != NULL )
    {
        strcat( varExpr, modName );
        strcat( varExpr, ":" );
    }
    
    strcat( varExpr, varName );
    strcat( varExpr, ";" );

    pVData = GetDproVariable( dpro_current_site, varExpr, &numData, dataType );
    if ( numData == 0 || !(*dataType & DV_TYPE_MASK)) //== /*NULL == pVData )
    {
        sprintf( errBuff, "Error get DSP Receive data:\ncan't read data for variable '%s' in Pin Group '%s'", varExpr, EV_NS ( pinGrpName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_DATA_ERROR;
        return status;
    }

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    if ( numData > 1 )          // it this is a scalar or array ?
    {
        if ( ( startIdx < 1 ) || ( endIdx < startIdx ) )
        {
            sprintf( errBuff, "Error get DSP Receive data:\n\tStart and end"
                     " index not consistent for array variable '%s' in Pin Group '%s'", varExpr, EV_NS ( pinGrpName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_DATA_ERROR;
            return status;
        }
    }
    else
    {
        if ( ( startIdx > 0 ) || ( endIdx > 0 ) )
        {
            sprintf( errBuff, "Error get DSP Receive data:\n\tStart and end"
                     " index should be 0 for scalar variable '%s' in Pin Group '%s'", varExpr, EV_NS ( pinGrpName) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_DATA_ERROR;
            return status;
        }
    }

    if ( startIdx > numData )
    {
        sprintf( errBuff, "Error get DSP Receive data:\n\tStart index extends"
                 " beyond data for variable '%s' in Pin Group '%s'", varExpr, EV_NS ( pinGrpName) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_DATA_ERROR;
        return status;
    }

    if ( endIdx > numData )
    {
        sprintf( errBuff, "Error get DSP Receive data:\n\tEnd index extends"
                 " beyond data for variable '%s' in Pin Group '%s'", varExpr, EV_NS ( pinGrpName) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_DATA_ERROR;
        return status;
    }

    // clear the ; in the expression
    char *ch = (char*)strchr( varExpr, ';' );
    if ( ch != NULL ) *ch = '\0';
   
    EVO_PinGroup   *group = (EVO_PinGroup *)TR_FindSymbol( pinGrpName, EV_PIN_GROUP );
    EV_Pgid   evPgid;

    if ( NULL != group )
    {
        evPgid = EV_Pgid( group->GetGroupID() );
    }
    else
    {
        EVO_Pin *pin = (EVO_Pin *)TR_FindSymbol( pinGrpName, EV_PIN );
        if ( NULL != pin )
        {
            evPgid = EV_Pgid( pin->GetPinNumber() );
        }
    }
    int pgid = (int)evPgid;

    switch( *dataType )
    {
        case  DV_INTEG_VAR :
        {
            ev_multi_int32  *pLData = new ev_multi_int32 [ numData ];
            *numDataPts = endIdx - startIdx + 1;

            long  *pValues = ( long * )malloc( *numDataPts * sizeof( long ) );
            int siteMask = 1 << ( siteNum - 1);
            status = ev_DSP_Rcv_read_variable( pgid, varBuff, pLData, (LWORD)numData, siteMask );
            if ( EV_DSP_RCV_SUCCESS == status )
            {
                int val1 = ( startIdx > 0 ) ? startIdx - 1 : 0;

                for ( int idx = 0; idx < *numDataPts; idx++ )
                {
                    pValues[ idx ] = pLData[ val1 + idx ].GetValue( siteNum );
                }
                *pData = pValues;
            }
            else
            {
                *numDataPts = 0;
                *pData = NULL;
            }
            delete [] pLData;
            break;
        }

        case  DV_FLOAT_VAR :
        {
            ev_multi_float  *pFData = new ev_multi_float [ numData ];
            *numDataPts = endIdx - startIdx + 1;

            float  *pValues = ( float * )malloc( *numDataPts * sizeof( float ) );
            int siteMask = 1 << ( siteNum - 1);
            status = ev_DSP_Rcv_read_variable( pgid, varBuff, pFData, (LWORD)numData, siteMask );
            if ( EV_DSP_RCV_SUCCESS == status )
            {
                int val1 = ( startIdx > 0 ) ? startIdx - 1 : 0;

                for ( int idx = 0; idx < *numDataPts; idx++ )
                {
                    pValues[ idx ] = pFData[ val1 + idx ].GetValue( siteNum );
                }
                *pData = pValues;
            }
            else
            {
                *numDataPts = 0;
                *pData = NULL;
            }
            delete [] pFData;
            break;
        }

        case  DV_DOUBLE_VAR :
        {
            ev_multi_double  *pDData = new ev_multi_double [ numData ];
            *numDataPts = endIdx - startIdx + 1;

            double  *pValues = ( double * )malloc( *numDataPts * sizeof( double ) );
            int siteMask = 1 << ( siteNum - 1);
            status = ev_DSP_Rcv_read_variable( pgid, varBuff, pDData, (LWORD)numData, siteMask );
            if ( EV_DSP_RCV_SUCCESS == status )
            {
                int val1 = ( startIdx > 0 ) ? startIdx - 1 : 0;

                for ( int idx = 0; idx < *numDataPts; idx++ )
                {
                    pValues[ idx ] = pDData[ val1 + idx ].GetValue( siteNum );
                }
                *pData = pValues;
            }
            else
            {
                *numDataPts = 0;
                *pData = NULL;
            }
            delete [] pDData;
            break;
        }

        default :
        {
            *pData = NULL;
            *numDataPts = 0;
            status = EV_DSP_RCV_DATA_ERROR;
            break;
        }
    }

    return status;
}


// routine to add capture locations (strobes)
ev_DSP_Rcv_status ev_DSP_Rcv_add_capture_location(int pgid, ev_DSP_Rcv_location *pLoc)
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid evPgid( pgid );

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_add_capture_location ( %s )\n", evPgid.GetExprString() );
        }
#endif
    ClearReturnStatus();
    ClearDproError();
    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error add DSP Receive capture location:\nInvalid Pin Group specified" );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }
    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    PtrDproPG  pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
        {
        boolean ok = AddDproPinGroup( pinString );
        if ( ! ok )
            {
            sprintf(errBuff, "Error add DSP Receive capture location:\ncan't add Pin Group '%s' to DSP Receive",
                    EV_NS(pinString));
            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
            return EV_DSP_RCV_BAD_PGID;
            }
        pCurr = GetDproPinGroup( pinString );
        }
    pCurr->pgid    = pgid;
    pCurr->numPins = evPgid.NumPins();
    
#ifdef DEBUG_MSG_1
    printf( " ===> capture loc :  seq 0x%lx : thr 0x%lx : pat 0x%lx : dvm mode %d : numLoc %d : ", 
            pLoc->sequenceId, pLoc->threadId, pLoc->patternId, pLoc->dvmMuxAble, pLoc->numLoc );
#ifdef DEBUG_ALL_DATA
    for ( int idx1 = 0; idx1 < pLoc->numLoc; idx1++ )
        {
        printf( "  %d", pLoc->physAddr[ idx1 ] );
        }
#endif
    printf( "\n" );
#endif

    PtrDspRcvLoc pDRL = GetDspRcvLoc( pCurr->pStrbList, pLoc->sequenceId, pLoc->threadId );
    if ( NULL != pDRL )
        {
        DeleteDspRcvLoc( &(pCurr->pStrbList), &(pCurr->numStrbList), pDRL );
        }

    // AddDspRcvLoc was changed to keep the ev_DSP_Rcv_location ptr it was passed, rather than
    // copying the data, due to memory fragmentation issues in the dpro driver.  This same
    // routine is used here, so now we must make a copy of the pointer before we pass it in.
    // We do not free pLocCopy here unless AddDspRcvLoc fails
    LWORD loc_size = sizeof(ev_DSP_Rcv_location) + ((pLoc->numLoc - 1) * sizeof(LWORD));
    ev_DSP_Rcv_location *pLocCopy = (ev_DSP_Rcv_location *)malloc(loc_size);
    if (NULL == pLocCopy)
        {
        sprintf(errBuff, "Error add DSP Receive capture location:\nunable to allocate memory");
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_MEMORY;
        }
    memcpy(pLocCopy, pLoc, loc_size);

    if (!AddDspRcvLoc(pCurr, L_CAPTURE, pLocCopy, &(pCurr->pStrbList), &(pCurr->numStrbList)))
        {
        free(pLocCopy);
sprintf(errBuff, "Error add DSP Receive capture location:\ncan't add capture strobe location(s) for '%s'",
                EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_LOC;
        }

    // keep shadow copy of cpm stuff so we can restore it later
    // this routine already just copies pLoc, so we don't need to make another copy to pass in here, as
    // in the AddDspRcvLoc() case.
    if (status = ev_DSP_Rcv_add_shadow_cpm(pgid, STROBE_CPM, "", pLoc))
        {
        return status;  // bail out if status is not EV_DSP_RCV_SUCCESS  (error was displayed in called routine)
        }

    if (status == EV_DSP_RCV_SUCCESS)
        {
        //      create action packets to send to DSP Receive
        evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;
        status = UpdatePinGroupPins( pgid, ActPkt );
        if ( EV_DSP_RCV_SUCCESS == status )
            {
            int  pinStringLen   = strlen( pinString ) + 1;
            int  locSize = sizeof( ev_DSP_Rcv_location ) + ( ( pLoc->numLoc - 1 ) * sizeof( LWORD ) );
            int  pktLgth = DataHdr3GLPSz + pinStringLen + locSize + 4;
            char *pTmsMsg = (char *)alloca( pktLgth );
            DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

            //  create an action packet which creates or updates a capture
            memset( pTmsMsg, 0, pktLgth );
            pDproAction->packetClass = dspRcvPktClass;
            pDproAction->function    = DSP_Rcv_add_capture_event;
            pDproAction->siteInfo    = GetLoadedSitesWr();
            pDproAction->status      = 0;
            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

            strcpy ( (pTmsMsg + DataHdr3GLPSz), pinString );
            int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 1;

            // want to get to a long word boundary to prevent segmentation fault
            int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
            int  idx;
            for ( idx = 0; idx < longRnd; idx++ )
                {
                strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
                }
            strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
            stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );

			if ( ! tr_sp->hwp_to_hw)
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = pLoc->sequenceId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = pLoc->threadId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = pLoc->patternId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = pLoc->dvmMuxAble;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 16)) = pLoc->numLoc;
				for ( idx = 0; idx < pLoc->numLoc; idx++ )
                {
					*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 20 + (idx * 4 ))) 
																	= pLoc->physAddr[ idx ];
                }
			}
			else
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = htonl( pLoc->sequenceId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = htonl( pLoc->threadId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = htonl( pLoc->patternId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = htonl( pLoc->dvmMuxAble );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 16)) = htonl( pLoc->numLoc );
				for ( idx = 0; idx < pLoc->numLoc; idx++ )
                {
					*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 20 + (idx * 4 ))) 
																	= htonl( pLoc->physAddr[ idx ] );
                }
			}
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            ActPkt.Send( ev_GetDPROInfo().CurrBitMask() );
            status = retStatus;
            }
        }

    return status;
    }


// routine to add bank switch locations
ev_DSP_Rcv_status ev_DSP_Rcv_add_bnk_sw_location ( int pgid, const char *captureName, ev_DSP_Rcv_location *pLoc )
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid evPgid( pgid );

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_add_bnk_sw_location ( %s, %s )\n", 
                 evPgid.GetExprString(), EV_NS( captureName ) );
        }
#endif
    ClearReturnStatus();
    ClearDproError();
    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error add DSP Receive bank switch location:\nInvalid Pin Group specified." );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }
    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    PtrDproPG  pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
        {
        boolean ok = AddDproPinGroup( pinString );
        if ( ! ok )
            {
            sprintf( errBuff, "Error add DSP Receive bank switch location:\ncan't add Pin Group '%s' to DSP Receive",
                     EV_NS( pinString ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            return EV_DSP_RCV_BAD_PGID;
            }
        pCurr = GetDproPinGroup( pinString );
        }
    pCurr->pgid    = pgid;
    pCurr->numPins = evPgid.NumPins();
    
#ifdef DEBUG_MSG_1
    printf( " ===> bank sw loc :  seq 0x%lx : thr 0x%lx : pat 0x%lx : dvm mode %d : numLoc %d : ", 
            pLoc->sequenceId, pLoc->threadId, pLoc->patternId, pLoc->dvmMuxAble, pLoc->numLoc );
#ifdef DEBUG_ALL_DATA
    for ( int idx1 = 0; idx1 < pLoc->numLoc; idx1++ )
        {
        printf( "  %d", pLoc->physAddr[ idx1 ] );
        }
#endif
    printf( "\n" );
#endif

    PtrCaptMemEntry pCME = GetCaptMemEntry( pinString, (char *)captureName );
    if ( NULL == pCME )
        {
        if ( ! AddCaptMemEntry( pinString, (char *)captureName ) ) 
            {
            sprintf(errBuff, "Error add DSP Receive bank switch location:\ncan't add bank switch for '%s:%s' ",
                    EV_NS( pinString ), EV_NS( captureName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            return EV_DSP_RCV_BAD_LOC;
            }
        }
    pCME = GetCaptMemEntry( pinString, (char *)captureName );

    PtrDspRcvLoc pDRL = GetDspRcvLoc( pCME->pBnkSwtchLocs, pLoc->sequenceId, pLoc->threadId );
    if ( NULL != pDRL )
        {
        DeleteDspRcvLoc( &(pCME->pBnkSwtchLocs), &(pCME->numBnkSwtchLocs), pDRL );
        }

    // AddDspRcvLoc was changed to keep the ev_DSP_Rcv_location ptr it was passed, rather than
    // copying the data, due to memory fragmentation issues in the dpro driver.  This same
    // routine is used here, so now we must make a copy of the pointer before we pass it in.
    // We do not free pLocCopy here unless AddDspRcvLoc fails
    LWORD loc_size = sizeof(ev_DSP_Rcv_location) + ((pLoc->numLoc - 1) * sizeof(LWORD));
    ev_DSP_Rcv_location *pLocCopy = (ev_DSP_Rcv_location *)malloc(loc_size);
    if (NULL == pLocCopy)
        {
        sprintf(errBuff, "Error add DSP Receive capture location:\nunable to allocate memory");
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_MEMORY;
        }
    memcpy(pLocCopy, pLoc, loc_size);

    if (!AddDspRcvLoc(pCurr, L_BANK_SW, pLocCopy, &(pCME->pBnkSwtchLocs), &(pCME->numBnkSwtchLocs)))
        {
        free(pLocCopy);
        sprintf(errBuff, "Error add DSP Receive bank switch location:\nError add bank switch location(s) "
                "for '%s:%s' ", EV_NS(pinString), EV_NS(captureName));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_LOC;
        }

    // keep shadow copy of cpm stuff so we can restore it later
    // this routine already just copies pLoc, so we don't need to make another copy to pass in here, as
    // in the AddDspRcvLoc() case.
    if (status = ev_DSP_Rcv_add_shadow_cpm(pgid, BS_CPM, captureName, pLoc))
        {
        return status;  // bail out if status is not EV_DSP_RCV_SUCCESS  (error was displayed in called routine)
        }

    if (status == EV_DSP_RCV_SUCCESS)
        {
        //      create action packets to send to DSP Receive
        evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;
        status = UpdatePinGroupPins( pgid, ActPkt );
        if ( EV_DSP_RCV_SUCCESS == status )
            {
            int  pinStringLen   = strlen( pinString ) + 1;
            int  captureNameLen = strlen( captureName ) + 1;
            int  locSize = sizeof( ev_DSP_Rcv_location ) + ( ( pLoc->numLoc - 1 ) * sizeof( LWORD ) );
            int  pktLgth = DataHdr3GLPSz + pinStringLen + captureNameLen + locSize + 4;
            char *pTmsMsg = (char *)alloca( pktLgth );
            DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

            //  create an action packet which creates or updates a capture
            memset( pTmsMsg, 0, pktLgth );
            pDproAction->packetClass = dspRcvPktClass;
            pDproAction->function    = DSP_Rcv_add_bank_sw_event;
            pDproAction->siteInfo    = GetLoadedSitesWr();
            pDproAction->status      = 0;
            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

            strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
            strcat ( (pTmsMsg + DataHdr3GLPSz), (char *)captureName );
            int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 1;

            // want to get to a long word boundary to prevent segmentation fault
            int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
            int idx;
            for ( idx = 0; idx < longRnd; idx++ )
                {
                strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
                }
            strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
            stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );

			if ( ! tr_sp->hwp_to_hw)
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = pLoc->sequenceId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = pLoc->threadId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = pLoc->patternId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = pLoc->dvmMuxAble;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 16)) = pLoc->numLoc;
				for ( idx = 0; idx < pLoc->numLoc; idx++ )
                {
					*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 20 + (idx * 4 ))) 
																	= pLoc->physAddr[ idx ];
                }
			}
			else
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = htonl( pLoc->sequenceId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = htonl( pLoc->threadId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = htonl( pLoc->patternId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = htonl( pLoc->dvmMuxAble );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 16)) = htonl( pLoc->numLoc );
				for ( idx = 0; idx < pLoc->numLoc; idx++ )
                {
					*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 20 + (idx * 4 ))) 
																	= htonl( pLoc->physAddr[ idx ] );
                }
			}

            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            ActPkt.Send( ev_GetDPROInfo().CurrBitMask() );
            status = retStatus;
            }
        }

    return status;
    }


// routine to add end capture locations
ev_DSP_Rcv_status ev_DSP_Rcv_add_end_location ( int pgid, const char *captureName, ev_DSP_Rcv_location *pLoc )
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid evPgid( pgid );
    int   idx;

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_end_sw_location ( %s, %s )\n", 
                 evPgid.GetExprString(), EV_NS( captureName ) );
        }
#endif
    ClearReturnStatus();
    ClearDproError();
    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error add DSP Receive end capture location:\nInvalid Pin Group specified" );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }
    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    PtrDproPG  pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
        {
        boolean ok = AddDproPinGroup( pinString );
        if ( ! ok )
            {
            sprintf(errBuff, "Error add DSP Receive end capture location:\ncan't add Pin Group '%s' to DSP Receive",
                    EV_NS( pinString ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            return EV_DSP_RCV_BAD_PGID;
            }
        pCurr = GetDproPinGroup( pinString );
        }
    pCurr->pgid    = pgid;
    pCurr->numPins = evPgid.NumPins();
    
#ifdef DEBUG_MSG_1
    printf( " ===> end cap loc :  seq 0x%lx : thr 0x%lx : pat 0x%lx : dvm mode %d : numLoc %d : ", 
            pLoc->sequenceId, pLoc->threadId, pLoc->patternId, pLoc->dvmMuxAble, pLoc->numLoc );
#ifdef DEBUG_ALL_DATA
    for ( idx = 0; idx < pLoc->numLoc; idx++ )
        {
        printf( "  %d", pLoc->physAddr[ idx ] );
        }
#endif
    printf( "\n" );
#endif

    PtrCaptMemEntry pCME = GetCaptMemEntry( pinString, (char *)captureName );
    if ( NULL == pCME )
        {
        if ( ! AddCaptMemEntry( pinString, (char *)captureName ) ) 
            {
            sprintf(errBuff, "Error add DSP Receive end capture location:\ncan't add end capture for '%s:%s' ",
                    EV_NS( pinString ), EV_NS( captureName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            return EV_DSP_RCV_BAD_LOC;
            }
        }
    pCME = GetCaptMemEntry( pinString, (char *)captureName );

    PtrDspRcvLoc pDRL = GetDspRcvLoc( pCME->pEndCaptLocs, pLoc->sequenceId, pLoc->threadId );
    if ( NULL != pDRL )
        {
        DeleteDspRcvLoc( &(pCME->pEndCaptLocs), &(pCME->numEndCaptLocs), pDRL );
        }

    // AddDspRcvLoc was changed to keep the ev_DSP_Rcv_location ptr it was passed, rather than
    // copying the data, due to memory fragmentation issues in the dpro driver.  This same
    // routine is used here, so now we must make a copy of the pointer before we pass it in.
    // We do not free pLocCopy here unless AddDspRcvLoc fails
    LWORD loc_size = sizeof(ev_DSP_Rcv_location) + ((pLoc->numLoc - 1) * sizeof(LWORD));
    ev_DSP_Rcv_location *pLocCopy = (ev_DSP_Rcv_location *)malloc(loc_size);
    if (NULL == pLocCopy)
        {
        sprintf(errBuff, "Error add DSP Receive capture location:\nunable to allocate memory");
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_MEMORY;
        }
    memcpy(pLocCopy, pLoc, loc_size);

    if (!AddDspRcvLoc(pCurr, L_END_CAP, pLocCopy, &(pCME->pEndCaptLocs), &(pCME->numEndCaptLocs)))
        {
        free(pLocCopy);
        sprintf(errBuff, "Error add DSP Receive end capture location:\ncan't add end capture "
                "location(s) for '%s:%s' ", EV_NS(pinString), EV_NS(captureName));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_LOC;
        }

    // keep shadow copy of cpm stuff so we can restore it later
    // this routine already just copies pLoc, so we don't need to make another copy to pass in here, as
    // in the AddDspRcvLoc() case.
    if (status = ev_DSP_Rcv_add_shadow_cpm(pgid, EL_CPM, captureName, pLoc))
        {
        return status;  // bail out if status is not EV_DSP_RCV_SUCCESS  (error was displayed in called routine)
        }

    if (status == EV_DSP_RCV_SUCCESS)
        {
        //      create action packets to send to DSP Receive
        evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;
        status = UpdatePinGroupPins( pgid, ActPkt );
        if ( EV_DSP_RCV_SUCCESS == status )
            {
            int  pinStringLen   = strlen( pinString ) + 1;
            int  captureNameLen = strlen( captureName ) + 1;
            int  locSize = sizeof( ev_DSP_Rcv_location ) + ( ( pLoc->numLoc - 1 ) * sizeof( LWORD ) );
            int  pktLgth = DataHdr3GLPSz + pinStringLen + captureNameLen + locSize + 4;
            char *pTmsMsg = (char *)alloca( pktLgth );
            DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

            //  create an action packet which creates or updates a capture
            memset( pTmsMsg, 0, pktLgth );
            pDproAction->packetClass = dspRcvPktClass;
            pDproAction->function    = DSP_Rcv_add_end_capture;
            pDproAction->siteInfo    = GetLoadedSitesWr();
            pDproAction->status      = 0;
            pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

            strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
            strcat ( (pTmsMsg + DataHdr3GLPSz), (char *)captureName );
            int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 1;

            // want to get to a long word boundary to prevent segmentation fault
            int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
            for ( idx = 0; idx < longRnd; idx++ )
                {
                strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
                }
            strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
            stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );

			if ( ! tr_sp->hwp_to_hw)
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = pLoc->sequenceId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = pLoc->threadId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = pLoc->patternId;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = pLoc->dvmMuxAble;
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 16)) = pLoc->numLoc;
				for ( idx = 0; idx < pLoc->numLoc; idx++ )
                {
					*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 20 + (idx * 4 ))) 
																		= pLoc->physAddr[ idx ];
                }
			}
			else
			{
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)     ) = htonl( pLoc->sequenceId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  4)) = htonl( pLoc->threadId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength +  8)) = htonl( pLoc->patternId );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 12)) = htonl( pLoc->dvmMuxAble );
				*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 16)) = htonl( pLoc->numLoc );
				for ( idx = 0; idx < pLoc->numLoc; idx++ )
                {
					*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength + 20 + (idx * 4 ))) 
																		= htonl( pLoc->physAddr[ idx ] );
                }
			}
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            ActPkt.Send( ev_GetDPROInfo().CurrBitMask() );
            status = retStatus;
            }
        }

    return status;
    }


// synchronization routines
ev_DSP_Rcv_status ev_DSP_Rcv_wait_capture ( int pgid, const char *captureExpr, float timeOut )
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid evPgid( pgid );

#ifdef  DEBUG_MSG
    if ( evPgid.Valid() )
        {
        fprintf( stdout, "\n    ===> ev_DSP_Rcv_wait_capture ( %s, %s )\n", 
                 evPgid.GetExprString(), EV_NS( captureExpr ) );
        }
#endif
    ClearReturnStatus();
    ClearDproError();
    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) ) )
        {
        sprintf( errBuff, "Error wait for DSP Receive capture:\nInvalid Pin Group specified for capture '%s'", EV_NS( captureExpr ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }
    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    if ( ! GetDproPinGroup( pinString ) )
        {
        sprintf( errBuff, "Error wait for DSP Receive capture:\nPin Group '%s' not known to DSP Receive", pinString );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        return EV_DSP_RCV_BAD_PGID;
        }
    
    // if may be that the capture name is specified with the module name
    // if it is, detect the module name and through it away
    // captures are global and do not need module scoping

    char *captureName;
    char *ch = (char*)strchr( captureExpr, ':' );

    if ( ch )
        {
        captureName = ch + 1;           // the : indicates a module name present so point past it
        }
    else
        {
        captureName = (char *)captureExpr;      // no module name detected so use as is
        }

#ifdef  DEBUG_MSG_1
    printf( "    wait capture : captureExpr '%s' : captureNam '%s'\n", EV_NS( captureExpr ), EV_NS( captureName ) );
#endif

    // captures for all sites use a single timer
    // may need to modify this if captures can't be done in parallel

    struct timeval tStart;
    gettimeofday( &tStart, NULL );

    int  pinStringLen   = strlen( pinString ) + 1;
    int  captureNameLen = strlen( captureName ) + 1;
    int  pktLgth = DataHdr3GLPSz + pinStringLen + captureNameLen + 4;
    char *pTmsMsg = (char *)alloca( pktLgth );
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

    //  create an action packet which interrogates captures
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_wait_for_capture;
    pDproAction->siteInfo    = 0;
    pDproAction->status      = 0;
    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), captureName );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 1;

    PtrCaptObj pCapt = NULL;
    int  activeSites = GetActiveSitesWr();

    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
        {
        if ( activeSites & ( 1 << dpro_current_site ) )
            {
            //  create action packet to send to DSP Receive
            evt_TMSActionPacket ActPkt(WaitReturnStatus);

            // CAPTURE must already exist and will always be global
            PtrObjHdr  pObj = GetDproModObj( NULL, O_CAPTURE, captureName );
            if ( NULL == pObj )
                {
                sprintf( errBuff, "Error wait for DSP Receive capture:\nCapture"
                         " '%s' does not exist for pin group '%s'\n%s", 
                         EV_NS( captureName ), EV_NS(pinString), EV_NS(GetDproError()) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                                   "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_CAPTURE;
                break;
                }
            pDproAction->siteInfo = dpro_current_site;
            ActPkt.Add((DataHeader3GLP *)pTmsMsg);
            struct timeval tNow;
            float timeLapse;
            do
                {
                ActPkt.Send(ev_GetDPROInfo().CurrBitMask());
                status = retStatus;
                if (status != EV_DSP_RCV_CAPTURE_NOT_DONE)
                    {
                    gettimeofday(&tNow, NULL);
                    timeLapse = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1e-6);
                    break;
                    }

                struct timespec  tDelay = {0, 1000000L};   // 1 ms wait
                nanosleep(&tDelay, NULL);

                gettimeofday( &tNow, NULL );
                timeLapse = ( tNow.tv_sec - tStart.tv_sec ) + ( ( tNow.tv_usec - tStart.tv_usec ) * 1e-6 );

                } while ((timeLapse < timeOut) || (timeOut == 0.0));

#ifdef  DEBUG_MSG_1
            fprintf(stdout, "   timeOut %f : timeLapse %f \n", timeOut, timeLapse );
            fprintf(stdout, "   Wait for capture took %f secs for site %d : status %d\n", 
                    timeLapse, dpro_current_site + 1, status );
#endif
            }
        }

    //if (status == EV_DSP_RCV_CAPTURE_NOT_DONE)
    //    fprintf(stdout, ">>>>> capture timed out\n");
    //else if (status == EV_DSP_RCV_SUCCESS)
    //    fprintf(stdout, ">>>>> capture complete\n");
    //else
    //    fprintf(stdout, ">>>>> other capture error: %d\n", (LWORD)status);

    // if we finished timing loop without success, this is a timeout
    if (status == EV_DSP_RCV_CAPTURE_NOT_DONE)  
        status = EV_DSP_RCV_TIMED_OUT;

    return status;
    }


ev_DSP_Rcv_status ev_DSP_Rcv_wait_calc(int pgid, const char *calcExpr, float timeOut)
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid evPgid(pgid);
    boolean timed_out = FALSE;

#ifdef  DEBUG_MSG
    if (evPgid.Valid())
        {
        fprintf(stdout, "\n    ===> ev_DSP_Rcv_wait_calc(%s, %s)\n", 
                evPgid.GetExprString(), EV_NS(calcExpr));
        }
#endif
    ClearReturnStatus();
    ClearDproError();
    if (!ev_DPROConfig::ValidGroup(evPgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn())))
        {
        sprintf(errBuff, "Error wait for DSP Receive calc:\nInvalid Pin Group specified for calc '%s'", EV_NS(calcExpr));
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_PGID;
        }
    char  pinString[ 128 ];
    strcpy ( pinString, evPgid.GetExprString() );
    if ( ! GetDproPinGroup( pinString ) )
        {
        sprintf(errBuff, "Error wait for DSP Receive capture:\nPin Group '%s' not known to DSP Receive", EV_NS(pinString));
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        return EV_DSP_RCV_BAD_PGID;
        }
    
    // if may be that the capture name is specified with the module name
    // if it is, detect the module name

    char moduleBuff[ TAG_SIZE ];
    memset(moduleBuff, 0, sizeof(moduleBuff));
    char *moduleName = NULL;
    char *calcName;
    char *ch = (char*)strchr( calcExpr, ':' );
    if ( ch )
        {
        strncpy( moduleBuff, calcExpr, (int)(ch - calcExpr) );
        moduleName = moduleBuff;
        calcName = ch + 1;              // the : indicates a module name present so point past it
        }
    else
        {
        moduleName = NULL;
        calcName = (char *)calcExpr;    // no module name detected so use as is
        }

#ifdef  DEBUG_MSG_1
    fprintf(stdout, "    wait calc : calcExpr '%s' : moduleName '%s' : calcName '%s'\n", 
            EV_NS( calcExpr ), EV_NS( moduleName ), EV_NS( calcName ) );
#endif

    // calcs for all sites use a single timer
    // may need to modify this if captures/calcs can't be done in parallel

    struct timeval tStart;
    gettimeofday(&tStart, NULL);

    int  pinStringLen   = strlen( pinString ) + 1;
    int  calcExprLen = strlen( calcExpr ) + 1;
    int  pktLgth = DataHdr3GLPSz + pinStringLen + calcExprLen + 4;
    char *pTmsMsg = (char *)alloca( pktLgth );
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;

    //  create an action packet which interrogates calcs
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_wait_for_calc;
    pDproAction->siteInfo    = 0;
    pDproAction->status      = 0;
    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), (char *)calcExpr );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 1;

    PtrCalcObj pCalc = NULL;
    int  activeSites = GetActiveSitesWr();
    //printf("tStart.tv_sec = %d   tStart.tv_usec = %ld\n", tStart.tv_sec, tStart.tv_usec);
    for ( dpro_current_site = 0; (!timed_out && (dpro_current_site < MAX_SITES)); dpro_current_site++ )
        {
        if (activeSites & (1 << dpro_current_site))
            {
            //  create action packet to send to DSP Receive
            evt_TMSActionPacket ActPkt ( WaitReturnStatus ) ;

            pDproAction->siteInfo = dpro_current_site;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            struct timeval tNow;
            float timeLapse;
            do
                {
                ActPkt.Send( ev_GetDPROInfo().CurrBitMask() );
                status = retStatus;

                if (status != EV_DSP_RCV_CALC_NOT_DONE)
                    {
                    //fprintf(stdout, "   non-NOT_DONE status, exiting loop\n");
                    gettimeofday(&tNow, NULL);
                    timeLapse = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
                    break;
                    }
            
                struct timespec  tDelay = {0, 1000000L};  // 1 ms sleep
                nanosleep(&tDelay, NULL);

                gettimeofday(&tNow, NULL);
                timeLapse = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
                //printf("   tNow.tv_sec = %d   tNow.tv_usec = %ld\n", tNow.tv_sec, tNow.tv_usec);
                //printf("   running wait time: %f secs\n", timeLapse);
                } while ((timeLapse < timeOut) || (timeOut == 0.0));

            if (timeLapse >= timeOut)
                {
                timed_out = TRUE;
                }
#ifdef  DEBUG_MSG_1
            fprintf(stdout, "  site %d   total timeLapse %f   timeOut %f\n",
                    dpro_current_site + 1, timeLapse, timeOut);
            fprintf(stdout,  "  site %d  ret status %d\n", dpro_current_site + 1, (LWORD)status);
#endif
            }
        }

    if (status == EV_DSP_RCV_CALC_NOT_DONE)
        {
        // if we finished timing loop without success, this is a timeout
        //fprintf(stdout, ">>>>> calc timed out\n");
        status = EV_DSP_RCV_TIMED_OUT;
        }
    else if (status == EV_DSP_RCV_SUCCESS)
        {
        //fprintf(stdout, ">>>>> calc complete\n");
        }
    else
        {
        //fprintf(stdout, ">>>>> other calc error: %d\n", status);
        }

    return status;
    }





boolean add_seq_to_list(LWORD **slistptr, LWORD &max, LWORD &cursize, LWORD seq)
    {
    if ((cursize+1) < max)
        {
        (*slistptr)[cursize++] = seq;
        return TRUE;
        }
    else
        {
        max += MAX_SEQS;

        *slistptr = (LWORD *)realloc(*slistptr, max);
        if (*slistptr == NULL)
            {
            max = 0;
            cursize = 0;
            return FALSE;
            }

        (*slistptr)[cursize++] = seq;
        return TRUE;
        }
    }


boolean seq_found(LWORD *slist, LWORD cursize, LWORD seq)
    {
    if (slist == NULL)
        return FALSE;

    for (int i = 0; i < cursize; i++)
        {
        if (slist[i] == seq)
            return TRUE;  // seq found
        }

    return FALSE;  // seq not found
    }


ev_DSP_Rcv_status ev_DSP_Rcv_list_captures(long *numCaptures, ev_PinGroupCaptureData **pinGroupCaptures,
                                           long action,  int pgid)
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    ev_DPROIntf       &DPRO  = ev_GetDPROInfo();
    EV_Pgid           evPgid(pgid);
    int idx;
    int idx2;
    LWORD *seqlist;
    LWORD maxseqs = MAX_SEQS;
    LWORD numseqs;
    WORD  numcapts;

    if ( ! ev_DPROConfig::ValidGroup(pgid, ev_RunTime.GetTestName(), "Listing Capturees" ) )
        {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
        }

    char pinString[128];
    strcpy(pinString, evPgid.GetExprString());

#ifdef  DEBUG_MSG
    fprintf(stdout, "\n    ===> ev_DSP_Rcv_list_captures( %s )\n", EV_NS(pinString));
#endif

    PtrDproPG pCurr = GetDproPinGroup(pinString);
    if (pCurr == NULL)
        {
        sprintf(errBuff, "Error list DSP Receive captures:\nPin Group '%s' not known to DSP Receive",
                EV_NS(pinString));
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        status = EV_DSP_RCV_BAD_PGID;
        return status;
        }

    dpro_current_site = 0;
    PtrDproPatrn pPatPG = GetCurrDproPatrn();
    PtrCaptObj   pCapt  = pPatPG->pGblCapt;

    if (pCapt && (pPatPG->numGblCapts > 0))
        {
        numcapts = pPatPG->numGblCapts;
        }
    else
        {
        // The pattern has no captures but we need one struct to return other data
        // such as strobe and clac info, so set numcapts = 1
        numcapts = 1;
        }

    // allocate a return structure for each capture which is present
    LWORD pgcdSize = sizeof(ev_PinGroupCaptureData) * numcapts;
    ev_PinGroupCaptureData *captList = (ev_PinGroupCaptureData *)malloc(pgcdSize);
    if (captList == NULL)
        {
        sprintf(errBuff, "Error list DSP Receive captures:\nNot enough memory while listing captures "
                "for Pin Group '%s' ", EV_NS(pinString));
        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
        status = EV_DSP_RCV_BAD_MEMORY;
        return status;
        }
    memset(captList, 0, pgcdSize);

    // make a list of all the capture/strobe locations - this is the same for every capture on the pg
    PtrDspRcvLoc  pDRL = NULL;
    LWORD currThrdId;
    LWORD currPatId;
    LWORD currSeqId;
    LWORD dvmMuxAble;; 
    LWORD currPhysLoc; 
    LWORD currStrLength = 1;   // initially 1 byte for /0 trailing NULL
    LWORD maxStrLength = MAX_CPM_BUF;  // arbitrary initial amount
    LWORD patnStrLength; 
    char *patString = NULL;
    char *strobelist = NULL;  // list of all strobe locs
    int strbCt=0;
    LWORD numStrobes = 0;  // number of strobes we've found

    // do CPM for strobes if user has requested it
    if (action & 0x8) // check DPRO_SW_PAT_CPM bit
        {
        strobelist = (char *)malloc(maxStrLength);
        if (strobelist == NULL)
            {
            sprintf(errBuff, "Error ev_DSP_Rcv_list_captures:\nMalloc error listing capture locations "
                    "for Pin Group '%s'", EV_NS(pinString));
            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
            status = EV_DSP_RCV_BAD_MEMORY;
	    
	    free(strobelist);
	    free(captList);
            return status;
            }

        *strobelist = '\0';  // initialize to empty string

        // alloc list to track sequences we've already gotten CPM for
        seqlist = (LWORD *)malloc(sizeof(LWORD)*MAX_SEQS);
        if (seqlist == NULL)
            {
            sprintf(errBuff, "Error ev_DSP_Rcv_list_captures:\nMalloc error listing capture locations "
                    "for Pin Group '%s'", EV_NS(pinString));
            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
            status = EV_DSP_RCV_BAD_MEMORY;
	    
	    free(captList);
            return status;
            }

        numseqs = 0;  // no seqs on list yet

        // for all DRL's in strobe list
        for (pDRL = pCurr->pStrbList; pDRL != NULL; pDRL = pDRL->pNextLoc)
            {
            currSeqId  = pDRL->loc->sequenceId;
            currThrdId = pDRL->loc->threadId;
            currPatId  = pDRL->loc->patternId;
            dvmMuxAble = pDRL->loc->dvmMuxAble;

            int numLocs = pDRL->loc->numLoc;
            //printf("pDRL: numLocs: %d\n", numLocs);

            if (!seq_found(seqlist, numseqs, currSeqId))  // only add CPM for sequences we haven't seen yet
                {
                if (!add_seq_to_list(&seqlist, maxseqs, numseqs, currSeqId))
                    {
                    sprintf(errBuff, "Error ev_DSP_Rcv_list_captures:\nMalloc error listing capture locations "
                            "for Pin Group '%s'", EV_NS(pinString));
                    tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                    status = EV_DSP_RCV_BAD_MEMORY;
		    
		    free(strobelist);
		    free(captList);
                    return status;
                    }

                // for all locs in DRL
                for (int loc = 0; loc < numLocs; loc++)
                    {
                    currPhysLoc = pDRL->loc->physAddr[loc];
#ifdef SHOW_LOCS
                    if (loc == 0)
                        printf("    Captures :\n");
					printf("        seq 0x%lx  thrd 0x%lx  pat 0x%lx:  dvm mode %d  loc  %u\n",
                           currSeqId, currThrdId, currPatId, dvmMuxAble, currPhysLoc);
#endif
                    // get str name of strobe location
                    patString = ev_DSP_Rcv_get_pat_loc_info(currThrdId, currPhysLoc);
                    patnStrLength = strlen(patString) + 1;  // +1 here accounts for # separator

                    if ((currStrLength + patnStrLength) > maxStrLength)  // if we need more space than we have alloc'd
                        {
                        // add greater of MAX_CPM_BUF and pat str size
                        maxStrLength += (patnStrLength > MAX_CPM_BUF) ? patnStrLength : MAX_CPM_BUF;  
                        strobelist = (char *)realloc(strobelist, maxStrLength);
                        if (strobelist == NULL)
                            {
                            sprintf(errBuff, "Error list DSP Receive captures:\nRealloc error listing capture "
                                    "locations for Pin Group '%s'", EV_NS(pinString));
                            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                            status = EV_DSP_RCV_BAD_MEMORY;
			    
			    free(captList);
                            return status;
                            }
                        }

                    strcat(strobelist, patString);  // add patString to strobelist
                    strcat(strobelist, "#");        // # separates strobe loc entries in string

                    strbCt++;
                    currStrLength += patnStrLength;  // track new current string size
                    }
                }  // if (!seq_found)
            else
                {
                //printf("sequence already on list - skipping CPM\n");
                }
            }

        numStrobes = strbCt;  // track number of strobes
        }
#ifdef  SHOW_LOCS
    printf( "\n numCaptures %d\n\n", strbCt);
#endif

    currStrLength = 1;   // initially 1 byte for /0 trailing NULL
    maxStrLength = MAX_CPM_BUF;  // arbitrary initial amount
    LWORD calcStrLength; 
    char *calcString = NULL;
    char *calclist = NULL;  // list of all calcs
    int calcCt=0;
    LWORD numCalcs = 0;  // number of calcs we've found

    PtrCalcObj pCalc = pPatPG->pGblCalc;

    // do calcs if user has requested them
    if (action & 0x10) // check DPRO_SW_PAT_CALC bit
        {
        calclist = (char *)malloc(maxStrLength);
        if (calclist == NULL)
            {
            sprintf(errBuff, "Error list DSP Receive captures:\nMalloc error listing calcs "
                    "for Pin Group '%s'", EV_NS(pinString));
            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
            status = EV_DSP_RCV_BAD_MEMORY;
	    
	    free(strobelist);
	    free(captList);
            return status;
            }

        *calclist = '\0';  // initialize to empty string
        for (idx = 0; pCalc != NULL; pCalc = pCalc->pNxtGlob, idx++)
            {
            calcString = pCalc->name;
            calcStrLength = strlen(calcString) + 1;  // +1 here accounts for # separator
            //printf("    Calc: %s\n", calcString);

            if ((currStrLength + calcStrLength) > maxStrLength)  // if we need more space than we have alloc'd
                {
                // add greater of MAX_CPM_BUF and calc str size
                maxStrLength += (calcStrLength > MAX_CPM_BUF) ? calcStrLength : MAX_CPM_BUF;  
                calclist = (char *)realloc(calclist, maxStrLength);
                if (calclist == NULL)
                    {
                    sprintf(errBuff, "Error list DSP Receive captures:\nRealloc error listing calcs "
                            "for Pin Group '%s'", EV_NS(pinString));
                    tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                    status = EV_DSP_RCV_BAD_MEMORY;
		    
		    free(strobelist);
		    free(captList);
                    return status;
                    }
                }

            strcat(calclist, calcString);  // add calcString to calclist
            strcat(calclist, "#");        // # separates calc entries in string

            calcCt++;
            currStrLength += calcStrLength;  // track new current string size
            }  // end for all calcs

        numCalcs = calcCt;  // track number of calcs
        //printf("numcalcs = %d\n", numCalcs);
        } // end if (action & 0x10)


    // if there is no captures defined, just fill in pingroup stuff, 
    // non-capture-specific info (ie: strobes and calc names), and generic
    // values for capture-specific stuff
    if (!pCapt)
        {
        ev_PinGroupCaptureData *pPGCD = captList;

        strcpy(pPGCD->captureName, " ");  // Use " " to indicate no captures defined
        strcpy(pPGCD->moduleName, "#");
        strcpy(pPGCD->calcName, " ");    // suppresses printing of (null) message from Envision

        pPGCD->samples  = 0;
        pPGCD->wordSize = (pCurr->numPins > 1) ? pCurr->numPins : 0;

        pPGCD->captureStr = strobelist;
        pPGCD->numCaptures = numStrobes;  // numCaptures here means CPM capture locs
        
        pPGCD->calcStr = calclist;
        pPGCD->numCalcs = numCalcs;

        if (pCurr->numPins > 1)
            {
            pPGCD->orientation = evS_Parallel;
            }
        else 
            {
            pPGCD->orientation = evS_LSBFirst;
            }

        pPGCD->isHistogram =  FALSE;
        pPGCD->measureMode = DPRO_Standard;

        // init cpm stuff to 0/NULL
        pPGCD->endCaptStr = NULL;
        pPGCD->numEndCaps  = 0;
        pPGCD->bnkSwtchStr = NULL;
        pPGCD->numBnkSws   = 0;
        }

    //
    // loop through all captures on this pin group
    //
    for (idx = 0; pCapt != NULL; pCapt = pCapt->pNxtGlob, idx++)
        {
        ev_PinGroupCaptureData *pPGCD = captList + idx;
        char *pModName = pCapt->pModule ? pCapt->pModule->name : NULL;

        strcpy(pPGCD->captureName, pCapt->name);
        strcpy(pPGCD->moduleName, pModName ? pModName : "#");
        if (isalnum(*(pCapt->calcName)))
            {
            strcpy(pPGCD->calcName, pCapt->calcName);
            }
        else if (pCapt->pCalc)
            {
            strcpy(pPGCD->calcName, pCapt->name);
            }
        else
            {
            strcpy(pPGCD->calcName, " ");    // suppresses printing of (null) message from Envision
            }
        pPGCD->samples  = pCapt->samples;
        pPGCD->wordSize = (pCurr->numPins > 1) ? pCurr->numPins : pCapt->wordSize;

        // this capture loc info is global to ALL captures on a pin group, so we just point to
        // the string built above rather than recompute it for each capture like for the end locs and bs's
        pPGCD->captureStr = strobelist;
        pPGCD->numCaptures = numStrobes;  // numCaptures here means CPM capture locs

        // the calc list is global to a pin group, so like with strobes, we just point to
        // the string built above rather than recompute it for each capture like for the end locs and bs's
        pPGCD->calcStr = calclist;
        pPGCD->numCalcs = numCalcs;

        if (pCurr->numPins > 1)
            {
            pPGCD->orientation = evS_Parallel;
            }
        else if (pCapt->orientation)
            {
            pPGCD->orientation = evS_LSBFirst;
            }
        else
            {
            pPGCD->orientation = evS_MSBFirst;
            }
        pPGCD->isHistogram =  pCapt->histogram;
        pPGCD->measureMode =  pCapt->measMode;

        // init cpm stuff to 0/NULL
        pPGCD->endCaptStr = NULL;
        pPGCD->numEndCaps  = 0;
        pPGCD->bnkSwtchStr = NULL;
        pPGCD->numBnkSws   = 0;

        // do CPM if user has requested it
        if (action & 0x8) // check DPRO_SW_PAT_CPM bit
            {
            // look for the end captures and bank switches
            // first need to find an entry with the capture name
            PtrCaptMemEntry pCME = pCurr->pCaptMemList;
            boolean  foundEntry = FALSE;
            for (idx2 = 0; pCME != NULL; pCME = pCME->pNextCaptMem)
                { 
                if (strcmp(pPGCD->captureName, pCME->name) == 0)
                    {
                    foundEntry = TRUE;
                    break;
                    }
                }
            if (foundEntry)
                {
                // look for the end capture locations
#ifdef  SHOW_LOCS
                printf( "    End Captures :\n");
#endif
                currStrLength = 1;   // initially 1 byte for /0 trailing NULL
                maxStrLength = MAX_CPM_BUF;  // arbitrary initial amount

                pPGCD->endCaptStr = (char *)malloc(maxStrLength);
                if (pPGCD->endCaptStr == NULL)
                    {
                    sprintf(errBuff, "Error list DSP Receive captures:\nMalloc error listing end capture "
                            "locations for Pin Group '%s', capture '%s'", EV_NS(pinString), EV_NS(pCapt->name));
                    tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                    status = EV_DSP_RCV_BAD_MEMORY;
		    
		    free(captList);
                    return status;
                    }

                *(pPGCD->endCaptStr) = '\0';  // initialize to empty string

                numseqs = 0; // reset sequence list

                // for all DRL's in End loc list
                for ( idx2 = 0, pDRL = pCME->pEndCaptLocs; pDRL != NULL; pDRL = pDRL->pNextLoc )
                    {
                    currSeqId  = pDRL->loc->sequenceId;
                    currThrdId = pDRL->loc->threadId;
                    currPatId  = pDRL->loc->patternId;
                    dvmMuxAble = pDRL->loc->dvmMuxAble;

                    int numLocs = pDRL->loc->numLoc;
                    //printf("pDRL: numLocs: %d\n", numLocs);

                    if (!seq_found(seqlist, numseqs, currSeqId))  // only add CPM for sequences we haven't seen yet
                        {
                        if (!add_seq_to_list(&seqlist, maxseqs, numseqs, currSeqId))
                            {
                            sprintf(errBuff, "Error ev_DSP_Rcv_list_captures:\nMalloc error listing capture locations "
                                    "for Pin Group '%s'", EV_NS(pinString));
                            tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                            status = EV_DSP_RCV_BAD_MEMORY;
			    
			    free(captList);
                            return status;
                            }

                        // for all locs in DRL
                        for (int loc = 0; loc < numLocs; loc++, idx2++)
                            {
                            currPhysLoc = pDRL->loc->physAddr[loc];
#ifdef  SHOW_LOCS
                            printf( "            thrd %u :  loc  %u\n",  currThrdId, currPhysLoc);
#endif
                            patString = ev_DSP_Rcv_get_pat_loc_info(currThrdId, currPhysLoc);
                            patnStrLength = strlen(patString) + 1;  // +1 here accounts for # separator

                            if ((currStrLength + patnStrLength) > maxStrLength)  // if we need more space than we have alloc'd
                                {
                                // add greater of MAX_CPM_BUF and pat str size
                                maxStrLength += (patnStrLength > MAX_CPM_BUF) ? patnStrLength : MAX_CPM_BUF;
                                pPGCD->endCaptStr = (char *)realloc(pPGCD->endCaptStr, maxStrLength);
                                if (pPGCD->endCaptStr == NULL)
                                    {
                                    sprintf(errBuff, "Error list DSP Receive captures:\nRealloc error listing end"
                                            "capture locations for Pin Group '%s', capture '%s'", 
                                            EV_NS(pinString), EV_NS(pCapt->name));
                                    tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                                    status = EV_DSP_RCV_BAD_MEMORY;
				    
				    free(captList);
                                    return status;
                                    }
                                }

                            strcat(pPGCD->endCaptStr, patString);  // add patString to endCaptStr
                            strcat(pPGCD->endCaptStr, "#");        // # separates strobe loc entries in string

                            currStrLength += patnStrLength;  // track new current string size
                            }
                        }  // if (!seq_found)
                    else
                        {
                        //printf("sequence already on list - skipping CPM\n");
                        }
                    }  // for all EL DRL's

                pPGCD->numEndCaps = idx2;  // record number of End cap locs found

#ifdef  SHOW_LOCS
                printf( "\n" );
#endif

                if (pCapt->histogram)
                    {
                    // look for the bank switch locations
#ifdef  SHOW_LOCS
                    printf("    Bank Switches :\n");
#endif
                    currStrLength = 1;   // initially 1 byte for /0 trailing NULL
                    maxStrLength = MAX_CPM_BUF;  // arbitrary initial amount

                    pPGCD->bnkSwtchStr = (char *)malloc(maxStrLength);
                    if (pPGCD->bnkSwtchStr == NULL)
                        {
                        sprintf(errBuff, "Error list DSP Receive captures:\nMalloc error listing bank switch "
                                "locations for Pin Group '%s', capture '%s'", EV_NS(pinString), EV_NS(pCapt->name));
                        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                        status = EV_DSP_RCV_BAD_MEMORY;
			
			free(captList);
                        return status;
                        }

                    *(pPGCD->bnkSwtchStr) = '\0';  // initialize to empty string

                    numseqs = 0; // reset sequence list

                    // for all DRL's in BS loc list
                    for (idx2 = 0, pDRL = pCME->pBnkSwtchLocs; pDRL != NULL; pDRL = pDRL->pNextLoc)
                        {
                        currSeqId  = pDRL->loc->sequenceId;
                        currThrdId = pDRL->loc->threadId;
                        currPatId  = pDRL->loc->patternId;
                        dvmMuxAble = pDRL->loc->dvmMuxAble;

                        int numLocs = pDRL->loc->numLoc;
                        //printf("pDRL: numLocs: %d\n", numLocs);

                        if (!seq_found(seqlist, numseqs, currSeqId))  // only add CPM for sequences we haven't seen yet
                            {
                            if (!add_seq_to_list(&seqlist, maxseqs, numseqs, currSeqId))
                                {
                                sprintf(errBuff, "Error ev_DSP_Rcv_list_captures:\nMalloc error listing capture locations "
                                        "for Pin Group '%s'", EV_NS(pinString));
                                tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                                status = EV_DSP_RCV_BAD_MEMORY;
				
				free(captList);
                                return status;
                                }

                            // for all locs in DRL
                            for (int loc = 0; loc < numLocs; loc++, idx2++)
                                {
                                currPhysLoc = pDRL->loc->physAddr[ loc ];
#ifdef  SHOW_LOCS
                                printf("            thrd %u :  loc  %u\n",  currThrdId, currPhysLoc);
#endif
                                patString = ev_DSP_Rcv_get_pat_loc_info(currThrdId, currPhysLoc);
                                patnStrLength = strlen(patString) + 1;  // +1 here accounts for # separator

                                if ((currStrLength + patnStrLength) > maxStrLength)  // if we need more space than we have alloc'd
                                    {
                                    // add greater of MAX_CPM_BUF and pat str size
                                    maxStrLength += (patnStrLength > MAX_CPM_BUF) ? patnStrLength : MAX_CPM_BUF;  
                                    pPGCD->bnkSwtchStr = (char *)realloc(pPGCD->bnkSwtchStr, maxStrLength);
                                    if ( NULL == pPGCD->bnkSwtchStr )
                                        {
                                        sprintf(errBuff, 
                                                "Error list DSP Receive captures:\nRealloc error listing bank switch "
                                                "locations for Pin Group '%s', capture '%s'", 
                                                EV_NS(pinString), EV_NS(pCapt->name));
                                        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, 
                                                         errBuff);
                                        status = EV_DSP_RCV_BAD_MEMORY;
					
					free(captList);
                                        return status;
                                        }
                                    }

                                strcat(pPGCD->bnkSwtchStr, patString);  // add patString to bnkSwtchStr
                                strcat(pPGCD->bnkSwtchStr, "#");        // # separates strobe loc entries in string

                                currStrLength += patnStrLength;  // track new current string size
                                }
                            }  // if (!seq_found)
                        else
                            {
                            //printf("sequence already on list - skipping CPM\n");
                            }
                        }  // for BS DRL's

                    pPGCD->numBnkSws = idx2;  // record number of BS locs found

#ifdef  SHOW_LOCS
                    printf( "\n" );
#endif
                    }  // if histogram
                } // if foundentry
            }  // if action & 0x8
        }  // for all captures on pin group

    *pinGroupCaptures = captList;
    *numCaptures = numcapts;

    return status;
    }


// define methods to set specific types of data
ev_DSP_Rcv_status ev_DSP_Rcv_set_variable(  int             pgid, 
                                            const char      *varName, 
                                            ev_multi_int32  *data, 
                                            unsigned int    elements, 
                                            int             sitemap ) 
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    ev_DPROIntf       &DPRO   = ev_GetDPROInfo ();
    EV_Pgid           evPgid( pgid );

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                                      evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ) ) )
        {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
        }
    char  pinString[ 128 ];
	strcpy ( pinString,  EV_NS( evPgid.GetExprString() ) );		// protect against NULL strings


#ifdef  DEBUG_MSG
    fprintf( stdout, "\n    ===> ev_DSP_Rcv_set_variable( %s, %s )\n", EV_NS( pinString ), varName );  
#endif

    PtrDproPG pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
        {
        sprintf( errBuff, "Error in set DSP Receive variable:\nPin Group '%s' not known to DSP Receive", EV_NS( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
        }

    LCOUNT numDataPts = 0;
    long   dataLength = 0;
    WORD   dataType = 0;
    char   varExpr[ 256 ];
    unsigned int sendPts = 0;
    
	strcpy( varExpr, EV_NS( varName ) );		// protect against NULL strings
    strcat( varExpr, "; " );

    VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first.
    //Note: somehow this does not work(at least on a simulator), even if a
    //variable exists, it may return NULL, so we have to seek a different way,
    //fortunately we can initialize dataType to be '0' and it after
    //return it is still that value and the number of data points return is 0,
    //we know it does not exists - yux
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error set DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        return status;
        }
    else if ( dataType != DV_INTEG_VAR )
        {
        sprintf( errBuff, 
                 "Error set DSP Receive variable:\nTrying to set non-integer with integer set function\n\tPin Group %s, Variable %s", 
                 EV_NS( pinString ), EV_NS( varName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_TYPE_MISMATCH;
        return status;
        }

    if ( ! ( numDataPts > 1 ) )
        {
        if ( elements > 1 )
            {
            sprintf( errBuff, 
				 "Error set DSP Receive variable:\nTrying to set scalar with an array.\n\tPin Group %s, Variable %s", 
				 EV_NS( pinString ), EV_NS( varName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_VAR;
            return status;
            }
        }
    
    // send min of src array size and dest array size
    sendPts = (numDataPts <= elements) ? numDataPts : elements;
    //    dataLength = numDataPts * sizeof ( long );
    dataLength = sendPts * sizeof ( long );
    dataLength += sizeof( long );       // allocate space for the dataLength to go in the packet

    int  pinStringLen = strlen( pinString ) + 1;
    int  varNameLen   = strlen( varName );
    int  pktLgth  = DataHdr3GLPSz + pinStringLen + varNameLen + dataLength + 8;  // add some slop in case of padding
    char *pTmsMsg = (char *)alloca( pktLgth );

	if ( pTmsMsg == NULL )
	{
		sprintf( errBuff, 
			"Error in set DSP Receive variable:\nUnable to allocate memory in evtc.\n\tPin Group %s, Variable %s", 
			EV_NS( pinString ), EV_NS( varName ) );
		tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_MEMORY;
		return status;
	}

    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
    long bitMask  = ev_GetDPROInfo().CurrBitMask();
    long mask     = 0;
    int  idx;

    //  create an action packet which executes a module
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_set_int_variable;
    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), EV_NS( varName ) );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;
    strcat( (pTmsMsg + DataHdr3GLPSz), "; " );  // needed by Calc compiler

    // want to get to a long word boundary to prevent segmentation fault
    int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
        {
        strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
        }
    stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
	if ( ! tr_sp->hwp_to_hw)
	{
		*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = sendPts;
	}
	else
	{
		*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = htonl( sendPts );
	}
    pDproAction->msgLength = stringLength + dataLength + 1;

    //    int  activeSites = GetActiveSitesWr();
    int  evSite;
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
	{
        if ( sitemap & ( 1 << dpro_current_site ) )
		{
            evSite = dpro_current_site + 1;
            if ( elements > 1 )
			{
                LCOUNT *pLData = (LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 );
                for ( idx = 0; idx < elements; idx++ )
				{
					if ( ! tr_sp->hwp_to_hw)
					{
						*( pLData + idx ) = (LCOUNT)(data[ idx ].GetValue( evSite ));
					}
					else
					{
						*( pLData + idx ) = (LCOUNT)htonl( (data[ idx ].GetValue( evSite )) );
					}
				}
			}
            else
			{
				if ( ! tr_sp->hwp_to_hw)
				{
					*((LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = data->GetValue( evSite );
				}
				else
				{
					*((LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = htonl( data->GetValue( evSite ) );
				}
			}

            //  create action packet to send to DSP Receive
            evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;

            pDproAction->siteInfo  = dpro_current_site;
            pDproAction->status    = 0;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            int pin = evPgid.GetPgid( 0 ).GetTCNum( evSite );
            mask = 1 << ( pin / EV_PINS_PER_DPRO );
            if ( mask & bitMask )
			{
                ActPkt.Send( mask );
                status = retStatus;
                if ( status != EV_DSP_RCV_SUCCESS )
				{
                    return status;
				}
			}
            else
			{
                sprintf( errBuff, 
                         "Error set DSP Receive variable:\nWhile setting variable '%s':\n\tDSP Receive for site %d of Pin Group '%s' not available", 
                         EV_NS( varName ),  evSite, EV_NS(pinString));
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                                   "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_VAR;
                return status;
			}
		}
	}
    return status;
}


ev_DSP_Rcv_status ev_DSP_Rcv_set_variable(  int             pgid, 
                                            const char      *varName, 
                                            ev_multi_float  *data, 
                                            unsigned int    elements, 
                                            int             sitemap ) 
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    ev_DPROIntf       &DPRO   = ev_GetDPROInfo ();
    EV_Pgid           evPgid( pgid );

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                                   evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ) ) )
    {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    char  pinString[ 128 ];
    strcpy ( pinString,  EV_NS( evPgid.GetExprString() ) );		// protect against NULL strings

#ifdef  DEBUG_MSG
    fprintf( stdout, "\n    ===> ev_DSP_Rcv_set_variable( %s, %s )\n", EV_NS( pinString ), varName );  
#endif

    PtrDproPG pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error set DSP Receive variable:\nPin Group '%s' not known to DSP Receive", EV_NS( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    
    LCOUNT numDataPts = 0;
    long   dataLength = 0;
    WORD   dataType = 0;
    char   varExpr[ 256 ];
    unsigned int sendPts = 0;

    strcpy( varExpr, EV_NS( varName ) );		// protect against NULL strings
    strcat( varExpr, "; " );

    VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error in set DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        return status;
        }
    else if ( dataType != DV_FLOAT_VAR )
    {
        sprintf( errBuff, 
            "Error set DSP Receive variable:\nTrying to set non-float with float set function\n\tPin Group %s, Variable %s", 
            EV_NS( pinString ), EV_NS( varName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_TYPE_MISMATCH;
        return status;
    }

    if ( ! ( numDataPts > 1 ) )
    {
        if ( elements > 1 )
        {
            sprintf( errBuff, 
                "Error set DSP Receive variable:\nTrying to set scalar with an array.\n\tPin Group %s, Variable %s", 
				EV_NS( pinString ), EV_NS( varName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_VAR;
            return status;
        }
    }

    // send min of src array size and dest array size
    sendPts = (numDataPts <= elements) ? numDataPts : elements;
    //dataLength = numDataPts * sizeof ( float );
    dataLength = sendPts * sizeof ( float );
    dataLength += sizeof( long );       // allocate space for the dataLength to go in the packet

    int  pinStringLen = strlen( pinString ) + 1;
    int  varNameLen   = strlen( varName );
    int  pktLgth  = DataHdr3GLPSz + pinStringLen + varNameLen + dataLength + 8;  // add some slop in case of padding
    char *pTmsMsg = (char *)alloca( pktLgth );

	if ( pTmsMsg == NULL )
	{
		sprintf( errBuff, 
			"Error in set DSP Receive variable:\nUnable to allocate memory in evtc.\n\tPin Group %s, Variable %s", 
			EV_NS( pinString ), EV_NS( varName ) );
		tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_MEMORY;
		return status;
	}

    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
    long bitMask  = ev_GetDPROInfo().CurrBitMask();
    long mask     = 0;
    int  idx;

    //  create an action packet which executes a module
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_set_flt_variable;
    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), EV_NS( varName ) );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;
    strcat( (pTmsMsg + DataHdr3GLPSz), "; " );  // needed by Calc compiler

    // want to get to a long word boundary to prevent segmentation fault
    int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
    {
        strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
    }
    stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
	if ( ! tr_sp->hwp_to_hw)
	{
		*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = sendPts;
	}
	else
	{
		*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = htonl( sendPts );
	}
    pDproAction->msgLength = stringLength + dataLength + 1;

    //int  activeSites = GetActiveSitesWr();
    int  evSite;
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
    {
        if ( sitemap & ( 1 << dpro_current_site ) )
        {
            evSite = dpro_current_site + 1;
            if ( elements > 1 )
            {
                FLOAT *pFData = (FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 );
                for ( idx = 0; idx < elements; idx++ )
                {
					if ( ! tr_sp->hwp_to_hw)
					{
						*( pFData + idx ) = (FLOAT)(data[ idx ].GetValue( evSite ));
					}
					else
					{
						uint tempData = htonl( *((uint *)&(data[ idx ].GetValue( evSite ))) );
						*(pFData + idx ) = *((FLOAT *)(&tempData));
					}
                }
            }
            else
            {
				if ( ! tr_sp->hwp_to_hw)
				{
					*((FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = data->GetValue( evSite );
				}
				else
				{
					uint tempData = htonl( *((uint *)&(data->GetValue( evSite ))) );
					*((FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = *((FLOAT *)(&tempData));
					//						= (FLOAT)(htonl( (uint)(data->GetValue( evSite )) ));
				}
            }

            //  create action packet to send to DSP Receive
            evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;

            pDproAction->siteInfo  = dpro_current_site;
            pDproAction->status    = 0;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            int pin = evPgid.GetPgid( 0 ).GetTCNum( evSite );
            mask = 1 << ( pin / EV_PINS_PER_DPRO );
            if ( mask & bitMask )
            {
                ActPkt.Send( mask );
                status = retStatus;
                if ( status != EV_DSP_RCV_SUCCESS )
                {
                    return status;
                }
            }
            else
            {
                sprintf( errBuff, 
                    "Error set DSP Receive variable:\nWhile setting variable '%s':\n\tDSP Receive for site %d of Pin Group '%s' not available", 
                    EV_NS( varName ), evSite, EV_NS(pinString) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                    "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_VAR;
                return status;
            }
        }
    }
    return status;
}

ev_DSP_Rcv_status ev_DSP_Rcv_set_variable(  int             pgid, 
                                            const char      *varName, 
                                            ev_multi_double *data, 
                                            unsigned int    elements, 
                                            int             sitemap ) 
    {
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    ev_DPROIntf       &DPRO   = ev_GetDPROInfo ();
    EV_Pgid           evPgid( pgid );

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                                   evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ) ) )
    {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    char  pinString[ 128 ];
    strcpy ( pinString,  EV_NS( evPgid.GetExprString() ) );		// protect against NULL strings

#ifdef  DEBUG_MSG
    fprintf( stdout, "\n    ===> ev_DSP_Rcv_set_variable( %s, %s )\n", EV_NS( pinString ), varName );  
#endif

    PtrDproPG pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error set DSP Receive variable:\nPin Group '%s' not known to DSP Receive", EV_NS( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    
    LCOUNT numDataPts = 0;
    long   dataLength = 0;
    WORD   dataType = 0;
    char   varExpr[ 256 ];
    unsigned int sendPts = 0;

    strcpy( varExpr, EV_NS( varName ) );		// protect against NULL strings
    strcat( varExpr, "; " );

    VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error in set DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        return status;
        }
    else if ( dataType != DV_DOUBLE_VAR )
    {
        sprintf( errBuff, 
            "Error set DSP Receive variable:\nTrying to set non-double with double set function\n\tPin Group %s, Variable %s", 
            EV_NS( pinString ), EV_NS( varName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_TYPE_MISMATCH;
        return status;
    }

    if ( ! ( numDataPts > 1 ) )
    {
        if ( elements > 1 )
        {
            sprintf( errBuff, 
                "Error set DSP Receive variable:\nTrying to set scalar with an array.\n\tPin Group %s, Variable %s", 
				EV_NS( pinString ), EV_NS( varName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_VAR;
            return status;
        }
    }

    // send min of src array size and dest array size
    sendPts = (numDataPts <= elements) ? numDataPts : elements;
    //dataLength = numDataPts * sizeof ( double );
    dataLength = sendPts * sizeof ( double );
    dataLength += sizeof( long );       // allocate space for the dataLength to go in the packet

    int  pinStringLen = strlen( pinString ) + 1;
    int  varNameLen   = strlen( varName );
    int  pktLgth  = DataHdr3GLPSz + pinStringLen + varNameLen + dataLength + 8;  // add some slop in case of padding
    char *pTmsMsg = (char *)alloca( pktLgth );

	if ( pTmsMsg == NULL )
	{
		sprintf( errBuff, 
			"Error in set DSP Receive variable:\nUnable to allocate memory in evtc.\n\tPin Group %s, Variable %s", 
			EV_NS( pinString ), EV_NS( varName ) );
		tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_MEMORY;
		return status;
	}

    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
    long bitMask  = ev_GetDPROInfo().CurrBitMask();
    long mask     = 0;
    int  idx;

    //  create an action packet which executes a module
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function    = DSP_Rcv_set_dbl_variable;
    pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), EV_NS( varName ) );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;
    strcat( (pTmsMsg + DataHdr3GLPSz), "; " );  // needed by Calc compiler

    // want to get to a long word boundary to prevent segmentation fault
    int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
    {
        strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
    }
    stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
	if ( ! tr_sp->hwp_to_hw)
	{
		*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = sendPts;
	}
	else
	{
		*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = htonl( sendPts );
	}
    pDproAction->msgLength = stringLength + dataLength + 1;

    //int  activeSites = GetActiveSitesWr();
    int  evSite;
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
    {
        if ( sitemap & ( 1 << dpro_current_site ) )
        {
            evSite = dpro_current_site + 1;
            if ( elements > 1 )
            {
                DOUBLE *pDData = (DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 );
                for ( idx = 0; idx < elements; idx++ )
                {
					if ( ! tr_sp->hwp_to_hw)
					{
						*( pDData + idx ) = (DOUBLE)(data[ idx ].GetValue( evSite ));
					}
					else
					{
						double  tempDData = (DOUBLE)(data[ idx ].GetValue( evSite ));
						unsigned long long tempLLData = SWAP_8_BYTES( *((unsigned long long *)(&tempDData)) ); 
						*( pDData + idx ) = *((double *)(&tempLLData));
					}
                }
            }
            else
            {
				if ( ! tr_sp->hwp_to_hw)
				{
					*((DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = data->GetValue( evSite );
				}
				else
				{
					double  tempDData = (DOUBLE)(data->GetValue( evSite ));
					unsigned long long tempData = SWAP_8_BYTES( *((unsigned long long *)(&tempDData)) ); 
					*((DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = *((double *)(&tempData));
				}
            }

            //  create action packet to send to DSP Receive
            evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;

            pDproAction->siteInfo  = dpro_current_site;
            pDproAction->status    = 0;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            int pin = evPgid.GetPgid( 0 ).GetTCNum( evSite );
            mask = 1 << ( pin / EV_PINS_PER_DPRO );
            if ( mask & bitMask )
            {
                ActPkt.Send( mask );
                status = retStatus;
                if ( status != EV_DSP_RCV_SUCCESS )
                {
                    return status;
                }
            }
            else
            {
                sprintf( errBuff, 
                    "Error set DSP Receive variable:\nWhile setting variable '%s':\n\tDPRO for site %d of Pin Group '%s' not available", 
                    EV_NS( varName ), evSite, EV_NS(pinString) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                    "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_VAR;
                return status;
            }
        }
    }

    return status;
}

static long retDataType   = 0;
static long retNumDataPts = 0;
static long allocedMemSize = 0;  //record the current allocated memory size on pRetData
static void *pRetData = NULL;


void GetDataPacket( evt_TMSActionPacket &ap, evt_TMSFunctionPacket *tmsfp )
{
    DataHeader3GLP *pPkt = (DataHeader3GLP *)(((char*)tmsfp) + sizeof(void*));
    int pktLgth;

#ifdef  DEBUG_PACKET
    printf( "\n          ##########################################\n" );
#endif

    if ( NULL == tmsfp )
    {
#ifdef  DEBUG_MSG
        printf( "   NULL DATA PACKET !!\n" );
#endif
        retNumDataPts = 0;
        return;
    }

    int  pktClass = pPkt->packetClass;
    int  funcNum  = pPkt->function;
    int  siteInfo = pPkt->siteInfo;
    int  status   = pPkt->status;
    int  msgLgth  = pPkt->msgLength;
    char *pMsg    = (((char*)tmsfp) + sizeof(void*)) + DataHdr3GLPSz;
    pktLgth = msgLgth + DataHdr3GLPSz;

    if ( status != EV_DSP_RCV_SUCCESS )
    {
#ifdef  DEBUG_MSG
        printf ( "       GetDataPacket() got an error Packet!!\n" );
#endif
        GetReturnStatus( ap, tmsfp );
        return;
    }

#ifdef DEBUG_PACKET
    printf ( "          Pkt %d : function %d : len %d : site %x : status %d\n", 
            pktClass, funcNum, pktLgth, siteInfo, status );
#endif
#ifdef  DEBUG_PACKET_1
    char *pHere = (((char*)tmsfp) + sizeof(void*));
    int  msgSize = ( pktLgth > 40 ) ? 40 : pktLgth;
    for ( int idx = 0; idx < msgSize; idx++, pHere++ )
    {
        printf( "   idx %2d :  %3d  %3x  %c\n", idx, *pHere, *pHere, isprint( *pHere ) ? *pHere : '-' );
    }
#endif
	if ( ! tr_sp->hwp_to_hw)
	{
		retDataType   = *((long *)pMsg);
		retNumDataPts = *((long *)(pMsg + 4));
	}
	else
	{
		retDataType   = ntohl (*((long *)pMsg) );
		retNumDataPts = ntohl (*((long *)(pMsg + 4)) );
	}
    int retDataTypeSize = (retDataType == DV_INTEG_VAR) ?
        sizeof(int) : ((retDataType == DV_FLOAT_VAR) ?
                       sizeof(float) : sizeof(double));
    
#ifdef DEBUG_PACKET
    printf ( "                   retDataType %d : retNumDataPts %d <%x>\n", retDataType, retNumDataPts, retNumDataPts );
#endif

    if (!pRetData)
        {
        //first time: allocate 1k in advance
        allocedMemSize = retDataTypeSize * (1024 > retNumDataPts ?
                                            1024 : retNumDataPts);
        pRetData = (void *)malloc(allocedMemSize);
        }
    else if (allocedMemSize < retNumDataPts * retDataTypeSize)
        {
        allocedMemSize = retNumDataPts * retDataTypeSize;
        pRetData = (void *)realloc(pRetData, allocedMemSize);
        }
    else if (allocedMemSize > retNumDataPts * retDataTypeSize &&
             allocedMemSize >= 8192)
        {
        allocedMemSize = retNumDataPts * retDataTypeSize;
        pRetData = (void *)realloc(pRetData, allocedMemSize);
        }
    //Note here we sacrifice memory to again speed, it has the potential for make a
    //larget chunk of memory unusable(e.g. user read a dpro variable of 64k and only
    //once). We can adopt an adaptive scheme to dynamically free memory to achieve
    //minimum number of malloc/free calls while maximize memory usage, but it's hard
    //to find such a way. So we set a high limit of 8K, if we don't need so big, we
    //do realloc memory too
        
    memcpy(pRetData, (void *)(pMsg + 8), retNumDataPts * retDataTypeSize); 

}

ev_DSP_Rcv_status ev_DSP_Rcv_read_variable(  int             pgid, 
                                            const char      *varName, 
                                            ev_multi_int32  *data, 
                                            unsigned int    elements, 
                                            int             siteMask ) 
{
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid           evPgid( pgid );

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), "Reading Integers" ) )
    {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    char  pinString[ 128 ];
    strcpy ( pinString,  evPgid.GetExprString() );

#ifdef  DEBUG_MSG
    fprintf( stdout, "\n    ===> ev_DSP_Rcv_read_variable( %s, %s ) (int)\n", EV_NS( pinString ), varName );  
#endif

    PtrDproPG pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error read DSP Receive variable:\nPin Group '%s' not known to DSP Receive", EV_NS( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    
    LCOUNT numDataPts = 0;
    long   dataLength = 0;
    WORD   dataType = 0;
    char   varExpr[ 256 ];

    strcpy( varExpr, varName );
    strcat( varExpr, "; " );

    VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error read DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        return status;
        }
    else if ( dataType != DV_INTEG_VAR )
    {
        sprintf( errBuff, 
            "Error read DSP Receive variable:\nTrying to read non-integer with integer read function\n\tPin Group %s, Variable %s", 
            EV_NS( pinString ), EV_NS( varName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_TYPE_MISMATCH;
        return status;
    }

    int    pinStringLen = strlen( pinString ) + 1;
    int    varNameLen  = strlen( varName );
    int    pktLgth = DataHdr3GLPSz + pinStringLen + varNameLen + 1;
    char   *pTmsMsg = (char *)alloca( pktLgth );
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
    long   bitMask = ev_GetDPROInfo().CurrBitMask();
    long mask = 0;
    int  idx;

    //  create an action packet which reads a variable
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function  = DSP_Rcv_read_int_variable;
    pDproAction->msgLength = pktLgth - DataHdr3GLPSz;

    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), varName );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;

    // want to get to a long word boundary to prevent segmentation fault
    strcat( (pTmsMsg + DataHdr3GLPSz), "; " );  // needed by Calc compiler
    int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
    {
        strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
    }
    stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
    pDproAction->msgLength = stringLength;

    int  activeSites = GetActiveSitesWr();
    int  evSite;
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
    {
        if ( ( activeSites & siteMask ) && ( activeSites & ( 1 << dpro_current_site ) ) )
        {
            // create action packets to send to DSP Receive
            evt_TMSActionPacket ActPkt ( GetDataPacket );

            evSite = dpro_current_site + 1;
            pDproAction->siteInfo  = dpro_current_site;
            pDproAction->status    = 0;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            int pin = evPgid.GetPgid( 0 ).GetTCNum( evSite );
            mask = 1 << ( pin / EV_PINS_PER_DPRO );
            if ( mask & bitMask )
            {
                ActPkt.Send( mask );
                status = retStatus;
                if ( status != EV_DSP_RCV_SUCCESS )
                {
                    break;
                }
                int retValues = ( elements > retNumDataPts ) ? retNumDataPts : elements;
                for ( idx = 0; idx < retValues; idx++ )
                {
					if ( ! tr_sp->hwp_to_hw)
					{
						data[ idx ][ evSite ] = *(((int32 *)pRetData) + idx );
					}
					else
					{
						data[ idx ][ evSite ] = ntohl( *(((int32 *)pRetData) + idx ) );
					}
                }
            }
            else
            {
                sprintf( errBuff, 
			"Error read DSP Receive variable:\nWhile reading variable '%s':\n\tDPRO for site %d of Pin Group '%s' not available", 
                    EV_NS( varName ), dpro_current_site + 1, EV_NS(pinString) ); tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                        "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_CALC;
                break;
            }
        }
    }

    return status;
}


ev_DSP_Rcv_status ev_DSP_Rcv_read_variable( int             pgid, 
                                            const char      *varName, 
                                            ev_multi_float  *data, 
                                            unsigned int    elements, 
                                            int             siteMask ) 
{
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid           evPgid( pgid );

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), "Reading Floats" ) )
    {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    char  pinString[ 128 ];
    strcpy ( pinString,  evPgid.GetExprString() );

#ifdef  DEBUG_MSG
    fprintf( stdout, "\n    ===> ev_DSP_Rcv_read_variable( %s, %s ) (float)\n", EV_NS( pinString ), varName );  
#endif

    PtrDproPG pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error read DSP Receive variable:\nPin Group '%s' not known to DSP Receive", EV_NS( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    
    LCOUNT numDataPts = 0;
    long   dataLength = 0;
    WORD   dataType = 0;
    char   varExpr[ 256 ];

    strcpy( varExpr, varName );
    strcat( varExpr, "; " );

    VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error read DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        return status;
        }
    else if ( dataType != DV_FLOAT_VAR )
    {
        sprintf( errBuff, 
            "Error read DSP Receive variable:\nTrying to read non-float with float read function\n\tPin Group %s, Variable %s", 
            EV_NS( pinString ), EV_NS( varName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_TYPE_MISMATCH;
        return status;
    }

    int    pinStringLen = strlen( pinString ) + 1;
    int    varNameLen  = strlen( varName );
    int    pktLgth = DataHdr3GLPSz + pinStringLen + varNameLen + 1;
    char   *pTmsMsg = (char *)alloca( pktLgth );
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
    long   bitMask = ev_GetDPROInfo().CurrBitMask();
    long mask = 0;
    int  idx;

    //  create an action packet which reads a variable
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function  = DSP_Rcv_read_flt_variable;
    pDproAction->msgLength = pktLgth - DataHdr3GLPSz;
    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), varName );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;

    // want to get to a long word boundary to prevent segmentation fault
    strcat( (pTmsMsg + DataHdr3GLPSz), "; " );  // needed by Calc compiler
    int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
    {
        strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
    }
    stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
    pDproAction->msgLength = stringLength;

    int  activeSites = GetActiveSitesWr();
    int  evSite;
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
    {
        if ( ( activeSites & siteMask ) && ( activeSites & ( 1 << dpro_current_site ) ) )
        {
            // create action packets to send to DSP Receive
            evt_TMSActionPacket ActPkt ( GetDataPacket );

            evSite = dpro_current_site + 1;
            pDproAction->siteInfo  = dpro_current_site;
            pDproAction->status    = 0;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            int pin = evPgid.GetPgid( 0 ).GetTCNum( evSite );
            mask = 1 << ( pin / EV_PINS_PER_DPRO );
            if ( mask & bitMask )
            {
                ActPkt.Send( mask );
                status = retStatus;
                if ( status != EV_DSP_RCV_SUCCESS )
                {
                    break;
                }
                int retValues = ( elements > retNumDataPts ) ? retNumDataPts : elements;
                for ( idx = 0; idx < retValues; idx++ )
                {
					if ( ! tr_sp->hwp_to_hw)
					{
						data[ idx ][ evSite ] = *(((float *)pRetData) + idx );
					}
					else
					{
						LWORD  tempData = ntohl( *( ((LWORD *)pRetData) + idx ) );
						data[ idx ][ evSite ] = *((float *)&tempData);
					}
                }
            }
            else
            {
                sprintf( errBuff, 
                    "Error read DSP Receive variable:\nWhile reading variable '%s':\n\tDPRO for site %d of Pin Group '%s' not available", 
                    EV_NS( varName ), dpro_current_site + 1, EV_NS(pinString) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                        "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_CALC;
                break;
            }
        }
    }

    return status;
}

ev_DSP_Rcv_status ev_DSP_Rcv_read_variable( int             pgid, 
                                            const char      *varName, 
                                            ev_multi_double *data, 
                                            unsigned int     elements, 
                                            int              siteMask ) 
{
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    EV_Pgid           evPgid( pgid );

    ClearReturnStatus();
    ClearDproError();

    if ( ! ev_DPROConfig::ValidGroup( evPgid, ev_RunTime.GetTestName(), "Reading Doubles" ) )
    {
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    char  pinString[ 128 ];
    strcpy ( pinString,  evPgid.GetExprString() );

#ifdef  DEBUG_MSG
    fprintf( stdout, "\n    ===> ev_DSP_Rcv_read_variable( %s, %s ) (double)\n", EV_NS( pinString ), varName );  
#endif

    PtrDproPG pCurr = GetDproPinGroup( pinString );
    if ( NULL == pCurr )
    {
        sprintf( errBuff, "Error read DSP Receive variable:\nPin Group '%s' not known to DSP Receive", EV_NS( pinString ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_PGID;
        return status;
    }
    
    LCOUNT numDataPts = 0;
    long   dataLength = 0;
    WORD   dataType = 0;
    char   varExpr[ 256 ];

    strcpy( varExpr, varName );
    strcat( varExpr, "; " );

    VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
    printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %d\n", 
            varExpr, pVData, numDataPts, dataType );
#endif

    //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error read DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        return status;
        }
    else if ( dataType != DV_DOUBLE_VAR )
    {
        sprintf( errBuff, 
            "Error read DSP Receive variable:\nTrying to read non-double with double read function\n\tPin Group %s, Variable %s", 
            EV_NS( pinString ), EV_NS( varName ) );
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_TYPE_MISMATCH;
        return status;
    }

    int    pinStringLen = strlen( pinString ) + 1;
    int    varNameLen  = strlen( varName );
    int    pktLgth = DataHdr3GLPSz + pinStringLen + varNameLen + 1;
    char   *pTmsMsg = (char *)alloca( pktLgth );
    DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
    long   bitMask = ev_GetDPROInfo().CurrBitMask();
    long mask = 0;
    int  idx;

    //  create an action packet which reads a variable
    memset( pTmsMsg, 0, pktLgth );
    pDproAction->packetClass = dspRcvPktClass;
    pDproAction->function  = DSP_Rcv_read_dbl_variable;
    pDproAction->msgLength = pktLgth - DataHdr3GLPSz;
    strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
    strcat ( (pTmsMsg + DataHdr3GLPSz), varName );
    int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;

    // want to get to a long word boundary to prevent segmentation fault
    strcat( (pTmsMsg + DataHdr3GLPSz), "; " );  // needed by Calc compiler
    int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
    for ( idx = 0; idx < longRnd; idx++ )
    {
        strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
    }
    stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
    pDproAction->msgLength = stringLength;

    int  activeSites = GetActiveSitesWr();
    int  evSite;
    for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
    {
        if ( ( activeSites & siteMask ) && ( activeSites & ( 1 << dpro_current_site ) ) )
        {
            // create action packets to send to DSP Receive
            evt_TMSActionPacket ActPkt ( GetDataPacket );

            evSite = dpro_current_site + 1;
            pDproAction->siteInfo  = dpro_current_site;
            pDproAction->status    = 0;
            ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

            int pin = evPgid.GetPgid( 0 ).GetTCNum( evSite );
            mask = 1 << ( pin / EV_PINS_PER_DPRO );
            if ( mask & bitMask )
            {
                ActPkt.Send( mask );
                status = retStatus;
                if ( status != EV_DSP_RCV_SUCCESS )
                {
                    break;
                }
                int retValues = ( elements > retNumDataPts ) ? retNumDataPts : elements;
                for ( idx = 0; idx < retValues; idx++ )
                {
					if ( ! tr_sp->hwp_to_hw)
					{
						data[ idx ][ evSite ] = *(((double *)pRetData) + idx );
					}
					else
					{
						unsigned long long tempData = SWAP_8_BYTES( *(((unsigned long long *)pRetData) + idx ) );
						data[ idx ][ evSite ] = *((double *)(&tempData));
					}
                }
            }
            else
            {
                sprintf( errBuff, 
                    "Error read DSP Receive variable:\nWhile reading variable '%s':\n\tDPRO for site %d of Pin Group '%s' not available", 
                    EV_NS( varName ), dpro_current_site + 1, EV_NS(pinString) );
                tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                        "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                status = EV_DSP_RCV_BAD_CALC;
                break;
            }
        }
    }

    return status;
}


/************************************************************************/
/* Built in functions DSP_Rcv_set_variable, DSP_Rcv_read_variable, 
   Set_variable and Get_variable */
#include <TestProg_Stage3.hxx>

Expr &ExecSetDproVariable (EVO_PinGroupExpr &pins, const char *varName, Expr &value)
{
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;
    ev_DPROIntf       &DPRO   = ev_GetDPROInfo ();
    const ExprType    &etype  = value.GetExprTypeEvaluate ();
    EV_Pgid           pgid    = pins.GetPgid ();

    ClearReturnStatus();
    ClearDproError();

    if (  ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                                   evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ) ) )
    {
        char  pinString[ 128 ];
        strcpy ( pinString,  pgid.GetExprString() );

#ifdef  DEBUG_MSG
        fprintf( stdout, "\n    ===> ExecSetDproVariable( %s, %s )\n", EV_NS( pinString ), varName );  
#endif

        PtrDproPG pCurr = GetDproPinGroup( pinString );
        if ( NULL == pCurr )
        {
            sprintf( errBuff, "Error execute set DSP Receive variable:\nPin Group '%s' not known to DSP Receive ", EV_NS( pinString ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_PGID;
        }
    
#if 0
        printf( "    value.IsScalar()        : %d\n", value.IsScalar() );
        printf( "    value.IsIntegerScalar() : %d\n", value.IsIntegerScalar() );
        printf( "    value.GetValue()        : %g\n", value.GetValue() );
        printf( "    value.GetIntValue()     : %d\n", value.GetIntValue() );
        printf( "    etype.GetType()         : %d\n", etype.GetType() );
        if ( etype.GetType() == EXPR_ARRAY )
        {
            ev_ArrayId  valArray = value.GetArrayId();

            printf( "    valArray.GetNumPoints()      : %d\n", valArray.GetNumPoints() );
            printf( "    valArray.GetTotalNumPoints() : %d\n", valArray.GetTotalNumPoints() );
            printf( "    valArray.GetNumDimensions()  : %d\n", valArray.GetNumDimensions() );
            printf( "    valArray.MultiSiteEnabled()  : %d\n", valArray.MultiSiteEnabled() );
            printf( "    valArray.IsLoaded()          : %d\n", valArray.IsLoaded() );
            printf( "    valArray.HasIntegerData()    : %d\n", valArray.HasIntegerData() );
            int numPts = valArray.GetNumPoints();
            if ( numPts > 100 ) numPts = 100;
            for ( int idx = 0; idx < numPts; idx++ )
            {
                printf( "      valArray.GetFloatValue( %d ): %f\n", idx, valArray.GetFloatValue( idx ) );
            }
        }
#endif

        LCOUNT numDataPts = 0;
        long   dataLength = 0;
        WORD   dataType = 0;
        char   varExpr[ 256 ];

        strcpy( varExpr, varName );
        strcat( varExpr, "; " );

        VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
        printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %x\n", varExpr, pVData, numDataPts, dataType );
#endif

        //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error set DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        goto fail_rtn;
        }
    
        if ( ( etype.GetType() == EXPR_ARRAY ) && ( ! ( numDataPts > 1 ) ) )
        {
            sprintf( errBuff, 
                "Error execute set DSP Receive variable:\nTrying to set scalar with an array.\n\tPin Group %s, Variable %s", EV_NS( pinString ), EV_NS( varName ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            status = EV_DSP_RCV_BAD_VAR;
            goto fail_rtn;
        }

        if ( value.IsScalar() )
        {
            numDataPts = 1;
            switch( dataType )
            {
                case DV_INTEG_VAR :
                    if ( ! value.IsIntegerScalar() )
                    {
                        sprintf( errBuff, 
                            "Error execute set DSP Receive variable:\nUsing float to set integer.\n\tPin Group %s, Variable %s", 
																								EV_NS( pinString ), EV_NS( varName ) );
                        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                        status = EV_DSP_RCV_TYPE_MISMATCH;
                        goto fail_rtn;
                    }
                    dataLength = sizeof ( long );
                    break;

                case DV_FLOAT_VAR :
#if 0
                    if ( value.IsIntegerScalar() )
                    {
                        sprintf( errBuff, 
                            "Error execute set DSP Receive variable:\nUsing integer to set float.\n\tPin Group %s, Variable %s", pinString, varName );
                        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                        status = EV_DSP_RCV_TYPE_MISMATCH;
                        goto fail_rtn;
                    }
#endif
                    dataLength = sizeof ( float );
                    break;

                case DV_DOUBLE_VAR :
                    dataLength = sizeof ( double );
                    break;

                default:
                {
                    sprintf( errBuff, 
                             "Error execute set DSP Receive variable:\nSetting double not supported.\n\tPin Group %s, Variable %s", EV_NS( pinString ), EV_NS( varName ) );
                    tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                    status = EV_DSP_RCV_BAD_VAR;
                    goto fail_rtn;
                }
            }
        }
        else
        {
            ev_ArrayId  valArray = value.GetArrayId();
            numDataPts = valArray.GetNumPoints();
            // dataLength = numDataPts * sizeof ( long );

            switch( dataType )
            {
                case DV_INTEG_VAR :
                    if ( ! valArray.HasIntegerData() )
                    {
                        sprintf( errBuff,
                            "Error execute set DSP Receive variable:\nUsing float to set integer.\n\tPin Group %s, Variable %s[ %d ]", 
                            EV_NS( pinString ), EV_NS( varName ), numDataPts );
                        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                        status = EV_DSP_RCV_TYPE_MISMATCH;
                        goto fail_rtn;
                    }
                    dataLength = numDataPts * sizeof ( long );
                    break;

                case DV_FLOAT_VAR :
#if 0
                    if ( valArray.HasIntegerData() )
                    {
                        sprintf( errBuff, 
                            "Error execute set DSP Receive variable:\nUsing integer to set float.\n\tPin Group %s, Variable %s[ %d ]", 
                            EV_NS( pinString ), EV_NS( varName ), numDataPts );
                        tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                        status = EV_DSP_RCV_TYPE_MISMATCH;
                        goto fail_rtn;
                    }
#endif
                    dataLength = numDataPts * sizeof ( float );
                    break;

                case DV_DOUBLE_VAR :
                    dataLength = numDataPts * sizeof ( double );
                    break;

                default:
                {
                    sprintf( errBuff, 
                        "Error execute set DSP Receive variable:\nSetting double not supported.\n\tPin Group %s, Variable %s[ %d ]", 
                        EV_NS( pinString ), EV_NS( varName ), numDataPts );
                    tr_error_handler(CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff);
                    status = EV_DSP_RCV_BAD_VAR;
                    goto fail_rtn;
                }
            }
        }
        dataLength += sizeof( long );   // allocate space for the dataLength to go in the packet

        int  pinStringLen = strlen( pinString ) + 1;
        int  varNameLen   = strlen( varName );
        int  pktLgth = DataHdr3GLPSz + pinStringLen + varNameLen + dataLength + 8;  // add some slop in case of padding
        char *pTmsMsg = (char *)alloca( pktLgth );
        DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
        long bitMask = ev_GetDPROInfo().CurrBitMask();
        long mask = 0;
		int  idx;

        //  create an action packet which executes a module
        memset( pTmsMsg, 0, pktLgth );
        pDproAction->packetClass = dspRcvPktClass;
        switch( dataType )
        {
            case DV_INTEG_VAR :
                pDproAction->function = DSP_Rcv_set_int_variable;
                break;
            case DV_FLOAT_VAR :
                pDproAction->function = DSP_Rcv_set_flt_variable;
                break;
            case DV_DOUBLE_VAR :
                pDproAction->function = DSP_Rcv_set_dbl_variable;
                break;
        }
        pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

        strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
        strcat ( (pTmsMsg + DataHdr3GLPSz), varName );
        int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;
        strcat( (pTmsMsg + DataHdr3GLPSz), "; " );      // needed by Calc compiler

        // want to get to a long word boundary to prevent segmentation fault
        int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
        for ( idx = 0; idx < longRnd; idx++ )
        {
            strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
        }
        stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
		if ( ! tr_sp->hwp_to_hw)
		{
			*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = numDataPts;
		}
		else
		{
			*((LWORD *)(pTmsMsg + DataHdr3GLPSz + stringLength)) = htonl( numDataPts );
		}
        pDproAction->msgLength = stringLength + dataLength + 1;

        int  activeSites = GetActiveSitesWr();
        int  evSite;
        for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
        {
            if ( activeSites & ( 1 << dpro_current_site ) )
            {
                evSite = dpro_current_site + 1;
                if ( value.IsScalar() )
                {
                    switch( dataType )
                    {
                        case DV_INTEG_VAR :
							if ( ! tr_sp->hwp_to_hw)
							{
								*((LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = value.GetIntValue( evSite );
							}
							else
							{
								*((LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) 
																= htonl( value.GetIntValue( evSite ) );
							}
                            break;
                        case DV_FLOAT_VAR :
							if ( ! tr_sp->hwp_to_hw)
							{
								*((FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = value.GetValue( evSite );
							}
							else
							{
								float tempFData = value.GetValue( evSite );
								uint tempData = htonl( *((uint *)(&tempFData)) );
								*((FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = *((FLOAT *)(&tempData));
							}
                            break;
                        case DV_DOUBLE_VAR :
							if ( ! tr_sp->hwp_to_hw)
							{
								*((DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = value.GetValue( evSite );
							}
							else
							{
								double tempDData = value.GetValue( evSite );
								unsigned long long tempData = SWAP_8_BYTES( *((unsigned long long *)(&tempDData)) );
								*((DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = (double)(*(float *)(&tempData));
							}
                            break;
                    }
                }
                else
                {
                    ev_ArrayId  valArray = value.GetArrayId();
                    numDataPts = valArray.GetNumPoints();
                    switch( dataType )
                        {
                        case DV_INTEG_VAR :
                        {
                            LCOUNT *pLData = (LCOUNT *)valArray.GetConstIntArray( evSite );
                            for ( idx = 0; idx < numDataPts; idx++ )
                            {
								if ( ! tr_sp->hwp_to_hw)
								{
									*((LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 + (idx * 4))) 
																		= *(pLData + idx);
								}
								else
								{
									*((LCOUNT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 + (idx * 4))) 
																		= htonl( *(pLData + idx) );
								}
                            }
                            break;
                        }
                        case DV_FLOAT_VAR :
                        {
                            FLOAT *pFData = (FLOAT *)valArray.GetConstFloatArray( evSite );
                            for ( idx = 0; idx < numDataPts; idx++ )
                            {
								if ( ! tr_sp->hwp_to_hw)
								{
									*((FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 + (idx * 4))) 
																		= *(pFData + idx);
								}
								else
								{
									uint tempData = htonl( *(((uint *)pFData) + idx ) );
									*((FLOAT *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 + (idx * 4))) = *((FLOAT *)(&tempData));
								}
                            }
                            break;
                        }
                        case DV_DOUBLE_VAR :
                        {
                            DOUBLE *pDData = (DOUBLE *)valArray.GetConstFloatArray( evSite );
                            for ( idx = 0; idx < numDataPts; idx++ )
                            {
								if ( ! tr_sp->hwp_to_hw)
								{
									*((DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4 + (idx * 8))) 
																					= *(pDData + idx);
								}
								else
								{
									unsigned long long tempData = SWAP_8_BYTES( *(((unsigned long long *)pDData) + idx) );
									*((DOUBLE *)(pTmsMsg + DataHdr3GLPSz + stringLength + 4)) = (double)(*(float *)(&tempData));
								}
                            }
                            break;
                        }
                    }
                }

                // create action packet to send to DSP Receive
                evt_TMSActionPacket ActPkt ( GetReturnStatus ) ;

                pDproAction->siteInfo  = dpro_current_site;
                pDproAction->status    = 0;
                ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

                int pin = pgid.GetPgid( 0 ).GetTCNum( evSite );
                mask = 1 << ( pin / EV_PINS_PER_DPRO );
                if ( mask & bitMask )
                {
                    ActPkt.Send( mask );
                    status = retStatus;
                    if ( status != EV_DSP_RCV_SUCCESS )
                    {
                        goto fail_rtn;
                    }
                }
                else
                {
                    sprintf( errBuff, 
                        "Error execute set DSP Receive variable:\nWhile setting variable '%s':\n\tDPRO for site %d of Pin Group '%s not available", 
                        EV_NS( varName ), evSite, EV_NS(pinString) );
                    tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                        "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                    status = EV_DSP_RCV_BAD_VAR;
                    goto fail_rtn;
                }
            }
        }
    }

fail_rtn:

    if (status != EV_DSP_RCV_SUCCESS ) 
    {
        Expr &NoVal = DPRO.GetNoValueExpr ();
        return NoVal;
    }

    return value;
}

Expr &ExecSetVariable (EVO_PinGroupExpr &pins, const char *var_name, Expr &value)
{
    boolean status = TRUE;
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    const ExprType &etype = value.GetExprTypeEvaluate ();
    EV_Pgid pgid = pins.GetPgid ();
    status = ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                    evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ));
    if( status ){
    if( !value.IsStatusFlagSet( MULTI_VALUED ) ) {
        //those variables are site-independent
        switch (etype.GetType ()) {
        case EXPR_REAL:
        case EXPR_ANY_REAL:
        case EXPR_RATIO:
        case EXPR_EXP_RATIO:
        case EXPR_FS_RATIO:
        case EXPR_DB:
        case EXPR_DB_UNKNOWN_REFERENCE:
            status = DPRO.SetVariable (pgid, var_name, value.GetValue ());
            break;
        case EXPR_BOOLEAN:
        case EXPR_PIN:
        case EXPR_ENUM:
        case EXPR_INTEGER:
            status = DPRO.SetVariable (pgid, var_name, value.GetIntValue ());
            break;
        case EXPR_PAT_LABEL: {
            EV_Plid lid = value.GetPlid ();
            int loc = EV_GetPatLoc ((int) lid);
            if (loc >= 0)
                status = DPRO.SetVariable (pgid, var_name, value.GetIntValue ());
            else
                status = FALSE;
            }
            break;
        case EXPR_ARRAY:{
	    ev_ArrayId gcc_value = value.GetArrayId ();//For gcc complier 
            status = DPRO.SetVariable (pgid, var_name,gcc_value );
	}
            break;
        case EXPR_SHMPTR:
        case EXPR_STRING:
        case EXPR_NONE:
        case EXPR_ANY:
        default:
            status = FALSE;
            break;
        }
    }
    else {
        status = DPRO.SetMultiValuedVariable(pgid, var_name, value);
    }
    }
     if (status == FALSE) {
        Expr &NoVal = DPRO.GetNoValueExpr ();
        return NoVal;
    }
    return value;
}

Expr &ExecGetDproVariable (EVO_PinGroupExpr &pins, const char *varName)
{
    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    EV_Pgid pgid = pins.GetPgid ();
    ev_DSP_Rcv_status status = EV_DSP_RCV_SUCCESS;

    ClearReturnStatus();
    ClearDproError();

    if (ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                                   evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ) ) )
    {
        char  pinString[ 128 ];
        strcpy ( pinString,  pgid.GetExprString() );

#ifdef  DEBUG_MSG
        fprintf( stdout, "\n    ===> ExecGetDproVariable( %s, %s )\n", EV_NS( pinString ), varName );  
#endif

        PtrDproPG pCurr = GetDproPinGroup( pinString );
        if ( NULL == pCurr )
        {
            sprintf( errBuff, "Error execute get DSP Receive variable:\nPin Group '%s' not known to DPRO ", EV_NS( pinString ) );
            tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
            goto err_rtn;
        }
        
        LCOUNT numDataPts = 0;
        long   dataLength = 0;
        WORD   dataType = 0;
        char   varExpr[ 256 ];

        strcpy( varExpr, varName );
        strcat( varExpr, "; " );

        VOID *pVData = GetDproVariable( 0, varExpr, &numDataPts, &dataType );

#ifdef DEBUG_MSG_1
        printf( "   varExpr '%s' : pVData %x : numDataPts %d : dataType %x\n", varExpr, pVData, numDataPts, dataType );
#endif

        //here if we get that the var 'pVData' is NULL, that means the variable
    //'varName' does not exist, we should error this first
    if (numDataPts == 0 && !(dataType & DV_TYPE_MASK))
        {
        sprintf(errBuff, "Error read DSP Receive variable:\nVariable '%s' does not exist for pin group '%s'",
                EV_NS(varName), EV_NS(pinString));
        tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
        status = EV_DSP_RCV_BAD_VAR;
        goto err_rtn;
        }
    
        int    pinStringLen = strlen( pinString ) + 1;
        int    varNameLen  = strlen( varName );
        int    pktLgth = DataHdr3GLPSz + pinStringLen + varNameLen + 1;
        char   *pTmsMsg = (char *)alloca( pktLgth );
        DataHeader3GLP  *pDproAction = (DataHeader3GLP *)pTmsMsg;
        long   bitMask = ev_GetDPROInfo().CurrBitMask();
        long mask = 0;

        //  create an action packet which reads a variable
        memset( pTmsMsg, 0, pktLgth );
        pDproAction->packetClass = dspRcvPktClass;
        switch( dataType )
        {
            case DV_INTEG_VAR :
                pDproAction->function = DSP_Rcv_read_int_variable;
                break;
            case DV_FLOAT_VAR :
                pDproAction->function = DSP_Rcv_read_flt_variable;
                break;
            case DV_DOUBLE_VAR :
                pDproAction->function = DSP_Rcv_read_dbl_variable;
                break;
        }
        pDproAction->msgLength   = pktLgth - DataHdr3GLPSz;

        strcpy ( (pTmsMsg + DataHdr3GLPSz), strcat( pinString, "#" ) );
        strcat ( (pTmsMsg + DataHdr3GLPSz), varName );
        int stringLength = strlen ( pTmsMsg + DataHdr3GLPSz ) + 2;

        // want to get to a long word boundary to prevent segmentation fault
        strcat( (pTmsMsg + DataHdr3GLPSz), "; " );      // needed by Calc compiler
        int  longRnd = ( 4 - ( stringLength % 4 ) ) % 4;
		int idx = 0;
        for ( idx = 0; idx < longRnd; idx++ )
        {
            strcat( (pTmsMsg + DataHdr3GLPSz), "#" );
        }
        stringLength = strlen ( pTmsMsg + DataHdr3GLPSz );
        pDproAction->msgLength = stringLength;

        int  activeSites = GetActiveSitesWr();
        DPRO.SetResultIndex( -1 );
        for ( dpro_current_site = 0; dpro_current_site < MAX_SITES; dpro_current_site++ )
        {
            if ( activeSites & ( 1 << dpro_current_site ) )
            {
                // create action packets to send to DSP Receive
                evt_TMSActionPacket ActPkt ( GetDataPacket );

                pDproAction->siteInfo  = dpro_current_site;
                pDproAction->status    = 0;
                ActPkt.Add ( (DataHeader3GLP *)pTmsMsg );

                int pin = pgid.GetPgid( 0 ).GetTCNum( dpro_current_site + 1 );
                mask = 1 << ( pin / EV_PINS_PER_DPRO );
                if ( mask & bitMask )
                {
                    ActPkt.Send( mask );
                    status = retStatus;
                    if ( status != EV_DSP_RCV_SUCCESS )
                    {
                        break;
                    }
                    if ( retNumDataPts > 0 )
                    {
                        evt_TMS_VariableType varType = VTYPE_Invalid;
#ifdef DEBUG_MSG_1
                        printf( "   num pts %d : data type %d \n", retNumDataPts, retDataType );
                        int  numPts = ( retNumDataPts > 100 ) ? 100 : retNumDataPts;
                        for ( idx = 0; idx < numPts; idx++ )
                        {
                            printf( "      %.5f\n", *(((FLOAT *)pRetData) + idx) );
                        }       
                        printf( "\n" );
#endif
                        //note: very strange, this following switch statement caused SIGSEGV, after
                        //changing it to if-elseif statements, it is ok now
                        /*switch( retDataType )
                        {
                            case DV_INTEG_VAR:  varType = VTYPE_Integer; break;
                            case DV_FLOAT_VAR:  varType = VTYPE_Float;   break;
                            case DV_DOUBLE_VAR: varType = VTYPE_Double;  break;
                                //default:            varType = VTYPE_Invalid; break;
                        }*/
                        if (retDataType == DV_INTEG_VAR)
                            varType = VTYPE_Integer;
                        else if (retDataType == DV_FLOAT_VAR)
                            varType = VTYPE_Float;
                        else if (retDataType == DV_DOUBLE_VAR)
                            varType = VTYPE_Double;

                        if ( retNumDataPts > 1 )
                        {
                            varType = evt_TMS_VariableType( VTYPE_Array | varType );
                        }
                        // DPRO sites are from 0 but Ev_exec sites are from 1
                        evt_GetVariableReply( dpro_current_site + 1, varType, pRetData, retNumDataPts );
                    }
                }
                else
                {
                    sprintf( errBuff, 
                        "Error execute get DSP Receive variable:\nWhile reading variable '%s':\n\tDPRO for site %d of Pin Group '%s' not available", 
                        EV_NS( varName ), dpro_current_site + 1, EV_NS(pinString) );
                    tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, 
                            "ERROR_1_STR", 0, __FILE__, __LINE__, errBuff );
                    status = EV_DSP_RCV_BAD_CALC;
                    break;
                }
            }
        }

        Expr *res = DPRO.GetResultExpr ();
        if (res != NULL)
        {
            return *res;
        }
    }
err_rtn :
    Expr &NoVal = DPRO.GetNoValueExpr ();
    return NoVal;
}

Expr &ExecGetVariable (EVO_PinGroupExpr &pins, const char *var_name)
{
	printf( "     ######  ExecGetVariable\n" );

    ev_DPROIntf &DPRO = ev_GetDPROInfo ();
    EV_Pgid pgid = pins.GetPgid ();
    if (ev_DPROConfig::ValidGroup( pgid, ev_RunTime.GetTestName(), 
                   evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn() ) ) )
    return DPRO.GetVariable (pgid, var_name);

    Expr &NoVal = DPRO.GetNoValueExpr ();
    return NoVal;
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ev_DPROConfig class */

ev_DPROConfig::
ev_DPROConfig ()
  : BaseSharedObject (), ExecMode (EVP_ExecuteNormal), ThreadId (-1),
    Pins (BASE_SHARED_SHMINFO, -1, 8), Setups (BASE_SHARED_SHMINFO, 8, 4), 
    CpmLocs (BASE_SHARED_SHMINFO), LocSets (BASE_SHARED_SHMINFO),
    Locs (BASE_SHARED_SHMINFO)
{
}

ev_DPROConfig::
~ev_DPROConfig ()
{
    Zap ();
}

void ev_DPROConfig::
Zap ()
{
    Pins.Zap ();
    Setups.Zap ();
    CpmLocs.Zap ();
    LocSets.Zap ();
    Locs.Zap ();
}

void ev_DPROConfig::
SetThreadId (int tid)
{
    ThreadId = tid;
}

void ev_DPROConfig::
SubmitLoc (int pin_order, int cpm_loc)
{
    tr_assert (pin_order >= 0);
    int loc = EV_GetPatLocDvmSupp(cpm_loc, (ExecMode == EVP_ExecuteDVM));
    if (loc >= 0) {
    int unique_cpm = CpmLocs.FindValue (loc);
    if (unique_cpm < 0) {
        unique_cpm = CpmLocs.LargestDefined () + 1;
        CpmLocs[unique_cpm] = loc;
    }
    tr_assert (unique_cpm >= 0);
    if (unique_cpm > 31) {
        int max_pins = LocSets.LargestDefined ();
        LocSets.PreSize (max_pins, unique_cpm / 32);
    }
    LocSets[pin_order][unique_cpm / 32] |= (1 << (unique_cpm & 0x1F));
    }
}

void ev_DPROConfig::
ResolveLocs ()
{
    int Num = Pins.LargestDefined () + 1;
    Locs.PreSize (Num);
    int Bytes = ((CpmLocs.LargestDefined () / 32) + 1) * sizeof (int);
    for (int ii = 0; ii < Num; ii++) {
    Locs[ii] = -1;
    int *Cmp = LocSets[ii].GetArray ();
    tr_assert (Cmp != NULL);
    for (int zz = 0; zz < ii; zz++) {
        if (memcmp (Cmp, LocSets[zz].GetArray (), Bytes) == 0) {
        Locs[ii] = zz;
        break;
        }
    }
    if (Locs[ii] == -1)
        Locs[ii] = ii;
    }
}

boolean ev_DPROConfig::
ValidGroup( const EV_Pgid &pgid, const char *TestName, const char *SetupName, ev_DPRO_MeasureMode measureMode )
{
    /* first of all check whether the pingroup itself is valid */
    if( pgid.Valid() ) {
	system_config_struct *cf = &( ev_ts->TesterHWConfig );
	int num_pins = 0;
	int *pins = pgid.GetPinList( num_pins );
	tr_assert( pins != NULL );

	/* check if the number of pins valid for DvmMuxDproMode */
	if ( ( measureMode != DPRO_Standard ) && ( num_pins > MAX_PINS_DVMMUXMODE ) )
	{
	    char err_buff[2048];
	    sprintf( err_buff, 
		 "Invalid number of pins for DvmMuxDproMode in pin group %s, Test: %s, Setup: %s\n"
		 "\tNumber of pins must be %d or less. There are %d in this pin group\n",
		 EV_NS( pgid.IsGroup() ? pgid.GetExprString() : pgid.GetFullName() ),
		 EV_NS( TestName ), EV_NS( SetupName ), MAX_PINS_DVMMUXMODE, num_pins );
	    tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_buff );
	    return FALSE;
	}

	ev_SiteIterator Iter ( EV_CURTP -> GetLoadedSites () );
	/* iterate through all loaded sites */
	for( int site = Iter.Start(); !Iter.Done(); site = Iter.Next () ) {
	    int segment = -1;
	    int instance = -1;
	    /* check every pin in the pingroup */
	    for ( int pin = 0; pin < num_pins; pin++ ) {
		int t_pin = EV_Pgid ( pins[pin] ).GetTCNum( site );
		/* check if the returned tester channel number is valid */
		if( ( t_pin < 0 ) || ( t_pin >= MAX_TESTER_PINS ) ) {
		    char err_buff[2048];
		    sprintf( err_buff, 
			 "Invalid instrument (pin %s) included in the pingroup %s, Test: %s, Setup: %s, Site: %d\n"
			 "\tExpected resource: %s, Actual resource: %s\n",
			 EV_NS( EV_Pgid( pins[pin] ).GetFullName()), 
			 EV_NS( pgid.IsGroup() ? pgid.GetExprString() : pgid.GetFullName() ),
			 EV_NS( TestName ), 
			 EV_NS( SetupName ), 
			 site,
			 EV_NS2( evX_ResourceTypeName(evDigitalPin) ),
			 EV_NS2( evX_ResourceName(ev_TesterResource ( t_pin ) ) ) );
		    tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_buff );
		    return FALSE;
		}
        
		/* check if pin is valid for DvmMuxDproMode - must be all even pins */
		/* all pins in the Mux Pin Group will be the odd partner pins */
		if ( ( measureMode != DPRO_Standard ) && ( t_pin & 1 ) ) {
		    char err_buff[2048];
		    sprintf( err_buff, 
			 "Invalid pin for DvmMuxDproMode in pin group %s, Test: %s, Setup: %s, Site: %d\n"
			 "\tAll pins must be even. Found %s (digital pin %d) in this pin group.\n",
			 EV_NS( pgid.IsGroup() ? pgid.GetExprString() : pgid.GetFullName() ),
			 EV_NS( TestName ), EV_NS( SetupName ), site, 
			 EV_NS( EV_Pgid( pins[pin] ).GetName() ), t_pin );
		    tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_buff );
		    return FALSE;
		}
        
		/* for DPRO lite the pin group has to be within the same segment */
		/* first of all find out whether it is DPRO or DPRO lite */
		int cur_instance = t_pin/EV_PINS_PER_DPRO;
		evC_board_types_t bd_type = cf->GetBoardType( EVc_LOG_MEM_BD, 0, 0, cur_instance );

		/* check if the board is installed */
		if( bd_type == EVb_BD_NOT_INSTALLED || bd_type == EVb_LAST_BOARD ){
		    char err_buff[1024];
		    sprintf( err_buff,
			 "DPRO board instance nr %d is not installed, Pin: %s, Test: %s, Setup: %s, Site %d\n",
			 cur_instance,
			 EV_NS( EV_Pgid( pins[pin] ).GetFullName()),
			 EV_NS( TestName ), 
			 EV_NS( SetupName ),
			 site );
		    tr_error_handler( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_buff );
		    return FALSE;
		}
		/* the calculate current segment (64 or 128 bit - depending whether it's DPRO lite or heavy ) */
#ifdef  THERE_IS_NO_DPRO_HEAVY
		int pin_seg = ( (bd_type == EVb_DPROL) || (bd_type == EVb_DPROPL) ) ?
	    					t_pin / ( EV_PINS_PER_DPRO / 2 ) : cur_instance;
#else
	    int pin_seg = t_pin / ( EV_PINS_PER_DPRO / 2 );
#endif
	    if( segment < 0 ){
		segment = pin_seg;
		instance = cur_instance;
	    }
	    else {
		if( segment != pin_seg || instance != cur_instance ) {
		char err_buff[2048];
		sprintf( err_buff,
		     "Pingroup %s includes pins from more than one %d-bit section, Test: %s, Setup: %s, Site: %d\n",
			 EV_NS( pgid.IsGroup() ? pgid.GetExprString() : pgid.GetFullName() ), 
#ifdef  THERE_IS_NO_DPRO_HEAVY
			 ( (bd_type == EVb_DPROL) || (bd_type == EVb_DPROPL) ) ? (EV_PINS_PER_DPRO/2) : EV_PINS_PER_DPRO,
#else
			 (EV_PINS_PER_DPRO/2),
#endif
			 EV_NS( TestName ),
			 EV_NS( SetupName),
			 site );
		tr_error_handler ( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_buff );
		return FALSE;
		}
	    }

        }
    }
    return TRUE;
    }
    char err_buff[1024];
    sprintf( err_buff,
         "Invalid pingroup: %s, Test %s, Setup %s\n", 
         EV_NS( pgid.IsGroup() ? pgid.GetExprString() : pgid.GetFullName() ), 
         EV_NS( TestName ),
         EV_NS( SetupName ) );
    tr_error_handler( CONTINUE, DPRO_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_buff );
    return FALSE;
}

/* ***************************************************************************** */

evd_dpro_lite_manager::
evd_dpro_lite_manager () : BaseSharedObject (), ExecMode (EVP_ExecuteNormal), NumChans (EVd_DPL_CHAN_PER_BOARD)
{
    Zap ();
}

evd_dpro_lite_manager::
evd_dpro_lite_manager (const evd_dpro_lite_manager &other) : BaseSharedObject (), ExecMode (other.ExecMode), NumChans (other.NumChans)
{
    CopyConfig (other);
}

evd_dpro_lite_manager::
~evd_dpro_lite_manager ()
{
}

evd_dpro_lite_manager &evd_dpro_lite_manager::
operator = (const evd_dpro_lite_manager &other)
{
    ExecMode = other.ExecMode;
    NumChans = other.NumChans;
    CopyConfig (other);
    return *this;
}

void evd_dpro_lite_manager::
SetMode (EVP_ExecutionMode mode)
{
   ExecMode = mode;
   NumChans = (ExecMode == EVP_ExecuteDVM) ? EVd_DPL_CHAN_PER_BOARD / 2 : EVd_DPL_CHAN_PER_BOARD;
}

void evd_dpro_lite_manager::
CopyConfig (const evd_dpro_lite_manager &other)
{
    memcpy (&Data, &other.Data, sizeof (Data));
}


void evd_dpro_lite_manager::
Zap ()
    {
    for (int dpro = 0; dpro < EV_MAX_DPRO; dpro++)
        for (int chan = 0; chan < EVd_DPL_CHAN_PER_BOARD; chan++)
            for (int set = 0; set < EVd_DPL_SETS_PER_CHAN; set++)
                for (int site = 0; site < EVd_DPL_SITES_PER_SET; site++)
                    Data[dpro][chan][set][site].Zap ();
    }

inline int evd_GetDPChan (int chan, int set = 0, int site = 0)
{
    return ((site & (EVd_DPL_SITES_PER_SET - 1)) | 
        ((set & (EVd_DPL_SETS_PER_CHAN - 1)) << (EVd_DPL_SITES_PER_SET / 2)) |
        ((chan & (EVd_DPL_CHAN_PER_BOARD - 1)) << ((EVd_DPL_SITES_PER_SET + EVd_DPL_SETS_PER_CHAN) / 2)));
}

const evd_dpro_data_t &evd_dpro_lite_manager::
GetData (int dpro, int chan, int set, int site) const
{
    tr_assert (ValidDpro (dpro));
    tr_assert ((chan >= 0) && (chan < EVd_DPL_CHAN_PER_BOARD));
    tr_assert ((set >= 0) && (set < EVd_DPL_SETS_PER_CHAN));
    tr_assert ((site >= 0) && (site < EVd_DPL_SITES_PER_SET));
    return Data[dpro][chan][set][site];
}

evd_dpro_data_t &evd_dpro_lite_manager::
GetData (int dpro, int chan, int set, int site)
{
    tr_assert (ValidDpro (dpro));
    tr_assert ((chan >= 0) && (chan < EVd_DPL_CHAN_PER_BOARD));
    tr_assert ((set >= 0) && (set < EVd_DPL_SETS_PER_CHAN));
    tr_assert ((site >= 0) && (site < EVd_DPL_SITES_PER_SET));
    return Data[dpro][chan][set][site];
}

evd_dpro_data_t &evd_dpro_lite_manager::
GetData (int dpro, int dpchan)
{
    tr_assert (ValidDpro (dpro));
    tr_assert ((dpchan >= 0) && (dpchan < EVd_DPL_NUM_DPCHAN));
    return Data[dpro][evd_GetChan (dpchan)][evd_GetSet (dpchan)][evd_GetSite (dpchan)];
}


int evd_dpro_lite_manager::
AllocSerial (int dpro, int Pgid, int Site, int Loc, int suggested)
    {
    if (ValidDpro (dpro))
        {
        if (suggested >= 0)
            {           /* First see if we can put it where is was before */
            evd_dpro_data_t &data = GetData (dpro, suggested);
            if (data.fields.Inited == FALSE)
                {
                data.SetFields (Pgid, Site, Loc, TRUE);
                return suggested;
                }
            if ((data.fields.Pgid == Pgid) && (data.fields.Site == Site) && (data.fields.Serial != FALSE))
                {
                data.fields.Loc = Loc;
                return suggested;
                }
            }
        /* Have to allocate it, look for same pgid first */
        int t_pin = EV_Pgid (Pgid).GetPgid (0).GetTCNum (Site); 
        tr_assert ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS));
        int set = ((t_pin >> 6) & 1);       /* sets are grouped by 64 pins, we assume the first pin is in the correct segment */
	int chan = 0;
        for ( chan = 0; chan < NumChans; chan++)
            {
            if ((Data[dpro][chan][set][0].fields.Inited == TRUE) && 
                (Data[dpro][chan][set][0].fields.Pgid == Pgid) &&
                (Data[dpro][chan][set][0].fields.Serial == TRUE))
                {
                /* Due to a HARDWARE bug on the lite, only the first two sites per set are available
                   to be used. I updated the following line instead of changing the EVd_DPL_SITES_PER_SET
                   define because that would cause many other issues with the design that would have
                   to be verified. .MED. */
                for (int site = 1; site < (EVd_DPL_SITES_PER_SET / 2); site++)
                    {
                    if (Data[dpro][chan][set][site].fields.Inited == FALSE)
                        {
                        Data[dpro][chan][set][site].SetFields (Pgid, Site, Loc, TRUE);
                        return evd_GetDPChan (chan, set, site);
                        }
                    }
                }
            }
        /* Look for adjoining slot with same CPM location */
        int other_set = (set == 0) ? 1 : 0;
        for (chan = 0; chan < NumChans; chan++)
            {
            if ((Data[dpro][chan][set][0].fields.Inited == FALSE) && (Data[dpro][chan][other_set][0].fields.Inited == TRUE) &&
                (Data[dpro][chan][other_set][0].fields.Loc == Loc))
                {
                Data[dpro][chan][set][0].SetFields (Pgid, Site, Loc, TRUE);
                return evd_GetDPChan (chan, set, 0);
                }
            }
        /* Look for an open channel */
        for (chan = 0; chan < NumChans; chan++)
            {
            if ((Data[dpro][chan][set][0].fields.Inited == FALSE) && (Data[dpro][chan][other_set][0].fields.Inited == FALSE))
                {
                Data[dpro][chan][set][0].SetFields (Pgid, Site, Loc, TRUE);
                return evd_GetDPChan (chan, set, 0);
                }
            }
        }
    return -1;
    }


int evd_dpro_lite_manager::
AllocParallel (int dpro, int Pgid, int Site, int Loc, int suggested)
    {
    if (ValidDpro (dpro))
        {
        if (suggested >= 0)
            {           /* First see if we can put it where is was before */
            evd_dpro_data_t &data = GetData (dpro, suggested);
            if (data.fields.Inited == FALSE)
                {
                data.SetFields (Pgid, Site, Loc, FALSE);
                return suggested;
                }
            if ((data.fields.Pgid == Pgid) && (data.fields.Site == Site) && (data.fields.Serial == FALSE))
                {
                data.fields.Loc = Loc;
                return suggested;
                }
            }
        /* Have to allocate it */
        int t_pin = EV_Pgid (Pgid).GetPgid (0).GetTCNum (Site); 
        tr_assert ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS));
        int set = ((t_pin >> 6) & 1);       /* sets are grouped by 64 pins, we assume the first pin is in the correct segment */
        /* Look for adjoining slot with same CPM location */
        int other_set = (set == 0) ? 1 : 0;
	int chan = 0;
        for ( chan = 0; chan < NumChans; chan++)
            {
            if ((Data[dpro][chan][set][0].fields.Inited == FALSE) && (Data[dpro][chan][other_set][0].fields.Inited == TRUE) &&
                (Data[dpro][chan][other_set][0].fields.Loc == Loc))
                {
                Data[dpro][chan][set][0].SetFields (Pgid, Site, Loc, FALSE);
                return evd_GetDPChan (chan, set, 0);
                }
            }
        /* Look for an open channel */
        for (chan = 0; chan < NumChans; chan++)
            {
            if ((Data[dpro][chan][set][0].fields.Inited == FALSE) && (Data[dpro][chan][other_set][0].fields.Inited == FALSE))
                {
                Data[dpro][chan][set][0].SetFields (Pgid, Site, Loc, FALSE);
                return evd_GetDPChan (chan, set, 0);
                }
            }
        }
    return -1;
    }


boolean evd_dpro_lite_manager::
HasData (int dpro) const
{
    if (ValidDpro (dpro)) {
    for (int chan = 0; chan < NumChans; chan++) {
        for (int set = 0; set < EVd_DPL_SETS_PER_CHAN; set++) {
        const evd_dpro_data_t &data = GetData (dpro, chan, set, 0);
        if (data.fields.Inited)
            return TRUE;
        }
    }
    }
    return FALSE;
}

void evd_dpro_lite_manager::
DebugDump (FILE *fp, int indent) const
{
    fprintf (fp, "%sDPRO-lite Allocation Manager\n", Indent (indent));
    for (int dpro = 0; dpro < EV_MAX_DPRO; dpro++) {
    if (HasData (dpro)) {
        fprintf (fp, "%sBoard: %d (%4d - %4d)\n", Indent (indent), dpro, dpro * EV_PINS_PER_DPRO, ((dpro + 1) * EV_PINS_PER_DPRO) - 1);
        for (int chan = 0; chan < NumChans; chan++)
            for (int set = 0; set < EVd_DPL_SETS_PER_CHAN; set++)
                fprintf (fp, "%sChannel %d: Set %02d: %s  %s  %s  %s\n", Indent (indent + 1), chan, set * (EV_PINS_PER_DPRO / 2), 
                GetData (dpro, chan, set, 0).Id (), GetData (dpro, chan, set, 1).Id (),
                GetData (dpro, chan, set, 2).Id (), GetData (dpro, chan, set, 3).Id ());
    }
    }
    fprintf (fp, "\n");
}

/* ***************************************************************************** */

void evd_dpro_data_t::
SetFields (int pgid, int site, int loc, boolean is_serial)
{
    fields.Pgid = pgid;
    fields.Site = site;
    fields.Loc = loc;
    fields.Serial = is_serial;
    fields.Inited = TRUE;
}

void evd_dpro_data_t::
Zap ()
{
    fields.Pgid = 0xFFFF;
    fields.Site = 0;
   	// Direct assignment makes GCC 4.3 bark on large integer assignment to unsigned
   	// and possible value alteration.	
	unsigned32 uAllBits = 0xFFFFFFFF; 
	fields.Loc = uAllBits;
    fields.Serial = FALSE;
    fields.Inited = FALSE;
}

#include <EV_Buf.hxx>

const char *evd_dpro_data_t::
Id () const
{
    char buff[128];
    if (fields.Inited == FALSE)
    sprintf (buff, ".:.....:.:...");
    else
        sprintf (buff, "%c:%5d:%d:%3d", (fields.Serial ? 'S' : 'P'), fields.Pgid, fields.Site, fields.Loc);
    return EV_Buffer::Submit (buff);
}

/* ***************************************************************************** */

//this function retrieves the information(pattern:label+offset) related with a
//given vector location(physical) in a given thread. Ideally 'thread' should be
//an enVision EVO_Thread object, but since it is not acceptable in dpro TM, we
//took it's address and stores it as a LWORD, when we have to do it the other
//way around, we have to cast it to an EVO_Thread object, it's kind of dangerous
char *ev_DSP_Rcv_get_pat_loc_info (LWORD thread, int loc)
    {
    //returns a static string, 256 should be enough
    static char pat_info[256] = "";

    *pat_info = '\0'; //always init to null string
    return pat_info;
    }
                    




