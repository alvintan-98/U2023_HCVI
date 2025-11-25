////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  Pattern.cpp
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation, shunter_UTL_115048
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <PatternLV.hxx>
#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <MemoryDescriptor.hxx>
#include <TriggerRefId.hxx>
#include <EV_Attr.hxx>
#include <UTLErrorHandler.hxx>
#include "PatSetup.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <Unison.h>
#include <UTL_TracerExtensions.h>

#include <BaseObjSupport.h>
#include <dev/PinSupport.h>
#include <PWTResolver.h>

using namespace std;

namespace { // local functions
    inline bool hasMTD(int numDomains)           { return (numDomains > 1); }
    inline bool hasMTD(const EVO_TIPattern &pat) { return (pat.GetNumDomains() > 1); }

    int getDomainIdx(const EVO_TIPattern &pat, const char *domain)
    {
        int numDomains = pat.GetNumDomains();
        if (!hasMTD(numDomains))
            return 0;

        if (domain)
            for (int idx = 0; idx < numDomains; ++idx) {
                const char *name = pat.GetDomainName(idx);
                if (name && strcmp(name, domain) == 0) // found
                    return idx;
            }

        return -1;
    }

    void getAliasData(std::string &data, int vector, EVO_TIPattern *pat, PatternLV *patlv)
    {
        EV_HeaderId       shid = patlv->GetHeaderId(vector);
        EVO_SignalHeader *sh   = shid.GetHeader();
        if (!sh) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get "
                            "the pin information",  NULL, __FILE__, __LINE__ );
            return;
        }
        
        EV_Pgid vecpins = sh->GetSignalPins();
        int     num_pins = vecpins.NumPins();
        int     num_scan_elements = sh->GetMaxScanChainLength();

        if (num_scan_elements == 0) {
            int         vec_data_size = sh->GetMaxVectorSize();
            char        vec_data_buf[vec_data_size];
            const char *wftref, *header;
            vec_data_buf[0] = '\0';
            if (patlv->GetVectorData(vector, vec_data_buf, vec_data_size,
                                     &wftref, &header, FALSE, false) == 0)
                data = vec_data_buf;
        }
        else {
            EVP_PatternGroup * pGroup = pat->GetPGPtr();
            if (!pGroup)
                return;

            // return the scan background vector for the specified vector.
            int    background_index = patlv->GetVectorBackgroundIndex (vector);
            int16 *background_vec = patlv->GetBackgroundVectorData(background_index);

            EV_HeaderId      &defsh = patlv->GetDefaultHeaderId();
            EVO_SignalHeader *default_sh = defsh.GetHeader();
            if (!default_sh) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to "
                                "get the pin information",  NULL, __FILE__, __LINE__);
                return;
            }

            EV_Pgid lvpins = default_sh->GetSignalPins();  
            int*  pin_list = lvpins.GetPinList(num_pins);
            
            if (background_vec != NULL) {
                for (int  pin_index  = 0; pin_index <  num_pins; pin_index++) {
                    int pin = pin_list[pin_index];
                    int cellid = background_vec[pin];
                    data += pGroup->GetAlias(pin, cellid);
                }
            }
        }
    }

    void getAliasData(std::string &data, int vector, const PinML &pins,
                      EVO_TIPattern *pat, PatternLV *patlv, std::string *pinErrs = 0)
    {
        int npins = pins.GetNumPins();
        if (npins < 1) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Pins parameter is not valid.",
                            NULL, __FILE__, __LINE__);
            return;
        }
        const Int2dArray* lToGcellIds = patlv->GetLtoGCellIds();
        if (!lToGcellIds)
            return;

        EVP_PatternGroup *pGroup = pat->GetPGPtr(); 
        if (!pGroup)
            return;

        bool                  openedWs = false;
        WSVectorDataStorage *wsPtr = patlv->GetWSPtr(openedWs, true);
        if (!wsPtr)
            return;

        EV_HeaderId       shid = patlv->GetHeaderId(vector);
        EV_Pgid           pat_pins = patlv->GetLVPins();
        EVO_SignalHeader *sh = shid.GetHeader();
        if (!sh) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get "
                            "the pin information",  NULL, __FILE__, __LINE__ );
            return;
        }

        if (pinErrs)
            pinErrs->clear();
        
        bool   scan_vector = sh->ContainsScanPins();
        int16 *background_vec = NULL;
        if (scan_vector == true) {
            int background_index = patlv->GetVectorBackgroundIndex (vector);
            background_vec = patlv->GetBackgroundVectorData(background_index);
        }

        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        utl_IPinMLIter   ipins_iter;
        for (ipins_iter = ipins.Begin(UTL_SiteInfo::GetFirstActiveSite());
             !ipins_iter.End(); ++ipins_iter) {
            int     pin_pgidv = (*ipins_iter).GetPgid();
            EV_Pgid pin_pgid(pin_pgidv);
            int     cellid;
            if (pat_pins.ElementOf(pin_pgid)) {
                if (scan_vector == false) {
                    int scan_cell = 0;
                    int lcellid = wsPtr->GetLevelData(vector, pin_pgidv, &scan_cell);
                    cellid = (*lToGcellIds)[pin_pgidv][lcellid];
                }
                else {
                    // return the scan background vector information for the specifed pin.
                    cellid = background_vec[pin_pgidv];
                }
                data += pGroup->GetAlias(pin_pgidv, cellid);
            }
            else if (pinErrs) {
                if (!pinErrs->empty()) *pinErrs += " ";
                *pinErrs += pin_pgid.GetName();
            }
            else
                data += " ";
        }
        
        if (openedWs)
            patlv->CleanupVectorData();
    }

    void getVectorInfo(PatternVectorInfo &ret, int vec, EVO_TIPattern *pat, PatternLV *patlv)
    {
        // Label assigned to this vector.
        ret.Label = patlv->GetLabel(vec);

        EVP_PatternGroup *pGroup = pat->GetPGPtr();
        if (!pGroup)
            return;

        EV_HeaderId       shid = patlv->GetHeaderId(vec);
        EVO_SignalHeader *sh   = shid.GetHeader();
        if (!sh) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get "
                            "the pin information",  NULL, __FILE__, __LINE__);
            return;
        }

        int num_scan_elements = sh->GetMaxScanChainLength();
        if (num_scan_elements > 0) {
            ret.VectorType = PATTERN_VECTOR_SCAN;
            EV_HeaderId      &defsh      = patlv->GetDefaultHeaderId();
            EVO_SignalHeader *default_sh = defsh.GetHeader();
            if (!default_sh) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get "
                                "the default pin information",  NULL, __FILE__, __LINE__);
                return;
            }
            
            const EV_Pgid &background_pgid = default_sh->GetSignalPins();
            ret.ScanBackgroundPins =  UTL_GetPinMLFromPgid((int)background_pgid);
        }
        else
            ret.VectorType = PATTERN_VECTOR_PARALLEL;

        //ret.AliasData = GetAliasData(vec);
        std::string data;
        getAliasData(data, vec, pat, patlv);
        ret.AliasData = data.c_str();
        
        // Micro instruction string for this vector.
        ret.MicroInstr = patlv->GetMicroInst(vec);
        
        // Trigger string for this vector.
        int numTriggers = patlv->GetNumTriggerRefs();
        if (numTriggers > 0) {
            bool hasTrigger = false;
            string triggerStr = "[";
            for(int it = 0; it < numTriggers; it++) {
                const char *ref = patlv->GetTriggerInst(vec, it);
                if (ref) {
                    triggerStr += ref;
                    hasTrigger = true;
                }
                if (it != numTriggers-1)
                    triggerStr += ",";
            }
            triggerStr += "]";
            if (hasTrigger) {
                ret.Triggers = triggerStr.c_str();
            }
        }
        
        // Comment string for this vector.
        EV_VectorCommentType cType;
        ret.Comment = patlv->GetComment(vec, &cType);

        // Waveform used on the vector
        ret.WFTRef = patlv->GetWaveformRef(vec);

        // SubsetPinList name used on the vector
	if (patlv->GetPatternType().GetPatternContent() != UTL_USEQ_PAT)
	    ret.SubsetPinsName = patlv->GetHeaderName(vec);
	else {
	    EV_HeaderId shid = patlv->GetSignalHeaderId(vec);
	    EVO_SignalHeader* sh = shid.GetHeader();
	    if (sh != NULL)
		ret.USeqPinsName = sh->GetDisplayName();
	}

        // Pins used on the vector
        EV_HeaderId hid = patlv->GetHeaderId(vec);
        if (hid.Valid()) {
            EVO_SignalHeader *sh = hid.GetHeader();
            if (sh) {
                const EV_Pgid &pgid = sh->GetSignalPins();
                ret.Pins = UTL_GetPinMLFromPgid((int)pgid);
            }
        }
    }

    bool setWFTRefName(int vector, const StringS &wftref, PatternLV *patlv)
    {
        EV_HeaderId       shid = patlv->GetHeaderId(vector);
        EVO_SignalHeader *sh   = shid.GetHeader();
        if (!sh) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get "
                            "the pin information",  NULL, __FILE__, __LINE__);
            return false;
        }
	
	// FALSE -> Workspace is not removable
	if (patlv->OpenSession(EV_WS_RANDOM, FALSE) != 0) { 
	    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to open the PatternWorkpSpace.",  NULL, __FILE__, __LINE__ );
	    return false;
	}

        EV_Pgid     vecpins       = sh->GetSignalPins();
        int         num_pins      = vecpins.NumPins();
	int         vec_data_size = sh->GetMaxVectorSize();
        char        vec_data_buf[vec_data_size];
        vec_data_buf[0] = '\0';
        const char *orig_wftref, *header;
        int         stat = patlv->GetVectorData(vector, vec_data_buf, vec_data_size,
                                                &orig_wftref, &header, FALSE, false);
        return (stat == 0 && patlv->ChangeWaveformRef(vector, vec_data_buf, wftref) == 0);
    }

    bool setAliasData(int vector, const PinML &pins, const StringS &data, PatternLV *patlv,
                      std::string *pinErrs = 0)
    {
        EV_HeaderId       shid = patlv->GetHeaderId(vector);
        EVO_SignalHeader *sh   = shid.GetHeader();
        if (!sh) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get "
                            "the pin information",  NULL, __FILE__, __LINE__);
            return false;
        }
        
        EV_Pgid vecpins = sh->GetSignalPins();
        int     num_pins = vecpins.NumPins();
        int     num_scan_elements = sh->GetMaxScanChainLength();
        if (num_scan_elements > 0) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ChangeVectorString cannot modify "
                            "Scan Vector data.", NULL, __FILE__, __LINE__);
            return false;
            
        }

	// FALSE -> Workspace is not removable
	if (patlv->OpenSession(EV_WS_RANDOM, FALSE) != 0) { 
	    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to open the PatternWorkpSpace.",  NULL, __FILE__, __LINE__ );
	    return false;
	}

	int vec_data_size = sh->GetMaxVectorSize();
        
        // get the origial vector string
        char        vec_data_buf[vec_data_size];
        vec_data_buf[0] = '\0';
        const char *wftref, *header;
        int         stat = patlv->GetVectorData(vector, vec_data_buf, vec_data_size,
                                                &wftref, &header, FALSE, false);
        if (stat != 0)
            return false;

        if (pinErrs)
            pinErrs->clear();

        // create lookup from pgid to pin index
        int             *pin_list = vecpins.GetPinList(num_pins);
        int              largest_pin = (int)vecpins.Largest();
        std::vector<int> pgidToPinIndex(largest_pin + 1);
        for (int pin_index = 0; pin_index < num_pins; pin_index++) {
            pgidToPinIndex[pin_list[pin_index]] = pin_index;
        }
        
        //  get user aliases and pins to be changed and update the vec_data_buf with the changes
        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        utl_IPinMLIter   ipins_iter;
        
        const char *user_aliases = (const char*)data;
        int         user_index = 0;
        for (ipins_iter = ipins.Begin(UTL_SiteInfo::GetFirstActiveSite());
             !ipins_iter.End(); ++ipins_iter, ++user_index) {
            int     pin_pgidv = (*ipins_iter).GetPgid();
            EV_Pgid pin_pgid(pin_pgidv);
            if (vecpins.ElementOf(pin_pgid)) {
                const char user_alias = user_aliases[user_index];
                int        vec_index = pgidToPinIndex[pin_pgidv];
                vec_data_buf[vec_index] = user_alias;
            }
            else if (pinErrs) {
                if (!pinErrs->empty()) *pinErrs += " ";
                *pinErrs += pin_pgid.GetName();
            }
        }

        if (pinErrs && !pinErrs->empty())
            return false;
        
        // update the vector with the user changes.
        return (patlv->ChangeVectorData(vector, vec_data_buf, 0) == 0);
    }
}


