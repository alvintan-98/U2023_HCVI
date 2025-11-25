#ifndef TMS_PACKET_EXT_HXX
#define TMS_PACKET_EXT_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Function packet extensions, these allow complex data-types
//               to be added to TMSFunctionPackets easily.  The extension is
//               a wrapper meant to pack, unpack and get the size of the
//               underlying data.
//  History:     
//    03/04/99 EvB Created
//
//**************************************************************************


// Doing it with defines isn't pretty, but it's much more straight forward than
// doing it any other way.  Other ways would require us to have more data stored
// in the objects and gets messy because it requires a virtual layer.  All in all
// it would require more overhead in processor and memory than it's worth.  If you
// need to add more arguments, make entries for all the types up through the number
// of arguments you need.

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <mtplib/evx_typedefs.hxx>
#include <tms/TMSPacket.hxx>
#include <netinet/in.h>

// There is no memory.h in VxWorks (for memcpy)
#ifdef TMS
#include <string.h>
#else
#include <memory.h>
#endif

// Define the Pack method:
//   This creates a TYPE:Pack() method.  This method will create a copy of the
//   object type TYPE as a contiguous block suitable for transport.  This assumes
//   that all variable size data is through Packet Extensions. The "this->Pack__vtl()"
//   forces it to use the virtual table instead of a direct call.

#define EXT_PACK_FUNC(TYPE,CXT,ARG) \
	public: TYPE* Pack(void) { \
		return (TYPE*) this->Pack_Virtual(); \
	} \
	private: void* Pack_Virtual(void) { \
		PackHook(); \
		evt_TMSPackContext CXT( Sizeof() ); \
		CXT.Shove(this, sizeof(*this)); \
		ARG; \
		return  (void*) CXT.Base(); \
	}

// Define the Unpack method:
//   This creates a TYPE:Pack() method.  This method will create a copy of the
//   object type TYPE as a contiguous block suitable for transport.  This assumes
//   that all variable size data is through Packet Extensions.  The
//   "this->Unpack__vtl()" forces it to use the virtual table instead of a direct
//   call.

#define EXT_UNPACK_FUNC(TYPE,ARG) \
	public: TYPE* Unpack(void) { \
		SetVPtr(); \
		return (TYPE*) this->Unpack_Virtual(); \
	} \
	private: void* Unpack_Virtual(void) { \
		UnpackHook(); \
		ARG; \
		return (void*) this; \
	}

// Define the common interface:
//   If you really need to do something different with these you can, otherwise it's
//   best to stick with them as they are.

#define EXT_INTERFACE() \
	public: int Sizeof(void) { \
	return sizeof(*this) + SizeofData(); \
	}

	
// Define the extension:
//   This will create three methods... TYPE::Pack(), TYPE::Unpack(), and
//   TYPE::SizeofData().  These functions can be used for transporting data.

#define EXT_DEFINE0(TYPE) \
	EXT_PACK_FUNC(TYPE, cxt, 0) \
	EXT_UNPACK_FUNC(TYPE, 0) \
	public: int SizeofData(void) { return 0; }
#define EXT_DEFINE1(TYPE,ARGT1,ARG1) \
	ARGT1 ARG1; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK1(TYPE,cxt,ARG1) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK1(ARG1) ) \
	public: int SizeofData(void) { return EXT_SIZEOF1(ARG1); }
#define EXT_DEFINE2(TYPE,ARGT1,ARG1,ARGT2,ARG2) \
 	ARGT1 ARG1; ARGT2 ARG2; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK2(TYPE,cxt,ARG1,ARG2) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK2(ARG1,ARG2) ) \
	public: int SizeofData(void) { return EXT_SIZEOF2(ARG1,ARG2); }
#define EXT_DEFINE3(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK3(TYPE,cxt,ARG1,ARG2,ARG3) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK3(ARG1,ARG2,ARG3) ) \
	public: int SizeofData(void) { return EXT_SIZEOF3(ARG1,ARG2,ARG3); }
#define EXT_DEFINE4(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3,ARGT4,ARG4) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; ARGT4 ARG4; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK4(TYPE,cxt,ARG1,ARG2,ARG3,ARG4) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK4(ARG1,ARG2,ARG3,ARG4) ) \
	public: int SizeofData(void) { return EXT_SIZEOF4(ARG1,ARG2,ARG3,ARG4); }
