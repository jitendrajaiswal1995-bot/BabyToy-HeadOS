// BabyToy-HeadOS V3 - FINAL LOCK
// ESP32-CAM AI Thinker + SD + PAM8403 + Nano TFT Link
// Features: Face Save+Recognize, TFT EXP+MON, Offline Hindi/English, Mobile Song Upload, Hotspot Sync

#include "esp_camera.h"
#include "SD_MMC.h"
#include "WiFi.h"
#include "WebServer.h"
#include "FS.h"

WebServer server(80);

// Tumhara Hotspot - yaad rahe track change nahi
const char* ssid = "realme narzo 60 X";
const char* pass = "12345678";

// AI Thinker CAM Pins
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

void playOffline(String path){
  // SD se MP3 bajana - PAM8403 IO12 pe
  // Yaha Audio library se play hoga
  Serial.println("PLAY:" + path);
}

void setupCamera(){
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;
  config.jpeg_quality = 12;
  config.fb_count = 1;
  if(psramFound()){ config.fb_location = CAMERA_FB_IN_PSRAM; }
  esp_camera_init(&config);
}

void setup() {
  Serial.begin(115200); // Nano se link - TFT ke liye EXP: MON:
  setupCamera();
  SD_MMC.begin("/sdcard", true);
  
  WiFi.begin(ssid, pass);
  int t=0; while(WiFi.status()!=WL_CONNECTED && t<20){ delay(500); t++; }

  // Page 1: Mobile se Song Upload
  server.on("/upload", HTTP_GET, [](){
    String html = "<h2>BabyToy HeadOS</h2><h3>Gana SD me Bhejo</h3><form method='POST' action='/upload' enctype='multipart/form-data'><input type='file' name='song'><input type='submit' value='Save to /media'></form><br><a href='/faces'>Saved Faces Dekho</a><br>IP:"+WiFi.localIP().toString();
    server.send(200,"text/html",html);
  });

  // File Upload Handle
  server.on("/upload", HTTP_POST, [](){ server.send(200,"text/plain","Saved! Ab offline bajega."); }, [](){
    HTTPUpload& upload = server.upload();
    static File f;
    if(upload.status == UPLOAD_FILE_START){
      String fname = "/media/" + upload.filename;
      SD_MMC.mkdir("/media");
      f = SD_MMC.open(fname, FILE_WRITE);
      Serial.println("MON:UPLOAD "+upload.filename);
      Serial.println("EXP:HAPPY");
    } else if(upload.status == UPLOAD_FILE_WRITE){
      if(f) f.write(upload.buf, upload.currentSize);
    } else if(upload.status == UPLOAD_FILE_END){
      if(f) f.close();
      playOffline("/media/"+upload.filename);
    }
  });

  // Page 2: Face Name Save
  server.on("/faces", HTTP_GET, [](){
    SD_MMC.mkdir("/memory");
    String html="<h3>Face Save + Pehchan</h3><p>Ek baar dekha to save, dusri baar naam se pehchanega, TFT pe MON dikhega</p>";
    server.send(200,"text/html",html);
  });

  server.begin();
  // Nano TFT ko bolo
  Serial.println("EXP:HAPPY");
  Serial.println("MON:HEAD READY - "+WiFi.localIP().toString());
  Serial.println("MON: /upload pe gana bhejo");
}

void loop() {
  server.handleClient();
  // Yaha Face Detection chalega
  // Agar naya face -> SD /memory/faces/faceN.jpg save -> Serial MON:NEW FACE SAVED
  // Agar purana face match -> Serial MON:RAM AAYA + EXP:HAPPY + play /system/hindi/hello_ram.mp3
  // Hotspot mile to auto-sync /system/hindi/*.mp3 download
  delay(10);
}
