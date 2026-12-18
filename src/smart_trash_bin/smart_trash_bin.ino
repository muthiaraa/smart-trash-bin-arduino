#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   
Servo tutupServo;

ini untuk kodenya untuk wiringnya akan aku kirimkan

// ===== PIN =====
const int trigLuar  = 11;   // HC1, deteksi tangan/sampah
const int echoLuar  = 12;
const int trigDalam = 9;    // HC2, di tutup, deteksi penuh
const int echoDalam = 10;
const int pinServo  = 6;
const int ledHijau  = 7;
const int ledMerah  = 8;
const int pinBuzzer = 5;

// ===== PENGATURAN =====
const float jarakBukaMin   = 2.0;    // cm, di bawah ini dianggap noise
const float jarakBukaMax   = 8.0;    // cm, tangan/sampah di bawah ini = buka
const float tinggiTong     = 14.5;   // cm, jarak HC2 ke dasar tong
const float sisaRuangPenuh = 5.0;    // cm, sisa ruang segini = penuh
const int   sudutTutup     = 0;
const int   sudutBuka      = 180;
const unsigned long lamaBuka     = 5000;   // ms
const unsigned long waktuStandby = 15000;  // ms, LCD mati kalau nganggur
const bool  bukaSaatPenuh  = false;        // true = tetap bisa dibuka walau penuh

// ===== VARIABEL =====
int deteksiTangan = 0;
int gagalHC2 = 0;
int jumlahBuka = 0;
int persenIsi = 0;
float jarakValidTerakhir = tinggiTong;
bool lcdNyala = true;
bool kedip = false;
unsigned long waktuAktivitas = 0;
unsigned long waktuKedip = 0;

void setup() {
  Serial.begin(9600);

  pinMode(trigLuar, OUTPUT);
  pinMode(echoLuar, INPUT);
  pinMode(trigDalam, OUTPUT);
  pinMode(echoDalam, INPUT);
  pinMode(ledHijau, OUTPUT);
  pinMode(ledMerah, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);

  tutupServo.attach(pinServo);
  tutupServo.write(sudutTutup);

  lcd.init();
  lcd.backlight();
  tampilLCD("SISTEM SIAP", 0, 0);

  tone(pinBuzzer, 1000, 150);
  delay(1000);
  waktuAktivitas = millis();
}

void loop() {
  unsigned long sekarang = millis();

  float jarakTangan = bacaMedian(trigLuar, echoLuar);
  delay(20);  // jeda biar gelombang dua sensor nggak tabrakan
  float jarakIsi = bacaMedian(trigDalam, echoDalam);

  // HC2: baca 0 bisa berarti benda terlalu dekat (zona buta)
  if (jarakIsi > 0) {
    jarakValidTerakhir = jarakIsi;
    gagalHC2 = 0;
  } else if (jarakValidTerakhir <= sisaRuangPenuh + 2) {
    jarakIsi = jarakValidTerakhir;   // tadi udah dekat, anggap penuh
    gagalHC2 = 0;
  } else {
    gagalHC2++;
  }

  if (jarakIsi > 0) {
    float isi = (tinggiTong - jarakIsi) / (tinggiTong - sisaRuangPenuh) * 100.0;
    persenIsi = constrain((int)isi, 0, 100);
  }

  bool penuh       = (jarakIsi > 0 && jarakIsi <= sisaRuangPenuh);
  bool sensorError = (gagalHC2 >= 10);

  // HC1: harus kebaca 2x berturut-turut biar nggak kebuka gara-gara noise
  if (jarakTangan >= jarakBukaMin && jarakTangan <= jarakBukaMax) {
    deteksiTangan++;
  } else {
    deteksiTangan = 0;
  }
  bool adaTangan = (deteksiTangan >= 2);

  Serial.print("HC1: ");
  Serial.print(jarakTangan);
  Serial.print(" cm | HC2: ");
  Serial.print(jarakIsi);
  Serial.print(" cm | Isi: ");
  Serial.print(persenIsi);
  Serial.println("%");

  // Standby: cuma matiin lampu LCD, sensor tetap jalan
  if (adaTangan || penuh || sensorError) waktuAktivitas = sekarang;
  if (sekarang - waktuAktivitas >= waktuStandby) {
    if (lcdNyala) { lcd.noBacklight(); lcdNyala = false; }
  } else if (!lcdNyala) {
    lcd.backlight();
    lcdNyala = true;
  }

  if (sensorError) {
    digitalWrite(ledHijau, LOW);
    noTone(pinBuzzer);
    tampilLCD("HC2 ERROR", persenIsi, jumlahBuka);
    if (sekarang - waktuKedip >= 200) {
      waktuKedip = sekarang;
      kedip = !kedip;
      digitalWrite(ledMerah, kedip);
    }
  }
  else if (penuh) {
    digitalWrite(ledHijau, LOW);
    tampilLCD("PENUH! KOSONGKAN", 100, jumlahBuka);
    if (sekarang - waktuKedip >= 350) {
      waktuKedip = sekarang;
      kedip = !kedip;
      digitalWrite(ledMerah, kedip);
      tone(pinBuzzer, kedip ? 1200 : 800, 150);   // tit tut
    }
    if (adaTangan && bukaSaatPenuh) bukaTutup();
  }
  else {
    digitalWrite(ledHijau, HIGH);
    digitalWrite(ledMerah, LOW);
    noTone(pinBuzzer);
    tampilLCD("SIAP", persenIsi, jumlahBuka);
    if (adaTangan) bukaTutup();
  }

  delay(30);
}

void bukaTutup() {
  jumlahBuka++;
  digitalWrite(ledMerah, LOW);
  if (!lcdNyala) { lcd.backlight(); lcdNyala = true; }

  tampilLCD("TUTUP TERBUKA", persenIsi, jumlahBuka);
  tone(pinBuzzer, 1200, 150);
  tutupServo.write(sudutBuka);
  delay(lamaBuka);

  tampilLCD("MENUTUP...", persenIsi, jumlahBuka);
  tutupServo.write(sudutTutup);
  delay(800);   // tunggu servo diam dulu sebelum HC2 baca lagi

  deteksiTangan = 0;
  waktuAktivitas = millis();
}

void tampilLCD(const char* teks, int level, int jumlah) {
  char baris1[17];
  char baris2[17];
  snprintf(baris1, sizeof(baris1), "%-16s", teks);
  snprintf(baris2, sizeof(baris2), "Isi:%3d%%  N:%4d", level, jumlah);
  lcd.setCursor(0, 0);
  lcd.print(baris1);
  lcd.setCursor(0, 1);
  lcd.print(baris2);
}

float bacaJarak(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long durasi = pulseIn(echo, HIGH, 25000);   // 0 kalau nggak ada pantulan
  return durasi * 0.0343 / 2.0;
}

// Ambil 3 bacaan, pakai nilai tengah biar noise kebuang
float bacaMedian(int trig, int echo) {
  float a = bacaJarak(trig, echo); delay(15);
  float b = bacaJarak(trig, echo); delay(15);
  float c = bacaJarak(trig, echo);
  float t;
  if (a > b) { t = a; a = b; b = t; }
  if (b > c) { t = b; b = c; c = t; }
  if (a > b) { t = a; a = b; b = t; }
  return b;
}
