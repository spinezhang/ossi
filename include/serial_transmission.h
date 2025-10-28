#ifndef SERIAL_TRANSMIT_H__
#define SERIAL_TRANSMIT_H__

#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
 extern "C" {
#endif

typedef enum {
    SERIAL_UART = 0,
    SERIAL_I2C,
    SERIAL_SPI
} SerialType;

typedef uintptr_t SerialId;
typedef uintptr_t PortId;

typedef void (*SerialCallback)(PortId port, uintptr_t userContext, int status, uint8_t *data, uint32_t length);

typedef struct {
    void (*init)(PortId port);
    int (*send)(PortId port, uint8_t *buffer, size_t length, SerialCallback callback, uintptr_t userContext);
    int (*receive)(PortId port, uint8_t *buffer, size_t length, SerialCallback callback, uintptr_t userContext);
    int (*sendBlock)(PortId port, uint8_t *buffer, size_t length);
    int (*receiveBlock)(PortId port, uint8_t *buffer, size_t length);
} HardwareOperations;

typedef int (*ReceiveFunc)(SerialId id, uint8_t *buffer, int length);

SerialId SerialInit(SerialType type, PortId port, int msgSize, int recvTimeout, HardwareOperations *operations, ReceiveFunc receiveFunc);
int SerialSend(SerialId id, uint8_t *buffer, size_t length);

#ifdef __cplusplus
}
#endif
#endif /* SERIAL_TRANSMIT_H__ */
