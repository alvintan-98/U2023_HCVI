#ifndef __EV_ID_H__
#define __EV_ID_H__

#include <stdio.h>
#include <stdlib.h>
#include <d_array.h>
#include <d_link.h>

#define DEF_BLK		0x10		/* default block size = 16  */
#define UNOCCUPIED	0xFFFFFFFF	/* the id number is free for allocation */
#define OCCUPIED	0x00000000	/* the id number is free for allocation */

class ev_id  {
	private:
		d_array	id_flag;
		d_link	free_list;
		uintptr_t **UpdatePtr;	/* if ever ptr changes, this must change also */


		/****************** private member functions ************************/

		void AddNewId(int start, int end);
			
	public:
		ev_id(int r_size, int block_size = DEF_BLK);

		virtual ~ev_id();

		int GetId(uintptr_t ptr = OCCUPIED);

		void FreeId(int id);

		const D_ARRAY_BASE_TYPE &operator[] (int index);

		/* do not use this routine unless you really want to associate this */
		/* with your pointer !! */
		uintptr_t *OwnArray(uintptr_t **ptr);

		/* return the address of the id array */
		void *operator &() {	
			return(&id_flag);
		}

		int Size() const {
			return(id_flag.Size());
		}

		/* Set the value of a allocated Id */
		void Set(int index, uintptr_t Value);
};

#endif /* __EV_ID_H__ */