// UTL NAMESPACE
namespace UTL
{
// CONSTANT DECLARATION ********************************************************


// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

Pattern::Pattern()
   : Object( OBJ_PATTERN, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );
}

//------------------------------------------------------------------------------
Pattern::Pattern( const Object& the_ot )
   : Object( OBJ_PATTERN, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Pattern * ) &the_ot ) ).HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Pattern::Pattern( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type and set it type locked
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_PATTERN;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PATTERN, the_ot );
}

//------------------------------------------------------------------------------
Pattern::Pattern( const Pattern& the_ot )
   : Object( OBJ_PATTERN, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Pattern::Pattern( const Pattern& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type and set it type locked
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_PATTERN;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PATTERN, the_ot );
}

//--------------------------------------------------------------------------
Pattern::Pattern(const MagicVar & ot)
    : Object(OBJ_PATTERN,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Pattern *)&ot) -> HD);
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );
    hd.EO.MType  = ohd.EO.MType;
    hd.EO.TypeUL = false;
}

//------------------------------------------------------------------------------
Pattern::Pattern( const StringS& the_name )
   : Object( OBJ_PATTERN, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
Pattern::Pattern( const char* the_name )
   : Object( OBJ_PATTERN, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
Pattern::~Pattern()
{ UTL_TRACE_OBJECTS_NONCONST();
}

//------------------------------------------------------------------------------
Pattern& Pattern::operator=( const Object& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Pattern * ) &the_ot ) ).HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Pattern::operator=( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PATTERN, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_PATTERN;
    return( *this );
}

//------------------------------------------------------------------------------
Pattern& Pattern::operator=( const Pattern& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Pattern::operator=( const Pattern& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PATTERN, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_PATTERN;
    return( *this );
}

//------------------------------------------------------------------------------
Pattern Pattern::Find( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return(( Pattern )Object::Find(( const char* )the_name, OBJ_PATTERN ));
}

//------------------------------------------------------------------------------
Pattern Pattern::Find( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return(( Pattern )Object::Find( the_name, OBJ_PATTERN ));
}

//------------------------------------------------------------------------------
int Pattern::GetIdentifier () const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetIdentifier()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        return pat -> GetTIPatternID();
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return -1;
}


static PatternLV *GetPatternLV(const EVO_TIPattern *pat)
{
    if (pat != NULL) {
        PatternLV *patlv = pat -> GetGenericPatternLVI(0);
	if (patlv == NULL)
	    patlv = pat -> GetLoadVariation();
	if (patlv != NULL) {
	    bool openedWs = false;
	    WSVectorDataStorage *wsPtr = patlv->GetWSPtr(openedWs, true);
	    if (!wsPtr)
		return NULL;
	}

	return patlv;
    }
    return NULL;
}

static PatternLV *GetPatternLV(const EVO_TIPattern &pat)
{
    // get the reference domain index from the first PatSetup ancestor if using MTD
    int domainIdx = 0;
    if (hasMTD(pat)) {
        int num = pat.NumAncestors();
        for (int idx = 0; idx < num; ++idx) {
            BaseStatusObj *anc = pat.GetAncestor(idx);
            if (anc && anc->GetType() == EV_PAT_SETUP) {
                const EV_Clocking *clocking = ((EVO_PatSetup *)anc)->GetClockingControl();
                if (clocking) {
                    domainIdx = clocking->GetReferenceDomainIndex();
                    break;
                }
            }
        }

        if (domainIdx < 0)
            domainIdx = 0;
    }

    PatternLV *patlv = pat.GetGenericPatternLVI(domainIdx);
    if (patlv == NULL)
        patlv = pat.GetLoadVariation();
    return patlv;
}

static inline PatternLV *GetPatternLV(const EVO_TIPattern &pat, int domainIdx)
{
    return pat.GetGenericPatternLVI(domainIdx);
}


//------------------------------------------------------------------------------

PatternTypeS Pattern::GetPatternType () const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetPatternType()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    PatternTypeS ret = INVALID_PATTERN_TYPE;
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        EV_PatternType pType = pat->GetPatternType();

        UTLPatternContent pContent = pType.GetPatternContent();
        switch (pContent) {
        case UTL_LOGIC_PAT:
            ret = PATTERN_LOGIC;
            break;
	    case UTL_USEQ_PAT:
	        ret = PATTERN_USEQ;
	        break;
        case UTL_SCAN_PAT:
            ret = PATTERN_SCAN;
            break;
        case UTL_KAP_PAT:
            ret = PATTERN_KAP;
        default: break;
        }
        return ret;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
