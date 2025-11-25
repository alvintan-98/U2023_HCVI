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

		class DCTM_MatrixDefines {
		public:
			enum { MatrixBaseOffs = 128, MatrixDzOffs = 168, MaxInstrRelId = 167,
				   ACM_ModeId = 0, // InstrRelId: A  0-7,  B 32-39, .. AltA 128-135, AltB 160-167
				   ACF_ModeId = 1, // InstrRelId: A  8-15, B 40-47, .. AltA 136-143,
				   DCM_ModeId = 2, // InstrRelId: A 16-23, B 48-55, .. AltA 144-151,
				   DCF_ModeId = 3, // InstrRelId: A 24-31, B 56-63, .. AltA 152-159,
				   PortDiv = 32, PortSize = 6,
				   ModeDiv =  8, ModeSize = 4,
				   ChanDiv =  2, ChanSize = 4,
				   DiffDiv =  1, DiffSize = 2,
				   HLRsrcOffs = ChanSize,
				   FSRsrcOffs = (ChanSize *DiffSize) }; 

			static int calcModeId(int instrRelId) { return (instrRelId / ModeDiv) % ModeSize; }
			static int calcChanId(int instrRelId) { return (instrRelId / ChanDiv) % ChanSize; }
			static int calcDiffId(int instrRelId) { return (instrRelId / DiffDiv) % DiffSize; }
		    static int calcPortId(int instrRelId) { return (instrRelId / PortDiv) % PortSize; }
			static bool isDiffHi (int instrRelId) { return calcDiffId(instrRelId) == 0; }
			static bool isDiffLo (int instrRelId) { return calcDiffId(instrRelId) == 1; }
			static bool isDcForce(int instrRelId) { return calcModeId(instrRelId) == DCF_ModeId; }
			static bool isDcMeas (int instrRelId) { return calcModeId(instrRelId) == DCM_ModeId; }
			static bool isAcForce(int instrRelId) { return calcModeId(instrRelId) == ACF_ModeId; }
			static bool isAcMeas (int instrRelId) { return calcModeId(instrRelId) == ACM_ModeId; }
			static bool hasSense (int instrRelId) { return calcModeId(instrRelId) == DCF_ModeId; }

			static int calcMatrixId(int instrRelId) {
				int modeId(calcModeId(instrRelId));
				return MatrixBaseOffs + calcChanId(instrRelId) + (calcDiffId(instrRelId) *ChanSize) + (modeId *ChanSize *DiffSize); 
			}
			static int calcDzId(int instrRelId) {
				if (calcPortId(instrRelId) > 3) return -1; // No DZ support for AltPath.
				return MatrixDzOffs + calcChanId(instrRelId);
			}
			static int calcRlyData(int instrRelId) {
				int modeId(calcModeId(instrRelId));
				int rlyData(1 << calcPortId(instrRelId));  // 0x1=A, .. 0x8=D, 0x10=AltA, 0x20=AltB
				if ((modeId == ACM_ModeId) && (rlyData & 0x1f)) rlyData |= 0x40; // Or in MiscX for AC-Meas Node control.
				rlyData |= (rlyData << 8); // Or in the Write Enables.
				return rlyData;
			}

            // NodeId is used in matrix Idriver API.
			static int getHwNodeId(int instrRelId) { 
                return calcDiffId(instrRelId) + calcModeId(instrRelId)*DiffSize; }

			static int extractPortId(int rlyData) {
				if (rlyData & 0x3f)
					for(int i(0); i < 6; ++i, rlyData >>= 1) 
						if (rlyData & 1) return i;
				return -1; // Nothing selected.
			}
			static int calcInstrRelId(int matrixRelId, int relayData) {
				matrixRelId -= MatrixBaseOffs;
				if (matrixRelId < 0)  return -1;
				if (matrixRelId > 31) return -1; // Cannot convert DZ / xS.
				int portId(extractPortId(relayData));
				if (portId < 0) return -1;
				int chanId = (matrixRelId / 1) %ChanSize;
				int diffId = (matrixRelId / 4) %DiffSize;
				int modeId = (matrixRelId / 8) %ModeSize;
				int mtxId = diffId + (chanId * DiffSize) + (modeId * DiffSize * ChanSize) + (portId * DiffSize * ChanSize * ModeSize);
				if (mtxId > MaxInstrRelId) return -1;
				return mtxId;
			}

		private: // Disallow all constructions.
			DCTM_MatrixDefines();
			DCTM_MatrixDefines(const DCTM_MatrixDefines&);
		};
	}
}
