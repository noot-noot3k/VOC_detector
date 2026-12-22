    
// For more examples of I2C use see https://github.com/raspberrypi/pico-examples/tree/master/i2c


#include "i2c_hw.h"

// I2C defines
// This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c1
#define I2C_SDA 14
#define I2C_SCL 15
#define I2C_SPEED 400*1000
#define SGP40_ADDR 0x59

//VARIABLES



//FUNCTIONS

i2c_hw::i2c_hw(void ){

    //setup the GPIOs
    setup_i2c();
    m_i2c_state = PING1;

}

bool i2c_hw::ping_SGP40( void )
{

    return true;
}

bool i2c_hw::setup_i2c( void){

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, I2C_SPEED);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    return true;

}

bool i2c_hw::handshake_SGP40(void)
{

    switch(this->m_i2c_state)
    {
        PING1:

            if(this->write_SGP40() != 1)
            {
                this->m_i2c_state = READ_PING;
            }else{
                this->m_i2c_state = FAULT;
            }

            
            break;
        READ_PING:
            break;
        FAULT:
            break;
    }

    return true;
}

uint16_t i2c_hw::read_SGP40(void)
{
    uint16_t read_data_buffer = 0;


    return read_data_buffer;


}

uint16_t i2c_hw::write_SGP40(void)
{

    const uint8_t* write_buffer;
    uint16_t write_error = 0;

    uint8_t command[2];

    command[0] = 0x36;
    command[1] = 0x82;

    write_buffer = command;

    if(i2c_write_timeout_us(I2C_PORT,SGP40_ADDR, write_buffer,2,true,100) != 2)
    {
        write_error = 1;
    }

    return write_error;

}
