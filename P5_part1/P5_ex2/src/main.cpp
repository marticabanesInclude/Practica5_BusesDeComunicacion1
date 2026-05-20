#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_AHTX0.h> 

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const int pinSDA = 8;
const int pinSCL = 9;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_AHTX0 aht; // Objecte per al sensor AHT10/20

void setup() {
  Serial.begin(115200);
  Wire.begin(pinSDA, pinSCL);

  // Inicialitzar Pantalla (0x3C)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Error OLED");
    for(;;);
  }

  // Inicialitzar Sensor AHT (L'adreça 0x38 la gestiona la llibreria automàticament)
  if (!aht.begin()) {
    Serial.println("Error: No s'ha trobat el sensor AHT!");
    while (1) delay(10);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp); // Llegeix temperatura i humitat

  // Netejar pantalla
  display.clearDisplay();
  
  // Títol
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("SENSORS I2C (0x38)");
  
  // Mostrar Temperatura real
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(temp.temperature); // Ara agafem el valor real de l'esdeveniment
  display.print(" C");

  // Mostrar Humitat (opcional, ja que aquest sensor la dóna)
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print("Humitat: ");
  display.print(humidity.relative_humidity);
  display.print("%");

  display.display();

  delay(2000);
}