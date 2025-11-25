#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief BusConfigList
    @ingroup ExternalBus */
#include <list>
#include <string>
namespace LTXC {
    namespace ExtItf {
        /** A configItem represents a setting, what type of setting it is, and the value the setting is set to.
        */
        struct configItem {
            /** setting is the name of the option, like Address, Timeout, Termination character */
            std::string setting;
            /** valueType explains how the value should be interpreted like string, int, char, etc. */
            std::string valueType;
            /** value is what setting is set to. If setting is Address value may be 5 */
            std::string value;
        };
        /** A BusConfigList is simply a collection of configItems.
            It acts as a container to pass all settings relevant to a physical interface.
         */
        typedef std::list<configItem> BusConfigList;
        /** Returns true if configItems first and second are the same
            (same setting, valueType, and value); false otherwise. */
        bool configItemCmp(const configItem first, const configItem second);
    }
}
