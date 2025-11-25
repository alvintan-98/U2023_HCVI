//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS R ESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Levels.cxx
// Created: Nov 09, 1994
// Description:
//
// History:
//    12-29-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-20-95  vas  Corrected coding error for get_levels(,,Iol,,)
//     2-18-95  vas  Modified evWrite calls for float->reg conversion
//     2-28-95  vas  Modified evRead calls for reg->float conversion
//     5-18-95  JFA  Added support for Callbacks.  Minor trace changes.
//     6-12-95  JFA  Fixed call back error in Ioh_range.
//     6-29-95  JWY  Add ParamCheck 
//     9-24-95  JFA  Fixed bug with the get_levels TPA code. 
//    10-23-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//    04-29-02  jw   Fixed bug with Hardware Tool current source range display error. (SPR LTXun21180)
//    05-02-02  jw   Stabilize data write for Level Object. (SPR LTXun21294).
//    05-07-03  ss   Update for PEIC4 leves.(ID# 74760)
//    07-28-03  ss   Updated evWrite/evRead to evWriteDigital/evReadDigital to handle SSync Clk Pins.(SRP ID# 76631)
//    09-04-03  gm   Added validate_levels function
//    08-12-04  gm   Added validate_get_levels functions
//    04-13-07  glm  Add ProfilerTimer calls

#include <etic/EVe_Levels.hxx>

#include <math.h>
#include <etic/EVe_TestPinType.hxx>
  
#if !defined(EVX_TYPES_HXX)
#endif

#define EVt_DUT_PINS  (const ev_RTLS_pin_type_flags)(PT_NORM | PT_HIGHVOLTAGE | PT_DCREF |  PT_MUX | PT_ANALOG)
/* ***************************************************************************** */

  ETIC_DEFINITIONS(EVe_Levels);

#if !defined(TPA)
float check_VREF_constraint(float value, const EV_Pgid& unit);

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
       const ev_MinorId& minor_id,
       const char *source_file,
       unsigned32 line_num)
{
    ProfilerTimer pt( "levels driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    if (ioh != TR_NO_FLOAT) {
    if (ioh > 0.0)
        ioh *= -1;
    if (iohrange > ioh)
        iohrange = ioh;
    }

    if (iol != TR_NO_FLOAT) {
    if (iol < 0.0)
        iol *= -1;
    if (iolrange < iol)
        iolrange = iol;
    }

    EVe_Levels* levels_rtls =
    new EVe_Levels(EVe_Levels::SET,pin_def,
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VIL,vil,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VIH,vih,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VOL,vol,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VOH,voh,pin_def),
                   TR_NO_FLOAT,
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_IOL,iol,pin_def),
                   iolrange,
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_IOH,ioh,pin_def),
                   iohrange,
                   check_VREF_constraint(vref,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_TCLO,tcl,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_TCHI,tch,pin_def),
 
                   minor_id,
                   source_file,
                   line_num);
    
    levels_rtls->SetDiffCompFlag();
    
    if(levels_rtls->ParamCheck()==FALSE){
        levels_rtls->SetStatusBits(EVe_BaseEtic::ParamError);
        levels_rtls->SetParamCheckFail(TRUE);
        return;
    }
    levels_rtls->DoRPC(FALSE);
}




