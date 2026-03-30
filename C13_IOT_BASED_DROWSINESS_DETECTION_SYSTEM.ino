#define BLYNK_TEMPLATE_ID "TMPL3eKswr0Ti"
#define BLYNK_TEMPLATE_NAME "DROWSINESS ALERT"
#define BLYNK_AUTH_TOKEN "YWzTiCjgx6idqidsvY5BF3MgkIP7n8jO"

#ifdef ESP32
  #include <WiFi.h>
  #include <BlynkSimpleEsp32.h>
#else
  #include <ESP8266WiFi.h>
  #include <BlynkSimpleEsp8266.h>
#endif

#define BLYNK_PRINT Serial
 
char auth[] = "YWzTiCjgx6idqidsvY5BF3MgkIP7n8jO";    // authuntifaction id
char ssid[] = "project13";   //wifi name
char pass[] = "project13";   //wifi password

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);    //D1-SCL   D2-SDA

#define ir D5
int sense;
int i=0;
String status="NORMAL";

#define buzzer D6

int a=0;

void setup()
{
  Serial.begin(9600);

  pinMode(ir,INPUT);

  pinMode(buzzer,OUTPUT);
  digitalWrite(buzzer,LOW);

  pinMode(D0,OUTPUT);
  digitalWrite(D0,LOW);
  
  Serial.println("CONNECTING TO...");

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.print("CONNECTING TO...");
  lcd.setCursor(0,1);
  lcd.print(ssid);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  
  while(WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print(" WIFI CONNECTED ");
  lcd.setCursor(0,1);
  lcd.print(WiFi.localIP());
  delay(1000);

  Blynk.config(auth);

  lcd.clear();
  lcd.print("   DROWSINESS   ");
  lcd.setCursor(0,1);
  lcd.print("  ALERT SYSTEM  ");
  delay(2000);
}

void loop() 
{
  Blynk.run();

  sense=digitalRead(ir);
  sense=1-sense;

  if(sense==0)
  {
    i=i+1;
    delay(500);
  }
  else
  {
    i=0;
  }

  if(i>=1 && i<=2)
  {
    status="ALERT";
    a=a+1;
    digitalWrite(buzzer,HIGH);
    delay(300);
    digitalWrite(buzzer,LOW);
  }
  else if(i>=3)
  {
    status="ALERT";
    a=a+1;
    digitalWrite(buzzer,HIGH);
    delay(300);
  }
  else
  {
    status="NORMAL";
    a=0;
    digitalWrite(buzzer,LOW);
  }

  if(a==1)
  {
    Blynk.logEvent("sleep_alert");
  }

  lcd.clear();
  lcd.print(" HAPPY  JOURNEY ");
  lcd.setCursor(0,1);
  lcd.print("STATUS: ");lcd.print(status);
  delay(2000);
  
  digitalWrite(D0,LOW);delay(300);digitalWrite(D0,LOW);delay(200);
}
