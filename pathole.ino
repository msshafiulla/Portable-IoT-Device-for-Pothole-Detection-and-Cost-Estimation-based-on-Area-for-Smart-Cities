
#include <SoftwareSerial.h>

// include the library code:
#include <LiquidCrystal.h>

SoftwareSerial gps(0,1); // tx, rx

int i=0,k=0;

int  gps_status=0;

String place="<p>1. Name: [ENTER UR NAME] </p>";   

String num = "<p>2. Vehicle No: IND001</p>";

String cordinat="<p>Coordinates:</p>";          

String latitude=""; 

String logitude="";                       

String gpsString="";

char *test="$GPGGA";

 float logitude_val;
 float latitude_val;



#include <Servo.h>

#define SERVO_PIN 13 // ESP32 pin GPIO26 connected to servo motor

Servo servoMotor;

 
/* 
// set pin numbers:
const int buttonPin = 6;     // the number of the pushbutton pin
const int ledPin =  11;      // the number of the LED pin
const int buzPin =  10; 
// variables will change:
int buttonState = 0; 
*/


// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
//const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
// LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
LiquidCrystal lcd(10, 11, 6, 7, 8, 9);

// Depth Detection & calculation

#define depth_echoPin 3 
#define depth_trigPin 2

long depth_duration; 
int depth_distance; 

// Width_front Detection & calculation

#define front_echoPin 16 
#define front_trigPin 17

long front_duration; 
int front_distance; 


// Width_back Detection & calculation

#define back_echoPin 5
#define back_trigPin 4

long back_duration; 
int back_distance; 

// length_Right Detection & calculation

#define right_echoPin 15
#define right_trigPin 14

long right_duration; 
int right_distance; 

// length_left Detection & calculation

#define left_echoPin 19
#define left_trigPin 18

long left_duration; 
int left_distance; 


// ARea & Cost Calculation

float total_area, total_cost, amount, total_length, total_width, total_height ;
float total_areametre;
// button for enter

const int buttonPin = 12;  
int buttonState = 0;  

void setup()
{
 Serial.begin(9600); 


 servoMotor.attach(SERVO_PIN);
 
 pinMode(buttonPin, INPUT_PULLUP);
 
  pinMode(depth_trigPin, OUTPUT); 
  pinMode(depth_echoPin, INPUT);
  
  pinMode(front_trigPin, OUTPUT); 
  pinMode(front_echoPin, INPUT);

   pinMode(back_trigPin, OUTPUT); 
  pinMode(back_echoPin, INPUT);

   pinMode(right_trigPin, OUTPUT); 
  pinMode(right_echoPin, INPUT);

  pinMode(left_trigPin, OUTPUT); 
  pinMode(left_echoPin, INPUT);
  
  
  lcd.begin(16,2); //LCD order
 // Print a message to the LCD.
 lcd.setCursor(0,0);//Setting cursor on LCD
 lcd.print("POTHOLE_DETECT");//Prints on the LCD
 lcd.setCursor(1,1);//Setting cursor on LCD
 lcd.print("COST_ANALYSIS");//Prints on the LCD

}

