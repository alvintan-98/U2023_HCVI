///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         Milpitas, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  DcvTask.hxx
//
// Purpose: Base class for Dcv Cal/Diag/Verify and common definitions
//
// History:
//          20090416 -ovi c.	- preliminary.
//			20090430 -ovi c. 	- changed from Hsio to Dcv
//			20090507 -ovi c.	- added derived class to implement iteration
//			20090518 -ovi c.	- implemented reccomendations from design review 
//			20090528 -ovi c.	- added pin/chan iterator
//			20090613 -ovi c.	- added special break point
//			20090614 -ovi c.	- put in special break point stuff in all ck,vrf,cal
//			20090616 -ovi c.	- unified prototypes of all classes to accept one struct ptr
//			20090616 -ovi c.	- moved all dcvStatus to tm_rslt conversions to a single place
//			20111117 -ovi c.	- removed all breakpoint support code - see clearcase for history.
//
////////////////////////////////////////////////////////////////////////////////////

/*
enVision:
	* Objects derived from this will be implemented in their own source files -
		not in the test method files.
	* The test method will instantiate an object derived from these classes
		depending on an enable flag defined in method tool.
	* The test method will call this class' runDcvTask() method (member).
	* methods will be re-packaged to support SMC+ (unison)
	* A test method may instatiate and use multiple objects, all of which derived from these
		base classes defined in here.
	* we should avoid multiple inheritance to classes drived from this base class.
	* see discussion below regarding large memory foot print - it applies to enVision as well.

SMC+(unison):
	The basic setup,test,cleanup routines may be provided by a wrapper to SMC+.
	This may be a single doAction routine that selects the particular activity based
	on a parameter passed to it.
	If a particular object of this type has a large memory foot-print, a wrapper class 
	should be created. When the wrapper class' 'execute' is called, it will instatiate the huge, 
	real object as an automatic variable (avoid 'new' as it requires an explicit delete) 
	and call that variable's runDcvTask routine.


	Completion status accomodated for
	Color	enVision			SMC+			Comment
	======================================================
	Green	PASS				DcvPass
	Red		FAIL				DcvFail
	Blue	Halted				DcvHalted
	Yellow	Cal Out Of Date		DcvNeedReCal
	White	NO_TEST				DcvNotDone
*/

#ifndef DcvTask_Hxx 
#define DcvTask_Hxx

#include <string>
#include <vector>


#include "TestExecApi.h"			// For "tester->"
#include "stdint.h"
#include "climits"
#include "genericDlog.h"
#include "SetDcvDlog.h"				// For setDcvDlogPntrs()
#include "evIterator.hxx"			// pg iterator


//shared memory flag to indicate reset in optool was pressed.
//Dcv tasks should check this periodically, where appropriate

#define DCV_RESET_PUSHED() ((tr_sp)&&(tr_sp->reset_flag != EVs_RUN_MODE))

typedef enum { DcvPass, DcvFail, DcvHalted, DcvNeedReCal, DcvNotDone } DcvStatus ;
typedef enum { DcvCalibrationType, DcvCheckType, DcvVerifyType, DcvSupportType } DcvRoutineTypes ;
typedef std::vector<int> iterList ;

class from_dcv_controller { //this is the container for all data to be supplied to a dcv task
							//that may be necessary for its workings
	public:
		DcvRoutineTypes type ;
		std::string title ;
		DiagRegistry* registry ;
		std::string channel_list ;
		iterList* ilist ;
		EV_Pgid* PinG ;
		void* userStructTestToolParams ;
};

class dcvErrorException{ 					//basic dcv exception, diag to catch and handle only these
	public:
		dcvErrorException(std::string message) {  
			cout << endl << message << endl ;//'message' should include __FILE__ & __LINE__

		}; 
		virtual ~dcvErrorException()	{ } ;
		virtual void actionOnError() {} ; //action in addition to printing a message
};

