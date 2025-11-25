#include <Unison.h>
#include <TMFamily.h>
#include <queue>
#include <UTL_OA_Plot.h>

using namespace std;
using namespace UTL;
#include <DigRf3g.h>
DigRf3g_GROUP DigRf3g_GROUPInstance; // declaration of system generated instance of user's class

#pragma UTL BIFGroupInstantiate DigRf3g_GROUP
#pragma UTL BIFGroupInstantiate DigRf3g_CHAIN

const unsigned int sync_word = 0xA84B; // sync word, 1010 1000 0100 1011
static int payload_size_lookup[] = { 8, 32, 64, 96, 128, 256, 512, -1 };
static unsigned int bitmask[] = {      // ugly, but faster than calculating it on the fly
    0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff, 0x1ffffff, 0x3ffffff, 0x7ffffff, 
    0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff};
//
// Return the header word that encodes the requested payload size
static inline unsigned char
getPayloadHeaderBits (int payload_size)
{
    switch (payload_size)
    {
    case 8: return 0x00;
    case 32: return 0x20;
    case 64: return 0x40;
    case 96: return 0x60;
    case 128: return 0x80;
    case 256: return 0xa0;
    case 512: return 0xc0;
    default: return 0xff; // error, illegal payload size
    }
}

//
// This class is a modification of the std::queue class. I have added
// functions to push and pop 1-32 bits onto the queue. Individual bits
// are added/extracted from MSB to LSB order.
class bitQueue : public vector<unsigned int>
{
private:
    int push_bit;        // bit position within the current word
    int pop_bit;
    int pop_index;
public:
    // constructor
    bitQueue(int size = -1) : push_bit(0), pop_bit(32), pop_index(0) {
	if (size > 0)
	    reserve(size);
    };
    //
    // note: make sure that no bits other than the numBits least significant bits are
    // filled in when you pass in data_arg. I don't mask the data for performance reasons
    int pushBits(int numBits_arg, unsigned int data_arg)
    {
        int numBits = numBits_arg;
        unsigned data = data_arg;

        // error, can't add more than 32 bits at a time
        if (numBits > 32)
            return -1;

        //
        // we have some data to pack into the array, lets do it
        while (numBits > 0)
        {
	    if (push_bit == 0)
	    {	
		push_back(0);	
		push_bit = 32;
	    }
            // compare bits left to merge to how many bits 
            // we have free in the current word
            int shift_count = push_bit - numBits; 
            //
            // data will all fit into the current word
            if (shift_count >= 0)
            {
                if (data)
                    back() |= (data << shift_count);  // OR data into the current word
                push_bit -= numBits;                     // track free bits in current word
                numBits = 0;                                // no more bits to add
            }
            //
            // data will not fit into the current word
            else if (shift_count < 0)
            {
                shift_count *= -1;                          // make shift_count positive
                if (data != 0)
                    back() |= (data >> shift_count);  // OR the new data into the array
                push_bit = 0;                           // mark all 32 bits free
                numBits = shift_count;                      // number of bits left in data is how many we shifted off
		data &= bitmask[numBits];               // mask data so only remaining bits are left
            }
        }
        return 0;
    }
    //
    // this is the function that extracts data from a populated word array
    int popBits (int numBits_arg, unsigned int &data_arg)
    {
        int numBits = numBits_arg;
        unsigned int data = 0;

        if (numBits > 32)
            return -1;
        //
        // there is still data left to be extracted from the array
        while (numBits > 0)
        {
	    if (pop_bit == 0)
	    {
		pop_index++;
		pop_bit = 32;
	    }
	    if (pop_index >= size())
		return -1;

            // compare remaining bits to be extracted to
            // how many are left in the current word
            int shift_count = pop_bit - numBits; 
            //
            // data will all come from the current word
            if (shift_count >= 0)
            {
                data |= (at(pop_index) >> shift_count) & bitmask[numBits];
                pop_bit -= numBits;                      // track remaining bits in current word
                numBits = 0;                                 // no more bits to get
            }
            //
            // not enough data in the current word
            else if (shift_count < 0)
            {
                shift_count = shift_count *= -1;         
                data |= (at(pop_index) & bitmask[numBits]) << shift_count;
		pop_bit = 0;
                numBits = shift_count;                      // number of bits left to be gotten
            }
        }
        data_arg = data;
        return 0;
    }
};

//
// Constructor for DigRf3g_GROUP, invokes the BIFGroup constructor to register this class with the system
DigRf3g_GROUP::DigRf3g_GROUP () : BIFGroup("MyDigRf3gGroup", "DigRf3g_GROUP", "Encoder", "Stuff")
{
}

