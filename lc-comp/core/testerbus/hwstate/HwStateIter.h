#pragma once
/*************************************************************************\
* (c) Copyright 2002-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// WAF- Brought over from XTOS/Sapphire.
// See HWStateTable.h for top-level definition.
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/GroupMapRsrcIter.h"
#include "HwStateTable.h"

//-----------------------------------------------------------------------------
// class for ResourceObject iteration by SlotTable item (Instrument Threadable groups).
//  This is a resource Type iterator, but is owned/created by the slotTable for it's usage.  
//-----------------------------------------------------------------------------
namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class HwStateIter : public Core::GroupMapRsrcIter {

				HwStateTable &_stateTbl;

				InstrumentStorage *_getGlobalState(const Cosmos::NameToken &area) const;
				HwDesiredState  *_getCurrentDesire(const Cosmos::NameToken &area) const;
				HwDesiredState   *_getDesiredState(const Cosmos::NameToken &area) const;
				HwDesiredState   *_getLoadedParent(const Cosmos::NameToken &area) const;
				HwStateItem       *_getLoadedState(const Cosmos::NameToken &area) const;

			public:
				~HwStateIter() {};

				HwStateIter(const Core::Resource &pRsrc);
				HwStateIter(const HwStateIter &rhs);

				HwStateIter &operator=(const HwStateIter &rhs)
					{ *((Core::GroupMapRsrcIter *) this) = rhs; return *this; }

				//------------------------------------------------------
				// Main access methods for getting state/storage items.
				template <class T> T *currentTestDesiredState() {
					return static_cast<T*>(_getCurrentDesire(T::getLookupKey()));
				}
				template <class T> T *desiredState() {
					return static_cast<T*>(_getDesiredState(T::getLookupKey()));
				}
				template <class T> T *loadedStateParent() {
					return static_cast<T*>(_getLoadedParent(T::getLookupKey()));
				}
				template <class T> T *loadedState() {
					return static_cast<T*>(_getLoadedState(T::getLookupKey()));
				}
				template <class T> T *globalState() {
					return static_cast<T*>(_getGlobalState(T::getLookupKey()));
				}
				//------------------------------------------------------

				HwStateTable::EntryState getStateCode(const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;
				HwStateTable::EntryState getStateCode(const HwDesiredState*   ) const;

				void clearDesiredState(const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken());
				void setDesiredState(HwDesiredState *item, HwStateTable::EntryState=HwStateTable::Used);
				void getDesiredState(HwStateTable::HwDesiredList &itemList, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;

				bool isLoadCorrupt(const HwStateItem *item) const; // See if item is fully loaded on the HW for iter/site selection.

				// Rem loaded states are usually hwImages derived from the desiredState for the current context.
				//  We only support returning the base HwStateItem type.  The user needs to determine the correct handling.
				void corruptLoadedState(const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken());
				void setLoadedState(HwStateItem *item);
				void getLoadedState(HwStateTable::HwStateList &itemList, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;

				void clearGlobalState(const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken());
				void setGlobalState(InstrumentStorage *iStore);
				void getGlobalState(HwStateTable::InstrStorageList &list, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;

				void display(std::ostream&, bool deep=false, const std::string &offs="",
							 const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;
			};
		}
	}
}
