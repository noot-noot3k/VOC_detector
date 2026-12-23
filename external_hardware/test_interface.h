#ifndef TEST_INTERFACE_H
#define TEST_INTERFACE_H


#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "hardware/irq.h"
#include "hardware/pio.h"

typedef enum{
    TEST_PING,
    TEST_ECHO,
    TEST_RESET,
    TEST_STATUS,
    TEST_ERROR
}TEST_COMMAND_t;

typedef struct{
    char rxdata[16];
    char txdata[16];
    uart_inst_t * uart_id;
    uint baud;

}UART_DATA_t;



class test_interface {
public:


    test_interface(uart_inst_t * uart_id,uint baud); // declaration only
    bool response_to_test_ping();
    bool test_interface_task(void);
    UART_DATA_t m_uart_data_struct;

    TEST_COMMAND_t test_command_state;



private:

    void init_uart(uart_inst_t * uart_id,uint baud);
    bool read_uart_data();
    
    bool _uart_tx_interrupt();

    void* uart_rx_callback_ptr;



};
#endif