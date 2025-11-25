#pragma	once
/*************************************************************************\    
* (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

namespace LTXC
{
	namespace Phoenix {

		class HVVI_MatrixDefines {
		public:
			enum { MatrixBaseOffs = 32, MaxInstrRelId = 47, 
				   PortShift = 3, PortSize = 6,
				   ChanShift = 0, ChanSize = 8,
				   HSRsrcOffs = (ChanSize *1),
				   LSRsrcOffs = (ChanSize *2) };

			static int calcChanId(int instrRelId) { return (instrRelId >> ChanShift) % ChanSize; }
		    static int calcPortId(int instrRelId) { return (instrRelId >> PortShift) % PortSize; }

			static int calcMatrixId(int instrRelId) {
				return MatrixBaseOffs + calcChanId(instrRelId);
			}
			static int calcRlyData(const int instrRelId) {
				int rlyData(1 << calcPortId(instrRelId));  // 0x1=A, .. 0x8=D, 0x10=AltA, 0x20=AltB
				rlyData |= (rlyData << 8); // Or in the Write Enables.
				return rlyData;
			}

			static int extractPortId(int rlyData) {
				if (rlyData & 0x3f)
					for(int i(0); i < 6; ++i, rlyData >>= 1) 
						if (rlyData & 1) return i;
				return -1; // Nothing selected.
			}
			static int calcInstrRelId(int matrixRelId, int relayData) {
				matrixRelId -= MatrixBaseOffs;
				if (matrixRelId < 0)  return -1;
				if (matrixRelId > 7) return -1; // Only handle force channel.
				int portId(extractPortId(relayData));
				if (portId < 0) return -1;
				int chanId = (matrixRelId / 1) %ChanSize;
				int mtxId = chanId + (portId * ChanSize);
				if (mtxId > MaxInstrRelId) return -1;
				return mtxId;
			}

		private: // Disallow all constructions.
			HVVI_MatrixDefines();
			HVVI_MatrixDefines(const HVVI_MatrixDefines&);
		};
	}
}
