#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <vector>
#include <stdio.h>
#include "PinVars.h"



// @cond INTERNAL

class UTL_SyncRoute {
    public:
        UTL_SyncRoute() : _syncLine(-1), _chassis(-1), _slot(-1), _seqNum(-1) {}
        ~UTL_SyncRoute() {}
    
        int getSyncLine() const { return _syncLine; }
        void setSyncLine(int syncLine) { _syncLine = syncLine; }

        // applies only to pattern-based syncs
        int getSyncInstrChassis() const { return _chassis; }
        void setSyncInstrChassis(int chassis) { _chassis = chassis; }

        // applies only to pattern-based syncs
        int getSyncInstrSlot() const { return _slot; }
        void setSyncInstrSlot(int slot) { _slot = slot; }

        // applies only to pattern-based syncs
        int getSyncSeqNum() const { return _seqNum; }
        void setSyncSeqNum(int seqNum) { _seqNum = seqNum; }

        void debugDump(FILE* fp, int indent);
    
    private:
        // disallow copies and assignment
        UTL_SyncRoute(const UTL_SyncRoute &);
        UTL_SyncRoute& operator=(const UTL_SyncRoute &);
    
        int     _syncLine;              // backplane sync line to carry sync
                                        // TODO: syncLine must be per-pin to support multi-chassis systems

        int     _chassis;               // pat-based: source instrument generating pat sync

        int     _slot;                  // pat-based: source instrument generating pat sync

        int     _seqNum;                // pat-based: sequencer on instrument generating pat sync
                                        //     (each half of an instrument can generate a sync)
};

class UTL_SyncConnects {
    public:
        UTL_SyncConnects() : _hasPatSrc(false), _hasPatDest(false) {}
        ~UTL_SyncConnects() {}

        bool hasPatSrc() const { return _hasPatSrc; }
        void setHasPatSrc(bool hasPatSrc) { _hasPatSrc = hasPatSrc; }

        bool hasPatDest() const { return _hasPatDest; }
        void setHasPatDest(bool hasPatDest) { _hasPatDest = hasPatDest; }

        const UTL::PinM& getSrcPin() const { return _srcPin; }
        void setSrcPin(const UTL::PinM& pin) { _srcPin = pin; }
        bool hasSrcPin() const { return _srcPin.ValidPin(); }
        void clearSrcPin() { _srcPin.Clear(); }

        const UTL::PinML& getDestPins() const { return _destPins; }
        void addDestPins(const UTL::PinML& pins) { _destPins += pins; }
        bool hasDestPins() const { return _destPins.GetNumPins() != 0; }
        void clearDestPins() { _destPins.Clear(); }

        void clearConnections() { _hasPatSrc = false; _hasPatDest = false; _srcPin.Clear(); _destPins.Clear(); }

        void debugDump(FILE* fp, int indent);
    
    private:
        // disallow copies and assignment
        UTL_SyncConnects(const UTL_SyncConnects &);
        UTL_SyncConnects& operator=(const UTL_SyncConnects &);
    
        bool    _hasPatSrc;             // a pat-based source has been connected

        bool    _hasPatDest;            // a pat-based destination has been connected

        UTL::PinM    _srcPin;                // connected source pin (only one)

        UTL::PinML   _destPins;              // connected destination pins (can be many)
};

class UTL_SyncNameRouteData {
    public:
        UTL_SyncNameRouteData() {}
        ~UTL_SyncNameRouteData() { for (int i = 0; i < _array.size(); i++) delete _array[i]; }

        bool add(int idx, UTL_SyncRoute *data);
        void debugDump(FILE* fp, int indent);

    private:
        // disallow copies and assignment
        UTL_SyncNameRouteData(const UTL_SyncNameRouteData &);
        UTL_SyncNameRouteData& operator=(const UTL_SyncNameRouteData &);

        std::vector<UTL_SyncRoute *> _array;
};

class UTL_SyncSiteRouteData {
    public:
        UTL_SyncSiteRouteData() {}
        ~UTL_SyncSiteRouteData() { for (int i = 0; i < _array.size(); i++) delete _array[i]; }

        bool add(UTL::SITE site, UTL_SyncNameRouteData *data);
        void debugDump(FILE* fp, int indent);

