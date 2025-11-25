
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//
//  Note:
//    Some code from Cpuinf32.dll here is used
//
//  Author: Vladimir V. Dudnik
//
*/

#include "stdafx.h"
#ifndef __CPUINFO_H__
#include "cpuinfo.h"
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




// CONSTANT DEFINITIONS ////////////////////////////////////////
static const DWORD CLONE_MASK        = 0x8000;

// Maximum number of cycles per BSF instruction
static const DWORD MAXCLOCKS         = 150;

// Number of MHz to allow samplings to deviate from average of samplings.
// Initially set to 1.
static const DWORD TOLERANCE         = 1;

// Number of times to repeat BSF instruction in samplings.
// Initially set to 4000.
static const DWORD ITERATIONS        = 4000;

// Number of BSF sequence samplings to make.
// Initially set to 10.
static const DWORD SAMPLINGS         = 10;

// Maximum number of samplings to allow before giving up
// and returning current average.
// Initially set to 20.
static const DWORD MAX_TRIES         = 20;

static const DWORD ROUND_THRESHOLD   = 6;


// Number of cycles needed to execute a single BSF instruction.
// Note that processors below i386(tm) are not supported.
static const DWORD processor_cycles[] =
{
  00,                      // 8086
  00,                      // 80186
  00,                      // 80286
  115,                     // 80386
  47,                      // 80486
  43,                      // Pentium
  38,                      // Pentium Pro
  38, 38, 38, 38, 38       // other...
};


static const DWORD CPU_RDTSC_SUPPORT = 0x00000010;
static const DWORD CPU_MMX_SUPPORT   = 0x00800000;
static const DWORD CPU_MMX2_SUPPORT  = 0x02000000;


static const int VENDOR_ID_LEN = 12;



IMPLEMENT_SERIAL(CCPUInfo,CObject,1)


CCPUInfo::CCPUInfo()
{
  m_bCloneFlag   = FALSE;
  m_cpu_family   = 0;
  m_cpu_features = 0;
  m_ex_ticks     = 0;
  m_in_cycles    = 0;
  m_raw_freq     = 0;
  m_norm_freq    = 0;

  m_vendorID     = "            ";

  return;
} // ctor




//
// external functions
//
//

BOOL CCPUInfo::Initialize(void)
{
  BOOL bres;

  TRY

  m_cpu_family   = GetCpuId();
  m_cpu_features = GetCpuFeatures();

  SetCpuName();

  if(FALSE != IsRdtscSupported())
  {
    GetRDTSCCpuSpeed();
  } else {
    GetBSFCpuSpeed();
  }

  bres = TRUE;


  CATCH_ALL

  bres = FALSE;
  TRACE("in CCPUInfo::Initialize() unexpected EXCEPTION has occured!");

  END_CATCH

  return bres;
} // CCPUInfo::Initialize()


//
//  Function
//    GetTimeStampCounter
//
//  Returns
//    TRUE  - if rdtsc instruction supported, and fills ticks by values
//            read from time stamp counter
//    FALSE - if rdtsc not supported, and set by zero ticks
//
//  Notes
//    Run Initialize() function before this to maintains a flag to make sure
//    the cpu supports the RDTSC instruction. There is the overhead
//    of checking the cpu the first time afterwhich the time consumed in
//    checking the flag is very minimal.
//    You could adjust the count but then you would have to do 64bit math.
//    Ugh.
//

BOOL CCPUInfo::GetTimeStampCounter(LARGE_INTEGER* ticks)
{
  BOOL bres = IsRdtscSupported();

  if(FALSE != bres)
  {
    __asm
    {
      _emit 0Fh  // it's rdtsc opcode
      _emit 31h  //
      mov   ebx, ticks
      mov   [ebx  ], eax
      mov   [ebx+4], edx
    }       
  }

  return bres;
} // CCPUInfo::GetTimeStampCounter()


//
//  Function
//    IsCpuidSupported
//
//  Inputs
//    none
//
//  Returns
//    TRUE  - CPUID opcode is supported
//    FALSE - CPUID opcode is not supported
//

