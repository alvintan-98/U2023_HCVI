// main code moved to /vobs/idrivers/common/UTLResourceDecriptor.h / UTLResourceManager.h
//  UTL_RESOURCE_MANAGER_PORTAL is all that exists here.  This provides access to
//   the real runtime driver when used libenvision.so within a runtime process.
//   For other processes (tools/...), NOOP / Null resource indications are returned.

	////////////////////////////////////////////////////////////////////////////////
	//
	// Copyright (C) LTX Corporation 2007
	//               ALL RIGHTS RESERVED
	//
	////////////////////////////////////////////////////////////////////////////////
	//
	// Author:      Julie Techasaratoole (juliet)
	// Module:      UTLResource.cxx
	// Created:     Jan 24, 2007
	//
	// Description:
	//  UTL_RESOURCE_DESCRIPTOR::my_Instances alway has instance 0 whether the offset
	//  start at 0 or 1.  If offset starts at 0, then the 0th element will be set.
	//  If offset starts at 1, the 0th element will be set to EVc_NoPinResource.
	//
	//  This file contains functions that are only for testing (skeleton) and theirs
	//  real definitions are in UTLResource_EXEC.cxx.  The functions are Initialize,
	//  and SupportPinType.  For VX4 specific, GetSlaveResource and
	//  GetMasterResource are also in UTLResource_EXEC.cxx.  Be very cautious when
	//  doing the patch library.  You don't want the definition of these functions
	//  in this file to override the definition of these functions in
	//  UTLResource_EXEC.cxx.  You can comment out these functions before compiling
	//  this file and making patch library.  The functions are at the end of this
	//  file just for convenient purpose.  The order of the enVision library
	//  linking are in /vobs/src/ev_make/<name of phase>.mk
	//
	// Notes:
	//  To look at the UTL_RESOURCE_MANAGER object, set DEBUG_UTL_RESOURCE_MANAGER
	//  environment variable to the full path and file name before launcher
	//  (i.e. /net/shinchan/juliet/Working/ResourceManager).  This will be the file
	//  where the debugdump of the object will be output to after the process of
	//  digital pin and analog pin, i.e. setting all the pin resource type.
	//
	// History:
	//   Date           Comments
	// --------  ---  --------------------------------------------------------------
	// 01/24/07   jt   Initial implementation by juliet
	// 03/21/07   jt   Add HardwareType implementation
	// 03/27/07   kps  Added special rules for FXTMU.
	// 05/16/07   jt   Add HardwareType initialization
	// 05/22/07   pt   Add QFVI resource
	// 07/02/07   jt   Add Number of Channels per board for each descriptor and add
	//                 another constructor of that.  The default number of channels
	//                 per board is 1 when using old constructor.
	// 07/10/07  aday  Removed original UTL_RESOURCE_DESCRIPTOR constructor
	//				   Kept constructor from 07/02/07
	//
	////////////////////////////////////////////////////////////////////////////////

#include <UTLResource.hxx>
#include "cap/area/CapArea.h"
#include "cosmlib/thread_support/Mutex.h"

extern int ev_i_am_ghost;
extern int ev_i_am_utlrt;
extern int ev_i_am_evrt;
extern int ev_i_am_evtc;
extern int tr_sw_test_program;
extern bool LtxSoftwareUnitTest;

using namespace LTXC;
namespace {
    class UtlRsrcAccess { // Pure virual interface class.
        std::set<std::string> _savedNames;
    protected:
        const char* makePersistent(const std::string &n) {
            auto val(_savedNames.emplace(n)); 
            return val.first->c_str();
        }
        UtlRsrcAccess() {}
        virtual ~UtlRsrcAccess() {}
    public:
        virtual bool IsValidHardwareType(int) = 0;
        virtual int  GetHardwareType(const char*) = 0;
        virtual int  GetHardwareType(int) = 0;
        virtual int  GetResourceType(int) = 0;
        virtual int  GetMaxSite(int) = 0;
        virtual evC_PinResourceType GetLegacyResourceType(int) = 0;
        virtual const char *GetHardwareTypeName(int) = 0;
        virtual const char *GetResourceTypeName(int) = 0;
        virtual const char *GetResourceName(int) = 0;
        UtlRsrcAccess(const UtlRsrcAccess&) = delete; // No copies
        UtlRsrcAccess &operator=(const UtlRsrcAccess&) = delete; // No assignment
    };

