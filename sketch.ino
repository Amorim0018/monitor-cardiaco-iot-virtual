#include <WiFi.h>
#include <PubSubClient.h>

// DEMONSTRACAO VIRTUAL: nenhum dado e uma leitura cardiaca real.
// Troque a parte final por um identificador aleatorio exclusivo.
const char* BASE = "a3/monitor-virtual/8f43c2d9";
const char* BROKER = "broker.emqx.io";
const int POT = 34, LED = 13, BUZZER = 14;
WiFiClient wifi;
PubSubClient mqtt(wifi);
String telemetry, command, statusTopic;
int mode = -1; // -1: automatico; 0: desligado; 1: ligado (teste remoto)
int bpm = 75;
bool active = false;
unsigned long lastPublish = 0, lastConnect = 0;

void updateOutputs() {
  bool alert = (bpm < 50 || bpm > 100);
  bool desired = mode == -1 ? alert : mode == 1;
  if (desired == active) return;
  active = desired;
  digitalWrite(LED, active ? HIGH : LOW);
  if (active) tone(BUZZER, 1000); else noTone(BUZZER);
  Serial.printf("[ATUADORES] LED=%d BUZZER=%d t=%lu ms\n", active, active, millis());
}
void publishState(const char* topic) {
  char msg[180];
  snprintf(msg, sizeof(msg), "{\"bpm_simulado\":%d,\"alerta\":%d,\"led\":%d,\"buzzer\":%d,\"modo\":\"%s\",\"simulado\":true,\"t_sim_ms\":%lu}",
    bpm, (bpm < 50 || bpm > 100), active, active, mode == -1 ? "AUTO" : (mode == 1 ? "ON" : "OFF"), millis());
  bool ok = mqtt.publish(topic, msg, false);
  Serial.printf("[MQTT %s] %s %s\n", ok ? "ENVIO" : "FALHA", topic, msg);
}
void callback(char* topic, byte* payload, unsigned int length) {
  if (String(topic) != command) return;
  String cmd;
  for (unsigned int i = 0; i < length; i++) cmd += (char)payload[i];
  cmd.trim(); cmd.toUpperCase();
  if (cmd == "ON") mode = 1;
  else if (cmd == "OFF") mode = 0;
  else if (cmd == "AUTO") mode = -1;
  else return;
  Serial.printf("[MQTT RECEBIDO] %s t=%lu ms\n", cmd.c_str(), millis());
  updateOutputs();
  publishState(statusTopic.c_str());
}
void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT); pinMode(BUZZER, OUTPUT);
  digitalWrite(LED, LOW); digitalWrite(BUZZER, LOW);
  analogReadResolution(12);
  telemetry = String(BASE) + "/telemetria";
  command = String(BASE) + "/comando";
  statusTopic = String(BASE) + "/estado";
  WiFi.begin("Wokwi-GUEST", "", 6);
  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(callback);
  mqtt.setBufferSize(512);
  mqtt.setSocketTimeout(3);
  Serial.println("[SIMULACAO] BPM ficticio gerado pelo potenciometro.");
  lastConnect = millis() - 5000UL;
}
void loop() {
  bpm = map(analogRead(POT), 0, 4095, 40, 140);
  updateOutputs();
  if (WiFi.status() == WL_CONNECTED) {
    if (!mqtt.connected() && millis() - lastConnect >= 5000UL) {
      lastConnect = millis();
      String id = "a3-virtual-" + String((uint32_t)esp_random(), HEX);
      if (mqtt.connect(id.c_str())) {
        Serial.println("[MQTT] Conectado ao broker EMQX");
        mqtt.subscribe(command.c_str());
        Serial.println(command);
      } else Serial.printf("[MQTT] Falha: %d\n", mqtt.state());
    }
    if (mqtt.connected()) {
      mqtt.loop();
      if (millis() - lastPublish >= 2000UL) {
        lastPublish = millis();
        publishState(telemetry.c_str());
      }
    }
  }
  delay(20);
}
