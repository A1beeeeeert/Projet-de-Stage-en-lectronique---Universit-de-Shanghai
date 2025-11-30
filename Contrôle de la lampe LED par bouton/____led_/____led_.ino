//H204 李沛霖

//设置led灯和开关的信号引脚
int ledpin1=11;
int inpin1=7;

int ledpin2=12;
int inpin2=6;

int ledpin3=13;
int inpin3=5;

//定义三个接收开关信号的变量，用于控制led灯
int val1,val2,val3;

//初始化配置led灯和开关
void setup() {
  pinMode(ledpin1,OUTPUT);
  pinMode(inpin1,INPUT);
  pinMode(ledpin2,OUTPUT);
  
  pinMode(inpin2,INPUT);
  pinMode(ledpin3,OUTPUT);
  pinMode(inpin3,INPUT);

}

void loop() {
  //开关导通时为高电平，设置led灯为高电平，否则，led置低电平
  val1=digitalRead(inpin1);
  if(val1==LOW)digitalWrite(ledpin1,LOW);
  else digitalWrite(ledpin1,HIGH);

  val2=digitalRead(inpin2);
  if(val2==LOW)digitalWrite(ledpin2,LOW);
  else digitalWrite(ledpin2,HIGH);


val3=digitalRead(inpin3);
  if(val3==LOW)digitalWrite(ledpin3,LOW);
  else digitalWrite(ledpin3,HIGH);


  
}
