 #include <Servo.h>  // 导入舵机库函数

/*舵机*/
Servo base, rArm, fArm, claw;

int left_motor_go = 9;
int left_motor_back = 8;
int right_motor_go = 10;
int right_motor_back = 12;

const int sensorleft_2 = A1;
const int sensorright_2 = A0;

const int sensorleft_1 = A2;
const int sensorright_1 = A3;


int sl_2;
int sr_2;

int sl_1;
int sr_1;

/*舵机参数*/
/*(第二个控制小臂，往下角度变小；第三个控制大臂，往前角度变大)*/
int Current[3][3] = { {118, 45, 157}, {95, 40, 143}, {70, 42, 158} };   // 物料抓取位置,base,f,r
int des[3][3] = { { 180, 30, 150 },{ 160, 39, 150 }, { 143, 65, 183 } };   // 物料放置位置  32
int Close = 97;                                                            // 舵机闭合角度设置，100
int Open = 0;                                                               // 舵机张开角度设置，0
int RUN=97;

//int Current[3][3] = { {120, 45, 162}, {95, 40, 143}, {70, 42, 158} };   // 物料抓取位置,base,f,r
//int des[3][3] = { { 181, 30, 150 },{ 160, 42, 142 }, { 145, 65, 182 } };   // 物料放置位置  32


/*其他参数*/
int i;      // 舵机for循环
int j = 1;  // 舵机for循环


void setup() {
pinMode(left_motor_go,OUTPUT);
pinMode(left_motor_back,OUTPUT);
pinMode(right_motor_go,OUTPUT);
pinMode(right_motor_back,OUTPUT);
pinMode(sensorleft_2,INPUT);
pinMode(sensorright_2,INPUT);
}

void run(int speed){
analogWrite(left_motor_go, speed);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, speed);
digitalWrite(right_motor_back,LOW);
}

void run_time(int time,int speed){
analogWrite(left_motor_go, speed);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, speed);
digitalWrite(right_motor_back,LOW);
delay(time*100);
}

void brake(){
analogWrite(left_motor_go, 0);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, 0);
digitalWrite(right_motor_back,LOW);
}

void brake_time(int time){
analogWrite(left_motor_go, 0);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, 0);
digitalWrite(right_motor_back,LOW);
delay(time*100);
}
void left(int speed){
analogWrite(left_motor_go, 0);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, speed);
digitalWrite(right_motor_back,LOW);
}

void spin_left(int time, int speed){
analogWrite(left_motor_go, 0);
digitalWrite(left_motor_back,HIGH);
analogWrite(right_motor_go, speed);
digitalWrite(right_motor_back,LOW);
}

void right(int speed){
analogWrite(left_motor_go, speed);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, 0);
digitalWrite(right_motor_back,LOW);
}

void spin_right(int speed){
analogWrite(left_motor_go, speed);
digitalWrite(left_motor_back,LOW);
analogWrite(right_motor_go, 0);
digitalWrite(right_motor_back,HIGH);
}

void back(int time){
analogWrite(left_motor_go, 0);
digitalWrite(left_motor_back,HIGH);
analogWrite(right_motor_go, 0);
digitalWrite(right_motor_back,HIGH);
delay(time*100);
}

void go_right(int time,int speed1,int speed2){
  analogWrite(left_motor_go, speed1);
  digitalWrite(left_motor_back, LOW);
  analogWrite(right_motor_go,speed2);
  digitalWrite(right_motor_back, LOW);
  delay(time*100);
}


void  spin(int time){
  analogWrite(left_motor_go, 150);
  digitalWrite(left_motor_back,LOW);
  analogWrite(right_motor_go, 0);
  digitalWrite(right_motor_back,HIGH);
  delay(time*100);
  
}

void start_duoji() {
  base.attach(11);
  rArm.attach(5);
  fArm.attach(3);
  claw.attach(6);
  Serial.begin(9600);
//  base.write(90);
//  delay(100);
//  rArm.write(90);
//  delay(100);
//  fArm.write(90);
//  delay(100);
//  claw.write(90);
//  delay(100);

final_pos();
}