BOOL CCPUInfo::IsCpuidSupported(void)
{
  BOOL bres;
  
  __asm
  {
    pushfd                  // Get original EFLAGS
    pop     eax
    mov     ecx, eax
    xor     eax, 00200000h  // Flip ID bit in EFLAGS
    push    eax             // Save new EFLAGS value on stack
    popfd                   // Replace current EFLAGS value
    pushfd                  // Get new EFLAGS
    pop     eax             // Store new EFLAGS in EAX
    xor     eax, ecx        // Can not toggle ID bit, processor = 80486
    jnz     is_support

    mov     bres, FALSE     // Clear support flag
    jmp     no_support

is_support:
    mov     bres, TRUE

no_support:
  }
  
  return bres;
} // CCPUInfo::IsCpuidSupported()


//
//  Function
//    GetCpuId()
//
//  Inputs
//    none
//
//  Returns
//    0 - 8086/88
//    2 - 80286
//    3 - 80386
//    4 - 80486
//    5 - Pentium(R) Processor
//    6 - PentiumPro(R) Processor
//    7 or higher - Processor beyond the PentiumPro6(R) Processor
//
//  Note
//    This function also sets the variable m_bCloneFlag
//

WORD CCPUInfo::GetCpuId(void)
{
  WORD cpuid;
  
  // Determine whether CPUID opcode is supported
  if(FALSE != IsCpuidSupported())
  {
    cpuid = GetCpuFamily();
  }
  else
  {
    m_bCloneFlag = IsClone();
    
    if(FALSE != Is8086())
    {
      cpuid = 0;
      goto Exit;
    }

    if(FALSE != Is80286())
    {
      cpuid = 2;
      goto Exit;
    }

    if(FALSE != Is80386())
    {
      cpuid = 3;
      goto Exit;
    }
    
    // If the processor does not support CPUID,
    // is not an 8086, 80286, or 80386, assign processor to be an 80486
    cpuid = 4;
  }
  
Exit:

  if(FALSE != m_bCloneFlag)
  {
    // Signify that a clone has been detected by setting MSB high
    cpuid |= CLONE_MASK;
  }

  return cpuid;
} // CCPUInfo::GetCpuId()


//
//  Function
//    GetCpuIdEx()
//
//  Inputs
//    none
//
//  Returns
//    bits[15:14] - Reserved (mask these off in the calling code 
//                  before using)
//    bits[13:12] - Processor type
//                    00 - Standard OEM CPU
//                    01 - OverDrive
//                    10 - Dual CPU
//                    11 - Reserved
//    bits[11:8]  - CPU Family (the same 4-bit quantity as GetCpuId())
//    bits[7:4]   - CPU Model, if the processor supports the CPUID 
//                  opcode; zero otherwise
//    bits[3:0]   - Stepping #, if the processor supports the CPUID 
//                  opcode; zero otherwise
//
//  Note
//    This function also sets the global variable m_bCloneFlag
//

WORD CCPUInfo::GetCpuIdEx(void)
{
  WORD cpu_type    = 0;
  WORD cpuidext    = 0;
  BYTE vendor_id[] = "            ";
  BYTE intel_id[]  = "GenuineIntel";
  
  if(FALSE != IsCpuidSupported())
  {
    __asm
    {
      pushad
      xor     eax, eax        // Set up for CPUID instruction
      // CPU_ID: Get and save vendor ID
      _emit   0x0f
      _emit   0xa2
        
      mov     dword ptr vendor_id, ebx
      mov     dword ptr vendor_id[+4], edx
      mov     dword ptr vendor_id[+8], ecx

      cmp     eax, 1          // Make sure 1 is valid input for CPUID
      jl      Skip            // If not, jump to end
      xor     eax, eax
      inc     eax
      // CPU_ID: Get family/model/stepping/features
      _emit   0x0f
      _emit   0xa2
      mov     cpuidext, ax
        
Skip:
      popad
    }
  }
  else
  {
    // If CPUID opcode is not supported,
    cpu_type = GetCpuId();
    // put family value in extensions and return
    cpuidext = (WORD)(cpu_type << 8);
  }
  
  if(0 != memcmp(vendor_id,intel_id,VENDOR_ID_LEN))
  {
    m_bCloneFlag = TRUE;    
  }
  
  return cpuidext;
} // GetCpuIdEx()


