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

int control;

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

void loop() {
sl_2 = digitalRead(sensorleft_2);
sr_2 = digitalRead(sensorright_2);

sl_1 = digitalRead(sensorleft_1);
sr_1 = digitalRead(sensorright_1);

control=0;

//if(sl_2 == LOW && sr_2 == LOW){
//  control=1;
//  brake();
//  //spin(20);
//}

if(sl_2 == LOW && sr_2 == LOW) {
  brake_time(10);
  spin(4);//4,s弯；3.5，操场
//run_time(5,90);
}
else if(sl_1 == LOW && sr_1 == LOW&&control==0)
run(150);
else if(sl_1 == HIGH && sr_1 == LOW)
left(100);
else if(sl_1 == LOW && sr_1 == HIGH)
right(100);

//if(sl_1 == LOW && sr_1 == LOW&&control==0)
//run(150);
//else if(sl_1 == HIGH && sr_1 == LOW)
//left(100);
//else if(sl_1 == LOW && sr_1 == HIGH)
//right(100);

}
