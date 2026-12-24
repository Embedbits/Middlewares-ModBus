# Template version: 0.0.1
# Sets the version of CMakeLists.txt file.
# Never, under any circumstances, change this line. It is used by
# the module generation script to identify the template version.

#======================== Library configuration ===============================#
# Publicly included directories to provide headers include
set( ModBusApp_PublicIncludeDirs
    
)


# Privately included directories to provide headers include
set( ModBusApp_PrivateIncludeDirs
    ${CMAKE_CURRENT_SOURCE_DIR}
)


# Source files list for current library generation
set( ModBusApp_SourceFiles
    ModBusApp.cpp
    ModBusApp_Data.cpp
    ModBusApp_PhyUsart.cpp
    ModBusApp_Hal.c
)


# List of public header files provided by the current library
set( ModBusApp_PublicHeaders 
    ModBusApp_Types.h
    ModBusApp_Port.h
)


# List of dependent libraries that are publicly used by the current library
set( ModBusApp_PublicDependentLibs
    ModBusCore_Lib
)


# List of dependent libraries that are privately used by the current library
set( ModBusApp_PrivateDependentLibs
    
)


#========================== Library generation ================================#
# Create library
add_library(ModBusApp_Lib STATIC ${ModBusApp_SourceFiles})


# Include necessary libraries to the target
target_link_libraries( ModBusApp_Lib
    PUBLIC 
        ${ModBusApp_PublicDependentLibs} 
    PRIVATE 
        ${ModBusApp_PrivateDependentLibs}
)


# Set public headers directory path in build folder
set(PUBLIC_HEADERS_DIR ${CMAKE_CURRENT_BINARY_DIR}/PublicHeaders)

# Generates the public headers directory in build folder
file(MAKE_DIRECTORY ${PUBLIC_HEADERS_DIR})

# Process all public headers
foreach(PublicHeader IN LISTS ModBusApp_PublicHeaders)
    
    # Copy (or configure) only the public header there
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/${PublicHeader} 
        ${PUBLIC_HEADERS_DIR}/${PublicHeader}
        COPYONLY
    )
    
endforeach()


# Set include directories for the created target
target_include_directories( ModBusApp_Lib
    PUBLIC
        $<BUILD_INTERFACE:${PUBLIC_HEADERS_DIR}>
        $<INSTALL_INTERFACE:include>
        ${ModBusApp_PublicIncludeDirs}
    PRIVATE
        ${ModBusApp_PrivateIncludeDirs}
)


# Print status message
message(STATUS "ModBusApp_Lib library created")

#========================= Documentation configuration ========================#
if(DOXYGEN_AVAILABLE STREQUAL "ON")
    Doxygen_AddPath("${CMAKE_CURRENT_SOURCE_DIR}/")
endif()
