int trRed = 12;      //Red traffic light assigned to pin 12
int trYellow = 11;	 //Yellow traffic light assigned to pin 11
int trGreen = 10;	 //Green traffic light assigned to pin 10
int pedRed = 3;	 	 //Red pedestrian light assigned to pin 3
int pedGreen = 2;	 //Green pedestrian light assigned to pin 2

int sensorPin = A0;
int sensor;

//The time that the red light is on for. This does not account for
//the extra 4 seconds that the red pedestrian light is on to warn
//pedestrians. The total amount adds up to 10 seconds.
long redTime = 6000;	

//The time that the yellow light is on for.
long yellowTime = 3000; 

//The time that the green light is on for. Its minimum duration
//is 8 seconds and its maximum duration 20 seconds.
long greenTime = 20000;


//Determines whether the pedestrian button is pressed according
//to the pressure on the sensor
int pressedThreshold = 750;  				        
bool buttonPressed = false;


void setup()
{
  pinMode(trRed, OUTPUT);
  pinMode(trYellow, OUTPUT);
  pinMode(trGreen, OUTPUT);
  pinMode(pedRed, OUTPUT);
  pinMode(pedGreen, OUTPUT);
  
  Serial.begin(9600);
}

void loop()
{
  //GREEN TRAFFIC LIGHT
  int timePassed = 0; //Timer to 20 seconds
  
  //If the button remains unpressed, continue traffic as normal
  while(!buttonPressed && timePassed<greenTime)
  {
    sensor = analogRead(sensorPin);
    
    Serial.print(sensor);
    Serial.print(" ");
    Serial.println(timePassed);
    
    digitalWrite(trGreen, HIGH);
    digitalWrite(trRed, LOW);
    digitalWrite(pedRed, HIGH);
    digitalWrite(pedGreen, LOW);
    
    //Every 100ms, check whether the button has been pressed
    delay(100);
    timePassed += 100;
    if(sensor>pressedThreshold)
  	{
      buttonPressed = true;
      break;
    }   
  }
  
  
  //YELLOW TRAFFIC LIGHT
  if(buttonPressed)
  {
    //Adjust the delay based on time passed to match the minimum
    //and maximum values of the green light. If the button is pressed
    //between 8 and 17 seconds then give cars an extra 3 seconds to pass
    if(timePassed<5000)
  	  delay(3000+(5000-timePassed));
    else if(timePassed>17000)
      delay(3000-(timePassed-17000));
    else
      delay(3000);
  }
  
  buttonPressed = false; //Reset the button
  digitalWrite(trYellow, HIGH); 
  digitalWrite(trGreen, LOW);
  delay(yellowTime);
  
  
  //RED TRAFFIC LIGHT
  digitalWrite(trYellow, LOW);
  digitalWrite(trRed, HIGH);
  digitalWrite(pedRed, LOW);
  digitalWrite(pedGreen, HIGH);
  delay(redTime);
  //Warn pedestrians 4 seconds before green turn on  
  digitalWrite(pedRed, HIGH);
  digitalWrite(pedGreen, LOW);
  delay(4000); 
}