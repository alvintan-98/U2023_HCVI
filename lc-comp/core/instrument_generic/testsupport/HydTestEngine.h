/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "RegTestEngine.h"
#include "TestHydrant.h"
#include <fstream>

namespace LTXC
{
	namespace Core {
		namespace TestSupport {

			class HydTestEngine : public Cosmos::CapDriver {
				const std::string _drvName;
				const std::string &getName() { return _drvName; } 

				//------------------------------------------------------------
			public: // Made public for print interface.
				class TimeAccum {
					friend std::ostream &operator<<(std::ostream&, const TimeAccum&);
					int    _num; 
					double _sum;
					double _max;
					double _min;
				public:
					TimeAccum();
					~TimeAccum();
					void init();
					void accum(double time);
				private: // Disallow copies of any kind.
					TimeAccum(const TimeAccum&);
					TimeAccum &operator=(const TimeAccum&);
				};

				class UtilStats { // Utilization stats.
					friend std::ostream &operator<<(std::ostream&, const UtilStats&);
					Cosmos::CpuTickTime _currTime;
					double _oTime;
					double _wTime;
					double _rTime;
					double _wBytes;
					double _rBytes;
				public:
					UtilStats();
					~UtilStats();
					void init (const Cosmos::CpuTickTime&);
					void close(const Cosmos::CpuTickTime&);
					void   markStart();
					double markWrite(unsigned int bytes);
					double markRead (unsigned int bytes);

					double readBytes()  const { return _rBytes; }
					double writeBytes() const { return _wBytes; }

				private: // Disallow copies of any kind.
					UtilStats(const UtilStats&);
					UtilStats &operator=(const UtilStats&);
				};
				//------------------------------------------------------------
				class DataGetter {
				protected:
					RegTestEngine::SyncCode _syncCode;
					const TestHydrant &_hyd;
				public:
					DataGetter(const Core::TestSupport::TestHydrant &h): _hyd(h) {}
					virtual ~DataGetter() {}
					virtual unsigned int getData() =0;
					virtual void genErrSync() {} // Generate error Sync pulse.
					RegTestEngine::SyncCode &syncCode()    { return _syncCode; }
					Cosmos::ulong64 getMask()              { return _hyd.writePort().getMask(); }
					unsigned int maxMemSize()              { return _hyd.maxMemSize(); }
					const BaseHydControlReg *lfsrControl() { return _hyd.lfsrControl(); }
				private: // Disallow copies of any kind.
					DataGetter(const DataGetter&);
					DataGetter &operator=(const DataGetter&);
				};

				//------------------------------------------------------------
			private:
				class RegData {
					const RegisterObj &_myReg;
					const ResourceItem &_rItem;
					unsigned int _expVal;
				public:
					RegData(const RegisterObj &rObj, const ResourceItem &rItm):
						_myReg(rObj), _rItem(rItm), _expVal(0) {};
					~RegData() {};

					void write(Register&, unsigned int);
					bool verify(Register&, std::ostream&, bool);

				private: // Disallow copies of any kind.
					RegData(const RegData&);
					RegData &operator=(const RegData&);
				};
				typedef std::vector<RegData*> RegDataList;

				//------------------------------------------------------------
				class HydFailInfo {
					bool         _dataErr;
					int          _index;
					unsigned int _expData;
					unsigned int _actData;
				public:
					~HydFailInfo() {};
					HydFailInfo(bool f, int i, unsigned int e, unsigned int a):
						_dataErr(f), _index(i), _expData(e), _actData(a) {
					};
					HydFailInfo(const HydFailInfo &rhs):
						_dataErr(rhs._dataErr), _index(rhs._index), 
						_expData(rhs._expData), _actData(rhs._actData) {
					};
					HydFailInfo &operator=(const HydFailInfo &rhs) {
						if (this != &rhs) {
							_dataErr=rhs._dataErr; _index  =rhs._index;
							_expData=rhs._expData; _actData=rhs._actData; }
						return *this;
					};
					void print(std::ostream&) const;
				};
				typedef std::vector<HydFailInfo> HydFailTbl;

