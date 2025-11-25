#ifndef CSCRM_SIGCHANNELPAIR_H_HEADER_INCLUDED
#define CSCRM_SIGCHANNELPAIR_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCRM_SigChannelPair.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    A class representing Signal/Channel pair. 
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include "CException.h"                      //    CSCException class


//##ModelId=3F12E11801B1
//##Documentation
//## Signal/Channel pair.
class CSCRM_SigChannelPair
{
  public:
      virtual ~CSCRM_SigChannelPair() {}

   //##ModelId=3F12E1200265
    //##Documentation
    //## Returns Signal by Channel.
    virtual csc::SignalID getSignalID() = 0;

   //##ModelId=3F12E120026F
    //##Documentation
    //## Returns Channel by Signal.
    virtual csc::Channel getChannel() = 0;

   //##ModelId=3F12E1200271
    //##Documentation
    //## Serializes the object into a stream.
    //virtual void serialize(std::iostream& stream, bool bSave, void* pParam) = 0;
};

#endif    /*    CSCRM_SIGCHANNELPAIR_H_HEADER_INCLUDED    */

