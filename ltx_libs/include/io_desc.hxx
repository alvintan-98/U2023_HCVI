//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// io_desc.hxx  -- class description for the "routing table" record  
// 
//////////////////////////////////////////////////////////////////////
#ifndef IO_DESC_HXX
#define IO_DESC_HXX

#include <stdio.h>
#include "classlib/hstring.hxx"
#include "include/evxio.hxx"

class IO_DESC
{
// Members
    SOCK_IPC *csock;       // socket ptr associated with the client
    FILE *fp;
    EV_IO_TYPE io_type;     // type of client
    EV_IO_FLUSH f_type; 
    LWORD strm_list;        // bit encoded streams the client is interested in
    HString *cname;         // name of client
    HString *cpath;
    signed int  my_pid;
    HString* cdisplay;      // where to display
    boolean c_lock;		  // if true then cannot change streamlist for this client.

    
// Methods    
public:
    IO_DESC (const TEXT *name = NULL, const TEXT *path = NULL, const TEXT* display = NULL)
        {
        if (name) cname = new HString(name);
        else      cname = (HString *)NULL;
        if (path) cpath = new HString(path);
        else      cpath = (HString *)NULL;
        if (display) cpath = new HString(display);
        else      cdisplay = (HString *)NULL;
        io_type = EV_IO_TYPE_BEGIN;
        csock = (SOCK_IPC *)NULL;
        fp = (FILE *)NULL;
        f_type = EV_IO_FLUSH_BEGIN;
        strm_list = 0x0;
        my_pid = 0;
	c_lock = false;
        }
    
    IO_DESC (int fd)
        {
        if (fd > 0)
            csock = new SOCK_IPC(fd);
        io_type = EV_IO_TYPE_SOCKET;
        fp = (FILE *)NULL;
        f_type = EV_IO_FLUSH_BEGIN;
        strm_list = DFLT_SOCKET_STRM_LIST;
        cname = (HString *)NULL;
        cpath = (HString *)NULL;
        cdisplay = (HString *)NULL;
        my_pid = 0;
	c_lock = false;
        }

    IO_DESC (const IO_DESC &foo);
    
    ~IO_DESC ()
        { if (fp)
            fclose(fp);
          else if (csock)
              {
              csock->close();
              delete csock;
              }
        if (cpath)
            delete cpath;
        if (cname)
            delete cname;
        if (cdisplay)
            delete cdisplay;
        my_pid = 0;
	c_lock = false;
        }
    //**************************************************************
    char *GetName() { return (char *)cname->data(); }
    BOOL SetName(TEXT *name)
        {
        if (name)
            {
            if (!cname)
                cname = new HString(name);
            else
                cname->set(name);
            return (YES);
            }
        else return (NO);
        }
    BOOL CmpName(const char *name) { if (name) return (*cname == name);
                               else return (NO); }
    //**************************************************************
    char *GetPath()
        {
        if (cpath)
            return (char *)cpath->data();
        return (char *)"";
        }
    BOOL SetPath(TEXT *path)
        {
        if (path)
            {
            if (!cpath)
                cpath = new HString(path);
            else
                cpath->set(path);
            return (YES);
            }
        else return (NO);
        }
    //**************************************************************
    char *GetDisplay()
        {
        if (cdisplay)
            return (char *)cdisplay->data();
        return (char *)"";
        }
    BOOL SetDisplay(TEXT *display)
        {
        if (display)
            {
            if (!cdisplay)
                cdisplay = new HString(display);
            else
                cdisplay->set(display);
            return (YES);
            }
        else return (NO);
        }
    //**************************************************************
    const LWORD GetStrmList() const { return strm_list; }
    int SetStrmList(LWORD list) 
	{ 
	int result = 0;
	if (c_lock == false) 
	    { 
	    strm_list = list; 
	    }
	else 
	    {
	    result = 1;  // give an error.
	    }
	return result;
	}
    //**************************************************************
    const EV_IO_TYPE GetType() const { return io_type; }    
    VOID SetType(EV_IO_TYPE type) { io_type = type; }
    //**************************************************************
    const EV_IO_FLUSH GetfType() const { return f_type; }    
    VOID SetfType(EV_IO_FLUSH type) { f_type = type; }
    //**************************************************************
    SOCK_IPC *SockPtr() { return csock; }
    const int GetSid() { if (csock) return csock->sid();
                         else return (0);}
    //**************************************************************
    FILE *Fptr() const { return fp; }
    VOID SetFptr(FILE *fptr) { if (fptr) fp = fptr; }
    //**************************************************************
      void SetPid( signed int the_id ) { my_pid = the_id; }
      const long GetPid( void ) const { return my_pid; }
    //**************************************************************
    const boolean GetLock() const { return c_lock; }
    VOID SetLock(boolean lock) { c_lock = lock; }
    //**************************************************************
};

// IO_DESC_ELEM
class IO_DESC_PTR_ELEM : public LIST_ELEM
{
public:
    VOID destruct (VOID *elem)                // deletes any memory used by elem 
        {
        fakey = (IO_DESC **)elem;
        destruction(*fakey);
        }     
    WORD rtn_flags()             // returns flags indicating what routines are present
        { return (LIST_ELEM_DESTRUCT); }

private:
    VOID destruction(IO_DESC *elem)
        { delete elem; }

    IO_DESC **fakey;
};

extern IO_DESC_PTR_ELEM io_desc_ptr_elem;// declared in evxio.cxx

DEFINE_LIST (IO_DESC *, IO_DESC_LIST, &io_desc_ptr_elem);
//DEFINE_LIST (IO_DESC *, IO_DESC_LIST, NULL);


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

