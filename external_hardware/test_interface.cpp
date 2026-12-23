#include "test_interface.h"
//DEFINES
 
// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 4
#define UART_RX_PIN 5
 
//VARIABLES
 
static bool data_recieved = false;
static char temp_rxdata[8];
 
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
   // uart_set_fifo_enabled(uart_id, true);

    uart_set_format(uart_id, 8, 1, UART_PARITY_NONE);
    // need to set up the interruptsto run this correctly because I can't see the damn inputs at the moment. 
    // also I need to add a linter to this thing. maybe I can find something on github to use. 

    

    irq_add_shared_handler(UART1_IRQ, this->_uart_rx_interrupt, PICO_SHARED_IRQ_HANDLER_DEFAULT_ORDER_PRIORITY);

    uart_set_irqs_enabled(uart_id, true, false);

}


bool test_interface::read_uart_data()
{




        // stdio_put_string(this->m_uart_data_struct.rxdata, data_index,false,false);
        // data_index = 0;

    

    return true;
}

void  test_interface::_uart_rx_interrupt()
{
    data_recieved = true;


    stdio_get_until(temp_rxdata,8,1000);
    
    irq_clear(UART1_IRQ);
}

bool test_interface::_uart_tx_interrupt()
{
    return true;
}

/**
 * // IRQ fires when RX FIFO is non-empty
static void pio_irq_func(void) {
    while (!pio_sm_is_rx_fifo_empty(pio, sm)) {
        char c = uart_rx_program_getc(pio, sm);
        queue_try_add(&fifo, &c);   // store for later processing
    }
}h

// Setup
bool ok = pio_claim_free_sm_and_add_program_for_gpio_range(
    &uart_rx_program, &pio, &sm, &offset, PIO_RX_PIN, 1, true);
uart_rx_program_init(pio, sm, offset, PIO_RX_PIN, BAUD);

int irq_num = pio_get_irq_num(pio, 0);
irq_add_shared_handler(irq_num, pio_irq_func,
    PICO_SHARED_IRQ_HANDLER_DEFAULT_ORDER_PRIORITY);
irq_set_enabled(irq_num, true);

uint irq_idx = irq_num - pio_get_irq_num(pio, 0);
pio_set_irqn_source_enabled(pio, irq_idx,
    pio_get_rx_fifo_not_empty_interrupt_source(sm), true);   
 */