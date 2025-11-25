#include <stdio.h>
#include <stdlib.h>
#include <d_array.h>

/******************************************************************************/
/* allocate the space and if an pointer is passed in, copy the data from that */
/* then fill the remainder with the filler value.                             */

uintptr_t *d_array::
allocate(int &r_size, int Dsize, uintptr_t *data) 
{
	TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0, "d_array::allocate(size = %d)",r_size);
	r_size = adjust_size(r_size);
#ifdef __m88k
	D_ARRAY_BASE_TYPE *new_ptr = (D_ARRAY_BASE_TYPE *)malloc
					((r_size+1) *sizeof(D_ARRAY_BASE_TYPE));
#else
	uintptr_t *new_ptr = new uintptr_t[r_size + 1];
#endif
	EV_ASSERT1((new_ptr != NULL) ,"YEEK: d_array ran out of memory! %d\n", r_size);
	uintptr_t *tmp = (uintptr_t *) new_ptr;

	int cnt = 0;
	if (data != NULL) {
		memcpy(tmp, data, (Dsize * sizeof(uintptr_t)));
		cnt = Dsize;
		tmp = tmp + Dsize;
	}

	/* fill the memory with the filler value */
	for (;cnt < r_size; cnt++) {
		*(tmp++) = filler;
	}
	
	TR_DEBUG3(EV_CAL_DEBUG, BIT_0, 0, "d_array::alloc() %d filler = %d blk = %d",
			r_size, filler, blk_size);
	return(new_ptr);
}



d_array::
d_array(int r_size, int block_size, int fill) : 
	filler(fill) 
{
	TR_DEBUG3(EV_CAL_DEBUG, BIT_0, 0, 
		"d_array::Constructor (size = %d block_size = %d fill = %d)",
		r_size, block_size, fill);
	blk_size = block_size;
	
	size = r_size;	/* size of allocated space */

	TR_DEBUG3(EV_CAL_DEBUG, BIT_0, 0,
		"d_array:: going to allocate with (%d, %d, %d)",
		size, blk_size, fill);
	ptr = allocate(size);
	TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0,
		"d_array:: allocated 0x%08x\n",ptr);
}


d_array &d_array::
operator = (d_array &source) 
{
	TR_DEBUG2(EV_CAL_DEBUG, BIT_0, 0, 
		"d_array::operator = (source.size = %d, source.ptr = %08x)", 
		source.Size(), &source);
	int tmp_size = source.Size();
	uintptr_t *tmp = allocate(tmp_size, source.Size(), &source);
#ifdef __m88k
	free(ptr);
#else
	delete [] ptr;
#endif
	size = source.Size();
	blk_size = source.BlkSize();
	filler = source.Fill();
	ptr = tmp;
	return(*this);
}

	
		
void d_array::
resize(int new_size)
{
                        TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0,
                                "d_array::resize(new_size = %d)", new_size);
                        uintptr_t *tmp = allocate(new_size, size, ptr);
#ifdef __m88k
                        free(ptr);
#else
                        delete [] ptr;
#endif
                        size = new_size;
                        ptr = tmp;
}

int d_array::adjust_size(int req_size)
{
  TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0,"d_array::adjust_size(%d)", req_size);
  req_size = ((req_size/ blk_size) + 1) * blk_size;
  TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0,"d_array::adjust_size() return %d",
	    req_size);
  return(req_size);
}
