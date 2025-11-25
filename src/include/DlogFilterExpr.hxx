#ifndef DLOG_FILTER_EXPR_HXX
#define DLOG_FILTER_EXPR_HXX
//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
//   DlogFilterExpr.hxx:
//
//      Defines the DlogFilterExpr class and various DlogFilterElem classes
//      use to manage filtering of logged data (by TestId, etc.)
//
//   Author:  Mark Zimarowski
//
//////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>

//////////////////////////////////////////////////////////////////////////////
// DlogFilterElem classes.  Used to represent individual elements of a dlog
// filter expression (single integers, a single integer range, a character
// string, etc.)

class DlogFilterElemBase
{
  public:
    enum DLF_ElementType
    {
        DLF_Integer,
        DLF_Range,
        DLF_String
    };

    DlogFilterElemBase();
    virtual ~DlogFilterElemBase();

    virtual boolean Match(int);
    virtual boolean Match(const char *);

    DlogFilterElemBase *GetNext() { return (NextElem); }
    void SetNext(DlogFilterElemBase *elem) { NextElem = elem; }

  private:
    DlogFilterElemBase *NextElem;
};

class DlogFilterElemInt : public DlogFilterElemBase
{
  public:
    DlogFilterElemInt(int val);
    ~DlogFilterElemInt();
    boolean Match(int testval);
    boolean Match(const char *) { return FALSE; }

  private:
    int value;
};


class DlogFilterElemRange : public DlogFilterElemBase
{
  public:
    DlogFilterElemRange(int val1, int val2);
    ~DlogFilterElemRange();
    boolean Match(int testval);
    boolean Match(const char *) { return FALSE; }

  private:
    int min, max;
};


class DlogFilterElemString : public DlogFilterElemBase
{
  public:
    DlogFilterElemString(const char *str);
    ~DlogFilterElemString();
    boolean Match(int) { return FALSE; }
    boolean Match(const char *teststr);

  private:
    char *string;
};



//////////////////////////////////////////////////////////////////////////////
//
// The DlogFilterExpr class.  Used to represent a filter expression made up of
// any number of individual filter expression elements.
//

class DlogFilterExpr
{
  public:
    DlogFilterExpr ();
    DlogFilterExpr(const char *expr);
    ~DlogFilterExpr();

    boolean Match(int testval);

  private:
    void AddElement(DlogFilterElemBase *elem);
    void SetFilterExpr (const char *expr);
    void Clear();

    DlogFilterElemBase *FirstElem;
    DlogFilterElemBase *LastElem;

};

#endif
