#include <zephyr/kernel.h>
#include <zephyr/logging./log.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/spi.h>

#define SPI2_NODE DT_NODELABEL(spi2_default)
static const struct device *spi2_dev = DEVICE_DT_GET(SPI2_NODE);

#define GPIO1 DT_NODELABEL(gpio1)
#define GPIO_1_CS 8


const struct device *gpio1_dev = DEVICE_DT_GET(GPIO1);

#define LED0_NODE DT_ALIAS(led0) //Node identifier for led0

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);




static const struct gpio_dt_spec drdy_gpio = { .port = (DEVICE_DT_GET(DT_NODELABEL(gpio1))), .pin = 11, .dt_flags = GPIO_ACTIVE_LOW };


static struct spi_config spi_cfg = {
    .frequency = 4000000,
    .operation = SPI_WORD_SET(8),
    .slave = 0,
};

static void readReg(uint8_t reg, uint8_t values[], uint8_t size){
    int err;
    uint8_t tx_buffer[] = {reg, 0x00, 0x00};
    uint8_t rx_buffer[3] = {0};

    struct spi_buf tx = {.buf = tx_buffer, .len = sizeof(tx_buffer)};
    struct spi_buf rx = {.buf = rx_buffer, .len = sizeof(rx_buffer)};
    struct spi_buf_set tx_set = {.buffers = &tx, .count = 1};
    struct spi_buf_set rx_set = {.buffers = &rx, .count = 1};

    spi_transceive_dt(&spi2_dev, &tx_set, &rx_set);

}


int main(void)
{
    gpio_pin_configure(gpio1_dev, GPIO_1_CS, GPIO_OUTPUT);
    gpio_pin_set(gpio1_dev, GPIO_1_CS, 1);

    

    //gpio_pin_interrupt_configure_dt(gpio1_dev, GPIO_1_DRDY, GPIO_INT_EDGE_FALLING); //drdy pin
    //gpio_init_callback(&drdy_cb, drdy_handler, BIT(drdy_gpio.pin));
    //gpio_add_callback(drdy_gpio.port, &drdy_cb);

   
}
