#ifndef __ExecMode_h__
#define __ExecMode_h__

#include "PatternDll.h"
#include "SourceFile.h"

typedef enum 
{
     MSD_PATTERN_EXEC_SVM = 0,
     MSD_PATTERN_EXEC_DVM,
     MSD_PATTERN_EXEC_LAST           // Leave last
} MsdPatternExecMode;

struct MsdPatternExecModeList
{
    MsdPatternExecMode execMode;
    string execModeString;
    unsigned int ddType;
};

class PatternExport PatternExecMode {
public:
    // copy;
    PatternExecMode (const PatternExecMode &execMode);

    // create;
    PatternExecMode (MsdPatternExecMode execMode = MSD_PATTERN_EXEC_SVM);

    // parse channel Map directive :=
    //  [ \t]* .mode[ \t]* <svm> | <dvm>'\0' 
    PatternExecMode (SourceFile *sf, MsgList *ml);

    // create from binary file;
    PatternExecMode(istream *in, MsgList *ml);


    // member access;
    MsdPatternExecMode GetExecMode() const {return m_execMode;}

    // comparision;
    bool SameExecMode(const PatternExecMode &mode) const {return mode.m_execMode == m_execMode;}
    bool SameExecMode(MsdPatternExecMode mode) const {return mode == m_execMode;}

    bool operator== (const PatternExecMode &mode) const {return SameExecMode(mode);}

    bool operator!= (const PatternExecMode &mode) const {return !SameExecMode(mode);}

    static const string DIRECTIVE_TOKEN;
    static bool IsDirective  (const char *line);
protected:
    MsdPatternExecMode m_execMode;
    static MsdPatternExecModeList m_execModeList[];
};

#endif  //__ExecMode_h__

