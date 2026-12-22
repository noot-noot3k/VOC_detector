#ifndef I2C_HW_H
#define I2C_HW_H

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

typedef enum{

    PING1,
    READ_PING,
    FAULT    

}I2C_STATE_MACHINE_t;

class i2c_hw {
public: 

    i2c_hw(void);
    bool ping_SGP40( void );
    uint16_t read_SGP40(void);
    uint16_t write_SGP40(void);


private:

    bool setup_i2c(void);
    bool handshake_SGP40(void);
    I2C_STATE_MACHINE_t m_i2c_state;


};

#endif