				//------------------------------------------------------------
				class RsrcItemResult {
					const ResourceItem &_rItem;
					int          *_rdBuff;
					unsigned int  _allocSize;

					unsigned int  _actWsize;
					unsigned int  _actRsize;	
					double        _rdTime;
					int           _rdErrCnt;
					HydFailTbl    _errTbl;

				public:
					RsrcItemResult(const ResourceItem&);
					~RsrcItemResult();
					void init();
					void chkBuff(unsigned int);

					const ResourceItem &getRsrcItem() const { return _rItem; }
					unsigned int getWsize() const { return _actWsize; }
					unsigned int getRsize() const { return _actRsize; }
					bool hasRdFail() const { return _rdErrCnt!=0; }

					int *accessRdBuf() { return _rdBuff; }
					void setWsize(unsigned int val) { _actWsize = val; }
					void setRsize(unsigned int val) { _actRsize = val; }
					void setRtime(double val) { _rdTime = val; }

					unsigned int verifyHydrant(int size, unsigned int baseData, int flags, DataGetter&);
					void dispWrErr(std::ostream&, int size, bool isLfsr);
					void dispRdErr(std::ostream&, int size);

				private: // Disallow copies of any kind.
					RsrcItemResult(const RsrcItemResult&);
					RsrcItemResult &operator=(const RsrcItemResult&);
				};
				typedef std::vector<RsrcItemResult*> ResultTbl;

				//------------------------------------------------------------
				class SelectedHyd {
					const TestHydrant &_myHyd;  // Hydrant to test.
					Cosmos::BitMask _rsrcList;
					unsigned int _addrSeed;
					unsigned int _reqSize;
				public:
					SelectedHyd(HWContext&, const TestHydrant&, int aSeed, int size);
					~SelectedHyd();

					Cosmos::long64          getTestKey() const;
					const TestHydrant      &getTestHyd() const { return _myHyd; }
					const Cosmos::BitMask &getRsrcList() const { return _rsrcList; }
					unsigned int           getAddrSeed() const { return _addrSeed; }
					unsigned int               getSize() const { return _reqSize; }

				private: // Disallow copies of any kind.
					SelectedHyd(const SelectedHyd&);
					SelectedHyd &operator=(const SelectedHyd&);
				};
				typedef std::vector<SelectedHyd*> SelectedList;

				//------------------------------------------------------------
				class HydTestItem {
					const TestHydrant *_testPort; // Hydrant to test.
					const RegisterObj *_syncReg;  // Reg to write to generate error Sync.
					Resource           _testRsrc; // The resources we are to test with.
					Cosmos::BitMask    _rsrcList;
					ResultTbl          _rsltTbl; // All the individual rsrcIds for readback validation.

					unsigned int _addrSeed;
					unsigned int _reqSize;
					unsigned int _wSize;
					unsigned int _allocSize;
					int         *_wrBuff;

					// Current pass information.
					unsigned int _baseData;
					int _flags;
					int _rdErrs;
					int _wrErrs;
					RegTestEngine::SyncCode _syncCode;

					TimeAccum _wTime;
					TimeAccum _rTime;

				public:
					HydTestItem(const HydTestItem&);
					HydTestItem();
					~HydTestItem();

					void accum(const SelectedHyd*);
					void init(const ResourceId&);
					void setSync(const RegisterObj*);

					const TestHydrant         &getPort() const;
					const Resource        &getTestRsrc() const { return _testRsrc; }
					const Cosmos::BitMask &getRsrcList() const { return _rsrcList; }

