#include "spiffs_module.h"
#include "esp_spiffs.h"
#include "esp_log.h"
#include <stdbool.h>

static const char *TAG = "spiffs_module";

void spiffs_init(void){
	
	// spiffs configuration
	esp_vfs_spiffs_conf_t conf={
		.base_path = "/spiffs",			//mount path
		.partition_label=NULL, 			 //default
		.max_files=5,				 //max open file
		.format_if_mount_failed=true   		//auto format if fails
	};
	
	//mount spiffs
	esp_err_t ret=esp_vfs_spiffs_register(&conf);
	
	if (ret != ESP_OK){
		ESP_LOGE(TAG,"TO MOUNT SPIFFS IS FAILED");		
	}
	else{
		ESP_LOGE(TAG,"SPIFFS IS MOUNT SUCCESSFULLY");
	}
}



