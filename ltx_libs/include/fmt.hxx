#ifdef CLASS_DOC
NAME 
    fmt.hxx - i/o format classes 

BASE CLASS
    LL_ENTRY - for keeping format packets in a linked list.  See ll.hxx .

SYNOPSIS 
    VOID       *data (VOID *, DLC_VAL &val, STS &sts)
    DL_VAL_TYP  dtyp()
    WORD        flags ()
    WORD        fmt_type() const 
    VOID       *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts)
    VOID       *format (STRM &strm, VOID *data, STS & sts)
    INT         fwidth() 
    WORD        key ()
    INT         prec() 
    VOID        print (STRM &, STS &); 
    FMT_REC    *make_copy ()
    FMT_REC    *make_scalar ()
    VOID        read (STRM &strm, STS &sts)
    VOID        set_default()
    VOID        set_type ( WORD in_type ) 
    INT         size ()
    VOID       *skip (VOID *, STS &sts)
    INT         unit() 
    VOID        write (STRM &strm, STS &sts=sts_die)

DATA TYPES 
    STRM    -- stream to output to
    TEXT    -- text string to format data into
    STS     -- returned status

DESCRIPTION

    The FMT_REC and all its derivatives are classes used to format dlog data.  To use    
    correctly one would need a list of format packets ( a linked list of derivatives
    of FMT_REC, for example FMT_INT_REC->FMT_BREC->FMT_CSREC and so on) and a stream
    of dlog data which the format records describe.  To format the data you would get
    the first format packet and call the data function to return the formatted value
    and advance the pointer.  See EXAMPLES below for a more detailed example.
    
    This class has been used indirectly to implement the format records in the dlog
    server (DL_FORMAT_RT).  The DL_FMT_RECs use the FMT_LST class, which is simply
    a linked list of format packets.  When manipulating the dlog data the FMT_REC
    class specifies all details of the data for purposes of formatting to output,
    retreiving the value and/or various attributes ( field width, precision, units).

METHODS 

    VOID *data (VOID *, DLC_VAL &val, STS &sts)

        data() interpretes the current data item using the information in the 
        format record.  It initializes DL_VAL to correctly describe the data. 
        Some data types are stored as a pointer in DL_VAL.  In this case, the 
        pointer is directly into data -- a new buffer is not allocated.  The 
        pointer will be valid as long as the corresponding dlog record is  
        valid.   
   
        Note that the first LWORD pointed to by the array pointer is 
        always the length of the array in bytes.  The array begins immediately 
        following the length.
   
        It returns a pointer to the next data item in the record.   
  
    DL_VAL_TYP  dtyp()

        Returns the data type of the format record as a DL_VAL_TYP.  See 
        "include/dlog_access.h" for a list of DL_VAL_TYPs and their meanings.

    WORD flags ()
    
        Returns the flags for the current format packet pointed to.  See
        "include/fiofct.h" for the list of available flags and the structure of
        each type of format packet.

    WORD fmt_type()
    
        Returns the type of format packet this packet is.  See "include/fiofct.h"
        for a list of format types.

    VOID *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts)

        format() formats the current data item according to the format.  It returns 
        the position of the next data item in the record.  If the buffer overflows
        it is truncated without error.  The formatted data is put in the text buffer
        buff.

    VOID *format (STRM &strm, VOID *data, STS & sts)
   
        format() formats the current data item according to the format and prints it
        to the specified stream.  It returns the position of the next data item  
        in the record.   

    INT fwidth() 

        Returns the field with of the data this format packet applies to.

    WORD key ()

        Returns the key associated with the data this format packet applies to.

    INT prec() 

        Returns the precision of the data this format packet applies to.

    VOID print (STRM &, STS &); 

        Dumps the contents of the format packet ( not the data it applies to )
        to the specified stream.  This would be used for debugging purposes.

    FMT_REC *make_copy ()

        Returns a newly allocated copy of the format packet.  This would be used
        to make a new linked list of format packets that would not be dependent
        on an existing list.

    FMT_REC *make_scalar ()

        Returns a format packet that is a scalar of the same type as the array
        this current format packet represents.  Implemented only for format packets
        that represent arrays.

    VOID read (STRM &strm, STS &sts)
    
        Read the format packet in from the stream specified.  NOTE:  these are mostly
        inline methods in this file. 

    VOID set_default()

        set_default() sets the format record to its default state.  This 
        allows it to be used to format a piece of data in the default manner.
        Looking at these is a good way to see what each format packet consists of.

    VOID set_type ( WORD in_type ) 

        Sets the type class variable for the format packet.  This would generally
        be used by the S when creating a new packet from a packet passed
        in.  Use of this routine in other circumstances will most likely ruin the 
        format packet entirely and render it unusable.

    INT size ()

        Returns the size of the format packet itself.

    VOID *skip (VOID *, STS &sts)
   
        skip() skips over the current data item and returns the address of 
        the next item in the data.  data is a pointer into the data portion 
        of a dlog record.  The determination of how much data to skip is made 
        based on the data type.  The data type is known by the type of the 
        format record.

    INT unit() 

        Returns the units of the data this format packet applies to.

    VOID write (STRM &strm, STS &sts=sts_die)
        
        Writes the format packet to the specified stream.  See read above.

