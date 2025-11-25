#ifndef TMS_PACKET_HXX
#define TMS_PACKET_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: TMSFunctionPackets provide simple to use vessels for
//               transporting data between enVision and TMSs.  Virtual
//               tables automatically morph in packing and unpacking, so
//               virtuals can be used on both sides.  Use of extensions
//               allows for complex types to be packed and unpacked with
//               the object.
//  History:     
//    03/04/99 EvB   Created
//    05/22/01 alexk Moved position of virtual table in all packets
//**************************************************************************


#include <stddef.h>
#include <tms/TMSPacketExt.hxx>
#include <tms/TMSPacketTypes.hxx>
#include <mtplib/evx_typedefs.hxx>
#include <netinet/in.h>

class evt_TMSActionPacket;

// New base class for evt_TMSBasePacket
// This class has no data and a declares a virtual function.
// By using this as the base class for evt_TMSBasePacket, the virtual function
// table pointer will be located at the same place for both the 4.2 and 6.1 compiler
class evt_TMSBase {
public:
  evt_TMSBase() {}; 
  virtual void dummy() {};
};


// Base Level (the real one)
// -------------------------------------------------------------------------------------

class evt_TMSBasePacket : public evt_TMSBase {
	protected:
		evt_TMSBasePacket(unsigned int id) {
			packet_id.full_id = id;
			packet_id.sub_id.pc_id = htons(	packet_id.sub_id.pc_id );
			packet_id.sub_id.fp_id = htons( packet_id.sub_id.fp_id );
		}

		evt_TMSBasePacket(evt_PacketClassID pcid, unsigned int fpid) {
			packet_id.sub_id.pc_id = htons( pcid );
			packet_id.sub_id.fp_id = htons( fpid );
		}

	public:
		evt_TMSBasePacket() { }
		~evt_TMSBasePacket() { }

		void  SetIdHostToNet( void )
		{
			packet_id.sub_id.pc_id = htons( packet_id.sub_id.pc_id  );
			packet_id.sub_id.fp_id = htons( packet_id.sub_id.fp_id );
		}

		void  SetIdNetToHost( void )
		{
			packet_id.sub_id.pc_id = ntohs( packet_id.sub_id.pc_id  );
			packet_id.sub_id.fp_id = ntohs( packet_id.sub_id.fp_id );
		}

		unsigned int FunctionID(void) {
			return ntohs( packet_id.sub_id.fp_id );
		}

		unsigned int ClassID(void) {
			return ntohs( packet_id.sub_id.pc_id );
		}

		// Virtuals

		virtual int Sizeof(void) {
			return sizeof(*this);
		}

        //Part of the migration for WorkShop6, all data must be at the end of this
        //class to guarantee that the virtual table is the first data in the class
	private:
		union {
			unsigned32 full_id;
			struct {
				unsigned16 pc_id;
				unsigned16 fp_id;
			} sub_id;
		} packet_id;
};

// TMS Packet Level
// -------------------------------------------------------------------------------------

class evt_TMSFunctionPacket : public evt_TMSBasePacket {
	private:
		// Hide the constructior
		evt_TMSFunctionPacket() { };
		
		// Virtual Pack/Unpack
		virtual void *Pack_Virtual(void) = 0;
		virtual void *Unpack_Virtual(void) = 0;
	protected:
		// Allow people to construct us this way
		evt_TMSFunctionPacket(evt_PacketClassID pcid, unsigned int fpid);
		
		// User defined Pack and Unpack routines
		virtual void PackHook(void) { }
		virtual void UnpackHook(void) { }
	public:
		// Destructor
		~evt_TMSFunctionPacket() { };

		// Standard interface filled in by Autogen-code
		void SetVPtr(void);

		// Pack/Unpack stubs to redirect the virtuals
		inline evt_TMSFunctionPacket *Pack(void);
		inline evt_TMSFunctionPacket *Unpack(void);

		// This is what will get called remotely
		virtual void Execute(evt_TMSActionPacket &reply_packet) = 0;
};

inline evt_TMSFunctionPacket *evt_TMSFunctionPacket::
Pack(void) {
	return (evt_TMSFunctionPacket*) this->Pack_Virtual();
}

inline evt_TMSFunctionPacket *evt_TMSFunctionPacket::
Unpack(void) {
	SetVPtr();
	return (evt_TMSFunctionPacket*) this->Unpack_Virtual();
}

#endif