void diag_levels(int32 pin_def,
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
       const char *source_file,
       unsigned32 line_num)
{
    ProfilerTimer pt( "levels driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    if (ioh != TR_NO_FLOAT) {
        if (ioh > 0.0)
            ioh *= -1;
        if (iohrange > ioh)
            iohrange = ioh;
    }

    if (iol != TR_NO_FLOAT) {
        if (iol < 0.0)
            iol *= -1;
        if (iolrange < iol)
            iolrange = iol;
    }
 
 
    EVe_Levels* levels_rtls =
    new EVe_Levels(EVe_Levels::SET,pin_def,
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VIL,vil,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VIH,vih,pin_def),
                   (voc == TR_NO_FLOAT) ? EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VOL,vol,pin_def) : vol,
                   (voc == TR_NO_FLOAT) ? EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VOH,voh,pin_def) : voh,
                   voc,
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_IOL,iol,pin_def),
                   iolrange,
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_IOH,ioh,pin_def),
                   iohrange,
                   check_VREF_constraint(vref,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_TCLO,tcl,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_TCHI,tch,pin_def),
                   EVe_BaseEtic::CheckForConstraint((reg_names)EVp_VTERM,vterm,pin_def), 
                   minor_id,
                   source_file,
                   line_num);
 
    levels_rtls->SetDiagFlag();

    levels_rtls->SetDiffCompFlag();

    if(levels_rtls->ParamCheck()==FALSE){
        levels_rtls->SetStatusBits(EVe_BaseEtic::ParamError);
        levels_rtls->SetParamCheckFail(TRUE);
        return;
    }
    levels_rtls->DoRPC(FALSE);
}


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
       const ev_MinorId& minor_id,
       const char *source_file,
       unsigned32 line_num)
{
  ProfilerTimer pt( "get_levels driver", __FILE__, __LINE__, 0 );
  minor_id.Set();
  EVe_VerifyPinGroup(pin_def);
  float temp_voc = TR_NO_FLOAT;
  ev_RTLS_pin_type_flags  pin_type = (ev_RTLS_pin_type_flags)0;
  ev_RTLS_pin_type_flags expected_type=EVt_DUT_PINS;
  EV_Pgid pingroup=(EV_Pgid)pin_def;
  (void)test_pin_type(pin_def, PT_NORM, pin_type, EV_DONT_CARE, "Get_pin_types", __FILE__,__LINE__);
  if (((pin_type & (PT_TFIELD | PT_MUX)) & (~expected_type)) != 0 
      || (pin_type & expected_type) == 0) 
    {
      char *Buf=new char[512];
      sprintf (Buf, "PinGroup %s Contains one or more PowerPin, Levels Option is not Supported For PowerPins Please Try Option DPS",EV_NS(pingroup.GetName()));
      tr_error_handler (ERR_CONTINUE, DEVICE_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, Buf);
      delete[] Buf;
      return(FALSE);
    }
  EVe_Levels* levels_rtls = 
    new EVe_Levels(EVe_Levels::GET, pin_def,
		   vil,vih,vol,voh,temp_voc,iol,iolrange,ioh,iohrange,vref,tcl,tch,
		   minor_id,
		   source_file,
		   line_num);
  
  if(levels_rtls->ParamCheck()==FALSE){
    levels_rtls->SetStatusBits(EVe_BaseEtic::ParamError);
    levels_rtls->SetParamCheckFail(TRUE);
    return(FALSE);
  }
  levels_rtls->DoRPC(TRUE); // synchronous callback
  levels_rtls->GetLevels(vil,vih,vol,voh,iol,iolrange,
			 ioh,iohrange,vref,tcl,tch);
  return levels_rtls->GetReturnVal();
}




void EVe_Levels::
GetLevels(float& vil,
      float& vih,
      float& vol,
      float& voh,
      float& iol,
      float& iolrange,
      float& ioh,
      float& iohrange,
      float& vref,
      float& tcl,
      float& tch) const
{
   Region_Timer rt( "GetLevels", __FILE__, __LINE__, 0 );
    boolean first_tpa = TRUE; 

    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
    if (tpa_bit & TpaIds) {
        if (first_tpa) {
        first_tpa = FALSE;
        vil = EticPtr[tpa_index]->Vil;  // arguments of EVe_Levels
        vih = EticPtr[tpa_index]->Vih;
        vol = EticPtr[tpa_index]->Vol;
        voh = EticPtr[tpa_index]->Voh;
        iol = EticPtr[tpa_index]->Iol;
        iolrange = EticPtr[tpa_index]->IolRange;
        ioh = EticPtr[tpa_index]->Ioh;
        iohrange = EticPtr[tpa_index]->IohRange;
        vref = EticPtr[tpa_index]->Vref;
        tcl = EticPtr[tpa_index]->Tcl;
        tch = EticPtr[tpa_index]->Tch;
        }
        else
        {
        if (EticPtr[tpa_index] != NULL) {
            if (vil != EticPtr[tpa_index]->Vil) vil = TR_MULTI_FLOAT;
            if (vih != EticPtr[tpa_index]->Vih) vih = TR_MULTI_FLOAT;
            if (vol != EticPtr[tpa_index]->Vol) vol = TR_MULTI_FLOAT;
            if (voh != EticPtr[tpa_index]->Voh) voh = TR_MULTI_FLOAT;
            if (iol != EticPtr[tpa_index]->Iol) iol = TR_MULTI_FLOAT;
            if (iolrange != EticPtr[tpa_index]->IolRange) iolrange = TR_MULTI_FLOAT;
            if (ioh != EticPtr[tpa_index]->Ioh) ioh = TR_MULTI_FLOAT;
            if (iohrange != EticPtr[tpa_index]->IohRange) iohrange = TR_MULTI_FLOAT;
            if (vref != EticPtr[tpa_index]->Vref) vref = TR_MULTI_FLOAT;
            if (tcl != EticPtr[tpa_index]->Tcl) tcl = TR_MULTI_FLOAT;
            if (tch != EticPtr[tpa_index]->Tch) tch = TR_MULTI_FLOAT;
        }
        }
    }
}