#define EXT_DEFINE5(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3,ARGT4,ARG4,ARGT5,ARG5) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; ARGT4 ARG4; ARGT5 ARG5; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK5(TYPE,cxt,ARG1,ARG2,ARG3,ARG4,ARG5) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK5(ARG1,ARG2,ARG3,ARG4,ARG5) ) \
	public: int SizeofData(void) { return EXT_SIZEOF5(ARG1,ARG2,ARG3,ARG4,ARG5); }
#define EXT_DEFINE6(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3,ARGT4,ARG4,ARGT5,ARG5,ARGT6,ARG6) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; ARGT4 ARG4; ARGT5 ARG5; ARGT6 ARG6; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK6(TYPE,cxt,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK6(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) ) \
	public: int SizeofData(void) { return EXT_SIZEOF6(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6); }
#define EXT_DEFINE7(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3,ARGT4,ARG4,ARGT5,ARG5,ARGT6,ARG6,ARGT7,ARG7) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; ARGT4 ARG4; ARGT5 ARG5; ARGT6 ARG6; ARGT7 ARG7; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK7(TYPE,cxt,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK7(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) ) \
	public: int SizeofData(void) { return EXT_SIZEOF7(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7); }
#define EXT_DEFINE8(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3,ARGT4,ARG4,ARGT5,ARG5,ARGT6,ARG6,ARGT7,ARG7,ARGT8,ARG8) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; ARGT4 ARG4; ARGT5 ARG5; ARGT6 ARG6; ARGT7 ARG7; ARGT8 ARG8; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK8(TYPE,cxt,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK8(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) ) \
	public: int SizeofData(void) { return EXT_SIZEOF8(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8); }
#define EXT_DEFINE9(TYPE,ARGT1,ARG1,ARGT2,ARG2,ARGT3,ARG3,ARGT4,ARG4,ARGT5,ARG5,ARGT6,ARG6,ARGT7,ARG7,ARGT8,ARG8,ARGT9,ARG9) \
	ARGT1 ARG1; ARGT2 ARG2; ARGT3 ARG3; ARGT4 ARG4; ARGT5 ARG5; ARGT6 ARG6; ARGT7 ARG7; ARGT8 ARG8; ARGT9 ARG9; \
	EXT_PACK_FUNC(TYPE, cxt, EXT_PACK9(TYPE,cxt,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8,ARG9) ) \
	EXT_UNPACK_FUNC(TYPE, EXT_UNPACK9(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8,ARG9) ) \
	public: int SizeofData(void) { return EXT_SIZEOF9(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8,ARG9); }


// Get the compound size:
//   Go through a list of objects and add up their size.

#define EXT_SIZEOF1(ARG) ARG.Sizeof()
#define EXT_SIZEOF2(ARG1,ARG2) EXT_SIZEOF1(ARG1) + EXT_SIZEOF1(ARG2) 
#define EXT_SIZEOF3(ARG1,ARG2,ARG3) EXT_SIZEOF2(ARG1,ARG2) + EXT_SIZEOF1(ARG3) 
#define EXT_SIZEOF4(ARG1,ARG2,ARG3,ARG4) EXT_SIZEOF3(ARG1,ARG2,ARG3) + EXT_SIZEOF1(ARG4) 
#define EXT_SIZEOF5(ARG1,ARG2,ARG3,ARG4,ARG5) EXT_SIZEOF4(ARG1,ARG2,ARG3,ARG4) + EXT_SIZEOF1(ARG5) 
#define EXT_SIZEOF6(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) EXT_SIZEOF5(ARG1,ARG2,ARG3,ARG4,ARG5) + EXT_SIZEOF1(ARG6) 
#define EXT_SIZEOF7(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) EXT_SIZEOF6(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) + EXT_SIZEOF1(ARG7) 
#define EXT_SIZEOF8(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) EXT_SIZEOF7(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) + EXT_SIZEOF1(ARG8) 
#define EXT_SIZEOF9(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8,ARG9) EXT_SIZEOF8(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) + EXT_SIZEOF1(ARG9) 

