int Left_motor_go=9;
int Left_motor_back=8;

int Right_motor_go=10;
int Right_motor_back=12;

void setup() {
  // put your setup code here, to run once:
  pinMode(Left_motor_go, OUTPUT);// PIN 9(PWM)
  pinMode (Left_motor_back, OUTPUT); // PIN 8
  pinMode(Right_motor_go, OUTPUT); // PIN 10(PWM)
  pinMode (Right_motor_back, OUTPUT);// PIN 12

}

//speed（90-150）
void run(int time,int speed){
  analogWrite(Left_motor_go, speed+2);
  digitalWrite(Left_motor_back, LOW);
  analogWrite(Right_motor_go,speed);
  digitalWrite(Right_motor_back, LOW);
  delay(time*100);
}

void brake(int time){
  analogWrite(Left_motor_go, 0);
  digitalWrite(Left_motor_back, LOW);
  analogWrite(Right_motor_go,0);
  digitalWrite(Right_motor_back, LOW);
  delay(time*100);
}

void left(int time,int speed){
  analogWrite(Left_motor_go, 0);
  digitalWrite(Left_motor_back, LOW);
  analogWrite(Right_motor_go,speed);
  digitalWrite(Right_motor_back, LOW);
  delay(time*100);
}

void spin_left(int time,int speed){
  analogWrite(Left_motor_go, 0);
  digitalWrite(Left_motor_back, HIGH);
  analogWrite(Right_motor_go,speed);
  digitalWrite(Right_motor_back, LOW);
  delay(time*100);
}

void right(int time,int speed){
  analogWrite(Left_motor_go, speed);
  digitalWrite(Left_motor_back, LOW);
  analogWrite(Right_motor_go,0);
  digitalWrite(Right_motor_back, LOW);
  delay(time*100);
}

void spin_right(int time,int speed){
  analogWrite(Left_motor_go, speed);
  digitalWrite(Left_motor_back, LOW);
  analogWrite(Right_motor_go,0);
  digitalWrite(Right_motor_back, HIGH);
  delay(time*100);
}

void go_right(int time,int speed1,int speed2){
  analogWrite(Left_motor_go, speed1);
  digitalWrite(Left_motor_back, LOW);
  analogWrite(Right_motor_go,speed2);
  digitalWrite(Right_motor_back, LOW);
  delay(time*100);
}

void back(int time,int speed){
  analogWrite(Left_motor_go, 0);
  digitalWrite(Left_motor_back, speed);
  analogWrite(Right_motor_go,0);
  digitalWrite(Right_motor_back, speed);
  delay(time*100);
}

void loop() {
  delay(2000);
  
   go_right(5,105,60);
   run(2.5,100);
   go_right(6,105,60);
   brake(20);
   
   //go_right(10,120,80);
   go_right(10,80,120);
   go_right(10,120,80);
   brake(10);
   //left(5,80);
   //brake(10);
   //go_right(20,80,120);
  // brake(20);

   go_right(20,80,160);
  // put your main code here, to run repeatedly:

}