    class LegacyUtlRsrc : public UtlRsrcAccess { // Legacy UTLResourceManager that lives in ev_com_lib tied to tools/non-hw processes.
    public:
        LegacyUtlRsrc(const LegacyUtlRsrc&) = delete; // No copies
        LegacyUtlRsrc &operator=(const LegacyUtlRsrc&) = delete; // No assignment
        LegacyUtlRsrc() {}
        ~LegacyUtlRsrc() {}
        bool IsValidHardwareType(int hwt) {
            return false;
        }
        int  GetHardwareType(const char *name) {
            return UTL_INVALID_HARDWARE_TYPE;
        }
        int  GetHardwareType(int rnum) {
            return UTL_INVALID_HARDWARE_TYPE;
        }
        int  GetResourceType(int rnum) {
            return UTL_INVALID_RESOURCE_TYPE;
        }
        int  GetMaxSite(int rnum) {
            return -1; // ev_MaxSite; FIXME find include for ev_MaxSite
        }
        evC_PinResourceType GetLegacyResourceType(int rnum) {
            return EVc_NoPinResource;
        }
        const char *GetHardwareTypeName(int hType) {
            return 0;
        }
        const char *GetResourceTypeName(int rnum) {
            return 0;
        }
        const char *GetResourceName(int rnum) {
            return 0;
        }
    };
    //-------------------------------------------------------------------------
    //-------------------------------------------------------------------------
    class IDriverCapItf : public UtlRsrcAccess { // Uses local cap interface for access to driver.
        Cosmos::Mutex _myMu;
        Cosmos::CapArea::Pointer _myCap;
        Cosmos::Token _tHwTyp;
        Cosmos::Token _tRsrcTyp;
        Cosmos::Token _tRsrc;
        Cosmos::Token _tMaxSite;
        Cosmos::Token _tLegRTyp;
    public:
        IDriverCapItf(const IDriverCapItf&) = delete; // No copies
        IDriverCapItf &operator=(const IDriverCapItf&) = delete; // No assignment
        ~IDriverCapItf() {}
        IDriverCapItf(Cosmos::CapArea *ptr): 
            _myCap(ptr),
            _tHwTyp("HwType"),
            _tRsrcTyp("RsrcType"),
            _tRsrc("Resource"),
            _tMaxSite("MaxSite"),
            _tLegRTyp("LegRsrcType")
        {
            // Set for alternate thread access. We lock access for one thread at a time.
            _myCap->setB("CapArea.AllowAlternateThreadAccess", 1);
        }

        bool IsValidHardwareType(int hwt) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                bool isValid;
                _myCap->cacheI(_tHwTyp, hwt);
                _myCap->getB(_tHwTyp, isValid);
                return isValid;
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return false;
        }
        int  GetHardwareType(const char *name) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                int hwType;
                _myCap->cacheS(_tHwTyp, name);
                _myCap->getI(_tHwTyp, hwType);
                return hwType;
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return UTL_INVALID_HARDWARE_TYPE;
        }
        int  GetHardwareType(int rnum) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                int hwType;
                _myCap->cacheI(_tRsrc, rnum);
                _myCap->getI(_tHwTyp, hwType);
                return hwType;
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return UTL_INVALID_HARDWARE_TYPE;
        }
        int  GetResourceType(int rnum) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                int rType;
                _myCap->cacheI(_tRsrc, rnum);
                _myCap->getI(_tRsrcTyp, rType);
                return rType;
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return UTL_INVALID_RESOURCE_TYPE;
        }
        int  GetMaxSite(int rnum) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                int mSite;
                _myCap->cacheI(_tRsrc, rnum);
                _myCap->getI(_tMaxSite, mSite);
                return mSite;
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return -1; // ev_MaxSite; FIXME find include for ev_MaxSite
        }
        evC_PinResourceType GetLegacyResourceType(int rnum) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                int ltype;
                _myCap->cacheI(_tRsrc, rnum);
                _myCap->getI(_tLegRTyp, ltype);
                return (evC_PinResourceType) ltype;
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return EVc_NoPinResource;
        }
        const char *GetHardwareTypeName(int hType) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                std::string typName;
                _myCap->cacheI(_tHwTyp, hType);
                _myCap->getS(_tHwTyp, typName);
                return makePersistent(typName);
            }
            catch (...) {
            }
			Cosmos::BaseException::clearException();
            return 0;
        }
        const char *GetResourceTypeName(int rnum) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                std::string rType;
                _myCap->cacheI(_tRsrc, rnum);
                _myCap->getS(_tRsrcTyp, rType);
                return makePersistent(rType);
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return 0;
        }
        const char *GetResourceName(int rnum) {
            try {
                Cosmos::Mutex::Lock lock(_myMu);
                std::string rName;
                _myCap->cacheI(_tRsrc, rnum);
                _myCap->getS(_tRsrc, rName);
                return makePersistent(rName);
            }
            catch(...) {
            }
			Cosmos::BaseException::clearException();
            return 0;
        }
    };
    //-------------------------------------------------------------------------
    UtlRsrcAccess *_lclAccess(0);
}

