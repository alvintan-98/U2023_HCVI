#ifndef __STARFABRIC_USERLIB_H__
#define __STARFABRIC_USERLIB_H__
/*
 * @(#)$RCSfile: userlib.h,v $ $Revision: 1.1 $ (STARGEN) $Date: 2002/11/08 03:47:08 $
 */

/*
 * function prototype decls for user-level programs
 */


#if defined(__cplusplus)
extern "C"
{
#endif
/* Constant definition */
const int sf_error   = -99999;
const int sf_noerror =  99999;
int ul_sfopen(int dev);
int ul_sfclose(int fd);
unsigned int ul_sfregread(int fd,char* fid,unsigned int addr);
unsigned int ul_sfregwrite(int fd,char* fid,unsigned int addr,unsigned int data);
int ul_sfgetBusSeg(void *BusSeg);
int ul_sfloadFile(int,unsigned short,char *F_Id);
//char* ul_int2fid(unsigned int fid32);
unsigned int ul_fid2int(char* fid_str);
int ul_get_yes_no(int num_spaces);
void ul_print_list_of_nodes(int fd);
void ul_print_path_spec(void* path_spec);
void * ul_get_fid(int fd);
U32 ul_conn_get_trans_addr(void);
U32 ul_conn_get_size(void);
U8 ul_get_CoS(void);
U16 ul_get_dst_channel(void);
#if defined(__cplusplus)
};
#endif

#endif /* __STARFABRIC_USERLIB_H__ */
