#include <SoftwareSerial.h>
#include <SD.h>
#include <SPI.h>

SoftwareSerial PICserial(8, 9); // RX, TX del PIC

#define LED 7
#define SD_CS 10

File dataFile;

void setup() {
  Serial.begin(9600);
  PICserial.begin(9600);

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);

  Serial.println("Inicializando SD...");
  if (!SD.begin(SD_CS)) {
    Serial.println("ERROR: microSD NO detectada. Verifica el módulo y la tarjeta.");
    while (1); // detener ejecución si falla SD
  }

  // Crear archivo con cabecera si no existe
  if (!SD.exists("datalog.csv")) {
    dataFile = SD.open("datalog.csv", FILE_WRITE);
    if (dataFile) {
      dataFile.println("Fecha,Hora,Temp,Hum,T_PROM,T_MIN,T_MAX");
      dataFile.close();
      Serial.println("Archivo datalog.csv creado.");
    } else {
      Serial.println("ERROR: No se pudo crear datalog.csv");
      while (1); // detener si no se puede crear
    }
  }

  Serial.println("Arduino listo.");
}

void loop() {
  if (PICserial.available()) {
    digitalWrite(LED, HIGH);
    delay(80);
    digitalWrite(LED, LOW);

    String linea = PICserial.readStringUntil('\n');
    linea.trim();

    Serial.print("PIC -> ");
    Serial.println(linea);

    // Separar campos
    int p1 = linea.indexOf(',');
    int p2 = linea.indexOf(',', p1+1);
    int p3 = linea.indexOf(',', p2+1);
    int p4 = linea.indexOf(',', p3+1);
    int p5 = linea.indexOf(',', p4+1);
    int p6 = linea.indexOf(',', p5+1);

    if (p1 > 0 && p2 > 0) {
      String fecha = linea.substring(0,p1);
      String hora  = linea.substring(p1+1,p2);
      String temp  = linea.substring(p2+1,p3);
      String hum   = linea.substring(p3+1,p4);
      String tProm = linea.substring(p4+1,p5);
      String tMin  = linea.substring(p5+1,p6);
      String tMax  = linea.substring(p6+1);

      fecha.trim(); hora.trim(); temp.trim();
      hum.trim(); tProm.trim(); tMin.trim(); tMax.trim();

      // Mostrar en Serial
      Serial.println("   Fecha:   " + fecha);
      Serial.println("   Hora:    " + hora);
      Serial.println("   Temp:    " + temp + " C");
      Serial.println("   Humedad: " + hum + " %");
      Serial.println("   T PROM:  " + tProm);
      Serial.println("   T MIN:   " + tMin);
      Serial.println("   T MAX:   " + tMax);

      // Escribir en SD
      dataFile = SD.open("datalog.csv", FILE_WRITE);
      if (dataFile) {
        dataFile.print(fecha);  dataFile.print(',');
        dataFile.print(hora);   dataFile.print(',');
        dataFile.print(temp);   dataFile.print(',');
        dataFile.print(hum);    dataFile.print(',');
        dataFile.print(tProm);  dataFile.print(',');
        dataFile.print(tMin);   dataFile.print(',');
        dataFile.println(tMax);
        dataFile.close();
      } else {
        Serial.println("ERROR: No se pudo abrir datalog.csv para escribir.");
      }
    }
  }
}
