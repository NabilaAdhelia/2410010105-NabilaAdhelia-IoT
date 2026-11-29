#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"
#include <ESP32Servo.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
const char* MQTT_SERVER = "broker.emqx.io";
const int   MQTT_PORT   = 1883;

#define NIM "2410010105"
const char* TOPIC_SUHU   = "iot/" NIM "/sensor/suhu";
const char* TOPIC_LED    = "iot/" NIM "/aktuator/led";
const char* TOPIC_STATUS = "iot/" NIM "/status/led";
const char* TOPIC_PWM    = "iot/" NIM "/aktuator/pwm";
const char* TOPIC_ALARM  = "iot/" NIM "/alarm/suhu";
const char* TOPIC_MODE   = "iot/" NIM "/mode";
const char* TOPIC_BUZZER = "iot/" NIM "/aktuator/buzzer";
const char* TOPIC_SERVO  = "iot/" NIM "/aktuator/servo";
const char* TOPIC_ST_BZ  = "iot/" NIM "/status/buzzer";
const char* TOPIC_ST_SV  = "iot/" NIM "/status/servo";

#define DHT_PIN    15
#define DHT_TYPE   DHT22
#define LED_PIN    2
#define BUZZER_PIN 4
#define SERVO_PIN  13
#define PWM_FREQ   5000
#define PWM_RES    8
#define BATAS_SUHU 35.0

const unsigned long INTERVAL = 5000;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient client(espClient);
Servo servo;
unsigned long lastPublish = 0;
int duty = 0;
bool modeAuto = false;
bool buzzerOn = false;
int servoAngle = 0;

void setLed(int nilai) {
  duty = constrain(nilai, 0, 255);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(LED_PIN, duty);
#else
  ledcWrite(0, duty);
#endif
}

void kirimStatusLed() {
  client.publish(TOPIC_STATUS, duty > 0 ? "ON" : "OFF", true);
}

void setBuzzer(bool on) {
  buzzerOn = on;
  if (on) tone(BUZZER_PIN, 1000);
  else noTone(BUZZER_PIN);
  client.publish(TOPIC_ST_BZ, on ? "ON" : "OFF", true);
  Serial.print("[BUZZER] ");
  Serial.println(on ? "ON" : "OFF");
}

void setServo(int sudut) {
  servoAngle = constrain(sudut, 0, 180);
  servo.write(servoAngle);
  char b[8];
  itoa(servoAngle, b, 10);
  client.publish(TOPIC_ST_SV, b, true);
  Serial.print("[SERVO] Sudut: ");
  Serial.println(servoAngle);
}

void setMode(bool autoMode) {
  modeAuto = autoMode;
  client.publish(TOPIC_MODE, autoMode ? "AUTO" : "MANUAL", true);
  Serial.print("[MODE] ");
  Serial.println(autoMode ? "AUTO" : "MANUAL");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];
  message.trim();
  String t = String(topic);
  Serial.print("[MQTT] Pesan masuk [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  if (t == TOPIC_LED) {
    if (message == "ON") { setLed(255); kirimStatusLed(); }
    else if (message == "OFF") { setLed(0); kirimStatusLed(); }
  } else if (t == TOPIC_PWM) {
    int n = message.toInt();
    if (n >= 0 && n <= 255) { setLed(n); kirimStatusLed(); }
  } else if (t == TOPIC_MODE) {
    bool a = (message == "AUTO");
    if (message == "AUTO" || message == "MANUAL") {
      if (a != modeAuto) setMode(a);
    }
  } else if (t == TOPIC_BUZZER) {
    if (!modeAuto) {
      if (message == "ON") setBuzzer(true);
      else if (message == "OFF") setBuzzer(false);
    } else {
      Serial.println("[BUZZER] Diabaikan, mode AUTO");
    }
  } else if (t == TOPIC_SERVO) {
    if (!modeAuto) {
      int n = message.toInt();
      if (n >= 0 && n <= 180) setServo(n);
    } else {
      Serial.println("[SERVO] Diabaikan, mode AUTO");
    }
  }
}

void connectWiFi() {
  Serial.print("Menghubungkan WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" terhubung");
}

void connectMQTT() {
  while (!client.connected()) {
    Serial.print("Menghubungkan MQTT...");
    String clientId = "esp32-" NIM "-" + String(esp_random(), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println(" terhubung");
      client.subscribe(TOPIC_LED);
      client.subscribe(TOPIC_PWM);
      client.subscribe(TOPIC_MODE);
      client.subscribe(TOPIC_BUZZER);
      client.subscribe(TOPIC_SERVO);
      kirimStatusLed();
      client.publish(TOPIC_ST_BZ, buzzerOn ? "ON" : "OFF", true);
    } else {
      Serial.print(" gagal, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}
void setup() {
  Serial.begin(115200);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
#else
  ledcSetup(0, PWM_FREQ, PWM_RES);
  ledcAttachPin(LED_PIN, 0);
#endif
  setLed(0);
  pinMode(BUZZER_PIN, OUTPUT);
  servo.attach(SERVO_PIN);
  servo.write(0);
  dht.begin();
  connectWiFi();
  client.setServer(MQTT_SERVER, MQTT_PORT);
  client.setCallback(callback);
  client.setKeepAlive(30);
  client.setSocketTimeout(5);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!client.connected()) connectMQTT();
  client.loop();

  unsigned long now = millis();
  if (now - lastPublish >= INTERVAL) {
    lastPublish = now;
    float suhu = dht.readTemperature();
    if (isnan(suhu)) {
      Serial.println("[SENSOR] Gagal membaca DHT22");
      return;
    }
    char buf[10];
    dtostrf(suhu, 4, 2, buf);
    client.publish(TOPIC_SUHU, buf);
    Serial.print("[SENSOR] Publish suhu: ");
    Serial.print(buf);
    Serial.println(" C");

    bool panas = suhu > BATAS_SUHU;
    client.publish(TOPIC_ALARM, panas ? "ALARM" : "NORMAL", true);
    if (panas) Serial.println("[ALARM] Suhu > 35 C, alarm dikirim");

    if (modeAuto) {
      if (panas) {
        if (!buzzerOn) setBuzzer(true);
        if (servoAngle != 90) setServo(90);
      } else {
        if (buzzerOn) setBuzzer(false);
        if (servoAngle != 0) setServo(0);
      }
    }
  }
}