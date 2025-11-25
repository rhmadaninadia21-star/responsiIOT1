#include <WiFi.h>
#include "DHT.h"

// ------------------------
// KONFIGURASI WIFI
// ------------------------
const char* ssid = "WIFI GRATIS";
const char* password = "12345678";

// ------------------------
// KONFIGURASI SENSOR
// ------------------------
#define DHTPIN 32        // pin DHT22
#define DHTTYPE DHT22

#define RAIN_ANALOG 34   // AO sensor hujan
#define RAIN_DIGITAL 35  // DO sensor hujan

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  // Mulai sensor
  dht.begin();
  delay(1000);

  // ------------------------
  // KONEKSI WIFI
  // ------------------------
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  int retry = 0;

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    retry++;
    if (retry > 20) {   // timeout 10 detik
      Serial.println("\nGagal terhubung! Melanjutkan tanpa WiFi.");
      break;
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Terhubung!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  }
}

void loop() {
  // ------------------------
  // BACA SENSOR DHT22
  // ------------------------
  float suhu = dht.readTemperature();
  float kelembaban = dht.readHumidity();

  // Cek apakah pembacaan valid
  if (isnan(suhu) || isnan(kelembaban)) {
    Serial.println("Gagal membaca DHT22!");
  } else {
    Serial.print("Suhu: ");
    Serial.print(suhu);
    Serial.print(" °C   |   Kelembapan: ");
    Serial.print(kelembaban);
    Serial.println(" %");
  }

  // ------------------------
  // BACA SENSOR HUJAN
  // ------------------------
  int rainAnalog = analogRead(RAIN_ANALOG);   // 0 – 4095
  int rainDigital = digitalRead(RAIN_DIGITAL); // 0 = hujan, 1 = kering

  Serial.print("Sensor Hujan (Analog): ");
  Serial.print(rainAnalog);

  Serial.print("   |   Sensor Hujan (Digital): ");
  Serial.print(rainDigital == 0 ? "HUJAN" : "Kering");

  // Konversi sederhana: semakin basah, nilai analog lebih kecil
  if (rainAnalog < 1500) {
    Serial.println("   → Kondisi: Hujan Lebat");
  } else if (rainAnalog < 3000) {
    Serial.println("   → Kondisi: Gerimis");
  } else {
    Serial.println("   → Kondisi: Kering");
  }

  Serial.println("--------------------------------------");

  delay(2000); // interval pembacaan
}