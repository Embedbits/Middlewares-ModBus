/**
 * \author Mr.Nobody
 * \file ModBusApp_Port.h
 * \ingroup ModBusApp
 * \brief ModBus handler module public functionality
 *
 * This file contains all available public functionality, any other files shall
 * not used outside of the module.
 *
 * Usage:
 * \code
 * ModBusApp_Init();
 *
 * while( 1 )
 * {
 *     ModBusApp_Task();    // called every MODBUSAPP_TASK_PERIOD_MS (ModBusApp.h)
 * }
 * \endcode
 */

#ifndef MODBUSAPP_MODBUSAPP_PORT_H
#define MODBUSAPP_MODBUSAPP_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

/* ============================== INCLUDES ================================== */
#include "ModBusApp_Types.h"                /* Module types definition        */
/* ============================== TYPEDEFS ================================== */

/* ========================== SYMBOLIC CONSTANTS ============================ */

/* ========================== EXPORTED MACROS =============================== */

/* ========================== EXPORTED VARIABLES ============================ */

/* ========================= EXPORTED FUNCTIONS ============================= */

modBusApp_ModuleVersion_t   ModBusApp_Get_ModuleVersion        ( void );

void                        ModBusApp_Init                     ( void );
void                        ModBusApp_Deinit                   ( void );
void                        ModBusApp_Task                     ( void );

#ifdef __cplusplus
}
#endif

#endif /* MODBUSAPP_MODBUSAPP_PORT_H */
