#include <etic/EVe_IReadInt.hxx>
#include <etic/EVe_ReadBlock.hxx>
#include <etic/EVe_ReadMem.hxx>
#include <EVm_WriteReg.h>

MSD_ETIC_API int msd_read_int  (reg_names reg_name)
{
    msd_flush_extended_block_write();
    return iread_int(reg_name);
}


MSD_ETIC_API ev_multi_int32 msd_read_int  (reg_names reg_name, const EV_Pgid& pin_def)
{
    msd_flush_extended_block_write();
    return iread_int(reg_name, pin_def);
}


MSD_ETIC_API boolean msd_read_block  (reg_names reg_name, int32 channel, int32 count, int32* data)
{	
	return ev_ReadBlock(reg_name,channel, count, data);
}

MSD_ETIC_API boolean msd_read_memory  (reg_names reg_data, reg_names reg_addr,
                                       int32 ChanCount, int32 * channels, 
                                       int32 address, int32 length, int32 *data)
{	
	return ev_ReadMemory(reg_data, ChanCount, channels, length, data, reg_addr, address);
}

