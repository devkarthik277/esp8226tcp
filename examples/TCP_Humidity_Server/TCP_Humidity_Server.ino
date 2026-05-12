#include <ESP8266WiFi.h>
#include <DHT.h>

// WiFi name and password
const char* ssid = "iPhone";
const char* password = "VIRUS123";

// Create server at port 4210
WiFiServer server(4210);

// DHT11 settings
#define DHTPIN D2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

WiFiClient client;

void setup() {

  Serial.begin(115200);

  // Start DHT11
  dht.begin();

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.println(WiFi.localIP());

  // Start TCP server
  server.begin();

  Serial.println("Server Started");
}

void loop() {

  // Check client connection
  client = server.available();

  if (client) {

    Serial.println("Client Connected");

    // Welcome message
    client.println("Connected to ESP8266");
    client.println("Type GET_HUMIDITY");

    while (client.connected()) {

      // Read client message
      if (client.available()) {

        String msg = client.readStringUntil('\n');
        msg.trim();

        Serial.println(msg);

        // If command is GET_HUMIDITY
        if (msg == "GET_HUMIDITY") {

          float h = dht.readHumidity();

          // Check sensor
          if (isnan(h)) {

            client.println("Sensor Error");

          } else {

            client.print("Humidity: ");
            client.print(h);
            client.println("%");
          }
        }

        // Exit command
        else if (msg == "EXIT") {

          client.println("Goodbye");
          client.stop();
        }

        // Wrong command
        else {

          client.println("Wrong Command");
        }
      }
    }

    Serial.println("Client Disconnected");
  }
}