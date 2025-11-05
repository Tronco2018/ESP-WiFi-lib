#pragma once
#include <WiFi.h>
#include <WebServer.h>

#ifndef WEBLIB_H
#define WEBLIB_H

namespace wbl{

    class AP{
        private:
            char ssid[16];
            char password[16];

        public:
            AP(const char* ssid, const char* password);

            // Getters
            const char* getSSID();
            IPAddress getIP();

            // AP functions
            bool startAP();

    };

    class Webserver{
        private:
            short port;
            WebServer server;
            char html[2048];

            // Main basic functions
            void handleRoot();
            void handleNotFound();

            //Optional functions
            //...

        public:
            Webserver(short port, const char* rootHtml);

            // Main public functions
            void handleClient();
            void begin();

    };
}
#endif