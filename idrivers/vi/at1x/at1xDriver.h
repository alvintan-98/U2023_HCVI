#pragma once
/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* AT1x VI Physical driver header file                                     *
\*************************************************************************/

#include "dev/UnisonDriver.h"

namespace LTXC {

    class AT1x_DRIVER : public UTL_DRIVER
    {
        public:
            static int GetHardwareTypeAT1x()      { return hwTypeAT1x; }
            static utl_HWAttr &GetAT1xHWAttrFilter();
            
            AT1x_DRIVER();
            virtual ~AT1x_DRIVER();

            /// Passes the board ID information to the physical driver.
            /** In simulate mode the board information comes from the simulator configuration
                file and the driver can use it to determine what configuration it needs to
                simulate.
                On tester the information may come from other pieces of infrastructure (config 
                drivers, system core) that have the capability to detect boards. 
                If the driver does not see its boards, it should return true to the 
                OkayToUnload argument to enable the driver manager to unload it. */
            void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
            // create and register resource and properties

            ///	Initializes the driver.
            /** This method is intended for registration of resource descriptors, 
                properties, and GDT instrument objects. It's implementation in derived
                objects is mandatory.

                The driver_mode parameter indicates if the driver is loaded simply for
                validation purposes or not. In the former case it should not attempt to 
                communicate with the hardware because it's unavailable and ony the
                Validate method of the properties will be called.  */
            void Initialize(UTL_DRIVER_MODE driver_mode);

            /// Processs system events
            void ProcessEvent(UTL_DRIVER_EVENT driver_event);

            // Return the driver instance
            static AT1x_DRIVER *GetInstance();

        private:
            void SetDUTSafeMode(bool enable);
            // call to initialize all AT1x resources when adapterboard is changed
            void init();
            static int hwTypeAT1x;
            UTL_RESOURCE_ANALOG_DESCRIPTOR *at1xResourceDesc;
    };
} // namespace
