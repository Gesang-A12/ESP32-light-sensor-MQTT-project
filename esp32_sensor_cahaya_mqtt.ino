// ESP32 + Sensor Cahaya (LDR) + MQTT - Simulasi Wokwi
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "praktikum/iot-cahaya";

WiFiClient espClient;
PubSubClient client(espClient);

void reconnect() {
  while (!client.connected()) {
    // Client ID dibuat unik supaya tidak tabrakan di broker publik
    String clientId = "ESP32Cahaya-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("MQTT terhubung");
    } else {
      Serial.print("MQTT gagal, kode=");
      Serial.print(client.state());
      Serial.println(", coba lagi 2 detik");
      delay(2000);
    }
  }
}

void hubungkanWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi terhubung");
}

const int pinLDR = 34; // AO sensor cahaya ke GPIO 34

void setup() {
  Serial.begin(115200);
  hubungkanWiFi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  int nilaiADC = analogRead(pinLDR);
  // Di modul LDR Wokwi, AO justru TINGGI saat gelap dan RENDAH saat terang,
  // jadi persen cahayanya dibalik dari nilai ADC.
  float persen = 100.0 - (nilaiADC * 100.0 / 4095.0);
  const char* status = (persen < 30) ? "Gelap" : (persen < 70) ? "Redup" : "Terang";

  char payload[128];
  snprintf(payload, sizeof(payload),
    "{\"intensitas_cahaya\":%.1f,\"nilai_adc\":%d,\"status\":\"%s\"}",
    persen, nilaiADC, status);

  client.publish(mqtt_topic, payload);
  Serial.println(payload);
  delay(2000);
}
