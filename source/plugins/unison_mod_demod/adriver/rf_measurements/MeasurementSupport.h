// Copyright 2022 Cohu
#pragma once
#include <array>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>
#include <numeric>

#include <boost/range/combine.hpp>
#include <boost/optional.hpp>

#include "Unison.h"
#include "dev/UnisonErrors.h"
#include "UTL_ModDemodPlotter.h"


namespace UTL{
    namespace APPS{
        namespace RfMeasureConstants{

        constexpr int numHarmonicTerms = 5; // 1 - 5
        constexpr double DEFAULT_CONV_CLK_WDSP = 2457.6e6;
        constexpr int DECIMATION_OPTS_WDSP = 9;

        const std::array<double, DECIMATION_OPTS_WDSP> GenericPowSampleRatesWdsp =
        {{ 3.2e6, 6.4e6, 12.8e6, 25.6e6, 51.2e6, 102.4e6, 204.8e6, 409.6e6, 819.2e6 }};

        const std::array<std::array<int, DECIMATION_OPTS_WDSP>, numHarmonicTerms> GenericPowDecimationWdsp=
        {{
            /*Meas BW           3.2MHz , 6.4MHz , 12.8MHz    , 25.6MHz   , 51.2MHz  , 102.4MHz  , 204.8MHz, 409.6MHz, 819.2MHz   */
            /*harmonic num*/
            /* 1   */ {{ 768, 384, 192, 96, 48, 24, 12, 6, 3 }},
            /* 2   */ {{ 384, 192, 96,  48, 24, 12, 6,  3, 0 }},
            /* 3   */ {{ 192, 96,  48,  24, 12, 6,  3,  0, 0 }},
            /* 4   */ {{ 192, 96,  48,  24, 12, 6,  3,  0, 0 }},
            /* 5   */ {{ 96,  48,  24,  12, 6,  3,  0,  0, 0 }},
        }};
///////////////////////////////////////
// LTE Measurement
///////////////////////////////////////
        enum class LteChannelBandwidth{KHz200, MHz1p4, MHz3, MHz5, MHz10, MHz15, MHz20, numelements};
        enum class LteMeasurementType{POWER, EVM, EUTRA, UTRATDD1, UTRATDD2, UTRAFDD1, UTRAFDD2, numelements};
        
        constexpr int NumLteChannelBandwidths{static_cast<int>(LteChannelBandwidth::numelements)};
        constexpr int NumLteMeasurementTypes{static_cast<int>(LteMeasurementType::numelements)};  
      
        constexpr std::array<double, NumLteChannelBandwidths> LteBandwidths {200e3, 1.4e6, 3e6, 5e6, 10e6, 15e6, 20e6 };

        constexpr double LTE_CONV_CLK_WDSP = 1966.08e6;
      
///////////////////////////////////////////////////////////////////
// Decimation tables for supported LTE measurements using WDSP
// One table is for 2457.6MHz converter rate and the other is 
// for 1966.08MHz converter rate. 
// A decimation value of 0 means that the measurement is not supported per 
// the 3GPP standard 
////////////////////////////////////////////////////////////////////  
        const std::array<std::array<int,NumLteChannelBandwidths>, NumLteMeasurementTypes> LteMsrDecimation2457p6=
        {{
            /*chan BW    200KHz , 1.4MHz , 3MHz    , 5MHz   , 10MHz  , 15MHz  , 20MHz   */
            /*meas type*/
            /* Power      */ {{ 1280 , 1280 , 640 , 320 , 160 , 80 , 80  }},
            /* EVM        */ {{ 1280 , 1280 , 640 , 320 , 160 , 80 , 80  }},
            /* EUTRA      */ {{ 640  , 320  , 160 , 80  , 40  , 40 , 20  }},
            /* UTRA TDD 1 */ {{ 0    , 320  , 320 , 160 , 80  , 80 , 80  }},
            /* UTRA TDD 2 */ {{ 0    , 0    , 0   , 160 , 80  , 80 , 40  }},
            /* UTRA FDD 1 */ {{ 0    , 160  , 160 , 80  , 80  , 80 , 40  }},
            /* UTRA FDD 2 */ {{ 0    , 0    , 0   , 80  , 40  , 40 , 40  }}
        }};

