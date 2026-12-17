#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

/* SSID & Password */
const char* ssid = "Commande sans fil";
const char* password = "12345678";

ESP8266WebServer server(80);

#define switch1 D5
#define switch2 D6
#define Relay1 D3
#define Relay2 D4

bool etatSwitch1,readSwitch1,
     etatSwitch2,readSwitch2;

int load1, load2;

void setup() {
  Serial.begin(115200);
  Serial.println();

  pinMode(Relay1, OUTPUT); 
  pinMode(Relay2, OUTPUT);

  pinMode(switch1, INPUT_PULLUP); 
  pinMode(switch2, INPUT_PULLUP);

  Serial.print(load1); Serial.print(" "); 
  Serial.print(load2); Serial.print(" ");

  digitalWrite(Relay1, load1); 
  digitalWrite(Relay2, load2);

  WiFi.softAP(ssid, password);
  IPAddress apip = WiFi.softAPIP();
  Serial.print("visit: \n");
  Serial.println(apip);
    
  delay(100);
  
  server.on("/", handle_OnConnect);
  server.on("/L1on",  handle_L1on);
  server.on("/L1off", handle_L1off);
  server.on("/L2on",  handle_L2on);
  server.on("/L2off", handle_L2off);
  server.onNotFound(handle_NotFound);
  
  server.begin();
  Serial.println("HTTP server started");
}
void loop() {
  readSwitch1=digitalRead(switch1);
  readSwitch2=digitalRead(switch2);

  if(readSwitch1!=etatSwitch1){
    load1=1-load1;
    data();
  }
  etatSwitch1=readSwitch1;

  if(readSwitch2!=etatSwitch2){
    load2=1-load2;
    data();
  }
  etatSwitch2=readSwitch2;
  
  server.handleClient();
  
  digitalWrite(Relay1, load1); 
  digitalWrite(Relay2, load2);

}

void handle_OnConnect() {
  server.send(200, "text/html", SendHTML(load1,load2)); 
}

void handle_L1on()  {load1=0;data();}
void handle_L1off() {load1=1;data();}

void handle_L2on()  {load2=0;data();}
void handle_L2off() {load2=1;data();}

void data(){
  
server.send(200, "text/html", SendHTML(load1,load2));   
}


void handle_NotFound(){
  server.send(404, "text/plain", "Not found");
}

String SendHTML(uint8_t l1stat,uint8_t l2stat){
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr +="<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr +="<title>Commande sans fil</title>\n";
  ptr +="<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;background-color: #f3f7f7;}\n";
  ptr +="body{margin-top: 50px;} h1 {color: #173e6e;margin: 50px auto 30px;} h3 {color: #173e6e;margin-bottom: 50px;}\n";
  ptr +=".button {display: block;width: 80px;background-color: #1abc9c;border: none;color: white;padding: 13px 30px;text-decoration: none;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr +=".button-on {background-color: #1abc9c;}\n";
  ptr +=".button-on:active {background-color: #16a085;}\n";
  ptr +=".button-off {background-color: #2f5377;}\n";
  ptr +=".button-off:active {background-color: #2c3e50;}\n";
  ptr +="p {font-size: 16px;color: #173e6e;margin-bottom: 10px;}\n";
  ptr +="</style>\n";
  ptr +="</head>\n";
  ptr +="<body>\n";
  ptr +="<h1>Commande sans fil</h1>\n";
  
   if(l1stat==0)
  {ptr +="<p>LAMPE 1 est allumee</p><a class=\"button button-off\" href=\"/L1off\">OFF</a>\n";}
  else
  {ptr +="<p>LAMPE 1 est eteinte</p><a class=\"button button-on\" href=\"/L1on\">ON</a>\n";}

  if(l2stat==0)
  {ptr +="<p>LAMPE 2 est allumee</p><a class=\"button button-off\" href=\"/L2off\">OFF</a>\n";}
  else
  {ptr +="<p>LAMPE 2 est eteinte</p><a class=\"button button-on\" href=\"/L2on\">ON</a>\n";}

  ptr +="<p>from isesod</p>\n";
  ptr +="</body>\n";
  ptr +="</html>\n";
  return ptr;
}
