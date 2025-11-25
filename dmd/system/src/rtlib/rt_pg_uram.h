#ifndef rt_uram_DEFINED
#define rt_uram_DEFINED

#include <vector>
#include <string>
#include "OmniUramImage.h"

/* #ifdef __cplusplus */
/* extern "C" { */
/* #endif */

#define N_URAM_WORDS  14
//##ModelId=3FCF75B9025D
typedef struct
{
	UINT word[N_URAM_WORDS];
} rt_uram_instr;

STATUS rt_pg_set_uram(UINT omni, UINT startaddr, UINT endaddr, rt_uram_instr* pData);
STATUS rt_pg_get_uram(UINT omni, UINT startaddr, UINT endaddr, rt_uram_instr* pData);

STATUS rt_asm_init(BOOL bDefaults);
STATUS rt_asm_uram(const char* text);
STATUS rt_asm_load(UINT omni, int uramStart);
STATUS rt_asm_load(UINT omni, int uramStart);
void   rt_asm_dump();

const OmniUramImage& rt_asm_getUramImage( );

STATUS rt_asm_uram_image( OmniUramImage&            omniUramImage,
			  std::vector<std::string>& omniInstructions,
			  unsigned int              startAddress);

void rt_asm_load_assembled_image( csc_rt::UINT         omni, 
				  const OmniUramImage& omniImage );

void rt_asm_get_profile(int* pBaseAddr, int* pPatSize);
void rt_asm_set_profile(int baseAddr, int patsize);

/* #ifdef __cplusplus */
/* } */
/* #endif */

#endif /* rt_pg_DEFINED */
