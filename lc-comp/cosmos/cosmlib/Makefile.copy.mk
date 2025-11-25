include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	array/ArrayDefinitions.h \
	array/BasicArray.h \
	array/BitArray.h \
	array/ConstBasicArray.h \
	array/ConstBitArray.h \
	array/Traits.h \
	autolog/AutoLog.h \
	autolog/GenericLogControl.h \
	bitmask/BitMask.h \
	exception/Abort.h \
	exception/BaseAbort.h \
	exception/BaseException.h \
	exception/Exceptions.h \
	file/FileUtil.h \
	file/DirectoryTree.h \
	managed_object/ManagedObjectContainers.h \
	numeric/AccumValues.h \
	numeric/AutoValues.h \
	numeric/EngValue.h \
	silo/SiloFactoryInterface.h \
	silo/Silo.h \
	string_util/EnvAccess.h \
	string_util/OStreamFlags.h \
	string_util/PooledString.h \
	thread_support/AsyncFifo.h \
	thread_support/AtomicCounter.h \
	thread_support/AutoTune.h \
	thread_support/BasicThread.h \
	thread_support/FutureData.h \
	thread_support/Mutex.h \
	thread_support/ThreadTagger.h \
	time/CpuTickTime.h \
	time/LoopTimer.h \
	time/MicroSecDelay.h \
	token/NameToken.h \
	token/NameTokenTree.h \
	token/TokenCodeSet.h \
	token/Token.h \
	token/TokenTable.h \
	token/TokenTree.h \
	unit_test/UnitTest.h \
	xml/XmlParser.h \
	command_processor/Command.h \
	command_processor/CommandProcessor.h \

COPY_DEST := $(TARGET_DEST)/3pdi/include/cosmlib

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
