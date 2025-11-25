#pragma once
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the step bus, and hooks back to test executive.
//-----------------------------------------------------------------------------
#include "testerbus/hwaccess/RegisterBus.h"

class hssbigbox;

namespace LTXC {
    namespace Xseries {

        class Sti1BusWrapper : public Core::RegisterBus {

            void write(unsigned int hwaddr, unsigned int data);
            unsigned int read(unsigned int hwaddr);
			void dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt&);
            Core::HwStatus::TagPtr getTag(unsigned int usDly);

            // these interfaces are never used here, but need valid impls.
            std::string getName(bool fullName) const { return "Sti1BusWrapper"; }
            void setResource(const Core::Resource&, Core::Register&) { }
        public:
            Sti1BusWrapper();
            ~Sti1BusWrapper() {}

        private:    // Disallow copies of any kind.
            Sti1BusWrapper(const Sti1BusWrapper&);
            Sti1BusWrapper &operator=(const Sti1BusWrapper&);
        };

        class HssBigWrapper : public Core::RegisterBus {
            hssbigbox &_hss;

            void write(unsigned int hwaddr, unsigned int data);
            unsigned int read(unsigned int hwaddr);
			void dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt&);
            Core::HwStatus::TagPtr getTag(unsigned int usDly);

            // these interfaces are never used here, but need valid impls.
            std::string getName(bool fullName) const { return "Sti23Wrapper"; }
            void setResource(const Core::Resource&, Core::Register &reg) { }

        public:
            HssBigWrapper(hssbigbox&);
            ~HssBigWrapper() {}

        private:    // Disallow copies of any kind.
            HssBigWrapper(const HssBigWrapper&);
            HssBigWrapper &operator=(const HssBigWrapper&);
        };

    } // end namespace Xseries
} // end namespace LTXC
