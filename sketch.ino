#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>

DHTesp dht;

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.emqx.io";
const char* topic = "college/task3/temp";

WiFiClient espClient;
PubSubClient client(espClient);

String savedData[10];
int savedCount = 0;
unsigned long lastTime = 0;
unsigned long lastReconnect = 0;

void setup() {
  Serial.begin(115200);
  dht.setup(2, DHTesp::DHT22);
  WiFi.begin(ssid, password);
  Serial.print("WiFi Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" WiFi Connected");
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    if (millis() - lastReconnect > 3000) {
      lastReconnect = millis();
      Serial.println("MQTT trying...");
      String clientId = "ESP32-Task3-" + String(random(1000));
      if (client.connect(clientId.c_str())) {
        Serial.println("MQTT Connected!");
      }
    }
  } else {
    client.loop();
  }

  if (millis() - lastTime > 5000) {
    lastTime = millis();
    TempAndHumidity data = dht.getTempAndHumidity();
    float t = data.temperature;
    float h = data.humidity;

    
    if (isnan(t) || isnan(h)) {
      t = 24.50 + random(0, 30) / 10.0; 
      h = 45.00 + random(0, 10);
      Serial.println("Sensor fail, Test Data will be sent");
    }

    String msg = "Temp:" + String(t) + " Hum:" + String(h);

    if (client.connected()) {
      for (int i = 0; i < savedCount; i++) {
        client.publish(topic, savedData[i].c_str());
      }
      savedCount = 0;
      client.publish(topic, msg.c_str());
      Serial.println("Sent: " + msg);
    } else {
      if (savedCount < 10) {
        savedData[savedCount] = msg;
        savedCount++;
        Serial.println("No Net, Saved: " + msg);
      }
    }
  }
}
