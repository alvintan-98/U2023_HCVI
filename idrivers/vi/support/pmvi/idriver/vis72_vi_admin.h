/* 
 * File:   VIS72_VI_ADMIN.h
 * Author: salland
 *
 * Created on November 28, 2014, 4:06 PM
 */
#pragma once

#ifndef VIS72_VI_ADMIN_H
#define	VIS72_VI_ADMIN_H

#include "vis72_vi_admin_gang.h"
#include "vis72_vi_admin_wave.h"

class VIS72_VI_ADMIN {
public:
    VIS72_VI_ADMIN();
    virtual ~VIS72_VI_ADMIN();
    VIS72_VI_ADMIN_GANG* Gang();
    VIS72_VI_ADMIN_WAVE* Wave();
private:
    VIS72_VI_ADMIN_GANG* m_pGangAdmin;
    VIS72_VI_ADMIN_WAVE* m_pWaveAdmin;
};

#endif	/* VIS72_VI_ADMIN_H */