// Pack all objects:
//   Set the pointer to the new block of data in the new copy of ourself and convert
//   it to an offset.

#define EXT_PACK1(TYPE,CXT,ARG) \
    ( (TYPE*) CXT.Base() )->ARG.SetPointer( ARG.Pack(CXT) ); \
    ( (TYPE*) CXT.Base() )->ARG.ConvertToOffset()
#define EXT_PACK2(TYPE,CXT,ARG1,ARG2) EXT_PACK1(TYPE,CXT,ARG1) ; EXT_PACK1(TYPE,CXT,ARG2)
#define EXT_PACK3(TYPE,CXT,ARG1,ARG2,ARG3) EXT_PACK2(TYPE,CXT,ARG1,ARG2) ; EXT_PACK1(TYPE,CXT,ARG3) 
#define EXT_PACK4(TYPE,CXT,ARG1,ARG2,ARG3,ARG4) EXT_PACK3(TYPE,CXT,ARG1,ARG2,ARG3) ; EXT_PACK1(TYPE,CXT,ARG4) 
#define EXT_PACK5(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5) EXT_PACK4(TYPE,CXT,ARG1,ARG2,ARG3,ARG4) ; EXT_PACK1(TYPE,CXT,ARG5) 
#define EXT_PACK6(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) EXT_PACK5(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5) ; EXT_PACK1(TYPE,CXT,ARG6) 
#define EXT_PACK7(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) EXT_PACK6(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) ; EXT_PACK1(TYPE,CXT,ARG7) 
#define EXT_PACK8(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) EXT_PACK7(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) ; EXT_PACK1(TYPE,CXT,ARG8) 
#define EXT_PACK9(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8,ARG9) EXT_PACK8(TYPE,CXT,ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) ; EXT_PACK1(TYPE,CXT,ARG9) 

// Unpack all objects:
//   Since we aren't resetting this to a pointer, it is still copyable unless someone
//   modifies the pointers to data.  If we are really going to do anything in unpack
//   this should call Unpack() and set it's pointer to the returned value, but as we
//   aren't going to do anything, I have no code.  In the case this changes, change
//   the EXT_UNPACK1 macro to read:
//
//   #define EXT_UNPACK1(ARG) ARG.SetPointer( ARG.Unpack() )
//

#define EXT_UNPACK1(ARG)
#define EXT_UNPACK2(ARG1,ARG2) EXT_UNPACK1(ARG1) ; EXT_UNPACK1(ARG2) 
#define EXT_UNPACK3(ARG1,ARG2,ARG3) EXT_UNPACK2(ARG1,ARG2) ; EXT_UNPACK1(ARG3) 
#define EXT_UNPACK4(ARG1,ARG2,ARG3,ARG4) EXT_UNPACK3(ARG1,ARG2,ARG3) ; EXT_UNPACK1(ARG4) 
#define EXT_UNPACK5(ARG1,ARG2,ARG3,ARG4,ARG5) EXT_UNPACK4(ARG1,ARG2,ARG3,ARG4) ; EXT_UNPACK1(ARG5) 
#define EXT_UNPACK6(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) EXT_UNPACK5(ARG1,ARG2,ARG3,ARG4,ARG5) ; EXT_UNPACK1(ARG6) 
#define EXT_UNPACK7(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) EXT_UNPACK6(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6) ; EXT_UNPACK1(ARG7) 
#define EXT_UNPACK8(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) EXT_UNPACK7(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7) ; EXT_UNPACK1(ARG8) 
#define EXT_UNPACK9(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8,ARG9) EXT_UNPACK8(ARG1,ARG2,ARG3,ARG4,ARG5,ARG6,ARG7,ARG8) ; EXT_UNPACK1(ARG9) 

//	NOTE :	members that go over the socket are maintained in network byte order (Big_Endian)
//			within the class.

// evt_TMSPackContext:
//   This class is used for holding on to a temporary block of memory used for packing.
//   It supplies fuinctionality for relocating data in an iterative manner.

class evt_TMSPackContext {
	private:
		char *mem_base;
		char *mem_ptr;
		int   mem_size;
	private:
		evt_TMSPackContext();
	public:
		evt_TMSPackContext(int size) : mem_size(size) 
		{
			mem_base = (char *) malloc (mem_size);
			mem_ptr  = mem_base;
		}

