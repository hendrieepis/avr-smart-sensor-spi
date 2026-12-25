# Smart sensor SPI, 3 variabel

Contoh slave SPI yang mengirim lebih dari satu variabel. Satu ATmega2560 menjadi smart sensor (slave), satu lagi membacanya (master).

| File | Isi |
|---|---|
| `slave_sensor.c` | Mengukur A0, A1, A2 terus-menerus, lalu menjawab master lewat interrupt SPI |
| `master_baca.c` | Membaca X, Y, Z, lalu mengirimnya ke Serial Monitor (9600 baud) |

## Sambungan dua Arduino Mega

| Master | Slave | Sinyal |
|---|---|---|
| 53 | 53 | SS |
| 52 | 52 | SCK |
| 51 | 51 | MOSI |
| 50 | 50 | MISO |
| GND | GND | GND |

Pasang sensor analog 0 sampai 5 V, atau tiga potensiometer, di A0 (X), A1 (Y), dan A2 (Z) pada board slave.

## Protokol

SPI mode 0, MSB dulu, SCK 1 MHz.

1. Master menurunkan SS, lalu mengirim alamat awal. Balasan byte ini diabaikan.
2. Master mengirim byte kosong (0xFF). Setiap byte dibalas satu data, dan alamat naik sendiri.
3. Master menaikkan SS. Transaksi selesai.

Beri jeda sekitar 20 µs setelah SS turun dan di antara byte, supaya ISR slave sempat mengisi SPDR.

| Alamat | Isi |
|---|---|
| 0x00 | ID sensor, selalu 0xA3 |
| 0x01, 0x02 | X, low lalu high |
| 0x03, 0x04 | Y, low lalu high |
| 0x05, 0x06 | Z, low lalu high |

Alamat lain dibalas 0xFF.

## Kompilasi dan upload

```sh
avr-gcc -mmcu=atmega2560 -Os -Wall slave_sensor.c -o slave.elf
avr-objcopy -O ihex -R .eeprom slave.elf slave.hex
avrdude -p atmega2560 -c wiring -P PORT_SLAVE -b 115200 -D -U flash:w:slave.hex:i

avr-gcc -mmcu=atmega2560 -Os -Wall master_baca.c -o master.elf
avr-objcopy -O ihex -R .eeprom master.elf master.hex
avrdude -p atmega2560 -c wiring -P PORT_MASTER -b 115200 -D -U flash:w:master.hex:i
```

Ganti `PORT_SLAVE` dan `PORT_MASTER` dengan port masing-masing board, misalnya `COM5` atau `/dev/ttyACM0`.

Contoh hasil di Serial Monitor board master:

```
X=512 Y=498 Z=701
```

Kalau yang muncul `Sensor tidak ditemukan`, periksa GND, SS, lalu sambungan MISO.

## Status pengujian

Kedua program sudah diuji bersama di simulator, belum di board.
