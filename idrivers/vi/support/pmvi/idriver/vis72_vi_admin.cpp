/* 
 * File:   VIS72_VI_ADMIN.cpp
 * Author: salland
 * 
 * Created on November 28, 2014, 4:06 PM
 */

#include "UnisonDriver.h"
#include "vis72_vi_admin.h"

VIS72_VI_ADMIN::VIS72_VI_ADMIN()
{
    m_pGangAdmin = new VIS72_VI_ADMIN_GANG();
    m_pWaveAdmin = new VIS72_VI_ADMIN_WAVE();
}

VIS72_VI_ADMIN::~VIS72_VI_ADMIN() 
{
    delete m_pGangAdmin;
    delete m_pWaveAdmin;
}

VIS72_VI_ADMIN_GANG* VIS72_VI_ADMIN::Gang()
{
    return m_pGangAdmin;
}

VIS72_VI_ADMIN_WAVE* VIS72_VI_ADMIN::Wave()
{
    return m_pWaveAdmin;
}