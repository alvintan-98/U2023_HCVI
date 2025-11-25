////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation   2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Peter Reiter (preiter)
// Module:      DAMessageclasses.h
// Created:     Thu Jan 6, 2011
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              1/6/10         Initial implementation, preiter_UOX_132945
//______________________________________________________________________________
//
// These classes are the data messages being passed between TestTool and utlrt
// for the data analysis tool functionality.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/data_analysis/DAMessageclasses.h
//
////////////////////////////////////////////////////////////////////////////////

#ifndef DAMESSAGECLASSES_H
#define DAMESSAGECLASSES_H

#include <UnisonGlobals.h>
#include <UnisonVars.h>
#include <iostream>
#include <vector>
#include <bitset>
#include <stdexcept>
#include <DASyntaxMode.h>
#include <utl_DataPlot.h>
#include "include/user/UnisonVars.h"
#include <boost/serialization/split_member.hpp>

//
// the data can be requested in various flavors. There is the FullData, and there
// are various forms of data thinning used to generate thumbnails for the display
enum DataType
{
    FullData = 0,         // the complete requested data
    TabularThumbData = 1, // data thinned for a thumbnail for a tabular datagroup
    PlotThumbData = 2,    // data thinned for a thumbnail for a plot display
    MaxDataTypes
};

// bitmask version of the previous enum
enum DataTypeMask
{
    NoDataMask = 0,
    FullMask = 0x1 << FullData,
    TabularThumbMask = 0x1 << TabularThumbData,
    PlotThumbMask = 0x1 << PlotThumbData,
    AllDataTypeMask = (0x1 << MaxDataTypes) - 1
};

enum DARequestType
{
    DASVGetRequestType,
    DASVSetRequestType,
    DASyntaxModeListRequestType,
    DASyntaxModeOperationRequestType,
    DARequestTypeMax
};

//
// status for request message. Negative statuses indicate no data. Positive
// statuses have data.
enum DAMsgStatus
{
    DAMsgUnsupportedType = -5,
    DAMsgCacheInvalid = -4,
    DAMsgOutOfContext = -3,
    DAMsgDataUnchanged = -2,
    DAMsgFailedStatus = -1,
    DAMsgUnknown = 0,
    DAMsgNewDataAvailable = 1,
    DAMsgDataFromCache = 2,
    DAMsgSuccess = 3,
    DAMsgStatusMax
};

enum DASyntaxModeOperation
{
    DASyntaxModeNoOperation = -1,
    DASyntaxModeDeletePlot = 0,
    DASyntaxModeDeleteWorkspace
};

class DARequestMessageHdr
{
public:
    int RequestHandle;        // handle for processing the response
    int port;                 // port to send the response to
    DARequestType type;       // type of request
    DARequestMessageHdr()
    {
    };
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & RequestHandle;
        ar & port;
        ar & type;
    }
};

class DAResponseMessageHdr
{
public:
    int RequestHandle;
    DARequestType requestType;

    DAResponseMessageHdr() : RequestHandle(-1), requestType((DARequestType)-1)
    {
    };
    DAResponseMessageHdr(int handle, DARequestType type = (DARequestType)-1) : RequestHandle(handle), requestType(type)
    {
    };
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & RequestHandle;
        ar & requestType;
    }
};


class DASVGetRequestMsg
{
public:
    // Pair: DataPlot handle, index into DataPlot
    std::pair<int,int> hd;
    DataTypeMask mask;
    int CacheHandle;          // handle into the sent value cache, -1 for new values
    bool getFromCache;
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & hd;
        ar & mask;
        ar & CacheHandle;
        ar & getFromCache;
    }
};

class DASVGetResponseMsg
{
public:
    DataTypeMask mask;          // flags representing the data present
    UTL::BasicVar var[3];       // the variable we are sending
    int CacheHandle;            // handle into the cache of sent values
    int msg_status;             // status of the response
    void *ptr;                 // destination pointer for the set
    std::string ctype;         // type of the variable to be set
    std::string size;          // size of the variable to be set
    DASVGetResponseMsg() : mask(NoDataMask), msg_status(0), CacheHandle(-1), ptr(0)
    {
    };
    BOOST_SERIALIZATION_SPLIT_MEMBER()
    template<class Archive>
        void save(Archive & ar, const unsigned int version) const
    {
         ar & mask;
         ar & var[0];
         ar & var[1];
         ar & var[2];
         uintptr_t ptrInt = reinterpret_cast<uintptr_t>(ptr);
         ar << ptrInt;
         ar & ctype;
         ar & size;
         ar & CacheHandle;
         ar & msg_status;
     }
    template<class Archive>
         void load(Archive & ar, const unsigned int version)
     {
          ar & mask;
          ar & var[0];
          ar & var[1];
          ar & var[2];
          uintptr_t ptrInt;
          ar >> ptrInt;
          ptr = reinterpret_cast<void *>(ptrInt);
          ar & ctype;
          ar & size;
        ar & CacheHandle;
        ar & msg_status;
    }
};

class DASVSetRequestMsg
{
public:
    void *ptr;                 // destination pointer for the set
    std::string ctype;         // type of the variable to be set
    std::string size;          // size of the variable to be set
    UTL::BasicVar var;         // the data we are sending

    DASVSetRequestMsg () : ptr(NULL)
    {
    }
    BOOST_SERIALIZATION_SPLIT_MEMBER()
    template<class Archive>
     void save(Archive & ar, const unsigned int version) const
     {
         std::uintptr_t ptrInt = reinterpret_cast<std::uintptr_t>(ptr);
         ar << ptrInt;
         ar & ctype;
         ar & size;
         ar & var;
     }
    template<class Archive>
    void load(Archive & ar, const unsigned int version)
    {
        unsigned int ptrInt;
        ar >> ptrInt;
        ptr = reinterpret_cast<void *>(ptrInt);
        ar & ctype;
        ar & size;
        ar & var;
    }
};


class DASVSetResponseMsg
{
public:
    int msg_status;

    DASVSetResponseMsg()
    {
    };
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & msg_status;
    }
};

class DASyntaxModeListRequestMsg
{
public:
    version_type transaction_count;

    DASyntaxModeListRequestMsg() : transaction_count(0) {};
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & transaction_count;
    }
};

class DASyntaxModeListResponseMsg
{
public:
    int msg_status;
    SyntaxModeRegistry smr;
    DASyntaxModeListResponseMsg() : msg_status(DAMsgUnknown) {}
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & msg_status;
        if (msg_status == DAMsgNewDataAvailable)
        {
            ar & smr;
        }
    }
};

class DASyntaxModeOperationRequestMessage
{
public:
    DASyntaxModeOperation op;
    int SyntaxModeWorkspaceHandle;
    int SyntaxModePlotHandle;

    DASyntaxModeOperationRequestMessage() : op(DASyntaxModeNoOperation), SyntaxModeWorkspaceHandle(-1), SyntaxModePlotHandle(-1) {}

    template<class Archive>
        void serialize(Archive & ar, const unsigned int version)
    {
         ar & op;
         ar & SyntaxModeWorkspaceHandle;
         ar & SyntaxModePlotHandle;
     }
};

class DASyntaxModeOperationResponseMessage
{
public:
    int msg_status;

    DASyntaxModeOperationResponseMessage()
    {
    };
    template<class Archive>
    void serialize(Archive & ar, const unsigned int version)
    {
        ar & msg_status;
    }
};
#endif
