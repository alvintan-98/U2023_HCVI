#ifndef __EV_TSS_H__
#define __EV_TSS_H__

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <debug_statement.h>
#include <ev_cal.h>
#include <primitives.h>

#define EV_TSS_SIZE	32	/* default size of TSS allocated */

class ev_tss {
		int size;			/* size of the tss array */
		ev_cal_type *tss;		/* variable sized tss array to store offsets */

		/* allocate the tss array */
		void alloc();


	public:
		ev_tss(int Size = EV_TSS_SIZE);

		/* copy constructor */
		ev_tss(ev_tss &From);

		ev_tss(int Size, ev_cal_type *ptr);
			
			
		~ev_tss();

		ev_cal_type *operator &() {
			return(tss);
		}

		int32 SizeOf() {
			return(size);
		}

		void Adjust(ev_cal_type offset);
			

		/* overloaded index operator for access by x[i] */
		/* please note: no limit checking is done for   */
		/* speed purposes.				*/

		ev_cal_type &operator[](int index) {
			TR_DEBUG1(EV_CAL_DEBUG, BIT_1, 0, "ev_tss:: operator[ %d ]", index);
			EV_ASSERT2((int) (index < size && index >= 0), 
				"ev_tss:: index out of range.( Max = %d index = %d)", 
				size, index);
			return(tss[index]);
		}
		

		void dump();

};

#endif /* __EV_TSS_H__ */
