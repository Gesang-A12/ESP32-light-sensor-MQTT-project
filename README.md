# Sistem Pemantauan Intensitas Cahaya Berbasis ESP32 dan MQTT

Project IoT untuk memantau intensitas cahaya menggunakan ESP32 dan sensor cahaya (LDR), disimulasikan dengan Wokwi. Data dikirim melalui protokol MQTT ke Node-RED.

## Cara Kerja

1. ESP32 membaca nilai analog sensor cahaya (LDR) melalui GPIO 34.
2. Nilai ADC (0-4095) diubah menjadi persen cahaya dengan rumus `persen = 100 - (nilai ADC x 100 / 4095)`.
3. Status ditentukan dari persen cahaya: di bawah 30% **Gelap**, 30-70% **Redup**, di atas 70% **Terang**.
4. Data dikirim setiap 2 detik dalam format JSON ke topik MQTT `praktikum/iot-cahaya` melalui broker publik `broker.hivemq.com`.
5. Node-RED menerima dan menampilkan data pada panel debug.

Contoh data yang dikirim:

```json
{"intensitas_cahaya":78.6,"nilai_adc":876,"status":"Terang"}
```

## Koneksi Pin

| Pin Sensor | Pin ESP32 | Keterangan |
|---|---|---|
| VCC | 3V3 | Suplai daya sensor |
| GND | GND | Ground |
| AO | GPIO 34 | Output analog sensor ke ADC ESP32 |

## Cara Menjalankan Simulasi

1. Buka [wokwi.com](https://wokwi.com), buat project ESP32 baru.
2. Salin isi `diagram-wokwi-sensor-cahaya.json` ke tab `diagram.json`.
3. Salin isi `esp32_sensor_cahaya_mqtt.ino` ke tab `sketch.ino`.
4. Tambahkan library **PubSubClient** melalui Library Manager.
5. Klik tombol play, lalu geser slider cahaya pada komponen sensor.
6. Impor `node-red-flow-iot.json` ke Node-RED, klik Deploy, dan lihat data masuk pada panel debug.

## Hasil Pengujian

| Posisi Slider | Nilai ADC | Intensitas (%) | Status |
|---|---|---|---|
| Gelap | 3156 | 22,9 | Gelap |
| Redup | 1582 | 61,4 | Redup |
| Terang | 876 | 78,6 | Terang |

## Teknologi

ESP32, sensor cahaya LDR, Wokwi, MQTT (PubSubClient), Node-RED.
