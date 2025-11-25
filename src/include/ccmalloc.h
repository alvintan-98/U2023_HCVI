#ifndef CCMALLOC_H
#define CCMALLOC_H

#define EV_FREE_BUCKET_SIZE	20
#define EV_FREE_SIZE_UNIT	32
#define EV_LIST_SIZE_UNIT	1
#define EV_REQ_SIZE_UNIT	32
 
typedef struct free_stat_struct {
	char	*max_cur_malloc_ptr;	/* max allocated memory address */
	int	max_free_list_size;	/* max size of free list */
	int	free_list_size;	/* current free list size */
	int	num_free_block[EV_FREE_BUCKET_SIZE];	/* record of free block size */
	int	size_free_list[EV_FREE_BUCKET_SIZE];	/* record of free list size */
	int	num_request_block[EV_FREE_BUCKET_SIZE];	/* record of request size */
	char	*last_cur_malloc_ptr;	/* last allocated memory address */
	int	malloc_total_count;	/* total # of malloc calls */
	int	free_total_count;	/* total # of free calls */
	int	num_sbrk_call;	/* number of sbrk calls */
	int	num_un_sbrk_call;	/* number of un_sbrk calls */
	int	realloc_total_count;	/* number of realloc calls */
	int	realloc_copy;	/* number of realloc requiring a malloc and copy */
} ev_free_stat_t;
#endif
