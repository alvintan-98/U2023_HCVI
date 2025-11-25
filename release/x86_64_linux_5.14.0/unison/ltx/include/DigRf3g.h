#include <Unison.h>
#include <TMFamily.h>
#include <BIFGroup.h>


///////////////////////////////////////////////////////////////////////////////////////
// Example of BIFGroup derived class
class DigRf3g_GROUP : public BIFGroup
{
public:
    //
    // constructors, destructors, etc.
    DigRf3g_GROUP ();
    //
    // Developer provided functional interface to the tasks.
    bool CreatePackets(UnsignedM1D iq, UnsignedS word_width, UnsignedS header, 
           UnsignedS packet_spacing, UnsignedM1D &packets);
    bool DecodePackets(UnsignedM1D packets, UnsignedS word_width, UnsignedM1D &iq);
    bool GenerateHeaderWord (UnsignedS payloadSize, UnsignedS logicalChannel, 
           UnsignedS ctsBit, UnsignedS &headerWord);

private:
    //
    // These pragma statements list the tasks in this BIFGroup. The format of the 
    // pragma is:
    // #pragma UTL BIFGroupTask <task name> <description> <default execution mode>
    // 
    // These statement give the preprocessor the information it needs to autogenerate 
    // the system interface for the BIFGroup tasks.
#pragma UTL BIFGroupTask CreatePacketsTask "Digrf3g encode" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask DecodePacketsTask "Digrf3g decode" BIF_GROUP_MT_PER_SITE
#pragma UTL BIFGroupTask GenerateHeaderWordTask "DigRf3g header" BIF_GROUP_MT_PER_SITE

public: 
    //
    // Developer functions contain the implementation of the BIFTasks. The function 
    // name must match the taskName in the pragma statements. Do not overload these 
    // functions, only the task functions may have the name listed in the pragma.
    bool CreatePacketsTask(UnsignedS1D iq, UnsignedS word_width, UnsignedS header, 
	   UnsignedS packet_spacing, UnsignedS1D &packets);
    bool DecodePacketsTask(UnsignedS1D packets, UnsignedS word_width, UnsignedS1D &iq);
    bool GenerateHeaderWordTask(UnsignedS payloadSize, UnsignedS logicalChannel, 
           UnsignedS ctsBit, UnsignedS &headerWord);
};

extern DigRf3g_GROUP DigRf3g_GROUPInstance; // The developer must instantiate at least 
                                            //   one instance of the class

///////////////////////////////////////////////////////////////////////////////////////
// Example of BIFCHAIN derived class
class DigRf3g_CHAIN : public BIFChain
{
public:
    //
    // constructors, destructors, etc.
    DigRf3g_CHAIN () : BIFChain("MyDigRf3gChain", "DigRf3g_CHAIN", "Encoder", "Stuff"), ws_handle(-1), plot_handle(-1) {};
    ~DigRf3g_CHAIN () {};
    //
    // Developer provided functional interface to the tasks. 
    bool GenerateDigRf3gPackets(UnsignedM1D iq, UnsignedS word_width, 
           UnsignedS payloadSize, UnsignedS logicalChannel, UnsignedS ctsBit, 
				UnsignedS packet_spacing, UnsignedM1D &packets);
private:
    //
    // These pragma statements list the tasks in this BIFChain.
#pragma UTL BIFGroupTask GenerateDigRf3gPacketsTask "Digrf3g packet encode" BIF_GROUP_MT_PER_SITE

    int ws_handle;
    int plot_handle;

public: 
    //
    // Developer functions contain the implementation of the tasks in this BIFChain
    bool GenerateDigRf3gPacketsTask(UnsignedS1D iq, UnsignedS word_width,  
           UnsignedS payloadSize, UnsignedS logicalChannel, UnsignedS ctsBit, 
				    UnsignedS packet_spacing, UnsignedS1D &packets);
};

extern DigRf3g_CHAIN DigRf3g_CHAINInstance;