PinML Pattern::GetPatternPins () const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetPatternPins()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
	PatternLV *patlv = GetPatternLV((EVO_TIPattern*)ptr);
	if (patlv != NULL) {

	  EV_HeaderId& defsh = patlv->GetDefaultHeaderId();
	  EVO_SignalHeader* default_sh = defsh.GetHeader();
	  if (default_sh == NULL) { 
	    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get the pin information",  NULL, __FILE__, __LINE__ );
	    return UTL_VOID;
	  }
	  EV_Pgid pgid = default_sh->GetSignalPins();  
	  return UTL_GetPinMLFromPgid((int)pgid);
	}
        return UTL_VOID;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return UTL_VOID;
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfVectors () const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetNumberOfVectors()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL)
	  return patLv->GetPatternSize();
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return 0;
}

//------------------------------------------------------------------------------
StringS Pattern::GetSubsetPinsName (int vec) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetSubsetPinsName( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vec = vec % pattern_size;
            if (vec < 0 || vec >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return "";
            }
	    if (patLv->GetPatternType().GetPatternContent() != UTL_USEQ_PAT)
		return patLv -> GetHeaderName(vec);
	}
	return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

StringS Pattern::GetUSeqPinsName (int vec) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetUSeqPinsName( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int pattern_size = patLv->GetPatternSize();
            if (vec < 0 || vec >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return "";
            }
            if (patLv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) {
		EV_HeaderId shid = patLv->GetSignalHeaderId(vec);
		EVO_SignalHeader* sh = shid.GetHeader();
		if (sh != NULL)
		    return sh->GetDisplayName();
	    }
        }
        return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetWFTRefName (int vec) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetWFTRefName( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vec = vec % pattern_size;
            if (vec < 0 || vec >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return "";
            }
	    return patLv -> GetWaveformRef(vec);
	}
	return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
PatternVectorInfo Pattern::GetVectorInfo (int vec) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetVectorInfo( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    PatternVectorInfo ret = {0};

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vec = vec % pattern_size;
            if (vec < 0 || vec >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return ret;
            }

            getVectorInfo(ret, vec, pat, patLv);
        }
        return ret;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
int Pattern::GetLabelLocation (const StringS &label) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetLabelLocation( const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int phase;
	    return patLv->GetLabelLoc ((const char*)label, phase);
	}
    }
    // Help! Invalid object exception
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return -1;
}

//------------------------------------------------------------------------------
StringS Pattern::GetLabel (int vector) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetLabel ( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
              if (vector < 0 || vector >= pattern_size) { 
		  UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		  return "";
	      }

	    return pat->GetLabel(vector);
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetAliasData (int vector) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetAliasData( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {


	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return "";
            }

            std::string data;
            getAliasData(data, vector, pat, patLv);
            return data.c_str();
	}
	return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetAliasData (int vector, const PinML &pins) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetAliasData( int, const PinML )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return "";
            }

            std::string data;
            getAliasData(data, vector, pins, pat, patLv);
            return data.c_str();
	}

	return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}


//------------------------------------------------------------------------------
StringS1D Pattern::GetScanAliasData (int vector) const
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetScanAliasData( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    StringS1D ret;
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {


	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return UTL_VOID;
            }

	    EV_HeaderId shid = patLv->GetHeaderId(vector);
	    EVO_SignalHeader* sh = shid.GetHeader();
	    if(sh == NULL) {
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get the pin information",  NULL, __FILE__, __LINE__ );
		return UTL_VOID;
	    }
	    
	    EV_Pgid vecpins = sh->GetSignalPins();
	    int num_pins = vecpins.NumPins();
	    ret.Resize(num_pins);
	    int num_scan_elements = sh->GetMaxScanChainLength();
	    if (num_scan_elements == 0) 
		// not a scan vector
		return UTL_VOID;

	    int scan_vector_size = (num_scan_elements +2)*num_pins;
	    int vec_data_size = sh->GetMaxVectorSize();
	    if (num_scan_elements > 1)
		vec_data_size = scan_vector_size;


	    char* vec_data_buf = (char*)alloca(vec_data_size);
	    vec_data_buf[0] = '\0';
	    const char *wftref, *header;
	    int stat = patLv -> GetVectorData(vector, (char*)vec_data_buf, vec_data_size, &wftref, &header, FALSE, false);
	    if (stat == 0) {
		char* scan_vec = &vec_data_buf[0];
		//  split the scan vector data into separate StringS objects, one per scan pin
		int* scan_pin_list = vecpins.GetPinList(num_pins);
		for (int pin_index = 0; pin_index <  num_pins; pin_index++) {
		    char* semicolon_loc = strchr(scan_vec, ';');
		    if (semicolon_loc != NULL)
			*semicolon_loc = '\0';
		    ret[pin_index] = scan_vec;
		    scan_vec = semicolon_loc+1;
		}
	    
		return ret;
	    }
	}
	return UTL_VOID;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return UTL_VOID;
}

//------------------------------------------------------------------------------
StringS1D Pattern::GetScanAliasData (int vector, const PinML &pins) const
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetScanAliasData ( int, const PinML )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    StringS1D ret;
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return UTL_VOID;
            }

	    int npins = pins.GetNumPins();
	    if (npins < 1) {
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Pins parameter is not valid.", NULL, __FILE__, __LINE__ );
		return UTL_VOID;
	    }

	    EVP_PatternGroup * pGroup = pat->GetPGPtr();
	    if (pGroup != NULL)  {

		bool openedWs = false;
		WSVectorDataStorage * wsPtr	= patLv->GetWSPtr(openedWs,true);
		if (wsPtr != NULL) {
		    
		    EV_HeaderId shid = patLv->GetHeaderId(vector);
		    EV_Pgid pat_pins = patLv->GetLVPins();
		    EVO_SignalHeader* sh = shid.GetHeader();
		    if(sh == NULL) {
			UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to get the pin information",  NULL, __FILE__, __LINE__ );
			return UTL_VOID;
		    }
		    
		    EV_Pgid vecpins = sh->GetSignalPins();
		    ret.Resize(npins);
		    //		    str.resize(npins);
		    
		    
		    int num_scan_elements = sh->GetMaxScanChainLength();
		    bool scan_vector = sh->ContainsScanPins();
		    if (scan_vector == false) 
			// not a scan vector
			return UTL_VOID;


		    const utl_IPinML ipins = UTL_GetInternalPinML(pins);
		    utl_IPinMLIter ipins_iter;
		    
		    int pin_index = 0;
		    for (ipins_iter = ipins.Begin(UTL_SiteInfo::GetFirstActiveSite()); !ipins_iter.End(); ipins_iter++, pin_index++) {
			int pin_pgidv = (*ipins_iter).GetPgid();
			EV_Pgid pin_pgid(pin_pgidv);
			std::string str;

			if (pat_pins.ElementOf(pin_pgid)) {
			    int scan_cell = 0;
			    int num_elements_per_pin = 1;
			    if (scan_vector && vecpins.ElementOf(pin_pgid))
				num_elements_per_pin = num_scan_elements;
			    for (int pin_element = 0; pin_element  <  num_elements_per_pin; pin_element++) {
				int cellid = wsPtr->GetLevelData(vector, pin_pgidv, &scan_cell, pin_element);
				str += pGroup->GetAlias(pin_pgidv, cellid);
			    }
			}
			else
			    str += " ";
			StringS scanvec_str = str.c_str();
			ret[pin_index] = scanvec_str;
		    }
		    
		    if (openedWs)
			patLv->CleanupVectorData();
		    
		    return ret;
		}
	    }
	}

	return UTL_VOID;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return UTL_VOID;
}


int Pattern::GetScanChainLength (int vector) const
{
UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetScanChainLength( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    int chainLen = 0;

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return chainLen;
            }
            const EV_HeaderId& shid = patLv->GetSignalHeaderId(vector);
            EVO_SignalHeader *sh = shid.GetHeader();
            if (sh) {
                chainLen = sh->GetMaxScanChainLength();
            }
	}
	return chainLen;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return chainLen;
}

//------------------------------------------------------------------------------
StringS Pattern::GetMicroInstruction (int vector) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetMicroInstruction( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return "";
            }

	    return patLv -> GetMicroInst(vector);
	}
	return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}


//------------------------------------------------------------------------------
PatternVectorTypeS Pattern::GetVectorType (int vector) const

{
UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetVectorType( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    PATTERN_VECTOR_TYPE vecType = PATTERN_VECTOR_PARALLEL;

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return vecType;
            }
            const EV_HeaderId& shid = patLv->GetSignalHeaderId(vector);
            EVO_SignalHeader *sh = shid.GetHeader();
            if (sh) {
                if (sh->GetMaxScanChainLength() > 0)
                    vecType = PATTERN_VECTOR_SCAN;
            }
	}
	return vecType;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return vecType;
}



