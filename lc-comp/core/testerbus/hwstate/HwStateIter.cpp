/*************************************************************************\
* (c) Copyright 2002-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "HwStateIter.h" // Assure can build standalone.
#include <iomanip>
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/Mutex.h"

using namespace LTXC;
using Core::TesterBus::HwStateIter;

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
HwStateIter::HwStateIter(const Core::Resource &pRsrc):
	GroupMapRsrcIter(pRsrc, HwStateTable::Reference().getThreadableGroups()),
	_stateTbl(HwStateTable::Reference())
{
}

//-----------------------------------------------------------------------------
HwStateIter::HwStateIter(const HwStateIter &rhs):
	GroupMapRsrcIter(rhs), 
	_stateTbl(HwStateTable::Reference())
{
}

//-----------------------------------------------------------------------------
/** Get desiredState StateCode of an area
 *  @param area hardware area name (empty name == all areas).
 */
Core::TesterBus::HwStateTable::EntryState HwStateIter::getStateCode(const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	return _stateTbl._getThreadableItemHwState(getIterId()).getStateCode(area);
}

/** Get desiredState StateCode of a Item
 *  @param matchItem Item to check state on. (<null> == all areas).
 */
Core::TesterBus::HwStateTable::EntryState HwStateIter::getStateCode(const Core::TesterBus::HwDesiredState *matchItem) const
{
    const Cosmos::NameToken &area(!matchItem ? Cosmos::NameToken::emptyToken() : matchItem->getKeyToken());
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	return _stateTbl._getThreadableItemHwState(getIterId()).getStateCode(area);
}

//-----------------------------------------------------------------------------
/** Clear HW desired states of the given area
 *  @param area hardware area name (empty name == all areas).
 */
void HwStateIter::clearDesiredState(const Cosmos::NameToken &area)
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).clearDesiredState(area);
}

//-----------------------------------------------------------------------------
/** Set HW desired state of the given area
 *  @param item hardware item to store
 *  @param code hardware EntryState code
 */
void HwStateIter::setDesiredState(Core::TesterBus::HwDesiredState *item, Core::TesterBus::HwStateTable::EntryState code)
{
	if (!item) return;
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).setDesiredState(item, code, _myRsrc.getSites());
}

//-----------------------------------------------------------------------------
/** Get HW desired state of all areas
 *  @param list HwStateList to return the HwStateItems in
 *  @param area hardware area name (empty name == all areas).
 */
void HwStateIter::getDesiredState(Core::TesterBus::HwStateTable::HwDesiredList &list, const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).getDesiredState(area, list);
}

//-----------------------------------------------------------------------------
/** Get HW desired state of the given area
 *  @param area hardware area name
 *  @return HwStateItem the named HwStateItem or Null.
 */
Core::TesterBus::HwDesiredState *HwStateIter::_getDesiredState(const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	return _stateTbl._getThreadableItemHwState(getIterId()).getDesiredState(area);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** Corrupt the loaded HW states of the given area
 *  @param area hardware area name (empty name == all areas).
 */
void HwStateIter::corruptLoadedState(const Cosmos::NameToken &area)
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).corruptLoadedState(area);
}

//-----------------------------------------------------------------------------
/** Set loaded HW state of the given area
 *  @param item hardware item which is now loaded in the HW.
 */
void HwStateIter::setLoadedState(Core::TesterBus::HwStateItem *item)
{
	if (!item) return;
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).setLoadedState(item, _myRsrc.getSites());
}

//-----------------------------------------------------------------------------
/** Get loaded HW state of all areas
 *  @param list HwStateList to return the HwStateItems in
 *  @param area hardware area name (empty name == all areas).
 */
void HwStateIter::getLoadedState(Core::TesterBus::HwStateTable::HwStateList &list, const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).getLoadedState(area, list);
}

//-----------------------------------------------------------------------------
/** Get loaded HW state of the given area
 *  @param area hardware area name
 *  @return HwStateItem the named HwStateItem or Null.
 */
