#include <Servo.h>
#include <math.h>

Servo l1, r1; //servos
float g = 4, d1 = 2.5, d2 = 2.5; //arm dimensions
int d = 50; //delay

void setup() {
  l1.attach(3);
  r1.attach(2);

  Serial.begin(9600);
}

void loop() {
  float x1 = 1, x2 = 3, y1 = 3, y2 = 4;
  rectangle(x1, x2, y1, y2);
  delay(1000);
  heart();
  delay(1000);
}

void mWrite(Servo s, int a) {
  float factor = 1.06;
  s.write(a * factor);
}

void moveAngle(float l, float r) {
  mWrite(l1, l);
  mWrite(r1, r);
}

void rectangle(float x1, float x2, float y1, float y2) {
  float step = 0.1;
  for(float i = x1; i < x2; i+=step) {
    move(i, y1);
    delay(d);
  }
  for(float i = y1; i < y2; i+=step) {
    move(x2, i);
    delay(d);
  }
  for(float i = x2; i > x1; i-=step) {
    move(i, y2);
    delay(d);
  }
  for(float i = y2; i > y1; i-=step) {
    move(x1, i);
    delay(d);
  }
}

void heart() {
  float step = 0.1;
  float scale = (1.0/30);
  float xOffset = 2;
  float yOffset = -3.4;
  for(float t = 0; t < 2 * M_PI ; t += step) {
    float x = 16 * pow(sin(t), 3);
    float y = 13 * cos(t) - 5 * cos(2*t) - 2 * cos(3*t) - cos(4*t);

    x = x * scale + xOffset;
    y = (y * scale + yOffset) * -1;

    move(x, y);
    delay(d);
  }
}

void move(float x, float y) {
  float c1 = (sq(d1) - sq(d2) + sq(x) + sq(y)) / (2 * d1);
  float c2 = (sq(d1) + sq(g) - sq(d2) - (2 * x * g) + sq(x) + sq(y)) / (2 * d1);
  float a1 = (2 * degs(atan((-y - sqrt(sq(x) + sq(y) - sq(c1))) / (-x - c1))));
  float a4 = (2 * degs(atan((-y + sqrt(sq(x - g) + sq(y) - sq(c2))) / (-x + g - c2))));
  Serial.print("Coords: ");
  Serial.print(x);
  Serial.print(", ");
  Serial.println(y);
  Serial.print("C's: ");
  Serial.print(c1);
  Serial.print(", ");
  Serial.println(c2);
  if (a1 < 0) {
    a1 = a1 + 360;
  }
  moveAngle(180 - a1, 180 - a4);
  Serial.print("Angles: ");
  Serial.print(a1);
  Serial.print(", ");
  Serial.println(a4);
}

float degs(float r) {
  return r / 2 / M_PI * 360;
}

float rads(float d) {
  return d / 360 * 2 * M_PI;
}