//
// This is the developers external API to the task CreatePackets
bool DigRf3g_GROUP::CreatePackets(UnsignedM1D iq, UnsignedS word_width, UnsignedS header, UnsignedS packet_spacing, UnsignedM1D &packets)
{
    bool rval = Execute ("CreatePacketsTask", iq, word_width, header, packet_spacing, packets);

    return rval;
}

bool DigRf3g_GROUP::DecodePackets(UnsignedM1D packets, UnsignedS word_width, UnsignedM1D &iq)
{
    bool rval = Execute ("DecodePacketsTask", packets, word_width, iq);
    return rval;
}

bool DigRf3g_GROUP::GenerateHeaderWord (UnsignedS payloadSize, UnsignedS logicalChannel, UnsignedS ctsBit, UnsignedS &headerWord)
{
    bool rval = Execute ("GenerateHeaderWordTask", payloadSize, logicalChannel, ctsBit, headerWord);
    return rval;
}

bool DigRf3g_GROUP::CreatePacketsTask(UnsignedS1D iq, UnsignedS word_width, UnsignedS header, UnsignedS packet_spacing, UnsignedS1D &packets)
{
    int payload_index = (header >> 5) & 0x7;
    int payload_size = payload_size_lookup[payload_index];
    if (payload_size == -1)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::CreatePacketsTask: illegal payload size in header", IntS(payload_size), NO_SITES, UTL_VOID); // Error
	return false;
    }
    unsigned int word_width_mask = bitmask[word_width];
    if (word_width != 8 && word_width != 12 && word_width != 16)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::CreatePacketsTask: illegal word width", UTL_VOID, NO_SITES, UTL_VOID); // Error
	return false;
    }
    if (word_width == 12 && payload_size != 96)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::CreatePacketsTask: word width of 12 is only legal with a payload size of 96", UTL_VOID, NO_SITES, UTL_VOID); // Error
	return false;
    }
    else if (word_width > payload_size)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::CreatePacketsTask: word width is greater than payload size", UTL_VOID, NO_SITES, UTL_VOID); // Error
	return false;
    }
    int iq_per_packet = payload_size / word_width;
    if (packet_spacing < 1)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::CreatePacketsTask: packet spacing must be >= 1", UTL_VOID, NO_SITES, UTL_VOID); // Error
	return false;
    }
    //
    // build our packets
    int num_protocol_packets = iq.GetSize() / iq_per_packet; // num packets is num words to be encoded / words per packet
    int protocol_packet_size = payload_size + 16 + 8 + packet_spacing; // packet size is payload + 16-bit sync word + 8-bit header + padding
    int num_bits = num_protocol_packets * protocol_packet_size;
    int array_size = (num_bits / 32) + ((num_bits%32) ? 1 : 0);   // number of 32 bit words to encode the data
    bitQueue array(array_size); // create the array pack class

    // iterate over packets to be created
    for (int packet_idx = 0; packet_idx < num_protocol_packets; packet_idx++)
    {
        int fail = 0;
        //
        // protocol starts off with a 16-bit sync header
        fail |= array.pushBits (16, sync_word);
        //
        // sync header is followed by user specified 8-bit header
        fail |= array.pushBits (8, header);
        //
        // then comes the IQ data
        for (int jj = 0; jj < iq_per_packet; jj++)
        {
            int iq_idx = (packet_idx * iq_per_packet) + jj;
            fail |= array.pushBits (word_width, iq[iq_idx] & word_width_mask);
        }
        //
        // at least one extra bit follows before the next packet
        int extra_bits_this_packet = packet_spacing;
        while (extra_bits_this_packet > 0)
        {
            // you can add a max of 32 bits at a time
            int bits_to_pack = (extra_bits_this_packet > 32) ? 32 : extra_bits_this_packet;
            fail |= array.pushBits (bits_to_pack, 0);
            extra_bits_this_packet -= bits_to_pack;
        }
    }
    packets.Resize(array.size());
    int ii = 0;
    for (vector<unsigned int>::iterator arrayIter = array.begin(); arrayIter != array.end(); arrayIter++)
	packets[ii++] = *arrayIter;
    return true;
}

