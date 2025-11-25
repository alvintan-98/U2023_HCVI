//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_CharacterizeDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_CHARACTERIZEDLOG_HXX
#define EV_CHARACTERIZEDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>
#include <dlog/EV_DlogProgInfo.hxx>
#include "include/ltx_std.h"
#include "mtplib/evx_typedefs.hxx"
#include "include/shmem_struct.h"
/* ***************************************************************************** */
/* For the data value field below, the following values can be found:
   TR_NO_FLOAT     - no measurement made
   BAD_FLOAT_NUMBER    - measurement error
   EV_MIN_CONSTRAINT   - No transition, always failed
   EV_MAX_CONSTRAINT   - No transition, always passed
*/

#define EV_CHAR_MAX_PARAM_NAME_SIZE 128
class EV_CharacterizeDlog
  : public EV_DlogHeaderBase
{
  public:
    EV_CharacterizeDlog (bool allParams = false);
    ~EV_CharacterizeDlog ();

    EV_DATALOG_ENUM GetEvent() { return EV_CHARACTERIZE_DLOG; }
    void  DebugDump();
  private:
    int NumRows;                /* number of rows, each row represents pins & row 0 is a possible group */
    int FlowCharRows;           /* number of rows, when using microflow char */
    int NumColumns;             /* each column represents a point on the Independent Axis */
    char IParam[EV_CHAR_MAX_PARAM_NAME_SIZE];   /* Independent parameter */
    char DParam[EV_CHAR_MAX_PARAM_NAME_SIZE];   /* Dependent parameter */
    const char *ITitle;         /* Independent Axis user Title (Label) */
    const char *DTitle;         /* Dependent Axis user Title (Label) */
    EV_DlogPgid *RowPins;       /* Pin / PinGroup for each Axis */
    float *ColumnValues;        /* Value for each point on Independent Axis */
    const char *Unit;           /* Unit (S, V, A, etc.) of results */
    const char *IndepAxisUnit;  /* Unit (S, V, A, etc.) of varying axis */
    int uFlowRow;               /* Microflow row number, or -1 if not used */
    const char *uFlowObject;    /* Microflow object name */
    const char *uFlowMethod;    /* Microflow Method name */
    boolean LineCharFromuFlow;  /* Char from Microflow in Characterization selections */
    const char **uFlowUnit;     /* Char from Microflow row by row units */
    const char **uFlowParameter;/* Char from Microflow Parameter under characterization */
    const char **uFlowComment;  /* Char from Microflow comment */
    float **Data;               /* array of columns Data[row][column] */

    bool   displayAllParams;    // to display all parameter names in axes
    std::string IndepParams;    // all parameter names of independent axis
    std::string DepParams;      // all parameter names of dependent axis
    std::string Comments;       // to add comments after all rows

    boolean ValidRow (int row) const    { return boolean ((row >= 0) && (row < NumRows)); };
    boolean ValidColumn (int col) const { return boolean ((col >= 0) && (col < NumColumns)); };
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
    boolean DoUserDlog(unsigned32 filter_bits, boolean);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

