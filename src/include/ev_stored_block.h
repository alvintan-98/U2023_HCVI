#ifndef EV_STORED_BLOCK_H
#define EV_STORED_BLOCK_H

#include <stdio.h>
#include <tpa.h>
#include <d_list.h>
#include <stddef.h>
#include <vector>

#include "d_array.h"

class ev_sb_blk : public d_list {
	public:
		enum ev_sb_type {
			SubStoredState = 1,	/* nested stored state */
			LTX_AddrDataPair,	/* LTX bus address/date pairs */
			Tri_AddrDataPair,	/* Trillium addr/date pairs */
			ReadModWrite,		/* Read-Modify-Write */
			RMW_Catch,		/* RMW with catch update */
			CatchUpdate,		/* Update Catch memory */
			DelayOperation,		/* Delay */
			LTX_DataBlock,		/* Address with multiple data */
			Tri_DataBlock,		/* Address with multiple data */
			TM_ActionPacket,	/* block of action packet data */
			HW_OINT_Block,          /* block for executing HW OINTs */
			Illegal
		};
			
	private:
		unsigned32	magic;	/* If this stored block is valid, then magic == EV_SB_MAGIC */
		int 		size;	/* number of things in the stored block */
		const int	Creator;	/* Global Id of the stored block creator */
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
	public:
		ev_sb_blk(int CreatorId);
		virtual ~ev_sb_blk();

		int CreatorId() const	{ return Creator; }
		virtual int Size() const	{ return size; }
		int IncSize() 		{ return ++size; }

		virtual boolean Execute() = 0;
		virtual void Dump(void *Stream) = 0;
		virtual ev_sb_type Type() const  = 0;
		virtual void Write( unsigned32 *Addr, unsigned32 Value ) = 0;
		virtual void Write( int IType, unsigned32 *Addrs, int NumAddr, unsigned32 *Datas, int NumData ) = 0;  // 32_to_64_porting 
		virtual void Write( int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range) = 0;
		virtual void Close() = 0;
		virtual boolean TypeChange(ev_sb_type &type) const = 0;
	
};

/********************************************************************************/
/* SubStoredState_BLK: Stored block of Stored states.				*/
/********************************************************************************/

class SubStoredState_BLK : public ev_sb_blk {
		d_array	Id;	/* array id's of the sub-stored states */
	public:
		SubStoredState_BLK(int CreatorId);
		~SubStoredState_BLK();

                void Write( unsigned32 *Nothing, unsigned32 id );
		void Write( int , unsigned32 *, int , unsigned32 *, int ) { }; // 32_to_64_porting 
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };

		boolean Execute ();

		void Dump(void *Stream = NULL) ;

		ev_sb_blk::ev_sb_type Type () 	const { return SubStoredState; }

		void Close();
		
		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;

	private:
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
};

/********************************************************************************/
/* Basic Address/Data Pair class						*/
/********************************************************************************/
class evSS_AddrDataPair : public ev_sb_blk {
	public:
                std::vector<uintptr_t> APtr;
                std::vector<unsigned int> Data;

		evSS_AddrDataPair(int CreatorId);
		~evSS_AddrDataPair();

		boolean Execute ();

		void BaseDump(void *Stream = NULL) const;


		void Close();

		void ProcessOneWrite( unsigned32 *Addr, unsigned32 Value, int BlkSize );
		int Size() const { return Data.size(); }

		virtual void Write( unsigned32 *Addr, unsigned32 Value ) = 0;
		void Write( int , unsigned32 *, int , unsigned32 *, int ) { };
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };
		virtual void Dump(void *Stream = NULL) = 0;
		virtual ev_sb_type Type() const = 0;
		virtual boolean TypeChange(ev_sb_type &type) const = 0;
		
	private:
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
};


/********************************************************************************/
/* LTX bus Address/Data Pairs							*/
/********************************************************************************/


class LTX_AddrDataPair_BLK : public evSS_AddrDataPair {
		enum { 
			/* Number of pairs allocated for each memory block */
			BlockSize = 0x0020	/*  32 Pairs */
		};
	public:
		LTX_AddrDataPair_BLK(int CreatorId);
		~LTX_AddrDataPair_BLK();

		void Dump(void *Stream = NULL);

		ev_sb_blk::ev_sb_type Type () const { return LTX_AddrDataPair; }
		void Write( unsigned32 *Addr, unsigned32 Value)
		{
			ProcessOneWrite(Addr, Value, BlockSize);
		}
		void Write( int , unsigned32 *, int , unsigned32 *, int ) { }; // 32_to_64_porting 
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };

		boolean Execute ();
		
		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;
	private:
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
};
		

/********************************************************************************/
/* Catch Update 								*/
/********************************************************************************/

class Tri_AddrDataPair;

class CatchUpdate_BLK : public evSS_AddrDataPair {
	private:
		enum { 
			/* Number of pairs allocated for each memory block */
			BlockSize = 0x0100
		};
		
		void Dump();    // Don't call this!! This is a bodyless function. Added to remove compiler warning.		
		
	public:
		/* this is not really a functional class, use Tri_AddrDataPair */
		CatchUpdate_BLK(int CreatorId) : evSS_AddrDataPair(CreatorId) {}
		~CatchUpdate_BLK() {}

		/* pretend to be a LTX_AddrDataPair */
		ev_sb_blk::ev_sb_type Type () 	const { return ev_sb_blk::CatchUpdate;  }
		void Write( unsigned32 *Addr, unsigned32 Value );
		void Write( int , unsigned32 *, int , unsigned32 *, int ) { }; // 32_to_64_porting 
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };
		void Dump(void *Stream = NULL);

		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;

};

