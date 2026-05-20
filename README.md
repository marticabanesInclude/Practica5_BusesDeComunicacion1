# PRÀCTICA 5: Bus I2C - part 1 (no pujar nota)

**Alumne:** Martí Cabanes

---

## Objectiu

L’objectiu d’aquesta pràctica és entendre el funcionament dels buses de comunicació entre perifèrics, concretament el bus I2C.

En aquesta pràctica s’han realitzat els dos exercicis obligatoris:

- Exercici 1: escàner I2C per detectar dispositius connectats.
- Exercici 2: ús d’un dispositiu I2C, en aquest cas una pantalla OLED SSD1306 i un sensor AHT de temperatura i humitat.

---

# Exercici 1: I2C Scanner

## Funcionament

En aquest exercici s’ha programat un escàner I2C. El programa comprova totes les adreces possibles del bus I2C i mostra pel monitor sèrie quins dispositius detecta.

Per fer la comunicació I2C s’han utilitzat els pins:

```text
SDA → GPIO8
SCL → GPIO9
```

El programa recorre les adreces des de `0x01` fins a `0x7E`. Quan troba un dispositiu connectat, mostra la seva adreça pel monitor sèrie.

Aquest exercici no mesura temperatura ni humitat. Només serveix per comprovar que els dispositius I2C estan ben connectats i saber quina adreça tenen.

---

## Muntatge

Per aquest exercici s’han connectat dispositius I2C al bus de l’ESP32. Els dispositius comparteixen les mateixes línies SDA i SCL.

Connexió utilitzada:

```text
ESP32 3V3   → VCC dispositius I2C
ESP32 GND   → GND dispositius I2C
ESP32 GPIO8 → SDA dispositius I2C
ESP32 GPIO9 → SCL dispositius I2C
```

---

## Sortida de depuració pel monitor sèrie

A la captura següent es pot veure la sortida del monitor sèrie amb les adreces I2C detectades.

![Captura monitor sèrie Exercici 1](Imatges_P5/monitor_ex1.png)

En el nostre cas, el scanner detecta els dispositius connectats al bus I2C. Normalment, la pantalla OLED utilitza l’adreça `0x3C` i el sensor AHT utilitza l’adreça `0x38`.

---

## Codi generat

El codi complet de l’exercici es troba a:

```text
Exercici_1/src/main.cpp
```

---

## Explicació del codi

Primer s’inicialitza la comunicació I2C indicant els pins SDA i SCL:

```cpp
Wire.begin(a, b);
```

En el nostre cas:

```cpp
const int a = 8; // SDA
const int b = 9; // SCL
```

Després, dins del `loop()`, el programa prova totes les adreces I2C possibles. Per cada adreça fa:

```cpp
Wire.beginTransmission(address);
error = Wire.endTransmission();
```

Si `error == 0`, vol dir que hi ha un dispositiu responent en aquella adreça. Llavors el programa imprimeix l’adreça pel monitor sèrie.

Al final de cada escaneig, si no troba cap dispositiu, mostra:

```text
No I2C devices found
```

Si en troba algun, mostra les adreces detectades i acaba amb:

```text
done
```

---

# Exercici 2: Sensor AHT i pantalla OLED

## Funcionament

En aquest exercici s’ha utilitzat un sensor AHT de temperatura i humitat juntament amb una pantalla OLED SSD1306.

Els dos dispositius funcionen amb el bus I2C i comparteixen els mateixos pins de comunicació:

```text
SDA → GPIO8
SCL → GPIO9
```

El sensor AHT mesura la temperatura i la humitat de l’ambient. Després, l’ESP32 envia aquests valors a la pantalla OLED, on es mostren de forma visual.

La pantalla OLED utilitza l’adreça `0x3C`, mentre que el sensor AHT normalment utilitza l’adreça `0x38`.

---

## Muntatge

La connexió física realitzada ha estat la següent:

```text
ESP32 3V3    → VCC OLED + VCC sensor AHT
ESP32 GND    → GND OLED + GND sensor AHT
ESP32 GPIO8  → SDA OLED + SDA sensor AHT
ESP32 GPIO9  → SCL OLED + SCL sensor AHT
```

Foto del muntatge:

![Foto connexió física Exercici 2](Imatges_P5/imatge_muntatge.png)

---

## Sortides de depuració i funcionament

En aquest exercici, la principal sortida del sistema és la pantalla OLED, on es mostren la temperatura i la humitat mesurades pel sensor.

El funcionament s’ha comprovat amb un vídeo on es veu com varia la temperatura quan s’apropa aigua freda al sensor. Això demostra que el valor mostrat prové del sensor extern.

[Vídeo canvi de temperatura Exercici 2](Exercici_2/video_temperatura_ex2.mp4)

Si el vídeo és massa gran per pujar-lo a GitHub, es pot consultar aquí:

[Vídeo Exercici 2 - Google Drive](https://drive.google.com/file/d/1Q63emTMnyLHMLvJ97j8Xt6L6PR3vZGKO/view?t=1.414)

---

## Codi generat

El codi complet de l’exercici es troba a:

```text
Exercici_2/src/main.cpp
```

---

## Explicació del codi

Primer s’inicialitza el bus I2C amb els pins utilitzats:

```cpp
Wire.begin(pinSDA, pinSCL);
```

Després s’inicialitza la pantalla OLED amb l’adreça `0x3C`:

```cpp
display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
```

També s’inicialitza el sensor AHT:

```cpp
aht.begin();
```

Dins del `loop()`, el programa llegeix la temperatura i la humitat amb:

```cpp
aht.getEvent(&humidity, &temp);
```

A continuació, es neteja la pantalla i es mostren els valors mesurats:

```cpp
display.clearDisplay();
display.print(temp.temperature);
display.print(" C");
display.print(humidity.relative_humidity);
display.display();
```

El programa actualitza la pantalla cada dos segons.

---

## Resultat obtingut

El sistema funciona correctament. La pantalla OLED mostra la temperatura i la humitat mesurades pel sensor AHT.

Quan s’apropa aigua freda al sensor, la temperatura mostrada a la pantalla canvia. Això confirma que el sensor està llegint dades reals de l’entorn i que la comunicació I2C funciona correctament.

# Conclusions

En aquesta pràctica s’ha treballat amb el bus I2C de l’ESP32.

En el primer exercici s’ha comprovat el funcionament del bus I2C mitjançant un scanner que detecta les adreces dels dispositius connectats.

En el segon exercici s’ha utilitzat el bus I2C per comunicar l’ESP32 amb una pantalla OLED i un sensor AHT. El sensor mesura temperatura i humitat, i aquests valors es mostren a la pantalla.

La pràctica ha servit per entendre com diversos dispositius poden compartir el mateix bus I2C utilitzant només dues línies de comunicació, SDA i SCL.
