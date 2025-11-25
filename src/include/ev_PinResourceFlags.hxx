#ifndef EV_PINRESOURCEFLAGS_HXX
#define EV_PINRESOURCEFLAGS_HXX
/*
 * class to manage per pin resource identification 
 */
#include <PrimitiveArrays.hxx>

#define EV_PIN_MAX_RESOURCE_TYPE		96
#define EV_PIN_MAX_RESOURCE_LENGTH		(EV_PIN_MAX_RESOURCE_TYPE / (sizeof (unsigned32) * 8)) // sizeof returns # of bytes

class EV_PinResourceFlags {
    public:
	EV_PinResourceFlags ();
	EV_PinResourceFlags (const EV_PinResourceFlags &);
	~EV_PinResourceFlags ();

	EV_PinResourceFlags &operator = (const EV_PinResourceFlags &);
	EV_PinResourceFlags &operator |= (const EV_PinResourceFlags &);
	EV_PinResourceFlags &operator &= (const EV_PinResourceFlags &);

	boolean operator == (const EV_PinResourceFlags &) const; 
	boolean operator != (const EV_PinResourceFlags &) const; 

	int &operator [] (int index);

		/* Will set the flag bit represented by the resource */
	void SetBit (int bit);

		/* Will reset the flag bit represented by the resource */
	void ResetBit (int bit);

		/* Will test the flag bit represented by the resource */
	boolean TestBit (int bit) const;

	operator int * () const;

		/* Will return TRUE if all the bits are zero */
	boolean IsClear () const;

		/* Will set all the bits to one */
	void SetAll ();
    private:
	unsigned32 Bits[EV_PIN_MAX_RESOURCE_LENGTH];
};


class EV_PinResourceFlagArray : public IntArray {
    public:
	EV_PinResourceFlagArray (int step_size = 1);
	EV_PinResourceFlagArray (const EV_PinResourceFlagArray &other) : IntArray (other, BASE_SHARED_SHMINFO)			
		{ };
	~EV_PinResourceFlagArray ()									
		{ };

	EV_PinResourceFlagArray &operator = (const EV_PinResourceFlagArray &other) 
		{ IntArray::operator = (other); return *this; };

	int LargestDefined () const			
		{ return IntArray::LargestDefined () / EV_PIN_MAX_RESOURCE_LENGTH; };
	const EV_PinResourceFlags *GetArray () const
		{ return (EV_PinResourceFlags *) IntArray::GetArray (); };
	void PreSize (int which)
		{ IntArray::PreSize ((which * EV_PIN_MAX_RESOURCE_LENGTH) + (EV_PIN_MAX_RESOURCE_LENGTH - 1)); };
	EV_PinResourceFlags &operator [] (int which)
		{ IntArray::PreSize ((which * EV_PIN_MAX_RESOURCE_LENGTH) + (EV_PIN_MAX_RESOURCE_LENGTH - 1));
		  return *((EV_PinResourceFlags *) &IntArray::operator [] (which * EV_PIN_MAX_RESOURCE_LENGTH)); };
        EV_PinResourceFlags &operator [] (int which) const
                { ((EV_PinResourceFlagArray*)this)->PreSize(which);
                  return *((EV_PinResourceFlags *) &IntArray::operator [] (which * EV_PIN_MAX_RESOURCE_LENGTH)); };

    private:
};

#define EV_PEC_MAX_RESOURCE_TYPE		32
#define EV_PEC_MAX_RESOURCE_LENGTH		(EV_PEC_MAX_RESOURCE_TYPE / (sizeof (unsigned32) * 8)) // sizeof returns # of bytes

class EV_PecResourceFlags {
    public:
	EV_PecResourceFlags ();
	EV_PecResourceFlags (const EV_PecResourceFlags &);
	~EV_PecResourceFlags ();

	EV_PecResourceFlags &operator = (const EV_PecResourceFlags &);
	EV_PecResourceFlags &operator |= (const EV_PecResourceFlags &);
	EV_PecResourceFlags &operator &= (const EV_PecResourceFlags &);

	boolean operator == (const EV_PecResourceFlags &) const; 
	boolean operator != (const EV_PecResourceFlags &) const; 

	int &operator [] (int index);


	operator int * () const;

    private:
	unsigned32 Bits[EV_PEC_MAX_RESOURCE_LENGTH];
};

class EV_PecResourceFlagArray : public IntArray {
    public:
	EV_PecResourceFlagArray (int step_size = 1);
	EV_PecResourceFlagArray (const EV_PecResourceFlagArray &other) : IntArray (other, BASE_SHARED_SHMINFO)			
		{ };
	~EV_PecResourceFlagArray ()									
		{ };

	EV_PecResourceFlagArray &operator = (const EV_PecResourceFlagArray &other) 
		{ IntArray::operator = (other); return *this; };

	int LargestDefined () const			
		{ return IntArray::LargestDefined () / EV_PIN_MAX_RESOURCE_LENGTH; };
	const EV_PecResourceFlags *GetArray () const
		{ return (EV_PecResourceFlags *) IntArray::GetArray (); };
	void PreSize (int which)
		{ IntArray::PreSize ((which * EV_PIN_MAX_RESOURCE_LENGTH) + (EV_PIN_MAX_RESOURCE_LENGTH - 1)); };
	EV_PecResourceFlags &operator [] (int which)
		{ IntArray::PreSize ((which * EV_PIN_MAX_RESOURCE_LENGTH) + (EV_PIN_MAX_RESOURCE_LENGTH - 1));
		  return *((EV_PecResourceFlags *) &IntArray::operator [] (which * EV_PIN_MAX_RESOURCE_LENGTH)); };
        EV_PecResourceFlags &operator [] (int which) const
                { ((EV_PecResourceFlagArray*)this)->PreSize(which);
                  return *((EV_PecResourceFlags *) &IntArray::operator [] (which * EV_PIN_MAX_RESOURCE_LENGTH)); };

    private:
};

#endif
