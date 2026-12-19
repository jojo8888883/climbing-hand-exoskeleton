// 课程原型的控制逻辑，供离线台架分析。提示灯无法证明握持承载。
// tests/bench.cpp 通过模拟引脚和虚拟时钟检查此文件。

#include <SCServo.h>

#define fsrPin1 5     // 右手
#define fsrPin2 6     // 左手
#define buttonPin1 4  // 启动或中止按钮
#define ledPin 40     // LED 指示灯
#define TX 16
#define RX 17
#define threshold 250

SCSCL sc;
byte ID[5];
u16 Position[5];
bool hasJustReleased = false;
bool isGrabbing = false;
bool isRunning = false;

void openAll() {
  Position[0] = 140;
  for (int i = 1; i < 5; i++) {
    Position[i] = 1023;
  }
  for (int i = 0; i < 5; i++) {
    sc.WritePos(ID[i], Position[i], 0, 1500);
  }
}

void grabAll() {
  Position[0] = 70;
  Position[1] = 390;
  Position[2] = 434;
  Position[3] = 410;
  Position[4] = 450;
  for (int i = 0; i < 5; i++) {
    sc.WritePos(ID[i], Position[i], 0, 1500);
  }
}

void setup() {
  Serial.begin(230400);
  Serial1.begin(1000000, SERIAL_8N1, RX, TX);
  sc.pSerial = &Serial1;

  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin1, INPUT_PULLUP);
  digitalWrite(ledPin, LOW);

  for (int i = 0; i < 5; i++) {
    ID[i] = i + 1;
  }

  delay(100);
  openAll();

  Serial.println("系统初始化完成，等待按键启动抓握流程");
}

void loop() {
  // 按钮切换状态：每次按下都翻转一次 isRunning 状态
  static bool lastButtonState = HIGH;
  bool currentButtonState = digitalRead(buttonPin1);

  // 检测按钮按下（从高变低），翻转运行状态
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    isRunning = !isRunning;
    if (isRunning) {
      Serial.println("开始自动抓握循环流程");
    } else {
      Serial.println("停止抓握流程");
      openAll();  // 可选：停止时让所有舵机张开
      isGrabbing = false;
    }
    delay(500);  // 消抖延迟
  }
  lastButtonState = currentButtonState;

  // 如果未启动，则什么也不做
  if (!isRunning) return;

  // 正常抓握流程
  if (!isGrabbing) {
    Serial.println("开始新一轮抓握流程");
    isGrabbing = true;
    grabAll();
    delay(1000);
    hasJustReleased = false;
  }

  int fsrValue1 = analogRead(fsrPin1);
  int fsrValue2 = analogRead(fsrPin2);

  Serial.print("FSR1: ");
  Serial.print(fsrValue1);
  Serial.print("  |  FSR2: ");
  Serial.println(fsrValue2);

  // 双手用力触发松右手
  if (fsrValue1 > threshold && fsrValue2 > threshold && !hasJustReleased) {
    Serial.println("双手有力，松开右手");
    hasJustReleased = true;
    delay(2000);

    openAll();
    delay(3000);

    Serial.println("马上再次检测");
    delay(1000);

    unsigned long startTime = millis();
    unsigned long timeout = 15000;
    bool regrabConditionMet = false;

    while (millis() - startTime < timeout) {
      fsrValue1 = analogRead(fsrPin1);
      fsrValue2 = analogRead(fsrPin2);

      Serial.print("再次检测 FSR1: ");
      Serial.print(fsrValue1);
      Serial.print("  | FSR2: ");
      Serial.println(fsrValue2);

      if (fsrValue1 > threshold || fsrValue2 < 50) {
        regrabConditionMet = true;
        break;
      }
      delay(200);
    }

    if (regrabConditionMet) {
      Serial.println("右手再次抓杆");
      grabAll();
      digitalWrite(ledPin, HIGH);
      Serial.println("已发出右手闭合指令");
      delay(4000);
      digitalWrite(ledPin, LOW);
    } else {
      Serial.println("未满足再次抓杆条件，跳过本轮");
    }

    hasJustReleased = false;
    isGrabbing = false;  // 准备下一轮
  }

  delay(200);
}
