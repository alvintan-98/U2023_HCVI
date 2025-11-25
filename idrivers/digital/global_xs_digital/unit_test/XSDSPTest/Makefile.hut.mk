include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := XSDSPTestHUT.cpp
UTSO_SOURCES := XSDSPTestLIB.cpp 

#una
COPY_FILES += $(wildcard *HUT.una)
COPY_FILES += device.uno
#err
COPY_FILES += XSDSPTestLIB.err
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

#hut specific
COPY_FILES += README.txt
COPY_FILES += $(wildcard *.qfc)

CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3 

LIBPATHS:= \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lglobal_xs_digital

include /vobs/lc-comp/cosmos/environment/make/hut.mk