        const std::array<std::array<int,NumLteChannelBandwidths>, NumLteMeasurementTypes> LteMsrDecimation1966p08=
        {{
            /*chan BW           200KHz , 1.4MHz , 3MHz    , 5MHz   , 10MHz  , 15MHz  , 20MHz   */
            /*meas type*/
            /* Power      */ {{ 1024 , 1024 , 512 , 256 , 128 , 64 , 64  }},
            /* EVM        */ {{ 1024 , 1024 , 512 , 256 , 128 , 64 , 64  }},
            /* EUTRA      */ {{ 512  , 256  , 128 , 64  , 32  , 32 , 16  }},
            /* UTRA TDD 1 */ {{ 0    , 256  , 256 , 128 , 64  , 64 , 64  }},
            /* UTRA TDD 2 */ {{ 0    , 0    , 0   , 128 , 64  , 64 , 32  }},
            /* UTRA FDD 1 */ {{ 0    , 128  , 128 , 64  , 64  , 64 , 32  }},
            /* UTRA FDD 2 */ {{ 0    , 0    , 0   , 64  , 32  , 32 , 32  }}
        }};
        
        const std::array<std::array<int,NumLteChannelBandwidths>, NumLteMeasurementTypes> LteMsrDecimationOpt1966p08=
        {{
            /*chan BW           200KHz , 1.4MHz , 3MHz    , 5MHz   , 10MHz  , 15MHz  , 20MHz   */
            /*meas type*/
            /* Power      */ {{ 1024 , 1024 , 512 , 256 , 128 , 128 , 64  }},
            /* EVM        */ {{ 1024 , 1024 , 512 , 256 , 128 , 128 , 64  }},
            /* EUTRA      */ {{ 512  , 256  , 128 , 128 , 64  , 32  , 32  }},
            /* UTRA TDD 1 */ {{ 0    , 256  , 256 , 128 , 128 , 64  , 64  }},
            /* UTRA TDD 2 */ {{ 0    , 0    , 0   , 128 , 64  , 64  , 64  }},
            /* UTRA FDD 1 */ {{ 0    , 128  , 128 , 128 , 64  , 64  , 64  }},
            /* UTRA FDD 2 */ {{ 0    , 0    , 0   , 64  , 64  , 32  , 32  }}
        }};

        const std::array<std::array<bool,NumLteChannelBandwidths>, NumLteMeasurementTypes> LteMeasureValid=
        {{
            /*chan BW           200KHz , 1.4MHz , 3MHz    , 5MHz   , 10MHz  , 15MHz  , 20MHz   */
            /*meas type*/
            /* Power      */ {{ true  , true  , true  , true , true , true , true }},
            /* EVM        */ {{ true  , true  , true  , true , true , true , true }},
            /* EUTRA      */ {{ true  , true  , true  , true , true , true , true }},
            /* UTRA TDD 1 */ {{ false , true  , true  , true , true , true , true }},
            /* UTRA TDD 2 */ {{ false , false , false , true , true , true , true }},
            /* UTRA FDD 1 */ {{ false , true  , true  , true , true , true , true }},
            /* UTRA FDD 2 */ {{ false , false , false , true , true , true , true }}
        }};

        const std::array<std::array<int, NumLteChannelBandwidths>, numHarmonicTerms> LtePowMsrDecimation1966p08=
        {{
            /*chan BW           200KHz , 1.4MHz , 3MHz    , 5MHz   , 10MHz  , 15MHz  , 20MHz   */
            /*harmonic num*/
            /* 1   */ {{ 1024 , 1024 , 512 , 256 , 128 , 64 , 64  }},
            /* 2   */ {{ 1024 , 512 , 256 , 128 , 64 , 32 , 32  }},
            /* 3   */ {{ 1024 , 256 , 128 , 64  , 32 , 32 , 16  }},
            /* 4   */ {{ 1024 , 256 , 128 , 64  , 32 , 32 , 16  }},
            /* 5   */ {{ 1024 , 256 , 64  , 64  , 32 , 16 , 16  }}
        }};

////////////////////////////////////////
// 5GNR Measurement
///////////////////////////////////////
        enum class Nr5GFR1ChannelBandwidth{MHz5, MHz10, MHz15, MHz20, MHz25, MHz30, MHz35, MHz40, MHz45, MHz50, MHz60, MHz70, MHz80, MHz90, MHz100, numelements};
        enum class Nr5GFR1MeasurementType{POWER, EVM, NRACLR, UTRA1, UTRA2, numelements};
        
