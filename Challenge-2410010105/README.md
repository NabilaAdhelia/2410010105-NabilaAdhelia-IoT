\# Challenge: Sistem Kontrol Jarak Jauh dengan Node-RED + EMQX + Wokwi



\*\*Nama:\*\* Nabila Adhelia

\*\*NIM:\*\* 2410010105

\*\*Mata Kuliah:\*\* Pemrograman Internet of Things (SIF1502)



\## 1. Arsitektur Sistem



```

&#x20;  +------------------+        MQTT         +----------------------+        MQTT         +------------------------+

&#x20;  | ESP32 (Wokwi)    | <-----------------> | Broker broker.emqx.io| <-----------------> | Node-RED + Dashboard   |

&#x20;  | DHT22 + LED(GPIO2)|    port 1883       |  (publik, tanpa TLS) |    port 1883        | gauge, switch, slider  |

&#x20;  +------------------+                     +----------------------+                     +------------------------+

```



\- \*\*Uplink (monitoring):\*\* ESP32 membaca DHT22 dan mempublikasikan suhu tiap 5 detik. Node-RED menampilkannya di gauge.

\- \*\*Downlink (kontrol):\*\* switch dan slider di dashboard mempublikasikan perintah. ESP32 menerimanya di callback dan mengatur LED (GPIO 2).

\- \*\*Feedback:\*\* ESP32 mempublikasikan status LED dan alarm, lalu Node-RED menampilkannya.



\## 2. Daftar Topik MQTT



| Fungsi | Topik | Arah |

|---|---|---|

| Suhu | `iot/2410010105/sensor/suhu` | ESP32 -> Node-RED |

| Kontrol LED | `iot/2410010105/aktuator/led` | Node-RED -> ESP32 |

| Status LED | `iot/2410010105/status/led` | ESP32 -> Node-RED |

| PWM | `iot/2410010105/aktuator/pwm` | Node-RED -> ESP32 |

| Alarm | `iot/2410010105/alarm/suhu` | ESP32 -> Node-RED |



\## 3. Level yang Dikerjakan



\- \*\*Level 1:\*\* suhu DHT22 tiap 5 detik, gauge 0-50 C, switch LED ON/OFF, status LED tampil di dashboard.

\- \*\*Level 2:\*\* slider PWM 0-255 (kecerahan LED), alarm suhu > 35 C (teks di dashboard dan pesan ke topik alarm).

\- \*\*Level 3:\*\* tidak dikerjakan.



\## 4. Link Project Wokwi



\- Level 1: https://wokwi.com/projects/481939625492599809

\- Level 2: https://wokwi.com/projects/481939879083417601



\## 5. Screenshot



\- Dashboard Node-RED (Level 2): `dashboard-L2.png`

\- Serial Monitor Wokwi (Level 2): `serial-L2.png`



!\[Dashboard](dashboard-L2.png)

!\[Serial Monitor](serial-L2.png)



\## 6. Kendala dan Solusi



| Kendala | Solusi |

|---|---|

| Koneksi MQTT Wokwi putus-sambung, perintah ON terlewat | ID client dibuat unik dengan `esp\_random()`, ditambah `setKeepAlive(30)` dan `setSocketTimeout(5)` |

| Status LED tidak muncul di dashboard | Status dikirim dengan flag retained dan dicek hasil `publish` (BERHASIL/GAGAL) |

| Kode panjang terpotong saat ditempel di editor Wokwi (Build failed) | Kode ditempel dalam dua bagian |

| Kode Level 2 hilang setelah refresh | Kode di-Save di Wokwi sebelum menjalankan simulasi |

| Wokwi macet di "Menghubungkan WiFi" | Simulasi di-stop, halaman di-refresh, lalu Run ulang |

| Switch dashboard tidak bisa dimatikan | Opsi "pass through to output" pada node switch dicentang |

| Teks alarm tidak berwarna merah (Dashboard 2.0 tidak membaca HTML pada node teks) | Peringatan tetap tampil lewat teks alarm, gauge berwarna merah, dan status alarm dari ESP32 |



\## 7. Isi Repository



\- `sketch.ino`, `diagram.json`: kode dan rangkaian Wokwi (Level 2)

\- `flow-challenge-2410010105.json`: flow Node-RED

\- `dashboard-L2.png`, `serial-L2.png`: screenshot

\- Video demo (maks. 2 menit)