class DcvTask {								//abstract dcv base class - may be used for parallel (no iteration
											//type tasks
	private:
		int tid ;
		double percentLimit ;
	protected:
		DcvRoutineTypes dcvType ;
		std::string testTitle ;
		DiagRegistry* dcvRegistry ;
		virtual DcvStatus Test() = 0  ;	//may implement its own iteration type
		virtual void setup() = 0 ;		//set HW and SW state for caldiag to follow
		virtual void cleanup() = 0 ;	//reset HW to 'safe' mode. also restore agreed upon
										//common setups
	public:
		static CCV_STATE convertStatus(DcvStatus status)
		{
			CCV_STATE result ;
			switch ( status ) {
				case DcvPass: result = CCV_PASSED ; break ;
				case DcvFail: result = CCV_FAILED ; break ;
				case DcvNeedReCal: case DcvNotDone: case DcvHalted: result = CCV_NOT_RUN ; break ;
			}
			return result ;
		};
		//constructor should not do HW access
		DcvTask( from_dcv_controller* data_from_dcv_controller ) 
		{ 
			dcvType = data_from_dcv_controller->type ;
			testTitle = data_from_dcv_controller->title ;
			dcvRegistry = data_from_dcv_controller->registry ;
		};
		virtual ~DcvTask(){};
		DcvStatus runDcvTask() 
		{ 
			DcvStatus status ;

			if ( dcvRegistry  && (testTitle != "" ) ) {
				DCV::GenericDlog::useRegistry(dcvRegistry);
				setDcvDlogPntrs(dcvRegistry); 
				DCV::GenericDlog::DLogTestTitle(testTitle.c_str());
			}
			try{ 
				setup();			//bring HW and SW to state needed by the dcv task. This will
									//only be called once from SMC+
				status = Test() ;	//execute the actual dcv task. Will be called multiple times
									//if SMC+ is set to loop over this task...
			} 
			catch (dcvErrorException& e){ 
				e.actionOnError(); 
				status =  DcvFail ;
			} 
            catch (std::exception &e)
            {
                std::cout << e.what() << std::endl;
				status =  DcvFail ;
            }
			try{ 
				cleanup();
			}
			catch (dcvErrorException& e){ 
				e.actionOnError(); 
				status =  DcvFail ;
			}
            catch (std::exception &e)
            {
                std::cout << e.what() << std::endl;
				status =  DcvFail ;
            }
			DCV::GenericDlog::bp_disableBreakPts(); //return to 'normal' breakpoint behaior
			return status ;
		} 
};

