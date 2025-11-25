#pragma  once
/*************************************************************************\
* (c) Copyright 2017-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

namespace LTXC
{
  namespace Phoenix {

    class VI1_MatrixDefines {
    public:
      enum { ChanSize = 16, PortSize =  5, MaxInstrRelId = ((ChanSize * PortSize)-1),
             ChanShift = 0, PortShift = 4, PortMask = ((1 << PortSize)-1),
             MatrixRsrcPerChan = 2, MatrixRsrcCount = (MatrixRsrcPerChan * ChanSize),
             MatrixBaseOffs = 16,  HSRsrcOffs = ChanSize,
             RelayDataWEShift = 8, RelayDataMask = 0xffu, RelayWEMask = (RelayDataMask << RelayDataWEShift)
      };

      static int calcChanId(int instrRelId) { return (instrRelId >> ChanShift) % ChanSize; }
      static int calcPortId(int instrRelId) { return (instrRelId >> PortShift) % PortSize; }

      static int calcMatrixId(int instrRelId) {
        return MatrixBaseOffs + calcChanId(instrRelId);
      }
      static int calcRlyData(const int instrRelId) {
        int rlyData(1 << calcPortId(instrRelId));  // 0x1=A, .. 0x8=D, 0x10=Alt
        rlyData |= (rlyData << RelayDataWEShift); // Or in the Write Enables.
        return rlyData;
      }

      static int extractPortId(int rlyData) {
        if (rlyData & PortMask)
          for (int i(0); i < PortSize; ++i, rlyData >>= 1)
            if (rlyData & 1) return i;
        return -1; // Nothing selected.
      }
      static int calcInstrRelId(int matrixRelId, int relayData) {
        matrixRelId -= MatrixBaseOffs;
        if (matrixRelId < 0)  return -1;
        if (HSRsrcOffs <= matrixRelId) return -1; // Only handle force channel.
        int portId(extractPortId(relayData));
        if (portId < 0) return -1;
        int chanId = (matrixRelId / 1) % ChanSize;
        int mtxId = chanId + (portId * ChanSize);
        if (MaxInstrRelId < mtxId) return -1;
        return mtxId;
      }

    private: // Disallow all constructions.
      VI1_MatrixDefines() = delete;
      VI1_MatrixDefines(const VI1_MatrixDefines&) = delete;
    };
  }
}
