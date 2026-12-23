#include "test_interface.h"
//DEFINES
 
// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 4
#define UART_RX_PIN 5

#define UART_ID uart1
 
//VARIABLES
 
static bool data_recieved = false;
static uint8_t temp_rxdata[8];
 
//FUNCTIONS
test_interface::test_interface(uart_inst_t * uart_id,uint baud)
{
    this->test_command_state = TEST_PING;
    this->init_uart(uart_id,baud);
    this->m_uart_data_struct.uart_id = uart_id;
    this->m_uart_data_struct.baud = baud;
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

    uart_set_hw_flow(uart_id, false, true);
    // set format similar to the serial terminal
    uart_set_format(uart_id, 8, 1, UART_PARITY_NONE);

    uart_set_translate_crlf(uart_id, true);
    // need to set up the interruptsto run this correctly because I can't see the damn inputs at the moment. 
    // also I need to add a linter to this thing. maybe I can find something on github to use. 

    // uart_set_fifo_enabled(uart_id, true); // this is default
    //add the shared handler for RX
    irq_add_shared_handler(UART1_IRQ, this->_uart_rx_interrupt, PICO_SHARED_IRQ_HANDLER_DEFAULT_ORDER_PRIORITY);
    // should enable the interrupt?
   

    uart_set_irqs_enabled(uart_id, true, false);

    irq_set_enabled(UART1_IRQ, true);

}


bool test_interface::read_uart_data()
{





    

    return true;
}

void test_interface::_uart_rx_interrupt()
{
    data_recieved = true;
    uint8_t timer = 0;
    //need some sort of timeout or to flush buffer?
    // if(uart_is_readable(UART_ID))
    // {
       //uart_read_blocking(UART_ID, temp_rxdata, 8); // this just hangs the system up

       //okay took the blocking component out and just reading it from the stupid thing

        for (size_t i = 0; i < 8; ++i) {
            temp_rxdata[i] = (uint8_t) uart_get_hw(UART_ID)->dr;
        }

       //may have to try and memcpy out of the fricking fifo
    // }
    
}

bool test_interface::_uart_tx_interrupt()
{
    return true;
}