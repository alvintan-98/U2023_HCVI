#ifndef _CSCCP_VEC_REC_H_
#define _CSCCP_VEC_REC_H_
#include "CSCCP_VecData.h"
#include <ostream>

#include <iostream>
#include <vector>

class CSCCP_VecRec {
    public:

        CSCCP_VecRec();
        CSCCP_VecRec(csc::UINT32 buffBitLen);
        CSCCP_VecRec( CSCCP_VecRec &src );
        virtual ~CSCCP_VecRec();
        virtual void clear();

        CSCCP_VecRec & operator = (CSCCP_VecRec & rhs );
        virtual void assign( CSCCP_VecRec *pVecRec );
        virtual void setExp( bool bExp ); 
        virtual void setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc );
        virtual bool getExp() { return m_bExp; }

        virtual void setVecData( CSCCP_VecData &vecData );
        virtual void getVecData( CSCCP_VecData &vecData  );
        virtual void getExpVecData( std::vector< CSCCP_VecData *> &vecExpData ){
            vecExpData = m_vecExpData;
        }

        virtual void insertVecData( CSCCP_VecData *pVecData );
        virtual void insertVecRec( std::vector< CSCCP_VecRec *> &vecRec ); 

        virtual csc::UINT32 getBuffSizeInBit();
        virtual void setOpCode(csc::UINT32 opCode);
        virtual csc::UINT32 getOpCode();
        virtual csc::UINT32 getSubLeave();

  
        friend std::ostream& operator << (std::ostream&os, const CSCCP_VecRec &obj);
 protected:

        void clearOrgVecData();
        void clearExpVecData();

        bool  m_bExp;
        std::vector< CSCCP_VecData *> m_vecExpData;
        std::vector< CSCCP_VecData *> m_vecData;
};


#endif
