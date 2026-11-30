//ELEX 7610 Code by Matthew Gray A01415049//

#include <LiquidCrystal.h>

#define set_value A0
#define AI1 8
#define AI2 9
#define PWMA 10 
#define SPEED_SENSOR 2

LiquidCrystal lcd(7,6,5,4,3,11);
int desired_speed = 0;
int actual_speed = 0;
float motor_pwm_signal = constrain(motor_pwm_signal, 0, 255);
volatile unsigned long pulse_count = 0;
const int pulses_per_rev = 6; //# of slits of sensor wheel
unsigned long previous_time = 0;

void encoderISR() {
  pulse_count++;
}

void setup() {
  pinMode(set_value,INPUT);
  pinMode(AI1,OUTPUT);
  pinMode(AI2,OUTPUT);
  pinMode(PWMA,OUTPUT);
  pinMode(SPEED_SENSOR, INPUT);
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DES: ");
  lcd.setCursor(5, 0);
  lcd.print(desired_speed);
  lcd.setCursor(9, 0);
  lcd.print(" RPM");
  lcd.setCursor(0, 1);
  lcd.print("ACT: 0575 RPM"); 
  //Ensure motor is off at start
  digitalWrite(AI1,LOW);
  digitalWrite(AI2,LOW);
  analogWrite(PWMA,0);

  attachInterrupt(digitalPinToInterrupt(2), encoderISR, RISING);
}

void loop() {
  
  //Enocder sensor code//
   unsigned long current_time = millis();

  if (current_time - previous_time >= 1000) 
  {
    previous_time = current_time;

    noInterrupts(); //Stop interrupts in order to get unchanging pulse count
    unsigned long pulses = pulse_count;
    pulse_count = 0;
    interrupts(); //Resume interrupts which will be used in the next calculation

    actual_speed= (pulses * 60.0) / pulses_per_rev; //Find RPM from # of pulses/sec

    int speed_error = desired_speed - actual_speed;

    if(desired_speed != actual_speed)
    {
      if(speed_error > 0) //Must increase speed
      {
        if(speed_error > 50 && speed_error <= 80)
        {
          motor_pwm_signal = motor_pwm_signal + 0.1;
        }
        else if(speed_error <= 50)
        {
          motor_pwm_signal = motor_pwm_signal + 0.02;
        }
        else
        {
          motor_pwm_signal++;
        }
      }
      if(speed_error < 0) //Must decrease speed
      {
        if(abs(speed_error) > 50 && abs(speed_error) <= 80)
        {
          motor_pwm_signal = motor_pwm_signal - 0.1;
        }
         else if(abs(speed_error) <= 50)
        {
          motor_pwm_signal = motor_pwm_signal - 0.02;
        }
        else
        {
        motor_pwm_signal--;
        }
      }
    }

    Serial.print("Pulses: ");
    Serial.print(pulses);

    Serial.print(" | RPM: ");
    Serial.print(actual_speed);

    Serial.print(" | HP: ");
    Serial.println(motor_pwm_signal);
  }

  //MOTOR CODE//
  digitalWrite(AI1,HIGH);
  digitalWrite(AI2,LOW);
  analogWrite(PWMA,motor_pwm_signal);

  //LCD CODE//
  //Analog input has jitter so take an avg
  long total = 0;
  for(int i = 0; i < 10; i++)
  {
    total += analogRead(set_value);
  }
 
  int pot_value = total/10;
  //Serial.println(pot_value);
  desired_speed = map(pot_value, 0, 1023, 250, 1300);
  desired_speed = (desired_speed / 10) * 10; //Creates increments of 10
  if(desired_speed <= 0)
  {
    desired_speed = 0; //Ensure no negative speed
  } 
  pinMode(A0,INPUT);
  lcd.setCursor(0, 0);
  lcd.print("DES: ");
  lcd.setCursor(5, 0);
  lcd.print(desired_speed);
  lcd.print("   ");  // Erases leftover digits
  lcd.setCursor(9, 0);
  lcd.print(" RPM");
  lcd.setCursor(0, 1);
  lcd.print("ACT: ");
  lcd.setCursor(5, 1);
  lcd.print(actual_speed);
  lcd.print("   ");  // Erases leftover digits
  lcd.setCursor(9, 1);
  lcd.print(" RPM");
}
