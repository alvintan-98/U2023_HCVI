#ifndef _REG_SIM_TEST_BASE_H_
#define _REG_SIM_TEST_BASE_H_
/**********************************************************************/
//>>RegSimTestBase class
class RegSimTestBase
{
public:
    RegSimTestBase()
    :m_regSimMgr( RegSimManager::getInstance() )
    {}
    
    virtual ~RegSimTestBase(){};
    
    virtual void doTest() = 0;
    
protected:
    RegSimManager& m_regSimMgr;
};
//<<RegSimTestBase class
/**********************************************************************/
typedef enum
{
    ReadFail = 0x0001,
    WriteFail = 0x0002,
    DoubleReadFail = 0x0004
}ACTION_STATUS;

class UT_RegSim : public RegSimTestBase
{
public:
    UT_RegSim(){};
    ~UT_RegSim(){};
    void doTest();
    
private:
    void judgeResults( 
        RegisterDesc* pDesc,
        csc::UINT16 module,
        csc::UINT16 slot,
        RegPage page,
        csc::UINT32 channel,
        csc::UINT32 offset,
        csc::UINT32 oldData, 
        csc::UINT32 changeData, 
        csc::UINT32 newData,
        unsigned int status
    );
    
    void testIntersectingRegisters();
};

class UT_RegSimPVS : public RegSimTestBase
{
public:
    UT_RegSimPVS();
    ~UT_RegSimPVS(){};
    void doTest();
    
private:
    RegSimDRAMs& m_regSimDRAMs;
};
#endif //_REG_SIM_TEST_BASE_H_