//
//  Function
//    GetCpuFeatures()
//
//  Inputs
//    none
//
//  Returns
//    0 - Processor which does not execute the CPUID instruction.
//        This includes 8086, 8088, 80286, 80386, and some 
//        older 80486 processors.                       
//
//    else
//      - Feature Flags (refer to App Note AP-485 for description).
//        This DWORD was put into EDX by the CPUID instruction.
//
//  Current flag assignment is as follows:
//
//    bit31..10   reserved (=0)
//    bit9=1      CPU contains a local APIC (iPentium-3V)
//    bit8=1      CMPXCHG8B instruction supported
//    bit7=1      machine check exception supported
//    bit6=0      reserved (36bit-addressing & 2MB-paging)
//    bit5=1      iPentium-style MSRs supported
//    bit4=1      time stamp counter TSC supported
//    bit3=1      page size extensions supported
//    bit2=1      I/O breakpoints supported
//    bit1=1      enhanced virtual 8086 mode supported
//    bit0=1      CPU contains a floating-point unit (FPU)
//
//  Note
//    New bits will be assigned on future processors... see
//    processor data books for updated information.
//    This function also sets the global variable clone_flag.
//

DWORD CCPUInfo::GetCpuFeatures(void)
{
  DWORD cpu_features = 0;
  BYTE vendor_id[]   = "            ";
  BYTE intel_id[]    = "GenuineIntel";
  
  if(FALSE != IsCpuidSupported())
  {
    __asm
    {
      pushad
      xor     eax, eax        // Set up for CPUID instruction
      // CPU_ID: Get and save vendor ID
      _emit   0x0f
      _emit   0xa2
      mov     dword ptr vendor_id,     ebx
      mov     dword ptr vendor_id[+4], edx
      mov     dword ptr vendor_id[+8], ecx

      cmp     eax, 1          // Make sure 1 is valid input for CPUID
      jl      Skip            // If not, jump to end
      xor     eax, eax
      inc     eax
      // CPU_ID: Get family/model/stepping/features
      _emit   0x0f
      _emit   0xa2
      mov     cpu_features, edx
Skip:
      popad
    }
  }
  
  if(0 != memcmp(vendor_id,intel_id,VENDOR_ID_LEN))
  {
    m_bCloneFlag = TRUE;    
  }
    
  return cpu_features;
} // CCPUInfo::GetCpuFeatures()


DWORD CCPUInfo::GetCpuSpeed(void)
{
  return m_norm_freq;
} // CCPUInfo::GetCpuSpeed()


CString& CCPUInfo::GetCpuVendorID(void)
{
  return m_vendorID;
} // CCPUInfo::GetCpuVendorID()


CString& CCPUInfo::GetCpuName(void)
{
  return m_cpuName;
} // CCPUInfo::GetCpuName()


CString& CCPUInfo::GetCpuDescription(void)
{
  m_cpuDescription.Format("%s %s at %d MHz",m_vendorID,m_cpuName,m_norm_freq);
  return m_cpuDescription;
} // CCPUInfo::GetCpuDescription()


BOOL CCPUInfo::IsRdtscSupported(void)
{
  return (m_cpu_features & CPU_RDTSC_SUPPORT);
} // CCPUInfo::IsRdtscSupported()


BOOL CCPUInfo::IsMMXSupported(void)
{
  return (m_cpu_features & CPU_MMX_SUPPORT);
} // CCPUInfo::IsMMXSupported()


BOOL CCPUInfo::IsMMX2Supported(void)
{
  return (m_cpu_features & CPU_MMX2_SUPPORT);
} // CCPUInfo::IsMMX2Supported()




//
// internal functions
//
//


//
//  Function
//    IsClone()
//
//  Inputs
//    none
//
//  Returns
//    TRUE  - if processor is clone (limited detection ability)
//    FALSE - otherwise
//