Core::TesterBus::HwStateItem *HwStateIter::_getLoadedState(const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	return _stateTbl._getThreadableItemHwState(getIterId()).getLoadedState(area);
}

//-----------------------------------------------------------------------------
/** Get parent (desiredState) of the loaded HW state for the given area
 *  @param area hardware area name
 *  @return HwDesiredState of the named HwStateItem or Null.
 */
Core::TesterBus::HwDesiredState *HwStateIter::_getLoadedParent(const Cosmos::NameToken &area) const
{
	Core::TesterBus::HwStateItem *hItem(_getLoadedState(area));
	if (hItem) return hItem->getParent();
	return 0;
}

//-----------------------------------------------------------------------------
/** See if HwStateItem is fully loaded on the HW for iter/site selection.
 *
 * @param item to check if loaded.
 * @return bool Hw load validity.  If HwStateItem is null, always return true.
 */
bool HwStateIter::isLoadCorrupt(const Core::TesterBus::HwStateItem *item) const
{
	if (!item) return true;
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	return _stateTbl._getThreadableItemHwState(getIterId()).isLoadCorrupt(item, _myRsrc.getSites());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** Get desiredState for the current test.  
 *     Look in desiredState, if not available then return loadedStateParent.
 *     If in setup mode and desiredState is not present throw an exception as the
 *     method is used in the wrong state. (NOTE: exception mechanism needs added)
 *  @param area hardware area name
 *  @return HwDesiredState of the named HwStateItem or Null.
 */
Core::TesterBus::HwDesiredState *HwStateIter::_getCurrentDesire(const Cosmos::NameToken &area) const
{
	Core::TesterBus::HwDesiredState *dState(_getDesiredState(area));
	if (dState) return dState;
	// In future we should determine if current Thread is active in a test-template.
	//  If so, access to currentTestDesiredState with the DesiredState NULL is 
	//   an exception and indicated hwState usage prior to the area being setup.
	//   When used after a test (as in test/debug analysis tools) it is perfectly
	//   legal to use the last loadedState parent as the tests desiredState.
	bool currThreadTestActive = false;
	if (currThreadTestActive) 
		COSMOS_THROW(Cosmos::RuntimeError, 
                     ("HwStateIter:: currentStateDesireState<"+area.str()+"> used prior to desiredState definition."),"");
	return _getLoadedParent(area);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** Clear HW states of the given area
 *  @param area hardware area name (empty name == all areas).
 */
void HwStateIter::clearGlobalState(const Cosmos::NameToken &area)
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).clearGlobalState(area);
}

//-----------------------------------------------------------------------------
/** Set global state of the given area
 *  @param item hardware item to store
 */
void HwStateIter::setGlobalState(Core::TesterBus::InstrumentStorage *iStore)
{
	if (!iStore) return;
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).setGlobalState(iStore);
}

//-----------------------------------------------------------------------------
/** Get HW global state of all areas
 *  @param list InstrStorageList to return the InstrumentStorage items in
 *  @param area hardware area name (empty name == all areas).
 */
void HwStateIter::getGlobalState(Core::TesterBus::HwStateTable::InstrStorageList &list, const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).getGlobalState(list, area);
}

//-----------------------------------------------------------------------------
/** Get HW global state of the given area
 *  @param area hardware area name
 *  @return InstrumentStorage the named InstrumentStorage object or Null
 */
Core::TesterBus::InstrumentStorage *HwStateIter::_getGlobalState(const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	return _stateTbl._getThreadableItemHwState(getIterId()).getGlobalState(area);
}

//-----------------------------------------------------------------------------
void HwStateIter::display(std::ostream &ostr, bool deep, const std::string &offs, const Cosmos::NameToken &area) const
{
	Cosmos::Mutex::Lock lock(_stateTbl._getMutex());
	_stateTbl._getThreadableItemHwState(getIterId()).display(ostr, deep, offs, area);
}
