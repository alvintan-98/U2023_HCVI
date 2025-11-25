#pragma once

#include <vector>
#include <string>
#include <map>
#include <set>

#include "MP_DSPCAPT_CaptureReader.h"

namespace MP_DSPCAPT
{
    /////////////////////////////////////////////////////////////////////////////////////////
    typedef std::map<UTL::StringS, CaptureReader*> CaptureReaderMap;

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptureManagerImpl
    /////////////////////////////////////////////////////////////////////////////////////////
    class CaptMgr
    {
    public:
        CaptMgr(CaptureType type = MP_DSPCAPT::PARALLEL);

        virtual ~CaptMgr();

        void AddCapture(const StringS name, const PinML& pins, size_t numWords);

        void AddCapture(const StringS name, CaptureInfo& captureInfo, size_t numWords);

        CaptureReader* Find(const StringS name);

        const CaptureReader* cFind(const StringS name) const;

        void RemoveAllCaptures();

        void RemoveCapture(const StringS name);

        void StartCapture(const StringSVector& names);

        void ReadCapture(const StringS name,  UTL::UnsignedM1D& data);

        void WaitForCapture(const StringS name, BoolM& isTimeOut) const;

        void ReadCaptureWordCount(const StringS name, UnsignedM& wordCount) const;

        void Dump() const;

    protected:

        // No copy constructor.
        CaptMgr(const CaptMgr &);

        // No assigment operator.
        CaptMgr & operator=(const CaptMgr &);

        utl_HWAttr& GetHwAttr();

    private:
        CaptureType capType;
        CaptureReaderMap captureReaderMap;
	utl_HWAttr hwAttr;
    };

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptMgr
    /////////////////////////////////////////////////////////////////////////////////////////////     
    class CaptMgrList
    {
    public:
        CaptMgrList();

        virtual ~CaptMgrList();

        CaptMgr* GetInstance();

    private:
        CaptureType type;
        std::map<int, CaptMgr*> instanceList;
    };

    static inline CaptMgr* const GetInstance()
    {
        static CaptMgrList mgrList;
        return mgrList.GetInstance();
    }    

}

