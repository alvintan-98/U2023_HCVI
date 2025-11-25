//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// EV_TextDlog.hxx  --  Dlog class used to log simple text strings.
//                      (e.g., for STDF DTR records)
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_TEXTDLOG_HXX
#define EV_TEXTDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>
#include <evxa/EVX_Types.hxx>

class EV_TextDlog
  : public EV_DlogHeaderBase
{
  public:

    EV_TextDlog(const char *text = NULL, boolean ext_flag = FALSE);
    EV_DATALOG_ENUM GetEvent() { return EV_TEXT_DLOG; }
    boolean GetExtendedOnlyFlag() { return extended_only; }
    void SetExtendedOnlyFlag(boolean flag) { extended_only = flag; }

    const char *GetDlogText() { return dlog_text; }
    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

    void  DebugDump();
    ~EV_TextDlog();

  private:
    char *dlog_text;
    boolean extended_only;
    boolean DoUserDlog(unsigned32 filter_bits, boolean immediate);

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};



//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