		int Sizeof(void) 
		{
			return mem_size;
		}

		void* Base(void) 
		{
			return (void*) mem_base;
		}

		void* Write(void *data, int len) 
		{
			if( ( mem_ptr - mem_base + len ) > mem_size )
				return NULL;

			memcpy(mem_ptr, data, len);
			return (void*) mem_ptr;
		}

		void* Shove(void *data, int len); 

		//
		//	BEWARE:  CONSTRUCTOR allocates memory but do not deallocate in the DESTRUCTOR
		//			 IT SEEMS THE array is used even after the DESTRUCTOR has been called
		//			 ??
		//
		~evt_TMSPackContext() { }
};

// evt_TMSPacketExt:
//   This is the functionality for a Packet Extension.  It allows for the pointer
//   to actually be represented internally as an offset or a pointer depending on
//   its use.  
//
//   This isn't a very secure class, but to do all the messy stuff we need it must
//   essentially be public.  I know this allows people to do evil things to us,
//   but since friends aren't inherited, there is no other way to allow for the
//   proper visibility.

class evt_TMSPacketExt {
	protected:
		union location_t {
			const void           *pointer;
			int32           offset;				//	network byte order
		} location;

#if 0
		struct info_t {
// May17,04 When increasing elements in enum please update corresponding bit-fields as well.		
			enum ExtLocType {
				ExtensionPointer = 0,
				ExtensionOffset
			};
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.			
			ExtLocType     	 type   :  2;
			unsigned int     filler : 30;
		} info;
#else
		enum ExtLocType {
			ExtensionPointer = 0,
			ExtensionOffset
		};
		ExtLocType    info;
#endif
	public:
		void SetPointer(const void *ptr) 
		{
#if 0
			info.type = info_t::ExtensionPointer;
			location.pointer = ptr;
#else
			info = ExtensionPointer;
			*((int32 *)(&info)) = htonl( *((int32 *)(&info)) );
			location.pointer = ptr;
#endif
		}

		void SetOffset(int32 off) {
#if 0
			info.type       = info_t::ExtensionOffset;
			location.offset = off;
#else
			info  = ExtensionOffset;
			*((int32 *)(&info)) = htonl( *((int32 *)(&info)) );
			location.offset = htonl( off );
#endif
		}

		void ConvertToOffset(void) 
		{
#if 0
			if( info.type == info_t::ExtensionPointer && location.offset ) {
				location.offset -= (int32) this;
			}
 			info.type = info_t::ExtensionOffset;
#else
			if( (ntohl( *((int32 *)(&info)) ) == ExtensionPointer) && location.offset ) {
				location.offset -= (int32) this;
				location.offset = htonl( location.offset );
			}
 			info = ExtensionOffset;
			*((int32 *)(&info)) = htonl( *((int32 *)(&info)) );
#endif
		}

		inline int32 Offset(void) 
		{
#if 0
			if( info.type == info_t::ExtensionPointer ) {
				if( !location.offset )
					return 0;
				else
					return location.offset - (int32) this;
			}
			return location.offset;
#else
			if( ntohl( *((int32 *)(&info)) ) == ExtensionPointer ) {
				if( !location.offset )
					return 0;
				else
					return ntohl( location.offset ) - (int32) this;
			}
			return ntohl( location.offset );
#endif
		}

		inline const void* Pointer(void) 
		{
#if 0
			if ( info.type != info_t::ExtensionOffset )
				 return location.pointer;
			else if ( !location.offset  )
				 return NULL;
			else
				 return (const void *)( (char *) this + location.offset );
#else
			if ( ntohl( *((int32 *)(&info)) ) != ExtensionOffset )
			{
				return location.pointer;
			}
			else if ( !location.offset  )
			{
				return NULL;
			}
			else
			{
				return (const void *)( (char *) this + ntohl( location.offset ) );
			}
#endif
		}

		int Sizeof(void) { return 0; }

		void* Pack(evt_TMSPackContext &) { return NULL; }

		void* Unpack(void) { return NULL; }
		
