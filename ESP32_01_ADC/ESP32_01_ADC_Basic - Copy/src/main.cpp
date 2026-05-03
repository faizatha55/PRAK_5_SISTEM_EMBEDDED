#include <Arduino.h>

// ==================== KONFIGURASI PIN ====================
#define POTENSIO_PIN  34  // ADC1_CH6 (GPIO34) - Potentiometer
#define LDR_PIN       35  // ADC1_CH7 (GPIO35) - Light Dependent Resistor (LDR)

// ==================== KONFIGURASI ADC ====================
#define ADC_RESOLUTION 12      // 12-bit resolution (0-4095)
#define ADC_MAX_VALUE  4095    // Nilai maksimal 12-bit
#define ADC_VOLTAGE    3.3     // Tegangan referensi 3.3V
#define NUM_SAMPLES    8       // Jumlah sample untuk smoothing

// ==================== VARIABEL GLOBAL ====================
// Untuk tracking min/max Potentiometer
int potensioMin = 4095;
int potensioMax = 0;

// Untuk tracking min/max LDR
int ldrMin = 4095;
int ldrMax = 0;

// ==================== FUNGSI HELPER ====================

// Fungsi untuk mengkonversi ADC ke voltase
float adc2Voltage(int adcValue) {
    return (adcValue * ADC_VOLTAGE) / ADC_MAX_VALUE;
}

// Fungsi untuk mengkonversi ADC ke persentase
float adc2Percentage(int adcValue) {
    return (adcValue * 100.0) / ADC_MAX_VALUE;
}

// Fungsi untuk update min/max
void updateMinMaxSensors(int potensioValue, int ldrValue) {
    if (potensioValue < potensioMin) potensioMin = potensioValue;
    if (potensioValue > potensioMax) potensioMax = potensioValue;
    
    if (ldrValue < ldrMin) ldrMin = ldrValue;
    if (ldrValue > ldrMax) ldrMax = ldrValue;
}

// ==================== FUNGSI PEMBACAAN SENSOR ====================

// Fungsi untuk menampilkan data sensor
void displaySensorData() {
    int potensioRaw = analogRead(POTENSIO_PIN);
    int ldrRaw = analogRead(LDR_PIN);
    
    updateMinMaxSensors(potensioRaw, ldrRaw);
    
    Serial.println("\n╔════════════════════════════════════════════════════════╗");
    Serial.println("║     PEMBACAAN SENSOR: POTENTIOMETER & LDR            ║");
    Serial.println("╠════════════════════════════════════════════════════════╣");
    
    Serial.println("┌─ POTENTIOMETER (GPIO34) ─────────────────────────────┐");
    Serial.printf("│ Nilai ADC        : %4d (0-4095)            │\n", potensioRaw);
    Serial.printf("│ Tegangan         : %.2f V                 │\n", adc2Voltage(potensioRaw));
    Serial.printf("│ Persentase       : %.1f %%                 │\n", adc2Percentage(potensioRaw));
    Serial.printf("│ Min              : %4d  |  Max : %4d      │\n", potensioMin, potensioMax);
    Serial.println("└──────────────────────────────────────────────────────┘");
    
    Serial.println("┌─ LDR / LIGHT SENSOR (GPIO35) ────────────────────────┐");
    Serial.printf("│ Nilai ADC        : %4d (0-4095)            │\n", ldrRaw);
    Serial.printf("│ Tegangan         : %.2f V                 │\n", adc2Voltage(ldrRaw));
    Serial.printf("│ Kecerahan        : %.1f %%                 │\n", adc2Percentage(ldrRaw));
    Serial.printf("│ Min              : %4d  |  Max : %4d      │\n", ldrMin, ldrMax);
    Serial.println("└──────────────────────────────────────────────────────┘");
}

// ==================== SETUP ====================
void setup() {
    Serial.begin(115200);
    delay(1000);
    
    // Konfigurasi ADC
    analogReadResolution(ADC_RESOLUTION);           // 12-bit resolution
    analogSetAttenuation(ADC_11db);                 // 0-3.3V range
    
    // Tampilkan informasi startup
    Serial.println("\n╔═══════════════════════════════════════════════════════════╗");
    Serial.println("║     PROGRAM ESP32 ADC - POTENTIOMETER & LDR SENSOR      ║");
    Serial.println("╠═══════════════════════════════════════════════════════════╣");
    Serial.println("║ KONFIGURASI PIN & SENSOR                                 ║");
    Serial.println("╠═══════════════════════════════════════════════════════════╣");
    Serial.println("║ POTENTIOMETER:  GPIO 34 (ADC1_CH6)                       ║");
    Serial.println("║ LDR SENSOR:     GPIO 35 (ADC1_CH7)                       ║");
    Serial.println("╠═══════════════════════════════════════════════════════════╣");
    Serial.println("║ KONFIGURASI ADC                                          ║");
    Serial.println("╠═══════════════════════════════════════════════════════════╣");
    Serial.println("║ • Resolution    : 12-bit (0-4095)                        ║");
    Serial.println("║ • Attenuation   : 11dB (0-3.3V range)                    ║");
    Serial.println("║ • Ref Voltage   : 3.3V                                   ║");
    Serial.println("║ • Sampling Rate : ~1000 SPS per channel                  ║");
    Serial.println("║ • Update Interval: 1000ms                                ║");
    Serial.println("╚═══════════════════════════════════════════════════════════╝\n");
    
    Serial.println("Sistem siap! Membaca sensor Potentiometer dan LDR...\n");
}

// ==================== LOOP ====================
void loop() {
    displaySensorData();
    delay(1000);  // Update setiap 1 detik
}
