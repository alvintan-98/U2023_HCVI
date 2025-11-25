#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/    
/*! @file
 *
 *  PD3x events interface.
 * 
*/
/*
 * History:
 *   02/10/20 athongkh
 *     Originally copied from ../phx_gx1/GX1Events.h@@/main/UTL_integration/U1909_integration/1
 *     Removed everything except pattern control.
*/
#include "core/testerbus/eventbus/EventLink.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/hwaccess/HwStatus.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPIqEvents.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"

#include <vector>                                               // for std::vector

namespace LTXC {
namespace PHX_PD3x {

    // A PD3xEvent is associated with exactly 1 segment
    class PD3xEvent : public Core::EventMessage::Action {
    protected:
        Phoenix::CpiEventLink &_instrLink;
        Phoenix::ImaEvent &_parMsg;
        bool _actNGen;
        int _segNum;
        Core::RegisterBus &_actionBus;
	Phoenix::CpiEventLink::AllocationCounter &_allocCount;
    public:
        PD3xEvent(const Core::Resource&, bool isActor,
            const Core::EventMessage::Intent&, 
            Phoenix::ImaEvent&, Phoenix::CpiEventLink&,
            int segNum);
        virtual ~PD3xEvent();

        const Core::EventMessage &getMessage() const { return _parMsg; }

        //-------------------------------------------------
        virtual int neededType() const = 0;
        virtual bool validMode() const = 0;
        // Allocation performed after all actions are instanciated.
        void configure();   // Configure / compute any needed info.
        // Validation performed after all actions are allocated.
        bool validate(std::ostream &errDetail); // Validate allocation.
        //-------------------------------------------------
        // HW execution
        virtual void    setup(Core::HWContext&); // Setup HW for execution: folder->register()
        virtual void   re_arm(Core::HWContext&); // Nothing for reArm.
        virtual void  release(Core::HWContext&); // Release slotId.

        // Register the EventCapabilities to the link.
        static void registerToLink(Phoenix::CpiEventLink&);

    private: // Disallow copies of any kind.
        PD3xEvent(const PD3xEvent&);
        PD3xEvent &operator=(const PD3xEvent&);
    };

    class PD3xPatCtl : public PD3xEvent {
    protected:
        const int _evId;
        int _trigDly;
        int _allocId;
        int _lnkEv;
        double getTrigDlyLsb() const; // LSB = 10ns based on clockRef50.
        int neededType() const;
        bool validMode() const { return _actNGen; } // Must be actor type.
        void configure();   // Configure / compute any needed info.
        bool validate(std::ostream &errDetail); // Validate allocation.
        virtual void setup(Core::HWContext&); // Setup HW for execution: folder->register()
        virtual void release(Core::HWContext&);
        void describeMapping(std::ostream&) const;
        int getHwId() const;
        virtual ~PD3xPatCtl();
    public:
        PD3xPatCtl(const Cosmos::TokenCode&, bool, const Core::Resource&,
            const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
    private: // Disallow copies of any kind.
        PD3xPatCtl(const PD3xPatCtl&);
        PD3xPatCtl &operator=(const PD3xPatCtl&);
    };

    class PD3xPatStart : public PD3xPatCtl {
        Core::HwStatus::ItemPtr patBusy;

        virtual void re_arm(Core::HWContext&);
        bool needsCpuAction() const { return true; }
        void doCpuPostAction(Core::HWContext&);
        virtual ~PD3xPatStart();
    public:
        PD3xPatStart(const Cosmos::TokenCode&, bool, const Core::Resource&, 
            const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
    private: // Disallow copies of any kind.
        PD3xPatStart(const PD3xPatStart&);
        PD3xPatStart &operator=(const PD3xPatStart&);
    };

    //  MSync object exist to perform the PreAction / PostAction 
    //    (for selected resources) with system MSync command.
    class PD3xMoonSync : public PD3xEvent {
        int _tcode; // Msync type.
        int neededType() const { return Phoenix::ImaEvent::EOpCpuMSync; } // Cpu MSync 
        bool validMode() const { return _actNGen; } // Must be actor type.
        void configure();   // Configure / compute any needed info.
        bool validate(std::ostream &errDetail); // Validate allocation.
        void setup(Core::HWContext&); // Setup HW for execution: folder->register()
        bool needsCpuAction() const { return true; }
        void doCpuPreAction(Core::HWContext&);
        void doCpuPostAction(Core::HWContext&);
        int  getHwId() const; // Non allocated event, no HW resources required.
        void describeMapping(std::ostream&) const;
        ~PD3xMoonSync();
    public:
        PD3xMoonSync(const Cosmos::TokenCode&, bool, const Core::Resource&,
            const Core::EventMessage::Intent&, Phoenix::ImaEvent&, 
            Phoenix::CpiEventLink&, int);
    private: // Disallow copies of any kind.
        PD3xMoonSync(const PD3xMoonSync&);
        PD3xMoonSync &operator=(const PD3xMoonSync&);
    };
    
