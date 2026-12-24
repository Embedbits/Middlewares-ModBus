/**
 * \defgroup ModBusApp ModBusApp
 * \brief ModBus module
 */

/**
 * \author Mr.Nobody
 * \file ModBusApp_Types.h
 * \ingroup ModBusApp
 * \brief ModBus handler module global types definition
 *
 * This file contains the types definitions used across the module and are
 * available for other modules through Port file. Types of ModBus stack
 * (Core/ModBus) are provided by ModBus_Core_Types.h.
 *
 */

#ifndef MODBUSAPP_MODBUSAPP_TYPES_H
#define MODBUSAPP_MODBUSAPP_TYPES_H
/* ============================== INCLUDES ================================== */
#include "stdint.h"                         /* Standard types definition      */
#include "ModBus_Core_Types.h"              /* ModBus stack common types      */
/* ========================== SYMBOLIC CONSTANTS ============================ */

/* ========================== EXPORTED MACROS =============================== */

/* ============================== TYPEDEFS ================================== */

/** \brief Type signaling major version of SW module */
typedef uint8_t modBusApp_MajorVersion_t;


/** \brief Type signaling minor version of SW module */
typedef uint8_t modBusApp_MinorVersion_t;


/** \brief Type signaling patch version of SW module */
typedef uint8_t modBusApp_PatchVersion_t;


/** \brief Type signaling actual version of SW module */
typedef struct
{
    modBusApp_MajorVersion_t Major; /**< Major version */
    modBusApp_MinorVersion_t Minor; /**< Minor version */
    modBusApp_PatchVersion_t Patch; /**< Patch version */
}   modBusApp_ModuleVersion_t;

/* ========================== EXPORTED VARIABLES ============================ */

/* ========================= EXPORTED FUNCTIONS ============================= */

#endif /* MODBUSAPP_MODBUSAPP_TYPES_H */