BOOL CCPUInfo::IsClone(void)
{
  WORD clone;
  
  __asm 
  {
    mov ax,5555h    // Check to make sure this
    xor dx,dx       // is a 32-bit processor
    mov cx,2h
    div cx          // Perform Division
    clc
    jnz no_clone

    jmp is_clone

no_clone:
    stc

is_clone:
    pushf
    pop ax          // Get the flags
    and al,1
    xor al,1        // AL = 0 is probably Intel, AL = 1 is a Clone
    mov clone, ax
  }
  
  clone &= 1;
  
  return (BOOL)clone;
} // IsClone()


//
//  Function
//    Is8086()
//
//  Inputs
//    none
//
//  Returns: 
//    TRUE  - if processor 8086
//    FALSE - otherwise
//

BOOL CCPUInfo::Is8086(void)
{
  BOOL bres;
  
  __asm
  {
    pushf                   // Push original FLAGS
    pop     ax              // Get original FLAGS
    mov     cx, ax          // Save original FLAGS
    and     ax, 0fffh       // Clear bits 12-15 in FLAGS
    push    ax              // Save new FLAGS value on stack
    popf                    // Replace current FLAGS value
    pushf                   // Get new FLAGS
    pop     ax              // Store new FLAGS in AX
    and     ax, 0f000h      // If bits 12-15 are set, then
    cmp     ax, 0f000h      // processor is an 8086/8088
    mov     bres, TRUE      // Turn on 8086/8088 flag
    je      end_8086        // Jump if processor is 8086/8088

    mov     bres, FALSE

end_8086:
    push    cx
    popf
  }
  
  return bres;
} // CCPUInfo::Is8086()


//
//  Function
//    Is80286()
//
//  Inputs
//    none
//
//  Returns: 
//    TRUE  - if processor 80286
//    FALSE - otherwise
//

BOOL CCPUInfo::Is80286(void)
{
  BOOL bres;
  
  __asm
  {
    pushf
    pop     cx
    mov     bx, cx
    or      cx, 0f000h      // Try to set bits 12-15
    push    cx              // Save new FLAGS value on stack
    popf                    // Replace current FLAGS value
    pushf                   // Get new FLAGS
    pop     ax              // Store new FLAGS in AX
    and     ax, 0f000h      // If bits 12-15 are clear
    mov     bres, TRUE      // Processor=80286, turn on 80286 flag
    jz      end_80286       // If no bits set, processor is 80286
      
    mov     bres, FALSE

end_80286:
    push    bx
    popf
  }
  
  return bres;
} // Is80286()


//
//  Function
//    Is80386()
//
//  Inputs
//    none
//
//  Returns: 
//    TRUE  - if processor 80386
//    FALSE - otherwise
//

BOOL CCPUInfo::Is80386(void)
{
  BOOL bres;
  
  __asm
  {   
    mov     bx, sp
    and     sp, not 3
    pushfd                  // Push original EFLAGS 
    pop     eax             // Get original EFLAGS
    mov     ecx, eax        // Save original EFLAGS
    xor     eax, 40000h     // Flip AC bit in EFLAGS
    push    eax             // Save new EFLAGS value on stack
    popfd                   // Replace current EFLAGS value
    pushfd                  // Get new EFLAGS
    pop     eax             // Store new EFLAGS in EAX
    xor     eax, ecx        // Can't toggle AC bit, processor - 80386
      
    mov     bres, TRUE      // Turn on 80386 processor flag
    jz      end_80386       // Jump if 80386 processor

    mov     bres, FALSE

end_80386:
    push    ecx
    popfd
    mov     sp, bx
  }
  
  return bres;
} // Is80386()


//
//  Function
//    GetCpuFamily()
//
//  Inputs
//    none
//
//  Returns
//    CPU Family (i.e. 4 if Intel 486, 5 if Pentium(R) Processor)
//
//  Note
//    This function also sets the variable m_bCloneFlag
//