void loop()
{
 Serial.begin(9600);
 delay(500);
 Serial.println("Pothole Detection");
 delay(500);

     lcd.clear();//clearing the LCD display
    
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("POTHOLE_DETECT");//prints on LCD
     lcd.setCursor(1,1);
     lcd.print("COST_ANALYSIS");
     delay(1000);

    
  
    //gsm();
      
//Serial.begin(9600); 

depth_calculation();
delay(500);

if(depth_distance > 8)
{
     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("POTHOLE_DETECTED");//prints on LCD
     lcd.setCursor(1,1);
     lcd.print("PRESS_ENT_BUTTON");
     delay(500);
     
    // For Calculation
      buttonState = digitalRead(buttonPin);
    
     while(buttonState == HIGH)  
     {
     buttonState = digitalRead(buttonPin);
     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("POTHOLE_DETECTED");//prints on LCD
      delay(1000);
     lcd.setCursor(0,1);
     lcd.print("PRESS_ENT_To_CAL");
     delay(1000);
     
     }
     


     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("COST_CALCULATION");//prints on LCD
     lcd.setCursor(0,1);
     lcd.print("IN_PROCESS........");
     delay(1000);
     
     
     // servo motor down

       servoMotor.write(140);
       Serial.println("----->Servo motor DOWN");

     
      depth_calculation();
      delay(500);
      front_calculation();
      delay(500);
      back_calculation();
      delay(500);
      left_calculation();
      delay(500);
      right_calculation();
      delay(500);


    cost_calculation();

// for Sending GPS & GSM
   buttonState = digitalRead(buttonPin);
    
     while(buttonState == HIGH)  
     {
     buttonState = digitalRead(buttonPin);
     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("CACULATED_PRESS");//prints on LCD
     lcd.setCursor(0,1);
     lcd.print("ENT_BUT TO SEND");
     delay(1000);
     
      lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("TL=");//prints on LCD
     lcd.print(total_length);//prints on LCD

     lcd.print("TW=");//prints on LCD
     lcd.print(total_width);//prints on LCD
     
      lcd.setCursor(0,1);
      lcd.print("TH=");//prints on LCD
     lcd.print(total_height);//prints on LCD

     lcd.print("TA=");//prints on LCD
     lcd.print(total_areametre);//prints on LCD
       
     delay(2000);

     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("T_Ar=");//prints on LCD
     lcd.print(total_areametre);//prints on LCD
     lcd.print("_SqMU");//prints on LCD
     lcd.setCursor(0,1);
      lcd.print("T_Rs=");//prints on LCD
     lcd.print(total_cost);//prints on LCD
     
     delay(2000);
    buttonState = digitalRead(buttonPin);
     
  
     
     }
    

      // Servo motor UP
     servoMotor.write(50);
    Serial.println("-----> Servo motor UP");

     
 
      gps.begin(9600);

     get_gps();

     coordinate_display();

     gps.end();
    
    delay(1000);
    
 gsm();


   while(1)
   {
    
     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("T_Ar=");//prints on LCD
     lcd.print(total_areametre);//prints on LCD
     lcd.print("_SqMU");//prints on LCD
     lcd.setCursor(0,1);
      lcd.print("T_Rs=");//prints on LCD
     lcd.print(total_cost);//prints on LCD
     delay(700);

     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("MSG SENT__PRESS");//prints on LCD
     lcd.setCursor(0,1);
     lcd.print("RST_BUT TO NEXT");
     delay(1000);
   }



    

  
}

else
{
     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(1,0);//Setting cursor on LCD
     lcd.print("NO POTHOLE");//prints on LCD
     delay(500);
     
}
}


void cost_calculation()
{
     depth_calculation();
      delay(500);
      front_calculation();
      delay(500);
      back_calculation();
      delay(500);
      left_calculation();
      delay(500);
      right_calculation();
      delay(500);
  
  // ARea & Cost Calculation in Centi metre

   total_length = (left_distance + right_distance + 8)*0.01;
   total_width = (front_distance + back_distance + 8)*0.01;
   total_height = (depth_distance - 8)* 0.01;

   total_area = (2*(( total_length *total_width)+ ( total_width *total_height)+( total_length *total_height)));

   total_areametre = (total_area);
   
   total_cost = total_areametre * 820; // for one square meter cost is 820 rs in karantaka
   
  Serial.print(" total_length=");
  Serial.println( total_length);
  Serial.print("total_width=");
  Serial.println(total_width);
  Serial.print("total_height=");
  Serial.println(total_height);

  Serial.print(" total_area=");
  Serial.println( total_area);

  Serial.print(" total_area metre=");
  Serial.println( total_areametre );

   Serial.print(" total_cost Rs=");
  Serial.println(total_cost);
 
 
     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("TL=");//prints on LCD
     lcd.print(total_length);//prints on LCD

     lcd.print("TW=");//prints on LCD
     lcd.print(total_width);//prints on LCD
     
      lcd.setCursor(0,1);
      lcd.print("TH=");//prints on LCD
     lcd.print(total_height);//prints on LCD

     lcd.print("TA=");//prints on LCD
     lcd.print(total_areametre);//prints on LCD
       
     delay(2000);

     lcd.clear();//clearing the LCD display
     lcd.display();//Turning on the display again
     lcd.setCursor(0,0);//Setting cursor on LCD
     lcd.print("T_Area=");//prints on LCD
     lcd.print(total_areametre);//prints on LCD
     lcd.print("_SqMU");//prints on LCD
     lcd.setCursor(0,1);
      lcd.print("T_COST Rs=");//prints on LCD
     lcd.print( total_cost);//prints on LCD
     
     delay(1000);

}

