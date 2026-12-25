// SMART SENSOR SPI, 3 VARIABEL (SLAVE)
// ATmega2560, 16 MHz. Sensor analog X, Y, Z di A0, A1, A2.
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>

#define ID_SENSOR 0xA3
#define JUMLAH    7                    // alamat 0 sampai 6

volatile uint16_t x, y, z;             // hasil ukur terbaru
volatile uint8_t  kirim[JUMLAH];       // salinan yang dibaca master
volatile uint8_t  alamat, byte_pertama;

// SS berubah: transaksi baru dimulai saat SS turun
ISR(PCINT0_vect)
{
    if (PINB & (1<<PB0)) return;       // SS naik, abaikan
    kirim[0] = ID_SENSOR;
    kirim[1] = x;   kirim[2] = x >> 8; // low dulu, lalu high
    kirim[3] = y;   kirim[4] = y >> 8;
    kirim[5] = z;   kirim[6] = z >> 8;
    byte_pertama = 1;
}

// Satu byte selesai: siapkan byte berikutnya
ISR(SPI_STC_vect)
{
    uint8_t masuk = SPDR;
    if (byte_pertama) {
        alamat = masuk;                // byte pertama = alamat
        byte_pertama = 0;
    }
    if (alamat < JUMLAH) SPDR = kirim[alamat++];
    else                 SPDR = 0xFF;  // alamat tidak ada
}

uint16_t baca_adc(uint8_t kanal)
{
    ADMUX = (1<<REFS0) | kanal;        // referensi AVCC
    ADCSRA |= (1<<ADSC);               // mulai konversi
    while (ADCSRA & (1<<ADSC));        // tunggu selesai
    return ADC;
}

int main(void)
{
    ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
    DDRB  |= (1<<PB3);                 // MISO output
    SPCR   = (1<<SPE) | (1<<SPIE);     // slave, interrupt aktif
    PCICR  = (1<<PCIE0);               // SS = PB0 = PCINT0
    PCMSK0 = (1<<PCINT0);
    sei();

    while (1) {
        uint16_t a = baca_adc(0);
        uint16_t b = baca_adc(1);
        uint16_t c = baca_adc(2);
        cli();                         // x, y, z diganti bersamaan
        x = a;  y = b;  z = c;
        sei();
    }
}
