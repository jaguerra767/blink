#include "pico/stdlib.h"
#include "pico/stdio_usb.h"
#include "FreeRTOS.h"
#include "task.h"
#include <pico/stdio.h>
#include <pico/stdio_usb.h>
#include <stdio.h>
#include "common.h"

void vBlinkTask() {

   for (;;) {
      gpio_put(PICO_DEFAULT_LED_PIN, 1);
      vTaskDelay(250);
      gpio_put(PICO_DEFAULT_LED_PIN, 0);
      vTaskDelay(250);

   }

}

void vScaleTask() {
    while(!stdio_usb_connected()) {
       vTaskDelay(100);
    }
    hx711_config_t hxcfg;
    hx711_get_default_config(&hxcfg);

     hxcfg.clock_pin = 14;
     hxcfg.data_pin = 15;

     hx711_t hx;

     // 1. Initialise
     hx711_init(&hx, &hxcfg);

     //2. Power up the hx711 and set gain on chip
     hx711_power_up(&hx, hx711_gain_128);
     for(;;){
         // or use a timeout
             int32_t val;

             // or see if there's a value, but don't block if there isn't one ready
             if(hx711_get_value_noblock(&hx, &val)) {
                 // cppcheck-suppress invalidPrintfArgType_sint
                 printf("no block value: %li\n", val);
             }

         vTaskDelay(250);
     }
}



int main() {

   gpio_init(PICO_DEFAULT_LED_PIN);

   gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

   stdio_init_all();



   xTaskCreate(vBlinkTask, "Blink Task", 1024, NULL, 1, NULL);
   xTaskCreate(vScaleTask, "Scale Task", 2048, NULL, 2, NULL);

   vTaskStartScheduler();
   return 0;
}
