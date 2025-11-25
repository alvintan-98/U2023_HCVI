/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Common History eeprom interface
 *  Owns the data management of Instrument History information in an eeprom
 *  History is stored in a XML flat-list style where new data is appended.
 *  Only clearHistoryRecords has erase and update capability.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/token/Token.h"
#include <iostream>
#include <vector>
#include <map>

namespace LTXC
{
	namespace Core {
		class HWContext;
		class Eeprom;
		class ConfigUpdater;

		class InstrumentHistory {
		public:
			InstrumentHistory(Eeprom *eeprom);
			virtual ~InstrumentHistory();

			static InstrumentHistory &getNullHistory();	// Returns a null object.

			class HistoryRecord {
				friend std::ostream &operator<<(std::ostream&, const HistoryRecord&);
			public:
				HistoryRecord(const Cosmos::Token &typ, const std::string &msg);
				HistoryRecord(const HistoryRecord&);
				~HistoryRecord();

				static const HistoryRecord &getNullRecord();

				bool isValid() const { return !_type.getName().empty(); }

				unsigned int              getId() const { return _id; }
				const std::string      &getDate() const { return _date; }
				const Cosmos::KeyToken &getType() const { return _type; }
				const std::string   &getMessage() const { return _message; }
				void  formatRecord(std::ostream&) const;
				std::string getRaw() const;

				// For checking record uniqueness
				bool operator==(const HistoryRecord&) const;
				// Allows records to be sorted (or used in a std::set).
				bool operator<(const HistoryRecord&) const;

			private:
				friend class InstrumentHistory;
				HistoryRecord(const Cosmos::Token&, const std::string &m, 
							  const std::string &d, unsigned int id);

				// Id and time are set when addRecord is called.
				unsigned int _id;    // Id is a sequential count, never reseting to 0.
				std::string  _date;  // Time of addRecord, YMDHM format.
				std::string  _message;
				const Cosmos::KeyToken &_type;

				// Disallow equivalence.
				HistoryRecord &operator=(const HistoryRecord&);
			};
			typedef std::vector<const HistoryRecord*> HistoryList;
			// History is only read on request, which will occur on the first 
			//  addRecord to determine the recordId of new records as they are added.
			const HistoryList &getHistory(HWContext&);
			unsigned int getLastRecordId(HWContext&);

			typedef std::map<Cosmos::KeyToken::Index,HistoryList> TypeMap;
			const TypeMap &getTypeMap(HWContext&);

			void displayBoardHistory(HWContext&, std::ostream&);
			void addRecord(HWContext&, const HistoryRecord&);

			const HistoryRecord *findRecord(HWContext&, unsigned int);

			// Return remaining storage space, and storageSize if requested
			unsigned int remainingSpace(HWContext&, unsigned int *storageSize=0);

			void clearHistoryRecords(HWContext&, const Cosmos::ConstArrayOfInt&);

		private:
			unsigned int readHistory(HWContext&, unsigned int startAddr);

			Eeprom *_eeprom;

			Cosmos::Mutex _mutex;

			HistoryList _history; // The full list of history records.
			TypeMap     _typeMap; // Type map references into the _history table
			bool       _fullRead; // Indicator that full history has been read.
			int        _nextAddr; // Address of next available record in eeprom.

			//! Assignment operator is explictly disallowed.
			InstrumentHistory(const InstrumentHistory &rhs);
			InstrumentHistory& operator=(const InstrumentHistory& rhs);
		};
	}
}

