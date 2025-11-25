// Register information for diagnostics
// 


#ifndef register_diag_hxx
#define register_diag_hxx


#include "register_names.h"


enum {NoRegisters = 2544};
enum {SymbolNameLng = 32};


// Description of register information output by rdbu
//  The format of the register is encoded into an integer as follows:
//    FMT0        -    0
//    FMT1        -    1
//    FMT2        -    2
//    FMT4        -    4
//    ...
//    FMT2048     - 2048
//    all others  -   -1

struct DiagRegInfo {
char        name[SymbolNameLng];            // Register name
char        board[15];                      // Board on which register resides
uint32_t    base;                           // Base address (before adding pin address)
reg_names   regId;                          // Enum used within enVision to identify register
int         format;                         // Encoded value of format
short       noRegisters;                    // no of registers in Tester (with one TPA)
                                            // in a tester
int         reg_per_board;                  // No. of registers on a board
uint32_t    read_mask;
uint32_t    write_mask;
int         addr_shift;                     // Shift and mask which are applied to pin address
int         addr_mask;
uint32_t    wr_protect_bits;                // Write protect bit (if any)
int         board_id;
int         var_config;
uint32_t    write_mask_all_digital;         //contains write fields of all flavors of digital type.
uint32_t    read_maks_all_digital;          //similar to write_all_mask_all_digital for read fields.
uint32_t    wr_protect_bits_all_digital;     
int         digital;
const char* group_reg;                      //Used within enVision to identify group register
const char* info;                           // Description
};


// Search for register name in table, return pointer to info record for register

boolean findRegInfo(const char* registerName, const DiagRegInfo*& regInfo);


// Find register and return register identifier (reg_names) or 0 (FIRST_REG)

reg_names findRegId(const char* registerName);


// Iterator, Start and get next element in table, use as follows:
// DiagRegInfoIterator iter;
// const DiagRegInfo*  node;
// int                 offset;
//
//    for (node = iter.startRegInfoLoop(); node; node = iter.nextRegInfoNode()) {
//
//      offset = SymbolNameLng - strlen(node->name);
//
//      printf("%s:%*s\n", node->name, offset, "");               // Use node
//      }


class DiagRegInfoIterator {
const DiagRegInfo* p;
const DiagRegInfo* end;

public:

  const DiagRegInfo* startLoop();

  const DiagRegInfo* nextNode() {return ++p < end ? p : 0;}
  };

#endif

