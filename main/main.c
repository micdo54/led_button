/* This is an example from https://www.youtube.com/watch?v=sThzwX8AuPA
   https://embetronicx.com/tutorials/wireless/esp32/idf/esp32-gpio-tutorial-using-esp-idf/#Source_Code_%E2%80%93_ESP32_GPIO_Example_Blinky
   connect a Button to GPIO 46 and the other side to the ground
   wire op the kathode of an LED to the ground and the anode with an resistor of 220ohm to GPIO
   ESP32-P4 dev board from waveshare  {https://www.waveshare.com/wiki/ESP32-P4-Module-DEV-KIT-StartPage}
   sucsefull tested with GPIO 5,4 3.3V output
   unsuccesfolly with GPIO 45
   Button succesfully tested with GPIO 46
*/


#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

static const char *TAG = "ETX_BLINKY";

#define Led     4
#define Button  46

void app_main(void)
{
     /* Reset the pin */
    gpio_reset_pin(Led);
    //gpio_reset_pin(Button);

     /* Set the GPIOs to Output mode */
    // gpio_set_pull_mode(Led, GPIO_PULLUP_ONLY);
    gpio_set_direction(Led, GPIO_MODE_OUTPUT);

    gpio_set_pull_mode(Button, GPIO_PULLUP_ONLY);
    gpio_set_direction(Button, GPIO_MODE_INPUT);

    while(true)
    {
       // start a loop for blinking led
       gpio_set_level(Led,true);
       vTaskDelay(1000 / portTICK_PERIOD_MS);
       ESP_LOGI(TAG, "Turning the LED %s!","ON");

       gpio_set_level(Led,false);
       vTaskDelay(1000 / portTICK_PERIOD_MS);
       ESP_LOGI(TAG, "Turning the LED %s!","OFF");

       int status = gpio_get_level(Button);

        if (status == false)
        {
            // gpio_set_level(Led,false); from 2e example
            ESP_LOGI(TAG, "The button is  %s!", "pressed ");
        }
        else
        {
            // gpio_set_level(Led,true);
             ESP_LOGI(TAG, "The button is  %s!","not pressed ");
        }
        /*vTaskDelay(50 / portTICK_PERIOD_MS); */

    }

}