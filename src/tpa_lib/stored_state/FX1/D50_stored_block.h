#ifndef D50_STORED_BLOCK
#define D50_STORED_BLOCK

#include <stdio.h>
#include <stddef.h>
#include <ev_stored_block.h>

#define EV_SS_MAX_TPAT 2

/********************************************************************************/
/* 2 TPAT Address/Data Pair class						*/
/********************************************************************************/
class evD50_AddrDataPair : public ev_sb_blk {
	private:
		enum {
			Units = 2,
			UnitSize = (sizeof(unsigned32)),
                        BlockSize = 0x0020      /*  32 Pairs */
		};

		int MemSize[EV_SS_MAX_TPAT];	/* number of units allocated for this block */
		int Count[EV_SS_MAX_TPAT];	/* number of units stuffed */
		unsigned32 *Data[EV_SS_MAX_TPAT];	/* points to the address/data pairs */

                CatchUpdate_BLK CatchBlock;     /* CatchBlock for this Address/Data pair */
                unsigned32  ExecuteBit;         /* Execute bit (autoincrement) */
		void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */

	public:
		evD50_AddrDataPair(int CreatorId);
		~evD50_AddrDataPair();

		boolean Execute ();

		void Dump(void *Stream = NULL);

		void StartTPATDMA(int tpat);
		void WaitTPATDMA(int tpat);

		void Close();

		void Write( unsigned32 *Addr, unsigned32 Value );
		void Write( int, unsigned32 *, int, unsigned32 *, int ) { };
		void Write( int32, int32, tr_float_t, float64, int32 ) { /* Intentinally kept blank */ };
		/* pretend to be a Tri_AddrDataPair */
		ev_sb_type Type () const { return Tri_AddrDataPair; }
		boolean TypeChange(ev_sb_type &type) const;
};

#endif /* STORED_BLOCK */