WORD CCPUInfo::GetCpuFamily(void)
{
  WORD cpu_family;
  BYTE vendor_id[] = "            ";
  BYTE intel_id[]  = "GenuineIntel";
  
  __asm
  {      
    pushad
    xor     eax, eax        // Set up for CPUID instruction
    // CPU_ID: Get and save vendor ID
    _emit   0x0f
    _emit   0xa2
    mov     DWORD PTR vendor_id,     ebx
    mov     DWORD PTR vendor_id[+4], edx
    mov     DWORD PTR vendor_id[+8], ecx

    cmp     eax, 1          // Make sure 1 is valid input for CPUID
    jl      Exit            // If not, jump to end

    xor     eax, eax
    inc     eax
    // CPU_ID: Get family/model/stepping/features
    _emit   0x0f
    _emit   0xa2
    shr     eax, 8          // Isolate family
    and     eax, 0fh
    mov     cpu_family, ax  // Set cpu_family with family
Exit:
    popad
  }
  
  if(0 != memcmp(vendor_id,intel_id,VENDOR_ID_LEN))
  {
    m_bCloneFlag = TRUE;    
  }

  memcpy(m_vendorID.GetBuffer(VENDOR_ID_LEN),vendor_id,VENDOR_ID_LEN);

  return cpu_family;
} // GetCpuFamily()


