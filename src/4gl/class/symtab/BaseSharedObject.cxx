/*************************************************************************

	Copyright:	(C) LTX 1989-1992. All rights Reserved

	Filename:	BaseSharedObject.cxx

	Purpose:
		Implements a class which all objects in shared memory
		should be derived from. This class knows how to construct
		itself in shared memory, and provides a couple of
		"useful" routines for debuging.

		This class should be considered an Abstract Base Class:
		there should be no objects of this class directly, its
		only purpose is to provide a base from which other
		classes can be derived. (Note that this implementatin
		it is not considered an Abstract Base Class by C++ since
		there are no virtual functions.)


***************************************************************************/

#include <stdlib.h>
#include <memory.h>
#include <trigger.hxx>
#include <EV_Buf.hxx>

#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

/*-------------------------------------------
	BaseSharedObject() Constructor
  -------------------------------------------*/
BaseSharedObject::
BaseSharedObject ()
{
    CHECK_SEM;
    TR_DEBUG2 (BASE_SHARED_OBJECT, BIT_0, FALSE, "EXIT  BaseSharedObject::BaseSharedObject() this=%08x, %s", this, Id ());
};				       /* BaseSharedObject::BaseSharedObject() */

/*-------------------------------------------
	BaseSharedObject() Constructor
  -------------------------------------------*/
BaseSharedObject::
BaseSharedObject (const BaseSharedObject &)
{
    CHECK_SEM;
    TR_DEBUG2 (BASE_SHARED_OBJECT, BIT_1, FALSE, "EXIT  BaseSharedObject::BaseSharedObject(const BaseSharedObject&) this=%08x, %s", this, Id ());
};				       /* BaseSharedObject::BaseSharedObject(const

				       
				       BaseSharedObject&) */

/*-------------------------------------------
	BaseSharedObject() Destructor
  -------------------------------------------*/
BaseSharedObject::
~ BaseSharedObject ()
{
    CHECK_SEM;
    TR_DEBUG2 (BASE_SHARED_OBJECT, BIT_2, FALSE, "EXIT   BaseSharedObject::~BaseSharedObject(), this=%08x,%s", this, to_cmd_line ());
};				       /* Destructor */

/*-------------------------------------------
	operator = ()
  -------------------------------------------*/
BaseSharedObject &
BaseSharedObject::
operator = (const BaseSharedObject &) {
    CHECK_SEM;
    TR_DEBUG2 (BASE_SHARED_OBJECT, BIT_3, FALSE, "EXIT  BaseSharedObject::operator=(BaseSharedObject&), this=%08x, %s", this, Id ());
    return *this;
};				       /* operator=() */

/*-------------------------------------------
	operator new ()
  -------------------------------------------*/
void *BaseSharedObject::
 operator
new (size_t size, const ev_ShmDebugInfo &debugInfo) throw ()
{				       /* This is invoked whenever the object is newed. */
    CHECK_SEM;
    TR_DEBUG1 (BASE_SHARED_OBJECT, BIT_4, FALSE, "      BaseSharedObject::operator new(%d)", size);
    if (size > 0) {
	shmptr s (size, debugInfo);
	return s.dref ();
    }				       /* if size > 0 */
    else if (size == 0)
	return NULL;
    else {
	EV_ASSERT1 (FALSE, "Illegal size %d for BaseSharedObject::operator new!", size);
	return NULL;
    }
};				       /* operator new() */

/*-------------------------------------------
	operator delete ()
  -------------------------------------------*/
void BaseSharedObject::
 operator
delete (void *ptr)
{				       /* The inverse of new() - use only on objects in shared
				          memory! */
    TR_DEBUG1 (BASE_SHARED_OBJECT, BIT_5, FALSE, "      BaseSharedObject::operator delete(%08x)", ptr);
    if (ptr == NULL)
	return;
    CHECK_SEM;
    shmptr temp = shmptr (ptr);
    EV_ASSERT1 (!temp.IsNull() , "BaseSharedObject::operator delete(%08x) - object is not is shared memory!", ptr);
    temp.free ();
};				       /* operator delete() */

/*-------------------------------------------
	Indent()
  -------------------------------------------*/
const char *BaseSharedObject::
Indent (int indent)
{
    char buffer[200];

    memset (buffer, ' ', sizeof (buffer));
    buffer[indent * indent_step] = '\0';
    return EV_Buffer::Submit (buffer);
};				       /* BaseSharedObject::Indent() */

/*-------------------------------------------
	DumpEnable()
  -------------------------------------------*/
boolean BaseSharedObject::
DumpEnable (FILE * fout, const char *selector, const char *section, const char *description)
{
    if (selector == NULL)
	selector = "all";
    if (strcmp (selector, "all") == 0)
	return TRUE;
    if ((strcmp (selector, "help") == 0) || (strcmp (selector, "?") == 0)) {
	fprintf (fout, "%20s : %s\n", EV_NS(section), EV_NS(description));
	return FALSE;
    }
    if (section == NULL)
	return FALSE;
    return (strstr (section, selector) == NULL) ? FALSE : TRUE;
};				       /* DumpEnable() */

/*-------------------------------------------
	Id()
  -------------------------------------------*/
const char *BaseSharedObject::
Id ()
const
{
   char buffer[50];
   sprintf (buffer, "(%s, %0*tx)", EV_NS(to_cmd_line ()), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting
   return EV_Buffer::Submit (buffer);
};				       /* Id() */

/*-------------------------------------------
	to_cmd_line()
  -------------------------------------------*/
const char *BaseSharedObject::
to_cmd_line ()
const
{
    CHECK_SEM;
    return EV_Buffer::Submit (BaseSharedObjectPtr(*this).to_cmd_line ());
};				       /* to_cmd_line() */

/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void BaseSharedObject::
DebugDump (FILE * fout, int indent) const	/* Intended to be overloaded in all derived
						   classes. */
{
    fprintf (fout, "%sBaseSharedObject::DebugDump() Not overloaded for this class! %s, this=%0*tx\n", // 32_to_64_porting
	     EV_NS(Indent (indent)), EV_NS(to_cmd_line ()), int(sizeof(uintptr_t)<<1), (uintptr_t)this);
};				       /* DebugDump() */