					void chkBuff     (unsigned int);
					void initForTest (HWContext&, unsigned int bData, int lCnt, int tFlgs, std::ostream&);
					void setAddrSeed (HWContext&, bool wflg);
					void writeHydrant(HWContext&, UtilStats&);
					void readHydrant (HWContext&, UtilStats&);
					bool checkWrite  (HWContext&);
					bool checkRead   (HWContext&);
					void rereadCheck (HWContext&, UtilStats&, std::ostream&);
					void displayWrite(std::ostream&);
					void displayRead (std::ostream&);

					void setupForTest    (HWContext&);
					void restoreAfterTest(HWContext&);

				private: // Disallow re-assignment.
					HydTestItem &operator=(const HydTestItem&);
				};
				typedef std::map<Cosmos::long64, HydTestItem> HydTestMap;

				//------------------------------------------------------------
				// HWContext is obtained from the CapContext we are part of.
				HWContext &_hwContext;
				//Resource   _testRsrc;  //  Top-level resource to test.

				std::ostream *_oStream; // Output stream.
				std::ostream *_sStream;
				std::ofstream _logFile;

				int    _testFlags;
				int    _doitCount;	// # loops to execute when test is run.
				unsigned int _runningTime;	// # desired execution time for test.
				unsigned int _logLimit; // fail log limit.

				unsigned int _failCount; // # read fails.
				int _testFailCount;  // # loops that failed.
				double _refHourMark; // Timevalue in Hours of the refTime Mark.
				double _endTime;
				double _cpuUsage;

				std::string _busNames; // Non-resource based bus's to include in selection process.
				int _updCount;
				int _bldCount;

				HydTestMap   _testMap;
				SelectedList _selectedList;
				RegDataList  _regList; // Background check registers.
				UtilStats    _utilStats;
				const RegisterObj *_errSyncReg;

				int _toTestAddrSeed;
				int _toTestDataSize;

				//----------------------------------------------------------
				const TestHydrant *_selHyd; // For info query, represents the selected hydrant.

				//----------------------------------------------------------
				Cosmos::CpuTickTime _displayTestSetup(std::ostream&);
				void _doFailFlag(bool);
				void _rebuildTables();
				void _setBackGround();
				void _clearBackGround();
				bool _checkBusStatus(std::ostream&);
				bool _verifyBackGround(std::stringstream&);
				bool _doTest(const Cosmos::CpuTickTime&, int);
				void _setTestRsrc(const Core::Resource&);

				~HydTestEngine(); // Only deletable by base-class destroy method.
			public:
				HydTestEngine(Cosmos::CapContext&);

				// Resource we are operating on.
				void setRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void setRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getRsrc(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void doBusSmash(const Cosmos::Token&, Cosmos::CapContext&);
				void clearSetup(const Cosmos::Token&, Cosmos::CapContext&);
				void getFailFlg(const Cosmos::Token&, bool&, Cosmos::CapContext&);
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
				void setAddSeed(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void setTstSize(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void setDlogFlg(const Cosmos::Token&, bool,  Cosmos::CapContext&, bool);
				void getDlogFlg(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setExitFFlg(const Cosmos::Token&, bool,  Cosmos::CapContext&, bool);
				void getExitFFlg(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setSBusNam(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSBusNam(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSHName (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSHName (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setHName  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getHName  (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void getHydType(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void getHydPSize(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getHydMSize(const Cosmos::Token&, int&, Cosmos::CapContext&);

				void setLoopCnt(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getLoopCnt(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void setRunTime(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getRunTime(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void doBusChk  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getBusChk (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);

			private: // Disallow copies of any kind.
				HydTestEngine(const HydTestEngine&);
				HydTestEngine &operator=(const HydTestEngine&);
			};

			//--------------------------------------------------------------------
			class HydTestFactory : public Cosmos::CapFactory {
			public:
				HydTestFactory();
				~HydTestFactory();

				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				HydTestEngine *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);

			private: // Disallow copies of any kind.
				HydTestFactory(const HydTestFactory&);
				HydTestFactory &operator=(const HydTestFactory&);
			};
		}
	}
}

