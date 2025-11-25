#include "ExcpMath.h"

const char* CExcpMath::GetMsg() const
{
	switch ( m_Etype )
	{
	case eMatrixDim:
		return "wrong matrix dimension";
	case eDivideBy0:
		return "division by zero";
	case eLogOfNonPos:
		return "log of non-positive";
	}

	return "";
}
