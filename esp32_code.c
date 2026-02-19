#include <HTTPClient.h>
#include "esp_camera.h"

// Wi-Fi credentials
const char* ssid = "HARSHITHA";
const char* password = "12345678";

// Firebase Storage details
const char* FIREBASE_STORAGE_BUCKET_ID = "car-test-7e65b.appspot.com";
const char* FIREBASE_AUTH = "your_firebase_database_secret";

// Digital input pin for trigger
const int triggerPin = 14;

void setupCamera() {
  camera_config_t config;

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;
  config.pin_xclk = 0;
  config.pin_pclk = 22;
  config.pin_vsync = 25;
  config.pin_href = 23;
  config.pin_sscb_sda = 26;
  config.pin_sscb_scl = 27;
  config.pin_pwdn = 32;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // Optimized resolution and quality for latency
  config.frame_size = FRAMESIZE_SVGA;  
  config.jpeg_quality = 12;            
  config.fb_count = 1;

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }
}

void uploadImage() {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    return;
  }

  String filePath = "images/latest_photo.jpg";
  String url = "https://firebasestorage.googleapis.com/v0/b/" +
               String(FIREBASE_STORAGE_BUCKET_ID) +
               "/o?name=" + filePath;

  HTTPClient http;
  http.begin(url);
  http.addHeader("Content-Type", "image/jpeg");
  http.addHeader("Authorization", "Firebase " + String(FIREBASE_AUTH));
  http.addHeader("Connection", "keep-alive");

  int httpResponseCode = http.POST(fb->buf, fb->len);

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("Image uploaded successfully");
    Serial.println("Response: " + response);
  } else {
    Serial.println("Error uploading image");
    Serial.println("Response code: " + String(httpResponseCode));
  }

  http.end();
  esp_camera_fb_return(fb);
}

void loop() {
  if (digitalRead(triggerPin) == HIGH) {
    uploadImage();
    delay(5000);
  }
}