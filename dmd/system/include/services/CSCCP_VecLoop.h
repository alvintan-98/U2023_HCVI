#ifndef _CSCCP_VEC_LOOP
#define _CSCCP_VEC_LOOP

#include "CSCCP_VecRec.h"
#include <vector>

class CSCCP_VecLoop: public CSCCP_VecRec {
 public:

     CSCCP_VecLoop( csc::UINT32 buffLen );
     CSCCP_VecLoop( CSCCP_VecLoop &src );
     ~CSCCP_VecLoop();
     virtual void clear();
     CSCCP_VecLoop & operator = (CSCCP_VecLoop &src );
     virtual void assign( CSCCP_VecRec *pVecRec );
     void setLoopLevel( csc::UINT32 uiLevel ) { 
         m_uiLoopLevel = uiLevel;
     }
     csc::UINT32 getLoopLevel() { return m_uiLoopLevel; }

     void setLoopCnt ( csc::UINT32 uiLoopCnt );
     csc::UINT32 getLoopCnt() { return m_uiLoopCnt; }

     virtual void setExp( bool bExp ); 
     virtual void setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc );

     void getExpVecData( std::vector< CSCCP_VecData *> &expVecData );
   
     virtual void insertVecData( CSCCP_VecData *pVecData );
     virtual void insertVecRec( std::vector< CSCCP_VecRec *> &vecRec );

     void getVecData( std::vector< CSCCP_VecData *> &vecData );

     csc::UINT32 getSubLeave();

     friend std::ostream& operator << (std::ostream&os, CSCCP_VecLoop &obj);

 protected:

     void clearLoopVec();
     void clearExpLoopVec();
     void insert2ExpLoopRec( CSCCP_VecRec *pVecRec );


     csc::UINT32 m_uiLoopLevel;
     csc::UINT32 m_uiLoopCnt;
     std::vector< CSCCP_VecRec *> m_vecLoopRec;
     std::vector< CSCCP_VecRec *> m_vecExpLoopRec;

};


#endif
