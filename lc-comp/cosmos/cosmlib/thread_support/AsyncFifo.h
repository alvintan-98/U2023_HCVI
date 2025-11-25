/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 * This file contains: a AsyncFifo for data communication between threads.
 * @class LTXC::Cosmos::AsyncFifo
 *
 * This template provides an Asyncronous Fifo Class of a fixed size containing 
 *  a fixed object type, similar in function to a Hardware fifo.  The fifo is 
 *  intended for asyncrounous uni-directional data flow between two threads.
 *  Just as async-fifo's are used in hardware for interupt driven data-flow.
 *
 *  The data producer only ever pushing data into the Fifo, with no need for
 *   error handling.  The Fifo class itself will keep track of overflow 
 *   conditions, over-writting the new data ontop of the old.
 *
 *  The data consumer pops data from the Fifo.  Data can also be unpop back on
 *   the Fifo.  It is the responsibility of the data consumer to keep up with
 *   the fifo to prevent overflow conditions.  The consumer can do this by 
 *   popping data from the fifo, or by flushing the fifo periodically.  
 *
 *  NOTE:: In a overflow condition, unpop data is lost, as push has priority.
 *  NOTE:: With the flush operation, all current fifo data is lost.
 *
 * @par
 * <B>Example usage:</B>
 * @verbatim
 * typedef AsyncFifo<1024, unsigned _int64> SmFifo;
 * @endverbatim
 *
 * @sa LTXC::Cosmos::Mutex
 */
/*
Acknowledgments: Copied from XTOS system SW, converting to MutexCondition which handles OS differences.
*/

#include <vector>
#include "Mutex.h"

namespace LTXC
{
	namespace Cosmos
	{
		//! TEMPLATE CLASS AsyncFifo.  A fixed size thread safe fifo of values
		template<int _Size, typename _VType> class AsyncFifo {	
			typedef AsyncFifo<_Size, _VType> _AFifoType;
		public:
			AsyncFifo() : _mutexCond(__FILE__), 
				_errFlg(false), _used(0), _in(-1), _out(0) {
			}

			virtual ~AsyncFifo() {
			}

			/* Thread protected methods. */
			void push (const _VType &val) {
				Mutex::Lock myLock(_mutexCond);
				_used++;
				if (++_in >= _Size) _in = 0;

				if (_used > _Size) { // Overflow detected.
					_errFlg = 1;
					_used   = _Size;
					if (++_out >= _Size) _out = 0;
				}
				_Fifo[_in] = val;

				_mutexCond.signal(); // Wakeup other end, data is available.
			}

			void unpop(const _VType &val) {
				Mutex::Lock myLock(_mutexCond);
				_used++;
				if (--_out < 0) _out = _Size-1;

				if (_used > _Size) { // Overflow detected, loose value.
					_errFlg = 1;
					_used   = _Size;
					if (++_out >= _Size) _out = 0;
				}
				else _Fifo[_out] = val;

				_mutexCond.signal(); // Wakeup other end, data is available.
			}

			bool pop(_VType *val) {
				Mutex::Lock myLock(_mutexCond);

				if (_used <= 0)
					return (0);

				*val = _Fifo[_out];
				_used--;
				if (++_out >= _Size)
					_out = 0;

				return (1);
			}

			int pop(std::vector<_VType> &tbl, int num) {
				Mutex::Lock myLock(_mutexCond);

				if ((_used <= 0) || (num <= 0))
					return (0);

				int i = 0;
				for(; ((_used > 0) && (--num >= 0)); ++i, --_used) {
					tbl.push_back(_Fifo[_out]);
					if (++_out >= _Size)
						_out = 0;
				}

				return (i);
			}

			bool peek(_VType *val) { // Return top Item, but do not pop off fifo.
				Mutex::Lock myLock(_mutexCond);

				if (_used <= 0)
					return (0);

				*val = _Fifo[_out];
				return (1);
			}

			bool popWait(_VType *val, int ms_timeout) { 
				if (pop(val)) return(1);
				waitForData(ms_timeout);
				return (pop(val));
			}

			bool popWait(std::vector<_VType> &tbl, int numVals, int ms_timeout) { 
				int toRead = numVals;
				while((toRead -= pop(tbl, toRead))>0)
					if (!waitForData(ms_timeout)) break;
				return toRead == 0; // Return Ok (true) if all requested items read.
			}

			int popReady(std::vector<_VType> &tbl, int ms_timeout) { 
				waitForData(ms_timeout);    // Read as many items as available,
				return (pop(tbl,_Size)); //  return number of read items.
			}

			void flush() {		// Flush data from Fifo and clear overflow flag
				Mutex::Lock myLock(_mutexCond);
				_errFlg = 0;
				_used   = 0;
				_out    = 0;
				_in     = -1;
			}

			void clearErr() {	// Clear latching overflow flag.
				Mutex::Lock myLock(_mutexCond);
				if (_used < _Size) _errFlg = 0;
			}

			bool waitForData(int ms_timeout) { 
				if (_used <= 0) {
					MicroSecDelay timeLimit(ms_timeout*1000);
					Mutex::Lock myLock(_mutexCond);
					// Loop until timeout or data is available.  
					//  Spurious wakeup can occur so need handled here.
					while ((_used <= 0) && 
						   (_mutexCond.wait(timeLimit)));
				}
				return (_used > 0);
			}

			/* Atomic operation methods, not needing protected code area. */
			bool hasData() const // Get Data available flag.
				{ return (_used > 0); }

			bool getErr() const	 // Get overflow flag.
				{ return (_errFlg); }

			short size()    const // Return size of Fifo.
				{ return (_Size); }

			short numData() const // Return amount of data in Fifo.
				{ return (_used); }

			double getUsage() const	// Get current % usage of Fifo, 0.00 to 1.00.
				{ return ((double) _used / _Size); }

			void examine(std::vector<_VType> &tbl, int &used, int &out, int &in, bool &err) {
				Mutex::Lock myLock(_mutexCond);
                used = _used;
                out  = _out;
                in   = _in;
                err  = _errFlg;
				for(int i(0); i < _Size; ++i)
					tbl.push_back(_Fifo[i]);
			}

		private:
			// Disallow copy construction, since this can result in a
			//  disconnect between the threads using the origional fifo.
			AsyncFifo(const AsyncFifo &);
			AsyncFifo &operator = (const AsyncFifo &);

			MutexCondition  _mutexCond;
			bool			_errFlg;		// True if fifo has overflowed since last clear.

			int				_used;			// Current used space in fifo.
			int				_in;			// Index for push() to use to put data into Fifo.
			int				_out;			// Index for pop/unpop() to use access Fifo.
			_VType			_Fifo[_Size];
		};
	}
}