EXAMPLES 

    Examples of use of the format records can be found in dlc/dlog_format.cxx, in
    any routine that formats a dlog record.  Here is a short example.

        FMT_REC     *fmt_rec;     // will point to each format packet in turn
        FMT_LST     *fmts;        // linked list of format packets
        VOID        *data = args; // stream of dlog data
   
        for (fmt_rec = fmts.iterate(); fmt_rec; fmt_rec = fmts.next()) 
            { 
            data = fmt_rec->format (strm, data, sts);    
            if (!sts.ok()) 
                return;
            }

SEE ALSO 

    include/dlog_access.h
    include/fiofct.h
    include/fmt_lst.hxx
    dlc/dlog_format.cxx
    
KEYWORDS 

 format packet  - information that describes one piece of data in a dlog record
 format list    - list of format packets that fully describes a dlog record

REVISION HISTORY 

    95-12-04    nonny   spr 6991 - redid for FMT_CSREC (now
                                   in fmt.cxx) to quiet purify
    95-11-04    nonny   set str=NULL in ~FMT_CSREC
    15-feb-95   alam    Fixed of FMT_CSREC to properly delete str
    29-Mar-94   sherryl Modified to compile on Sun, made some forward declarations.
    25-Aug-92   sherryl Added ~FMT_CSREC and virtual ~FMT_REC().
    19-May-92   sherryl Added FMT_TNAME_REC::get_tnum method.
    29-Apr-92   sherryl added constructor to FMT_CSREC to set string to comment
                        fixed FMT_CSREC::size to return size of constant string as well
    07-Jan-92   sherryl made the dtyp methods inlines
    20-Dec-91   sherryl added is_tname_fmt and FMT_TNAME_REC::format_string methods
    04-Oct-91   sherryl added CLASS_DOC comments
    14-Aug-91   sherryl added constructors and  make_copy for all types
                        and reimplemented size. Make_scalar was added for types
                        that come from the TC as 'value' arrays in dlog_mc statements
                        (ie: WORD, LWORD, FLOAT, DOUBLE )
    09-Aug-91   sherryl added method flags() for all records
    11-Jul-91   JHP     Added virtual methods fwidth() and prec()
    02-Jul-91   sherryl added method fmt_type() for all records for use with standard
                        data records
    19-Jun-91   sherryl added all support for FMT_TNAME_REC
    18-Apr-91   JHP     added format (STRM)
    12-Feb-91   Alla    Added members key(),skip(),data() for every format record class
      earlier   jhp     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC
 
#ifndef FMTHXX 
#define FMTHXX 
 
#include <util/ltx_trans_path.h>
#include <stdio.h> 

#include "include/dlog_access.h"

#include "include/fiofct.h"
#include "include/io.h"
#include "include/gen_ltx2.h"
#include "include/fmt.h"
#include "include/ll.hxx"
#include "include/strm.hxx" 
#include "include/dlc_val.hxx"
#include "include/sts.hxx"

// forward definition of class
class DLC_VAL; 
class DL_INPUT;

class FMT_WORD_IAREC;
class FMT_LCOUNT_IAREC;
class FMT_LWORD_IAREC;
class FMT_LWORD_IAREC;
class FMT_FLOAT_RAREC;
class FMT_DOUBLE_RAREC;