        constexpr int Num5GFR1ChannelBandwidths{static_cast<int>(Nr5GFR1ChannelBandwidth::numelements)};
        constexpr int Num5GFR1MeasurementTypes{static_cast<int>(Nr5GFR1MeasurementType::numelements)};
        
        constexpr std::array<double, Num5GFR1ChannelBandwidths> Nr5gFr1Bandwidths {5e6, 10e6, 15e6, 20e6, 25e6, 30e6, 35e6, 40e6, 45e6, 50e6, 60e6, 70e6, 80e6, 90e6, 100e6};
        
        constexpr double NR5G_CONV_CLK_WDSP = 1966.08e6;
/////////////////////////////////////////////////////////////////////////
// Decimaton tables for supported 5G measurements using WDSP
/////////////////////////////////////////////////////////////////////////
        const std::array<std::array<int, Num5GFR1ChannelBandwidths>, Num5GFR1MeasurementTypes> Nr5GFR1Decimation1966p08=
		{{
    /*chan BW          5MHz, 10MHz, 15MHz, 20MHz, 25MHz, 30MHz, 35MHz, 40MHz, 45MHz, 50MHz, 60MHz, 70MHz, 80MHz, 90MHz, 100MHz  */
    /*meas type*/
    /* Power         */{{256,  128,    64,    64,    64,    32,    32,    32,    32,    32,    16,    16,    16,    16,     16 }},  
    /* EVM           */{{256,  128,    64,    64,    64,    32,    32,    32,    32,    32,    16,    16,    16,    16,     16 }},
    /* NRACLR        */{{64 ,   32,    32,    16,    16,    16,     8,     8,     8,     8,     8,     4,     4,     4,      4 }},
    /* UTRA1         */{{64 ,   64,    64,    32,    32,    32,    32,    32,    16,    16,    16,    16,    16,    16,      8 }},
    /* UTRA2         */{{64 ,   32,    32,    32,    32,    32,    16,    16,    16,    16,    16,    16,    16,     8,      8 }}
    
		}};
		
		        const std::array<std::array<int, Num5GFR1ChannelBandwidths>, Num5GFR1MeasurementTypes> Nr5GFR1DecimationOpt1966p08=
		{{
    /*chan BW          5MHz, 10MHz, 15MHz, 20MHz, 25MHz, 30MHz, 35MHz, 40MHz, 45MHz, 50MHz, 60MHz, 70MHz, 80MHz, 90MHz, 100MHz  */
    /*meas type*/
    /* Power         */{{256,  128,   128,    64,    64,    64,    32,    32,    32,    32,    32,    16,    16,    16,     16 }},  
    /* EVM           */{{256,  128,   128,    64,    64,    64,    32,    32,    32,    32,    32,    16,    16,    16,     16 }},
    /* NRACLR        */{{128,   64,    32,    32,    16,    16,    16,    16,     8,     8,     8,     8,     8,     4,      4 }},
    /* UTRA1         */{{128,   64,    64,    64,    32,    32,    32,    32,    32,    32,    16,    16,    16,    16,     16 }},
    /* UTRA2         */{{64 ,   64,    32,    32,    32,    32,    32,    32,    16,    16,    16,    16,    16,    16,     16 }}
        }};

