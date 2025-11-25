/*************************************************************************\
* (c) Copyright 2018-2018 Xcerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  All use, disclosure, and/or         *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Xcerra.  All Rights Reserved.                                      *
\*************************************************************************/

#include "portIterators.h" // First include to assure standalone compile
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "config/phx_mp1/MP1Globals.h"
#include "boost/lexical_cast.hpp"

using namespace LTXC;
using namespace MP1;
using namespace std;

//#define SHOW_DEBUG

namespace {

#ifdef SHOW_DEBUG
  int showDebug(1);
#else
  int showDebug(0);
#endif

  // Identify the first pin on each port, so the iterator can compute the
  // proper resourceId offset.
  // Spaces are for readability
  unsigned const txStartPins[] = {
    0, 10, 12, 22, 24, 34, 36, 46, 48, 58, 60, 69, 70, 72, 81, 82 };
  unsigned const rxStartPins[] = {
    0, 10, 12, 22, 24, 34, 36, 46, 48, 58, 60,     68, 72,     80 };
  const unsigned numTxPorts = sizeof(txStartPins) / sizeof(txStartPins[0]);
  const unsigned numRxPorts = sizeof(rxStartPins) / sizeof(rxStartPins[0]);

  typedef std::vector<const Core::ResourceId*> RsrcIdTbl;
  const RsrcIdTbl* constructTxGroupTbl() {
      RsrcIdTbl* tbl(new RsrcIdTbl);
      tbl->reserve(numTxPorts);
      Core::ResourceManager &mgr(Core::ResourceManager::Reference());
      // Insert 16 TX port groups.
      for (unsigned i=0; i<numTxPorts; ++i) {
        // Construct the testerbus resource group name, e.g. MP1_TxGrp12
        std::string resName = "MP1_TxGrp" + boost::lexical_cast<std::string>(i);
        Cosmos::NameToken tkn(resName.c_str());
        Core::ResourceId const *rsrcId(mgr.findResourceId(tkn));
        if (!rsrcId)
            rsrcId= &mgr.getNullResourceGroup();
        tbl->push_back(rsrcId);
        if (showDebug)
          std::cout << "push_back group " << resName << " rsrcId " << rsrcId << " into TxGroupTbl." << std::endl;
      }

      return tbl;
  }
  const RsrcIdTbl &getTxGroupTbl() {
      // Compiler assures one-time thread safe construction.
      static const RsrcIdTbl *self(constructTxGroupTbl());
      return *self;
  }

  Core::NestedRsrcIter::RsrcIdNest *constructTxGroupNest() {
      Core::NestedRsrcIter::RsrcIdNest *nest(new Core::NestedRsrcIter::RsrcIdNest);

      Core::NestedRsrcIter::RsrcIdSet segIds;
      Core::Resource mp1Rsrc("MP1");
      for(Core::SegmentRsrcIter segItr(mp1Rsrc); !segItr.atEnd(); ++segItr) {
        if (showDebug)
          std::cout << "inserting resourceId " << (&segItr.getRegisterBus().getRsrcId())
          << " into segIds set." << std::endl;
        segIds.insert(&segItr.getRegisterBus().getRsrcId());
      }

      if (!segIds.empty()) {
          nest->push_back(segIds); // Top-level iter is by segment.

          Core::NestedRsrcIter::RsrcIdSet groupIds;
          const RsrcIdTbl &tbl(getTxGroupTbl());
          for(RsrcIdTbl::const_iterator itr(tbl.begin()), iEnd(tbl.end()); itr != iEnd; ++itr) {
              if (showDebug)
                std::cout << "groupIds.insert( " << *itr << " )" << std::endl;
              groupIds.insert(*itr);
          }
          nest->push_back(groupIds); // Iter by group within the segment.
      }
      return nest;
  }

  const Core::NestedRsrcIter::RsrcIdNest &getTxGroupNest() {
      // Compiler assures one-time thread safe construction.
      static Core::NestedRsrcIter::RsrcIdNest *self(constructTxGroupNest());
      return *self;
  }


  const RsrcIdTbl* constructRxGroupTbl() {
      RsrcIdTbl* tbl(new RsrcIdTbl);
      tbl->reserve(numRxPorts);
      Core::ResourceManager &mgr(Core::ResourceManager::Reference());
      // Insert 14 RX port groups.
      for (unsigned i=0; i<numRxPorts; ++i) {
        // Construct the testerbus resource group name, e.g. MP1_RxGrp5
        std::string resName = "MP1_RxGrp" + boost::lexical_cast<std::string>(i);
        Cosmos::NameToken tkn(resName.c_str());
        Core::ResourceId const *rsrcId(mgr.findResourceId(tkn));
        if (!rsrcId)
            rsrcId= &mgr.getNullResourceGroup();
        tbl->push_back(mgr.findResourceId(tkn));
        if (showDebug)
          std::cout << "push_back group " << resName << " rsrcId " << rsrcId << " into RxGroupTbl." << std::endl;
      }

      return tbl;
  }
  const RsrcIdTbl &getRxGroupTbl() {
      // Compiler assures one-time thread safe construction.
      static const RsrcIdTbl *self(constructRxGroupTbl());
      return *self;
  }

