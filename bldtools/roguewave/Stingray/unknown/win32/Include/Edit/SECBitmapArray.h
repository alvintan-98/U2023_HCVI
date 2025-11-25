/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECBITMAPARRAY_H__
#define __SECBITMAPARRAY_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

#include "SECEditAll.h"

#define SECBITARRAY_ELEMENTS(Bits,DataType) \
	(Bits / (sizeof(DataType) * 8) + (Bits % (sizeof(DataType) * 8) == 0 ? 0 : 1))

//@doc SECBitArray
//@mdata DataType_T | SECBitArray | BitArray[SECBITARRAY_ELEMENTS(ArraySize_T,DataType_T)] | 
// The array of data elements that house the bits for teh bit array.
//@xref <c SECBitArray>

//@doc SECBitArray
//@class The SECBitArray class implements a boolean array utilizing
// the individual bits of a DWORD array to represent each boolean value
// in the array.
//@comm To use the SECBitArray class, create an instance of the class,
// passing the number of bit elements in the array to the constructor. All of
// the elements are initially set to FALSE. To set or get the value of a
// particular bit, call <mf SECBitArray::SetBit> and <mf SECBitArray::GetBit>.
//@devnote SECBitArray is not a growable array class. The size of the
// array is set at construction and remains fixed throughout the lifetime
// of the object.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
template <unsigned int ArraySize_T, class DataType_T>
class SECBitArray
{
private:
	// Helper Class to allow operator[] to be used for assignment
	// of individual bits
	class SECBitAccessor
	{
	public:
		SECBitAccessor(SECBitArray<ArraySize_T, DataType_T>* pArray, unsigned int nBit)
		{
			ASSERT(pArray);
			m_pArray = pArray;

			ASSERT(nBit <= m_pArray->GetUpperBound());
			m_nBit = nBit;
		}

		SECBitAccessor& operator=(const BOOL& bRHS)
		{
			m_pArray->SetBit(m_nBit, bRHS);
			return *this;
		}

		operator BOOL() const
		{
			return m_pArray->GetBit(m_nBit);
		}

	private:
		SECBitArray<ArraySize_T, DataType_T>* m_pArray;
		unsigned int m_nBit;
	};
public:

	//@access Creation / initialization

	//@cmember
	/* Constructor. */
	SECBitArray();

	virtual ~SECBitArray();

	//@access Public attributes

	//@cmember
	/* The upper bound of the bit array. */
	static unsigned int GetUpperBound();

	//@cmember
	/* The number of elements in the array of data elements that house the bits. */
	static unsigned int GetBitStorageElementCount();

	//@cmember
	/* The number of bits per DataType element. */
	static unsigned int GetBitsPerDataType();

	//@cmember
	/* Retrieves the value of a specific bit in the array. */
	virtual BOOL GetBit(unsigned int nBit) const;
	BOOL operator[](unsigned int nBit) const;

	//@cmember
	/* Sets the state of a specific bit in the array. */
	virtual void SetBit(unsigned int nBit, BOOL bSet = TRUE);
	SECBitAccessor operator[](unsigned int nBit);

	//@cmember
	/* Tests if all bits in the array are set identically. */
	BOOL GetArrayBitStates(BOOL bAllSet = FALSE) const;

	//@cmember
	/* Set bits that correspond to the given set of characters. */
	void ConvertFromChars(LPCTSTR lpszChars);

	//@cmember
	/* Interpret the bit array as character set flags. */
	void ConvertToChars(CString& strChars) const;

	//@cmember
	/* Clears or sets all bits in the array. */
	void SetBits(BOOL bSet);

protected:
	//@access Protected attributes

	//@cmember
	/* The array of data elements that house the bits for the bit array*/
	DataType_T BitArray[SECBITARRAY_ELEMENTS(ArraySize_T,DataType_T)];

};

