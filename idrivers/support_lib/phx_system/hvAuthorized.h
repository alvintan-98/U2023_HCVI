#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

namespace LTXC
{
    namespace Core
    {
        class HWContext;
    }
}

namespace LTXC {
    class HvAuthorized {
        public:
            enum HvAuthzdOvrState
            {
                Bypass,     // Bypass the HVAUTHZD signal - allows normal operation
                OvrDrive0,  // Override HVAUTHZD to logic 0 - forces state to low
                OvrDrive1,  // Override HVAUTHZD to logic 1 - forces state to high
            };

            /**
             * @brief Get singleton instance of HvAuthorized
             * @return Reference to the singleton HvAuthorized instance
             * @note This is a singleton pattern - only one instance exists globally
             * @usage: HvAuthorized &hvAuth = HvAuthorized::reference();
             */
            static HvAuthorized &reference();
            
            ~HvAuthorized();
            
            /**
             * @brief Enable high voltage authorization
             * @param hwc Hardware context for register access
             * @purpose Enables the HVAUTHZD signal to allow high voltage operations ( > ~48V)
             * @usage: hvAuth.enable(hwc); // Call before high voltage operations
             */
            void enable(LTXC::Core::HWContext &hwc);
            
            /**
             * @brief Reset high voltage authorization to default state
             * @param hwc Hardware context for register access
             * @purpose Resets the HVAUTHZD signal to its default/safe state
             * @usage: hvAuth.reset(hwc); // Call to return to safe state
             */
            void reset(LTXC::Core::HWContext &hwc);

            /**
             * @brief Override the HVAUTHZD signal with a specific state
             * @param hwc Hardware context for register access
             * @param state The override state (Bypass, OvrDrive0, or OvrDrive1)
             * @purpose Allows manual control of the HVAUTHZD signal for testing/debugging
             * @usage:
             *   hvAuth.setOverride(hwc, HvAuthorized::Bypass);    // Normal operation
             *   hvAuth.setOverride(hwc, HvAuthorized::OvrDrive0); // Force signal to low
             *   hvAuth.setOverride(hwc, HvAuthorized::OvrDrive1); // Force signal to high
             */
            void setOverride(LTXC::Core::HWContext &hwc, HvAuthzdOvrState state);
            
        private: 
            HvAuthorized();
            HvAuthorized(const HvAuthorized &) = delete;
            HvAuthorized &operator=(const HvAuthorized &) = delete;
        };
} // namespace LTXC
