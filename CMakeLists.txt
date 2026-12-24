################################################################################
# Author: Mr.Nobody
# file:  CMakeLists.txt
# brief: ModBus middleware - root of the vendored component
#        (Middlewares/Core/ModBus).
#
# Content of the component:
#   ModBus/     ModBus RTU stack library (ModBusCore_Lib)
#   Example/    Template of the project handler module ModBusApp
#   Tests/      Unit tests of the stack and of the example
#
# The component creates and wires its handler module itself - the middleware
# import of EmBi platform does not scaffold a handler module for a component
# with Example/. The first time the project is configured, the example is
# copied into the handler module folder Middlewares/ModBusApp (ModBusApp.cpp,
# ModBusApp.h, ModBusApp_Port.h, ModBusApp_Types.h, ModBusApp_Data.*,
# ModBusApp_PhyUsart.*, ModBusApp_Hal.*, CMakeLists.txt). The handler module
# belongs to the project and it is never overwritten afterwards. It is added
# to the build here, after the stack library it links, unless
# Middlewares.cmake of the project adds it.
#
# A project imported by an older middleware import contains the unmodified
# scaffold of the handler module (ModBusApp.c with empty ModBusApp_Task) wired
# by Middlewares.cmake - the scaffold is replaced by the example. A project
# with the handler module of an older version of the component
# (Middlewares/ModBus with ModBus.cpp) keeps it - ModBusApp is not created, so
# the handler module is never built twice.
################################################################################

#========================== Handler module seeding ============================#

# Middlewares/Core/ModBus -> Middlewares
get_filename_component(MODBUS_CORE_DIR "${CMAKE_CURRENT_LIST_DIR}" DIRECTORY)
get_filename_component(MODBUS_CORE_DIR_NAME "${MODBUS_CORE_DIR}" NAME)
get_filename_component(MODBUS_MIDDLEWARES_DIR "${MODBUS_CORE_DIR}" DIRECTORY)

# Name of the project handler module (folder, files, library ModBusApp_Lib)
set(MODBUS_HANDLER_NAME "ModBusApp")

set(MODBUS_EXAMPLE_DIR  "${CMAKE_CURRENT_LIST_DIR}/Example")
set(MODBUS_HANDLER_DIR  "${MODBUS_MIDDLEWARES_DIR}/${MODBUS_HANDLER_NAME}")

# Handler module of an older version of the component (folder, main source)
set(MODBUS_LEGACY_HANDLER_DIR     "${MODBUS_MIDDLEWARES_DIR}/ModBus")
set(MODBUS_LEGACY_HANDLER_SOURCE  "${MODBUS_LEGACY_HANDLER_DIR}/ModBus.cpp")

#------------------------------------------------------------------------------#
# Copies the example into the handler module folder Middlewares/ModBusApp
# (files of the example overwrite files with the same name).
#------------------------------------------------------------------------------#
function(ModBus_CopyExample)

    file(MAKE_DIRECTORY "${MODBUS_HANDLER_DIR}")

    file(GLOB EXAMPLE_FILES LIST_DIRECTORIES false "${MODBUS_EXAMPLE_DIR}/*")

    foreach(EXAMPLE_FILE IN LISTS EXAMPLE_FILES)
        get_filename_component(EXAMPLE_FILE_NAME "${EXAMPLE_FILE}" NAME)
        file(COPY_FILE "${EXAMPLE_FILE}" "${MODBUS_HANDLER_DIR}/${EXAMPLE_FILE_NAME}")
    endforeach()

endfunction()