//------------------------------------------------------------------------------
bool Pattern::SetComment (int vector, const StringS &comment)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetComment( int, const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
           std::stringstream message;
           message << "Invalid API Usage: " << pat->GetNameSafe() << " is a MTD pattern.\n" <<
                "    Please use SetCommentForDomain() for an MTD configured pattern.";
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, message.str().c_str(), NULL, __FILE__, __LINE__);
           return false;
        }

        PatternLV *patLv = GetPatternLV(pat);
        if (patLv != NULL) {
    
            // FALSE -> Workspace is not removable
            if (patLv->OpenSession(EV_WS_RANDOM, FALSE) != 0) { 
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to open the PatternWorkpSpace.",  NULL, __FILE__, __LINE__ );
            return false;
            }
            
            int pattern_size = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
                if (vector < 0 || vector >= pattern_size) { 
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
            return false;
                }   
                
            return patLv->SetComment(vector, EV_COMMENT_AT_VECTOR, (std::string)comment);
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
bool Pattern::SetCommentForDomain(int vector, const StringS &comment, const StringS &domainName)
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetCommentForDomain(int, const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }


    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return false;


    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return patlv->SetComment(vector, EV_COMMENT_AT_VECTOR, (std::string)comment);

}

//------------------------------------------------------------------------------
StringS Pattern::GetComment (int vector) const
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetComment( int, const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
           std::stringstream message;
           message << "Invalid API Usage: " << pat->GetNameSafe() << " is a MTD pattern.\n" <<
                "    Please use GetCommentForDomain() for an MTD configured pattern.";
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, message.str().c_str(), NULL, __FILE__, __LINE__);
           return "";
        }

        PatternLV *patLv = GetPatternLV(pat);
        if (patLv != NULL) {
    
            // FALSE -> Workspace is not removable
            if (patLv->OpenSession(EV_WS_RANDOM, FALSE) != 0) { 
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to open the PatternWorkpSpace.",  NULL, __FILE__, __LINE__ );
            return "";
            }
            
            int pattern_size = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
                if (vector < 0 || vector >= pattern_size) { 
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
            return "";
                }
            
            std::string comment;
            patLv->GetComment(vector, EV_COMMENT_AT_VECTOR, comment);
            return comment.c_str();
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetCommentForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetCommentForDomain(int, const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }


    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";


    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }
    
    std::string comment;
    patlv->GetComment(vector, EV_COMMENT_AT_VECTOR, comment);
    return comment.c_str();

}

//------------------------------------------------------------------------------
bool Pattern::SetAliasData (int vector, const StringS &data)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetAliasData( int, const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                           "SetAliasDataForDomain() for an MTD configured pattern.",
                           NULL, __FILE__, __LINE__);
           return false;
        }

	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {

	    // FALSE -> Workspace is not removable
	    if (patLv->OpenSession(EV_WS_RANDOM, FALSE) != 0) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to open the PatternWorkpSpace.",  NULL, __FILE__, __LINE__ );
		return false;
	    }
	    
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
            }
	    
	    int status = patLv->ChangeVectorData (vector, data,0);
	    if (status == 0)
		return true;
	}
	return false;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
bool Pattern::SetAliasData (int vector, const PinML &pins, const StringS &data)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetAliasData( int, const PinML, const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                           "SetAliasDataForDomain() for an MTD configured pattern.",
                           NULL, __FILE__, __LINE__);
           return false;
        }

	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }
		
            return setAliasData(vector, pins, data, patLv);
        }
	    
	return false;
	
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
bool Pattern::SetMicroInstruction (int vector, const StringS &instruction)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetMicroInstruction( int, const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                           "SetMicroInstructionForDomain() for an MTD configured pattern.",
                           NULL, __FILE__, __LINE__);
           return false;
        }

	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {
	  int pattern_size = patLv->GetPatternSize();
	  if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
               UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
               return false;
            }

	    // FALSE -> Workspace is not removable
	    if (patLv->OpenSession(EV_WS_RANDOM, FALSE) != 0) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Internal Error, unable to open the PatternWorkpSpace.",  NULL, __FILE__, __LINE__ );
		return false;
	    }

	    int status = patLv->SetMicroInst(vector, instruction, false);
	    if (status == 0)
		return true;
	}
	return false;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
bool Pattern::SetWFTRefName (int vector, const StringS &wftref)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetWFTRefName( int, const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                           "SetWFTRefNameForDomain() for an MTD configured pattern.",
                           NULL, __FILE__, __LINE__);
           return false;
        }

	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {

	    
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
            }
	    
	    return setWFTRefName(vector, wftref, patLv);
	}
	return false;

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
bool Pattern::DeleteVector(int vector)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::DeleteVector ( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }

	    return ((patLv->DeleteVector(vector)) == 0);
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}
//------------------------------------------------------------------------------
bool Pattern::InsertVector(int vector)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::InsertVector ( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector > pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }

	    return ((patLv->InsertVector(vector)) == 0);
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfLabels (int vector) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetNumberOfLabels( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return 0;
            }
            return patLv->GetNumLabels(vector);
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return 0;
}

//------------------------------------------------------------------------------
StringS Pattern::GetLabel(int vector, int index) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetLabel ( int, int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return "";
	    }
            if (index < 0 || index >= patLv->GetNumLabels(vector)) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
		return "";  // KK return NULL
	    }

	    return patLv->GetLabel(vector, index);
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}


//------------------------------------------------------------------------------
bool Pattern::SetLabel(int vector, int index, const StringS& label)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetLabel ( int, int, const StringS& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }
            int numLabels = patLv->GetNumLabels(vector);
            if (index < 0 || index > numLabels || (index == numLabels && label == "") ) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }

	    const char* newLabel = (const char*)label;
	    if (label.Length() != 0) {
		// remove the label if it exists in the pattern some where else
		int phase = 0;
		int old_vec_offset = patLv->GetLabelLoc (newLabel, phase);
		if (old_vec_offset >= 0 && old_vec_offset != vector) 
		    patLv->RemoveLabel(newLabel);
                if (old_vec_offset == vector)
                    return true;
	    }

            bool status(true);
            if (index == numLabels) {
                status &= ((patLv->AddLabel(vector, label)) == 0);
            }
            else {
		std::vector<std::string> Labels;
                for (int ii=0; ii<numLabels; ++ii) {  // get all labels
		    const char* labelName =  patLv->GetLabel(vector, ii);
		    Labels.push_back(labelName);
                }
                for (int ii=0; ii<numLabels; ++ii) {  // remove all labels
                    status &= ((patLv->RemoveLabel(Labels[ii].c_str())) == 0);
                }
		
		if (label.Length() != 0) 
		    Labels[index] = label;
		else
		    Labels.erase(Labels.begin()+index);

                for (int ii=0; ii< Labels.size(); ++ii) {  // add back all labels
                    if (Labels[ii].empty() == false) {
                        status &= ((patLv->AddLabel(vector, Labels[ii].c_str())) == 0);
                    }
                }
            }
            return status;
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}



//------------------------------------------------------------------------------
bool Pattern::SetSyncRefInstructions(int vector, const StringS& sync_refs)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetSyncRefInstructions ( int, const StringS& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }

	    return patLv->SetSyncRefs(vector, (const char*)sync_refs);
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
StringS Pattern::GetSyncRefInstructions(int vector) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetSyncRefInstructions ( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return "";
	    }
            std::string sync_refs;
	    bool ret = patLv->GetSyncRefs(vector, sync_refs);
            if (ret) 
                return sync_refs.c_str();
            else 
                return ""; 
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
bool Pattern::AddSyncRefName(const StringS& sync_name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::AddSyncRefName ( const StringS& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
            if (sync_name == "") {
                char buf[256];
                snprintf(buf, 256, "Invalid Parameter: sync_name is empty.");
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
                return false;
            }
	    patLv->AddTriggerRef(sync_name);
            
            // run the PWTResolver to update the syncref information
            PWTResolver* resolver = PWTResolver::Instance();
            resolver->Execute();

            return true;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
bool Pattern::RemoveSyncRefName(const StringS& sync_name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::RemoveSyncRefName ( const StringS& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
            TriggerRefId trigid(sync_name);
            int index = patLv->GetTriggerRefIndex(trigid);
	    return (patLv->DeleteTriggerRef(index) == 0);
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
int Pattern::GetSyncRefIndex(const StringS& sync_name) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetSyncRefIndex( const StringS& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
            TriggerRefId trigid(sync_name);
            return patLv->GetTriggerRefIndex(trigid);
        }
        return -1;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return -1;
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfSyncRefs() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetNumberOfSyncRefs( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
            return patLv->GetNumTriggerRefs();
        }
        return 0;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return 0;
}

//------------------------------------------------------------------------------
StringS Pattern::GetSyncRefName(int index) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetSyncRefName( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);

    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
            return patLv->GetTriggerRefName(index);
        }
        return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
bool Pattern::SetSyncRefInstruction(int vector, int index, const StringS& sync_refs)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetSyncRefInstruction ( int, int, const StringS& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }
            if (index < 0 || index >= patLv->GetNumTriggerRefs()) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
		return false;
	    }

            std::string ret_sync_refs;
	    bool ret = patLv->GetSyncRefs(vector, ret_sync_refs);
            if (ret) {                
                ret_sync_refs[index] = (sync_refs == "") ? ' ' : sync_refs[0];
	        return patLv->SetSyncRefs(vector, ret_sync_refs.c_str());
            }
            else 
                return false; 
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
StringS Pattern::GetSyncRefInstruction(int vector, int index) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Pattern::GetSyncRefInstruction ( int, int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) { 
	EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
	PatternLV *patLv = GetPatternLV(*pat);
	if (patLv != NULL) {
	    int pattern_size = patLv->GetPatternSize();
	    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
	        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
		return "";
	    }
            if (index < 0 || index >= patLv->GetNumTriggerRefs()) { 
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
		return "";  // KK return NULL
	    }

            std::string sync_refs;
	    bool ret = patLv->GetSyncRefs(vector, sync_refs);
            if (ret) {                 
                return (sync_refs.substr(index, 1).c_str());
            }
            else 
                return ""; 
        }

    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
PinML Pattern::GetPins (int vector)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetPins( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int pattern_size = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return UTL_VOID;
            }

            EV_HeaderId hid = patLv->GetHeaderId(vector);
            if(hid.Valid())
            {
                EVO_SignalHeader* sh = hid.GetHeader();
                if(sh)
                {
                    const EV_Pgid &pgid = sh->GetSignalPins();
                    return UTL_GetPinMLFromPgid((int)pgid);
                }
            }
        }
        return UTL_VOID;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return UTL_VOID;
}

