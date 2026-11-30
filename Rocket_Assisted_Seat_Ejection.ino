// 3 seconds interval
char BluetoothData; // the Bluetooth data received 
             // Average of the last 5 CPM values
int left_motor_1 = PA4;  // left motor first pin to pin 4
int left_motor_2 =PA5; // left motor second pin to pin 5
int right_motor_1 =PA6;// right motor first pin to pin 7
int right_motor_2 =PA7;// right motor second pin to pin 8
const int trigPin = PA0;
const int echoPin = PA1;
int pwm=PA2;
int mosfet=PB13;
int pwmvalue=160;
int buz=PB12;
bool forwardset=false;
void setup() {
 pinMode(trigPin, OUTPUT);
  pinMode(pwm, OUTPUT);
   pinMode(mosfet,INPUT);
   pinMode(buz, OUTPUT);
   digitalWrite(buz,0);
   analogWrite(pwm,150);
  
  pinMode(echoPin, INPUT);
  
  Serial1.begin(9600);
 
  pinMode(left_motor_1,OUTPUT);
  pinMode(left_motor_2,OUTPUT);
  pinMode(right_motor_1,OUTPUT);
  pinMode(right_motor_2,OUTPUT);
  
  //Set State of Pins all to LOW (0)
  digitalWrite(left_motor_1,0);
  digitalWrite(left_motor_2,0);
  digitalWrite(right_motor_1,0);
  digitalWrite(right_motor_2,0);
}

void loop() {
     if (Serial1.available()){
  
    BluetoothData=Serial1.read(); //Get next character from bluetooth

     if(BluetoothData=='1'){ // Red Button Pressed
      pwmvalue=150;
     analogWrite(pwm,pwmvalue);
     forwardset=true;
      forward();
    }
    if(BluetoothData=='2'){ // Yellow Button Pressed
    backward();
   pwmvalue=200;
     analogWrite(pwm,pwmvalue);
    forwardset=false;
    }
    if(BluetoothData=='5'){ // Red or Yellow Button Released
    
      stopcar();
      
      forwardset=false;
    }
    if(BluetoothData=='3'){ // Green Button Pressed
      left();
     pwmvalue=200;
     analogWrite(pwm,pwmvalue);
      forwardset=false;
    }
    if(BluetoothData=='4'){ // Blue Button Pressed
     right();
     pwmvalue=200;
     analogWrite(pwm,pwmvalue);
     forwardset=false;
    }
     if(BluetoothData=='6'){ // Blue Button Pressed
    pwmvalue=255;
  analogWrite(pwm,pwmvalue);
Serial1.print("Speed set to:");
Serial1.println(map(pwmvalue,0,250,0,100));
    }
    
    
    
  
  }
  int distance =dis();
  if(distance <55&& distance >2){
  Serial1.print("Distance:");
    Serial1.println( distance);
  }
  if(distance <55&& distance >2 && pwmvalue>245 && forwardset)
{
  stopcar();
  Serial1.println("Seat ejected");
     pinMode(mosfet, OUTPUT);
      digitalWrite(mosfet,0);
   digitalWrite(buz,1);
  delay(3000);
    pinMode(mosfet,INPUT);
  
     digitalWrite(buz,0);
      forwardset=false;
}   
  
}


void forward(){
 
   digitalWrite(left_motor_1,1); 
  digitalWrite(left_motor_2,0);
  digitalWrite(right_motor_1,0);
  digitalWrite(right_motor_2,1);
  }
  void backward(){

    digitalWrite(left_motor_1,0); 
  digitalWrite(left_motor_2,1);
  digitalWrite(right_motor_1,1);
  digitalWrite(right_motor_2,0);
  
    
    }

    void left(){
    


   digitalWrite(left_motor_1,1); //Turn digital out left_motor_1 to High
  digitalWrite(left_motor_2,0); //Turn digital out left_motor_2 to Low
  digitalWrite(right_motor_1,1);//Turn digital out right_motor_1 to High 
  digitalWrite(right_motor_2,0);// turn digital out right_motor_2 to low
      
      }

void right(){
   digitalWrite(left_motor_1,0); 
  digitalWrite(left_motor_2,1);
  digitalWrite(right_motor_1,0);
  digitalWrite(right_motor_2,1);
  }

  void stopcar(){
    digitalWrite(left_motor_1,0); 
  digitalWrite(left_motor_2,0);
  digitalWrite(right_motor_1,0);
  digitalWrite(right_motor_2,0);
    
    }

   int dis(){
      long duration;
  
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Set the trigPin HIGH for 10 microseconds to send the pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read the echoPin, which returns the pulse width in microseconds
  duration = pulseIn(echoPin, HIGH);
   //S =D/T   , D=SXT/2  
  // Calculate the distance: speed of sound is 34300 cm/s
  int distance = duration * 0.034 / 2;
  return distance;
    }
