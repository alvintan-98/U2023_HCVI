#ifndef BASE_TYPED_OBJECT_HXX
#define BASE_TYPED_OBJECT_HXX

/*******************************************************************************

	Copyright:	(C) LTX 1992. All rights reserved

*******************************************************************************/


#include <BaseSharedObject.hxx>
#include <tr_typedefs.h>

/*************************************************************************
			class BaseTypedObject
 *************************************************************************/
/* This class is basically a hack to make the "type" of objects derived from it
 * known. The need for this class stems from the problems of virtual functions
 * in shared memory (this wouldn't be needed if we had full C++ support of
 * virtual functions in shared memory).
 * Consider this an abstract base class, there should not be any objects of this
 * class, this class is used only as a base to derive other classes from.
 */

class BaseTypedObject : public BaseSharedObject {
    protected:
        ev_type EVType;

        //This dummy virtual function is used to construct virtual talbe in this base class.
        virtual void Dummy() { };

    public:
        BaseTypedObject(ev_type type) : BaseSharedObject(), EVType(type) { };
        virtual ~BaseTypedObject()	{};
        ev_type GetType() const		{ return EVType; }

   private:
      // Not implemented
      BaseTypedObject();
      void operator=(const BaseTypedObject&);
};

#endif