// 
// Default format values 
//
const COUNT DEFAULT_BASE        = 10;
const WORD  DEFAULT_FLAGS       = 0x0000; 
const COUNT DEFAULT_SCALAR_FW   = 1;            // so there is no preceeding blank
const COUNT DEFAULT_FW          = 0;
const COUNT DEFAULT_KEY         = 0; 
const COUNT DEFAULT_UNIT_MOD    = 0;
const COUNT DEFAULT_PRECISION   = -1;
const COUNT DEFAULT_LW          = 0;

// 
// Base class for all the format records 
// 
class FMT_REC : public LL_ENTRY                                                      
    {
    WORD    type;                                       // format record type
public: 
    virtual ~FMT_REC() {};
    virtual INT         size () = 0;
    virtual VOID        print (STRM &, STS &); 
    virtual VOID        write (STRM &strm, STS &sts=sts_die) = 0;
    virtual VOID        read (STRM &strm, STS &sts) = 0;
    virtual WORD        flags () = 0;                   //returns flags
    virtual WORD        key () = 0;                     //returns key number, 0 -if none 
    virtual INT         unit() { return (U_NONE); }     // default for formats w/out unit modifiers
    virtual INT         fwidth() { return (-1); } 
    virtual INT         prec() { return (-1); }
    virtual VOID        *skip (VOID *, STS &sts=sts_die) = 0; //returns address of the next data 
    virtual VOID        *data (VOID *, DLC_VAL &val, STS &sts=sts_die) = 0;
    virtual VOID        set_default() = 0;                    // sets the format to its default values
    virtual VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts) = 0;
    virtual VOID        *format (STRM &strm, VOID *data, STS & sts) = 0;
    virtual VOID        *format_string (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts);
    virtual FMT_REC     *make_copy () = 0;
    virtual FMT_REC     *make_scalar ();
    WORD                fmt_type() const { return ( type ); }    
    VOID                set_type ( WORD in_type ) { type = in_type; }
    virtual DL_VAL_TYP  dtyp() = 0;    
    friend FMT_REC      *read_fmt_rec (STRM &, STS &);
    virtual BOOL        is_tname_fmt () { return NO; }
    };
 

DEFINE_LL (FMT_REC); 
extern VOID write_fmt_list (FMT_REC_LL *, STRM &, STS &);


// 
//  Format record class for the integer types.  Since each integer type shares 
//  the same dlog format record, all of the methods that depend on that are 
//  implemented here.  Methods that depend on the data type are implemented 
//  in derivations specific to the type.  
//  

