#pragma	once
/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/   

namespace LTXC {
	namespace PHX_FPVI {

		class FPVI_MatrixDefines {
		public:
			enum { MatrixBaseOffs = 96, MaxInstrRelId = 95, 
             PortDiv = 16, PortSize = 6,
             ModeDiv = 8,  ModeSize = 2,
             ChanDiv = 1,  ChanSize = 8,
             HLRsrcOffs = ChanSize,
             FSRsrcOffs = ChanSize * ModeSize };

			static int calcModeId(int instrRelId) { return (instrRelId / ModeDiv) % ModeSize; }
			static int calcChanId(int instrRelId) { return (instrRelId / ChanDiv) % ChanSize; }
      static int calcPortId(int instrRelId) { return (instrRelId / PortDiv) % PortSize; }
			static bool isHiForce(int instrRelId) { return calcModeId(instrRelId) == 0; }
			static bool isLoForce(int instrRelId) { return calcModeId(instrRelId) == 1; }

			static int calcMatrixId(int instrRelId) {
				return MatrixBaseOffs + calcChanId(instrRelId) + (calcModeId(instrRelId) *ChanSize); 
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
				if (matrixRelId > 15) return -1; // Cannot translate sense.
				int portId(extractPortId(relayData));
				if (portId < 0) return -1;
				int chanId = (matrixRelId / 1) %ChanSize;
				int modeId = (matrixRelId / ChanSize) %ModeSize;
				int mtxId = chanId + (modeId * ChanSize) + (portId * ChanSize * ModeSize);
				if (mtxId > MaxInstrRelId) return -1;
				return mtxId;
			}

		private: // Disallow all constructions.
			FPVI_MatrixDefines() = delete;
			FPVI_MatrixDefines(const FPVI_MatrixDefines&) = delete;
		};
	}
}
