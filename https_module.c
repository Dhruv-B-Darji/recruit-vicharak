#include "https_modul.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_system.h"
#include <stdio.h>

static const char *TAG = "https_module";

#define BUFFER_SIZE 1024  
// chunk size for download


// Dummy event handle)
esp_err_t _http_event_handler(esp_http_client_event_t *evt) {
    return ESP_OK;
}

void https_download_file(const char *url, const char *filepath) {
    
    // Open file and to write the downloaded data
    FILE *f = fopen(filepath, "wb");
    if (f == NULL) {
        ESP_LOGE(TAG, "Failed to open file for writing");
        return;
    }

    // HTTP:client configuration
    esp_http_client_config_t config = {
        .url = url,
        .event_handler = _http_event_handler,
        .transport_type = HTTP_TRANSPORT_OVER_SSL,
        .skip_cert_common_name_check = true, // only for testing perpose
    };

    esp_http_client_handle_t client = esp_http_client_init(&config);

    // Starting the  HTTPS connection
    esp_err_t err = esp_http_client_open(client, 0);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open HTTPS connection");
        fclose(f);
        return;
    }

    int total_read = 0;
    char buffer[BUFFER_SIZE];
    int data_read;

    // Read data in the chunks and write into file
    while ((data_read = esp_http_client_read(client, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, 1, data_read, f);
        total_read += data_read;
    }

    ESP_LOGI(TAG, "Download complete, size = %d bytes", total_read);

    // Clean
    fclose(f);
    esp_http_client_cleanup(client);
}