// CLASS IMPLEMENTATION ********************************************************
//==============================================================================
UTL_RESOURCE_MANAGER_PORTAL::UTL_RESOURCE_MANAGER_PORTAL()
{
    Cosmos::CapArea::Pointer lclCap(Cosmos::CapArea::rootArea("LocalOnly", "", false));
    if (lclCap.valid()) { // Local CapArea exist.  See if IDriver.ResourceManager is part of process.
        try { 
            lclCap->setAreaName("IDriver.RsrcManager"); // If this does not throw exception then we have it.
            _lclAccess = new IDriverCapItf(lclCap); // Utilize the IDriver.ResourceManager
            return;
        }
        catch(...) { // Must be in a tool / other ev_com non-Hw based process.
        }
        Cosmos::BaseException::clearException();
    }
    _lclAccess = new LegacyUtlRsrc(); // Instantiate the legacy non-hw based resourceManager support.
}

UTL_RESOURCE_MANAGER_PORTAL::~UTL_RESOURCE_MANAGER_PORTAL()
{
}

UTL_RESOURCE_MANAGER_PORTAL* UTL_RESOURCE_MANAGER_PORTAL::instance()
{
    static UTL_RESOURCE_MANAGER_PORTAL *self(new UTL_RESOURCE_MANAGER_PORTAL());
    return self;
}

bool UTL_RESOURCE_MANAGER_PORTAL::IsValidHardwareType(int hwType) const
{
    bool rval(_lclAccess->IsValidHardwareType(hwType));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::IsValidHardwareType("<<hwType<<")="<<rval<<std::endl;
    return rval;
}

int UTL_RESOURCE_MANAGER_PORTAL::GetHardwareType(const char *hwTypeName) const
{
    if (hwTypeName == 0) hwTypeName = "";
    int rval(_lclAccess->GetHardwareType(hwTypeName));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetHardwareType("<<hwTypeName<<")="<<rval<<std::endl;
    return rval;
}

int UTL_RESOURCE_MANAGER_PORTAL::GetHardwareType(int rNum) const
{
    int rval(_lclAccess->GetHardwareType(rNum));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetHardwareType("<<rNum<<")="<<rval<<std::endl;
    return rval;
}

int UTL_RESOURCE_MANAGER_PORTAL::GetResourceType(int rNum) const
{
    int rval(_lclAccess->GetResourceType(rNum));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetResourceType("<<rNum<<")="<<rval<<std::endl;
    return rval;
}

int UTL_RESOURCE_MANAGER_PORTAL::GetMaxSite(int rNum) const
{
    int rval(_lclAccess->GetMaxSite(rNum));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetMaxSite("<<rNum<<")="<<rval<<std::endl;
    return rval;
}

evC_PinResourceType UTL_RESOURCE_MANAGER_PORTAL::GetLegacyResourceType(int rNum) const
{
    evC_PinResourceType rval(_lclAccess->GetLegacyResourceType(rNum));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetLegacyResourceType("<<rNum<<")="<<rval<<std::endl;
    return rval;
}

const char *UTL_RESOURCE_MANAGER_PORTAL::GetHardwareTypeName(int hwType) const 
{
    const char* rval(_lclAccess->GetHardwareTypeName(hwType));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetHardwareTypeName("<<hwType<<")="<<(!rval?"<NULL>":rval)<<std::endl;
    return rval;
}

const char* UTL_RESOURCE_MANAGER_PORTAL::GetResourceTypeName(int rType) const
{
    const char *rval(_lclAccess->GetResourceTypeName(rType));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetResourceTypeName("<<rType<<")="<<(!rval?"<NULL>":rval)<<std::endl;
    return rval;
}

const char* UTL_RESOURCE_MANAGER_PORTAL::GetResourceName(int rNum) const
{
    const char *rval(_lclAccess->GetResourceName(rNum));
    //std::cout<<"GotHere UTL_RESOURCE_MANAGER_PORTAL::GetResourceName("<<rNum<<")="<<(!rval?"<NULL>":rval)<<std::endl;
    return rval;
}

//---------------------------------------------------------------------------------------