    private:
        // disallow copies and assignment
        UTL_SyncSiteRouteData(const UTL_SyncSiteRouteData &);
        UTL_SyncSiteRouteData& operator=(const UTL_SyncSiteRouteData &);

        std::vector<UTL_SyncNameRouteData *> _array;
};

class UTL_SyncThreadRouteData {
    public:
        UTL_SyncThreadRouteData() {}
        ~UTL_SyncThreadRouteData() { for (int i = 0; i < _array.size(); i++) delete _array[i]; }

        bool add(int idx, UTL_SyncSiteRouteData *data);
        void debugDump(FILE* fp, int indent);

    private:
        // disallow copies and assignment
        UTL_SyncThreadRouteData(const UTL_SyncThreadRouteData &);
        UTL_SyncThreadRouteData& operator=(const UTL_SyncThreadRouteData &);

        std::vector<UTL_SyncSiteRouteData *> _array;
};

class UTL_SyncTableRouteData {
    public:
        UTL_SyncTableRouteData() {}
        ~UTL_SyncTableRouteData() { for (int i = 0; i < _array.size(); i++) delete _array[i]; }

        bool add(int idx, UTL_SyncThreadRouteData *data);
        void debugDump(FILE* fp, int indent);

    private:
        // disallow copies and assignment
        UTL_SyncTableRouteData(const UTL_SyncTableRouteData &);
        UTL_SyncTableRouteData& operator=(const UTL_SyncTableRouteData &);

        std::vector<UTL_SyncThreadRouteData *> _array;
};

class UTL_SyncNameConnectData {
    public:
        UTL_SyncNameConnectData() {}
        ~UTL_SyncNameConnectData() { for (int i = 0; i < _array.size(); i++) delete _array[i]; }

        bool add(int idx, UTL_SyncConnects *data);
        void debugDump(FILE* fp, int indent);

    private:
        // disallow copies and assignment
        UTL_SyncNameConnectData(const UTL_SyncNameConnectData &);
        UTL_SyncNameConnectData& operator=(const UTL_SyncNameConnectData &);

        std::vector<UTL_SyncConnects *> _array;
};

class UTL_SyncTableConnectData {
    public:
        UTL_SyncTableConnectData() {}
        ~UTL_SyncTableConnectData() { for (int i = 0; i < _array.size(); i++) delete _array[i]; }

        bool add(int idx, UTL_SyncNameConnectData *data);
        void debugDump(FILE* fp, int indent);

    private:
        // disallow copies and assignment
        UTL_SyncTableConnectData(const UTL_SyncTableConnectData &);
        UTL_SyncTableConnectData& operator=(const UTL_SyncTableConnectData &);

        std::vector<UTL_SyncNameConnectData *> _array;
};

class UTL_SyncManager {
    public:
        //
        // the following are intended to be called by instrument driver API handlers
        //


        //
        // the following are intended to be called by the SyncReference model interface
        //

        void setCurrentSyncRefId(int syncRefId) { _currentSyncRefId = syncRefId; }
        int getCurrentSyncRefId() const { return _currentSyncRefId; }


        void debugDump(FILE* fp, int indent);
    
    private:
        UTL_SyncManager() : _currentSyncRefId(-1) {};
        ~UTL_SyncManager();

        // disallow default constructor, copies, and assignment
        UTL_SyncManager(const UTL_SyncManager &);
        UTL_SyncManager& operator=(const UTL_SyncManager &);

        bool addConnects(int syncTableIdx, int syncNameIdx, UTL_SyncConnects* syncConnects);
        UTL_SyncRoute* findRoute(int syncTableIdx, int threadIdx, UTL::SITE site, int syncNameIdx);
        UTL_SyncConnects* findConnects(int syncTableIdx, int syncNameIdx);

        UTL_SyncTableRouteData          _syncTableRouteData;    // records global sync backplane route data
        UTL_SyncTableConnectData        _syncTableConnectData;  // records global instr connects to backplane syncs

        int                     _currentSyncRefId;      // ID of the currently active EVO_SyncReference object

        static UTL_SyncManager* _instance;              // singleton instance pointer
};
// @endcond