        const std::array<std::array<int, Num5GFR1ChannelBandwidths>, Num5GFR1MeasurementTypes> Nr5GFR1Decimation2457p6=
		{{
    /*chan BW          5MHz, 10MHz, 15MHz, 20MHz, 25MHz, 30MHz, 35MHz, 40MHz, 45MHz, 50MHz, 60MHz, 70MHz, 80MHz, 90MHz, 100MHz  */
    /*meas type*/
    /* Power         */{{256,  128,   128,    64,    64,    64,    32,    32,    32,    32,    32,    16,    16,    16,    16 }},  
    /* EVM           */{{256,  128,   128,    64,    64,    64,    32,    32,    32,    32,    32,    16,    16,    16,    16 }},
    /* NRACLR        */{{128,   64,    32,    32,    16,    16,    16,    16,     8,     8,     8,     8,     8,     4,     4 }},
    /* UTRA1         */{{128,   64,    64,    64,    32,    32,    32,    32,    32,    32,    16,    16,    16,    16,    16 }},
    /* UTRA2         */{{ 64,   64,    32,    32,    32,    32,    32,    32,    32,    16,    16,    16,    16,    16,    16 }}
    
		}};
        
        
 
///////////////////////////////////////
// WLAN Measurement
///////////////////////////////////////
          
        
        }//namespace RfMeasureConstants
        
        
        namespace RfSupportUtility{
        
        
            void CreateSimData(const StringS &waveformName, const double sampleRate,const double desiredPeriod, FloatM1D &simData,  FloatM &simPower);
            void CreateSimData(const double sampleRate, const double desiredPeriod, FloatM1D &simData, FloatM &simPower);
            StringS BoolToYesNo(BoolS val);
            StringS CalModeToString(RF_DATA_MODE calMode);
            StringS PackMultisiteFloatIntoString(const FloatM &val);

            template<typename Array>
            boost::optional<size_t> GetValidSampleRate(const double sampleRate, const Array& rateTable)
            {
                const auto searchResult = std::lower_bound(rateTable.begin(), rateTable.end(), sampleRate);
                if(searchResult != rateTable.end())
                {
                    return  std::distance(rateTable.begin(), searchResult);
                }

                return boost::none;
            }
            
            class HtmlTable3Column
            {
            
            
                public:
                    HtmlTable3Column(StringS workspaceName, StringS subWindowName, StringS title, StringS col1Name, StringS col2Name, StringS col3Name);
                    virtual ~HtmlTable3Column();
                    
                    HtmlTable3Column() = delete;
                    HtmlTable3Column(const HtmlTable3Column&) = delete;
                    HtmlTable3Column& operator=(HtmlTable3Column&) = delete;
                    HtmlTable3Column(HtmlTable3Column&& other) = delete;
                    HtmlTable3Column& operator=(HtmlTable3Column&& a) = delete;
                    
                    void AddRow(StringS col1Val, StringS col2Val, StringS col3Val);
        
                    void Display();
                private:
                    StringS m_htmlText;
                    StringS m_workspaceName;
                    StringS m_subWindowName;
                   
            };

            template<size_t Size>
            class HtmlTable
            {
                public:
                HtmlTable(StringS workspaceName, StringS subWindowName, StringS title, const std::array<StringS, Size>& headers) :
                    m_htmlText(""),
                    m_workspaceName(workspaceName),
                    m_subWindowName(subWindowName),
                    m_title(title),
                    m_header(),
                    m_rows(),
                    m_cellSizes()
                {
                        m_htmlText = "<html><body>";
                        m_htmlText+="<h2>"+title+"</h2>";
                        m_htmlText+="<table border=\"2\" cellspacing=\"2\" cellpadding=\"2\" ""align=\"right\"><tr>";

                        for(auto& colName : headers) m_htmlText += "<th>"+colName+"</th>";
                        m_htmlText += "</tr>";

                        for(const auto& col : boost::combine(headers, m_cellSizes)) 
                        {
                            auto& name = boost::get<0>(col);
                            auto& cellSize = boost::get<1>(col);

                            cellSize = name.Length();
                        }

                        m_header = headers;
        
                }


                void AddRow(const std::array<StringS, Size>& columns)
                {
                    m_htmlText += "<tr>";
                    for(auto& col : columns) m_htmlText += "<td>"+col+"</td>";
                    m_htmlText += "</tr>";

                    for(const auto& col : boost::combine(columns, m_cellSizes)) 
                    {
                        auto& name = boost::get<0>(col);
                        auto& cellSize = boost::get<1>(col);

                        if(name.Length() > cellSize)
                            cellSize = name.Length();
                    }

                    m_rows.push_back(columns);
        
                }

