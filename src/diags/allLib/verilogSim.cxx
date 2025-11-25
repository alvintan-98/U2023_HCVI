// Singleton which contains current value of VerilogSim at beginning of Test
// rrvt 6/28/01


#include "verilogSim.hxx"
#include "diagOpVar.hxx"


VerilogSim* VerilogSim::singleton        = 0;
boolean     VerilogSim::diagUsesHardware = TRUE;


VerilogSim::VerilogSim() 
{
   DiagOpVar var(VerilogSimName, EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);       
   //  -jnn- need to set tr_sp->hwp_to_verilog for the PatternLog test to work for Verilog, the HW and the Sim
   tr_sp->hwp_to_verilog = var.Boolean();
   diagUsesHardware = tr_sp->hwp_to_hw || tr_sp->hwp_to_verilog || var.Boolean();
}