  Core::NestedRsrcIter::RsrcIdNest *constructRxGroupNest() {
      Core::NestedRsrcIter::RsrcIdNest *nest(new Core::NestedRsrcIter::RsrcIdNest);

      Core::NestedRsrcIter::RsrcIdSet segIds;
      Core::Resource mp1Rsrc("MP1");
      for(Core::SegmentRsrcIter segItr(mp1Rsrc); !segItr.atEnd(); ++segItr) {
          if (showDebug)
            std::cout << "inserting resourceId " << (&segItr.getRegisterBus().getRsrcId())
            << " into segIds set." << std::endl;
          segIds.insert(&segItr.getRegisterBus().getRsrcId());
      }

      if (!segIds.empty()) {
          nest->push_back(segIds); // Top-level iter is by segment.

          Core::NestedRsrcIter::RsrcIdSet groupIds;
          const RsrcIdTbl &tbl(getRxGroupTbl());
          for(RsrcIdTbl::const_iterator itr(tbl.begin()), iEnd(tbl.end()); itr != iEnd; ++itr) {
              groupIds.insert(*itr);
          }
          nest->push_back(groupIds); // Iter by group within the segment.
      }
      return nest;
  }

  const Core::NestedRsrcIter::RsrcIdNest &getRxGroupNest() {
      // Compiler assures one-time thread safe construction.
      static Core::NestedRsrcIter::RsrcIdNest *self(constructRxGroupNest());
      return *self;
  }

}

MP1GroupRsrcIter::MP1GroupRsrcIter(const Core::Resource &rsrc, MP1::iterType t):
    NestedRsrcIter(rsrc, ((t==txIter) ? getTxGroupNest() : getRxGroupNest())),
    _type(t)
{
    _groupId = _findGroupId();
}

MP1GroupRsrcIter::~MP1GroupRsrcIter()
{
}

MP1GroupRsrcIter::MP1GroupRsrcIter(const MP1GroupRsrcIter &rhs):
    Core::NestedRsrcIter(rhs), _groupId(rhs._groupId)
{
}

MP1GroupRsrcIter &MP1GroupRsrcIter::operator=(const MP1GroupRsrcIter &rhs)
{
    if (this != &rhs) {
        *((Core::NestedRsrcIter*)this) = rhs;
        _groupId = rhs._groupId;
    }
    return *this;
}

int MP1GroupRsrcIter::_findGroupId() 
{
    if (_currIndex >= 0) {
        const RsrcIdTbl &tbl((_type == txIter) ? getTxGroupTbl() : getRxGroupTbl() );
        for(int i(0); i < tbl.size(); ++i) 
            if (tbl[i]->getMask()[_firstRsrc]) {
                if (showDebug)
                  std::cout << "_findGroupId() found " << i
                  << " _firstRsrc == " << _firstRsrc << std::endl;
                return i; // return group Id (0-15 for TX, 0-13 for RX)
            }
    }
    return -1; // No match.
}

void MP1GroupRsrcIter::_setBegin() 
{
    NestedRsrcIter::_setBegin();
    _groupId = _findGroupId();
}

void MP1GroupRsrcIter::_setEnd() 
{
    NestedRsrcIter::_setEnd();
    _groupId = _findGroupId();
}

void MP1GroupRsrcIter::_next(int delta) 
{
    NestedRsrcIter::_next(delta);
    _groupId = _findGroupId();
}

const Core::Resource &MP1GroupRsrcIter::_getResource()
{
  Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
  if (_groupId >= 0) {
    int rsrcNum = getRegisterBus().getBaseRsrc();
    if (_type == txIter)
        rsrcNum += (txStartPins[_groupId]);
    else
        rsrcNum += (rxStartPins[_groupId]);

    // Group resource is individual rsrc so SiteMask does not apply.
    _myRsrc = rmgr.getResourceItem(rsrcNum);
  }
  else       // Return NullRsrc group.
    _myRsrc = rmgr.getNullResourceItem();

  _setIndex(_currIndex);
  return _myRsrc;
}

void MP1GroupRsrcIter::getGroupRsrc(Core::Resource &rsrc) const
{
    if (_groupId >= 0) {
        const RsrcIdTbl &tbl((_type == txIter) ? getTxGroupTbl() : getRxGroupTbl() );
        rsrc  = getRegisterBus().getRsrcId();
        rsrc &= *(tbl[_groupId]);
    }
    else rsrc.clear(); // No match.
}