#endif
/* ***************************************************************************** */

#if !TPA
EVe_Levels::
EVe_Levels(Action_E action,
       const EV_Pgid& pin_grp,
       float vil,
       float vih,
       float vol,
       float voh,
       float voc,
       float iol,
       float iol_range,
       float ioh,
       float ioh_range,
       float vref,
       float tcl,
       float tch,
       const ev_MinorId& minor_id,
       const char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    Vil(vil),
    Vih(vih),
    Vol(vol),
    Voh(voh),
    Voc(voc),
    Iol(iol),
    IolRange(iol_range),
    Ioh(ioh),
    IohRange(ioh_range),
    Vref(vref),
    Tcl(tcl),
    Tch(tch),
    Vterm(TR_NO_FLOAT),
    PinDef(pin_grp),
    IsDiag(FALSE),
    DiffCmpByPinMode(FALSE)
{
    SET_TPA_IDS(pin_grp);      
    COPY_ETIC_DATA(EVe_Levels);
}

EVe_Levels::
EVe_Levels(Action_E action,
           const EV_Pgid& pin_grp,
           float vil,
           float vih,
           float vol,
           float voh,
           float voc,
           float iol,
           float iol_range,
           float ioh,
           float ioh_range,
           float vref,
           float tcl,
           float tch,
           float vterm,
           const ev_MinorId& minor_id,
           const char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    Vil(vil),
    Vih(vih),
    Vol(vol),
    Voh(voh),
    Voc(voc),
    Iol(iol),
    IolRange(iol_range),
    Ioh(ioh),
    IohRange(ioh_range),
    Vref(vref),
    Tcl(tcl),
    Tch(tch),
    Vterm(vterm),
    PinDef(pin_grp),
    IsDiag(FALSE),
    DiffCmpByPinMode(FALSE)
{
    SET_TPA_IDS(pin_grp);
    COPY_ETIC_DATA(EVe_Levels);
}
#endif

void EVe_Levels::
DebugDump(FILE*fout,unsigned int indent, const char*section) const
{
    LocalDebugDump(fout, indent, section);
}

void EVe_Levels::
LocalDebugDump(FILE*fout,unsigned int indent, const char*section) const
{
    fprintf(fout,
        "%sEVe_Levels::DebugDump() this=%0*tx \n",
        EV_NS(ev_Indent(indent)), int(sizeof(this)<<1), (uintptr_t)this); // 32_to_64_porting
    EVe_BaseEtic::LocalDebugDump(fout, indent+1, section);
}

#if !defined(TPA)
void EVe_Levels::
FormatBreakBefore(char *buf, int buflen) const
{
char line[1024];
char substring[1024];

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Action == GET) strcat(line,"get_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"levels(%s, ",EV_NS(pin_names));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Vil == TR_NO_FLOAT)
        sprintf(substring,"Vil = , ");
    else
        sprintf(substring,"Vil = %sV, ", EV_NS(fabs(Vil) > 1e-4 ? EV_NS(feng(Vil)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Vih == TR_NO_FLOAT)
        sprintf(substring,"Vih = , ");
    else
        sprintf(substring,"Vih = %sV, ", EV_NS(fabs(Vih) > 1e-4 ? EV_NS(feng(Vih)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Vol == TR_NO_FLOAT)
        sprintf(substring,"Vol = , ");
    else
        sprintf(substring,"Vol = %sV, ", EV_NS(fabs(Vol) > 1e-4 ? EV_NS(feng(Vol)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Voh == TR_NO_FLOAT)
        sprintf(substring,"Voh = , ");
    else
        sprintf(substring,"Voh = %sV, ", EV_NS(fabs(Voh) > 1e-4 ? EV_NS(feng(Voh)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Action != GET) {
        if (Voc != TR_NO_FLOAT)
             sprintf(substring,"Voc = %sV, ", EV_NS(fabs(Voc) > 1e-4 ? EV_NS(feng(Voc)) : "0"));
        else sprintf(substring,"Voc = , ");
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (Iol == TR_NO_FLOAT)
        sprintf(substring,"Iol = , ");
    else
        sprintf(substring,"Iol = %sA, ", EV_NS(fabs(Iol) > 1e-7 ? EV_NS(feng(Iol)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (IolRange == TR_NO_FLOAT)
        sprintf(substring,"Iol Range = , ");
    else
        sprintf(substring,"Iol Range = %sA, ", EV_NS(fabs(IolRange) > 1e-7 ? EV_NS(feng(IolRange)) : "0"));
    sprintf(substring,"Iol Range = %gA, ",IolRange);
    /**********/
    if (Ioh == TR_NO_FLOAT)
        sprintf(substring,"Ioh = , ");
    else
        sprintf(substring,"Ioh = %sA, ", EV_NS(fabs(Ioh) > 1e-7 ? EV_NS(feng(Ioh)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (IohRange == TR_NO_FLOAT)
        sprintf(substring,"Ioh Range = , ");
    else
        sprintf(substring,"Ioh Range = %sA, ", EV_NS(fabs(IohRange) > 1e-7 ? EV_NS(feng(IohRange)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Vref == TR_NO_FLOAT)
        sprintf(substring,"Vref = , ");
    else
        sprintf(substring,"Vref = %sV, ", EV_NS(fabs(Vref) > 1e-4 ? EV_NS(feng(Vref)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Tcl == TR_NO_FLOAT)
        sprintf(substring,"Tcl = , ");
    else
        sprintf(substring,"Tcl = %sV, ", EV_NS(fabs(Tcl) > 1e-4 ? EV_NS(feng(Tcl)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Tch == TR_NO_FLOAT)
        sprintf(substring,"Tch = , ");
    else
        sprintf(substring,"Tch = %sV, ", EV_NS(fabs(Tch) > 1e-4 ? EV_NS(feng(Tch)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Vterm == TR_NO_FLOAT)
        sprintf(substring,"Vterm = , ");
    else
        sprintf(substring,"Vterm = %sV, ", EV_NS(fabs(Vterm) > 1e-4 ? EV_NS(feng(Vterm)) : "0"));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Action == GET) {
        sprintf(substring,"Result = %s, ", EV_NS(return_val ? "FALSE" : "TRUE"));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}




void 
levels(int pin_def, float vil, float vih, float vol, float voh, float ioh, float ioh_range, float iol, 
    float iol_range, float vref, float tcl, float tch, const char * /* source_file */, 
    unsigned32 /* line_num */, boolean /* param_check */)
{
    levels((int32) pin_def, vil, vih, vol, voh, iol, iol_range, ioh, ioh_range, vref, tcl, tch);
}




boolean EVe_Levels::
GetReturnVal() const
{
    tr_error_codes_t result = EVe_NO_ERROR;
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
    if ((tpa_bit & TpaIds) && (EticPtr[tpa_index]->return_val != EVe_NO_ERROR))
        result = EticPtr[tpa_index]->return_val;
    return (result ? FALSE : TRUE);
}
  
#endif

void EVe_Levels::
SetDiagFlag() 
{
    IsDiag = TRUE;
}

boolean EVe_Levels::
IsDiagFlagSet() 
{ 
    return IsDiag;
}

void EVe_Levels::
SetDiffCompFlag() 
{
    DiffCmpByPinMode = TRUE;
}

