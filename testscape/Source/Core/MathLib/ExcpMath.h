#if _MSC_VER > 1000
#pragma once
#endif
#ifndef EXCPMATH_H
#define EXCPMATH_H
//#pragma message( "ExcpMath.h" )

#ifdef WIN32
	#ifdef DSP_MATH_DLL_EXPORTS
		#define DSP_MATH_DLL __declspec(dllexport)
	#else
		#define DSP_MATH_DLL __declspec(dllimport)
	#endif
#else
	#define DSP_MATH_DLL
#endif


class DSP_MATH_DLL CExcpMath
{
public:
	typedef enum {eMatrixDim, eDivideBy0, eLogOfNonPos} ExcpType;

	CExcpMath( ExcpType et ) : m_Etype(et) {}
	virtual ~CExcpMath() {}

	const char* GetMsg() const;
private:
	ExcpType m_Etype;
};

#endif // EXCPMATH_H