class FMT_GEN_IREC : public FMT_REC { 
protected:
    IO_IREC     fmt; 
friend class FMT_WORD_IAREC;  // this is a friend so make_scalar can assign to fmt directly
friend class FMT_LCOUNT_IAREC;
friend class FMT_LWORD_IAREC;
public: 
        FMT_GEN_IREC () {}
        FMT_GEN_IREC ( FMT_GEN_IREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    virtual FMT_REC *make_copy () = 0;
//    VOID            *saddr() { return (&fmt); }
    INT             size()   { return (sizeof (fmt)); }
    VOID            read (STRM &strm, STS &sts) 
                        { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID            write (STRM &strm, STS &sts)
                        { strm.write (&fmt, sizeof (fmt), sts); }
    VOID            print (STRM &, STS &); 
    WORD            flags () { return (fmt.flags);}                                        
    WORD            key ()   { return (fmt.key);}                                        
    INT             unit()   { return (fmt.unit_mod); }
    INT             fwidth() { return (fmt.fw); }
    virtual VOID    *skip (VOID *data, STS &sts=sts_die) = 0; 
    virtual VOID    *data (VOID *data, DLC_VAL &val,STS &sts=sts_die) = 0;
    virtual VOID    *format (TEXT *buff, LCOUNT buflen, VOID *data, STS &) = 0;
    virtual VOID    *format (STRM &strm, VOID *data, STS & sts) = 0;
    VOID            set_default();
    DL_VAL_TYP      dtyp() = 0;
    }; 
 
class FMT_LWORD_REC : public FMT_GEN_IREC { 
friend class FMT_LWORD_IAREC;
public: 
    FMT_LWORD_REC () {}
    FMT_LWORD_REC ( FMT_LWORD_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC     *make_copy () { return ( new FMT_LWORD_REC ( this ) ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_LWORD); }

    }; 
 
class FMT_INT_REC : public FMT_GEN_IREC { 
public: 
        FMT_INT_REC () {}
    FMT_INT_REC ( FMT_INT_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC     *make_copy () { return new FMT_INT_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_INTEGER); }
    }; 
 
class FMT_WORD_REC : public FMT_GEN_IREC { 
public: 
        FMT_WORD_REC () {}
    FMT_WORD_REC ( FMT_WORD_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_WORD_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_WORD); }

    }; 

class FMT_SHORT_REC : public FMT_GEN_IREC { 
public: 
        FMT_SHORT_REC () {}
    FMT_SHORT_REC ( FMT_SHORT_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_SHORT_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_SHORT); }
    }; 

// 
//  Format record class for the real types.  Since each real type shares 
//  the same dlog format record, all of the methods that depend on that are 
//  implemented here.  Methods that depend on the data type are implemented 
//  in derivations specific to the type.  
//  

class FMT_GEN_RREC : public FMT_REC {               
protected:
    IO_RREC     fmt; 
friend class FMT_FLOAT_RAREC;  // this is a friend so make_scalar can assign to fmt directly
friend class FMT_DOUBLE_RAREC;
public: 
        FMT_GEN_RREC () {}
    FMT_GEN_RREC ( FMT_GEN_RREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    virtual FMT_REC *make_copy () = 0;
//    VOID            *saddr() { return (&fmt); }
    INT             size()   { return (sizeof (fmt)); }
    VOID            read (STRM &strm, STS &sts) 
                        { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID            write (STRM &strm, STS &sts)
                        { strm.write (&fmt, sizeof (fmt), sts); }
    VOID            print (STRM &, STS &);  
    WORD            flags () { return (fmt.flags);}                                        
    WORD            key ()   { return (fmt.key);}                                        
    INT             unit()   { return (fmt.unit_mod); }
    INT             fwidth() { return (fmt.fw); }
    INT             prec()   { return (fmt.precision); }
    virtual VOID    *skip (VOID *data, STS &sts=sts_die) = 0; 
    virtual VOID    *data (VOID *data, DLC_VAL &val,STS &sts=sts_die) = 0; 
    virtual VOID    *format (TEXT *buff, LCOUNT buflen, VOID *data, STS &) = 0;
    virtual VOID        *format (STRM &strm, VOID *data, STS & sts) = 0;
    VOID            set_default();
    DL_VAL_TYP      dtyp() = 0;
    };

class FMT_FLOAT_REC : public FMT_GEN_RREC { 
public: 
    FMT_FLOAT_REC () {}
    FMT_FLOAT_REC ( FMT_FLOAT_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_FLOAT_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_FLOAT); }
    }; 
 
class FMT_DOUBLE_REC : public FMT_GEN_RREC { 
public: 
    FMT_DOUBLE_REC () {}
    FMT_DOUBLE_REC ( FMT_DOUBLE_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_DOUBLE_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_DOUBLE); }
    }; 

// 
// Boolean format class 
//

class FMT_BREC : public FMT_REC { 
protected:
    IO_BREC     fmt; 
public: 
    FMT_BREC () {}
    FMT_BREC ( FMT_BREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_BREC ( this ) ; }
    INT         size()   { return (sizeof (fmt)); }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID        write (STRM &strm, STS &sts)
                    { strm.write (&fmt, sizeof (fmt), sts); }
    VOID        print (STRM &, STS &); 
    WORD        flags () { return (fmt.flags);}                                        
    WORD        key ()   { return (fmt.key);}                                        
    INT         fwidth()    { return (fmt.fw); }
    VOID        *skip (VOID *data, STS & );
    VOID        *data (VOID *data , DLC_VAL &val,STS &);
    VOID        set_default();
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_BOOLEAN); }
    };

// 
//  Format record class for the list and set types.  Since these types share
//  the same dlog format record, all of the methods that depend on that are 
//  implemented here.  Methods that depend on the data type are implemented 
//  in derivations specific to the type.  
//  
 
