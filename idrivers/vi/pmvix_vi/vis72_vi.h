/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file                                    *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once

#include "target_name.h"
#include "vi/support/pmvi/idriver/vis72_vi_admin.h"

namespace VIS72_VI{

    class VIS72_VI_DRIVER : public UTL_DRIVER
    {
        static VIS72_VI_DRIVER* VIS72_VIDriver;
        static int  HWTypePMVIx_VI;

    public:
        // constructor creates single object
        VIS72_VI_DRIVER( void  );
        virtual ~VIS72_VI_DRIVER( void  );

        // create and register resource and properties
        virtual void Initialize( const UTL_DRIVER_MODE driver_mode );

        // handle each event accordingly
        virtual void ProcessEvent( const UTL_DRIVER_EVENT driver_event );
        virtual void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
        static int GetHardwareTypePMVIx() { return HWTypePMVIx_VI; }
        static utl_HWAttr& GetPMVIHWAttrFilter();
        
        static VIS72_VI_ADMIN* pVis72Admin;
        static const char* GetHardwareTypeName(const utl_IPinML& pins);
        static const char* GetHardwareTypeName(const utl_HWAttr& pinHwAttr);
                
    private:
        VIS72_VI_ADMIN* m_pVis72Admin;
        
        // Disallow copies of any kind.
        VIS72_VI_DRIVER(const VIS72_VI_DRIVER&);
        VIS72_VI_DRIVER &operator=(const VIS72_VI_DRIVER&);
    };

}

