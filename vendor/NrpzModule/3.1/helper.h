/***************************************************************************
 *
 * Company: Rohde & Schwarz
 *
 * Project: NrpControl2.dll port for linux
 *
 * $Workfile: helper.h $
 *
 * Author: Stefani Seibold
 *
 * Date of creation: 11.05.2007
 *
 ***************************************************************************/

#ifndef __HELPER_H_
#define __HELPER_H_

/*
 * Macro to convert a constant number value into a string constant
 */
#define XSTR(x) #x
#define STR(x)  XSTR(x)

/*
 * this macro is missing in the linux kernel
 */
#define __wait_event_timeout_interruptible(wq, condition, jiffies, ret)		\
do {										\
	wait_queue_t __wait;							\
	init_waitqueue_entry(&__wait, current);					\
										\
	add_wait_queue(&wq, &__wait);						\
	set_current_state(TASK_INTERRUPTIBLE);					\
	if (!(condition)) {							\
		if (signal_pending(current)) 					\
			ret = -ERESTARTSYS;					\
		else {								\
			schedule_timeout(jiffies);				\
			if (signal_pending(current)) 				\
				ret = -ERESTARTSYS;				\
			else							\
				ret=(condition) ? 0 : -ETIMEDOUT;		\
		}								\
	}									\
	current->state = TASK_RUNNING;						\
	remove_wait_queue(&wq, &__wait);					\
} while (0)

#define wait_event_timeout_interruptible(wq, condition, jiffies) 		\
({										\
	int __ret = 0;								\
	if (!(condition)) 							\
		__wait_event_timeout_interruptible(wq,condition,jiffies,__ret);	\
	__ret;									\
}) 

#endif

