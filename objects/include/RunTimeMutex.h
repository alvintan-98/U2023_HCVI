#pragma once

//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Module: RunTimeMutex.h
// Created: Feb 14, 2014
// Description:
//

#undef CR
#include "boost/thread/recursive_mutex.hpp"

namespace LTXC { namespace RunTime {


    enum RunTimeMutexSubSystem
    {
        IdrversRunTimeMutex,
        ObjectsRunTimeMutex,
        BifsRunTimeMutex
    };

    template<RunTimeMutexSubSystem>
    boost::recursive_mutex & GetRunTimeMutex()
    {
        static boost::recursive_mutex * mutex = new boost::recursive_mutex;
        return *mutex;
    }
    extern template boost::recursive_mutex & GetRunTimeMutex<IdrversRunTimeMutex>();
    extern template boost::recursive_mutex & GetRunTimeMutex<ObjectsRunTimeMutex>();
    extern template boost::recursive_mutex & GetRunTimeMutex<BifsRunTimeMutex>();


} }  // namespaces
