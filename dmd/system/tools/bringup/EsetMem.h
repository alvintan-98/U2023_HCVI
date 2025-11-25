// EsetMem.h: interface for the CSCEsetMem class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ESETMEM_H__E9D21D51_1B98_4E8F_82C8_778C1FF39E40__INCLUDED_)
#define AFX_ESETMEM_H__E9D21D51_1B98_4E8F_82C8_778C1FF39E40__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"
#include <wx/colour.h>

class CSCEsetDoc;
class CSCInstDpin96;
class CSCESetGridTable;

class CSCEsetMem:public CSCChnlMem
{
  public:
    CSCEsetMem(CSCEsetDoc* pEsetDoc, int iSectInd,
               const ChanRangeList * pChanRangeList, int iTset, int iFset);
      virtual ~ CSCEsetMem();

    void InitMemGrid(wxGrid * pMemGrid);
    void ReadGrpTime(int iChnlGrp, int iEdge, bool bInit = false);
// void ReadGrpTime(int iChnlGrp, int iCol, bool bInit=false);
    bool ReadGrpFormat(int iChnlGrp, int iCol, bool bInit = false);
    void ReadTsetCal(int iChnlGrp, int iEdge, int iDrv, bool bInit = false);

    void WriteGrpTime(int iChnlGrp, int iTsetCol, bool bTblToHw = false);
    void WriteGrpFormat(int iChnlGrp, int iFsetCol, bool bTblToHw = false);

    void UpdateMem(int iChnlGrp, int iCol);

    void SetTimeCellData(unsigned int uiRow, unsigned int uiCol,
                         unsigned int uiData, EDataState eDataState);
    void SetFormatCellData(unsigned int uiRow, unsigned int uiCol,
                           unsigned int uiData, EDataState eDataState);
    void SetTimeSet(int iTimeSet)
    {
        m_iTimeSet = iTimeSet;
    };
    void SetFormatSet(int iFormatSet)
    {
        m_iFormatSet = iFormatSet;
    };

    void RefreshTimeCell(int iRow, int iCol, bool bEnable);

    //void RefreshTsetCal(int iRow, int iEdge);

    void TsetChanged(int iTset);
    void FsetChanged(int iFset);

    void UramAddrChanged(int iUramAddr, int& iTset, int& iFset);
    virtual void HwToChnlTable();
    virtual void TableToHw();

  private:
    int m_iTmSRegInd;
    int m_riTgCalRam;
    int m_iFrmSRegInd;
    int m_iUrTsRegInd;
    int m_iUrFsRegInd;

    int m_iTimeSet;
    int m_iFormatSet;

    CSCEsetDoc* m_pEsetDoc;
    wxGrid *m_wxEsetMemGrid;
    static wxColour m_clrData[3][2];
    static wxColour m_clrDisable;

    CSCESetGridTable *m_pGridTable;
};

#endif // !defined(AFX_ESETMEM_H__E9D21D51_1B98_4E8F_82C8_778C1FF39E40__INCLUDED_)
