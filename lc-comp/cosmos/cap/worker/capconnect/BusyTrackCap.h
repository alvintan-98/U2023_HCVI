/*************************************************************************\    
* (c) Copyright 2012-2012 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * CapImpl::BusyTracker.
 *
 *   Provides Cap wrapper to the Cosmos::BusyTracker so the busy activity
 *     can be made visible where needed, as in FPGA / Flash programming.
 *
*/

#pragma once

#include "BusyTracker.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Cosmos { namespace CapConnect { // Methods to allow correct DllMain initialization order.

		class TrackerDataCap : public Cosmos::CapDriver {
			const Cosmos::BusyTracker::Data *_data;

			~TrackerDataCap();  // Only deletable by baseClass destroy method.

			TrackerDataCap(const Cosmos::BusyTracker::Data&);
			void update(const Cosmos::BusyTracker::Data&);

			//-----------------------------------------------------------------------------
			void getName    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getExecTime(const Cosmos::Token&, double&,      Cosmos::CapContext&);
			void getExpDur  (const Cosmos::Token&, double&,      Cosmos::CapContext&);
			void getNumSteps(const Cosmos::Token&, int&,         Cosmos::CapContext&);
			void getThreadId(const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
			void getStepName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getCurrStep(const Cosmos::Token&, int&,         Cosmos::CapContext&);
			void getActCount(const Cosmos::Token&, int&,         Cosmos::CapContext&);
			void getDisplay (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			// DoDisplay outputs to std::cout.
			void doDisplay  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

		public:
			//----------------------------------------------------
			// All access is thru registered cap interface which is
			//  managed by our Factory which is only object with access.
			class Factory : public Cosmos::CapFactory {
			public:
				Factory(); // Only supported as singleton, exception otherwise.
				~Factory();
				
				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				TrackerDataCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
				static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Cosmos::BusyTracker::Data&);
				
				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);
				
			private: // Disallow any copies.
				Factory(const Factory&);
				Factory &operator=(const Factory&);
			};
			
		private: // Disallow any copies.
			TrackerDataCap(const TrackerDataCap&);
			TrackerDataCap &operator=(const TrackerDataCap&);
		};
		
		class TrackerTblCap : public Cosmos::CapDriver {
			const Cosmos::BusyTracker::DataTable *_dataTbl;
			bool _actData;
			int _index;

			~TrackerTblCap();  // Only deletable by baseClass destroy method.
			
			TrackerTblCap(const Cosmos::BusyTracker::DataTable&, bool isAct);
			void update(const Cosmos::BusyTracker::DataTable&, bool isAct);
			
			//-----------------------------------------------------------------------------
			void getNumItems(const Cosmos::Token&, int&, Cosmos::CapContext&);
			void setIndex   (const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
			void getIndex   (const Cosmos::Token&, int&, Cosmos::CapContext&);
			
			void getData    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			const Cosmos::CapRoute::Node *getData(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
			
			void _doDisplay(std::ostream&);
			void getDisplay (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			// DoDisplay outputs to std::cout.
			void doDisplay  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			
		public:
			//----------------------------------------------------
			// All access is thru registered cap interface which is
			//  managed by our Factory which is only object with access.
			class Factory : public Cosmos::CapFactory {
			public:
				Factory(); // Only supported as singleton, exception otherwise.
				~Factory();
				
				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				TrackerTblCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
				static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, 
														   const Cosmos::BusyTracker::DataTable&, bool isAct);
				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);
				
			private: // Disallow any copies.
				Factory(const Factory&);
				Factory &operator=(const Factory&);
			};
			
		private: // Disallow any copies.
			TrackerTblCap(const TrackerTblCap&);
			TrackerTblCap &operator=(const TrackerTblCap&);
		};
			
		class BusyTrackerCap : public Cosmos::CapDriver {
			Cosmos::CpuTickTime _lastUpdate;
			double              _refreshRate;
			
			int _numActive;
			Cosmos::BusyTracker::Data _summary;
			Cosmos::BusyTracker::Data _maxDuration;
			Cosmos::BusyTracker::Data _maxRemaining;
			Cosmos::BusyTracker::Data _maxOverage;
			Cosmos::BusyTracker::DataTable _activeDetail;
			Cosmos::BusyTracker::DataTable _completedDetail;
			
			~BusyTrackerCap();  // Only deletable by baseClass destroy method.
			
			BusyTrackerCap();
			void updateData(bool);

			//-----------------------------------------------------------------------------
			void doRefresh   (const Cosmos::Token&, Cosmos::CapContext&);
			void doRefresh   (const Cosmos::Token&, bool&,  Cosmos::CapContext&);
			void setRefresh  (const Cosmos::Token&, double, Cosmos::CapContext&, bool);
			void getRefresh  (const Cosmos::Token&, double&, Cosmos::CapContext&);
			
			void getSummName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getLastTask (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getNumActive(const Cosmos::Token&, int&,         Cosmos::CapContext&);
			void getActCount (const Cosmos::Token&, int&,         Cosmos::CapContext&);
			void getExecTime (const Cosmos::Token&, double&,      Cosmos::CapContext&);
			void getMaxRemain(const Cosmos::Token&, double&,      Cosmos::CapContext&);
			void getMaxOver  (const Cosmos::Token&, double&,      Cosmos::CapContext&);
			
			void _doDisplay(std::ostream&);
			void getDisplay (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			// DoDisplay outputs to std::cout.
			void doDisplay  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			
			// Info on individual items:
			void dispMaxDur  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void dispMaxRem  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void dispMaxOver (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			
			const Cosmos::CapRoute::Node *getMaxDur (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
			const Cosmos::CapRoute::Node *getMaxRem (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
			const Cosmos::CapRoute::Node *getMaxOver(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
			const Cosmos::CapRoute::Node *getActDet (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
			const Cosmos::CapRoute::Node *getCompltd(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
			
		public:
			//----------------------------------------------------
			// All access is thru registered cap interface which is
			//  managed by our Factory which is only object with access.
			class Factory : public Cosmos::CapFactory {
				void getSumm(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void setSess(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void clrSess(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSessions(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
			public:
				Factory(); // Only supported as singleton, exception otherwise.
				~Factory();

				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				BusyTrackerCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
				Factory       *factoryTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

				// Called when process goes busy / non-busy.
				static void reportToSessionLeader(bool isActive);
				
				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);
				
			private: // Disallow any copies.
				Factory(const Factory&);
				Factory &operator=(const Factory&);
			};
			static void Initialize();

		private: // Disallow any copies.
			BusyTrackerCap(const BusyTrackerCap&);
			BusyTrackerCap &operator=(const BusyTrackerCap&);
		};
	}
	}
}
