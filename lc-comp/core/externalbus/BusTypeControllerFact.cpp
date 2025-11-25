/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusTypeControllerFact.h"
using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond */
namespace {
    const Cosmos::PooledString _busTypeControllerSiloStr("BusTypeController");
    const std::string extBusTypeControllerPath("/ltx/plugins/extBus/typeControllers");
}
/** @endcond */
Cosmos::Silo &BusTypeControllerFactoryItf::getSilo() {
   return Cosmos::Silo::Manager::getSilo(_busTypeControllerSiloStr); 
}

const std::string &BusTypeControllerFactoryItf::findInstallDir() {
    return extBusTypeControllerPath;
}
