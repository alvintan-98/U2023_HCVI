/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * This is a Ita version of the RegTest register test engine.
 *  It was brought in as an ITA support mechansim because it is
 *  used to validate general register access mechanics,
 *  related to multi-thread/site/resource/participate
 *  handling including resource/participate logic operations.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "cosmlib/time/CpuTickTime.h"
#include "cap/worker/driver/CapFactory.h"
#include "RegisterObj.h"
#include <fstream>

namespace LTXC
{
	namespace Core {
		namespace TestSupport {

			class RegTestEngine : public Cosmos::CapDriver {
			public:
				class SyncCode {
					friend std::ostream &operator<<(std::ostream&, SyncCode&);
					unsigned int _code;
				public:
					~SyncCode();
					SyncCode();
					SyncCode(const SyncCode&);
					SyncCode &operator=(const SyncCode&);
					void clear();
					unsigned int activate();
					unsigned int value() const;
				};

			private:
				const std::string _drvName;
				const std::string &getName() { return _drvName; } 

				//------------------------------------------------------------
				class TimeAccum {
					int    num; 
					double sum;
					double min;
					double max;
				public:
					TimeAccum() { init(); }
					~TimeAccum() {}
					void init() {
						num = 0; max = 0; min = 100e24; sum = 0; }
					void accum(double time) {
						sum+= time; ++num;
						if (time > max) max = time;
						if (time > min) min = time; }
					std::string print() const;

				private: // Disallow copies of any kind.
					TimeAccum(const TimeAccum&);
					TimeAccum &operator=(const TimeAccum&);
				};

				//------------------------------------------------------------
				class RegTestGroup;
				class RegTestItem {
					RegTestGroup &_parGroup;
					const ResourceItem &_rItem;
					const ResourceId *_self;

					Resource _wRsrc;
					Resource _rRsrc;
					Cosmos::ulong64 _writeVal;
					Cosmos::ulong64 _readVal;
					Cosmos::ulong64 _expect;

					enum {
						FailedMark   = 0x8000,
						PattTested   = 0x0001,
						PartTested   = 0x0002
					};
					int _flags;

				public:
					RegTestItem(RegTestGroup&, const ResourceItem&);
					~RegTestItem();

					Cosmos::long64 getSelfKey() const;
					Cosmos::long64 getPairKey() const;

					const RegisterObj &getRegObj() const;
					RegTestGroup  &getRegGroup() const { return _parGroup; }
					const ResourceItem &getRsrcItem() const { return _rItem; }

					void markPattTested()   { _flags |= PattTested; }
					void markPartTested()   { _flags |= PartTested; }
					bool pattTested() const { return (_flags & PattTested) != 0; }
					bool partTested() const { return (_flags & PartTested) != 0; }
					bool failed()     const { return (_flags & FailedMark) != 0; }

					void initForTest(int flg, const ResourceId*);

					void write (Register&, Cosmos::ulong64);
					bool verify(Register&);
					bool needsUpd (const Resource&);
					void writeUpd (const Resource&, Cosmos::ulong64);
					bool verifyUpd(const Resource&, Cosmos::ulong64);

					void setExpect(Cosmos::ulong64);
					Cosmos::ulong64 getExpect() const { return _expect; }
					void updExpect() { _expect = _readVal; }

					std::ostream &printBusId(std::ostream &str, const Resource&) const;
					std::ostream &printWr(std::ostream &str) const;
					std::ostream &printRd(std::ostream &str) const;
					std::ostream &print(std::ostream &str) const;

				private: // Disallow copies of any kind.
					RegTestItem(const RegTestItem&);
					RegTestItem &operator=(const RegTestItem&);
				};
				typedef std::vector<RegTestItem*> RegItemList;

				//------------------------------------------------------------
				class SelectedReg {
					const RegisterObj &_myReg;
					Cosmos::BitMask _rsrcList;
				public:
					SelectedReg(HWContext&, const RegisterObj &parent);
					~SelectedReg();

					const RegisterObj       &getRegObj() const { return _myReg; }
					const Cosmos::BitMask &getRsrcList() const { return _rsrcList; }

				private: // Disallow reassignment.
					SelectedReg(const SelectedReg&);
					SelectedReg &operator=(const SelectedReg&);
				};
				typedef std::vector<SelectedReg*> SelectedList;

				//------------------------------------------------------------
				class RegTestGroup {
					const RegisterObj *_myReg;
					Resource           _testRsrc;
					Cosmos::BitMask    _rsrcList;
					RegItemList        _itemList;

				public:
					RegTestGroup(const RegTestGroup&);
					RegTestGroup();
					~RegTestGroup();

					void accum(const SelectedReg*);
					void init(const ResourceId&);

					const RegisterObj       &getRegObj() const;
					const Resource        &getTestRsrc() const { return _testRsrc; }
					const Cosmos::BitMask &getRsrcList() const { return _rsrcList; }
					const RegItemList    &getTestItems() const { return _itemList;  }

					void write (const Resource&, Register&, Cosmos::ulong64);
					bool verify(const Resource&, Register&);
					std::ostream &print(std::ostream &str) const;

					void initForTest(HWContext&) const;
					void restoreAfterTest(HWContext&) const;

				private: // Disallow reassignment.
					RegTestGroup &operator=(const RegTestGroup&);
				};
				typedef std::map<const RegisterObj*, RegTestGroup> RegGroupMap;

				//------------------------------------------------------------
				typedef std::set<std::pair<Cosmos::long64,Cosmos::long64> > PairTbl;
				typedef std::map<Cosmos::long64, RegTestItem*> RegItemMap;
				typedef std::map<const ResourceItem*, const ResourceId*> SelfPartMap;
				typedef std::map<Cosmos::BitMask,     const ResourceId*> GroupPartMap;

