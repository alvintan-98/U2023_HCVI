#ifndef __D_ARRAY_H__
#define __D_ARRAY_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <debug_statement.h>
#include <primitives.h>

#define DEFAULT_BLK_SIZE	0x10	/* default block size = 16 * sizeof (D_ARRAY_BASE_TYPE) */
#define D_ARRAY_BASE_TYPE		uintptr_t

class d_array {
	private:
		int size;	/* number of D_ARRAY_BASE_TYPE in this array */
		int blk_size;	/* number of empty D_ARRAY_BASE_TYPE to allocate when space runs out */

		uintptr_t *ptr;
		uintptr_t filler;	/* the value to fill the allcated space with */


		/************************ Private Local Utilities ********************************/

		/******************************************************************************/
		/* allocate the space and if an pointer is passed in, copy the data from that */
		/* then fill the remainder with the filler value.                             */

		uintptr_t *allocate(int &r_size, int Dsize = 0, uintptr_t *data = NULL);


		void resize(int new_size); 


		int adjust_size(int req_size); //moved to d_array.cxx


	public:

		d_array(int r_size, int block_size = DEFAULT_BLK_SIZE, int fill = 0);
		~d_array() {
//			TR_DEBUG3(EV_CAL_DEBUG, BIT_0, 0,
//				"d_array::Destructor (size = %d block_size = %d ptr = %08x)",
//				size, blk_size, ptr);
			if (size && ptr != NULL) {
#ifdef __m88k
				free(ptr);
#else
				delete [] ptr;
#endif
				size = 0;
				ptr = NULL;
			}
		};

		int Size() const {
			return(size);
		}

		int BlkSize() const {
			return(blk_size);
		}

		uintptr_t Fill() const {
			return(filler);
		}

		uintptr_t *operator &() const {
			return(ptr);
		}

		int InRange(int index) const {
			return ((index >= 0 && index < size));
		}

		uintptr_t &operator[](int index) {
			if (!InRange(index)) {
				resize(index);
			} 
//			TR_DEBUG1(EV_CAL_DEBUG, BIT_0, 0, "d_array[]::indexing %d\n",index);
			return(ptr[index]);

		}

		d_array &operator = (d_array &source);
		

};
			
				
	
#endif /* __D_ARRAY_H__ */