/********************************************************************************/
/* Trillium bus Address/Data Pairs							*/
/********************************************************************************/


class Tri_AddrDataPair_BLK : public evSS_AddrDataPair {
	private:
		enum { 
			/* Number of pairs allocated for each memory block */
			BlockSize = 0x0200	/* 512 Pairs */
		};
		CatchUpdate_BLK CatchBlock;	/* CatchBlock for this Address/Data pair */
		unsigned32  ExecuteBit;		/* Execute bit (autoincrement) */
		
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
	public:

		Tri_AddrDataPair_BLK(int CreatorId);
		~Tri_AddrDataPair_BLK();

		void Dump(void *Stream = NULL);

		ev_sb_blk::ev_sb_type Type () const { return Tri_AddrDataPair; }

		void Write( unsigned32 *Addr, unsigned32 Value);
		void Write( int , unsigned32 *, int , unsigned32 *, int ) { }; // 32_to_64_porting 
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };

		boolean Execute ();

		void Close();

		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;

};

		
/********************************************************************************/
/* Read Modify Write 								*/
/********************************************************************************/

class ReadModWrite_BLK : public evSS_AddrDataPair {
		enum { 
			/* Number of pairs allocated for each memory block */
			BlockSize = 0x0020	/* 32 Pairs */
		};
	public:
		ReadModWrite_BLK(int CreatorId);
		~ReadModWrite_BLK();

		void Dump(void *Stream = NULL);

		void Write( unsigned32 *Addr, unsigned32 Value)
		{
			ProcessOneWrite(Addr, Value, BlockSize);
		}
		void Write( int , unsigned32 *, int , unsigned32 *, int ) { }; // 32_to_64_porting 
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };


		ev_sb_blk::ev_sb_type Type () const { return ReadModWrite; }

		boolean Execute();

		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;
	private:
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */

};

/********************************************************************************/
/* Read Modify Write  With Catch						*/
/********************************************************************************/
class RMW_Catch_BLK : public ReadModWrite_BLK {
	public:
		RMW_Catch_BLK(int CreatorId);
		~RMW_Catch_BLK();

		ev_sb_blk::ev_sb_type Type () const { return RMW_Catch; }

		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;

};

/********************************************************************************/
/* Action packet support							*/
/********************************************************************************/

union ev_GenUnion {
    unsigned char Bytes[4];
    unsigned short Words[2];
    unsigned int Long;

    void Set (unsigned int Value);
    void Set (unsigned short Val1, unsigned short Val2 = 0);
    void Set (unsigned char Val1, unsigned char Val2 = 0, unsigned char Val3 = 0, unsigned char Val4 = 0);
};
inline void ev_GenUnion::Set (unsigned int Value)				{ Long = Value; };
inline void ev_GenUnion::Set (unsigned short Val1, unsigned short Val2) 	{ Words[0] = Val1; Words[1] = Val2; };
inline void ev_GenUnion::Set (unsigned char Val1, unsigned char Val2, unsigned char Val3, unsigned char Val4)
					{ Bytes[0] = Val1; Bytes[1] = Val2; Bytes[2] = Val3; Bytes[3] = Val4; };

class TM_ActionPacket_BLK : public ev_sb_blk {
	private:
		int NumPackets;
		d_array Addr;
		d_array Data;
		d_array Sizes;
		
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
	public:
		enum ev_ss_tm_type {
		    Dps,
		    Cps,
		    Pps,
		    DpsPacket,
		    Prep,
		    Command,
		    None
		};

		TM_ActionPacket_BLK(int CreatorId);
		~TM_ActionPacket_BLK();

		void Dump(void *Stream = NULL);

		ev_sb_blk::ev_sb_type Type () const { return TM_ActionPacket; }

		void Write( unsigned32 *, unsigned32 ) {};
		void Write( int IType, unsigned32 *Addrs, int NumAddr, unsigned32 *Datas, int NumData );
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };

		boolean Execute ();

		void Close();

		boolean TypeChange(ev_sb_blk::ev_sb_type &type) const;

};


/********************************************************************************/
/* VI data block for FX related Power Supplies - OVI, HCOVI etc.                */
/********************************************************************************/
#ifndef VFLATARRAY_HXX
#include <VFlatArray.hxx>
#endif

struct HW_OINT_DATA_struct {
    int32 param;
    int32 instance;
    tr_float_t fvalue;
    float64 dvalue;
    int32 range;
    unsigned32 sites[SiteArrayWords];
};

class HW_OINT_Data_BLK : public ev_sb_blk {
	private:
		VFlatArray OINTData;
		int NumOintData;

		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
	public:
		HW_OINT_Data_BLK (int CreatorId);
		~HW_OINT_Data_BLK ();

		boolean Execute ();
		void Dump (void *Stream = NULL);
		ev_sb_blk::ev_sb_type Type () const;
		void Write ( unsigned32 *Addr, unsigned32 Value );
		void Write ( int IType, unsigned32 *Addrs, int NumAddr, unsigned32 *Datas, int NumData );
		void Write ( int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);
		void Close ();
		boolean TypeChange (ev_sb_blk::ev_sb_type &type) const;
};

class HW_OINT_StoredState {
    boolean StoredStateDisabled;
public:
    HW_OINT_StoredState (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);
    ~HW_OINT_StoredState ();
};


#endif /* !EV_STORED_BLOCK */

