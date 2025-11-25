# only doing the MIU tests on AL9/2023_MIU from now on, so skip if on C7
if(NOT ${ARCH_NAME} MATCHES "x86_64_linux_3.10.0")
    find_package(Boost 1.62
        REQUIRED
        COMPONENTS atomic unit_test_framework filesystem program_options system regex)

    find_package(stgcore_build_utils REQUIRED)
    find_package(stgcore_common_utils REQUIRED)
    find_package(stgcore_uipc REQUIRED)

    # Initialize environment variables for test
    # by compiling it in we create executables that work with totalview
    configure_file(initEnvironment.cpp.in initEnvironment.cpp.tmp)
    file(GENERATE OUTPUT "initEnvironment_$<CONFIG>.cpp" INPUT ${CMAKE_CURRENT_BINARY_DIR}/initEnvironment.cpp.tmp)

    add_library(TestCommon OBJECT 
        StateCallback.cpp
        StreamCallback.cpp
        ProgramEventsCallback.cpp
        initEnvironment_$<CONFIG>.cpp
        GlobalFixture.cpp
    )
    target_link_libraries(TestCommon PRIVATE stgcore::uxi stgcore::comm_utils stgcore::tpra Boost::program_options Boost::filesystem)

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/ErrorProgram/build/x86_64_linux_5.14.0/libAppLib.un.so
        COMMAND ${METHOD_COMPILER} -force -f ${CMAKE_CURRENT_BINARY_DIR}/ErrorProgram/errortest.una
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/ErrorProgram/errortest.una
    )
    add_custom_target(errorProgramAppLib ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/ErrorProgram/build/x86_64_linux_5.14.0/libAppLib.un.so)

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/MiuProgram/build/x86_64_linux_5.14.0/libAppLib.un.so
        COMMAND ${METHOD_COMPILER} -force -f ${CMAKE_CURRENT_BINARY_DIR}/MiuProgram/MiuProgram.una
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/MiuProgram/MiuProgram.una
    )
    add_custom_target(miuProgramAppLib ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/MiuProgram/build/x86_64_linux_5.14.0/libAppLib.un.so)

    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/SyncProgram/build/x86_64_linux_5.14.0/libAppLib.un.so
        COMMAND ${METHOD_COMPILER} -force -f ${CMAKE_CURRENT_BINARY_DIR}/SyncProgram/MiuProgram.una
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/SyncProgram/MiuProgram.una
    )
    add_custom_target(errorTestAppLib ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/SyncProgram/build/x86_64_linux_5.14.0/libAppLib.un.so)

    add_executable(miuAbortLoadTest AbortLoadTest.cpp)
    target_link_libraries(miuAbortLoadTest TestCommon stgcore::uxi stgcore::comm_utils Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuDispatchTest dispatchTest.cpp)
    target_link_libraries(miuDispatchTest TestCommon stgcore::uxi stgcore::comm_utils Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuErrorTest errorPubTest.cpp ErrorCallback.cpp)
    target_link_libraries(miuErrorTest TestCommon stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuStateTest StatePublisherTest.cpp)
    target_link_libraries(miuStateTest TestCommon stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuTesterSessTest TesterSessionTest.cpp)
    target_link_libraries(miuTesterSessTest TestCommon stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuProgSessTest ProgramSessionTest.cpp)
    target_link_libraries(miuProgSessTest TestCommon stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuProductionTest ProductionTest.cpp)
    target_link_libraries(miuProductionTest TestCommon stgcore::comm_utils stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuInstanceApiTest InstanceApiTest.cpp)
    target_link_libraries(miuInstanceApiTest TestCommon stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_executable(miuSyncClientTest SyncClientTest.cpp SyncPublisher.cpp initEnvironment_$<CONFIG>.cpp)
    target_link_libraries(miuSyncClientTest idl::SubflowSync TestCommon stgcore::comm_utils stgcore::subflowsync_client stgcore::uipc stgcore::uxi Boost::filesystem Boost::program_options Boost::unit_test_framework Boost::regex)

    add_test(NAME miuAbortLoadTest COMMAND miuAbortLoadTest)
    add_test(NAME miuDispatchTest COMMAND miuDispatchTest)
    add_test(NAME miuErrorTest COMMAND miuErrorTest)
    add_test(NAME miuStateTest COMMAND miuStateTest)
    add_test(NAME miuTesterSessTest COMMAND miuTesterSessTest)
    add_test(NAME miuProgSessTest COMMAND miuProgSessTest)
    add_test(NAME miuProductionTest COMMAND miuProductionTest)
    add_test(NAME miuInstanceApiTest COMMAND miuInstanceApiTest)
    add_test(NAME miuSyncClientTest COMMAND miuSyncClientTest)
    set_tests_properties(miuDispatchTest   PROPERTIES 
        TIMEOUT             200)
    set_tests_properties(miuErrorTest   PROPERTIES 
        TIMEOUT             200)
    set_tests_properties(miuStateTest   PROPERTIES 
        TIMEOUT             200)
    set_tests_properties(miuTesterSessTest   PROPERTIES 
        TIMEOUT             200)
    set_tests_properties(miuProgSessTest   PROPERTIES 
        TIMEOUT             200)
    set_tests_properties(miuProductionTest   PROPERTIES 
        TIMEOUT             200)
    set_tests_properties(miuInstanceApiTest   PROPERTIES 
        TIMEOUT             600)
    set_tests_properties(miuSyncClientTest   PROPERTIES 
        TIMEOUT             600)

    # copy files into the build directory for running unit tests
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/unison_config DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/SimpleTest.una DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/ErrorProgram DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/MiuProgram DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/SyncProgram DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

endif()