class iterDcvTask : public DcvTask {			//abstract base class to facilitate iterations
												//may be used for base to iterate over slots, crates
												//slots and channels
	public:
		iterDcvTask( from_dcv_controller* dcvData ) : 
			DcvTask ( dcvData ){ iters = dcvData->ilist ;} ;//use this for future exansion in features
		virtual ~iterDcvTask(){};
	private:
	iterList* iters ;
	protected:
		virtual void iterSetup(int) = 0 ;		//sets up the chan,slot,crate for the current iter.
		virtual void iterCleanup(int) = 0 ;		//cleans up state resulting from current iteration
		virtual DcvStatus iterTest(int) = 0 ;	//task to be iterated on, in case of SMC+ iteration, 
												//only this will be iterated on, not the iterSetup nor
												//iterCleanup.
												//Note: two iterations are mentioned here. SMC+ may
												//want to iterate on a task - it should iterate only
												//on iterTest(), not  iterSetup() nor iterCleanup(). 
												//The other iteration mentioned here is the actual
												//iteration implemented by iterDcvTask which is, for
												//example, iteration on channels.
		DcvStatus Test() 
		{ 
			iterList::const_iterator itor = iters->begin();
			DcvStatus status = DcvPass ;
			DcvStatus stat;
			bool failed_once = false  ;
			try {
				// setup();						//general purpose setup, before iteration
				for( ; itor != iters->end(); itor++) {
					iterSetup(*itor);			//setup for current item
					if (  DCV_RESET_PUSHED() ) throw dcvErrorException("Reset Pushed on Optool") ;
					//pass if all iterations pass.
					//fail if at leats one iteration failed.
					//otherwise return last non-pass, non-fail
					stat = iterTest(*itor) ;
					if ( stat == DcvFail ) { failed_once = true ; status = DcvFail ; } 
					if ( ( stat != DcvPass )  && ( stat != DcvFail ) ) status = stat ;
					iterCleanup(*itor);
				}
			}
			catch ( dcvErrorException& e){
				e.actionOnError(); 
				status =  DcvFail ;
			}
			try{ 
				cleanup();
			}
			catch (dcvErrorException& e){ 
				e.actionOnError(); 
				status =  DcvFail ;
			}
			return ( failed_once == true ) ? DcvFail : status ;
		};
};
class iterChanDcvTask : public DcvTask {		//abstract base class to facilite iteration over channels
												//that are part of pin groups - uses existing pin iterator.
	public:
		iterChanDcvTask( from_dcv_controller* dcvData ) : 
			DcvTask ( dcvData )/* , pg(PinG) */ { pg = dcvData->PinG ;} ;
		virtual ~iterChanDcvTask(){};
	private:
		EV_Pgid* pg ;
		inline bool checkPinGroupRef(EV_Pgid* pg)
		{
			if (pg->IsPin()) return true ;
			EV_PinGroupData *pgdata = pg->GetData();
			if ( pgdata == NULL ) return false ;
			return true ;
		}
	protected:
		virtual void setup(	EV_Pgid* pg) = 0 ;			//setup common to all pin group
		virtual void iterSetup(EV_Pgid chan) = 0 ;		//sets up the chan current iter.
		virtual void iterCleanup(EV_Pgid chan) = 0 ;	//cleans up state resulting from current iteration
		virtual DcvStatus iterTest(EV_Pgid chan) = 0 ;	//task to be iterated on, in case of SMC+ iteration, 
												//only this will be iterated on, not the iterSetup nor
												//iterCleanup.
												//Note: two iterations are mentioned here. SMC+ may
												//want to iterate on a task - it should iterate only
												//on iterTest(), not  iterSetup() nor iterCleanup(). 
												//The other iteration mentioned here is the actual
												//iteration implemented by iterDcvTask which is, 
												//specifically, iteration on channels.
		DcvStatus Test() 
		{ 
			DcvStatus status = DcvPass ;
			DcvStatus stat;
			bool failed_once = false  ;
			EV_Pgid chan ;
			evPinIterator   chanIter(*pg);
			try {
				if ( checkPinGroupRef(pg) == false ) throw dcvErrorException("Error: Bad pin group in iterChanDcvTask");
				setup(pg);
				chanIter.Start();
				for( chan = chanIter.Next(); chanIter.Done() == false ; chan = chanIter.Next()) {
					iterSetup(chan);
					if (  DCV_RESET_PUSHED() ) throw dcvErrorException("Reset Pushed on Optool") ;
					//pass if all iterations pass.
					//fail if at leats one iteration failed.
					//otherwise return last non-pass, non-fail
					stat = iterTest(chan) ;
					if ( stat == DcvFail ) { failed_once = true ; status = DcvFail ; } 
					if ( ( stat != DcvPass )  && ( stat != DcvFail ) ) status = stat ;
					iterCleanup(chan);
				}
			}
			catch ( dcvErrorException& e){
				e.actionOnError(); 
				status =  DcvFail ;
			}
			try{ 
				cleanup();
			}
			catch (dcvErrorException& e){ 
				e.actionOnError(); 
				status =  DcvFail ;
			}
			return ( failed_once == true ) ? DcvFail : status ;
		}
};

#endif
