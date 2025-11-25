
#ifndef WAVEFORM_ARRAY_HXX
#define WAVEFORM_ARRAY_HXX

#include <string.h>
#include <tr_typedefs.h>


#include <array_typedefs.hxx>

#define EVW_TR_GO_TO_MALLOC     4                       /* number of transitions where flat becomes malloced array */


/* ***************************************************************************** */

template <class T> class EVW_ResizeableShmptr {
    public:
	EVW_ResizeableShmptr () : NumAlloc (EVW_TR_GO_TO_MALLOC)
           { memset (ptrs, char (0), sizeof(ptrs)); }

	~EVW_ResizeableShmptr (); 

	void PreSize (int, const ev_ShmDebugInfo &debugInfo);

	BaseSharedShmP<T> *GetArray () const;

	int NumAlloced () const { return NumAlloc; }

	boolean IsMalloc () const { return boolean (NumAlloc > EVW_TR_GO_TO_MALLOC); }

    private:
	BaseSharedShmP<T> ptrs[EVW_TR_GO_TO_MALLOC];
	ShmP< BaseSharedShmP<T> > mptrs;
	
	short NumAlloc; 
};

template <class T> EVW_ResizeableShmptr<T>::
~EVW_ResizeableShmptr () 
{ 
  if (IsMalloc ()) {
    mptrs.free ();
    mptrs.Zap ();
  }
  NumAlloc = 0;
}

// Template source has to be included in the files instantiating the template.
// We might want to put the source in its own file, but for now this will do.
template <class T> void EVW_ResizeableShmptr<T>::
PreSize (int where, const ev_ShmDebugInfo &debugInfo)
{
    if (where >= NumAlloc) {
	EVW_ResizeableShmptr *Ptr = (EVW_ResizeableShmptr *) this;
	int AllocNum = (where + EVW_TR_GO_TO_MALLOC) - (where % EVW_TR_GO_TO_MALLOC);
	int NewBytes = AllocNum * sizeof (BaseSharedShmP<T>);
	int OldBytes = NumAlloc * sizeof (BaseSharedShmP<T>);
	ShmP < BaseSharedShmP<T> > temp;
	temp.malloc (NewBytes, debugInfo);
	BaseSharedShmP<T> *New = temp.dref ();
	BaseSharedShmP<T> *Old = GetArray ();
	memcpy (New, Old, OldBytes);
	memset (&New[NumAlloc], char (0), NewBytes - OldBytes);
	if (IsMalloc ()) {
	    Ptr -> mptrs.free ();
	    Ptr -> mptrs.Zap ();
	}
	Ptr -> NumAlloc = AllocNum;
	Ptr -> mptrs = temp;
	temp.Zap ();
    }
}

template <class T> BaseSharedShmP<T> *EVW_ResizeableShmptr<T>::
GetArray () const
{ 
  return (NumAlloc <= EVW_TR_GO_TO_MALLOC) ? (BaseSharedShmP<T> *)&ptrs : mptrs.dref (); 
}

/* ***************************************************************************** */

class EVW_ResizeableByte {
    public:
	EVW_ResizeableByte (unsigned8 def_data = 0);
	EVW_ResizeableByte (const EVW_ResizeableByte &other, const ev_ShmDebugInfo &debugInfo);
	~EVW_ResizeableByte ();

	void PreSize (int, const ev_ShmDebugInfo &debugInfo);
	void PreSet (unsigned8 preset_data);
	unsigned8 *GetArray () const;
	int NumAlloced () const;
	unsigned GetDefault () const;
	boolean IsMalloc () const;

        const EVW_ResizeableByte &Assign(const EVW_ResizeableByte &other,
				         const ev_ShmDebugInfo &debugInfo);

    private:

	unsigned8 bytes[EVW_TR_GO_TO_MALLOC];
	Unsigned8Ptr mbytes;

	unsigned8 NumAlloc; 
	unsigned8 DefData;

        // not implemented
        EVW_ResizeableByte (const EVW_ResizeableByte &);
        void operator = (const EVW_ResizeableByte &);
};
inline boolean EVW_ResizeableByte::IsMalloc () const	{ return boolean (NumAlloc > EVW_TR_GO_TO_MALLOC); };
inline void EVW_ResizeableByte::PreSet (unsigned8 preset_data) { memset (GetArray (), preset_data, NumAlloc); }
inline int EVW_ResizeableByte::NumAlloced () const	{ return NumAlloc; };
inline unsigned EVW_ResizeableByte::GetDefault () const	{ return DefData; };

/* ***************************************************************************** */

class EVW_ResizeableShort {
    public:
	EVW_ResizeableShort (unsigned8 def_data = 0);
	~EVW_ResizeableShort ();

	void PreSize (int, const ev_ShmDebugInfo &debugInfo);
	unsigned16 *GetArray () const;
	int NumAlloced () const;
	unsigned GetDefault () const;
	boolean IsMalloc () const;
    private:
  
	unsigned16 bytes[EVW_TR_GO_TO_MALLOC];
	Unsigned16Ptr mbytes;
  
	unsigned8 NumAlloc; 
	unsigned8 DefData;
};
inline boolean EVW_ResizeableShort::IsMalloc () const		{ return boolean (NumAlloc > EVW_TR_GO_TO_MALLOC); };
inline int EVW_ResizeableShort::NumAlloced () const		{ return NumAlloc; };

/* ***************************************************************************** */

#endif
