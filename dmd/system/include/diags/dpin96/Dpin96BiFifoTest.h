#pragma once
#if !defined( __DPIN96_BI_FIFO_TEST_H__ )
#define __DPIN96_BI_FIFO_TEST_H__

#include <vector>
#include <sstream>

#include "DPIN96CardImp.h"
#include <set>
#include <map>

#include "DiagDisplayUtil.h"
#include<iostream>
#include <string>



namespace CSC {
    namespace Diag {

	class Dpin96BiFiFoTest {

	public:
	    Dpin96BiFiFoTest(int slot, CTaskBase *dcInterface);


	    ~Dpin96BiFiFoTest ( );

	    int testFifo ( );

	    int serialDeviceStatus ( );

	    void setInitialSpaceInFifo ( unsigned int initialSpaceInFifo );

	    void setSlowTest ( );

	    void setUseDelay ( );

	private:

	    void createCardImp ( );

	    void initRegsWithData ( CSCDPIN96PlanetATE *      pate,
				    std::vector<csc::UINT32>& initialData,
				    std::vector<csc::UINT32>& writtenData);

	    void fastWriteToRegs ( CSCDPIN96PlanetATE*                  pate,
				   std::vector<csc::UINT32>&            initialData,
				   std::vector<unsigned long long int>& startTime,
				   std::vector<unsigned long long int>& endTime );

	    void slowWriteToRegs ( CSCDPIN96PlanetATE*                  pate,
				   std::vector<csc::UINT32>&            initialData,
				   std::vector<unsigned long long int>& startTime,
				   std::vector<unsigned long long int>& endTime );

	    int checkResult ( const std::vector<csc::UINT32>&            initialData,
			      const std::vector<csc::UINT32>&            writtenData,
			      const std::vector<csc::UINT32>&            readDataVector,
			      const std::vector<unsigned long long int>& startTime,
			      const std::vector<unsigned long long int>& endTime );

//	    void waitTailFifoEmpty ( CSCDPIN96PlanetATE*  pate );

//	    void  getAndResetIcFifoStat ( );

	private:
	    unsigned int                m_slot;

	    CTaskBase*                  m_dcInterface;

	    CSCDPIN96CardImp*           m_dpin96CardImp;

	    unsigned int                m_numOfAddress;

	    unsigned int                m_totalNumberOfWrites;

	    unsigned int                m_initialSpaceInFifo;

	    CSC::Diag::DiagDisplayUtil* m_diagDisplayUtil;

	    bool                       m_slowTest;

	    bool                       m_useDelay;

	    unsigned int                m_brdOffset;

	    csc::UINT32                 m_depth;

	    csc::UINT32                 m_status;

	    std::stringstream           m_strStrm;

	    static unsigned int        s_gainOffsetAdress[ ];
	};

	class Dpin96SlowBiFiFoTestWrapper : public CTaskBase {
	public:
	    Dpin96SlowBiFiFoTestWrapper ( );

	    virtual void registerTask();

	    virtual int  runTask();
	};

	class Dpin96BiFiFoCreditBasedTestWrapper : public CTaskBase {
	public:
	    Dpin96BiFiFoCreditBasedTestWrapper ( );

	    virtual void registerTask();

	    virtual int  runTask();
	};

	class Dpin96BiFiFoCredetBasedWithDelayTestWrapper : public CTaskBase {

	public:
	    Dpin96BiFiFoCredetBasedWithDelayTestWrapper ( );

	    virtual void registerTask();

	    virtual int  runTask();
	};

	class Dpin96FastBiFiFoTestWrapper : public CTaskBase {
	public:
	    Dpin96FastBiFiFoTestWrapper ( );

	    virtual void registerTask();

	    virtual int  runTask();
	};


	class Dpin96SerialDeviceStatTest : public CTaskBase {
	public:
	    Dpin96SerialDeviceStatTest ( );

	    virtual void registerTask();

	    virtual int  runTask();
	};

    } // namespace Diag
} // nampespace CSC

#endif // __DPIN96_BI_FIFO_TEST_H__
