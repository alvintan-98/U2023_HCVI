#ifndef __PatternInfo_h__
#define __PatternInfo_h__


#include "PatternDll.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"

#if defined(NEW_BUILD)
#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <stdio.h>


using std::istream ;
using std::ostream ;
using std::string ;
#else
#include <iostream>
#include <fstream>
#endif


class PatternExport PatternInfo
{
 public:

     // create;
     PatternInfo();

     // copy;
     PatternInfo(const PatternInfo &pi);

     // Load from binary file;
     PatternInfo(istream *in,
		 MsgList *ml);

     ~PatternInfo();


     // member access;
     unsigned int NumChannelsInPattern(unsigned int n);

     unsigned int NumTotalVectors     (unsigned int n);
     unsigned int NumSVMVectors       (unsigned int n);

     unsigned int NumLVMVectors       (unsigned int n);

     unsigned int NumScanPatterns     (unsigned int n);

     unsigned int NumScanVectors      (unsigned int n);


     void          SuitableForVLSI     (bool          tf);

     // comparison;
     bool          SamePatternInfo     (const PatternInfo &pi) const;

     bool          operator==          (const PatternInfo &pi) const;
     bool          operator!=          (const PatternInfo &pi) const;

 protected:

     const PatternInfo &operator=(const PatternInfo &pi);

 private:

     void Init(void) 
	  { 
	       m_numChannelsInPattern = 0;
	       m_numTotalVectors      = 0;
	       m_numSVMVectors        = 0;
	       m_numLVMVectors        = 0;
	       m_numScanPatterns      = 0;
	       m_numScanVectors       = 0;
	       m_VLSI                 = true;
	  }

     unsigned int m_numChannelsInPattern;
     unsigned int m_numTotalVectors;
     unsigned int m_numSVMVectors;
     unsigned int m_numLVMVectors;
     unsigned int m_numScanPatterns;
     unsigned int m_numScanVectors;
     bool          m_VLSI;
};

#endif
