#ifndef _CSCCP_VEC_FACTORY_
#define _CSCCP_VEC_FACTORY_

#include <map>
#include "CSCCP_VecRec.h"

class CSCCP_VecFactory {
public:
    typedef CSCCP_VecRec* (*CreateVecCallback)();
private:
    //typedef std::map<int, CreateVecCallBack> callbackMap;
public:
    static CSCCP_VecFactory* getInstance();


    ~CSCCP_VecFactory();

    bool registerVec( unsigned int OpcodeID, CreateVecCallback CreateFn );
    bool unregisterVec( unsigned int opCodeID );
    CSCCP_VecRec* createVec( unsigned int opCode );
private:
    CSCCP_VecFactory(); // no caller allow
    void init();
    std::map<unsigned int, CreateVecCallback > m_callbackMap;
    static CSCCP_VecFactory *m_pInstance;
};



#endif
