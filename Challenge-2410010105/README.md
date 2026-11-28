# Challenge: Sistem Kontrol Jarak Jauh dengan Node-RED + EMQX + Wokwi

**Nama:** Nabila Adhelia
**NIM:** 2410010105
**Mata Kuliah:** Pemrograman Internet of Things (SIF1502)

## 1. Arsitektur Sistem

ESP32 (Wokwi: DHT22 + LED GPIO 2) <-> Broker MQTT broker.emqx.io:1883 <-> Node-RED Dashboard (gauge, switch, slider)

- **Uplink (monitoring):** ESP32 membaca DHT22 dan mempublikasikan suhu tiap 5 detik. Node-RED menampilkannya di gauge.
- **Downlink (kontrol):** switch dan slider di dashboard mempublikasikan perintah. ESP32 menerimanya di callback dan mengatur LED (GPIO 2).
- **Feedback:** ESP32 mempublikasikan status LED dan alarm, lalu Node-RED menampilkannya.

## 2. Daftar Topik MQTT

| Fungsi | Topik | Arah |
|---|---|---|
| Suhu | `iot/2410010105/sensor/suhu` | ESP32 ke Node-RED |
| Kontrol LED | `iot/2410010105/aktuator/led` | Node-RED ke ESP32 |
| Status LED | `iot/2410010105/status/led` | ESP32 ke Node-RED |
| PWM | `iot/2410010105/aktuator/pwm` | Node-RED ke ESP32 |
| Alarm | `iot/2410010105/alarm/suhu` | ESP32 ke Node-RED |

## 3. Level yang Dikerjakan

- **Level 1:** suhu DHT22 tiap 5 detik, gauge 0-50 C, switch LED ON/OFF, status LED tampil di dashboard.
- **Level 2:** slider PWM 0-255, alarm suhu di atas 35 C (teks di dashboard dan pesan ke topik alarm).
- **Level 3:** tidak dikerjakan.

## 4. Link Project Wokwi

- Level 1: https://wokwi.com/projects/481939625492599809
- Level 2: https://wokwi.com/projects/481939879083417601

## 5. Screenshot

![Dashboard](dashboard-L2.png)

![Serial Monitor](serial-L2.png)

## 6. Kendala dan Solusi

| Kendala | Solusi |
|---|---|
| Koneksi MQTT Wokwi putus-sambung, perintah ON terlewat | ID client unik dengan esp_random(), setKeepAlive(30), setSocketTimeout(5) |
| Status LED tidak muncul di dashboard | Status dikirim retained dan hasil publish dicek |
| Kode panjang terpotong saat ditempel di Wokwi | Kode ditempel dalam dua bagian |
| Kode Level 2 hilang setelah refresh | Kode di-Save sebelum menjalankan simulasi |
| Wokwi macet di Menghubungkan WiFi | Stop, refresh, Run ulang |
| Switch dashboard tidak bisa dimatikan | Opsi pass through to output dicentang |
| Teks alarm tidak merah (Dashboard 2.0 tidak membaca HTML) | Peringatan tetap tampil lewat teks alarm, gauge merah, dan status alarm dari ESP32 |

## 7. Isi Folder

- `sketch.ino`, `diagram.json`: kode dan rangkaian Wokwi (Level 2)
- `flow-challenge-2410010105.json`: flow Node-RED
- `dashboard-L2.png`, `serial-L2.png`: screenshot
- - Video demo: (https://drive.google.com/file/d/1f1uhhxjvC4fhRCQMSiFV_zfTZhzaDejT/view?usp=sharing)
