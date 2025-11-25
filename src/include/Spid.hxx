#ifndef SPID_HXX
#define SPID_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module: Spid.hxx - Implements the EV_Spid class (super pattern 
		identification).

	Created: Don Organ - August 18, 1993 - Broke out from SuperPattern.hxx

 ***************************************************************************/

#include <PrimitiveArrays.hxx>

class EVO_SuperPat;

class EV_Spid {		/* SuperPattern id (a short handle for a super pattern). There is a list of
				pointers to SuperPattern objects (EVO_SuperPat) in the TestProg object.
				Each SuperPattern is added to this list when it is constructed in
				shared memory, and removed from the list when it is destructed.
				Thus, the index into this array provides a way of indentifying any
				SuperPattern object. (Each SuperPattern object knows its index).
				This class (EV_Spid) is basically that index. It is useful since
				it is much smaller than a shmptr. (It gets compressed further when
				stuffed into a EV_Pwid).
			 */
	private:
		unsigned8 super_pat_index;

	public:
	static	int Max()				{ return 255; };
	static	boolean Validate(int index)		{ return boolean( (index >=0) && (index <= Max())); };

		EV_Spid ()				: super_pat_index(0)			{};
		EV_Spid (int id)			: super_pat_index(id)
							{ EV_ASSERT2( Validate(id),
								"EV_Spid(%d) is illegal! (Valid from 0 to 255)",
								id, Max() );
};
		EV_Spid (const EV_Spid  &sp_id)		: super_pat_index(sp_id.super_pat_index){};
		EV_Spid (EVO_SuperPat &);


		void Zap()				{ super_pat_index = 0; };

		operator double()		const	{ return double(super_pat_index); };
		operator float()		const	{ return float(super_pat_index); };
		operator int()			const	{ return super_pat_index; };

		EV_Spid &operator=(const EV_Spid &spid)   { super_pat_index = spid.super_pat_index; return *this; };
		const int operator==(const EV_Spid&spid)const{ return super_pat_index == spid.super_pat_index; };
		const int operator!=(const EV_Spid&spid)const{ return super_pat_index != spid.super_pat_index; };

		EVO_SuperPat *GetSuperPat()	const;

};			/* Class EV_Spid */

class EV_SpidArray : public ByteArray
{
	public:
		EV_SpidArray(const ev_ShmDebugInfo &debugInfo, int step_size = 4, int start_size = 0) :	ByteArray(debugInfo, 0,step_size, start_size) {};
	EV_Spid& operator[](int index)		{ return *(EV_Spid*)&ByteArray::operator[](index); };
	EV_Spid& operator[](int index) const	{ return *(EV_Spid*)&ByteArray::operator[](index); };  //Added for Workshop6
}; 			/* Class EV_SpidArray */



#endif
