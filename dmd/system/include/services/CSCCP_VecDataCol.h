#ifndef _CSCCP_VEC_DATA_COL_H_
#define _CSCCP_VEC_DATA_COL_H_

#include "CSCCP_VecData.h"
#include <ostream>
#include <iostream>
#include <map>
#include <vector>

class CSCCP_VecDataCol {

public:
    CSCCP_VecDataCol();
    CSCCP_VecDataCol(CSCCP_VecDataCol &src);
    ~CSCCP_VecDataCol();

    CSCCP_VecDataCol & operator = ( CSCCP_VecDataCol &rhs );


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

    void insertVecData( csc::VecMemAddr, CSCCP_VecData *pDrvData );
	CSCCP_VecData*  getCycCntVecData( csc::CycleCount cycCnt);
    void getVecData( std::map<csc::VecMemAddr, CSCCP_VecData*> &mapVecAddrToDrv );


    void insertVecChannel( csc::Channel channel ) {
      m_vecChannel.push_back( channel );
    }

    void clear();
   
    friend std::ostream& operator << (std::ostream&os, const CSCCP_VecDataCol &obj);

private:
            
    //m_ResID;
    std::map<csc::CycleCount, CSCCP_VecData *> m_mapVecAddrToVecData;
    csc::SignalID m_sigID;
    std::vector<csc::ResID>   m_vecResID;
    std::vector<csc::Channel> m_vecChannel;

};

#endif // _CSCCP_VEC_DATA_COL_H_
