//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Module: RunTimeMutex.cpp
// Created: Feb 14, 2014
// Description:
//

#include <RunTimeMutex.h>
#include "boost/thread/locks.hpp"

namespace LTXC { namespace RunTime {

    template boost::recursive_mutex & GetRunTimeMutex<IdrversRunTimeMutex>();
    template boost::recursive_mutex & GetRunTimeMutex<ObjectsRunTimeMutex>();
    template boost::recursive_mutex & GetRunTimeMutex<BifsRunTimeMutex>();

} }