void scratch_put() {
  for (j = 0; j <= 2; j++) {  // 分别对应三个物料
    claw.write(Open);
    delay(150);
    if (base.read() > Current[j][0]) {
      for (i = base.read(); i >= Current[j][0]; i--) {  // 用for循环让机械臂更稳定地转动
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= Current[j][0]; i++) {
        base.write(i);
        delay(15);
      }
    }
    if (fArm.read() > Current[j][1]) {
      for (i = fArm.read(); i >= Current[j][1]; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= Current[j][1]; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (rArm.read() > Current[j][2]) {
      for (i = rArm.read(); i >= Current[j][2]; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= Current[j][2]; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    if (claw.read() > Close) {
      for (i = claw.read(); i >= Close; i--) {
        claw.write(i);
        delay(15);
      }
    } else {
      for (i = claw.read(); i <= Close; i++) {
        claw.write(i);
        delay(15);
      }
    }
    delay(1500);  // 抓取前给一定的时间让机械臂稳定下来

//抓取物料后回归初始化状态  
    if (fArm.read() > 90) {
      for (i = fArm.read(); i >= 90; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= 90; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (rArm.read() > 90) {
      for (i = rArm.read(); i >= 90; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= 90; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    if (base.read() > 90) {
      for (i = base.read(); i >= 90; i--) {
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= 90; i++) {
        base.write(i);
        delay(15);
      }
    }

    
    if (base.read() > des[j][0]) {
      for (i = base.read(); i >= des[j][0]; i--) {
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= des[j][0]; i++) {
        base.write(i);
        delay(15);
      }
    }
    if (fArm.read() > des[j][1]) {
      for (i = fArm.read(); i >= des[j][1]; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= des[j][1]; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (rArm.read() > des[j][2]) {
      for (i = rArm.read(); i >= des[j][2]; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= des[j][2]; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    claw.write(Open);
    if (rArm.read() > 90) {
      for (i = rArm.read(); i >= 90; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= 90; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    if (fArm.read() > 90) {
      for (i = fArm.read(); i >= 90; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= 90; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (base.read() > 90) {
      for (i = base.read(); i >= 90; i--) {
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= 90; i++) {
        base.write(i);
        delay(15);
      }
    }
  }
}

void final_pos() {
  if (fArm.read() > 90) {
    for (i = fArm.read(); i >= 90; i--) {
      fArm.write(i);
      delay(15);
    }
  } else {
    for (i = fArm.read(); i <= 90; i++) {
      fArm.write(i);
      delay(15);
    }
  }
  if (rArm.read() > 90) {
    for (i = rArm.read(); i >= 90; i--) {
      rArm.write(i);
      delay(15);
    }
  } else {
    for (i = rArm.read(); i <= 90; i++) {
      rArm.write(i);
      delay(15);
    }
  }
  if (base.read() > 90) {
    for (i = base.read(); i >= 90; i--) {
      base.write(i);
      delay(15);
    }
  } else {
    for (i = base.read(); i <= 90; i++) {
      base.write(i);
      delay(15);
    }
  }
}

void loop() {
sl_2 = digitalRead(sensorleft_2);
sr_2 = digitalRead(sensorright_2);

sl_1 = digitalRead(sensorleft_1);
sr_1 = digitalRead(sensorright_1);


if(sl_2 == LOW && sr_2 == LOW) {
  brake_time(10);
  start_duoji();  // 设置舵机引脚以及位置初始化
  scratch_put();  // 舵机依次按写入的角度抓取和放置物料
  final_pos();    // 舵机末位置回中//4,s弯；3.5，操场
  delay(1000);
  //test1();
  delay(1000);
  //test2();
}
else if(sl_1 == LOW && sr_1 == LOW)
run(RUN);
else if(sl_1 == HIGH && sr_1 == LOW)
left(92);
else if(sl_1 == LOW && sr_1 == HIGH)
right(90);

else if(sl_1 == HIGH && sr_1 == LOW)
left(92);
else if(sl_1 == LOW && sr_1 == HIGH)
right(90);

else if(sl_1 == HIGH && sr_1 == LOW)
left(92);
else if(sl_1 == LOW && sr_1 == HIGH)
right(90);

else if(sl_1 == HIGH && sr_1 == LOW)
left(92);
else if(sl_1 == LOW && sr_1 == HIGH)
right(90);


}

void test1(){
    j=0;
    claw.write(Open);
    delay(150);
    if (base.read() > Current[j][0]) {
      for (i = base.read(); i >= Current[j][0]; i--) {  // 用for循环让机械臂更稳定地转动
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= Current[j][0]; i++) {
        base.write(i);
        delay(15);
      }
    }
    if (fArm.read() > Current[j][1]) {
      for (i = fArm.read(); i >= Current[j][1]; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= Current[j][1]; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (rArm.read() > Current[j][2]) {
      for (i = rArm.read(); i >= Current[j][2]; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= Current[j][2]; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    if (claw.read() > Close) {
      for (i = claw.read(); i >= Close; i--) {
        claw.write(i);
        delay(15);
      }
    } else {
      for (i = claw.read(); i <= Close; i++) {
        claw.write(i);
        delay(15);
      }
    }
    delay(1000);  // 抓取前给一定的时间让机械臂稳定下来
}

void test2(){
      j=0;

      if (fArm.read() > 90) {
      for (i = fArm.read(); i >= 90; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= 90; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (rArm.read() > 90) {
      for (i = rArm.read(); i >= 90; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= 90; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    if (base.read() > 90) {
      for (i = base.read(); i >= 90; i--) {
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= 90; i++) {
        base.write(i);
        delay(15);
      }
    }

    
      if (base.read() > des[j][0]) {
      for (i = base.read(); i >= des[j][0]; i--) {
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= des[j][0]; i++) {
        base.write(i);
        delay(15);
      }
    }
    if (fArm.read() > des[j][1]) {
      for (i = fArm.read(); i >= des[j][1]; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= des[j][1]; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (rArm.read() > des[j][2]) {
      for (i = rArm.read(); i >= des[j][2]; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= des[j][2]; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    claw.write(Open);
    if (rArm.read() > 90) {
      for (i = rArm.read(); i >= 90; i--) {
        rArm.write(i);
        delay(15);
      }
    } else {
      for (i = rArm.read(); i <= 90; i++) {
        rArm.write(i);
        delay(15);
      }
    }
    if (fArm.read() > 90) {
      for (i = fArm.read(); i >= 90; i--) {
        fArm.write(i);
        delay(15);
      }
    } else {
      for (i = fArm.read(); i <= 90; i++) {
        fArm.write(i);
        delay(15);
      }
    }
    if (base.read() > 90) {
      for (i = base.read(); i >= 90; i--) {
        base.write(i);
        delay(15);
      }
    } else {
      for (i = base.read(); i <= 90; i++) {
        base.write(i);
        delay(15);
      }
  }
  }