//------------------------------------------------------------------------------
PinML Pattern::GetPins (int vector) const
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetPins( int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int pattern_size = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return UTL_VOID;
            }

            EV_HeaderId hid = patLv->GetHeaderId(vector);
            if(hid.Valid())
            {
                EVO_SignalHeader* sh = hid.GetHeader();
                if(sh)
                {
                    const EV_Pgid &pgid = sh->GetSignalPins();
                    return UTL_GetPinMLFromPgid((int)pgid);
                }
            }
        }
        return UTL_VOID;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return UTL_VOID;
}

//==============================================================================
//------------------------------------------------------------------------------
bool Pattern::SetDefaultVector(const StringS& vector_string)
{ 
    UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::SetDefaultVector( const StringS )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                         "SetDefaultVectorForDomain() for an MTD configured pattern.",
                         NULL, __FILE__, __LINE__);
            return false;
        }
        PatternLV *patLv = GetPatternLV(pat);
        if (patLv != NULL) {
            patLv->SetDefaultVectorString(vector_string);
            return true;
        }
    }
    UTL_ReportError (UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
StringS Pattern::GetDefaultVector() const
{
    UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetDefaultVector()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                           "GetDefaultVectorForDomain() for an MTD configured pattern.",
                           NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(pat);
        const std::string retDefaultVec;
        if (patLv != NULL)
            return patLv->GetDefaultVectorString();
        return "";
    }
    UTL_ReportError (UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetPinRefInstructions(int vector) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefInstructions(int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                       "GetPinRefInstructionsForDomain() for an MTD configured pattern.",
                       NULL, __FILE__, __LINE__);
            return "";
        }

        PatternLV *patLv = GetPatternLV(*pat);
     	if (patLv != NULL) {
	        int pattern_size = patLv->GetPatternSize();
	        if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) 
                vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return "";
            }
            std::string pinRefs;
            if (patLv -> GetPinReferences(vector, pinRefs) == true)
                return pinRefs.c_str();
            return "";
        }
        return "";
	}
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}


//------------------------------------------------------------------------------
bool Pattern::SetPinRefInstructions(int vector, const StringS& pin_refs)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetPinRefInstructions(int, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                       "SetPinRefInstructionsForDomain() for an MTD configured pattern.",
                       NULL, __FILE__, __LINE__);
            return false;
        }
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int numVectors = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
                vector = vector % numVectors;

            if (vector < 0 || vector >= numVectors) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "vector is out of range.", NULL, __FILE__, __LINE__);
                return false;
            }
            return patLv->SetPinReferences(vector, (const char*)pin_refs);
        }   
        return false;
    }

    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}

//------------------------------------------------------------------------------
int Pattern::AddPinRefName(const PinRefTypeS& type, const StringS& ref_name, const PinML& pins)
{
    UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::AddPinRefName(const PinRefTypeS&, const StringS&, const PinML& )");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "AddPinRefNameForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return -1;
        }
        PatternLV *patLv = GetPatternLV(*pat);
        int index = -1;
        if (patLv != NULL) {
            EV_Pgid pgid = UTL_GetPgidFromPinML(pins);
            const char *pinName = pgid.GetName();
            switch (type) {
                case PIN_REF_DSPSEND:
                    index = patLv->AddPinReference(UTL_PAT_REF_DSPSend, (const char*)ref_name, pgid, pinName);
                    break;
                case PIN_REF_REGSEND:
                    index = patLv->AddPinReference(UTL_PAT_REF_RegSend, (const char*)ref_name, pgid, pinName);
                    break;
                case PIN_REF_CAPTURE:
                    index = patLv->AddPinReference(UTL_PAT_REF_Capture, (const char*)ref_name, pgid, pinName);
                    break;
                case PIN_REF_ALIGN:
                    index = patLv->AddPinReference(UTL_PAT_REF_Align, (const char*)ref_name, pgid, pinName);
                default: break;
            }
        }   
        return index;
    }

    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return -1;

}

//------------------------------------------------------------------------------
bool Pattern::RemovePinRefName(const StringS& ref_name)
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::RemovePinRefName(const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "RemovePinRefNameForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return false;
        }
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            for (int index = 0; index < numPinRefs; index++) {
                const char *pinRefName = patLv->GetPinReferenceName(index);
                if (strcmp(pinRefName, ref_name) == 0)
                    if (patLv->DeletePinReference(index) != -1) 
                        return true;
            }
        }
        return false;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}

//------------------------------------------------------------------------------
int Pattern::GetPinRefIndex(const StringS& ref_name) const
{ 
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefIndex(StringS)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "GetPinRefIndexForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return -1;
        }
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            for (int index = 0; index < numPinRefs; index++) {
                const char *pinRefName = patLv->GetPinReferenceName(index);
                if (strcmp(pinRefName, ref_name) == 0)
                    return index;
            }
        }
        return -1;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return -1;
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfPinRefs() const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfPinRefs()");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);        
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "GetNumberOfPinRefsForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return -1;
        }
        PatternLV *patLv = GetPatternLV(*pat);
        int numPinRefs = (patLv ? patLv->GetNumPinReferences() : -1);
        return numPinRefs;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return -1;

}

//------------------------------------------------------------------------------
PinRefTypeS Pattern::GetPinRefType(int index) const
{     
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefType(int)");
    PinRefTypeS ret = PIN_REF_INVALID;
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "GetPinRefTypeForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return ret;
        }

        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            if (index >= 0 && index < numPinRefs) {
                UTL_ReferenceType pinRefType = patLv->GetPinReferenceType(index);
                switch (pinRefType) {
                    case UTL_PAT_REF_DSPSend:
                        ret = PIN_REF_DSPSEND;
                        break;
                    case UTL_PAT_REF_RegSend:
                        ret = PIN_REF_REGSEND;
                        break;
                    case UTL_PAT_REF_Capture:
                        ret = PIN_REF_CAPTURE;
                        break;
                    case UTL_PAT_REF_Align:
                        ret = PIN_REF_ALIGN;
                    default: break;
                }
            } else 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
        }
        return ret;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return ret;
}

//------------------------------------------------------------------------------
StringS Pattern::GetPinRefName(int index) const
{ UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("Pattern::GetPinRefName(int)");
      const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
      BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (ptr != NULL) {
          EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
          if (hasMTD(*pat)) {
              UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                       "GetPinRefNameForDomain() for an MTD configured pattern.",
                       NULL, __FILE__, __LINE__);
              return "";
          }
          PatternLV *patLv = GetPatternLV(*pat);
          if (patLv != NULL) {
              int numPinRefs = patLv->GetNumPinReferences();
              if (index >= 0 && index < numPinRefs) {
                  const char *pinRefName = patLv->GetPinReferenceName(index);
                  return pinRefName;
              } else {
                  UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
                  return "";
              }
          }
          return "";
      }
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
      return "";
}


//------------------------------------------------------------------------------
PinML Pattern::GetPinRefPins(int index) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefPins(int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "GetPinRefPinsForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return UTL_VOID;
        }
        PatternLV *patLv = GetPatternLV(*pat);
      	if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            if (index >= 0 && index < numPinRefs) {
                const char *pinRefPins = patLv->GetPinReferencePins(index);
                return PinML(pinRefPins);
            } else {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
                return UTL_VOID;
            }
    	}
        return UTL_VOID;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return UTL_VOID;
}