                void Display()
                {
                
                    m_htmlText+="</table>";  
                    m_htmlText += "</body></html>";       
        
                    VSAPlotter::PLOT.BasicHTML(m_workspaceName, m_subWindowName, m_htmlText);
                }

                friend std::ostream& operator<<(std::ostream& os, const HtmlTable<Size>& table)
                {
                    const auto rowLength = std::accumulate(table.m_cellSizes.begin(), table.m_cellSizes.end(), 0);
                    const auto tableLength = rowLength + static_cast<int>(Size)*2 + 2; // cell border line + 1 space

                    std::string margin(tableLength + 1, '=');
                    os << margin << std::endl;

                    const size_t titleSpaceLen = tableLength - table.m_title.Length();
                    const std::string titleSpaceLeft(titleSpaceLen/2, ' ');
                    const std::string titleSpaceRight(titleSpaceLen/2 + titleSpaceLen%2, ' ');

                    StringS title = "|" + StringS(titleSpaceLeft.c_str()) + table.m_title + StringS(titleSpaceRight.c_str()) + "|";
                    os << title << std::endl;
                    os << margin << std::endl;

                    StringS headerStr;
                    for(const auto& elem : boost::combine(table.m_header, table.m_cellSizes))
                    {
                        const auto& name = boost::get<0>(elem);
                        const auto& cellSize = boost::get<1>(elem);
                        
                        headerStr += "| " + name + " ";
                        std::string whiteSpace(cellSize - name.Length(), ' ');
                        headerStr += whiteSpace.c_str();
                    }
                    headerStr += "|";
                    os << headerStr << std::endl;
                    os << margin << std::endl;

                    std::string separator( tableLength + 1, '-');

                    for(auto& row : table.m_rows)
                    {
                        StringS rowStr;
                        for(const auto& elem : boost::combine(row, table.m_cellSizes))
                        {
                            const auto& name = boost::get<0>(elem);
                            const auto& cellSize = boost::get<1>(elem);
                            
                            rowStr += "| " + name + " ";
                            std::string whiteSpace( cellSize - name.Length(), ' ');
                            rowStr += whiteSpace.c_str();
                        }
                        rowStr += "|";
                        os << rowStr << std::endl;
                        os << separator << std::endl;
                    }                    

                    return os;
                }

                private:
                    StringS m_htmlText;
                    StringS m_workspaceName;
                    StringS m_subWindowName;
                    StringS m_title;
                    std::array<StringS, Size> m_header;
                    std::vector<std::array<StringS, Size>> m_rows;
                    std::array<size_t, Size> m_cellSizes; 
            };

        
        } //namespace RfSupportUtility



        template<typename Base>
        class AccessManager
        {
            public:
            
            std::shared_ptr<Base> RequestObject(const std::string &Name)
            {
                if(!m_objectLib.count(Name))
                    return std::shared_ptr<Base>(nullptr);
                else
                    return (m_objectLib.at(Name));
            }

            // will create new object to return if one does not already exist
            template <typename Derived>
            std::shared_ptr<Derived> GetObject(const std::string &SetupName)
            {
                static_assert(std::is_base_of<Base, Derived>::value, "Requested object is not derived from base");

                std::shared_ptr<Base> obj = RequestObject(SetupName);
                if(obj.get() == nullptr) 
                {
                    obj = std::make_shared<Derived>(SetupName);
                    m_objectLib.insert({SetupName, obj});
                    return std::static_pointer_cast<Derived>(obj);
                }
                
                // make sure the stored type is the same as the caller
                if(obj->getObjectType() != Derived::getClassType())
                {
                    UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                             "An object with this name was previously created with a different type. Check names of previously created setups.", 
                             UTL_VOID, 
                             NO_SITES, 
                             StringS(SetupName.c_str()),  
                             __FILE__, __LINE__);

                    return nullptr;
                }

                return std::static_pointer_cast<Derived>(obj);
            }
            
            private:
            std::unordered_map<std::string, std::shared_ptr<Base>> m_objectLib;
        };
    }//namespace APPS
}//namespace UTL