#------------------------------------------------------------------------------#
# Creates the project handler module Middlewares/ModBusApp from the example if
# the example has not been copied yet (ModBusApp.cpp does not exist).
#
# The folder can contain the empty scaffold of an older middleware import of
# EmBi platform (ModuleInit). The scaffold is replaced by the example only if
# it is still unmodified (scaffold ModBusApp.c with empty ModBusApp_Task),
# otherwise the folder is left untouched - it is the handler module of the
# project.
#
# No handler module is created when the component is not located in
# Middlewares/Core, when it is configured by standalone unit testing
# (UNIT_TEST_MODULE_PATH) or when the project keeps the handler module of an
# older version of the component (Middlewares/ModBus).
#
# OUT_HANDLER_USED [out]: TRUE - the handler module folder belongs to this
#                         configuration (to be added to the build when it
#                         contains CMakeLists.txt), FALSE - not used.
#------------------------------------------------------------------------------#
function(ModBus_SeedHandlerModule OUT_HANDLER_USED)

    set(HANDLER_USED TRUE)
    set(SCAFFOLD_SOURCE "${MODBUS_HANDLER_DIR}/${MODBUS_HANDLER_NAME}.c")

    file(GLOB HANDLER_FILES "${MODBUS_HANDLER_DIR}/*")

    if(NOT MODBUS_CORE_DIR_NAME STREQUAL "Core")

        message(STATUS "ModBus: not located in Middlewares/Core, handler module is not created.")
        set(HANDLER_USED FALSE)

    elseif(DEFINED UNIT_TEST_MODULE_PATH)

        message(STATUS "ModBus: standalone unit testing, handler module is not created.")
        set(HANDLER_USED FALSE)

    elseif(EXISTS "${MODBUS_HANDLER_DIR}/${MODBUS_HANDLER_NAME}.cpp")

        message(STATUS "ModBus: handler module ${MODBUS_HANDLER_DIR} found.")

    elseif(EXISTS "${MODBUS_LEGACY_HANDLER_SOURCE}")

        message(WARNING "ModBus: handler module of an older version found in ${MODBUS_LEGACY_HANDLER_DIR} "
                        "(ModBus.cpp, functions ModBus_*) - ${MODBUS_HANDLER_NAME} is not created. "
                        "Rename it to ${MODBUS_HANDLER_NAME} (folder, files, functions ${MODBUS_HANDLER_NAME}_*) "
                        "or delete it to get the example.")
        set(HANDLER_USED FALSE)

    elseif(EXISTS "${SCAFFOLD_SOURCE}")

        file(READ "${SCAFFOLD_SOURCE}" SCAFFOLD_CONTENT)

        string(FIND "${SCAFFOLD_CONTENT}" "This function shall be called in the main loop of the application" SCAFFOLD_TEXT_INDEX)

        if(SCAFFOLD_TEXT_INDEX EQUAL -1)

            message(WARNING "ModBus: ${MODBUS_HANDLER_DIR} contains handler module of the project (${MODBUS_HANDLER_NAME}.c), "
                            "example is not copied. Delete the folder to get the example.")

        elseif(NOT SCAFFOLD_CONTENT MATCHES "void ${MODBUS_HANDLER_NAME}_Task\\( void \\)[\r\n]+\\{[ \t\r\n]*\\}")

            message(WARNING "ModBus: ${MODBUS_HANDLER_DIR} contains handler module of the project (${MODBUS_HANDLER_NAME}.c), "
                            "example is not copied. Delete the folder to get the example.")

        else()

            ModBus_CopyExample()

            # Scaffold source is replaced by ModBusApp.cpp
            file(REMOVE "${SCAFFOLD_SOURCE}")

            message(STATUS "ModBus: scaffold ${MODBUS_HANDLER_DIR} replaced by example - adapt it to the application "
                           "(tests of the scaffold in Tests/ are no longer built).")

        endif()

    elseif(HANDLER_FILES)

        message(WARNING "ModBus: ${MODBUS_HANDLER_DIR} is not empty, example is not copied. "
                        "Delete the folder to get the example.")

    else()

        ModBus_CopyExample()

        message(STATUS "ModBus: handler module created from example in ${MODBUS_HANDLER_DIR} - adapt it to the application.")

    endif()

    set(${OUT_HANDLER_USED} ${HANDLER_USED} PARENT_SCOPE)

endfunction()

#------------------------------------------------------------------------------#
# Checks whether Middlewares.cmake of the project adds the handler module
# folder (written by an older middleware import of EmBi platform).
#
# OUT_WIRED [out]: TRUE - Middlewares.cmake adds Middlewares/ModBusApp,
#                  FALSE - it does not.
#------------------------------------------------------------------------------#
function(ModBus_IsHandlerWiredByProject OUT_WIRED)

    set(WIRED FALSE)
    set(MIDDLEWARES_CMAKE "${MODBUS_MIDDLEWARES_DIR}/Middlewares.cmake")
    set(HANDLER_LINE "add_subdirectory(\${CMAKE_CURRENT_LIST_DIR}/${MODBUS_HANDLER_NAME})")

    if(EXISTS "${MIDDLEWARES_CMAKE}")

        file(READ "${MIDDLEWARES_CMAKE}" MIDDLEWARES_CONTENT)

        string(FIND "${MIDDLEWARES_CONTENT}" "${HANDLER_LINE}" HANDLER_LINE_INDEX)

        if(HANDLER_LINE_INDEX EQUAL -1)
            set(WIRED FALSE)
        else()
            set(WIRED TRUE)
        endif()

    else()

        set(WIRED FALSE)

    endif()

    set(${OUT_WIRED} ${WIRED} PARENT_SCOPE)

endfunction()


ModBus_SeedHandlerModule(MODBUS_HANDLER_USED)

#============================ Stack library ===================================#

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/ModBus)

#========================= Project handler module =============================#
# Added here, after the stack library it links - unless Middlewares.cmake of
# the project adds it (older middleware import) or it is already added.

ModBus_IsHandlerWiredByProject(MODBUS_HANDLER_WIRED)

if(NOT MODBUS_HANDLER_USED)

    message(STATUS "ModBus: handler module ${MODBUS_HANDLER_NAME} is not added to the build.")

elseif(NOT EXISTS "${MODBUS_HANDLER_DIR}/CMakeLists.txt")

    message(WARNING "ModBus: ${MODBUS_HANDLER_DIR} contains no CMakeLists.txt, handler module is not added to the build.")

elseif(MODBUS_HANDLER_WIRED)

    message(STATUS "ModBus: handler module ${MODBUS_HANDLER_NAME} is added to the build by Middlewares.cmake.")

elseif(TARGET ${MODBUS_HANDLER_NAME}_Lib)

    message(STATUS "ModBus: handler module ${MODBUS_HANDLER_NAME} is already added to the build.")

else()

    add_subdirectory("${MODBUS_HANDLER_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/${MODBUS_HANDLER_NAME}")

endif()

#========================= Unit tests configuration ===========================#
if(UNIT_TESTING_AVAILABLE STREQUAL "ON")
    UnitTesting_AddPath("${CMAKE_CURRENT_SOURCE_DIR}/Tests/UnitTests")
endif()

#===================== Integration tests configuration ========================#
if(INTEGRATION_TESTING_AVAILABLE STREQUAL "ON")
    IntegrationTesting_AddPath("${CMAKE_CURRENT_SOURCE_DIR}/Tests/IntegrationTests")
endif()

#========================= Documentation configuration ========================#
if(DOXYGEN_AVAILABLE STREQUAL "ON")
    Doxygen_AddPath("${CMAKE_CURRENT_SOURCE_DIR}/ModBus")
endif()