//------------------------------------------------------------------------------
bool Pattern::SetPinRefInstruction(int vector, int index, const StringS& instruction)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetPinRefInstruction(int, int, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                       "SetPinRefInstructionForDomain() for an MTD configured pattern.",
                       NULL, __FILE__, __LINE__);
            return false;
        }
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            int numVectors = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
                vector = vector % numVectors;

            if (vector < 0 || vector >= numVectors) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "vector is out of range.", NULL, __FILE__, __LINE__);
                return false;
            }
            if (index < 0 || index > patLv->GetNumPinReferences()) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "index is out of range.", NULL, __FILE__, __LINE__);
                return false;
            }

            return patLv->SetPinReferenceInst (vector, index, (const char*)instruction);
        }   
        return false;
    }

    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}


//------------------------------------------------------------------------------
StringS Pattern::GetPinRefInstruction(int vector, int index) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefInstruction(int, int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                       "GetPinRefInstructionForDomain() for an MTD configured pattern.",
                       NULL, __FILE__, __LINE__);
            return "";
        }

        PatternLV *patLv = GetPatternLV(*pat);
     	if (patLv != NULL) {
	        int pattern_size = patLv->GetPatternSize();
	        if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) 
                vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return "";
            }
            if (index < 0 || index > patLv->GetNumPinReferences()) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "index is out of range.", NULL, __FILE__, __LINE__);
                return "";
            }

            return patLv -> GetPinReferenceInst(vector, index);
        }
        return "";
	}
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}


//------------------------------------------------------------------------------
StringS Pattern::GetDefBackgroundAliasData() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetDefBackgroundAliasData()");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "GetDefBackgroundAliasDataForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return "";
        }

        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {
            std::string alias;
            bool ret = patLv->GetDefaultBackgroundVectorAliases(alias);
            if (ret == true) 
                return alias.c_str();
            else 
                return "";
        }
        return "";
    }

    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}

//------------------------------------------------------------------------------
bool Pattern::SetDefBackgroundAliasData(const StringS& vector_string)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetDefBackgroundAliasData(const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        if (hasMTD(*pat)) {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Invalid pattern: Please use "
                     "GetDefBackgroundAliasDataForDomain() for an MTD configured pattern.",
                     NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat);
        return (patLv ? patLv->SetDefaultBackgroundVectorAliases((const char*)vector_string) : false);
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}


//------------------------------------------------------------------------------
StringS Pattern::GetAliasMap () const
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetAliasMap()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {

            return patLv -> GetDefaultAliasMapName();
        }
        return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetAliasMap (const PinML &pins) const
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Pattern::GetAliasMap( const PinML )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {

        int npins = pins.GetNumPins();
        if (npins < 1) {
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Pins parameter is not valid.", NULL, __FILE__, __LINE__ );
            return "";
        }

        EVO_TIPattern * pat = (EVO_TIPattern*)ptr;
        PatternLV *patLv = GetPatternLV(*pat);
        if (patLv != NULL) {

            EV_Pgid pinPgid = UTL_GetPgidFromPinML(pins);
            const char* pinName = pinPgid.GetName();

            int num_rows = patLv->GetNumPinAliasMapRecords();
            for (int ii = 0; ii < num_rows; ii++)
            {
                const char* rowName = patLv->GetPinAliasMapPins(ii);
                if (strcmp(rowName, pinName) == 0)
                    return patLv->GetPinAliasMapName(ii);
            }
        }
        return "";
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
    return "";
}

//------------------------------------------------------------------------------
int Pattern::GetPeriodRatio() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPeriodRatio()");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    // return first domain group's period ratio
    const EVO_TIPattern *pat = static_cast<const EVO_TIPattern *>(ptr);
    return (hasMTD(*pat) ? pat->GetPeriodRatio(0) : 1);
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfDomains() const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfDomains()");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    const EVO_TIPattern *pat        = static_cast<const EVO_TIPattern *>(ptr);
    int                  numDomains = pat->GetNumDomains();
    return (hasMTD(numDomains) ? numDomains : 1);
}

//------------------------------------------------------------------------------
const StringS Pattern::GetDomainName(int domainIndex) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetDomainName(int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return UTL_VOID;
    }

    const EVO_TIPattern *pat        = static_cast<const EVO_TIPattern *>(ptr);
    int                  numDomains = pat->GetNumDomains();
    if (!hasMTD(numDomains))
        return "";

    if (domainIndex < 0 || domainIndex >= numDomains) {
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainIndex, %d, is out of range.",
                 domainIndex);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return UTL_VOID;
    }

    return pat->GetDomainName(domainIndex);
}

//------------------------------------------------------------------------------
int Pattern::GetDomainRatio(int domainIndex) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetDomainRatio(int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    const EVO_TIPattern *pat        = static_cast<const EVO_TIPattern *>(ptr);
    int                  numDomains = pat->GetNumDomains();
    if (!hasMTD(numDomains))
        return 1;

    if (domainIndex < 0 || domainIndex >= numDomains) {
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainIndex, %d, is out of range.",
                 domainIndex);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    return pat->GetDomainRatio(domainIndex);
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfDataRatios(int domainIndex) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfDataRatios(int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    EVO_TIPattern *pat        = static_cast<EVO_TIPattern *>(ptr);
    int            numDomains = pat->GetNumDomains();
    if (!hasMTD(numDomains))
        return 1;

    if (domainIndex < 0 || domainIndex >= numDomains) {
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainIndex, %d, is out of range.",
                 domainIndex);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    EVP_PatternGroup *patgrp = pat->GetPGPtr();
    return (patgrp ? patgrp->GetNumDataRatios(domainIndex) : 0);
}

//------------------------------------------------------------------------------
int Pattern::GetDataRatio(int domainIndex, int dataRatioIndex) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetDataRatio(int, int)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    EVO_TIPattern *pat        = static_cast<EVO_TIPattern *>(ptr);
    int            numDomains = pat->GetNumDomains();
    if (!hasMTD(numDomains))
        return 1;

    if (domainIndex < 0 || domainIndex >= numDomains) {
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainIndex, %d, is out of range.",
                 domainIndex);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    EVP_PatternGroup *patgrp = pat->GetPGPtr();
    if (!patgrp)
        return 0;

    int numRatios = patgrp->GetNumDataRatios(domainIndex);
    if (dataRatioIndex < 0 || dataRatioIndex >= numRatios) {
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: dataRatioIndex, %d, is out of range.",
                 dataRatioIndex);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    return patgrp->GetDataRatio(domainIndex, dataRatioIndex);
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfVectorsForDomain(const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfVectorsForDomain(const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    int                  domainIdx = getDomainIdx(*pat, domainName);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.",
                 (const char *)domainName);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    const PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    return (patlv ? patlv->GetPatternSize() : 0);
}

//------------------------------------------------------------------------------
int Pattern::GetLabelLocationForDomain(const StringS &label, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetLabelLocationForDomain(const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return -1;
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return -1;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    int        phase;
    return (patlv ? patlv->GetLabelLoc(label, phase) : -1);
}

//------------------------------------------------------------------------------
PatternVectorInfo Pattern::GetVectorInfoForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetVectorInfoForDomain(int, const StringS &)");
    const utl_ObjHdr &hd   = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr  = utl_ObjectAccessor::instance().GetSymbol(hd);
    PatternVectorInfo info = { 0 };
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return info;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return info;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return info;

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return info;
    }

    getVectorInfo(info, vector, pat, patlv);
    return info;
}

//------------------------------------------------------------------------------
StringS Pattern::GetLabelForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetLabelForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    return patlv->GetLabel(vector);
}

//------------------------------------------------------------------------------
StringS Pattern::GetAliasDataForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetAliasDataForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int           domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    std::string data;
    getAliasData(data, vector, pat, patlv);
    return data.c_str();
}

//------------------------------------------------------------------------------
StringS Pattern::GetAliasDataForDomain(int vector, const PinML &pins,
                                       const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetAliasDataForDomain(int, const PinML &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int           domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    std::string data, pinErrs;
    getAliasData(data, vector, pins, pat, patlv, &pinErrs);

    if (!pinErrs.empty()) {
        char buf[512];
        snprintf(buf, 512, "Invalid Parameter: pins (%s) not in the domain %s.",
                 pinErrs.c_str(), domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    return data.c_str();
}

//------------------------------------------------------------------------------
StringS Pattern::GetMicroInstructionForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetMicroInstructionForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    return patlv->GetMicroInst(vector);
}



//------------------------------------------------------------------------------
StringS Pattern::GetSubsetPinsNameForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetSubsetPinsNameForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT)
	return "";

    return patlv->GetHeaderName(vector);
}


StringS Pattern::GetUSeqPinsNameForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetUSeqPinsNameForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }
    if (patlv->GetPatternType().GetPatternContent() != UTL_USEQ_PAT)
	return "";

    EV_HeaderId shid = patlv->GetSignalHeaderId(vector);
    EVO_SignalHeader* sh = shid.GetHeader();
    if (sh != NULL)
	return sh->GetDisplayName();

    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetWFTRefNameForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetWFTRefNameForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return "";

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    return patlv->GetWaveformRef(vector);
}