//@doc SECBitArray
//@mfunc Retrieves the number of elements in the array of data elements that house the bits.
// While the array is used to store bits, the bits themselves are stored in elements of
// a larger data type.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@rdesc Returns the number of storage elements in the array.
//@xref <c SECBitArray>
template <unsigned int ArraySize_T, class DataType_T>
unsigned int SECBitArray<ArraySize_T, DataType_T>::GetBitStorageElementCount()
{
	return (SECBITARRAY_ELEMENTS(ArraySize_T,DataType_T));
}

//@doc SECBitArray
//@mfunc Retrieves the number of bits per DataType element.
//@rdesc Retrieves the number of bit elements that will fit in each
// element of type DataType_T.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
template <unsigned int ArraySize_T, class DataType_T>
unsigned int SECBitArray<ArraySize_T, DataType_T>::GetBitsPerDataType()
{
	return sizeof(DataType_T) * 8;
}

//@doc SECBitArray
//@mfunc Retrieves the upper bound of the bit array.
//@rdesc Retrieves the number of bit elements in the bit array.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
template <unsigned int ArraySize_T, class DataType_T>
unsigned int SECBitArray<ArraySize_T, DataType_T>::GetUpperBound()
{
	return ArraySize_T - 1;
}

//@doc SECBitArray
//@mfunc Constructs an SECBitArray object.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
template <unsigned int ArraySize_T, class DataType_T>
SECBitArray<ArraySize_T, DataType_T>::SECBitArray()
{
	// Initialize all of the bits to FALSE
	ZeroMemory(&BitArray, GetBitStorageElementCount() * sizeof(DataType_T));
}

template <unsigned int ArraySize_T, class DataType_T>
SECBitArray<ArraySize_T, DataType_T>::~SECBitArray()
{
}

//@doc SECBitArray
//@mfunc Sets or clears a bit in the array.
//@parm unsigned int | nBit | The bit to set.
//@parmopt BOOL | bSet | TRUE | The new value of the bit specified by nBit.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray> <mf SECBitArray::GetBit>
//@end
template <unsigned int ArraySize_T, class DataType_T>
void SECBitArray<ArraySize_T, DataType_T>::SetBit(unsigned int nBit, BOOL bSet /* = TRUE */)
{
	// nBit must be within range
	ASSERT(nBit <= GetUpperBound());

	if(nBit > GetUpperBound())
	{
		return;
	}

	// Which DataType_T is this bit in
	unsigned int nData = nBit / GetBitsPerDataType();

	// Which bit of this DataType in the array corresponds to nBit
	unsigned int nCurrentBit = nBit - (nData * GetBitsPerDataType());

	ASSERT(nCurrentBit >= 0 && nCurrentBit < GetBitsPerDataType());

	// Get this DWORD value
	DataType_T& nDataType = BitArray[nData];

	// Get the mask for this bit
	DataType_T nMask = 1<<nCurrentBit;

	if(bSet)
	{
		nDataType |= nMask;
	}
	else
	{
		nDataType &= ~nMask;
	}
}

template <unsigned int ArraySize_T, class DataType_T>
SECBitArray<ArraySize_T, DataType_T>::SECBitAccessor SECBitArray<ArraySize_T, DataType_T>::operator[](unsigned int nBit)
{
	return SECBitArray<ArraySize_T, DataType_T>::SECBitAccessor(this, nBit);
}

//@doc SECBitArray
//@mfunc Retrieves the value of a particular bit in the array.
//@rdesc TRUE if the bit is set, FALSE if it is not set.
//@syntax BOOL GetBit(unsigned int nBit) const;
//@syntax BOOL operator[](unsigned int nBit) const;
//@parm unsigned int | nBit | The bit to retrieve.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray> <mf SECBitArray::SetBit>
//@end
template <unsigned int ArraySize_T, class DataType_T>
BOOL SECBitArray<ArraySize_T, DataType_T>::GetBit(unsigned int nBit) const
{
	// nBit must be within range
	ASSERT(nBit <= GetUpperBound());

	// Which DataType_T is this bit in
	unsigned int nData = nBit / GetBitsPerDataType();

	// Which bit of this DataType in the array corresponds to nBit
	unsigned int nCurrentBit = nBit - (nData * GetBitsPerDataType());

	ASSERT(nCurrentBit >= 0 && nCurrentBit < GetBitsPerDataType());

	// Get this DWORD value
	DataType_T nDataType = BitArray[nData];

	// Get the mask for this bit
	DataType_T nMask = 1<<nCurrentBit;

	return nDataType & nMask;
}

