#ifndef CSCBIT_SCRAMBLE_TBL_CELL_H
#define CSCBIT_SCRAMBLE_TBL_CELL_H

class CSCBitScrambleTblCell{
 public:
  CSCBitScrambleTblCell(csc::UINT32 dataLen)
  ~CSCBitScrambleTblCell();

 private:

  csc::UINT32 m_uiDataLen;
  csc::UINT32 *m_pDataSrcMask;
  csc::UINT32 *m_pDataDesMask;
}
#endif
