#include <Servo.h>
#include <SoftWire.h>
#include <AsyncDelay.h>

// We Wish You a Merry Christmas'dan alınan bir şarkı :D
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_G5  784
#define NOTE_A5  880
#define NOTE_AS5 932
#define REST      0

// servo ve diğerlerine hangi pin ve ne alacaklarını söylüyom
Servo lidServo;
int servoPin = 9;

#define LCD_ADDR 0x27 // Adres tutmazsa 0x20 veya 0x3F dene
#define LCD_BL   0x08
#define LCD_EN   0x04
#define LCD_RS   0x01

SoftWire sw(5, 6); // SDA = D5, SCL = D6
uint8_t swTxBuf[4];
uint8_t swRxBuf[1];

void lcdWritePCF(uint8_t val) {
  sw.beginTransmission(LCD_ADDR);
  sw.write(val);
  sw.endTransmission();
}

void lcdPulseEnable(uint8_t data) {
  lcdWritePCF(data | LCD_EN);
  delayMicroseconds(2);
  lcdWritePCF(data & ~LCD_EN);
  delayMicroseconds(50);
}

void lcdSend4(uint8_t nibble, uint8_t mode) {
  lcdPulseEnable((nibble & 0xF0) | mode | LCD_BL);
}

void lcdCmd(uint8_t cmd) {
  lcdSend4(cmd & 0xF0, 0);
  lcdSend4(cmd << 4, 0);
  delay(2);
}

void lcdWriteChar(char c) {
  lcdSend4(c & 0xF0, LCD_RS);
  lcdSend4(c << 4, LCD_RS);
}

void lcdInitSimple() {
  sw.setTxBuffer(swTxBuf, sizeof(swTxBuf));
  sw.setRxBuffer(swRxBuf, sizeof(swRxBuf));
  sw.begin();
  delay(50);
  lcdSend4(0x30, 0); delay(5);
  lcdSend4(0x30, 0); delay(5);
  lcdSend4(0x30, 0); delay(5);
  lcdSend4(0x20, 0); delay(5);
  lcdCmd(0x28); // 4-bit, 2 satir
  lcdCmd(0x0C); // Ekran acik
  lcdCmd(0x06); // Saga kaydir
  lcdCmd(0x01); // Temizle
  delay(5);
}

void lcdPrintSimple(const char* s) {
  while (*s) lcdWriteChar(*s++);
}

int tempo = 140;
int buzzer = 11;

int melody[] = {
  NOTE_C5,4, // 1
  NOTE_F5,4, NOTE_F5,8, NOTE_G5,8, NOTE_F5,8, NOTE_E5,8,
  NOTE_D5,4, NOTE_D5,4, NOTE_D5,4,
  NOTE_G5,4, NOTE_G5,8, NOTE_A5,8, NOTE_G5,8, NOTE_F5,8,
  NOTE_E5,4, NOTE_C5,4, NOTE_C5,4,
  NOTE_A5,4, NOTE_A5,8, NOTE_AS5,8, NOTE_A5,8, NOTE_G5,8,
  NOTE_F5,4, NOTE_D5,4, NOTE_C5,8, NOTE_C5,8,
  NOTE_D5,4, NOTE_G5,4, NOTE_E5,4,

    NOTE_F5,2 // 8 satırı kesen  ben XDXDXDXDXDXD
};

int notes = sizeof(melody) / sizeof(melody[0]) / 2;
int wholenote = (60000 * 4) / tempo;
int divider = 0, noteDuration = 0;

// şarkı sonrası servo ile kapağı açar! mükemmel bir iş.
void setup() {
  lcdInitSimple();
  lcdPrintSimple("Hediyeni al!");

  lidServo.attach(servoPin);
  lidServo.write(0);
  delay(300);

  for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) {
    divider = melody[thisNote + 1];
    if (divider > 0) {
      noteDuration = wholenote / divider;
    } else if (divider < 0) {
      noteDuration = wholenote / abs(divider);
      noteDuration *= 1.5;
    }

    tone(buzzer, melody[thisNote], noteDuration * 0.9);
    delay(noteDuration);
    noTone(buzzer);
  }

  lidServo.write(110);
  delay(500);
  lidServo.detach();

  // servo'yu lidServo.detach'la kapatır. neden? enerji tassarufuf
}

void loop() {}
