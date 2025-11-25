/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Dynamic JTagAccess object used for to read/write to a JTag device chain. 
 *   ** Upon construction the JTagMaster lock is acquired.
 *   
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/thread_support/Mutex.h"

namespace LTXC
{
	namespace Core {
		class HWContext;
		class JTagPort;
		class JTagDevBase;
		class JTagMaster;
		typedef std::vector<JTagDevBase*> JTagDeviceList;

		class JTagAccess {
		public:
			typedef std::basic_string <unsigned char> DataString;

			typedef enum {
				Reset     = 0, Idle      = 1,
				DRSelect  = 2, DRCapture = 3, DRShift = 4, DRExit1 = 5, DRPause = 6, DRExit2 = 7, DRUpdate = 8, 
				IRSelect  = 9, IRCapture =10, IRShift =11, IRExit1 =12, IRPause =13, IRExit2 =14, IRUpdate = 15,
				MaxState  =16
			} State;
			static const char* getStateName(State);

			typedef enum { Hir, Hdr, Tir, Tdr } PadType;

			//------------------------------------------------------
			class JTagData {
			public:
				JTagData() {}
				virtual ~JTagData() {}
				virtual int      numBits() const { return 0; }
				virtual State   endState() const { return Idle; }
				virtual bool   hasWrData() const { return false; }
				virtual bool hasRdExpect() const { return false; }
				virtual bool  hasExpMask() const { return false; }
				virtual bool    hasBurst() const { return burstImage().size()>0; }
				virtual const Cosmos::ConstArrayOfInt &burstImage() const; // Default is null array.
				virtual void buildImage(Cosmos::ConstArrayOfInt&) const;

				struct Expect {
					unsigned char val;
					unsigned char msk;
					Expect(unsigned char v, unsigned char m): val(v), msk(m) {}
					unsigned char diff(unsigned char dat) const { return (dat ^ val) & msk; }
					bool  ok(unsigned char dat) const { return diff(dat) == 0; }
					bool err(unsigned char dat) const { return !ok(dat); }
				};
				virtual const Expect expData(int byteIndex) const { return Expect(0,0); }

				// Non valid wrData is always returned as 0xff.
				virtual unsigned char wrData(int byteIndex) const { return 0xff; }

			private: // Disallow copies of any kind.
				JTagData(const JTagData&);
				JTagData &operator=(const JTagData&);
			};

			JTagAccess(HWContext&, JTagDeviceList&);
			virtual ~JTagAccess();

			void initRdStatus();
			void updateDeviceIStat();

			void setFrequency(double freq);
			void setPadding(PadType who, const JTagData&);
			typedef enum { NumClks, MicroSec } ClkType;
			void genClk    (int num, ClkType ctype=NumClks, int frequency = 1000000);
			void gotoState (State);
			unsigned int accessInstReg(const JTagData&, bool chkOnly =true, unsigned int lineNum = 0);
			unsigned int accessDataReg(const JTagData&, bool chkOnly =true, unsigned int lineNum = 0);

			State getCurrState() const { return _currState; }
			int getPadBits(PadType who) const;
			void logScanData(std::ostream&, const JTagData&,
							 const std::string &name, std::string offs = "");

			bool        getDevRdStatus(JTagDevBase&, bool clear =true);
			DataString &getDevRdData  (JTagDevBase&);
			bool logDevRdError (std::ostream&, JTagDevBase&, std::string offs="") const;
			bool logDevRdErrors(std::ostream&, std::string offs="") const;

			int getClksPerMicroSec() const { return _clksPerMicroSec; };
			const JTagMaster& getMaster() const { return _master; }
			HWContext &getHWContext() const     { return _hwcontext; }

		private:

			class ErrItem { 
			public:
				ErrItem(int lineNum, int instrReg, int badBit);
				ErrItem(const ErrItem &);
				ErrItem &operator=(const ErrItem &);
				~ErrItem() {}

				void log(std::ostream&, int iSize) const;

			private:
				unsigned int _lNum;
				unsigned int _iReg;
				unsigned int _bBit;
			};
			typedef std::vector <ErrItem> ErrLog;
				
			class ReadData { 
			public:
				ReadData();
				ReadData(const ReadData &);
				ReadData &operator=(const ReadData &);
				~ReadData() {}

				std::string &getName()          { return _name; }
				int          getBadByte() const { return _bByte; }
				bool         isFail()     const { return _bByte >= 0; }
				bool         hasFail()    const { return !_errLog.empty(); }

				DataString  &getData() { return _data; }
				bool logRdDataErr(std::ostream&, const JTagDevBase&, 
								  int iSize, const std::string &offs) const;
				void setFail(int lineNum, int instrReg, int badBit);
				void clearLog();
				void clear();

			private:
				DataString   _data;
				std::string  _name;
				int          _bByte;
				ErrLog       _errLog;
			};
			typedef std::map<JTagDevBase*,ReadData> DataTbl;

			unsigned int _checkRdData(int nBits, bool chkOnly, JTagData::Expect,
									  int bitCnt, unsigned int lineNum);
				
			HWContext  &_hwcontext;
			JTagDeviceList &_devList;
			JTagPort   &_port;
			JTagMaster &_master;
			Cosmos::Mutex::Lock _accessLock;

			int          _clksPerMicroSec;
			State        _currState;
			unsigned int _currInstr;
			unsigned int _instrSize;
			DataTbl      _dataTbl;

			// Disallow copies of any kind.
			JTagAccess(const JTagAccess&);
			JTagAccess &operator=(const JTagAccess&);
		};
	}
}