				//------------------------------------------------------------
				// HWContext is obtained from the CapContext we are part of.
				HWContext &_hwContext;
				//Resource   _testRsrc;  //  Top-level resource to test.

				std::ostream *_oStream; // Output stream.
				std::ostream *_sStream;
				std::ofstream _logFile;
					
				int  _testFlags;	// Testmode flags.
				int  _doitCount;	// # loops to execute when test is run.
				unsigned int  _runningTime;	//  desired execution time for test.
				unsigned int  _logLimit; // fail log limit.

				unsigned int _wrCount;   // # registers written.
				unsigned int _rdCount;   // # rsrcs read.
				unsigned int _failCount; // # read fails.
				int _testFailCount;  // # loops that failed.
				double _refHourMark; // Timevalue in Hours of the refTime Mark.
				double _endTime;
				double _cpuUsage; // CPU usage time for thread. Linux 2.6.26 and later.

				std::string _needHeader;

				// Register Group list contains the registers to be tested.
				//  Selected registers are added to this list.
				//  Then the regTest contents are setup for execution.
				int _regTypes;
				int _excludeTypes;
				std::string _busNames; // Non-resource based bus's to include in selection process.
				SelectedList _selectedList;
				int _updCount;
				int _bldCount;

				RegGroupMap  _groupMap;
				PairTbl      _pairTbl;
				RegItemMap   _regMap;
				SelfPartMap  _selfPartMap;
				GroupPartMap _groupPartMap;

				int _numInstrs;
				int _numFuncs;
				int _numRsrcs;

				const RegisterObj *_errSync; // Error Sync register for test.

				//----------------------------------------------------------
				const RegisterObj *_selReg; // For Register info query, represents the selected register.

				//----------------------------------------------------------
				void _rebuildTables();
				Cosmos::CpuTickTime _displaySetupInfo(std::ostream&);
				//----------------------------------------------------------
				void _pauseIfFailed(bool fflg);
				bool _doDlog(bool failed, Cosmos::ulong64 expect, SyncCode&);
				std::ostream &_printHeader();
				//----------------------------------------------------------
				bool _writeAndVerifyData(RegTestItem *r1, Cosmos::ulong64 d1,
										 RegTestItem *r2, Cosmos::ulong64 d2);
				bool _regFill_1s_Pattern(RegTestItem *r1, RegTestItem *r2);
				bool _regFill_0s_Pattern(RegTestItem *r1, RegTestItem *r2);

				bool _checkForXtalk(const std::string &name, RegTestItem *r1, RegTestItem *r2, bool pwrite);
				bool _groupRead(const RegisterObj&, const Resource&,
								const std::string&, const Cosmos::ulong64, RegTestItem*);

				bool _doRandomFill();
				bool _testRegPattern();
				bool _testParticipateSelf();
				bool _testParticipateOthers();
				bool _testParticipateWireOrRead();

				void _dispTables(std::ostream&);
				bool _checkBusStatus(std::ostream&);
				bool _doTest(const Cosmos::CpuTickTime&);
				void _setTestRsrc(const Resource&);

				~RegTestEngine(); // Only deletable by base-class destroy method.
			public:
				RegTestEngine(Cosmos::CapContext&);

				// Resource we are operating on.
				void setRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void setRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getRsrc(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void doRegTest (const Cosmos::Token&, Cosmos::CapContext&);
				void clearSetup(const Cosmos::Token&, Cosmos::CapContext&);
				void getFailFlg(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setDlogFlg(const Cosmos::Token&, bool,  Cosmos::CapContext&, bool);
				void getDlogFlg(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setExitFFlg(const Cosmos::Token&, bool,  Cosmos::CapContext&, bool);
				void getExitFFlg(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setLLim   (const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getLLim   (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getFailCnt(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getStrtHr (const Cosmos::Token&, double&, Cosmos::CapContext&);
				void getEndTime(const Cosmos::Token&, double&, Cosmos::CapContext&);
				void getCpuUsed(const Cosmos::Token&, double&, Cosmos::CapContext&);
				void getRdBytes(const Cosmos::Token&, double&, Cosmos::CapContext&);
				void getWrBytes(const Cosmos::Token&, double&, Cosmos::CapContext&);
				void setRandSd (const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void setOutput (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getRsltLog(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setTFlags (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getTFlags (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setDispTbl(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDispTbl(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSRType (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSRType (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSEType (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSEType (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSMods  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSMods  (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSRName (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSRName (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSBusNam(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSBusNam(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setLoopCnt(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getLoopCnt(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void setRunTime(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getRunTime(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void doBusChk  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getBusChk (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);

				void setRegOName   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getRegOName   (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void getRegTFlags  (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void getRegPartName(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);

			private: // Disallow copies of any kind.
				RegTestEngine(const RegTestEngine&);
				RegTestEngine &operator=(const RegTestEngine&);
			};

			//--------------------------------------------------------------------
			class RegTestFactory : public Cosmos::CapFactory {
			public:
				RegTestFactory();
				~RegTestFactory();

				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				RegTestEngine *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);

				// Random number system for usage across threads.
				//  Assures unique values per threads.
				//  With given start seed, is not repeatable with random thread access order 
				static Cosmos::ulong64 randomData();
				static void randomSeed(Cosmos::ulong64 val);
				static bool endTest();
				static void setEndTest(bool val); 

			private: // Disallow copies of any kind.
				RegTestFactory(const RegTestFactory&);
				RegTestFactory &operator=(const RegTestFactory&);
			};
		}
	}
}
