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

#include <vector>

// Forward declarations
namespace LTXC
{
    namespace Core
    {
        class HWContext;
        namespace TesterBus
        {
            class UserSystemTranslator;
        }
    }
}

namespace LTXC {
    class LoadboardPresent {
        public:
            /**
             * @brief Get singleton instance of LoadboardPresent
             * @return Reference to the singleton LoadboardPresent instance
             * @note This is a singleton pattern - only one instance exists globally
             * @usage: LoadboardPresent &lbPresent = LoadboardPresent::reference();
             */
            static LoadboardPresent &reference();
            
            /**
             * @brief Virtual destructor for proper cleanup in derived classes
             * @note Virtual destructor ensures proper cleanup when deleting through base pointer
             */
            virtual ~LoadboardPresent();
            
            /**
             * @brief Enable loadboard present signal
             * @param hwc Hardware context for register access
             * @purpose Asserts the LB_PRESENT signal to indicate loadboard is connected
             * @usage: lbPresent.enable(hwc); // Call when loadboard is installed
             */
            void enable(LTXC::Core::HWContext &hwc);
            
            /**
             * @brief Reset loadboard present signal to default state
             * @param hwc Hardware context for register access
             * @purpose Resets the LB_PRESENT signal to its default/safe state
             * @usage: lbPresent.reset(hwc); // Call to return to safe state
             */
            void reset(LTXC::Core::HWContext &hwc);

        protected:
            /**
             * @brief Protected constructor for singleton pattern
             * @note Only accessible by derived classes and the singleton factory
             */
            LoadboardPresent();
            
            /**
             * @brief Virtual method to set loadboard present override
             * @param hwc Hardware context for register access
             * @param lbCsrRegVal Register value to write to control loadboard present signal
             * @purpose Allows customization of how the LB_PRESENT signal is controlled
             * @note Virtual to allow derived classes to override the behavior
             * @usage: setOverride(hwc, regValue); // Called internally by enable/reset
             */
            virtual void setOverride(LTXC::Core::HWContext &hwc, int lbCsrRegVal);

            std::vector<int> sduSlotPerCage;                           // SDU slot configuration per cage
            const Core::TesterBus::UserSystemTranslator &translator;  // System resource translator

        private:
            // Prevent copying of singleton
            LoadboardPresent(const LoadboardPresent &) = delete;
            LoadboardPresent &operator=(const LoadboardPresent &) = delete;
       };
} // namespace LTXC
