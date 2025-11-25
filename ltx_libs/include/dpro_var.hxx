//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// dpro_var.hxx  --  
//
// This header file describes the structure of a DPRO variable. I signled it out
// here because I need to use it in statpage_type.h and editor/DproVarForm.hxx,
// it's improper to put it into either one if these files. If more stuff are
// needed, we can add it here.
//////////////////////////////////////////////////////////////////////
#ifndef DPRO_VAR_HXX
#define DPRO_VAR_HXX

//these two constants are copied from tm_tbox/dsp_supp.dir/dsp_supp_compiler.h,
//I can't include that file here because it defines something(ArgList) in
//conflict with that of X11/Intrinsic.h
//if these are changed in that file, we have to change it accordingly
#define O_VAR        4
#define O_CAPTURE    15

//this struct is from DPRO_Interface.hxx, I don't want to include it here, so
//duplicate it here, if anything is changed there, this should be changed too
typedef struct
{
    long  varType; //O_Var or O_Capture
    long  varKind; //integer, float, etc
    long  varSize; //if scalar, size = 0; otherwise array
    char  *varName; //variable name
} DproVars;

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

