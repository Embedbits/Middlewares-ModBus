/**
 * \author Mr.Nobody
 * \file ModBusApp.h
 * \ingroup ModBusApp
 * \brief ModBus handler module common functionality header file.
 *
 * This file contains the configuration and common functionality used
 * internally by the module.
 *
 */

#ifndef MODBUSAPP_MODBUSAPP_H
#define MODBUSAPP_MODBUSAPP_H

#ifdef __cplusplus
extern "C" {
#endif

/* ============================= INCLUDES =================================== */
#include "ModBusApp_Types.h"                /* Module types definitions       */
/* ============================= TYPEDEFS =================================== */

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** Period of ModBusApp_Task() execution in ms [0.001s] */
#define MODBUSAPP_TASK_PERIOD_MS                ( 1u )

/** Slave address of the device [1-247] */
#define MODBUSAPP_SLAVE_ADDRESS                 ( 0x01u )

/** Bus baudrate in bit/s */
#define MODBUSAPP_BUS_BAUDRATE                  ( 19200u )

/** Bus parity (ModBus RTU default is even parity) */
#define MODBUSAPP_BUS_PARITY                    ( MODBUS_PARITY_EVEN )

/** Bus stop bits */
#define MODBUSAPP_BUS_STOPBITS                  ( MODBUS_STOPBIT_1 )

/* ========================= EXPORTED MACROS ================================ */

/* ========================= EXPORTED VARIABLES ============================= */

/* ======================== EXPORTED FUNCTIONS ============================== */

#ifdef __cplusplus
}
#endif

#endif /* MODBUSAPP_MODBUSAPP_H */
