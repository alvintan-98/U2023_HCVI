#ifndef __NumericArg_h__
#define __NumericArg_h__

#include "PatternDll.h"
#include "VectorLabelList.h"

typedef enum
{
     NUMERICARG_NONE         = 0x00, // none;
     NUMERICARG_RELOFFSET    = 0x01, // reloffset;
     NUMERICARG_ABSNUMBER    = 0x02, // number;
     NUMERICARG_VECTORLABEL  = 0x03 // lookup;
} NumericArgType;

extern const char RELATIVE_PREFIX[];

class PatternExport NumericArg 
{
 public:

     // create;
     NumericArg(NumericArgType     type,
		signed int               value);

     // copy;
     NumericArg(const NumericArg &numericArg);

     // parse;
     // [ \t]* . [\ t]* [(+|-)] [ \t]* [0-9]+;
     //        <vector label> | <pattern label>;
     //        [0-9]+;
     NumericArg(char             **line,
		MsgList           *ml,
		VectorLabelList   *vl,
		unsigned int      curOffset,
		const SourceFile  *sf     = (const SourceFile *)0,
		const SourceLine  *sl     = (const SourceLine *)0,
		unsigned char      vlType = VL_LOCAL);

     // load from binary file;
     NumericArg(istream          *in,
		MsgList          *ml,
		NumericArgType    type);

     bool            SameNumericArg       (const NumericArg &na)     const;

     bool            SameNumericArgType   (const NumericArg &na)     const;
     bool            SameNumericArgType   (NumericArgType    naType) const;
			
                                      
     bool            SameNumericArgValue  (const NumericArg &na)     const;
     bool            SameNumericArgValue  (signed int              value)  const;

     bool            operator==           (const NumericArg &na)     const;
     bool            operator==           (NumericArgType    naType) const;
     bool            operator==           (signed int              value)  const;

     bool            operator!=           (const NumericArg &na)     const;
     bool            operator!=           (NumericArgType    naType) const;
     bool            operator!=           (signed int              value)  const;
     static void Parse     (unsigned char    *type,
			    signed int              *value,
			    char             **line,
			    MsgList           *ml,
			    VectorLabelList   *vl,
			    unsigned int      curOffset,
			    const SourceFile  *sf     = (const SourceFile *)0,
			    const SourceLine  *sl     = (const SourceLine *)0,
			    unsigned char      vlType = VL_LOCAL);

     static void     WriteASCII (const unsigned char   *type,
				 const signed int            *value,
				 ostream               *out,
				 const VectorLabelList *vll,
				 unsigned int          curOffset);

     unsigned char    *GetNumericArgTypeData (void);
     signed int             *GetNumericArgValueData(void);

     const NumericArg &operator=(const NumericArg &numericArg);

 private:

     void Init(void) { m_numericArgType = (unsigned char)NUMERICARG_NONE; 
     m_value          = 0;
     }

     unsigned char  m_numericArgType;
     signed int           m_value;

};

#endif