		evt_TMSPacketExt() 
		{
#if 0
			memset( &location, 0, sizeof( location ));
			memset( &info, 0, sizeof( info ));
			location.pointer = NULL;
			info.type = info_t::ExtensionPointer;
#else
			memset( &location, 0, sizeof( location ));
			location.pointer = NULL;
			info = ExtensionPointer;
#endif
		}

		~evt_TMSPacketExt() { }
};

//**************************************************************************
//
//	     				  Extension Wrapper Classes 
//
//**************************************************************************
//
// NOTE:  Because Sizeof() is called quite commonly, you want to avoid
//        having complex code in it, uless you cache it somehow.
//
//**************************************************************************

// Array wrapper class template

template <class T> class evt_ArrayExt : public evt_TMSPacketExt {
	private:
		unsigned32 length;
	public:
		inline T *Pointer(void) {
			return (T*) evt_TMSPacketExt::Pointer();
		}

		inline void SetPointer(void *ptr) {
			evt_TMSPacketExt::SetPointer( ptr );
		}

		void SetPointer(T *ptr, unsigned32 len) {
			length = len;
			evt_TMSPacketExt::SetPointer( (void*) ptr);
		}

		int Sizeof(void) {
			return length * sizeof(T);
		}

		inline unsigned32 Length(void) {
			return length;
		}

		void* Pack(evt_TMSPackContext &cxt) {
			T* ptr = Pointer();
			return ( ptr != NULL ) ? (cxt.Shove( ptr, Sizeof() )) : NULL;
		}

		void* Unpack() {
			return Pointer();
		}

		T& operator[] (int iter) {
			return (T&) Pointer()[iter];
		}

		inline operator T*() {
			return Pointer();
		}

		evt_ArrayExt() : length(0) { }

		evt_ArrayExt(T *arr, unsigned32 len) : length(len) {
			evt_TMSPacketExt::SetPointer( (void*) arr );
		}

		~evt_ArrayExt() { }
};


// String wrapper class

#include <string.h>

class evt_StringExt : public evt_TMSPacketExt {
	public:
		char *Pointer(void) {
			return (char*) evt_TMSPacketExt::Pointer();
		}

		int Sizeof(void);

		void* Pack(evt_TMSPackContext &cxt);

		void* Unpack() {
			return Pointer();
		}

		inline operator char*(void) {
			return Pointer();
		}

		evt_StringExt() 
		{ 
		}

		evt_StringExt(const char *str) 
		{
			SetPointer( str );
		}

		~evt_StringExt() { }
};

// Wrapper Class and enums for errors

enum evt_ErrorLevel {
	TMS_EL_None = 0,				   // No error
	TMS_EL_Warning,					   // Warning: action successful, extra info
	TMS_EL_Partial,					   // Partial: action partially successful
	TMS_EL_Error,					   // Error: action unsuccessful
	TMS_EL_Fatal					   // Fatal: action caused a major fault
};

enum evt_ErrorCode {
	TMS_EC_None = 0,				   // No error
	TMS_EC_Unimplemented,			   // Unimplemented Packet
	TMS_EC_Compile,                    // Error in compilation
	TMS_EC_Data                        // Error reading or writing data
};

class evt_ErrorExt : public evt_StringExt {
	private:
		evt_ErrorLevel      err_level;
		evt_ErrorCode       err_code;
	public:
		inline operator int(void) {
			return err_code == 0 && err_level == 0;
		}

		inline evt_ErrorLevel ErrorLevel(void) {
			return err_level;
		}

		inline evt_ErrorCode ErrorCode(void) {
			return err_code;
		}
		
		inline char* ErrorString(void) {
			return (char*) Pointer();
		}

		evt_ErrorExt() : err_level(TMS_EL_None), err_code(TMS_EC_None) { }

		evt_ErrorExt(evt_ErrorLevel elvl, evt_ErrorCode ecode) :
				err_level(elvl), err_code(ecode) {
		}

		evt_ErrorExt(evt_ErrorLevel elvl, evt_ErrorCode ecode, const char *str) :
				evt_StringExt(str), err_level(elvl), err_code(ecode) {
		}

		~evt_ErrorExt() { }
};

#endif /* TMS_PACKET_EXT_HXX */

