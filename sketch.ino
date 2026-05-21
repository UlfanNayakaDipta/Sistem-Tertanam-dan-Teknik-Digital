#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// --- Konfigurasi LCD I2C ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Konfigurasi Keypad 4x4 ---
const byte ROWS = 4; 
const byte COLS = 4; 
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// --- Definisi Pin & Variabel ---
const int ldrPin = A0;
const int ledPin = 10;
const int buzzerPin = 11;

int ldrValue = 0;
const int threshold = 500; 

bool isAlarmActive = false;
bool isPasswordSolved = false;
String inputPassword = "";
const String correctPassword = "2912"; 

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sistem Dimulai..");
  delay(2000);
  lcd.clear();
}

void loop() {
  ldrValue = analogRead(ldrPin);

  // KONDISI 1: GELAP (Di Wokwi, Gelap = Angka Besar misal di atas 500)
  if (ldrValue >= threshold) {
    digitalWrite(ledPin, HIGH);   // Lampu Nyala
    noTone(buzzerPin);            // Buzzer Mati
    isAlarmActive = false;
    isPasswordSolved = false;
    inputPassword = "";
  }
  // KONDISI 2: TERANG (Di Wokwi, Terang = Angka Kecil misal di bawah 500)
  else {
    // Jika sandi belum terpecahkan
    if (!isPasswordSolved) {
      isAlarmActive = true;
      tone(buzzerPin, 1000);      // Buzzer Nyala
      digitalWrite(ledPin, HIGH); // Lampu LED TETAP NYALA menanti password

      // Cek tombol dari Keypad
      char key = keypad.getKey();
      if (key) {
        inputPassword += key;
        
        // Cek jika jumlah digit yang dimasukkan sudah 3 digit
        if (inputPassword.length() == correctPassword.length()) {
          if (inputPassword == correctPassword) {
            // JIKA SANDI BENAR
            isAlarmActive = false;
            isPasswordSolved = true;
            noTone(buzzerPin);         
            digitalWrite(ledPin, LOW); 
          } else {
            // JIKA SANDI SALAH (FITUR BARU)
            lcd.setCursor(0, 1);
            lcd.print("Sandi Salah!    "); // Tampilkan pesan error
            delay(1000);                   // Tahan tulisan selama 1 detik agar bisa dibaca
          }
          // Reset input jika salah/benar agar bisa coba ketik dari awal lagi
          inputPassword = ""; 
        }
      }
    } else {
      // Pastikan tetap mati setelah password benar
      noTone(buzzerPin);
      digitalWrite(ledPin, LOW);
    }
  }

  // --- Update Tampilan LCD ---
  lcd.setCursor(0, 0);
  lcd.print("LDR:");
  lcd.print(ldrValue);
  lcd.print("  L:");
  if (digitalRead(ledPin) == HIGH) {
    lcd.print("ON ");
  } else {
    lcd.print("OFF");
  }

  // Baris 2 menyesuaikan status
  lcd.setCursor(0, 1);
  if (isAlarmActive) {
    lcd.print("Sandi:");
    lcd.print(inputPassword);    
    lcd.print("       ");        // Spasi untuk menimpa sisa karakter lama
  } else if (isPasswordSolved) {
    lcd.print("Sandi Benar!       ");
  } else {
    lcd.print("Buzzer: OFF     ");
  }
  
  delay(100); 
}