#pragma once
/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "testerbus/hwaccess/RegisterBus.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"

namespace LTXC {
    namespace HPRF_DI {

        //----------------------------------------------------------------------------
        class DutBus : public Core::RegisterBus {
        protected:
            const std::string _name;
            const int _id;

            // All interfaces accessed via baseclass interface.
            std::string getName(bool) const;
            void setResource(const Core::Resource&, Core::Register&);
            void write(unsigned int hwaddr, unsigned int);
            unsigned int read(unsigned int hwaddr);

            Core::HwStatus::TagPtr getTag(unsigned int usDly);
        public:
            DutBus(int id, const std::string &name);
            ~DutBus();

            static void establishBus(CommonSys::LoadBoard::HwInterface&, Core::RegisterBus&, Core::RegisterBus&);
            static bool isBusLockedOut();
            static bool powerEnable(Core::HWContext&);

            DutBus(const DutBus&)=delete; // No copies
            DutBus &operator=(const DutBus&)=delete; // No assignment
        }; // end class DutBus

        class BCastBus : public DutBus {
            unsigned int _enclosureSelect;

            void write(unsigned int hwaddr, unsigned int);
            unsigned int read(unsigned int hwaddr);
        public:
            BCastBus(int id, const std::string &name);
            ~BCastBus();

            BCastBus(const BCastBus&)=delete; // No copies
            BCastBus &operator=(const BCastBus&)=delete; // No assignment
        }; // end class BCastBus
    } // end namespace HPRF_DI
} // end namespace LTXC 
