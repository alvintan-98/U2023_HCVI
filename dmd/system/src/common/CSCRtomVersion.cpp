//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  10/21/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCRtomVersion.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       10/28/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    RTOM file version class.
//
//--------------------------------------------------------------

#include "CSCRtomVersion.h"
#include "CSCRtomResources.h"
#include "CSCGenericException.h"
#include "serialization.h"
using namespace std;

CSCRtomVersion  CSCRtomVersion::m_Instance;

CSCRtomVersion::CSCRtomVersion()
{
    m_fileVer = CSC::DMD::RTOMFORMAT_VER;
}

CSCRtomVersion::~CSCRtomVersion()
{
    clear();
}

void CSCRtomVersion::clear()
{
    m_fileVer = CSC::DMD::RTOMFORMAT_VER;
}

void CSCRtomVersion::serialize(std::iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_fileVer);
    }
    else
    {
        clear();
        readStream(stream, m_fileVer);
    }
}