BOOL CCPUInfo::GetRDTSCCpuSpeed(void)
{
  BOOL bres = TRUE;
  LARGE_INTEGER t0;        // Variables for High-Resolution Performance
  LARGE_INTEGER t1;        // Counter reads
  
  ULONG freq  = 0;         // Most current frequ. calculation
  ULONG freq2 = 0;         // 2nd most current frequ. calc.
  ULONG freq3 = 0;         // 3rd most current frequ. calc.
  
  ULONG total;             // Sum of previous three frequency calculations
  
  int tries = 0;           // Number of times a calculation has been made
                           //  on this call to cpuspeed
  
  ULONG  total_cycles = 0; // Clock cycles elapsed 
  ULONG  cycles;           // during test
  
  LARGE_INTEGER  stamp0;   // Time Stamp Variable for beginning and end
  LARGE_INTEGER  stamp1;   // of test

  ULONG  total_ticks = 0;  // Microseconds elapsed during test
  ULONG  ticks;    
  
  LARGE_INTEGER count_freq; // High Resolution Performance Counter frequency
  
  stamp0.HighPart = 0;
  stamp0.LowPart  = 0;
  stamp1.HighPart = 0;
  stamp1.LowPart  = 0;

#ifdef WIN32
  int iPriority;
  HANDLE hThread = GetCurrentThread();
#endif // WIN32;
  
  m_ex_ticks  = 0;
  m_in_cycles = 0;
  m_raw_freq  = 0;
  m_norm_freq = 0;
  
  if(FALSE == QueryPerformanceFrequency(&count_freq))
  {
    bres = FALSE;
    goto Exit;
  }
  
  // On processors supporting the Read Time Stamp opcode, compare elapsed
  // time on the High-Resolution Counter with elapsed cycles on the Time
  // Stamp Register.
  
  do
  {
    // This do loop runs up to 20 times or until the average of the previous
    // three calculated frequencies is within 1 MHz of each of the
    // individual calculated frequencies. This resampling increases the
    // accuracy of the results since outside factors could affect this
    // calculation
    
    tries++;        // Increment number of times sampled
                    // on this call to cpuspeed
    
    freq3 = freq2;  // Shift frequencies back to make room for new frequency
    freq2 = freq;   // measurement
    
    // Get high-resolution performance counter time
    QueryPerformanceCounter(&t0);   
    // Set Initial time
    t1.LowPart  = t0.LowPart;
    t1.HighPart = t0.HighPart;
    
#ifdef WIN32
    iPriority = GetThreadPriority(hThread);
    if(iPriority != THREAD_PRIORITY_ERROR_RETURN)
    {
      SetThreadPriority(hThread, THREAD_PRIORITY_TIME_CRITICAL);
    }
#endif // WIN32
    
    while((ULONG)t1.LowPart - (ULONG)t0.LowPart < 50)
    {   
      // Loop until 50 ticks have passed since last read of hi-res counter.
      // This accounts for overhead later.
      
      QueryPerformanceCounter(&t1);

      GetTimeStampCounter(&stamp0);
      GetCpuFamily();
    }
    
    // Reset Initial Time
    t0.LowPart  = t1.LowPart;
    t0.HighPart = t1.HighPart;
    
    while((ULONG)t1.LowPart - (ULONG)t0.LowPart < 1000)
    {
      // Loop until 1000 ticks have passed since last read of hi-res counter.
      // This allows for elapsed time for sampling.
      
      QueryPerformanceCounter(&t1);

      GetTimeStampCounter(&stamp1);
      GetCpuFamily();
    }
    
    
    
#ifdef WIN32
    // Reset priority
    if(iPriority != THREAD_PRIORITY_ERROR_RETURN)
    {
      SetThreadPriority(hThread, iPriority);
    }
#endif // WIN32
    
    // Number of internal clock cycles is difference between
    // two time stamp readings.
    cycles = stamp1.LowPart - stamp0.LowPart;
    
    // Number of external ticks is difference between
    // two hi-res counter reads
    ticks = (ULONG)t1.LowPart - (ULONG)t0.LowPart;    
    
    
    // Note that some seemingly arbitrary mulitplies and
    // divides are done below. This is to maintain a
    // high level of precision without truncating the 
    // most significant data. According to what value 
    // ITERATIIONS is set to, these multiplies and
    // divides might need to be shifted for optimal
    // precision.
    
    // Convert ticks to hundred thousandths of a tick
    ticks = ticks * 100000;
    
    // Hundred Thousandths of a Ticks / (10 ticks/second) = microseconds (us)
    ticks = ticks / (count_freq.LowPart/10);
    
    total_ticks  += ticks;
    total_cycles += cycles;
    
    // Round up if necessary
    if(ticks % count_freq.LowPart > count_freq.LowPart/2)
      ticks++;
    
    // Cycles / us  = MHz
    freq = cycles / ticks;
    
    // Round up if necessary
    if(cycles % ticks > ticks/2)
      freq++;
    
    // Total last three frequency calculations
    total = (freq + freq2 + freq3);
    
  }
  while(
           (tries < 3 ) ||       
           (tries < 20) &&
           (
             (abs(3 * freq  - total) > 3 * TOLERANCE) ||
             (abs(3 * freq2 - total) > 3 * TOLERANCE) ||
             (abs(3 * freq3 - total) > 3 * TOLERANCE)
           )
       ); 
    // Compare last three calculations to average of last three calculations.
    
  // Try one more significant digit.
  freq3 = (total_cycles * 10)  / total_ticks;
  freq2 = (total_cycles * 100) / total_ticks;
    
  if(freq2 - (freq3 * 10) >= ROUND_THRESHOLD)
    freq3++;
    
  m_raw_freq  = total_cycles / total_ticks;
  m_norm_freq = m_raw_freq;
    
  freq = m_raw_freq * 10;

  if((freq3 - freq) >= ROUND_THRESHOLD)
    m_norm_freq++;
    
  m_ex_ticks  = total_ticks;
  m_in_cycles = total_cycles;
    
Exit:

  return bres;
} // CCPUInfo::GetRDTSCCpuSpeed()


//
// Function
//   GetBSFCpuSpeed
//
//  Returns
//    TRUE  - if cpu speed was calculated successfully
//    FALSE - if not, speed set by zero
//
//  Note
//    If processor does not support time stamp reading, but is at least a
//    386 or above, utilize method of timing a loop of BSF instructions
//    which take a known number of cycles to run on i386(tm), i486(tm), and
//    Pentium(R) processors.
//

