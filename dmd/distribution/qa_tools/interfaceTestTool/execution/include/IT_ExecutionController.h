#ifndef IT_EXECUTIONCONTROLLER_H_HEADER_INCLUDED_BFB1C96E
#define IT_EXECUTIONCONTROLLER_H_HEADER_INCLUDED_BFB1C96E

#include "IT_StateTableInterface.h"
class IT_StateTableInterface;

#define EXPECT_RESULTS "itt_expect_results"
#define RESTART_MESSAGE "=> Restart Condition Detected <="

#if DEBUG_FLAVOR == d
#define BIN_DIR "${DMD}/bin/debug"
#else 
#define BIN_DIR "${DMD}/bin/release"
#endif

#define SCRIPT_DIR "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/scripts"

//##ModelId=409AB2A402FF
struct failMessage 
{
    //##ModelId=409AB2A5015A
	char	*message;
    //##ModelId=409AB2A50164
	struct failMessage *next;
};

//##ModelId=767457504617
class IT_ExecutionController
{
 public:
    	//##ModelId=404E3EDF037C
    	IT_ExecutionController( const char * );
    	//##ModelId=404E3EDF03A4
    	~IT_ExecutionController();

    	//##ModelId=717516764617
    	void 	RunTest();
    //##ModelId=409AB2A403C5
	const char	*GetFailMessage( int );

 private:
    	//##ModelId=274E74724617
    	IT_StateTableInterface  *m_states;
    //##ModelId=409AB2A4033A
	struct	failMessage	*m_failMessages;
    //##ModelId=409AB2A4034D
	int	m_numFailMessages;
    //##ModelId=409AB2A40375
	char	*m_job;

    	//##ModelId=773218734617
    	void	getProfile();
    	//##ModelId=733737764617
    	void	reStart();
    	//##ModelId=674153734617
    	void	compilePatterns();
    	//##ModelId=737536474617
    	void	linkJob();
    	//##ModelId=473572754617
    	void	startTester();
    	//##ModelId=7770707C4617
    	void	runJob();
    //##ModelId=409AB2A50041
	void	init();
    //##ModelId=409AB2A5005F
	void	whackFile( const char * );
    //##ModelId=409AB2A50091
	void	setFailMessages();
    //##ModelId=409AB2A500A5
	void	deleteFailMessages();
    //##ModelId=409AB2A500C3
	bool	recover();

	//
	// so it can't be used
	//
    	//##ModelId=409AB2A500E1
    IT_ExecutionController();
};



#endif /* IT_EXECUTIONCONTROLLER_H_HEADER_INCLUDED_BFB1C96E */
