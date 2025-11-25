#pragma once
/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// This file defines the helios BuiltIn pattern data objects.
//    MainObjects:
//      BuiltInPat - subclass of Helios::HwStorage object
//        Image   - subclass of Helios::DataImage object
//        DataGen - baseclass to provide a data-generator for the builtin data pattern.
//                   PatGen provides HwId definition and produces a 
//                      data-stream when the SW requests (GUI display)

#include "manageUserData.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include "include/primitives.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "core/testerbus/resource/ResourceManager.h"
#include "include/user/UnisonDriversCommon.h"
#include "include/VMemString.hxx"
#include "core/testerbus/hwaccess/HWContext.h"
#include "include/dev/UTLWaveformManager.h"
#include "include/EV_String.hxx"
#include "cosmos/cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "include/dev/PinSupport.h"

namespace LTXC {
    namespace Helios {

        //--------------------------------------------------------------------------
        class BuiltinPat : public DataImage { 
            //---------------------------------------------------------------
            const UserData &_parent;
            mutable ImageLaneMem _imageLaneMap; // Built on data-access request.
            unsigned int _numRepeats;  // Num repeats from Instruction,
            unsigned int _seed;        // Seed of pattern

            ~BuiltinPat(); // Only deletable by dispose method.
        public:
            BuiltinPat(const UserWaveform&, const std::string &name, unsigned int symSize, 
                       const UTL::SerdesWaveletControlSettingsStruct&);
            BuiltinPat(const UserSequence&, const std::string &name); // Fill pattern (continuous)

            bool               isContinuous() const { return _numRepeats == 0; }
            unsigned int  getRequestRepeats() const { return isContinuous() ? 1 : _numRepeats; }

            const UserData     &getUserData() const { return _parent; }
            const ImageLaneMem &getImageLaneMap() const;
            bool isLoaded(Core::HWContext&) const;
            bool validateImage(const UserData&);
            bool loadImage(Core::HWContext&, bool);

            void printInfo(std::ostream&);

        private: // Disallow copies.
            BuiltinPat(const BuiltinPat&);
            BuiltinPat &operator=(const BuiltinPat&);
        };

        //--------------------------------------------------------------------------
        class DataGen : public Helios::HwStorage {
            //---------------------------------------------------------------
            const std::string _name;
            const bool        _invert;

        protected:
            unsigned int handleInvert(unsigned int val) const {
                return _invert ? ~val : val;
            }
            virtual ~DataGen() {} // Only deletable by dispose method.
        public:
            DataGen(const std::string &n, bool iv, unsigned int hwid, unsigned int ldRpts);
            const std::string &getName() const { return _name; }
            virtual void fillImage(unsigned int symSize, unsigned int numSyms, 
                                   unsigned int startSeed, Cosmos::ArrayOfOctet&) const =0;
            virtual void getSignature(unsigned int sigSize, unsigned int offset, Cosmos::ArrayOfInt&) const =0;

            bool needsInvert(const Core::Resource&) const { return _invert; }

            // Block base-class update interfaces.  Builtin is hard-coded.
            void setLastHwUpdateCount(unsigned int) { }
            Helios::UIntLaneMem *accessHwLaneIdMap() { return 0; }
            bool isBuiltin() const { return true; }

            virtual unsigned int getPatLen() const =0;
            virtual unsigned int getPatVal(unsigned int seed) const =0;

        private: // Disallow copies.
            DataGen(const DataGen&);
            DataGen &operator=(const DataGen&);
        };

    }
}
