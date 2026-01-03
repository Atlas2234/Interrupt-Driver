#include <linux/module.h>
#include <linux/init.h>
#include <linux/gpio.h>
#include <linux/interrupt.h>

// Variable contains pin number of interrupt controller to which GPIO 17 is mapped to.
unsigned int irq_number;

// Interrupt service routine (interrupt handler). Called when the interrupt is triggered.
static irq_handler_t gpio_irq_handler(unsigned int irq, void *dev_id, struct pt_regs *regs) {
    pr_info("gpio_irq: Interrupt was triggered and ISR was called!\n");
    // Acknowledge the interrupt and return.
    return (irq_handler_t) IRQ_HANDLED;
}

static int __init ModuleInit(void) {
    pr_info("gpio_irq: Loading module...\n");

    // GPIO code
    if(gpio_request(17, "rpi-gpio-17")) {
        pr_err("Error!\nCan not allocate GPIO 17\n");
        return -1;
    }

    if(gpio_direction_input(17)) {
        pr_err("Error!\nCan not set GPIO 17 to input!\n");
        gpio_free(17);
        return -1;
    }

    // Set the interrupt
    // Find interrupt number that maps to GPIO 17.
    irq_number = gpio_to_irq(17);

    // Request the interrupt and map the interrupt to our irq handler.
    if(request_irq(irq_number, (irq_handler_t) gpio_irq_handler, IRQF_TRIGGER_RISING, "my_gpio_irq", NULL,) != 0) {
        // Handling error for request_irq failure.
        pr_err("Error!\nCan not request interrupt number: %d\n", irq_number);
        gpio_free(17);
        return -1;
    }

    pr_info("Done!\n");
    pr_info("GPIO 17 is mapped to IRQ number: %d\n", irq_number);
    return 0;
}

static void __exit ModuleExit(void) {
    pr_info("gpio_irq: unloading module...\n");
    free_irq(irq_number, NULL);
    gpio_free(17);
}

module_init(ModuleInit);
module_exit(ModuleExit);


// Meta Information
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Atlas");
MODULE_DESCRIPTION("A simple GPIO interrupt driver");