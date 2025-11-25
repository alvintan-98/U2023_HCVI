#include <symtab.hxx>

ev_ArrayOfSymbols::
ev_ArrayOfSymbols() : BaseSharedObject(), Symbol(BASE_SHARED_SHMINFO)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	MinIndex = 0;
	Length = 0;

	Type = EV_NOTHING;
}

ev_ArrayOfSymbols::
ev_ArrayOfSymbols(int min, int length)
  : BaseSharedObject(), Symbol(BASE_SHARED_SHMINFO)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	tr_assert(length >= 0);

	MinIndex = min;
	Length = length;

	Type = EV_NOTHING;
}

ev_ArrayOfSymbols::
ev_ArrayOfSymbols(int min, int length, ev_type type)
  : BaseSharedObject(), Symbol(BASE_SHARED_SHMINFO)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	tr_assert(length >= 0);

	MinIndex = min;
	Length = length;

	Type = type;
}

ev_ArrayOfSymbols::
~ev_ArrayOfSymbols()
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
}

BaseSymbolPtr &ev_ArrayOfSymbols::
operator[](int ii)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
	
	tr_assert((ii >= MinIndex) && (ii < (MinIndex + Length)));
	return Symbol[ii - MinIndex];
}

void ev_ArrayOfSymbols::
InsertElement(int ii)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
	
	tr_assert(ii >= MinIndex);
	Symbol.Skootch(ii - MinIndex);
	Length = (ii >= MinIndex + Length ? (ii - MinIndex)+1 : Length+1);
}

void ev_ArrayOfSymbols::
DeleteElement(int ii)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
	
	tr_assert((ii >= MinIndex) && (ii <= (MinIndex + Length)));
	tr_assert(Symbol[ii - MinIndex].dref() == NULL);
	
	Symbol.Squeeze(ii - MinIndex);
	Length--;
}

