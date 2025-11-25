#ifndef EV_LOGCOMPOSITE_HXX
#define EV_LOGCOMPOSITE_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: Log.hxx - class to provide data organization, and
		communication from enVision TestMethods to enVision tools.

	Created: Jim Ward, mar. 15, 1991

	Purpose: 
		This is a standalone object that is used by the Log object to contain
		the measured value, the test result (PASS or FAIL), and the color_index
		to be used when displaying this measurement value.  The following simplified
		diagram shows the basic log composite structure:

             _______________________
            |   Measured Value      | union of either double, integer, or sm_chrptr
            |~~~~~~~~~~~~~~~~~~~~~~~|
            |   Result              | integer
            |~~~~~~~~~~~~~~~~~~~~~~~|
            |   Color_Index         | integer
            `~~~~~~~~~~~~~~~~~~~~~~~'

		The measured value data type can be one of three different types:

			1) EVS_TYPE_EXPR:   double....used for expression values
			2) EVS_TYPE_INT:    integer....used for integer measured values
			3) EVS_TYPE_STRING: sm_chrptr...used for ascii character strings

		At this time, the Log object is the only place this object is created and
		referenced.  At some time in the future, it may be appropriate to reference
		this object elsewhere.

		There is a slot in the object to indicate the evs_basic_type of the data contained.

		Also, where the data type is EVS_TYPE_EXPR, there is a slot in the object
		to indicate the EXPR_TYPE for the expression.  This is used to determine the
		appropriate engineering unit to apply to the measured value, i.e V, A, S, etc.


	History:
		Prototype: JRW 3/15/91

 ***************************************************************************/

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef RTM_HXX
#include <rtm.hxx>
#endif

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef EXPR_HXX
#include <expr.hxx>
#endif

#include <array_typedefs.hxx>


class EV_LogComposite : public BaseSharedObject {

private:

	evs_basic_type data_type;		/* measured value data type */
        int    meas_int;
        sm_chrptr meas_string;
	ExprType expr_type;            /* expression type, where data_type = EVS_TYPE_EXPR */
	int result;                     /* result, typically FAIL:0 or PASS:1               */
	int color_index;                /* 0-4, representing up to 5 diferent colors        */
        double meas_expr;

	void CompositeInit(evs_basic_type init_type = EVS_TYPE_EXPR); /* called by constructors to init data areas		*/

public:
	EV_LogComposite();			/* assumes everything will be setup via lower level methods */
	EV_LogComposite( double value, const ExprType &etype, int meas_result, int meas_color_index );
	EV_LogComposite( int value, int meas_result, int meas_color_index );
	EV_LogComposite( const char *str, int meas_result, int meas_color_index );
	~EV_LogComposite ();


	/* These methods input data into the object. */

	boolean SetCompositeData(double value, const ExprType &etype,int meas_result, int meas_color_index );
	boolean SetCompositeData(int value, int meas_result, int meas_color_index);
	boolean SetCompositeData(const char* str, int meas_result, int meas_color_index);
	boolean SetCompositeResult (int meas_result);
	boolean SetCompositeColorIndex (int meas_color_index);
	boolean SetCompositeDataType (evs_basic_type type_data);
	void SetCompositeExprType (const ExprType &etype);

	void ClearComposite();		                  /* Descard all data, leave undefined. */

	/* These methods return data from the object. */

	evs_basic_type GetCompositeDataType();       /* returns data type */ 
	ExprFundementalType GetCompositeExprFundamentalType();  /* returns expression fundamental type */
    char *         GetCompositeMeasValue();      /* returns correctly formatted string representing measured value */
    double         GetCompositeExprMeasValue();  /* returns expression measured value */
    int            GetCompositeIntMeasValue();   /* returns integer measured value */
    char *         GetCompositeStringMeasValue();/* returns string measured value */
	int            GetCompositeResult();         /* returns result integer */
	int            GetCompositeColorIndex();     /* returns color index integer */



}; /* Class EV_LogComposite */
#endif
