//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Levels.hxx
// Created: Nov 09, 1994
// Description:
//
// History:
//    12-29-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-16-95  vas  Added code for GetReturnVal()
//     1-20-95  vas  Revised get_levels() return value check
//     5-18-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    11-11-95  vas  Corrected coding error in GetLevels() for D100 with TPA0 only
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-08-97  RST  Added AutoProfiler.
//    09-04-03  gm   Added validate_levels function prototypes

#ifndef EVE_LEVELS_HXX
#define EVE_LEVELS_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <etic/EVe_Validate.hxx>
#include <Pgid.hxx>

#include <Profiler/Region_Timer.hxx>
#include "evxa/EVX_Types.hxx"

class EVe_Levels
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation of the
			// levels is a get or set operation.
    {
	GET,
	SET
    };

    EVe_Levels(Action_E action,
	       const EV_Pgid& pin_grp,
	       float vil,
	       float vih,
	       float vol,
	       float voh,
	       float voc,
	       float iol,
	       float iolrange,
	       float ioh,
	       float iohrange,
	       float vref,
	       float tcl,
	       float tch,
	       const ev_MinorId& minor_id,
	       const char *file, unsigned32 line);

    void GetLevels(float& vil,
		   float& vih,
		   float& vol,
		   float& voh,
		   float& iol,
		   float& iolrange,
		   float& ioh,
		   float& iohrange,
		   float& vref,
		   float& tcl,
		   float& tch) const;
			// inline below

    EVe_Levels(Action_E action,
               const EV_Pgid& pin_grp,
               float vil,
               float vih,
               float vol,
               float voh,
               float voc,
               float iol,
               float iolrange,
               float ioh,
               float iohrange,
               float vref,
               float tcl,
               float tch,
               float vterm,
               const ev_MinorId& minor_id,
               const char *file, unsigned32 line);
    void SetReturnVal(boolean return_val);
    boolean GetReturnVal() const;
    void SetDiagFlag();
    boolean IsDiagFlagSet();
    void SetDiffCompFlag();
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual boolean ParamCheck() const;
    void DebugDump(FILE*fout=stderr,unsigned int indent=0,
		   const char*section = NULL) const;
    void LocalDebugDump(FILE*fout=stderr,unsigned int indent=0,
			const char*section = NULL) const;
  private:
    Action_E Action;
    float Vil; // arguments of EVe_Levels
    float Vih;
    float Vol;
    float Voh;
    float Voc;
    float Iol;
    float IolRange;
    float Ioh;
    float IohRange;
    float Vref;
    float Tcl;
    float Tch;
    float Vterm;
    EV_Pgid PinDef;
    tr_error_codes_t return_val;	// Actually is only meaningful in GET_LEVELS
    ev_tpa_num TpaIds;        // all TPAs for pgid
    boolean IsDiag;
    boolean DiffCmpByPinMode;

#if TPA
    tr_error_codes_t GetLevels();
    void SetLevels();	// Called by Execute() (declared in ETIC_DECLARATIONS)
#endif

    ETIC_DECLARATIONS(EVe_Levels);
};

#if !TPA

boolean
get_levels(int32 pin_def, 
	   float& vil,
	   float& vih,
	   float& vol,
	   float& voh,
	   float& iol,
	   float& iolrange,
	   float& ioh,
	   float& iohrange,
	   float& vref,
	   float& tcl,
	   float& tch,
	   const ev_MinorId& minor_id = ev_MinorId::NIL,
	   const char *source_file = NULL,
	   unsigned32 line_num = 0);
//moved to EVe_Levels.cxx


void levels(int32 pin_def,
       float vil,
       float vih,
       float vol,
       float voh,
       float iol,
       float iolrange,
       float ioh,
       float iohrange,
       float vref,
       float tcl,
       float tch,
       const ev_MinorId& minor_id = ev_MinorId::NIL,
       const char *source_file = NULL,
       unsigned32 line_num = 0);



void diag_levels(int32 pin_def,
       float vil, float vih,
       float vol, float voh,
       float voc, float iol,
       float iolrange, float ioh,
       float iohrange, float vref,
       float tcl, float tch, float vterm,
       const ev_MinorId& minor_id = ev_MinorId::NIL,
       const char *source_file = NULL,
       unsigned32 line_num = 0);



void 
levels(int pin_def, float vil, float vih, float vol, float voh, float ioh, float ioh_range, float iol, 
	float iol_range, float vref, float tcl, float tch, const char * /* source_file */, 
	unsigned32 /* line_num */, boolean /* param_check */);




#endif

#endif
