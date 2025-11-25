/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPARC_BitMapFails.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 11/30/07 17:55:54
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPARC_BitMapFails.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
             
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPARC_BitMapFails.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     11/30/07    First release of SPARC_BitMapFails   ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : SPARC_BitMapFails.cxx
//  Purpose: Source file for SPARC_BitMapFails
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "SPARC_BitMapFails.hxx"
#include "SPARC_BitMapFails.mid"
#include <MemoryBitMap.hxx>

/* ***************************************************************************** */
extern ev_SiteNumber ev_ExprSite;
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

ev_multi_int32 SPARC_BitMapFails::
Execute( void )
{
    ev_multi_int32 ret = 0;
    EV_BitMapContainer *BMC = (EV_BitMapContainer *)TR_FindSymbol(BitMapObject, EV_MEMORY_BITMAP);
    if ((BMC != NULL) && ValidSite(ev_ExprSite)) {
	/* The rules for getting the number of fails goes, if MemoryDescriptor
	   is defined, use it's default view setting, else if Physical view is
	   available use it, and lastly use the Logical view's number fails. */
	int BId = BMC -> MemoryId();
	if (BId >= 0) {
	    EV_BitMapViewType view = EVM_AsDefined;
	    ev_VMBitMap &BM = ev_MemDescBitMaps[BId];
	    ev_MemCacheSite *SBM = BM.GetSiteData(ev_ExprSite - 1);
	    if (SBM != NULL) {
		ev_MemCacheSite *SBMPhy = SBM -> GetPhysicalData();
	    	const EV_MemoryDescriptor *Mem = BM.GetDescriptor();
	    	if (Mem != NULL)
		    view = Mem -> GetDefaultView();
	    	if (view == EVM_AsDefined)
		    view = (SBMPhy != NULL) ? EVM_Physical : EVM_Logical;
		else if ((view == EVM_Physical) && (SBMPhy == NULL))
		    view = EVM_Logical;
		if (view == EVM_Physical)
		   ret[ev_ExprSite] = SBMPhy -> NumberFails();
		else
		   ret[ev_ExprSite] = SBM -> NumberFails();
	    }
	}
    }
    return ret;
}

/* ***************************************************************************** */

void SPARC_BitMapFails::
ProgramLoad( void )
{
}

//------------------------------------------------------------------------------
void SPARC_BitMapFails::
ProgramUnLoad( void )
{
}

//------------------------------------------------------------------------------
void SPARC_BitMapFails::
ProcessStart( void )
{
}

//------------------------------------------------------------------------------
void SPARC_BitMapFails::
ProcessEnd( void )
{
}

//------------------------------------------------------------------------------
void SPARC_BitMapFails::
ResetRecover( void )
{
}

//------------------------------------------------------------------------------
const char* SPARC_BitMapFails::
CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
}