BOOL CCPUInfo::GetBSFCpuSpeed(void)
{
  BOOL bres = TRUE;

  // Variables for High-Resolution Performance Counter reads
  LARGE_INTEGER t0,t1;

  // Most current frequ. calculation
  ULONG freq = 0;

  // Microseconds elapsed during test
  ULONG  ticks;
  
  // High Resolution Performance Counter frequency
  LARGE_INTEGER count_freq;

  // Temporary Variable
  ULONG i;

  ULONG cycles;

  DWORD cpu_family;

  // Variable to store time elapsed during loop of BSF instructions
  ULONG current = 0;

  // Since algorithm finds the lowest value out of a set of samplings,
  // this variable is set intially to the max This guarantees that
  // the initialized value is not later used as the least time through
  // the loop.
  ULONG lowest = ULONG_MAX; 
  
  m_in_cycles = 0;
  m_ex_ticks  = 0;
  m_raw_freq  = 0;
  m_norm_freq = 0;
  
  bres = QueryPerformanceFrequency(&count_freq);
  if(FALSE == bres)
  {
    goto Exit;
  }
  
  cpu_family = (DWORD)GetCpuId();

  cycles = ITERATIONS * processor_cycles[cpu_family];

  // Sample Ten times. Can be increased or decreased depending
  // on accuracy vs. time requirements
  for(i = 0; i < SAMPLINGS; i++)
  { 
    // Get start time
    QueryPerformanceCounter(&t0);
    
    _asm 
    {
      mov eax, 80000000h  
      // Number of consecutive BSF instructions to execute.
      mov ebx, ITERATIONS
        
loop1:
      bsf ecx,eax
        
      dec ebx
      jnz loop1
    }

    // Get end time
    QueryPerformanceCounter(&t1);

    // Number of external ticks is difference
    // between two hi-res counter reads.
    current = (ULONG)t1.LowPart - (ULONG)t0.LowPart;

    // Take lowest elapsed time to account for some samplings
    // being interrupted by other operations
    if(current < lowest)
      lowest = current;
  }
  
  ticks = lowest;
  
  // Note that some seemingly arbitrary mulitplies and divides are done below.
  // This is to maintain a high level of precision without truncating the 
  // most significant data. According to what value ITERATIIONS is set to,
  // these multiplies and divides might need to be shifted for optimal
  // precision.
  
  // Convert ticks to hundred thousandths of a tick
  ticks = ticks * 100000; 
  
  // Hundred Thousandths of a Ticks / (10 ticks/second) = microseconds (us)
  ticks = ticks / (count_freq.LowPart/10);      
  // Round up if necessary
  if(ticks % count_freq.LowPart > count_freq.LowPart/2)  
    ticks++;

  // Cycles / us  = MHz
  freq = cycles / ticks;
  
  m_raw_freq  = freq;

  // Round up if necessary
  if(cycles % ticks > ticks/2)
    freq++;
  
  m_in_cycles = cycles;
  m_ex_ticks  = ticks;
  m_norm_freq = freq;

Exit:

  return bres;
} // CCPUInfo::GetBSFCpuSpeed()


void CCPUInfo::SetCpuName(void)
{
  switch(m_cpu_family)
  {
    case 0:
      m_cpuName = "8086";
      break;

    case 1:
      m_cpuName = "80186";
      break;

    case 2:
      m_cpuName = "80286";
      break;

    case 3:
      m_cpuName = "80386";
      break;

    case 4:
      m_cpuName = "80486";
      break;

    case 5:
      if(FALSE == IsMMXSupported())
      {
        m_cpuName = "Pentium(R) processor";
      }
      else
      {
        m_cpuName = "Pentium(R) processor with MMX(TM) Tech.";
      }
      break;

    case 6:

      if( ( FALSE == IsMMXSupported() ) && ( FALSE == IsMMX2Supported() ) )
      {
        m_cpuName = "Pentium(R) Pro processor";
      }
      else if( ( FALSE != IsMMXSupported() ) && ( FALSE == IsMMX2Supported() ) )
      {
        m_cpuName = "Pentium(R) II processor";
      }
      else if( ( FALSE != IsMMXSupported() ) && ( FALSE != IsMMX2Supported() ) )
      {
        m_cpuName = "Pentium(R) III processor";
      }

      break;

	case 15:
	  m_cpuName = "Pentium(R) 4 processor";
	  break;

    default:
      m_cpuName = "unknown";
      break;
  }

  return;
} // CCPUInfo::SetCpuName()



