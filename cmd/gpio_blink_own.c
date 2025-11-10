

#include <common.h>
#include <command.h>       // Needed for U_BOOT_CMD()
#include <asm/gpio.h>      // GPIO functions
#include <linux/delay.h>   // mdelay(), udelay()

// The function that runs when you type "gpio_blink"
static int do_gpio_blink_own(cmd_tbl_t *cmdtp, int flag, int argc, char * const argv[])
{
    int gpio, i;
    unsigned long count = 10;   // default: blink 10 times
    unsigned long delay = 500;  // default: 500 ms delay

    // Parse arguments
    if (argc < 2)
        return CMD_RET_USAGE;   // Not enough args, print usage help

    gpio = simple_strtoul(argv[1], NULL, 10);  // First arg = pin number

    if (argc > 2)
        count = simple_strtoul(argv[2], NULL, 10); // Second arg = count
    if (argc > 3)
        delay = simple_strtoul(argv[3], NULL, 10); // Third arg = delay (ms)

    printf("%s;%s;%d; value:%d\n",__FILE__,__func__,__LINE__,gpio);
    // Reserve the GPIO for use
    gpio_request(gpio, "gpio_blink");

    // Set direction as output, initial state LOW
    gpio_direction_output(gpio, 0);

    // Blink loop
    for (i = 0; i < count; i++) {
        if (ctrlc())   // Allow user to break with Ctrl+C
            break;

        gpio_set_value(gpio, 1);   // Turn ON
        mdelay(delay);

        gpio_set_value(gpio, 0);   // Turn OFF
        mdelay(delay);
    }

    // Release the GPIO when done
    gpio_free(gpio);

    return 0;
}



// Register the command with U-Boot
U_BOOT_CMD(
    gpio_blink_own,   // Command name at prompt
    4,            // Max number of arguments
    0,            // Repeatable? (0 = no)
    do_gpio_blink_own,// Function to execute
    "Blink a GPIO pin", // Short help
    "<pin> [count] [delay_ms]\n"
    "    - blink GPIO <pin> <count> times (default=10) with <delay_ms> delay (default=500)"
);


