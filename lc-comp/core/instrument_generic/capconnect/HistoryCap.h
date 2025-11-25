/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    InstrGeneric.History
 *
*/

#pragma once

#include "instrument_generic/generic/InstrumentHistory.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			class InstrHistoryCap : public Cosmos::CapDriver {
				InstrumentHistory &_iHist;
				unsigned int _selectId;
				std::string  _selectType;
				~InstrHistoryCap(); // Only deletable by baseClass destroy method.

				InstrHistoryCap(InstrumentHistory&);
				//----------------------------------------------------

				void getPath(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getStrSpace(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getRemSpace(const Cosmos::Token&, int&, Cosmos::CapContext&);

				// Indexing methods.
				void selectId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void getIds  (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void selectType(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getTypes(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getRecs (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				void getRec (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getNumRecs (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getFirstId (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getLastId  (const Cosmos::Token&, int&, Cosmos::CapContext&);

				const Cosmos::CapRoute::Node *getRecord(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getLast(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void addRecord (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				void clearIds(const Cosmos::Token&, const Cosmos::ConstArrayOfInt&, int,int, Cosmos::CapContext&, bool);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrHistoryCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, InstrumentHistory&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				InstrHistoryCap(const InstrHistoryCap&);
				InstrHistoryCap &operator=(const InstrHistoryCap&);
			};

			//--------------------------------------------------------------------------
			class HistoryRecordCap : public Cosmos::CapDriver {
				const InstrumentHistory::HistoryRecord &_hRec;
				~HistoryRecordCap(); // Only deletable by baseClass destroy method.

				HistoryRecordCap(const InstrumentHistory::HistoryRecord&);
				//----------------------------------------------------

				void getId  (const Cosmos::Token&,         int&, Cosmos::CapContext&);
				void getDate(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getType(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getMsg (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getRaw (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					HistoryRecordCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const InstrumentHistory::HistoryRecord&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				HistoryRecordCap(const HistoryRecordCap&);
				HistoryRecordCap &operator=(const HistoryRecordCap&);
			};
		}}
	}
}
