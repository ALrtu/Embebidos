const int pinSensor = A0;
const int pinBomba = 9;
const int led = 7;

float umbralBajo = 14;
float umbralAlto = 60;

bool estadoRiego = false;

unsigned long tiempoAnterior = 0;
const long intervalo = 1000;

float leerHumedad() {
  int valor = analogRead(pinSensor);
  float voltaje = valor * (5.0 / 1023.0);
  float humedad = (voltaje - 0.5) * 10.5;

  Serial.print("ADC: ");
  Serial.print(valor);
  Serial.print(" | V: ");
  Serial.print(voltaje);
  Serial.print(" | H: ");
  Serial.print(humedad);
  Serial.println(" %");

  return humedad;
}

void controlarRiego(float humedad) {

  // Activar riego SOLO si está apagado
  if (humedad < umbralBajo && !estadoRiego) {
    estadoRiego = true;

    digitalWrite(pinBomba, LOW);  // 👈 IMPORTANTE (relé activo en LOW)
    digitalWrite(led, HIGH);

    Serial.println(">>> RIEGO ACTIVADO");
  }

  // Desactivar riego SOLO si está encendido
  else if (humedad > umbralAlto && estadoRiego) {
    estadoRiego = false;

    digitalWrite(pinBomba, HIGH); // 👈 apagar relé
    digitalWrite(led, LOW);

    Serial.println(">>> RIEGO DESACTIVADO");
  }
}

void setup() {
  pinMode(pinBomba, OUTPUT);
  pinMode(led, OUTPUT);

  // Estado inicial seguro
  digitalWrite(pinBomba, HIGH); // relé apagado
  digitalWrite(led, LOW);

  Serial.begin(9600);
  Serial.println("Sistema de riego iniciado...");
}

void loop() {
  unsigned long tiempoActual = millis();

  if (tiempoActual - tiempoAnterior >= intervalo) {
    tiempoAnterior = tiempoActual;

    float humedadActual = leerHumedad();

    Serial.print("Estado: ");
    Serial.println(estadoRiego ? "RIEGO ENCENDIDO" : "RIEGO APAGADO");
    Serial.println("----------------------------");

    controlarRiego(humedadActual);
  }
}