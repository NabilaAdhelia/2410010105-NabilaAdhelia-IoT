# Challenge: Sistem Kontrol Jarak Jauh dengan Node-RED + EMQX + Wokwi

**Nama:** Nabila Adhelia
**NIM:** 2410010105
**Mata Kuliah:** Pemrograman Internet of Things (SIF1502)

## 1. Arsitektur Sistem

ESP32 (Wokwi: DHT22, LED GPIO 2, Buzzer GPIO 4, Servo GPIO 13) <-> Broker MQTT broker.emqx.io:1883 <-> Node-RED Dashboard (gauge, switch, tombol, slider, teks status)

- **Uplink (monitoring):** ESP32 membaca DHT22 dan mempublikasikan suhu tiap 5 detik. Node-RED menampilkannya di gauge (0-50 C).
- **Downlink (kontrol):** switch, slider, dan tombol di dashboard mempublikasikan perintah. ESP32 menerimanya di callback dan mengatur LED, buzzer, dan servo.
- **Feedback status:** ESP32 mempublikasikan status LED, buzzer, servo, mode, dan alarm. Node-RED menampilkannya di dashboard.

## 2. Daftar Topik MQTT

| Fungsi | Topik | Arah |
|---|---|---|
| Suhu | `iot/2410010105/sensor/suhu` | ESP32 ke Node-RED |
| Kontrol LED | `iot/2410010105/aktuator/led` | Node-RED ke ESP32 |
| Status LED | `iot/2410010105/status/led` | ESP32 ke Node-RED |
| PWM | `iot/2410010105/aktuator/pwm` | Node-RED ke ESP32 |
| Alarm | `iot/2410010105/alarm/suhu` | ESP32 ke Node-RED |
| Mode (AUTO/MANUAL) | `iot/2410010105/mode` | dua arah |
| Buzzer | `iot/2410010105/aktuator/buzzer` | Node-RED ke ESP32 |
| Servo | `iot/2410010105/aktuator/servo` | Node-RED ke ESP32 |
| Status buzzer | `iot/2410010105/status/buzzer` | ESP32 ke Node-RED |
| Status servo | `iot/2410010105/status/servo` | ESP32 ke Node-RED |

## 3. Level yang Dikerjakan

- **Level 1:** suhu DHT22 tiap 5 detik, gauge 0-50 C, switch LED ON/OFF (GPIO 2), status LED tampil di dashboard.
- **Level 2:** slider PWM 0-255 untuk kecerahan LED, alarm suhu di atas 35 C (teks di dashboard dan pesan ke topik alarm).
- **Level 3:** mode AUTO/MANUAL, buzzer (GPIO 4), servo (GPIO 13, 0-180 derajat).
  - AUTO: suhu di atas 35 C membuat buzzer menyala dan servo ke 90 derajat. Suhu 35 C atau kurang membuat buzzer mati dan servo kembali ke 0.
  - MANUAL: buzzer dan servo dikontrol penuh dari dashboard.
  - Dashboard menampilkan mode, status buzzer, dan sudut servo.

## 4. Link Project Wokwi

- Level 1: https://wokwi.com/projects/481939625492599809
- Level 2: https://wokwi.com/projects/481939879083417601
- Level 3: https://wokwi.com/projects/482003533432284161

## 5. Video Demo

- Level 1 dan 2: https://drive.google.com/file/d/1f1uhhxjvC4fhRCQMSiFV_zfTZhzaDejT/view?usp=sharing
- Level 3: https://drive.google.com/file/d/1Ss5Doj0bGwFt4xQ54jVnIVMQJ-bW-PRW/view?usp=sharing

## 6. Screenshot

**Dashboard Level 2**

![Dashboard L2](dashboard-L2.png)

**Serial Monitor Level 2**

![Serial L2](serial-L2.png)

**Dashboard Level 3**

![Dashboard L3](dashboard-L3.png)

**Serial Monitor Level 3**

![Serial L3](serial-L3.png)

## 7. Kendala dan Solusi

| Kendala | Solusi |
|---|---|
| Koneksi MQTT Wokwi putus-sambung, perintah ON terlewat | ID client unik dengan esp_random(), setKeepAlive(30), setSocketTimeout(5) |
| Status LED tidak muncul di dashboard | Status dikirim dengan flag retained dan hasil publish dicek |
| Kode panjang terpotong saat ditempel di editor Wokwi | Kode ditempel dalam dua bagian |
| Kode hilang setelah refresh halaman Wokwi | Kode di-Save sebelum menjalankan simulasi |
| Wokwi macet di Menghubungkan WiFi | Stop, refresh halaman, lalu Run ulang |
| Switch dashboard tidak bisa dimatikan (Level 1) | Opsi pass through to output pada node switch dicentang |
| Switch mode dan buzzer tidak bisa diklik (Level 3) | Diganti dengan tombol (Mode AUTO, Mode MANUAL, Buzzer ON, Buzzer OFF) |
| Teks alarm tidak merah (Dashboard 2.0 tidak membaca HTML pada node teks) | Peringatan tetap tampil lewat teks alarm, gauge berwarna merah, dan status alarm dari ESP32 |
| Mode awal AUTO karena pesan retained di broker | Mode diatur ulang lewat tombol Mode MANUAL |

## 8. Isi Folder

- `sketch.ino`, `diagram.json`: kode dan rangkaian Wokwi Level 2
- `sketch-L3.ino`, `diagram-L3.json`: kode dan rangkaian Wokwi Level 3
- `flow-challenge-2410010105.json`: flow Node-RED Level 1 dan 2
- `flow-L3-2410010105.json`: flow Node-RED (all flows, sudah memuat Level 1 sampai 3)
- `dashboard-L2.png`, `serial-L2.png`, `dashboard-L3.png`, `serial-L3.png`: screenshot
- Video demo: lihat bagian 5
