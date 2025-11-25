#ifndef EXPR_FUNC_HXX
#define EXPR_FUNC_HXX

class ExprValueType;

// undef the one that can come from ArrayId.hxx (this other copy is used to
// prevent us from including a non-customer API in with the customer APIs)
#ifdef EXPR_FUNC_ARGS
#undef EXPR_FUNC_ARGS
#endif

#define EXPR_FUNC_ARGS int, ExprValueType **argv 
#define EXPR_FUNC_VARGS int argc, ExprValueType **argv 
#define EXPR_FUNC_NOARGS int, ExprValueType ** 

#define EXTRACT_EXPR_FUNC_ARGS0_VA(VC,VV) \
	const ExprValueType ** VV = (const ExprValueType **) &argv[0]; \
	int &VC = argc;
	
#define EXTRACT_EXPR_FUNC_ARGS1(P1) \
	ExprValueType & P1 = *argv[0]; \
	
#define EXTRACT_EXPR_FUNC_ARGS1_VA(P1,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS1(P1); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[1]; \
	int VC = argc - 1;
	
#define EXTRACT_EXPR_FUNC_ARGS2(P1,P2) \
	EXTRACT_EXPR_FUNC_ARGS1(P1); \
	const ExprValueType & P2 = *argv[1];
	
#define EXTRACT_EXPR_FUNC_ARGS2_VA(P1,P2,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS2(P1,P2); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[2]; \
	int VC = argc - 2;

#define EXTRACT_EXPR_FUNC_ARGS3(P1,P2,P3) \
	EXTRACT_EXPR_FUNC_ARGS2(P1,P2); \
	const ExprValueType & P3 = *argv[2];

#define EXTRACT_EXPR_FUNC_ARGS3_VA(P1,P2,P3,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS3(P1,P2,P3); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[3]; \
	int VC = argc - 3;

#define EXTRACT_EXPR_FUNC_ARGS4(P1,P2,P3,P4) \
	EXTRACT_EXPR_FUNC_ARGS3(P1,P2,P3); \
	const ExprValueType & P4 = *argv[3];

#define EXTRACT_EXPR_FUNC_ARGS4_VA(P1,P2,P3,P4,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS4(P1,P2,P3,P4); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[4]; \
	int VC = argc - 4;

#define EXTRACT_EXPR_FUNC_ARGS5(P1,P2,P3,P4,P5) \
	EXTRACT_EXPR_FUNC_ARGS4(P1,P2,P3,P4); \
	const ExprValueType & P5 = *argv[4];

#define EXTRACT_EXPR_FUNC_ARGS5_VA(P1,P2,P3,P4,P5,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS5(P1,P2,P3,P4,P5); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[5]; \
	int VC = argc - 5;

#define EXTRACT_EXPR_FUNC_ARGS6(P1,P2,P3,P4,P5,P6) \
	EXTRACT_EXPR_FUNC_ARGS5(P1,P2,P3,P4,P5); \
	const ExprValueType & P6 = *argv[5];
	
#define EXTRACT_EXPR_FUNC_ARGS6_VA(P1,P2,P3,P4,P5,P6,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS6(P1,P2,P3,P4,P5,P6); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[6]; \
	int VC = argc - 6;
	
#define EXTRACT_EXPR_FUNC_ARGS7(P1,P2,P3,P4,P5,P6,P7) \
	EXTRACT_EXPR_FUNC_ARGS6(P1,P2,P3,P4,P5,P6); \
	const ExprValueType & P7 = *argv[6];
	
#define EXTRACT_EXPR_FUNC_ARGS7_VA(P1,P2,P3,P4,P5,P6,P7,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS7(P1,P2,P3,P4,P5,P6,P7); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[7]; \
	int VC = argc - 7;

#define EXTRACT_EXPR_FUNC_ARGS8(P1,P2,P3,P4,P5,P6,P7,P8) \
	EXTRACT_EXPR_FUNC_ARGS7(P1,P2,P3,P4,P5,P6,P7); \
	const ExprValueType & P8 = *argv[7];
	
#define EXTRACT_EXPR_FUNC_ARGS8_VA(P1,P2,P3,P4,P5,P6,P7,P8,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS8(P1,P2,P3,P4,P5,P6,P7,P8); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[8]; \
	int VC = argc - 8;

#define EXTRACT_EXPR_FUNC_ARGS9(P1,P2,P3,P4,P5,P6,P7,P8,P9) \
	EXTRACT_EXPR_FUNC_ARGS8(P1,P2,P3,P4,P5,P6,P7,P8); \
	const ExprValueType & P9 = *argv[8];
	
#define EXTRACT_EXPR_FUNC_ARGS9_VA(P1,P2,P3,P4,P5,P6,P7,P8,P9,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS9(P1,P2,P3,P4,P5,P6,P7,P8,P9); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[9]; \
	int VC = argc - 9;

#define EXTRACT_EXPR_FUNC_ARGS10(P1,P2,P3,P4,P5,P6,P7,P8,P9,P10) \
	EXTRACT_EXPR_FUNC_ARGS9(P1,P2,P3,P4,P5,P6,P7,P8,P9); \
	const ExprValueType & P10 = *argv[9];
	
#define EXTRACT_EXPR_FUNC_ARGS10_VA(P1,P2,P3,P4,P5,P6,P7,P8,P9,P10,VC,VV) \
	EXTRACT_EXPR_FUNC_ARGS10(P1,P2,P3,P4,P5,P6,P7,P8,P9,P10); \
	const ExprValueType ** VV = (const ExprValueType **) &argv[10]; \
	int VC = argc - 10;


