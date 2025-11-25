#ifndef PWID_HXX
#define PWID_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module: Pwid.hxx - Implements the EV_Pwid class (pattern waveform
		identification.

	Created: Don Organ - August 14, 1991

 ***************************************************************************/

class EV_Pwid;

#include <ctype.h>
#include <Spid.hxx>

 /* Wanted to make these const int in the class, but the 2.0 compiler objected. */
#define PWID_WidMask	0x003fffff
#define PWID_WidShift	0
#define PWID_TypeMask	0x00C00000
#define PWID_TypeShift	22
#define PWID_SpidMask	0xff000000
#define PWID_SpidShift	24


/***************************************************************************
			EV_Pwid
 ***************************************************************************/

class EV_Pwid
{
        private:
		unsigned32	data;


        public:
		enum PwidType {
			Illegal		= 0,
			WCM_Only	= 1,
			TSSM_Only	= 2,
			Both		= 3
		};
			
		// must be declared before used in Sun C++ 2.1
		void Spid( const EV_Spid& super_pat_id ){ data = (data & ~PWID_SpidMask) | ((int(super_pat_id) << PWID_SpidShift) & PWID_SpidMask); };
		void Type( PwidType type )		{ data = ( data & ~PWID_TypeMask ) | ((type << PWID_TypeShift) & PWID_TypeMask); };
		void Wid( int wid )			{ data = ( data & ~PWID_WidMask ) | ((wid << PWID_WidShift) & PWID_WidMask); };

		EV_Pwid()			: data(0)	{};
		EV_Pwid(const EV_Pwid&pwid) 	: data(pwid.data) {};
		EV_Pwid(const EV_Spid&super_pat_id, PwidType type, int wid ) :
				 data(0)		{
							Spid( super_pat_id );
							Type(type);
							Wid(wid);
							};
		EV_Pwid(const char *pwid_str);

		~EV_Pwid()				{};

		void Zap()				{ data = 0; };

		void	operator=(const EV_Pwid &pwid)	{ data = pwid.data; };
		int	operator==(const EV_Pwid&pwid) const	{ return data == pwid.data; };
		int	operator!=(const EV_Pwid&pwid) const	{ return data != pwid.data; };
		operator unsigned32() const;

		EV_Spid Spid() const			{ return EV_Spid((data & PWID_SpidMask) >> PWID_SpidShift); };

		int Type() const			{ return (data & PWID_TypeMask) >> PWID_TypeShift; };

		int Wid() const				{ return (data & PWID_WidMask) >> PWID_WidShift; };

};
/******************************* inlines ***************************************************/

inline EV_Pwid::EV_Pwid(const char *pwid_str) : data(0)
{
	EV_ASSERT1(pwid_str != NULL, "Illegal Pwid string %s",pwid_str);

	int len = strlen(pwid_str);
	EV_ASSERT1(len <= 8, "Illegal Pwid string %s",pwid_str);
	for (int ii = 0; ii < len; ii++)
		EV_ASSERT1(isxdigit(pwid_str[ii]), "Illegal Pwid str %s",pwid_str);

	data = (unsigned32)strtol(pwid_str,(char **)NULL,16);
}

#undef PWID_WidMask
#undef PWID_WidShift
#undef PWID_TypeMask
#undef PWID_TypeShift
#undef PWID_SpidMask
#undef PWID_SpidShift



/*******************************************************************************
		ev_PwidArray()
 *******************************************************************************/

class EV_PwidArray : public IntArray
{
	public:
		EV_PwidArray(const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0) : IntArray(debugInfo, 0,step_size,start_size) {
				EV_ASSERT0(sizeof(EV_Pwid) == sizeof(int),
					"Can't use IntArray for EV_Pwid, they have different sizes");
				};
		EV_Pwid &operator[](int i)		{ return *(EV_Pwid*)&IntArray::operator[](i); };
                EV_Pwid &operator[](int i) const	{ return *(EV_Pwid*)&IntArray::operator[](i); };
};

class EV_Pwid2dArray : public Int2dArray
{
	public:
		EV_Pwid2dArray(const ev_ShmDebugInfo &debugInfo) : Int2dArray(debugInfo) {};
		~EV_Pwid2dArray() 			{};

		EV_PwidArray &operator[] (int index) const	{ return *(EV_PwidArray*)&Int2dArray::operator[](index); };   //Added for WorkShop6
		EV_PwidArray &operator[] (int index) { return *(EV_PwidArray*)&Int2dArray::operator[](index); };
};



#endif
