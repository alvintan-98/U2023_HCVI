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
    namespace TIB {

        //----------------------------------------------------------------------------
        class TibDutBus : public Core::RegisterBus {
        protected:
            Core::RegisterBus &_ssbaDutBus;
            const std::string _name;
            const int _id;

            // All interfaces accessed via baseclass interface.
            std::string getName(bool) const;
            void setResource(const Core::Resource&, Core::Register&);
            void write(unsigned int hwaddr, unsigned int);
            unsigned int read(unsigned int hwaddr);

            Core::HwStatus::TagPtr getTag(unsigned int usDly);
        public:
            TibDutBus(CommonSys::LoadBoard::HwInterface &hwIf, int id, const std::string &name);
            ~TibDutBus();

            static void setOviBus(Core::RegisterBus&, Core::RegisterBus*);
            static bool isBusLockedOut();

            TibDutBus(const TibDutBus&)=delete; // No copies
            TibDutBus &operator=(const TibDutBus&)=delete; // No assignment
        }; // end class TibDutBus

        class TibBCastBus : public TibDutBus {
            unsigned int _enclosureSelect;

            void write(unsigned int hwaddr, unsigned int);
            unsigned int read(unsigned int hwaddr);
        public:
            TibBCastBus(CommonSys::LoadBoard::HwInterface &hwIf, int id, const std::string &name);
            ~TibBCastBus();

            TibBCastBus(const TibBCastBus&)=delete; // No copies
            TibBCastBus &operator=(const TibBCastBus&)=delete; // No assignment
        }; // end class TibBCastBus
    } // end namespace TIB
} // end namespace LTXC 
