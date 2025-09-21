#include "wifi_module.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"

static const char *TAG = "wifi_module";

void wifi_setup_sta(const char *ssid, const char *password) {
    
    // Initialization nvs...needed by wifi
    esp_err_t ret = nvs_flash_init();
      if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        
        //erase and re initialization if nvs corrupted or there version changed
        nvs_flash_erase();
        nvs_flash_init();
    }

    // NETWORK STAKE + DEFAULT WIFI STA INTERFACE
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();

	//INITIALIZATION WIFI DRIVER WITH DEFAULT SETTING
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
	
	//PREPARE WIFI CONFIGURATION 
    wifi_config_t wifi_config = {
        .sta = {
            .ssid = "",
            .password = "",
        },
    };
     strcpy((char *)wifi_config.sta.ssid, ssid);
     strcpy((char *)wifi_config.sta.password, password);

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
    esp_wifi_start();
	
	//START WIFI AND TRY TO CONNECT
    ESP_LOGI(TAG, "Connecting to Wi-Fi SSID:%s", ssid);
}