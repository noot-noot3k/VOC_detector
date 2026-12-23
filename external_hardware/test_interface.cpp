#include "test_interface.h"
//DEFINES
 
// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 4
#define UART_RX_PIN 5

#define UART_ID uart1
#define UART_BUF_SIZE 4


/**
 * FRAME SETUP
 * 4 bytes per frame
 * 
 * RECEIVE
 * byte 0: command
 * byte 1-3: data
 * 
 * SEND
 * byte 0: command
 * byte 1-3: data
 * 
 */
 
//VARIABLES
 
static bool data_recieved = false;

void uart_rx_callback(void* data);
 
//FUNCTIONS
test_interface::test_interface(uart_inst_t * uart_id,uint baud)
{
    this->test_command_state = TEST_PING;
    this->init_uart(uart_id,baud);
    this->m_uart_data_struct.uart_id = uart_id;
    this->m_uart_data_struct.baud = baud;
    uart_rx_callback_ptr = this;
}

bool test_interface::test_interface_task(void)
{
    switch(this->test_command_state)
    {
        case TEST_PING:
                response_to_test_ping();
            break;
        case TEST_ECHO:
            break;
        case TEST_RESET:
            break;
        case TEST_STATUS:
            break;
        case TEST_ERROR:
            break;
        default:
            break;

    }


    return true;
}

bool test_interface::response_to_test_ping()
{   

    this->read_uart_data();

    return true;
}


void test_interface::init_uart(uart_inst_t * uart_id,uint baud)
{

    // Set up our UART      
    uart_init(uart_id, baud);
    // Set the TX and RX pins by using the function select on the GPIO
    // Set datasheet for more information on function select
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
    
    // Use some the various UART functions to send out data
    // In a default system, printf will also output via the default UART

    // uart_set_hw_flow(uart_id, false, true);
    // set format similar to the serial terminal
    uart_set_format(uart_id, 8, 1, UART_PARITY_NONE);


    // okay no more interrupts. now we run the callback system with stdio
    void (*fn)(void*) = &uart_rx_callback;
    stdio_set_chars_available_callback(fn,this->uart_rx_callback_ptr);

}


bool test_interface::read_uart_data()
{

    if(data_recieved)
    {

        for(int i=0;i<4;i++)
        {
            printf("%c",this->m_uart_data_struct.rxdata[i]);
        }
        
        
        data_recieved = false;
    }

    return true;
}

void uart_rx_callback( void* object)
{
    // so i'll have to agree on what the size of a call is for this to work correctly
    // I think I'll settle on 8 bytes. 
    test_interface* obj = (test_interface*)object; // let's see lol
    data_recieved = true;


    for(uint8_t iterate_rx_data = 0; iterate_rx_data < UART_BUF_SIZE; iterate_rx_data++)
    {
        obj->m_uart_data_struct.rxdata[iterate_rx_data] = stdio_getchar_timeout_us(10);
    }

    stdio_flush();
    
}

bool test_interface::_uart_tx_interrupt()
{
    return true;
}