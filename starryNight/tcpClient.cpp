#include "tcpClient.h"
#include "tcpClient.h"
#include <Arduino.h>
#include <WiFi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* server_ip = "192.168.0.103";
const uint16_t server_port = 8080;
const char* hostname = "ReadingLight";

// Queue for handling multiple tcp messages
QueueHandle_t tcpRxQueue;

static void tcpClientTask(void *pvParameters);

void tcpInit(){

  // Start Wi-Fi connection
  WiFi.setHostname(hostname);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  // Wait for Wi-Fi connection
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("[TCP Task] Waiting for Wi-Fi...");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
    
  Serial.println("\nConnected!");

  // Create a FreeRTOS queue capable of holding 10 incoming messages
  tcpRxQueue = xQueueCreate(10, sizeof(RxMessage));
  if (tcpRxQueue == NULL) {
    Serial.println("Failed to create RX queue!");
    ESP.restart();
  }

  // Spawn Thread: TCP Client Task
  xTaskCreate(
    tcpClientTask,    // Task function
    "TCP_RX_Client",  // Task name
    4096,             // Stack size in bytes
    NULL,             // Task parameters
    1,                // Priority
    NULL              // Task handle
  );
  
}

bool tcpGetMsg(RxMessage& msg){

  if (xQueueReceive(tcpRxQueue, &msg, 0) == pdPASS) {
    Serial.printf("[App Thread] Processing command: %s\n", msg.data);

    return true;
  }

  return false;
}

// THREAD: Dedicated FreeRTOS Task for Receiving TCP Data
void tcpClientTask(void *pvParameters) {
  WiFiClient client;
  RxMessage rxMsg;

  while (true) {
    // 1. Wait for Wi-Fi connection
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("[TCP Task] Waiting for Wi-Fi...");
      vTaskDelay(pdMS_TO_TICKS(1000));
      continue;
    }

    // 2. Connect to the TCP server if not connected
    if (!client.connected()) {  
      Serial.printf("[TCP Task] Connecting to %s:%d...\n", server_ip, server_port);
      if (!client.connect(server_ip, server_port)) {
        Serial.println("[TCP Task] Connection failed. Retrying in 3s...");
        vTaskDelay(pdMS_TO_TICKS(3000));
        continue;
      }
      Serial.println("[TCP Task] Connected to server!");
      client.setTimeout(100); // Prevent readBytesUntil from blocking too long
    }

    // 3. Read incoming data from the TCP server
    while (client.available()) {
      memset(&rxMsg, 0, sizeof(rxMsg));
      
      // Read until newline '\n' or buffer limit (leaves 1 byte for null-terminator)
      size_t len = client.readBytesUntil('\n', rxMsg.data, sizeof(rxMsg.data) - 1);
      
      if (len > 0) {
        // Push the received data into the queue for the Application thread
        if (xQueueSend(tcpRxQueue, &rxMsg, pdMS_TO_TICKS(50)) != pdPASS) {
          Serial.println("[TCP Task] Warning: RX Queue full, packet dropped.");
        }
      }
    }

    // Small delay to yield CPU time to the Application thread
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}
