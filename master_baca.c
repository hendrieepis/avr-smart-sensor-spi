// PEMBACA SMART SENSOR SPI (MASTER)
// ATmega2560, 16 MHz. Hasil tampil di Serial Monitor, 9600 baud.
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#define ID_SENSOR 0xA3
#define ALAMAT_ID 0x00
#define ALAMAT_X  0x01
#define JEDA()    _delay_us(20)        // waktu untuk ISR slave

uint8_t spi_tukar(uint8_t data)
{
    SPDR = data;
    while (!(SPSR & (1<<SPIF)));
    return SPDR;
}

// Baca n byte mulai dari alamat tertentu
void sensor_baca(uint8_t alamat, uint8_t *buf, uint8_t n)
{
    PORTB &= ~(1<<PB0);                // SS = 0, pilih slave
    JEDA();
    spi_tukar(alamat);                 // balasannya diabaikan
    for (uint8_t i = 0; i < n; i++) {
        JEDA();
        buf[i] = spi_tukar(0xFF);      // byte kosong
    }
    PORTB |= (1<<PB0);                 // SS = 1, selesai
    JEDA();
}

void uart_teks(const char *s)
{
    while (*s) {
        while (!(UCSR0A & (1<<UDRE0)));
        UDR0 = *s++;
    }
}

int main(void)
{
    uint8_t id, d[6];
    char teks[40];

    PORTB |= (1<<PB0);                 // SS = 1
    DDRB  |= (1<<PB0) | (1<<PB1) | (1<<PB2);
    SPCR   = (1<<SPE) | (1<<MSTR) | (1<<SPR0);   // SCK 1 MHz
    UBRR0  = 103;                      // 9600 baud
    UCSR0B = (1<<TXEN0);

    _delay_ms(10);                     // tunggu sensor siap

    while (1) {
        sensor_baca(ALAMAT_ID, &id, 1);
        if (id != ID_SENSOR) {
            uart_teks("Sensor tidak ditemukan\r\n");
        } else {
            sensor_baca(ALAMAT_X, d, 6);
            uint16_t x = d[0] | (d[1] << 8);
            uint16_t y = d[2] | (d[3] << 8);
            uint16_t z = d[4] | (d[5] << 8);
            sprintf(teks, "X=%u Y=%u Z=%u\r\n", x, y, z);
            uart_teks(teks);
        }
        _delay_ms(200);
    }
}
