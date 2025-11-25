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

		class QTMP_MatrixDefines {
		public:
			enum { MatrixBaseOffs = 48, MaxInstrRelId = 71, 
				   PathA_ModeId = 0, // InstrRelId: A  0-3,  B 12-15, .. AltB 60-63
				   PathB_ModeId = 1, // InstrRelId: A  4-7,  B 16-19, .. AltB 64-67
				   Trig_ModeId  = 2, // InstrRelId: A  8-11, B 20-23, .. AltB 68-71
				   PortDiv = 12, PortSize = 6,
				   ModeDiv = 4,  ModeSize = 3,
				   ChanDiv = 1,  ChanSize = 4 };

			static int calcModeId(int instrRelId) { return (instrRelId / ModeDiv) % ModeSize; }
			static int calcChanId(int instrRelId) { return (instrRelId / ChanDiv) % ChanSize; }
		    static int calcPortId(int instrRelId) { return (instrRelId / PortDiv) % PortSize; }
			static bool isPortA(int instrRelId) { return calcModeId(instrRelId) == PathA_ModeId; }
			static bool isPortB(int instrRelId) { return calcModeId(instrRelId) == PathB_ModeId; }
			static bool isTrig (int instrRelId) { return calcModeId(instrRelId) == Trig_ModeId; }

			static int calcMatrixId(int instrRelId) {
				return MatrixBaseOffs + calcChanId(instrRelId) + (calcModeId(instrRelId) *ChanSize);
			}
			static int calcRlyData(const int instrRelId) {
				int rlyData(1 << calcPortId(instrRelId));  // 0x1=A, .. 0x8=D, 0x10=AltA, 0x20=AltB
				if (rlyData & 0x30) rlyData |= 0x40; // Or in MiscX for AltA and AltB relays control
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
				if (matrixRelId > 11) return -1;
				int portId(extractPortId(relayData));
				if (portId < 0) return -1;
				int chanId = (matrixRelId / 1) %ChanSize;
				int modeId = (matrixRelId / 4) %ModeSize;
				int mtxId = chanId + (modeId * ChanSize) + (portId * ChanSize * ModeSize);
				if (mtxId > MaxInstrRelId) return -1;
				return mtxId;
			}

		private: // Disallow all constructions.
			QTMP_MatrixDefines();
			QTMP_MatrixDefines(const QTMP_MatrixDefines&);
		};
	}
}
