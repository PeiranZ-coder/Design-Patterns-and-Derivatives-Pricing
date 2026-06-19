cmake_minimum_required(VERSION 3.10)
project(OptionPricing VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define source files list for OptionPricing
set(OPTION_PRICING_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/TrinomialTree.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomTree.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Random.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PayOffFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ArgList.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ConcretePayOffs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Observable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Observer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TreeObservable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/OptionPricingReportWriter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ObservableTrees.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

# Define source files for PartI
set(PART_I_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/PartIMain.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TrinomialTree.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomTree.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Random.cpp
)

# Define source files for PartII
set(PART_II_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/PartIIMain.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ArgList.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PayOffFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ConcretePayOffs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TrinomialTree.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RandomTree.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Random.cpp
)

# Create executable files
add_executable(OptionPricing ${OPTION_PRICING_SOURCES})
add_executable(PartI ${PART_I_SOURCES})
add_executable(PartII ${PART_II_SOURCES})

# Add include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Make sure the executables can find their headers
target_include_directories(OptionPricing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(PartI PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(PartII PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Find thread library for parallel computation
if(WIN32)
    # On Windows, directly use Windows native threads
    # No need to find_package for Windows threads
    # We'll add the necessary Windows libraries directly
    set(THREAD_LIBS "")
else()
    # On Unix-like systems, use pthreads
    set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
    find_package(Threads REQUIRED)
    set(THREAD_LIBS ${CMAKE_THREAD_LIBS_INIT})
endif()

# Link standard Windows libraries for threading and other functionality
if(WIN32)
    # Windows standard libraries
    foreach(target OptionPricing PartI PartII)
        target_link_libraries(${target} PRIVATE
            kernel32
            user32
            gdi32
            winspool
            shell32
            ole32
            oleaut32
            uuid
            comdlg32
            advapi32
        )
    endforeach()
else()
    # Link thread library on non-Windows platforms
    target_link_libraries(OptionPricing PRIVATE ${THREAD_LIBS})
    target_link_libraries(PartI PRIVATE ${THREAD_LIBS})
    target_link_libraries(PartII PRIVATE ${THREAD_LIBS})
endif()

# Add compilation options and definitions
if(MSVC)
    target_compile_options(OptionPricing PRIVATE /W4)
    target_compile_options(PartI PRIVATE /W4)
    target_compile_options(PartII PRIVATE /W4)

    # Add Windows-specific definitions
    target_compile_definitions(OptionPricing PRIVATE WIN32 _WINDOWS _WIN32_WINNT=0x0601 NOMINMAX)
    target_compile_definitions(PartI PRIVATE WIN32 _WINDOWS _WIN32_WINNT=0x0601 NOMINMAX)
    target_compile_definitions(PartII PRIVATE WIN32 _WINDOWS _WIN32_WINNT=0x0601 NOMINMAX)
else()
    target_compile_options(OptionPricing PRIVATE -Wall -Wextra)
    target_compile_options(PartI PRIVATE -Wall -Wextra)
    target_compile_options(PartII PRIVATE -Wall -Wextra)
endif()

# Installation rules
install(TARGETS OptionPricing DESTINATION bin)
install(TARGETS PartI DESTINATION bin)
install(TARGETS PartII DESTINATION bin)

# Print build information
message(STATUS "CMAKE_CXX_COMPILER_ID: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "CMAKE_CXX_COMPILER_VERSION: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "CMAKE_CXX_FLAGS: ${CMAKE_CXX_FLAGS}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "CMAKE_BINARY_DIR: ${CMAKE_BINARY_DIR}")
message(STATUS "CMAKE_INSTALL_PREFIX: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "CMAKE_SYSTEM_NAME: ${CMAKE_SYSTEM_NAME}")
message(STATUS "CMAKE_SYSTEM_VERSION: ${CMAKE_SYSTEM_VERSION}")
message(STATUS "CMAKE_GENERATOR: ${CMAKE_GENERATOR}")

# Print source files for debugging
message(STATUS "OptionPricing sources: ${OPTION_PRICING_SOURCES}")
message(STATUS "PartI sources: ${PART_I_SOURCES}")
message(STATUS "PartII sources: ${PART_II_SOURCES}")