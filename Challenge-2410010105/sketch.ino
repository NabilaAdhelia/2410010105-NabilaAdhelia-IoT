#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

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

#define DHT_PIN  15
#define DHT_TYPE DHT22
#define LED_PIN  2
#define PWM_FREQ 5000
#define PWM_RES  8
#define BATAS_SUHU 35.0

const unsigned long INTERVAL = 5000;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastPublish = 0;
int duty = 0;

void setLed(int nilai) {
  duty = constrain(nilai, 0, 255);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(LED_PIN, duty);
#else
  ledcWrite(0, duty);
#endif
}

void kirimStatus() {
  bool ok = client.publish(TOPIC_STATUS, duty > 0 ? "ON" : "OFF", true);
  Serial.print("[LED] duty=");
  Serial.print(duty);
  Serial.print(", publish status: ");
  Serial.println(ok ? "BERHASIL" : "GAGAL");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];
  message.trim();
  Serial.print("[MQTT] Pesan masuk [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  if (String(topic) == TOPIC_LED) {
    if (message == "ON") { setLed(255); kirimStatus(); }
    else if (message == "OFF") { setLed(0); kirimStatus(); }
    else Serial.println("[LED] Perintah tidak dikenal");
  } else if (String(topic) == TOPIC_PWM) {
    int nilai = message.toInt();
    if (nilai >= 0 && nilai <= 255) {
      setLed(nilai);
      Serial.print("[PWM] Kecerahan LED: ");
      Serial.println(nilai);
      kirimStatus();
    } else {
      Serial.println("[PWM] Nilai di luar 0-255");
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
      client.publish(TOPIC_STATUS, duty > 0 ? "ON" : "OFF", true);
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

    if (suhu > BATAS_SUHU) {
      client.publish(TOPIC_ALARM, "ALARM", true);
      Serial.println("[ALARM] Suhu > 35 C, alarm dikirim");
    } else {
      client.publish(TOPIC_ALARM, "NORMAL", true);
    }
  }
}