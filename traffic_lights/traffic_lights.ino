// مصفوفات التحكم بالدبابيس (كل مصفوفة تمثل 4 تقاطعات: 0=شمال، 1=جنوب، 2=شرق، 3=غرب)
// int redPins[]    = {23, 19, 17, 32};
// int yellowPins[] = {22, 18, 16, 2};
// int greenPins[]  = {21, 5, 4, 15};
// int irPins[]     = {13, 12, 14, 27};

int redPins[]    = {23,32,19, 17};
int yellowPins[] = {22,2,18, 16};
int greenPins[]  = {21,15, 5, 4,};
int irPins[]     = {13,27 ,12, 14 };

String laneNames[] = {"North", "South", "East", "West"};

void setup() {

  // إعداد جميع الدبابيس كمخرجات أو مدخلات
  for (int i = 0; i < 4; i++) {
    pinMode(redPins[i], OUTPUT);
    pinMode(yellowPins[i], OUTPUT);
    pinMode(greenPins[i], OUTPUT);
    pinMode(irPins[i], INPUT_PULLUP);
    
    // الحالة الآمنة المبدئية: الجميع أحمر عند التشغيل
    setAllRed();
  }
}

void loop() {
  // المرور على التقاطعات الأربعة بالتسلسل
  for (int i = 0; i < 4; i++) {
    controlIntersection(i);
  }
}

// دالة تجعل جميع الإشارات حمراء (للأمان)
void setAllRed() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(redPins[i], HIGH);
    digitalWrite(yellowPins[i], LOW);
    digitalWrite(greenPins[i], LOW);
  }
}

void controlIntersection(int index) {

  // 1. مرحلة التحضير (أصفر للتقاطع الحالي)
  digitalWrite(yellowPins[index], HIGH);
  delay(2000); 

  // 2. فتح الإشارة الخضراء
  digitalWrite(redPins[index], LOW);
  digitalWrite(yellowPins[index], LOW);
  digitalWrite(greenPins[index], HIGH);

  Serial.println("Green Light ON. Sensor monitoring active...");

  // تسجيل وقت بداية فتح الإشارة الخضراء
  long startTime = millis(); 
  
  // 3. المنطق: البقاء في الحالة الخضراء طالما الحساس LOW (يوجد سيارات)
  // تم تعديل شرط الأمان ليكون 60000 مللي ثانية (دقيقة واحدة)
  while (digitalRead(irPins[index]) == LOW) {
    delay(100); // تأخير بسيط لاستقرار القراءة
    
    // شرط الأمان الجديد: دقيقة واحدة (60000 ms)
    if (millis() - startTime > 30000) {
      break; 
    }
  }

  // بمجرد فراغ الطريق (HIGH) أو انتهاء الدقيقة، ننتقل للإغلاق
  Serial.println("Closing green light.");

  // 4. مرحلة التهدئة (أصفر قبل الإغلاق)
  digitalWrite(greenPins[index], LOW);
  digitalWrite(yellowPins[index], HIGH);
  delay(2000);

  // 5. العودة للأحمر
  digitalWrite(yellowPins[index], LOW);
  digitalWrite(redPins[index], HIGH);
  
  delay(1000); // وقت أمان (All-Red) قبل انتقال الدور للتقاطع التالي
}