class FMT_GEN_LREC : public FMT_REC { 
protected:
    IO_LREC     fmt; 
public: 
        FMT_GEN_LREC () {}
    FMT_GEN_LREC ( FMT_GEN_LREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    virtual FMT_REC *make_copy () = 0;
    INT             size()   { return (sizeof (fmt)); }
    VOID            read (STRM &strm, STS &sts) 
                        { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID            write (STRM &strm, STS &sts)
                        { strm.write (&fmt, sizeof (fmt), sts); }
    VOID            print (STRM &, STS &); 
    WORD            flags () { return (fmt.flags);}                                        
    WORD            key ()   { return (fmt.key);}                                        
    INT             fwidth() { return (fmt.fw); }
    virtual VOID    *skip (VOID *data, STS &sts=sts_die) = 0; 
    virtual VOID    *data (VOID *data, DLC_VAL &val,STS &sts=sts_die) = 0;
    virtual VOID    *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts) = 0;
    virtual VOID    *format (STRM &strm, VOID *data, STS & sts) = 0;
    VOID            set_default();
    DL_VAL_TYP      dtyp() = 0;
    }; 
 
class FMT_LIST_REC : public FMT_GEN_LREC { 
public: 
    FMT_LIST_REC () {}
    FMT_LIST_REC ( FMT_LIST_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_LIST_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &);  
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_LIST); }

    }; 

class FMT_SET_REC : public FMT_GEN_LREC { 
public: 
    FMT_SET_REC () {}
    FMT_SET_REC ( FMT_SET_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_SET_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_SET); }
    }; 

// 
// Format record class for strings 
// 

class FMT_SREC : public FMT_REC { 
protected:
    IO_SREC     fmt; 
public:
    FMT_SREC () {}
    FMT_SREC ( FMT_SREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_SREC ( this ) ; }
    VOID        *saddr() { return (&fmt); }
    INT         size()   { return (sizeof (fmt)); }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID        write (STRM &strm, STS &sts)
                    { strm.write (&fmt, sizeof (fmt), sts); }
    VOID        print (STRM &, STS &);
    WORD        flags () { return (fmt.flags);}                                        
    WORD        key ()   { return (fmt.key);}                                        
    INT         fwidth() { return (fmt.fw); }
    VOID        *skip (VOID *data, STS &sts=sts_die);
    VOID        *data (VOID *data, DLC_VAL &val,STS &sts=sts_die);
    VOID        set_default();
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_STRING); }
    }; 
 
class FMT_TNAME_REC : public FMT_SREC {
    DL_INPUT    *glbl; // global data containing TNAME_TBL
public: 
    FMT_TNAME_REC () { crash ( STS_ERROR,"Should not use empty constructor for FMT_TNAME_REC" ); }
    FMT_TNAME_REC ( FMT_SREC *fmt_rec, DL_INPUT *glbl_input)
                    { fmt = *(IO_SREC *)fmt_rec->saddr(); glbl = glbl_input;  set_type (fmt_rec->fmt_type()); }
    FMT_TNAME_REC ( FMT_TNAME_REC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; glbl = val->glbl; }
    FMT_REC *make_copy () { return new FMT_TNAME_REC ( this ) ; }
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val, STS &); 
    VOID        *get_tnum (VOID *data, LCOUNT &testnum, STS &); 
    VOID        *get_tname (VOID *data, TEXT *testname); 
    VOID        *skip_tname (VOID *data ) ;
    VOID        print (STRM &, STS &) ;
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    VOID        *format_string (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    DL_VAL_TYP  dtyp() { return (DL_STRING); }
    BOOL        is_tname_fmt () { return YES; }
    }; 

class FMT_CSREC : public FMT_REC                           //constant string format record
    { 
protected:
    IO_CSREC_H  fmt; 
    TEXT        *str;
public:
    FMT_CSREC () {}
    FMT_CSREC ( FMT_CSREC const *val );
    FMT_CSREC ( TEXT const *comment );
    ~FMT_CSREC ( ) { if (str)
                                   {
                                   delete [] str;
                                   str = NULL;
                                   }
                              };
    FMT_REC *make_copy () { return new FMT_CSREC ( this ) ; }
    INT         size()   { return (sizeof (fmt) + strlen(str)); }
    VOID        print (STRM &, STS &); 
    VOID        read (STRM &, STS &); 
    VOID        write (STRM &, STS &);
    WORD        flags () { return (fmt.flags);}                                        
    WORD        key ()   { return (fmt.key);}                                        
    VOID        *skip (VOID *data, STS &);
    VOID        *data (VOID *data, DLC_VAL &val,STS &);
    VOID        set_default();
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp(){ return (DL_STRING); } 
    }; 
 
