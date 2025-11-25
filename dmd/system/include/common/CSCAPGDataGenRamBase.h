#ifndef CSCAPGDATAGENRAMBASE_H_HEADER_INCLUDED
#define CSCAPGDATAGENRAMBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGDataGenRamBase.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.1
//
//  Date:        05/16/06
//
//  Author:      Monte Waite
//
//  Description: Objects that describe the OMNI I data
//               generator RAM that is 64-entries deep.
//               This is the base object that can be
//               passed to the Service layer.
//
//  The m_transpose member of CSCAPGDataGenRamBlockBase has been
//  added to improve the efficiency of hardware writes to the Data
//  Generator RAM.  M_transpose is the transposition of the
//  m_dataGenRamRow data in the m_dataGenRamSets vector.
//
//  m_transpose ----> 0: (UINT*) ptr to row 0 at (RowSize + 0 * m_dataGenRamSets.size())
//                    1: (UINT*) ptr to row 1 at (RowSize + 1 * m_dataGenRamSets.size())
//                       ...
//     (RowSize - 1)  8: (UINT*) ptr to row 8 at (RowSize + 8 * m_dataGenRamSets.size())
//     (RowSize)      9: (array of UINTS, length m_dataGenRamSets.size(), target of 0)
//                   N1: (array of UINTS, length m_dataGenRamSets.size(), target of 1)
//                   N2: (array of UINTS, length m_dataGenRamSets.size(), target of 2)
//                   N3: (array of UINTS, length m_dataGenRamSets.size(), target of 3)
//                   N4: (array of UINTS, length m_dataGenRamSets.size(), target of 4)
//                   N5: (array of UINTS, length m_dataGenRamSets.size(), target of 5)
//                   N6: (array of UINTS, length m_dataGenRamSets.size(), target of 6)
//                   N7: (array of UINTS, length m_dataGenRamSets.size(), target of 7)
//                   N8: (array of UINTS, length m_dataGenRamSets.size(), target of 8)
//
//     N1 = RowSize + 1 * m_dataGenRamSets.size()
//     N2 = RowSize + 2 * m_dataGenRamSets.size()
//     ...
//     N8 = RowSize + 8 * m_dataGenRamSets.size()
//
//     RowSize == 9
//
//--------------------------------------------------------------

#include <string>
#include <vector>

// m_addr: bit 31 set for OUTWORD variable,
//         bit 30 set for  INWORD variable.
//
struct CSCAPGDataGenRamSetBase
{
	static const int RowSize = 9;  // nine UINTs per DataGenRam entry

	std::string  m_name;
	unsigned int m_addr;
	unsigned int m_dataGenRamRow[RowSize];

};

struct CSCAPGDataGenRamBlockBase
{
	enum {
		RT_DG_M = 1,
		RT_DG_N,
		RT_DG_ALL
	};

	unsigned int m_omni;
	unsigned int m_dataGen;  // RT_DG_M, RT_DG_N, or RT_DG_ALL

	std::vector<CSCAPGDataGenRamSetBase> m_dataGenRamSets;

	unsigned int   m_lengthTransRow;  // length of rows in m_transpose
	unsigned int** m_transpose;       // transpose of the row data

	~CSCAPGDataGenRamBlockBase();

	void createTranspose();

};

#endif // CSCAPGDATAGENRAMBASE_H_HEADER_INCLUDED
