//Syntax for Arduino Uno


// fan settings
const double fanTimeout = 5; //in minutes
const int fanTopSpeed = 95; //in percentage

//Pin constants
const int fanPin = 5;
const int pirPin = 4;

void setup()
{
  pinMode(fanPin, OUTPUT);
  
}

double countDown = 0;

void loop()
{
  //debug
  Serial.begin(9600);
  
  if(digitalRead(pirPin)){
  	countDown = fanTimeout * 60;
  }
  
  analogWrite(fanPin, fanCurve(countDown));
  
 delay(100); //delay 100 ms
 countDown -= 0.1;

}

int fanCurve(const double countDown) {
    double progress = countDown / (fanTimeout * 60.0);

    double percent = 0;

    if (progress > 0.75) {
        // Linear: fanTopSpeed -> 80%
        percent = 80.0 + (fanTopSpeed - 80.0) *
                  (progress - 0.75) / 0.25;
    }
    else if (progress > 0.20) {
        // Hold at 80%
        percent = 80.0;
    }
    else if (progress > 0.0) {
        // Exponential decay: 80% -> 0%
        double t = progress / 0.20;
        percent = 80.0 * (exp(5.0 * (t - 1.0)) - 1.0) /
                  (exp(-5.0) - 1.0);
    }
    else {
        percent = 0;
    }

    percent = constrain(percent, 0.0, 100.0);

    Serial.println(percent);

    return (int)(percent * 255.0 / 100.0);
}