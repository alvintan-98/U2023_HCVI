#ifndef EV_ACTION_PACKET_HXX
#define EV_ACTION_PACKET_HXX
#include <stdio.h>
#include <tr_typedefs.h>
#include <string.h>
#include <primitives.h>
#include <synchro_config.h>

#define evBASEWORD	unsigned short

#if defined(PHASE_TPA)
#define TM_ADDR     (ev_LBUS_Pointer + 0xC00000)         /* TM specific address    */
#define CR_ADDR     (ev_LBUS_Pointer + 0xC80000)          /* Crate specific address */
#else
#define TM_ADDR     0xC0C00000          /* TM specific address    */
#define CR_ADDR     0xC0C80000          /* Crate specific address */
#endif
#define TM_VME_ADDR 0xC0C00000

enum ev_FunctionArgDataType {
    FADT_Unknown = 0,
    FADT_Preswapped,
    FADT_Int8,
    FADT_Int16,
    FADT_Int32,
    FADT_Int64,
    FADT_Float,
    FADT_Double
};

class ev_FunctionArgument
{
	public:
		ev_FunctionArgument(int datasize, ev_FunctionArgDataType dtype,
				    evBASEWORD *ptr, boolean copy = TRUE);
		ev_FunctionArgument(unsigned int data);
		
		~ev_FunctionArgument();

		int Fill(evBASEWORD *ptr);

		int SizeOf() { return Size; } // in short words (16 bit words)
		void DebugDump();

	private:
		void Init(int datasize, ev_FunctionArgDataType dtype,
			  evBASEWORD *ptr, boolean copy);
		void Init(unsigned int data);

		evBASEWORD *Data;
		unsigned short Size;
		bool IsPointer:1;
		bool IsCopy:1;
		ev_FunctionArgDataType DataType:4;
};


class ev_FunctionPacket
{
	public:
		ev_FunctionPacket(int opcode, int numberofargs);
		~ev_FunctionPacket();
	
		boolean Add(int location, int datasize, ev_FunctionArgDataType dtype,
			    evBASEWORD *ptr, boolean copy = TRUE);
		boolean Add(int location, unsigned short data);
                boolean Add(int location, unsigned int data);
		boolean Add(int location, int data);
		boolean Add(int location, float data);
		int Fill(evBASEWORD *ptr);

		int SizeOf();
		int GetOpCode () { return OpCode; }

		void GetData (evBASEWORD *Buffer, int offset);

		void DebugDump();
	private:
	    // This is here to cause compiler warnings on old code.
		int OpCode;
		int NumberOfArgs;
		ev_FunctionArgument **Args;
};


class ev_FunctionPacketList
{
	public:
		ev_FunctionPacketList(ev_FunctionPacket *ptr);
		~ev_FunctionPacketList();

		void Add(ev_FunctionPacketList *Node);
		void Delete();

		int SizeOf();
		int Fill(evBASEWORD *ptr);

		ev_FunctionPacket     *GetThis () { return This; }
		ev_FunctionPacketList *GetPrev () { return Prev; }

		void DebugDump();
	private:
		ev_FunctionPacket *This;
		ev_FunctionPacketList *Prev;
		ev_FunctionPacketList *Next;
};

class ev_ActionPacket
{

	public:
		ev_ActionPacket();
		ev_ActionPacket(int wordsize, evBASEWORD *ptr);
		~ev_ActionPacket();
		void Add(ev_FunctionPacket *ptr);	// Append a new Function packet to the action packet.
		static boolean SendPrep(ev_TM_Id *tm_info, int num_info);
		boolean SendPacket(ev_TM_Id tm_info);
		static boolean SendFinished(unsigned short *data = NULL, int num_data = 0); // num_data is size of data in shorts
		boolean Send(ev_TM_Id tm_info);		// Send the Action packet to the TM in the crate specified
		boolean Send(ev_TM_Id *tm_info, int num_info);		// Send the Action packet to the TM in the crate specified
									// first words of the result is the size of the return val

		void PrintPacket(ev_TM_Id *tm_info);
		static boolean Done();
		ev_FunctionPacketList *GetListPtr() { return &List; }

	private:
		ev_FunctionPacketList List;
		evBASEWORD *Ptr;
		int Size;
};


#endif // EV_ACTION_PACKET_HXX
