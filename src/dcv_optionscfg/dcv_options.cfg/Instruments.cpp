#include "../DCVOptions.h"
#include "../details.h"
#include <tuple>
#include <iostream>

namespace {
  // Recursively process the TOML table. Checks each entry in the table, and
  // if it's a value, it tries to extract it as a boolean and adds it to the
  // enabled_tasks map if successful. If the entry is a sub-table, it calls
  // process_table recursively. 
  void process_table(const cpptoml::table& tbl, std::map<std::string, bool>& enabled_tasks) { 
    for (const auto& entry : tbl) { 
      if (entry.second->is_value()) { 
        auto value = entry.second->as<bool>(); 
        if (value)
          enabled_tasks[entry.first] = value->get(); 
      } 
      else if (entry.second->is_table()) 
        process_table(*entry.second->as_table(), enabled_tasks); 
    } 
  } 
}
#pragma GCC visibility push(default)
namespace stgcore { namespace DCVConfigOptions {

    Instruments::Instruments()
      : hsi2x(),dpin96()
    {
    }

    bool Instruments::operator<(Instruments const& ot) const
    {
      return( std::tie(hsi2x, dpin96) < std::tie(ot.hsi2x,ot.dpin96) ) ;
    }
   
}}
#pragma GCC visibility pop

namespace stgcore { namespace DCVConfigOptions { namespace details {
    template <>
    void fill(Instruments& v, cpptoml::table const& config)
    {
        try { 
          process_table(config, v.enabled_tasks); 
        } catch (const cpptoml::parse_exception& e) { 
          std::cerr << "Error parsing table: " << e.what() << std::endl; 
        } 

        details::fill(v.hsi2x, config);
        details::fill(v.dpin96, config);
   }
}}}
