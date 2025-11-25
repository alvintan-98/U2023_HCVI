#ifndef __VectorLabel_h__
#define __VectorLabel_h__

#include "PatternDll.h"
#include "Label.h"
#include "VectorReferenceList.h"

#define VL_DEFINED   0x01
#define VL_LOCAL     0x02
#define VL_PATTERN   0x04 
#define VL_WAVE      0x10
#define VL_SCAN      0x20

class PatternExport VectorLabel : public Label
{
 public:

     // create;
     VectorLabel();

     VectorLabel(const char        *name,
		 unsigned char      vlType,
		 unsigned int      offset = 0);

     // copy;
     VectorLabel(const VectorLabel &vl);

     // Parse [ \t]* <label>: ;
     VectorLabel(char            **line, 
		 MsgList          *ml, 
		 const SourceFile *sf       = (const SourceFile *)0, 
		 const SourceLine *sl       = (const SourceLine *)0);

     // Parse [ \t]* .extern <label> ;
     //       [ \t]* .wave   <label> ;
     // if cont != null, <label> can be parsed as <label>, <label>, <label> by higher level parser ;
     VectorLabel(SourceFile       *sf,
		 MsgList          *ml,
		 bool             *cont = (bool *)0);

     // constructor for Parse - used for new .extern <label1>, <label2> or .wave <label1>, <label2>
     VectorLabel(char            **line, 
		 MsgList          *ml, 
		 int               external,
		 const SourceFile *sf       = (const SourceFile *)0,
		 const SourceLine *sl       = (const SourceLine *)0,
		 bool             *cont     = (bool             *)0);

 private:

     void  Parse(char            **line, 
		 MsgList          *ml, 
		 int               external,
		 const SourceFile *sf,
		 const SourceLine *sl,
		 bool             *cont     = (bool             *)0);

 public:
     // load from binary file;
     VectorLabel(istream           *in,
		 MsgList           *ml);


#ifdef TEST_VectorLabel
     // writes <name> <sp>
     void          WriteASCIIRef  (ostream *out)          const;
#endif

     unsigned char Type           (void)                  const;

     bool          IsDefined      (void)                  const;
     bool          IsLocal        (void)                  const;
     bool          IsGlobal       (void)                  const;
     bool          IsPattern      (void)                  const;
     bool          IsWave         (void)                  const;
     bool          IsScan         (void)                  const;
     bool          IsWaveform     (void)                  const;
     // returns sizeof vector label not including the ':';
     // may not have leading whitespace!!;
     // legal syntx is <label>: ;
     static unsigned int IsVectorLabel(const char *s);

     bool          SameVectorLabel(const VectorLabel &vl) const;

     bool          SameLabel      (const VectorLabel &vl) const;

     bool          SameType       (const VectorLabel &vl) const;
     bool          SameType       (unsigned char type)    const;

     bool          SameOffset     (const VectorLabel &vl) const;
     bool          SameOffset     (unsigned int offset)  const;

     bool          operator==     (const VectorLabel &vl) const;
     bool          operator!=     (const VectorLabel &vl) const;

     bool          operator==     (const Label       &l)  const;
     bool          operator==     (const char        *s)  const;
     bool          operator!=     (const Label       &l)  const;
     bool          operator!=     (const char        *s)  const;

     bool          operator==     (unsigned char type)    const;
     bool          operator!=     (unsigned char type)    const;

     bool          operator==     (unsigned int offset)  const;
     bool          operator!=     (unsigned int offset)  const;

     unsigned int Offset         (void)                  const;
     void          Offset         (unsigned int offset);
     void          IncrOffset     (unsigned int offset);

     unsigned int PhysicalAddress(void)                  const;


     unsigned int operator=      (unsigned int offset);
     unsigned int operator+=     (unsigned int offset);

     static bool   IsDirective    (const char *line);

     // use with extremete caution!!;
     void            ConvertToLocalName   (const char *preFix);

#ifdef TEST_VectorLabel
     // VectorReferenceList access;
     unsigned int          NumVectorReferences(void)                  const;
#endif

     const VectorReference *FirstVectorReference(void)                 const;

     const VectorReference *AddVectorReference  (unsigned int offset);
     // comparison;
     bool SameVectorReferenceList(const VectorReferenceList &vrl)  const;

     bool operator==(const VectorReferenceList &vrl) const;
     bool operator!=(const VectorReferenceList &vrl) const;

 protected:
     const VectorLabel &operator=(const VectorLabel &vl);

 private:

     void Init(void)                     
	  {
	       m_offset     = 0;
	       m_type       = 0;
	       m_physAddr   = 0;
	  }

     uint32_t            m_offset;
     unsigned char       m_type;
     unsigned int       m_physAddr;
     VectorReferenceList m_vrl;
};

#endif