// 
// classes of arrays of integer types. Type specific derivations are necessary to implement 
// the data routine (because it is not the same for each type
//
class FMT_IAREC : public FMT_REC { 
protected:
public: 
    IO_IAREC    fmt;  
        FMT_IAREC () {}
    FMT_IAREC ( FMT_IAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    virtual FMT_REC *make_copy () = 0;
    INT             size()   { return (sizeof (fmt)); }
    VOID            read (STRM &strm, STS &sts) 
                        { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID            write (STRM &strm, STS &sts)
                        { strm.write (&fmt, sizeof (fmt), sts); }
    VOID            print (STRM &, STS &);  
    WORD            flags () { return (fmt.flags);}                                        
    WORD            key ()   { return (fmt.key);}                                        
    INT             unit()   { return (fmt.unit_mod); }
    INT             fwidth() { return (fmt.fw); }
    VOID            *skip (VOID *data, STS &sts=sts_die);
    virtual VOID    *data (VOID *data, DLC_VAL &val,STS &sts=sts_die) = 0; 
    virtual VOID    *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts) = 0;
    virtual VOID        *format (STRM &strm, VOID *data, STS & sts) = 0;
    VOID            set_default();
    DL_VAL_TYP      dtyp() = 0;
    }; 
 
class FMT_COUNT_IAREC : public FMT_IAREC { public: 
    FMT_COUNT_IAREC () {}
    FMT_COUNT_IAREC ( FMT_COUNT_IAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_COUNT_IAREC ( this ) ; }
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_SHORT_ARR); } 
    };

class FMT_WORD_IAREC : public FMT_IAREC { public:
    FMT_WORD_IAREC () {}
    FMT_WORD_IAREC ( FMT_WORD_IAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_WORD_IAREC ( this ) ; }
    FMT_REC     *make_scalar ();
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_WORD_ARR); } 
    };

class FMT_LCOUNT_IAREC : public FMT_IAREC { public:
    FMT_LCOUNT_IAREC () {}
    FMT_LCOUNT_IAREC ( FMT_LCOUNT_IAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_LCOUNT_IAREC ( this ) ; }
    FMT_REC     *make_scalar ();
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_INT_ARR); } 
    };

class FMT_LWORD_IAREC : public FMT_IAREC { public: 
    FMT_LWORD_IAREC () {}
    FMT_LWORD_IAREC ( FMT_LWORD_IAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_LWORD_IAREC ( this ) ; }
    FMT_REC     *make_scalar ();
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_LWORD_ARR); } 
    };


// 
// Arrays of real types. Type specific derivations are necessary to implement 
// the data routine (because it is not the same for each type
// 

class FMT_RAREC : public FMT_REC { 
protected:
    IO_RAREC    fmt;
public: 
        FMT_RAREC () {}
    FMT_RAREC ( FMT_RAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    virtual FMT_REC *make_copy () = 0;
    INT             size()   { return (sizeof (fmt)); }
    VOID            read (STRM &strm, STS &sts) 
                        { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID            write (STRM &strm, STS &sts)
                        { strm.write (&fmt, sizeof (fmt), sts); }
    VOID            print (STRM &, STS &);
    WORD            flags () { return (fmt.flags);}                                        
    WORD            key ()   { return (fmt.key);}                                        
    INT             unit()   { return (fmt.unit_mod); }
    INT             fwidth() { return (fmt.fw); }
    INT             prec()   { return (fmt.precision); }
    VOID            *skip (VOID *data, STS &sts=sts_die); 
    virtual VOID    *data (VOID *data, DLC_VAL &val,STS &sts=sts_die) = 0;
    virtual VOID    *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts) = 0;
    virtual VOID    *format (STRM &strm, VOID *data, STS & sts) = 0;
    VOID            set_default();
    DL_VAL_TYP      dtyp() = 0;
    }; 
 
class FMT_FLOAT_RAREC : public FMT_RAREC { public:
    FMT_FLOAT_RAREC () {}
    FMT_FLOAT_RAREC ( FMT_FLOAT_RAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_FLOAT_RAREC ( this ) ; }
    FMT_REC     *make_scalar ();
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_FLT_ARR); } 
    };

