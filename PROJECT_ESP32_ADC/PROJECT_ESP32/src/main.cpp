#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==================== KONFIGURASI PIN ====================
#define POTENSIO_PIN  34  
#define LDR_PIN       35  

// ==================== KONFIGURASI ADC ====================
#define ADC_RESOLUTION 12      
#define ADC_MAX_VALUE  4095    
#define ADC_VOLTAGE    3.3     

// ==================== KONFIGURASI LCD ====================
// Alamat I2C umum: 0x27. Jika tidak muncul, coba 0x3F.
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ==================== FUNGSI HELPER ====================

float adc2Voltage(int adcValue) {
    return (adcValue * ADC_VOLTAGE) / ADC_MAX_VALUE;
}

// Fungsi untuk membersihkan baris LCD (mencegah karakter sisa)
void clearLineSuffix(int currentPos, int row) {
    lcd.setCursor(currentPos, row);
    lcd.print("     "); 
}

// ==================== SETUP ====================
void setup() {
    Serial.begin(115200);
    
    // Inisialisasi LCD
    lcd.init();
    lcd.backlight();
    
    // Konfigurasi ADC ESP32
    analogReadResolution(ADC_RESOLUTION);
    analogSetAttenuation(ADC_11db); // Range 0 - 3.3V

    // Splash Screen
    lcd.setCursor(0, 0);
    lcd.print("ESP32 ADC System");
    lcd.setCursor(0, 1);
    lcd.print("Initializing...");
    delay(2000);
    lcd.clear();
}

// ==================== LOOP ====================
void loop() {
    int potRaw = analogRead(POTENSIO_PIN);
    int ldrRaw = analogRead(LDR_PIN);
    
    // --- TAMPILAN BARIS 1 (POTENSIOMETER) ---
    lcd.setCursor(0, 0);
    lcd.print("POT:");
    lcd.print(potRaw);
    // Tambahkan spasi untuk membersihkan angka lama jika nilainya turun
    if(potRaw < 1000) lcd.print(" ");
    if(potRaw < 100)  lcd.print(" ");
    if(potRaw < 10)   lcd.print(" ");

    lcd.setCursor(9, 0);
    lcd.print(adc2Voltage(potRaw), 2);
    lcd.print("V");

    // --- TAMPILAN BARIS 2 (LDR) ---
    lcd.setCursor(0, 1);
    lcd.print("LAMPU:");
    lcd.print(ldrRaw);
    if(ldrRaw < 1000) lcd.print(" ");
    if(ldrRaw < 100)  lcd.print(" ");
    if(ldrRaw < 10)   lcd.print(" ");

    lcd.setCursor(9, 1);
    if(ldrRaw < 1200)      lcd.print("BRIGHT");
    else if(ldrRaw < 3000) lcd.print("DIM   ");
    else                   lcd.print("DARK  ");

    // --- SERIAL MONITOR (LOGGING) ---
    Serial.printf("POT: %d (%.2fV) | LDR: %d\n", potRaw, adc2Voltage(potRaw), ldrRaw);
    
    delay(300); // Delay 300ms agar pembacaan nyaman di mata
}