//------------------------------------------------------------------------------
bool Pattern::SetAliasDataForDomain(int vector, const StringS &data, const StringS &domainName)
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetAliasDataForDomain(int, const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }


    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return false;


    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return (patlv->ChangeVectorData(vector, data, 0) == 0);

}

//------------------------------------------------------------------------------
bool Pattern::SetAliasDataForDomain(int vector, const PinML &pins, const StringS &data,
                                    const StringS &domainName)
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetAliasDataForDomain(int, const PinML &, const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return false;

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    std::string pinErrs;
    bool ret = setAliasData(vector, pins, data, patlv, &pinErrs);
    if (!ret && !pinErrs.empty()) {
        char buf[512];
        snprintf(buf, 512, "Invalid Parameter: pins (%s) not in the domain %s.",
                 pinErrs.c_str(), domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
    }

    return ret;
}

//------------------------------------------------------------------------------
bool Pattern::SetMicroInstructionForDomain(int vector, const StringS &instruction,
                                  const StringS &domainName)
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetMicroInstruction(int, const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return false;

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return (patlv->SetMicroInst(vector, instruction, false) == 0);
}

//------------------------------------------------------------------------------
bool Pattern::SetWFTRefNameForDomain(int vector, const StringS &wftref,
                                     const StringS &domainName)
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetWFTRefName(int, const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return false;

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return setWFTRefName(vector, wftref, patlv);
}

//------------------------------------------------------------------------------
StringS Pattern::GetAliasMapForDomain(const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetAliasMapForDomain(const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    return (patlv ? patlv->GetDefaultAliasMapName() : "");
}

//------------------------------------------------------------------------------
PinML Pattern::GetPinsForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPins(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return UTL_VOID;
    }

    const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
    const char          *domain    = domainName;
    int                  domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return UTL_VOID;
    }

    PatternLV *patlv = GetPatternLV(*pat, domainIdx);
    if (!patlv)
        return UTL_VOID;

    int numVectors = patlv->GetPatternSize();
    if (patlv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return UTL_VOID;
    }

    EV_HeaderId hid = patlv->GetHeaderId(vector);
    if (hid.Valid()) {
        EVO_SignalHeader *sh = hid.GetHeader();
        if (sh)
            return UTL_GetPinMLFromPgid((int)sh->GetSignalPins());
    }

    return UTL_VOID;

}

//------------------------------------------------------------------------------
bool Pattern::DeleteVectorForDomain(int vector, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::DeleteVectorForDomain(int, constg StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return ((patLv->DeleteVector(vector)) == 0);
}

//------------------------------------------------------------------------------
bool Pattern::InsertVectorForDomain(int vector, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::InsertVectorForDomain(int, constg StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector > numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return ((patLv->InsertVector(vector)) == 0); 
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfLabelsForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfLabelsForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return 0;

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return 0;
    }

    return patLv->GetNumLabels(vector);
}

//------------------------------------------------------------------------------
StringS Pattern::GetLabelForDomain(int vector, int index, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetLabelForDomain(int, int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return "";

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }
    if (index < 0 || index >= patLv->GetNumLabels(vector)) { 
	UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
	return "";
    }

    return patLv->GetLabel(vector, index);
}

//------------------------------------------------------------------------------
bool Pattern::SetLabelForDomain(int vector, int index, const StringS& label, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetLabelForDomain(int, int, const StringS&, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }
    int numLabels = patLv->GetNumLabels(vector);
    if (index < 0 || index > numLabels || (index == numLabels && label == "") ) { 
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
        return false;
    }


    const char* newLabel = (const char*)label;
    if (label.Length() != 0) {
        // remove the label if it exists in the pattern some where else
        int phase = 0;
        int old_vec_offset = patLv->GetLabelLoc (newLabel, phase);
        if (old_vec_offset >= 0 && old_vec_offset != vector) 
            patLv->RemoveLabel(newLabel);
        if (old_vec_offset == vector)
            // no change old label and new label are the same at the same vector
            return true;
    }

    
    bool status(true);
    if (index == numLabels) {
        status &= ((patLv->AddLabel(vector, label)) == 0);
    }
    else {
        std::vector<std::string> Labels;
        for (int ii=0; ii<numLabels; ++ii) {  // get all labels
            const char* labelName =  patLv->GetLabel(vector, ii);
            Labels.push_back(labelName);
        }
        for (int ii=0; ii<numLabels; ++ii) {  // remove all labels
            status &= ((patLv->RemoveLabel(Labels[ii].c_str())) == 0);
        }
	
        if (label.Length() != 0) 
            Labels[index] = label;
        else
            Labels.erase(Labels.begin()+index);
        
        for (int ii=0; ii< Labels.size(); ++ii) {  // add back all labels
            if (Labels[ii].empty() == false) {
                status &= ((patLv->AddLabel(vector, Labels[ii].c_str())) == 0);
            }
        }
    }
    return status;
}

//------------------------------------------------------------------------------
bool Pattern::SetSyncRefInstructionsForDomain(int vector, const StringS& sync_refs, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetSyncRefInstructionsForDomain(int, const StringS&, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    return patLv->SetSyncRefs(vector, (const char*)sync_refs);
}

//------------------------------------------------------------------------------
StringS Pattern::GetSyncRefInstructionsForDomain(int vector, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetSyncRefInstructionsForDomain(int, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return "";

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    std::string sync_refs;
    bool ret = patLv->GetSyncRefs(vector, sync_refs);
    if (ret) 
        return sync_refs.c_str();
    else 
        return ""; 

}

//------------------------------------------------------------------------------
bool Pattern::AddSyncRefNameForDomain(const StringS& sync_name, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::AddSyncRefNameForDomain(const StringS&, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }
    if (sync_name == "") {
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: sync_name is empty.");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }


    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    patLv->AddTriggerRef(sync_name);

    // run the PWTResolver to update the syncref information
    PWTResolver* resolver = PWTResolver::Instance();
    resolver->Execute();

    return true;
}

//------------------------------------------------------------------------------
bool Pattern::RemoveSyncRefNameForDomain(const StringS& sync_name, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::RemoveSyncRefNameForDomain(const StringS&, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    TriggerRefId trigid(sync_name);
    int index = patLv->GetTriggerRefIndex(trigid);
    return (patLv->DeleteTriggerRef(index) == 0);
}

//------------------------------------------------------------------------------
int Pattern::GetSyncRefIndexForDomain(const StringS& sync_name, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetSyncRefIndexForDomain(const StringS&, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return -1;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return -1;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return -1;

    TriggerRefId trigid(sync_name);
    return patLv->GetTriggerRefIndex(trigid);
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfSyncRefsForDomain(const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfSyncRefsForDomain(const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return 0;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return 0;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return 0;

    return patLv->GetNumTriggerRefs();
}

//------------------------------------------------------------------------------
StringS Pattern::GetSyncRefNameForDomain(int index, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetSyncRefNameForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return "";

    return patLv->GetTriggerRefName(index);
}

//------------------------------------------------------------------------------
bool Pattern::SetSyncRefInstructionForDomain(int vector, int index, const StringS& sync_refs, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetSyncRefInstructionForDomain(int, int, const StringS&, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return false;
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return false;
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return false;

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return false;
    }

    if (index < 0 || index >= patLv->GetNumTriggerRefs()) { 
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
        return false;
    }

    std::string ret_sync_refs;
    bool ret = patLv->GetSyncRefs(vector, ret_sync_refs);
    if (ret) {                 
        ret_sync_refs[index] = (sync_refs == "") ? ' ' : sync_refs[0];
        return patLv->SetSyncRefs(vector, ret_sync_refs.c_str());
    }
    else 
        return false; 
}

//------------------------------------------------------------------------------
StringS Pattern::GetSyncRefInstructionForDomain(int vector, int index, const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetSyncRefInstructionForDomain(int, int, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (!ptr) {
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
        return "";
    }

    EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
    const char    *domain    = domainName;
    int            domainIdx = getDomainIdx(*pat, domain);
    if (domainIdx < 0) { // not found
        char buf[256];
        snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
        return "";
    }

    PatternLV *patLv = GetPatternLV(*pat, domainIdx);
    if (!patLv)
        return "";

    int numVectors = patLv->GetPatternSize();
    if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        vector = vector % numVectors;

    if (vector < 0 || vector >= numVectors) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                        "vector is out of range.", NULL, __FILE__, __LINE__);
        return "";
    }

    if (index < 0 || index >= patLv->GetNumTriggerRefs()) { 
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
        return "";  // KK return NULL
    }

    std::string sync_refs;
    bool ret = patLv->GetSyncRefs(vector, sync_refs);
    if (ret) {                 
        return (sync_refs.substr(index, 1).c_str());
    }
    else 
        return ""; 

}

//------------------------------------------------------------------------------
bool Pattern::SetDefaultVectorForDomain(const StringS& vector_string, const StringS& domainName)
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetDefaultVectorForDomain(const StringS &, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return false;
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv) {
            patLv->SetDefaultVectorString(vector_string);
            return true;
        }
        return false;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}

//------------------------------------------------------------------------------
StringS Pattern::GetDefaultVectorForDomain(const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetDefaultVectorForDomain(const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        return (patLv ? patLv->GetDefaultVectorString() : "");
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetPinRefInstructionsForDomain(int vector, const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefInstructionsForDomain(int, const StringS &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv) {
            int pattern_size = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) 
                vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return "";
            }
            std::string pinRefs;
            if (patLv -> GetPinReferences(vector, pinRefs) == true)
                return pinRefs.c_str();
        }
        return "";
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}

//------------------------------------------------------------------------------
bool Pattern::SetPinRefInstructionsForDomain(int vector, const StringS& pin_refs, const StringS& domainName)
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::SetPinRefInstructionsForDomain(int, const StringS &, const String &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv) {
            int pattern_size = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) 
                vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return false;
            }
            return patLv->SetPinReferences(vector, (const char*)pin_refs);
        }
        return false;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}

//------------------------------------------------------------------------------
int Pattern::AddPinRefNameForDomain(const PinRefTypeS& type, const StringS& ref_name, const PinML& pins, const StringS& domainName)
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::AddPinRefNameForDomain(const PinRefTypeS &, const StringS &, const PinML &, const String &)");
    int index = -1;
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return index;
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            EV_Pgid pgid = UTL_GetPgidFromPinML(pins);
            const char *pinName = pgid.GetName();
            switch (type) {
                case PIN_REF_DSPSEND:
                    index = patLv->AddPinReference(UTL_PAT_REF_DSPSend, (const char*)ref_name, pgid, pinName);
                    break;
                case PIN_REF_REGSEND:
                    index = patLv->AddPinReference(UTL_PAT_REF_RegSend, (const char*)ref_name, pgid, pinName);
                    break;
                case PIN_REF_CAPTURE:
                    index = patLv->AddPinReference(UTL_PAT_REF_Capture, (const char*)ref_name, pgid, pinName);
                    break;
                case PIN_REF_ALIGN:
                    index = patLv->AddPinReference(UTL_PAT_REF_Align, (const char*)ref_name, pgid, pinName);
                default: break;
            }
        }   
        return index;
    }

    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return index;
}