class FMT_DOUBLE_RAREC : public FMT_RAREC { public:
    FMT_DOUBLE_RAREC () {}
    FMT_DOUBLE_RAREC ( FMT_DOUBLE_RAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_DOUBLE_RAREC ( this ) ; }
    FMT_REC     *make_scalar ();
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_DBL_ARR); } 
    };
// 
// arrays of lists and sets. Type specific derivations are necessary to implement 
// the data routine (because it is not the same for each type
//

class FMT_LAREC : public FMT_REC { 
protected:
    IO_LAREC    fmt; 
public:  
        FMT_LAREC () {}
    FMT_LAREC ( FMT_LAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    virtual FMT_REC *make_copy () = 0;
    INT         size()   { return (sizeof (fmt)); }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID        write (STRM &strm, STS &sts)
                    { strm.write (&fmt, sizeof (fmt), sts); }
    VOID        print (STRM &, STS &);  
    WORD        flags () { return (fmt.flags);}                                        
    WORD        key ()   { return (fmt.key);}                                        
    INT         fwidth() { return (fmt.fw); }
    VOID        *skip (VOID *data, STS &sts=sts_die); 
    VOID        *data (VOID *data, DLC_VAL &val,STS &sts=sts_die) = 0;
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts) = 0;
    VOID        *format (STRM &strm, VOID *data, STS & sts) = 0;
    VOID        set_default();
    VOID        set_default (WORD elem_size);
    DL_VAL_TYP  dtyp() = 0;
    }; 
 
class FMT_LIST_AREC : public FMT_LAREC { public: 
    FMT_LIST_AREC () {}
    FMT_LIST_AREC ( FMT_LIST_AREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_LIST_AREC ( this ) ; }
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_LIST_ARR); }
    };

class FMT_SET_AREC : public FMT_LAREC { public: 
    FMT_SET_AREC () {}
    FMT_SET_AREC ( FMT_SET_AREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_SET_AREC ( this ) ; }
    VOID        *data (VOID *data, DLC_VAL &val, STS &sts); 
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    DL_VAL_TYP  dtyp() { return (DL_SET_ARR); }
    };

// 
// Arrays of strings 
// 
class FMT_SAREC : public FMT_REC { 
protected:
    IO_SAREC    fmt; 
public: 
        FMT_SAREC () {}
    FMT_SAREC ( FMT_SAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC *make_copy () { return new FMT_SAREC ( this ) ; }
    INT         size()   { return (sizeof (fmt)); }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID        write (STRM &strm, STS &sts)
                    { strm.write (&fmt, sizeof (fmt), sts); }
    VOID        print (STRM &, STS &); 
    WORD        flags () { return (fmt.flags);}                                        
    WORD        key ()   { return (fmt.key);}                                        
    INT         fwidth() { return (fmt.fw); }
    VOID        *skip (VOID *data, STS &sts=sts_die); 
    VOID        *data (VOID *data, DLC_VAL &val,STS &sts=sts_die);
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    VOID        set_default ();
    VOID        set_default (WORD elem_size);
    DL_VAL_TYP  dtyp() { return (DL_STR_ARR); }
    }; 
 
// 
// arrays of booleans 
//
class FMT_BAREC : public FMT_REC { 
protected:
    IO_BAREC    fmt;
public: 
    FMT_BAREC () {}
    FMT_BAREC ( FMT_BAREC const *val ) { set_type ( val->fmt_type()); fmt = val->fmt; }
    FMT_REC     *make_copy () { return new FMT_BAREC ( this ) ; }
    INT         size()   { return (sizeof (fmt)); }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (&fmt, sizeof (fmt), sts); } 
    VOID        write (STRM &strm, STS &sts)
                    { strm.write (&fmt, sizeof (fmt), sts); }
    VOID        print (STRM &, STS &); 
    WORD        flags () { return (fmt.flags);}                                        
    WORD        key ()   { return (fmt.key);}                                        
    INT         fwidth() { return (fmt.fw); }
    VOID        *skip (VOID *data, STS &sts=sts_die); 
    VOID        *data (VOID *data, DLC_VAL &val,STS &sts=sts_die);
    VOID        *format (TEXT *buff, LCOUNT buflen, VOID *data, STS & sts); 
    VOID        *format (STRM &strm, VOID *data, STS & sts);
    VOID        set_default();
    DL_VAL_TYP  dtyp() { return (DL_BOOL_ARR); }
    }; 
 
#endif
