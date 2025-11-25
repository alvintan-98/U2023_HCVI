include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := XSDSPTestEUT.cpp    
UTSO_SOURCES := XSDSPTestLIB.cpp 

#una
COPY_FILES += XSDSPTestHUT.una
COPY_FILES += device.uno
#err
COPY_FILES += XSDSPTestEUT.err
#patterns

COPY_FILES += Patterns/X1_CpuLoop.uno
COPY_FILES += Patterns/X1_Dsp_SendAndComp.uno
COPY_FILES += Patterns/X1_Dsp_Send_Dsp_Capt.uno
COPY_FILES += Patterns/X1_Dsp_Send_Dsp_Comp.uno
COPY_FILES += Patterns/X1_Reg_Send_Reg_Comp.uno
COPY_FILES += Patterns/X1_Par_2_Dsp_Sends_Func.uno
COPY_FILES += Patterns/X1_Par_Dsp_Capt_Func.uno
COPY_FILES += Patterns/X1_Par_Dsp_Send_Func.uno
COPY_FILES += Patterns/X1_Par_Reg_Comp_Func.uno
COPY_FILES += Patterns/X1_Par_Reg_Send_Func.uno
COPY_FILES += Patterns/X1_Pat1.uno
COPY_FILES += Patterns/X1_Reg_SendAndComp.uno
COPY_FILES += Patterns/X1_Reg_Send_Dsp_Capt.uno
COPY_FILES += Patterns/X1_Ser_Dsp_Capt_Func.uno
COPY_FILES += Patterns/X1_Ser_Dsp_Comp_Func.uno
COPY_FILES += Patterns/X1_Ser_Dsp_Send_Func.uno
COPY_FILES += Patterns/X1_Ser_Reg_Comp_Func.uno
COPY_FILES += Patterns/X1_Ser_Reg_Send_Func.uno
COPY_FILES += Patterns/X1_CpuLoop_Reg_Send_Func.uno
COPY_FILES += Patterns/X1_CpuLoop_Dsp_Capt_Func.uno

#COPY_FILES += Patterns/X1_Par_Reg_Send_Dsp_Capt_CpuLoop.uno
COPY_FILES += Patterns/X1_Par_Dsp_Send_Func2.uno

COPY_FILES += Patterns/X2_Pat1.uno
COPY_FILES += Patterns/X2_Par_Dsp_Send_Func.uno
COPY_FILES += Patterns/X2_Par_Reg_Send_Func.uno
COPY_FILES += Patterns/X2_Par_Dsp_Capt_Func.uno

COPY_FILES += Patterns/X2_Ser_Dsp_Send_Func.uno
COPY_FILES += Patterns/X2_Ser_Reg_Send_Func.uno
COPY_FILES += Patterns/X2_Ser_Dsp_Capt_Func.uno

#eut specific
COPY_FILES += unison_config

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lglobal_xs_digital


include /vobs/lc-comp/cosmos/environment/make/eut.mk