template <unsigned int ArraySize_T, class DataType_T>
BOOL SECBitArray<ArraySize_T, DataType_T>::operator[](unsigned int nBit) const
{
	return GetBit(nBit);
}

//@doc SECBitArray
//@mfunc Returns TRUE if all the bits in the array are set identically to bAllSet
//@rdesc TRUE if all bits in the array are set to bAllSet, FALSE if they are not.
//@syntax GetArrayBitStates(BOOL bAllSet = FALSE) const
//@parm BOOL | bAllSet | The bit state to test for.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
//@end
template <unsigned int ArraySize_T, class DataType_T>
BOOL SECBitArray<ArraySize_T, DataType_T>::GetArrayBitStates(BOOL bAllSet) const
{
	// Cycle through each bit
	for(unsigned int i = 0; i < ArraySize_T; i++)
	{
		if(GetBit(i) != bAllSet)
		{
			return FALSE;
		}
	}
	// All bits set
	return TRUE;
}

//@doc SECBitArray
//@mfunc Set bits that correspond to the given set of characters.
//@rdesc void
//@parm LPCTSTR | lpszChars | Points to the string in which to place characters.
//@comm This function loops through the set of given characters and uses the
// numeric value of each character as an index into the bit array. Each bit
// that corresponds to a character in the input string is set to TRUE.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
//@end
template <unsigned int ArraySize_T, class DataType_T>
void SECBitArray<ArraySize_T, DataType_T>::ConvertFromChars(LPCTSTR lpszChars)
{
	while(lpszChars != NULL)
	{
		unsigned int nNextChar = _tcsnextc(lpszChars);
		if(nNextChar != 0)
		{
			SetBit(nNextChar);
			lpszChars = _tcsinc(lpszChars);
		}
		else
		{
			lpszChars = NULL;
		}
	}
}

//@doc SECBitArray
//@mfunc Interpret the bit array as character set flags.
//@rdesc void
//@parm CString& | strChars | String in which to place characters.
//@comm This function converts the bit array into a set of characters, where each
// bit position corresponds to the numeric character value and the bit indicates
// if the character is in the set.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
//@end
template <unsigned int ArraySize_T, class DataType_T>
void SECBitArray<ArraySize_T, DataType_T>::ConvertToChars(CString& strChars) const
{
	strChars.Empty();

	for (unsigned int i = 0; i < ArraySize_T; i++)
	{
		if (GetBit(i))
		{
			#ifdef _MBCS
				if(_istlead(LOBYTE(i)))
				{
					TCHAR ch[3] = {LOBYTE(i), HIBYTE(i), _T('\0')};
					strChars += CString(ch);
				}
				else
				{
					#if _MFC_VER >= 0x0700
						strChars += CString(static_cast<wchar_t>(LOBYTE(i)));	
					#else 					
						strChars += CString(LOBYTE(i));	
					#endif
				}
			#else
				strChars += CString(static_cast<unsigned short>(i));
			#endif
		}
	}
}

//@doc SECBitArray
//@mfunc Clears or set all bits in the array.
//@rdesc void
//@parm BOOL | bSet | If non-zero, indicates to set all bits; otherwise, clears
// all bits.
//@tcarg unsigned int | ArraySize_T | The maximum number of bits for the array.
//@tcarg class | DataType_T | The data type used to make up the array (e.g., DWORD, etc.)
//@xref <c SECBitArray>
//@end
template <unsigned int ArraySize_T, class DataType_T>
void SECBitArray<ArraySize_T, DataType_T>::SetBits(BOOL bSet)
{
	for(unsigned int i = 0; i < ArraySize_T; i++)
	{
		SetBit(i, bSet);
	}
}


// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECBITMAPARRAY_H__
