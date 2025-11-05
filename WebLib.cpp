#include "WebLib.h"
#include <string.h>
#include <WiFi.h>
#include <WebServer.h>


// ## ACCESS POINT ##

// Constructor
wbl::AP::AP(const char* ssid, const char* password){
    strncpy(this->ssid, ssid, sizeof(this->ssid));
    this->ssid[sizeof(this->ssid) - 1] = '\0';

    strncpy(this->password, password, sizeof(this->password));
    this->password[sizeof(this->password) - 1] = '\0';
}

// Getters
const char* wbl::AP::getSSID(){return ssid;}
IPAddress wbl::AP::getIP(){return WiFi.softAPIP();}

// Start AP method
bool wbl::AP::startAP(){
    WiFi.mode(WIFI_AP);           
    WiFi.softAPdisconnect(true);      
    delay(100);
    return WiFi.softAP(ssid, password);
}

// ## WEBSERVER ##


// Private main basic functions
void wbl::Webserver::handleRoot(){
    server.send(200, "text/html", html);
}

void wbl::Webserver::handleNotFound(){
    server.send(404, "text/plain", "404: Not found");
}

// Constructor
wbl::Webserver::Webserver(short port, const char* rootHtml) : server(port){
    this->port = port;

    strncpy(this->html, rootHtml, sizeof(this->html));
    this->html[sizeof(this->html) - 1] = '\0';

    // Endpoints
    server.on("/", [this]() { handleRoot(); });
    server.onNotFound([this]() { handleNotFound(); });
}


// Optional functions
//...

// Public main basic functions
void wbl::Webserver::handleClient(){
    server.handleClient();
}
void wbl::Webserver::begin(){
    server.begin();
}

