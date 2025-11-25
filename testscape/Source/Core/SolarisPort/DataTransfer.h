#include "GIDrivers.h"

// Following doesn't affect data storage. This only used for data comparising.
//
// This will basically define the size of the elements. 
// That is if DT_FATTYPE is passed 14 bytes wide per data point element will be defined.
#define DT_VOID     0x0000     // No type
#define DT_BYTE     0x0001     // 1 byte per element
#define DT_SHORT    0x0002     // 2 bytes per element
#define DT_LONG     0x0004     // 4 bytes per element
#define DT_DOUBLE   0x0008     // 8 bytes per element           
#define DT_FATTYPE  0x000F     // 15 bytes per element storage (max type)

#define DT_ANYTYPE  0x0030     // Any type specifier
#define DT_INTEGER  0x0010     // Integer type
#define DT_FLOAT    0x0020     // Floating point value
#define DT_ANYSIGN  0x00C0     // Any sign specification
#define DT_SIGNED   0x0040     // Signed data
#define DT_UNSIGNED 0x0080     // Unsigned data

// Small example of data matching:
//
// Data type                    Compare Type                        Result
//
// (DT_VOID|...)                                                    WILL NOT BE STORED
//
// (...)                        (DT_VOID|...)                       true - ALWAYS
//
// (DT_BYTE)                    (DT_SHORT)                          false - mismatching data size
//                                                                        - will return false
//                                                                        - regarless of other
//                                                                        - conditions
// (DT_BYTE)                    (DT_FATTYPE)                        true  - DT_FATTYPE will force
//                                                                        - comparator to accept
//                                                                        - any data size
//
// (DT_BYTE)                    (DT_BYTE)                           true
// (DT_BYTE)                    (DT_BYTE|DT_ANYTYPE)                true
// (DT_BYTE|DT_INTEGER)         (DT_BYTE)                           false - type mismatch
// (DT_BYTE|DT_INTEGER)         (DT_BYTE|DT_ANYTYPE)                true
// (DT_BYTE|DT_ANYTYPE)         (DT_BYTE)                           true - DT_ANYTYPE will NOT be stored
// (DT_BYTE)                    (DT_BYTE|DT_INTEGER)                false - type mismatch
// (DT_BYTE|DT_FLOAT)           (DT_BYTE|DT_INTEGER)                false - type mismatch
//
// Same logic applies for sign specification and all other types.



class DataTransfer
{
public:


    // Adds a new data element on top of the stack
    // Will append data with zero-bytes to match data type boundry if needed.
    // If 'DT_VOID' is passed as data type the data will be discarded. No feedback is provided.
    // If zero is passed as size data will be discarded. No feedback is provided.
    // NOTE: This will NOT copy the data, instead storing the pointer.
    //       All data must be allocated using malloc function.
    static void Push (unsigned int type, unsigned int size, void * data);

    // Returns the topmost element from the stack.
    // Returns the data type and size of the element if space supplied.
    // Element is removed from the stack after execution.
    // Will return '(void *)0' if no elements are on the stack.
    // NOTE: This will NOT copy the data, instead returning stored pointer.
    //       All data must be deallocated using free function.
    static void * Pop (unsigned int * type = 0, unsigned int * size = 0);


    // Returns true if no elements are on the stack, otherwise returns false.
    static bool Zero ( void );

    // Erases all elements remaining on the stack.
    static void Clc ( void );

protected:

    struct DataObject
    {
        unsigned int       type;
        unsigned int       size;
        void *              data;
        struct DataObject * stack;
    };

    static void AddToStack ( struct DataObject * element );
    static struct DataObject * RemoveFromStack ( void );

    static struct DataObject * stack;
};

extern "C" STISTATUS DTDumpStack ( void );
