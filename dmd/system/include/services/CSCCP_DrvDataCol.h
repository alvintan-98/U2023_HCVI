#ifndef _CSCCP_DRV_DATA_COL_H_
#define _CSCCP_DRV_DATA_COL_H_

#include "CSCCP_RestData.h"
#include "CSCCP_DrvData.h"
#include <iostream>
#include <map>
#include <vector>

class CSCCP_DrvDataCol : public CSCCP_RestData{

public:
    CSCCP_DrvDataCol();
    CSCCP_DrvDataCol(CSCCP_DrvDataCol &src);
    ~CSCCP_DrvDataCol();

    CSCCP_DrvDataCol & operator = ( CSCCP_DrvDataCol &rhs );

    void setSignalID( csc::SignalID sigID );
    csc::SignalID getSignalID();


    void setVecResID( std::vector<csc::ResID> &vecResID ) {
      m_vecResID = vecResID;
    }
    void getResID(std::vector<csc::ResID> &vecResID) {
      vecResID = m_vecResID;
    }
    void insertVecResID( csc::ResID resID ) {
      m_vecResID.push_back( resID );
    }

    void insertDrvData( csc::VecMemAddr vecAddr, CSCCP_DrvData *pDrvData );


    void insertPeriod( csc::VecMemAddr vecAddr, csc::UINT32 period );


    void setPeriodResolution( double resol ) { m_periodRes = resol; }
    double getPeriodResolution() { return m_periodRes; }
      
    void setVecChannel( std::vector<csc::Channel>& vecChannel );
    void getVecChannel( std::vector<csc::Channel>& vecChannel );
    void insertVecChannel( csc::Channel channel ) {
      m_vecChannel.push_back( channel );
    }

    bool getLastEvent( csc::VecMemAddr vecAddr, csc::UINT32 chan,  CSCCP_DrvData_Edge *pDataEdge );
    bool getPreviousEvent( csc::VecMemAddr vecAddr, csc::UINT32 chan, csc::keTG_Edge tgEdge, CSCCP_DrvData_Edge *pDataEdge );

    
    friend std::ostream& operator << (std::ostream&os, const CSCCP_DrvDataCol &obj);

private:
            
    //m_ResID;
    std::map<csc::VecMemAddr, CSCCP_DrvData *> m_mapVecAddrToDrvData;
    std::map<csc::VecMemAddr, csc::UINT32>     m_mapVecAddrToPeriod;
    double m_periodRes;   // period resolution                
    csc::SignalID m_sigID;
    std::string   m_sigName;
    std::vector<csc::ResID>   m_vecResID;
    std::vector<csc::Channel> m_vecChannel;

};

#endif // _CSCCP_DRV_DATA_COL_H_