// Depth distance Calculation

void depth_calculation()
{
  digitalWrite(depth_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(depth_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(depth_trigPin, LOW);
  depth_duration = pulseIn(depth_echoPin, HIGH);
  depth_distance = depth_duration * 0.034 / 2;
  Serial.print("depth_distance=");
  Serial.println(depth_distance);
}


// Front distance Calculation

void front_calculation()
{
  digitalWrite(front_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(front_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(front_trigPin, LOW);
  
 front_duration = pulseIn(front_echoPin, HIGH);
  front_distance = front_duration * 0.034 / 2;
  Serial.print("front_distance=");
  Serial.println(front_distance);
}


// back distance Calculation

void back_calculation()
{
  digitalWrite(back_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(back_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(back_trigPin, LOW);
  
 back_duration = pulseIn(back_echoPin, HIGH);
  back_distance = back_duration * 0.034 / 2;
  Serial.print("back_distance=");
  Serial.println(back_distance);
}


// left distance Calculation

void left_calculation()
{
  digitalWrite(left_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(left_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(left_trigPin, LOW);
  
left_duration = pulseIn(left_echoPin, HIGH);
  left_distance = left_duration * 0.034 / 2;
  Serial.print("left_distance=");
  Serial.println(left_distance);
}

// right distance Calculation

void right_calculation()
{
  digitalWrite(right_trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(right_trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(right_trigPin, LOW);
  
 right_duration = pulseIn(right_echoPin, HIGH);
  right_distance = right_duration * 0.034 / 2;
  Serial.print("right_distance=");
  Serial.println(right_distance);
}







void gsm()
{
  Serial.println("AT+CMGF=1");
  delay(400);
  Serial.println("AT+CMGS=\"+918088996338\"");   // use your 10 digit cell no. here
  //https://www.google.com.ph/maps/place/13.342944,77.1073734
  delay(1500);
  Serial.println("Pothole Detected at https://www.google.com.ph/maps/place/");// The SMS text you want to send
  Serial.print(latitude_val,DEC);// The SMS text you want to send
  Serial.print(",");
  Serial.println(logitude_val,DEC);
  Serial.print("Area=");
   Serial.print(total_areametre);
    Serial.print(" SQM & COST=");
   Serial.print(total_cost);
   Serial.print(" Rs ");
  
 // Serial.println(longitude);
  delay(100);
  Serial.println((char)26);// ASCII code of CTRL+Z

}

void gps_Function()

{

  gpsString="";

  while(1)

  {

   while (gps.available()>0)                //Serial incoming data from GPS

   {

    char inChar = (char)gps.read();

     gpsString+= inChar;                    //store incoming data from GPS to temporary string str[]

     i++;

     if (i < 7)                      

     {

      if(gpsString[i-1] != test[i-1])       //check for right string

      {

        i=0;

        gpsString="";

      }

     }

    if(inChar=='\r')

    {

     if(i>65)

     {

       gps_status=1;

       break;

     }

     else

     {

       i=0;

     }

    }

  }

   if(gps_status)

    break;

  }

}


void get_gps()

{

   gps_status=0;

   int x=0;

   while(gps_status==0)

   {

    gps_Function();

    int str_lenth=i;

    latitude="";

    logitude="";

    coordinate2dec();

        i=0;x=0;

    str_lenth=0;

   }

}


void coordinate_display()

{

   
    Serial.print("Latitude:");

    Serial.println(latitude_val,DEC);

    Serial.print("Longitude:");

    Serial.println(logitude_val,DEC);

}


void coordinate2dec()

{
    

 String lat_degree="";

    for(i=17;i<19;i++)          //extract latitude from string

      lat_degree+=gpsString[i];

    

    String lat_minut="";

    for(i=19;i<27;i++)

      lat_minut+=gpsString[i];

    

    String long_degree="";

    for(i=30;i<33;i++)          //extract longitude from string

      long_degree+=gpsString[i];

      

    String long_minut="";

    for(i=33;i<41;i++)

      long_minut+=gpsString[i];

      

     float minut= lat_minut.toFloat();

     minut=minut/60;

     float degree=lat_degree.toFloat();

     latitude_val=degree+minut;

     

     minut= long_minut.toFloat();

     minut=minut/60;

     degree=long_degree.toFloat();

     logitude_val = degree+minut;

}
