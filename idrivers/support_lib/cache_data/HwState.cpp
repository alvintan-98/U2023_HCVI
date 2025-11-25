/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "HwState.h" // First include to assure compilation
#include "testerbus/hwaccess/HWContext.h"
#include "CacheData.h"

using namespace UTL;
using namespace LTXC;
using IDriver::HwState;

//-----------------------------------------------------------------------------
HwState::HwState(const Cosmos::KeyNameToken &t, LTXC::Core::TesterBus::HwDesiredState *p, bool isSiteAware):
    HwStateItem(t,p,isSiteAware)
{
    std::cout<<"instantiate:"<<*this<<std::endl;
}
        
HwState::~HwState()
{
    std::cout<<"destruct:"<<*this<<std::endl;
}
        
//-----------------------------------------------------------------------------
void HwState::display(std::ostream &ost, bool details, const std::string &offs) const
{
    HwStateItem::display(ost, details, offs);
    // Add resource to default display            virtual const LTXC::Core::Resource &getResources() = 0;
}
