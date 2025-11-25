// testStdf.cpp : Defines the entry point for the console application.
//

#define STDF_USE_FD_IN

#define INCLUDE_STDF_VERSION_4
#include <stdf.h>


int main(int argc, char* argv[], char *envp[])
{

    CstdfOptions stdfOpts(false); // Dump ascii
    rec_header readHeader(stdfOpts);

#ifdef STDF_USE_FD_IN
        int m_tsemStream = 0;
#else
	std::fstream m_tsemStream;
#endif

	std::string m_fifo("a.std");

#ifdef STDF_USE_FD_IN
        m_tsemStream = open(m_fifo.c_str(), O_RDWR);
       
#else
    m_tsemStream.open(m_fifo.c_str(), std::ios::in | std::ios::out | std::ios::binary);
 
	if (!m_tsemStream.is_open()) { // ouch
		std::cerr << "File not found: " << m_fifo << std::endl;
        return 1;
    }
#endif


	do {
        readHeader.read(m_tsemStream);
		if (REC_ATR == readHeader.record()) {
			atr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_FAR == readHeader.record()) {
			far_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_FTR == readHeader.record()) {
			ftr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_GDR == readHeader.record()) {
			std::cout << readHeader;
                        readHeader.skipRecord(m_tsemStream);
		}
		else if (REC_HBR == readHeader.record()) {
			hbr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_MIR == readHeader.record()) {
			mir4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_MPR == readHeader.record()) {
			mpr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_MRR == readHeader.record()) {
			mrr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PIR == readHeader.record()) {
			pir4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PGR == readHeader.record()) {
			pgr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PGR == readHeader.record()) {
			plr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PCR == readHeader.record()) {
			pcr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PRR == readHeader.record()) {
			prr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PTR == readHeader.record()) {
			ptr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_SBR == readHeader.record()) {
			sbr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_SDR == readHeader.record()) {
			sdr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_TSR == readHeader.record()) {
			tsr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_PMR == readHeader.record()) {
			pmr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_WIR == readHeader.record()) {
			wir4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_WCR == readHeader.record()) {
			wcr4_data data(readHeader, m_tsemStream);
			std::cout << data;
		}
		else if (REC_WRR == readHeader.record()) {
			wrr4_data data(readHeader, m_tsemStream);	
			std::cout << data;
		}
		else {
			std::cout << readHeader;
            readHeader.skipRecord(m_tsemStream);
		}
    } while (readHeader.good());

#ifdef STDF_USE_FD_IN
        close(m_tsemStream);
#else
        m_tsemStream.close();
#endif
	return 0;
}

