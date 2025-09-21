#include <stdio.h>
#include "nvs_flash.h"
#include "wifi_module.h"
#include "spiffs_module.h"
#include "https_module.h"

#define WIFI_SSID "DHRUV"
#define WIFI_PASS "#dhruv##"
#define FILE_URL  "https://example.com/test.bin"
#define FILE_PATH "/spiffs/test.bin"

void app_main(void) {
	nvs_flash_init();
    wifi_setup_sta(WIFI_SSID, WIFI_PASS);
    spiffs_init();
    https_download_file(FILE_URL, FILE_PATH);
}