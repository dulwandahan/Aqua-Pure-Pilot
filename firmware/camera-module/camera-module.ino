// Reconstructed AI Thinker ESP32-CAM firmware; Arduino ESP32 core 3.x.
#include <WiFi.h>
#include "esp_camera.h"
#include "esp_http_server.h"
const char* SSID="4G-CPE-0B24", *PASS="12345678";
static esp_err_t stream(httpd_req_t* req){
 httpd_resp_set_type(req,"multipart/x-mixed-replace; boundary=frame");
 while(WiFi.status()==WL_CONNECTED){camera_fb_t* fb=esp_camera_fb_get();if(!fb)return ESP_FAIL;
 char h[100];int n=snprintf(h,sizeof(h),"\r\n--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",(unsigned)fb->len);
 esp_err_t r=httpd_resp_send_chunk(req,h,n);if(r==ESP_OK)r=httpd_resp_send_chunk(req,(const char*)fb->buf,fb->len);esp_camera_fb_return(fb);if(r!=ESP_OK)return r;vTaskDelay(pdMS_TO_TICKS(30));}return ESP_FAIL;
}
void setup(){Serial.begin(115200);camera_config_t c={};c.ledc_channel=LEDC_CHANNEL_0;c.ledc_timer=LEDC_TIMER_0;
 c.pin_d0=5;c.pin_d1=18;c.pin_d2=19;c.pin_d3=21;c.pin_d4=36;c.pin_d5=39;c.pin_d6=34;c.pin_d7=35;c.pin_xclk=0;c.pin_pclk=22;c.pin_vsync=25;c.pin_href=23;c.pin_sccb_sda=26;c.pin_sccb_scl=27;c.pin_pwdn=32;c.pin_reset=-1;c.xclk_freq_hz=20000000;c.pixel_format=PIXFORMAT_JPEG;c.frame_size=FRAMESIZE_QVGA;c.jpeg_quality=12;c.fb_count=1;c.fb_location=psramFound()?CAMERA_FB_IN_PSRAM:CAMERA_FB_IN_DRAM;c.grab_mode=CAMERA_GRAB_WHEN_EMPTY;
 if(esp_camera_init(&c)!=ESP_OK){Serial.println("Camera init failed");return;}WiFi.mode(WIFI_STA);WiFi.begin(SSID,PASS);while(WiFi.status()!=WL_CONNECTED){delay(500);}Serial.println(WiFi.localIP());httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();httpd_handle_t server=nullptr;httpd_uri_t uri={};uri.uri="/stream";uri.method=HTTP_GET;uri.handler=stream;if(httpd_start(&server,&cfg)==ESP_OK)httpd_register_uri_handler(server,&uri);
}
void loop(){delay(1000);}
