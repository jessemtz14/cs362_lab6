/*
Jesse Martinez, 658653608 and jmart326
Lab 6 - I/O with a Computer and LCD
Description - This code prompts the user to enter valid date and time to display to the lcd. It error checks the input that was recieved by 
              checking different conditionals for leap years, leap days, time, and days in a month
References - https://www.mathsisfun.com/leap-years.html 
             https://www.arduino.cc/reference/en/libraries/liquidcrystal/
             https://www.arduino.cc/reference/en/language/functions/communication/serial/available/
             https://www.arduino.cc/reference/en/language/functions/communication/serial/readbytesuntil/ 
             https://wiki-content.arduino.cc/en/Tutorial/SetTime
TA - AMIR
*/
#include <LiquidCrystal.h>
#include <TimeLib.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
bool promptShown = false; // Flag to track whether the prompt has been shown

bool isValidDate(int year, int month, int day){
  if(year < 0 || month < 1 || month > 12 || day < 1){
    return false;
  }
  if(month == 4 || month == 6 || month == 9 || month == 11){
    return day <= 30;
  }
  if(month == 2){ //feb. check for leap years
    return day <= (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0) ? 29 : 28);
  }
  return day <= 31;
}


void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);
  setTime(0,0,0,26,2,2024);  //set time to 00:00:00 1/1/2024
  //Serial.println("Enter a valid date and time(MM/DD/YYYY HH:MM:SS):");
}

void loop() {
  //Serial.println("Enter date and time (MM/DD/YYYY HH:MM:SS):");
  if (!promptShown) {
    // Prompt the user to enter a string
    Serial.println("Enter date and time (MM/DD/YYYY HH:MM:SS):");
    promptShown = true; // Update flag to indicate that the prompt has been shown
  }

  if(Serial.available() > 0){

    String dateTime = Serial.readStringUntil('\n');
    
    int month, day, year, hour, minute, second;

    // check the input to see if it is valid, then sets the time and the date with its corresponding variables
    if(sscanf(dateTime.c_str(), "%d/%d/%d %d:%d:%d", &month, &day, &year, &hour, &minute, &second) == 6){ // check for valid input for number of strings
      //check to see if the date is valid as well as the time
      if(isValidDate(year, month, day) && hour >= 0 && hour < 24 && minute >= 0 && minute < 60 && second >=0 && second < 60){
        
        //check for leap years 
        if(year % 4 == 0 && (year % 100 != 0 || year % 400 ==0)){
          
          //(leap year) returns if the day in February is greater than 29 days
          if(month == 2 && day > 29){ 
            //print error message
            Serial.println("Invalid date.");
            return;
          }
        }
        else{ //not a leap year February date check
          if(month == 2 && day > 28){ 
            Serial.println("Invalid date.");
            return;
          }
        }
        setTime(hour, minute, second, day, month, year);
      }
      else{
        Serial.println("Invalid date or time.");
      }
    }
    else{
      Serial.println("Invalid date or time.");
    }
  }
  //format the date and time display
  char date[11]; 
  char time[9];
  sprintf(date, "%02d/%02d/%04d", month(), day(), year());
  sprintf(time, "%02d:%02d:%02d", hour(), minute(), second());

  //display
  lcd.clear();
  lcd.setCursor(0,0); //first row
  lcd.print(date);
  lcd.setCursor(0,1); //second row
  lcd.print(time);
  delay(1000);
}
