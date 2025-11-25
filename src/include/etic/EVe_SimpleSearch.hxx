#ifndef __EVE_SIMPLESEARCH_HXX_
#define __EVE_SIMPLESEARCH_HXX_

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <Pgid.hxx>

class EVe_SimpleSearch : public EVe_BaseEtic {
	public:
		enum SearchMode {
			BINARY_SYNC = 0x10,	/* Binary search, but wait at each point for the TC to read the result */
			LINEAR_SYNC,		/* Linear search, but wait at each point for the TC to read the result */
					 	/* Also in this mode, the transition is ignore so the test will      */
						/* execute for Step times */
			BINARY_NORM,		/* Binary search */
			LINEAR_NORM,		/* Linear search */
			END_OF_MODE
		};

		EVe_SimpleSearch(SearchMode mode, reg_names reg, const EV_Pgid &pin, 
				tr_float_t start_value, tr_float_t end_value, int32 step = 0,
				tr_float_t precision = 10.0e-12, 
				const ev_MinorId& id = ev_MinorId::NIL, const char *file = __FILE__, 
				unsigned32 line = __LINE__);


		const char *GetModeString() const;
#if !TPA
		void SetResultReady(boolean val);
		boolean GetResultReady() const;
		boolean GetDone() const;
		tr_float_t GetSearchResult() const;
		boolean GetTestResult() const;

#endif /* !TPA */



	private:
		SearchMode Mode;	/* search mode as listed above */
		reg_names Reg;		/* register to program (Float value only please) */
		EV_Pgid Pin;		/* Pgid of the pin group to program Reg with */
		tr_float_t Start;	/* start value of the search */
		tr_float_t End;		/* end value of the search, the Execution routine will figure out */
					/* which value is the failling point and with value is the passing point */
		int32 Step;		/* Only applies in the Linear search, this is the number of steps to take */
		tr_float_t Precision;	/* Only applies in the Binary search. Specifies how close the two points */
					/* have to come to gether */
		tr_float_t Result;	/* Return the value of the search */
		boolean TestResult;	/* Return TRUE/FALSE depending on if the test at TestResult was PASS/FAIL */
		boolean ResultReady;	/* Tells TC Search result is ready to read. This should be set to TRUE */
					/* by the TPA and set to FALSE by the TC after the value is read */
		boolean Done;		/* Tells TC The search operation is done */


		boolean WaitForResponse();
		boolean ExecAPoint(tr_float_t value);


	ETIC_DECLARATIONS(EVe_SimpleSearch);
				
};


#if !TPA


#endif /* !TPA */


#endif /* __EVE_SIMPLESEARCH_HXX_ */