    class PD3xPatBusy : public PD3xEvent {
        class PBusy : public Core::HwStatus::Item {
            Phoenix::CpiEventLink &_instrLink;
            Core::HwStatus::ItemPtr patBusy;
            int _segNum;

            mutable bool _active;
            ~PBusy(); // Only deletable by baseclass destroy method.
        public:
            PBusy(const Core::Resource &, Phoenix::CpiEventLink&, int segNum);
            void arm(Core::HWContext&);
            Core::HwStatus::Condition activeState() const;
            bool isSet() const;
            bool operator==(const Item&) const;
        private: // Disallow copies of any kind.
            PBusy(const PBusy&);
            PBusy &operator=(const PBusy&);
        };
        Cosmos::ManagedObjectPointer<PBusy> _busy;
        int neededType() const { return Phoenix::ImaEvent::EOpCpuPoll; } // Cpu manually polled.
        bool validMode() const { return !_actNGen; } // Must be generator type.
        virtual void re_arm(Core::HWContext&);
        bool needsCpuPoll() const { return true; }
        Core::HwStatus::Event getCpuStatus();
        void describeMapping(std::ostream&) const;
        int getHwId() const;
        virtual ~PD3xPatBusy();
    public:
        PD3xPatBusy(bool, const Core::Resource&, const Core::EventMessage::Intent&, 
            Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
    private: // Disallow copies of any kind.
        PD3xPatBusy(const PD3xPatBusy&);
        PD3xPatBusy &operator=(const PD3xPatBusy&);
    };

    class PD3xPatFail : public PD3xEvent { // All interfaces accessed from baseclass.
        const int _fcode;
        int _allocId;
        int neededType() const { return Phoenix::ImaEvent::EOpFail; }
        bool validMode() const { return true; } // Can be either actor/generator.
        virtual void setup(Core::HWContext&);
        virtual void release(Core::HWContext&);
        void describeMapping(std::ostream&) const;
        int getHwId() const;
        virtual ~PD3xPatFail();
    public:
        PD3xPatFail(const Cosmos::TokenCode&, bool, const Core::Resource&,
            const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
    private: // Disallow copies of any kind.
        PD3xPatFail(const PD3xPatFail&);
        PD3xPatFail &operator=(const PD3xPatFail&);
    };

    class PD3xUserEv : public PD3xEvent {
        const int _usrId;
        int _allocId;
        int _lnkEv;
        int neededType() const { return Phoenix::ImaEvent::EOpEvent; }
        bool validMode() const { return true; } // Can be either actor/generator.
        void setup(Core::HWContext&); // Setup HW for execution: folder->register()
        void release(Core::HWContext&);
        void describeMapping(std::ostream&) const;
        int getHwId() const;
        ~PD3xUserEv();
    public:
        PD3xUserEv(const Cosmos::TokenCode&, bool, const Core::Resource&,
            const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
    private: // Disallow copies of any kind.
        PD3xUserEv(const PD3xUserEv&);
        PD3xUserEv &operator=(const PD3xUserEv&);
	void createErrDetails(std::stringstream& detail);
    };

    class PD3xPatFrame : public PD3xEvent { // All interfaces accessed from baseclass.
        int _shrId;
        int _fcode; // function code (0x11 for Frame, 0x12 for USeqFrame)
        int neededType() const { return Phoenix::ImaEvent::EOpFrame; }
        bool validMode() const { return !_actNGen;; } // Must be generator type.
        virtual void setup(Core::HWContext&);
        virtual void setupFinalize(Core::HWContext&);
        virtual void release(Core::HWContext&);
        void describeMapping(std::ostream&) const;
        int getHwId() const;
        virtual ~PD3xPatFrame();
    public:
        PD3xPatFrame(bool, const Core::Resource&, const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum, int fCode);
    private: // Disallow copies of any kind.
        PD3xPatFrame(const PD3xPatFrame&);
        PD3xPatFrame &operator=(const PD3xPatFrame&);
    };

}; // end namespace PHX_PD3x
}; // end namespace LTXC
