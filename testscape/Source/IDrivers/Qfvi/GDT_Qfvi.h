////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//    This is the base class for a gdt instrument.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: 
//
////////////////////////////////////////////////////////////////////////////////
#if !defined(GDT_QFVI_H)
#define GDT_QFVI_H

#include "QfviPropertySet.h"
#include "GDTXInstrument.h"

#define MAX_QFVI_CHANNELS 256

struct QfviDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    QfviPropertySet xSet;
};

class XQfviInstrument : public XInstrument
{
public :
    XQfviInstrument    ();
    ~XQfviInstrument   ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    QfviDiagramReference*  m_diagrams[MAX_QFVI_CHANNELS];
};

#endif