//
// 2/2009, diana: Moved this here from /vobs/src/4gl/base/expr/func_array.hxx
// These are now needed by files in both the expr and the array directories.
// Note that the sources for all the functions with "ReturnType" in their name are
// still in /vobs/src/4gl/base/expr/func_array.cxx, but the others (those are the
// ones that are the actual functions that get called when an expr references it)
// were moved to /vobs/src/4gl/base/array/ArrayExprFuncs.cxx.
// 
#include <mtplib/mtp_boolean.h>

struct token_type;
class ExprType;
class ExprValueType;

boolean EVA_MakeArr1_ReturnType(ExprType& return_type, token_type** param_stack, 
				int /*num_params*/);

ExprValueType EVA_MakeArr1( EXPR_FUNC_ARGS );

boolean EVA_MakeArr2_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_MakeArr2 ( EXPR_FUNC_ARGS );

boolean EVA_MakeArr3_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_MakeArr3 ( EXPR_FUNC_ARGS );

ExprValueType EVA_MakeArr4 ( EXPR_FUNC_ARGS );

boolean EVA_MakeArr5_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_MakeArr5 ( EXPR_FUNC_ARGS );

boolean EVA_MakeIntArr1_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_MakeIntArr1 ( EXPR_FUNC_ARGS );

boolean EVA_MakeIntArr2_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_MakeIntArr2 ( EXPR_FUNC_ARGS );

ExprValueType EVA_MakeIntArr3 ( EXPR_FUNC_ARGS );

boolean EVA_MakeUintArr1_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_MakeUintArr1 ( EXPR_FUNC_ARGS );

boolean EVA_ConcatArr_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ConcatArr ( EXPR_FUNC_ARGS );

boolean EVA_RampArr1_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_RampArr1 ( EXPR_FUNC_ARGS );


boolean EVA_RampBitsArr_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_RampBitsArr1( EXPR_FUNC_ARGS ); 
ExprValueType EVA_RampBitsArr2( EXPR_FUNC_ARGS ); 

boolean EVA_CompArr_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_OnesCompArr( EXPR_FUNC_ARGS ); 
ExprValueType EVA_TwosCompArr( EXPR_FUNC_ARGS ); 


boolean EVA_SpreadArr_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_SpreadArr( EXPR_FUNC_ARGS );

boolean EVA_SineArr1_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_SineArr1 ( EXPR_FUNC_ARGS );

boolean EVA_SineArr2_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_SineArr2 ( EXPR_FUNC_ARGS );

boolean EVA_SineArr3_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_SineArr3 ( EXPR_FUNC_ARGS );

boolean EVA_SineArr4_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_SineArr4 ( EXPR_FUNC_ARGS );

boolean EVA_ArrToInt_ReturnType(ExprType&, token_type**, int);
boolean EVA_ArrToFloat_ReturnType(ExprType&, token_type**, int);
boolean EVA_ArrToUnsigned_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_CopyArr ( EXPR_FUNC_ARGS );

boolean       EVA_ElementsFuncs_ReturnType(ExprType &, token_type**, int);
ExprValueType EVA_SumElements( EXPR_FUNC_ARGS );
ExprValueType EVA_MeanElements( EXPR_FUNC_ARGS );
ExprValueType EVA_MaxElements( EXPR_FUNC_ARGS );
ExprValueType EVA_AbsMaxElements( EXPR_FUNC_ARGS );
ExprValueType EVA_MinElements( EXPR_FUNC_ARGS );
ExprValueType EVA_AbsMinElements( EXPR_FUNC_ARGS );
ExprValueType EVA_RangeElements( EXPR_FUNC_ARGS );

ExprValueType EVA_IndexMinElements( EXPR_FUNC_ARGS );
ExprValueType EVA_IndexMaxElements( EXPR_FUNC_ARGS );

boolean EVA_ArrDFT_DB_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrDFT_DB ( EXPR_FUNC_ARGS );

boolean EVA_ArrDFTVal_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrDFTVal ( EXPR_FUNC_ARGS );

boolean EVA_ArrFFT_DB_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrFFT_DB ( EXPR_FUNC_ARGS );

boolean EVA_ArrFFTVal_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrFFTVal ( EXPR_FUNC_ARGS );

boolean EVA_ArrFFTPower_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrFFTPower ( EXPR_FUNC_ARGS );

boolean EVA_ArrInvFFT_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrInvFFT ( EXPR_FUNC_ARGS );

boolean EVA_ArrInvFFTVal_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrInvFFTVal ( EXPR_FUNC_ARGS );

boolean EVA_SineSweep_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_SineSweep ( EXPR_FUNC_ARGS );

boolean EVA_CosSweep_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_CosSweep ( EXPR_FUNC_ARGS );

boolean EVA_ArrBitOp_ReturnType(ExprType&, token_type**, int);
ExprValueType EVA_ArrBit ( EXPR_FUNC_ARGS );

ExprValueType EVA_ArrBitAnd1 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitAnd2 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitAnd3 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitOr1 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitOr2 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitOr3 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitXor1 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitXor2 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitXor3 ( EXPR_FUNC_ARGS );
ExprValueType EVA_ArrBitComplement ( EXPR_FUNC_ARGS );


#endif /* EXPR_FUNC_HXX */

