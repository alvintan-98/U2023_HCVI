/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "CacheData.h" // First include to assure compilation
#include "HwState.h"

using namespace UTL;
using namespace LTXC;
using IDriver::CacheData;

//-----------------------------------------------------------------------------------
CacheData::CacheData(const LTXC::Cosmos::KeyNameToken &key):
    HwDesiredState(key)
{
    std::cout<<"instantiate:"<<*this<<std::endl;
}

CacheData::~CacheData()
{
    std::cout<<"destruct:"<<*this<<std::endl;
}

void CacheData::clearHwStateTable()
{
    std::cout<<"clearHwStateTable:"<<*this<<", tblsize="<<_hwStateTable.size()<<std::endl;
    while(!_hwStateTable.empty()) {
        _hwStateTable.back()->destroy();
        _hwStateTable.pop_back();
    }
}

void CacheData::appendHwState(IDriver::HwState *stat)
{
    std::cout<<"appendHwState:"<<*this;
    if (stat != 0) { 
        _hwStateTable.push_back(stat);
        std::cout<<", tblsize="<<_hwStateTable.size()
                 <<", state="<<*stat;
        stat->incRefCount();
    }
    std::cout<<std::endl;
}

