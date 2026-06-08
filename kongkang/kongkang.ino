#define BLYNK_TEMPLATE_ID "TMPL6M1IV1Htt"
#define BLYNK_TEMPLATE_NAME "LED ESP32"
#define BLYNK_AUTH_TOKEN "izn8OJvf42XsbvV0oe983ybO0vJjWXpZ"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "kongkang";
char pass[] = "kraikratok";

// Motor A
#define ENA 25
#define IN1 26
#define IN2 27

// Motor B
#define ENB 14
#define IN3 32
#define IN4 33

// LEDs
#define LED_GREEN 4
#define LED_RED   5

void stopMotor()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);
}

void forward()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
}

void backward()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
}

void left()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
}

void right()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
}

BLYNK_WRITE(V0)
{
  if (param.asInt())
    forward();
  else
    stopMotor();
}

BLYNK_WRITE(V1)
{
  if (param.asInt())
    backward();
  else
    stopMotor();
}

BLYNK_WRITE(V2)
{
  if (param.asInt())
    left();
  else
    stopMotor();
}

BLYNK_WRITE(V3)
{
  if (param.asInt())
    right();
  else
    stopMotor();
}

void setup()
{
  // Motor Pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // LED Pins
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // Full Speed
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  // Initial State
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);

  stopMotor();

  Serial.begin(115200);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();
}