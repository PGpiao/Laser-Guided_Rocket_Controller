#include <Servo.h>

// 光电二极管引脚
const int sensorLeft = A0;
const int sensorCenter = A1;
const int sensorRight = A2;

// 舵机控制
const int servoPin = 9;
Servo myServo;

// 当前舵机角度
int currentAngle = 90;

void setup() {
  Serial.begin(9600);
  myServo.attach(servoPin);
  myServo.write(currentAngle); // 初始中间位置
}

void loop() {
  // 读取传感器原始值
  int valLeft = analogRead(sensorLeft);
  int valCenter = analogRead(sensorCenter);
  int valRight = analogRead(sensorRight);

  // 打印调试信息
  Serial.print("L: "); Serial.print(valLeft);
  Serial.print(" C: "); Serial.print(valCenter);
  Serial.print(" R: "); Serial.println(valRight);

  // 中心最大时，维持当前位置（死区阈值防抖）
  if (valCenter >= valLeft && valCenter >= valRight && valCenter > 60) {
    // 不改变 currentAngle
  }
  else {
    // 归一化：将55~85映射到0~100
    int normLeft = constrain(map(valLeft, 55, 85, 0, 100), 0, 100);
    int normRight = constrain(map(valRight, 55, 85, 0, 100), 0, 100);

    // 计算偏移量（右强为正，左强为负）
    int offset = normRight - normLeft;

    // 将偏移量映射为舵机角度变化
    int mappedAngle = map(offset, -100, 100, 0, 180);
    currentAngle = constrain(mappedAngle, 0, 180);
  }

  myServo.write(currentAngle);
  delay(50);  // 快速响应
}