//------------------------------------------------------------------------------
bool Pattern::RemovePinRefNameForDomain(const StringS& ref_name, const StringS& domainName)
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::RemovePinRefNameForDomain(const StringS &, const String &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            for (int index = 0; index < numPinRefs; index++) {
                const char *pinRefName = patLv->GetPinReferenceName(index);
                if (strcmp(pinRefName, ref_name) == 0)
                    if (patLv->DeletePinReference(index) != -1) 
                        return true;
            }
        }
        return false;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}

//------------------------------------------------------------------------------
int Pattern::GetPinRefIndexForDomain(const StringS& ref_name, const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefIndexForDomain(const StringS &, const String &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return -1;
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            for (int index = 0; index < numPinRefs; index++) {
                const char *pinRefName = patLv->GetPinReferenceName(index);
                if (strcmp(pinRefName, ref_name) == 0)
                    return index;
            }
        }
        return -1;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return -1;
}

//------------------------------------------------------------------------------
int Pattern::GetNumberOfPinRefsForDomain(const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetNumberOfPinRefsForDomain(const String &)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return -1;
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        int numPinRefs = (patLv ? patLv->GetNumPinReferences() : -1);
        return numPinRefs;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return -1;
}

//------------------------------------------------------------------------------
PinRefTypeS Pattern::GetPinRefTypeForDomain(int index, const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefTypeForDomain(int, const String &)");
    PinRefTypeS ret = PIN_REF_INVALID;
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return ret;
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            if (index >= 0 && index < numPinRefs) {
                UTL_ReferenceType pinRefType = patLv->GetPinReferenceType(index);
                switch (pinRefType) {
                    case UTL_PAT_REF_DSPSend:
                        ret = PIN_REF_DSPSEND;
                        break;
                    case UTL_PAT_REF_RegSend:
                        ret = PIN_REF_REGSEND;
                        break;
                    case UTL_PAT_REF_Capture:
                        ret = PIN_REF_CAPTURE;
                        break;
                    case UTL_PAT_REF_Align:
                        ret = PIN_REF_ALIGN;
                    default: break;
                }
             } else 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
        }
        return ret;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return ret;
}

//------------------------------------------------------------------------------
StringS Pattern::GetPinRefNameForDomain(int index, const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefNameForDomain(int, const String &)");
    PinRefTypeS ret = PIN_REF_INVALID;
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            if (index >= 0 && index < numPinRefs) {
                const char *pinRefName = patLv->GetPinReferenceName(index);
                return pinRefName;
            } else {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
                return "";
            }
        }
        return "";
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}

//------------------------------------------------------------------------------
PinML Pattern::GetPinRefPinsForDomain(int index, const StringS& domainName) const
{
    UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefPinsForDomain(int, const String &)");
    PinRefTypeS ret = PIN_REF_INVALID;
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        const EVO_TIPattern *pat       = static_cast<const EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            int numPinRefs = patLv->GetNumPinReferences();
            if (index >= 0 && index < numPinRefs) {
                const char *pinRefPins = patLv->GetPinReferencePins(index);
                return PinML(pinRefPins);
            } else {
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Index parameter is not within range.", NULL, __FILE__, __LINE__ );
                return UTL_VOID;
            }
        }
        return UTL_VOID;
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return UTL_VOID;
}


//------------------------------------------------------------------------------
bool Pattern::SetPinRefInstructionForDomain(int vector, int index, const StringS& instruction, const StringS& domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetPinRefInstructionForDomain(int, int, const StringS&, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv != NULL) {
            int numVectors = patLv->GetPatternSize();
            if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT)
                vector = vector % numVectors;

            if (vector < 0 || vector >= numVectors) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "vector is out of range.", NULL, __FILE__, __LINE__);
                return false;
            }
            if (index < 0 || index > patLv->GetNumPinReferences()) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "index is out of range.", NULL, __FILE__, __LINE__);
                return false;
            }

            return patLv->SetPinReferenceInst (vector, index, (const char*)instruction);
        }   
        return false;
    }

    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}


//------------------------------------------------------------------------------
StringS Pattern::GetPinRefInstructionForDomain(int vector, int index, const StringS& domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetPinRefInstructionForDomain(int, int, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        const char          *domain    = domainName;
        int                  domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
     	if (patLv != NULL) {
	        int pattern_size = patLv->GetPatternSize();
	        if (patLv->GetPatternType().GetPatternContent() == UTL_KAP_PAT) 
                vector = vector % pattern_size;
            if (vector < 0 || vector >= pattern_size) { 
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Vector parameter is not within range.", NULL, __FILE__, __LINE__ );
                return "";
            }
            if (index < 0 || index > patLv->GetNumPinReferences()) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Parameter: "
                                "index is out of range.", NULL, __FILE__, __LINE__);
                return "";
            }

            return patLv -> GetPinReferenceInst(vector, index);
        }
        return "";
	}
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}

//------------------------------------------------------------------------------
StringS Pattern::GetDefBackgroundAliasDataForDomain(const StringS &domainName) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace("Pattern::GetDefBackgroundAliasDataForDomain(const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        const char    *domain    = domainName;
        int            domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return "";
        }

        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        if (patLv) {
            std::string alias;
            bool ret = patLv->GetDefaultBackgroundVectorAliases(alias);
            if (ret == true) 
                return alias.c_str();
        }
        return "";
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return "";
}

//------------------------------------------------------------------------------
bool Pattern::SetDefBackgroundAliasDataForDomain(const StringS& vector_string, const StringS &domainName)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace("Pattern::SetDefBackgroundAliasDataForDomain(const StringS&, const StringS&)");
    const utl_ObjHdr &hd  = utl_ObjHdr::GetHdr(HD);
    BaseSymbol       *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        EVO_TIPattern *pat       = static_cast<EVO_TIPattern *>(ptr);
        const char    *domain    = domainName;
        int            domainIdx = getDomainIdx(*pat, domain);
        if (domainIdx < 0) { // not found
            char buf[256];
            snprintf(buf, 256, "Invalid Parameter: domainName, %s, is not defined.", domain);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return false;
        }
        PatternLV *patLv = GetPatternLV(*pat, domainIdx);
        return (patLv ? patLv->SetDefaultBackgroundVectorAliases((const char*)vector_string) : false);
    }
    UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
    return false;
}
 
//==============================================================================
} // Namespace UTL


