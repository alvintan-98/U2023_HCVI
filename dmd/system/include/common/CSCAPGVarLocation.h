#ifndef CSCAPGVARLOCATION_H_HEADER_INCLUDED
#define CSCAPGVARLOCATION_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGVarLocation.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.1
//
//  Date:        04/08/2006
//
//  Author:      Tigran Babayan
//
//  Description: APGVarLocation class
//
//--------------------------------------------------------------

#include "XMLSerializer.h"
#include "fbigstream.h"

enum APGLocation
{
  AL_DGSET_DWRD = 0,
  AL_DGSET_OUT,
  AL_COUNTERGROUP,
  AL_LOOPCOUNTER
        
};


class APGVarLocation
{
public:
    virtual ~APGVarLocation() {}

    APGLocation getAPGLocation(){return m_loc;}
    void setAPGLocation(APGLocation loc) {m_loc = loc;}
    virtual void serialize(fbigstream& stream, bool bSave, void* pParam);
    virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);
    virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam);
    unsigned int getParams(){return m_params;}
    void setParams(unsigned int params) { m_params = params;}

private:
    APGLocation m_loc;
    //params: for location CounterGroup it will store the counter group  name and segment (x, y, z)
    //-------------------------------------------------------------- 
    //
    //    8   7   6   5   4   3   2   1   0
    //   --- --- --- --- --- --- --- --- ---
    //    a   b   c   d   e   f   x   y   z
    //
    //--------------------------------------------------------------

    //for URAM - uram record number,
    unsigned int m_params;
};

#define IDR_DMD_APG_VARS 3333  //don't know which values is safe, because there is no  commond place to define them.

#define IRD_DMD_APGVAR_LEN_MAX 32

#endif // CSCAPGVARLOCATION_H_HEADER_INCLUDED
