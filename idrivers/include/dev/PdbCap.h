#ifndef _PDB_CAP_H_
#define _PDB_CAP_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
*
*  CAP drivers for:
*    PDB
*
*/

#include "cap/worker/driver/CapFactory.h"

namespace LTXC {
  namespace DCV {
	namespace PDB {
		class PdbCapDriver;
		class PersistentDb;

		// The PDB CAP factory handles CAP commands for the Persistent data base facility
		class PdbCapFactory : public Cosmos::CapFactory 
		{
			Cosmos::CapImpl::DriverDesc _myDescription;
			LTXC::DCV::PDB::PersistentDb* m_PersistentDb;
			bool _verbose;	 // If Verbose, print message for each command executed.
			void setVerbose (const Cosmos::Token&, bool val, Cosmos::CapContext&, bool);
			
		public:
			PdbCapFactory();
			~PdbCapFactory();

			const Cosmos::CapImpl::DriverDesc &getDescription() const {return _myDescription; };
				
			PdbCapFactory *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
			PdbCapDriver  *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
			
			void doInit (Cosmos::CapContext&);
			void doReset(Cosmos::CapContext&);
			
			bool getVerbose() { return _verbose; }

		private: // Disallow any copies.
			PdbCapFactory(const PdbCapFactory&);
			PdbCapFactory &operator=(const PdbCapFactory&);
		};
		
		class PdbCapDriver : public Cosmos::CapDriver 
		{
        public:
			PdbCapDriver(PdbCapFactory& parent, LTXC::DCV::PDB::PersistentDb& pdb);
			~PdbCapDriver();
			
			PdbCapFactory &getMyFactory() const { return static_cast<PdbCapFactory&>(getParent());}

			// To set the task name for writing/reading data to/from PDB.
			void setTaskName (const Cosmos::Token&, const std::string& sVal, Cosmos::CapContext&, bool);

			// To set the task cal interval for writing data to PDB.
            void setTaskCalInt(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool);

            // Return the saved cal interval for the given slot.  Limitations:
            // this returns the cal interval for the first task found.  If
            // multiple tasks have different cal intervals, this will not
            // detect it.
            // Return value is cal interval in hours; -1 means no cal interval
            // is defined / saved in PDB.
            void GetCalIntPerSlot(const Cosmos::Token& token, int& iVal, Cosmos::CapContext& cxt);

            // Return the saved software release name (if any) for the
            // given slot.  If no release name was found, this returns the
            // empty string ("").
            // Limitations:  this returns the release name for the first task
            // found.  If multiple tasks have different release names, this will
            // not detect it.
            void getSlotReleaseName(const Cosmos::Token& token, std::string& sVal, Cosmos::CapContext& cxt);

            // Return true if any calibration task for the current slot has a
            // failure recorded in the PDB.  If all cal tasks passed, false is
            // returned.  Non-calibration task results are not considered.  A
            // calibration task is one for which the "CalInt" attribute is present
            // in the XML.
            void getCalFailStatus(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt);

            // Set flag indicating whether the task result record is for a
            // slot-to-slot cal task (for a digital instrument).
            void setSlot2SlotCalFlag(const Cosmos::Token& token, bool  bVal, Cosmos::CapContext& cxt, bool);

			// To set the slot number for writing/reading data to/from PDB.
            void setSlotNum(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool);

			// set/get pass channels list
            void setPassChnls(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &ccxt, bool);
            void getPassChnls(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &ccxt);

			// set/get fail channels list
            void setFailChnls(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &ccxt, bool);
            void getFailChnls(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &ccxt);

			// To set the date/time for requesting data from PDB.
            void setTime(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool);

			// get last run timestamp 
            void getLastRunTime(const Cosmos::Token& token, int& iVal, Cosmos::CapContext& cxt);

			// To set the date/time for data to be written to PDB.
            // By default written time is the time returned by time() system function;
            // If iVal is 0, the default will be applied.
            void setWriteTime(const Cosmos::Token& token, int iVal, Cosmos::CapContext& cxt, bool);

			// write results to PDB
            void WriteResults(const Cosmos::Token&, Cosmos::CapContext&);

			// read results from PDB
            void ReadResults(const Cosmos::Token&, Cosmos::CapContext&);

			// Clear (remove) all data from the PDB for a given task name and slot.
			void clearResults(const Cosmos::Token&, Cosmos::CapContext&);

			void LoadPdb(const Cosmos::Token&, Cosmos::CapContext&);

			void getLoadPdbDone(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt);

			void SavePdb(const Cosmos::Token&, Cosmos::CapContext&);

			void getSavePdbDone(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt);

			void checkCalExpired(const Cosmos::Token&, Cosmos::CapContext&);

            void getCalExpiredStatus(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt);

            // Return a bool indicating if system slot-to-slot cal is valid
            // (i.e. all digital slots were calibrated in the same run).
            void getSlot2SlotCalStatus(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt);

            void setSelectedSlots(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &arr, int offs, int size, Cosmos::CapContext&, bool vflg); 

		private: // Disallow copies of any kind.
			PdbCapDriver(const PdbCapDriver&);
			PdbCapDriver &operator=(const PdbCapDriver&);

        protected:
			LTXC::DCV::PDB::PersistentDb& m_pdb;

            std::string m_strTask;

			int m_iTaskCalInt;
			bool m_bTaskSlotCalFlag;

			int m_iSlot;

			time_t m_time;

			time_t m_wrTime;

			std::string m_strPassChnls;

			std::string m_strFailChnls;

			time_t m_tLastRun;

			bool m_slotsloaded;

			LTXC::Cosmos::ArrayOfInt m_selectedSlots;

			bool m_calExpired;
		};
	} // namespace PDB
  } // namespace DCV
} // namespace LTXC

#endif // _PDB_CAP_H_

