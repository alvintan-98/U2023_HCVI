#ifndef CSCRTOMVERSION_H_HEADER_INCLUDED
#define CSCRTOMVERSION_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRtomVersion.h $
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

#include <iostream>

//##Documentation
//## This class contains RTOM file version.
class CSCRtomVersion
{
public:
    //##Documentation
    //## Instantiates the interface.
    //static CSCRtomVersion* getInterface();

    //##Documentation
    //## Sets RTOM file version.
    void setFileVersion(double fileVer) { m_fileVer = fileVer; }

    //##Documentation
    //## Returns RTOM file version.
    double getFileVersion() { return m_fileVer; }

    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

protected:
    //##Documentation
    //## Constructor.
    CSCRtomVersion();

    //##Documentation
    //## Destructor.
    virtual ~CSCRtomVersion();

    //##Documentation
    //## Clears the content of the object.
    void clear();

    //##Documentation
    //## RTOM file version.
    double m_fileVer;

    //##Documentation
    //## The only instance of the interface.
    static CSCRtomVersion  m_Instance;
};

#endif /* CSCRTOMVERSION_H_HEADER_INCLUDED */