bool DigRf3g_GROUP::DecodePacketsTask(UnsignedS1D packets, UnsignedS word_width, UnsignedS1D &iq)
{
    bitQueue array(packets.GetSize());
    for (int ii = 0; ii < packets.GetSize(); ii++)
	array.push_back(packets[ii]);

    vector<unsigned int> iq_rval;

    // scan for sync
    int fail = 0;
    while (!fail)
    {
        // search for sync word, scan one bit at a time for a match
        for (int match_bit = 15; ((fail == 0) && (match_bit >= 0)); match_bit--)
        {
            unsigned int data = 0;
            fail |= array.popBits (1, data);
            if ((data & 0x1) != ((sync_word >> match_bit) & 0x1))
                match_bit = 16;
        }
        if (fail == 0) // found a sync word!
        {
            // read the header word
	    unsigned int header;
            fail |= array.popBits (8, header);
	    int payload_index = (header >> 5) & 0x7;
	    int payload_size = payload_size_lookup[payload_index];

            if (payload_size == -1)
            {
		ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::DecodePacketsTask: illegal payload size in header", UTL_VOID, NO_SITES, UTL_VOID); // Error
                // error, illegal payload size specified in header
                return -1;
            }
            // read the IQ data
            int num_iq = payload_size / word_width;
            for (int ii = 0; ii < num_iq; ii++)
            {
                unsigned int data;
                fail |= array.popBits (word_width, data);
                iq_rval.push_back(data);
            }
        }
    }
    iq.Resize(iq_rval.size()); // just in case UTL_VOID was passed in
    int iq_index = 0;
    for (vector<unsigned int>::iterator iqIter = iq_rval.begin(); iqIter != iq_rval.end(); iqIter++, iq_index++)
	iq[iq_index] = *iqIter;

    return true;
}

bool DigRf3g_GROUP::GenerateHeaderWordTask(UnsignedS payloadSize, UnsignedS logicalChannel, UnsignedS ctsBit, UnsignedS &headerWord)
{
    // Implementation of generate header word here
    unsigned char header = 0;

    header = getPayloadHeaderBits (payloadSize);
    if (header == 0xff)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::DecodePacketsTask: illegal payload size specified", UTL_VOID, NO_SITES, UTL_VOID); // Error
	return false;
    }
    if (logicalChannel < 0 || logicalChannel > 15)
    {
	ERR.ReportError (ERR_INVALID_PARAMETER, "DigRf3g_GROUP::DecodePacketsTask: illegal logical channel specified", UTL_VOID, NO_SITES, UTL_VOID); // Error
	return false;
    }
    header |= logicalChannel << 1;
    if (ctsBit)
        header |= 0x1;

    headerWord = header;
    return true;
}

bool DigRf3g_CHAIN::GenerateDigRf3gPackets(UnsignedM1D iq, UnsignedS word_width, 
					   UnsignedS payloadSize, UnsignedS logicalChannel, UnsignedS ctsBit, 
					   UnsignedS packet_spacing, UnsignedM1D &packets)
{   // Implement the functional API by calling the Execute function
    bool rval = Execute ("GenerateDigRf3gPacketsTask", iq, word_width, 
			 payloadSize, logicalChannel, ctsBit, packet_spacing, packets);

    if (rval && DisplayDebugInfo())
    {
	PlotWS ws = UTL::PlotWS::Find(ws_handle);
	if (!ws.IsShownAsTab()) {
	    ws.SetAsTab("DigRfWorkspace");
	    ws_handle = ws.GetWorkspaceHandle();
	}
	DataPlot plot(plot_handle);
	if (plot_handle != plot.GetPlotHandle() || !plot.IsInFinder())
	{
	    plot_handle = plot.GetPlotHandle();
	    plot.AddToFinder("DigRf3gData");
	    // Configure the plot
	    plot.SetName("DigRf3gData");
	    plot.SetView(PLOT_TEXT_VIEW);
	    PlotConfig pconf("TextPlot1", "", TEXT_PLOT);

	    // Configure the data
	    plot.ConfigureData(	"Packets", PlotDataConfig(HEX_RADIX));
	    ws.AddPlot (plot);
	}
	plot.SetData ("Packets", packets);
    }
    return rval;
}

bool DigRf3g_CHAIN::GenerateDigRf3gPacketsTask(UnsignedS1D iq, UnsignedS word_width,  
					       UnsignedS payloadSize, UnsignedS logicalChannel, UnsignedS ctsBit, 
					       UnsignedS packet_spacing, UnsignedS1D &packets)
{
    UnsignedS header;    // used for the output parameter to GenerateHeaderWord
    //
    // Note that we are calling the task implementation functions from the 
    // BIFGroup, NOT the external API.
    bool rval = DigRf3g_GROUPInstance.GenerateHeaderWordTask (payloadSize, logicalChannel, ctsBit, header);
    if (rval)
	rval = DigRf3g_GROUPInstance.CreatePacketsTask (iq, word_width, header, packet_spacing, 
							packets);

    return rval;
}

DigRf3g_CHAIN DigRf3g_CHAINInstance;
