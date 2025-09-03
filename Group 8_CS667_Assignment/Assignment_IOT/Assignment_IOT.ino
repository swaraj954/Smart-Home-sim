#include "DHT.h"



#define temp_sensor_pin 2
#define DHTType 11 
#define temp_indicator 9 
#define pir_pin 7
#define motion_indicator 4
#define distance_trig_pin 12
#define distance_sensor_pin 8
#define distance_indicator 10

const float speed_of_sound = 0.034;  // cm/microsecond

DHT temp_sensor(temp_sensor_pin,DHTType);

void setup() {

   Serial.begin(9600); 
   temp_sensor.begin();
   pinMode(temp_indicator,OUTPUT);
   pinMode(pir_pin,INPUT);
   pinMode(motion_indicator,OUTPUT);
   pinMode(distance_trig_pin,OUTPUT);
   pinMode(distance_sensor_pin,INPUT);
   pinMode(distance_indicator,OUTPUT);



   
}

void print_DHT_statement(float temperature,float humidity)
{
     Serial.print("Temperature:");
    Serial.print(temperature);
    Serial.print("      Humidity:");
    Serial.print(humidity);
    Serial.print("   ");

}

void manage_temp_indicator(float temp)
{
     float initial_brightness = 0.2;
     float min_threshold = 32.5;
     float max_threshold = 33;
     float brightness = temp*((5-initial_brightness)/(max_threshold-min_threshold))+(initial_brightness-((5-initial_brightness)/(max_threshold-min_threshold))*min_threshold);
     if(temp>=min_threshold)
     {
     analogWrite(temp_indicator,brightness*255.0/5.0);
     //Serial.println(brightness);
     }
     else
     {
       analogWrite(temp_indicator,0);
     }
    
}

void detect_motion()
{
  if(digitalRead(pir_pin)==HIGH)
  {
    Serial.print("MOTION DETECTED");
    digitalWrite(motion_indicator,HIGH);
  }
  else
  {
    
     digitalWrite(motion_indicator,LOW);
  }
}

void initiate_communication()
{
  digitalWrite(distance_trig_pin,HIGH);
  delayMicroseconds(10);
  digitalWrite(distance_trig_pin,LOW);
}

void detect_distance()
{
   initiate_communication();
   float pulse_duration = pulseIn(distance_sensor_pin,HIGH);
   float distance = speed_of_sound*pulse_duration;
   Serial.print("   Distance:");
   Serial.print(distance);
   int distance_threshold = 20;
   if(distance>distance_threshold)
   {
     
     digitalWrite(distance_indicator,HIGH);
   }
   else
   {
     digitalWrite(distance_indicator,LOW);
   }

}



void loop() {
  
    delay(2000);
    float temperature=temp_sensor.readTemperature();
    float humidity = temp_sensor.readHumidity();
   print_DHT_statement(temperature,humidity);
   manage_temp_indicator(temperature);
    detect_motion();
   detect_distance();
   Serial.print("  ~");
   Serial.println(" ");
     


    

    
    

   



       
}
