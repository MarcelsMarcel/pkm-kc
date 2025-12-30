#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <ESP32Servo.h>
#include <time.h>

/* WIFI */
#define WIFI_SSID "NAMA_WIFI"
#define WIFI_PASSWORD "PASSWORD_WIFI"

/* FIREBASE */
#define API_KEY "API_KEY_FIREBASE"
#define DATABASE_URL "https://xxxxx-default-rtdb.firebaseio.com/"

/* PIN */
#define SERVO_PIN 13
#define TRIG_IN 26
#define ECHO_IN 27
#define TRIG_OUT 32
#define ECHO_OUT 33

Servo doorServo;
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

long readDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 30000);
  return duration * 0.034 / 2;
}

void openDoor() {
  doorServo.write(90);
}

void closeDoor() {
  doorServo.write(0);
}

String getTimeNow() {
  time_t now;
  time(&now);
  return String(ctime(&now));
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_IN, OUTPUT);
  pinMode(ECHO_IN, INPUT);
  pinMode(TRIG_OUT, OUTPUT);
  pinMode(ECHO_OUT, INPUT);

  doorServo.attach(SERVO_PIN);
  closeDoor();

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  configTime(0, 0, "pool.ntp.org");
}

void loop() {
  long distOut = readDistance(TRIG_OUT, ECHO_OUT);
  long distIn = readDistance(TRIG_IN, ECHO_IN);

  if (distOut > 0 && distOut < 20) {
    openDoor();
    Firebase.RTDB.setString(&fbdo, "/petDoor/doorStatus", "OPEN");
    Firebase.RTDB.setString(&fbdo, "/petDoor/lastPosition", "INSIDE");
    Firebase.RTDB.setString(&fbdo, "/petDoor/lastActionTime", getTimeNow());
    delay(5000);
  } 
  else if (distIn > 0 && distIn < 20) {
    openDoor();
    Firebase.RTDB.setString(&fbdo, "/petDoor/doorStatus", "OPEN");
    Firebase.RTDB.setString(&fbdo, "/petDoor/lastPosition", "OUTSIDE");
    Firebase.RTDB.setString(&fbdo, "/petDoor/lastActionTime", getTimeNow());
    delay(5000);
  } 
  else {
    closeDoor();
    Firebase.RTDB.setString(&fbdo, "/petDoor/doorStatus", "CLOSED");
  }

  delay(500);
}
